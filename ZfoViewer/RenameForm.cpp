/**
 * This is open-source software licensed under the terms of the MIT License.
 *
 * Copyright (c) 2026 Petr Červinka - FortSoft <cervinka@fortsoft.eu>
 *
 * Permission is hereby granted, free of charge, to any person obtaining a copy
 * of this software and associated documentation files (the "Software"), to deal
 * in the Software without restriction, including without limitation the rights
 * to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
 * copies of the Software, and to permit persons to whom the Software is
 * furnished to do so, subject to the following conditions:
 *
 * The above copyright notice and this permission notice shall be included in all
 * copies or substantial portions of the Software.
 *
 * THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
 * IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
 * FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
 * AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
 * LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
 * OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
 * SOFTWARE.
 **
 * Last modified for version 1.0.0.0
 */

#include "RenameForm.h"
#include "MainForm.h"
#include "SystemDialogTemplate.h"
#include "SelectionEdit.h"
#include "resource.h"
#include "ZfoDocument.h"
#include "ASCII.h"
#include <commctrl.h>
#include <wincrypt.h>
#include <array>
#include <algorithm>
#include <cwchar>
#include <map>
#include <memory>
#include <stdexcept>

/// Retains original and current paths, payload checksum and duplicate ranking for one file.
struct ZfoRenameCandidate {
    std::filesystem::path originalPath;
    std::filesystem::path path;
    std::wstring identifier;
    std::array<BYTE, 32> checksum{};
    ZfoFileName name;
    std::wstring stem;
    std::wstring extension;
    std::uint64_t timestamp = 0;
    MessageDirection direction = MessageDirection::Unknown;
    size_t keeper = 0;
    bool canDeduplicate = false;
    bool removed = false;
    bool canonical = false;
    bool renameFailed = false;
};

/// Polls worker completion without invoking UI code from the worker thread.
static constexpr UINT_PTR RenameTimer = 1;

/// Defers layout until Windows has completed native dialog DPI scaling.
static constexpr UINT RenameDpiChangedMessage = WM_APP + 1;

/// Maps persisted filename-part values to their localized list captions.
static const TextId PartCaptions[] = {
    TXT_RENAME_PART_DATE,
    TXT_RENAME_PART_DATE_DASHED,
    TXT_RENAME_PART_TIME,
    TXT_RENAME_PART_TIME_DOTTED,
    TXT_RENAME_PART_ID,
    TXT_RENAME_PART_DIRECTION,
    TXT_RENAME_PART_MAILBOX,
    TXT_RENAME_PART_SUBJECT
};

/// Skips a native dialog-template string or ordinal resource identifier.
static const WORD* SkipDialogTemplateString(const WORD* value) {
    if (*value == 0xFFFF) {
        return value + 2;
    }
    while (*value != 0) {
        value++;
    }
    return value + 1;
}

/// Lets Windows map a control's authored minimum width using the current native dialog font.
static LONG DialogResourceControlWidth(HWND window, int resourceId, int id) {
    HINSTANCE hInstance = GetModuleHandleW(nullptr);
    HRSRC resource = FindResourceW(hInstance, MAKEINTRESOURCEW(resourceId), RT_DIALOG);
    HGLOBAL loaded = resource == nullptr ? nullptr : LoadResource(hInstance, resource);
    const WORD* definition = loaded == nullptr ? nullptr : static_cast<const WORD*>(LockResource(loaded));
    if (definition == nullptr || SizeofResource(hInstance, resource) < 26 || definition[1] != 0xFFFF) {
        return 0;
    }
    WORD count = definition[8];
    const WORD* item = SkipDialogTemplateString(definition + 13);
    item = SkipDialogTemplateString(item);
    item = SkipDialogTemplateString(item);
    if ((definition[6] & DS_SETFONT) != 0) {
        item = SkipDialogTemplateString(item + 3);
    }
    for (WORD index = 0; index < count; index++) {
        item = reinterpret_cast<const WORD*>(reinterpret_cast<UINT_PTR>(item) + 3 & ~UINT_PTR{ 3 });
        int controlId = item[10] | item[11] << 16;
        if (controlId == id) {
            RECT bounds = RECT{ 0, 0, static_cast<short>(item[8]), 0 };
            MapDialogRect(window, &bounds);
            return bounds.right;
        }
        item = SkipDialogTemplateString(item + 12);
        item = SkipDialogTemplateString(item);
        WORD bytes = *item++;
        item = reinterpret_cast<const WORD*>(reinterpret_cast<const BYTE*>(item) + bytes);
    }
    return 0;
}

/// Fits localized button text above its template width while preserving the current native height.
static SIZE DialogButtonSize(HWND button, int resourceId) {
    HWND parent = GetParent(button);
    LONG width = DialogResourceControlWidth(parent, resourceId, GetDlgCtrlID(button));
    SIZE size{};
    if (!SendMessageW(button, BCM_GETIDEALSIZE, 0, reinterpret_cast<LPARAM>(&size))) {
        HDC dc = GetDC(button);
        if (dc != nullptr) {
            HFONT font = reinterpret_cast<HFONT>(SendMessageW(button, WM_GETFONT, 0, 0));
            HGDIOBJ previous = font == nullptr ? nullptr : SelectObject(dc, font);
            std::wstring text(GetWindowTextLengthW(button) + 1, L'\0');
            GetWindowTextW(button, &text[0], static_cast<int>(text.size()));
            RECT bounds{};
            DrawTextW(dc, text.c_str(), -1, &bounds, DT_CALCRECT | DT_SINGLELINE);
            RECT padding = RECT{ 0, 0, 12, 0 };
            MapDialogRect(parent, &padding);
            size.cx = bounds.right + padding.right + 2 * GetSystemMetrics(SM_CXEDGE);
            if (previous != nullptr) {
                SelectObject(dc, previous);
            }
            ReleaseDC(button, dc);
        }
    }
    if (size.cx < width) {
        size.cx = width;
    }
    RECT bounds{};
    GetWindowRect(button, &bounds);
    size.cy = bounds.bottom - bounds.top;
    return size;
}

/// Uses extended absolute local or UNC paths for file APIs without relying on system long-path settings.
static std::filesystem::path FileSystemPath(const std::filesystem::path& path) {
    if (path.empty() || path.native().starts_with(L"\\\\?\\")) {
        return path;
    }
    std::filesystem::path absolute = path;
    if (!absolute.is_absolute()) {
        absolute = std::filesystem::absolute(path);
    }
    absolute = absolute.lexically_normal();
    absolute.make_preferred();
    if (absolute.native().starts_with(L"\\\\")) {
        return L"\\\\?\\UNC\\" + absolute.native().substr(2);
    }
    return L"\\\\?\\" + absolute.native();
}

/// Returns the first matching XML metadata field, or an empty value when absent.
static std::wstring MessageField(const ZfoDocument& document, const char* name) {
    for (const ZfoField& field : document.fields) {
        if (field.name == name) {
            return field.value;
        }
    }
    return {};
}

/// Builds selected parts from XML; missing required delivery or mailbox metadata yields no name.
/// Converts the subject to ASCII; only that part may shrink to fit the complete configured filename.
ZfoFileName ZfoFileName::FromDocument(const ZfoDocument& document, const std::vector<ZfoNamePart>& parts,
        UINT nameLength, AppLanguage language, wchar_t separator) {
    FieldDateTime date;
    bool needsTime = std::find(parts.begin(), parts.end(), ZfoNamePart::DeliveryDate) != parts.end()
        || std::find(parts.begin(), parts.end(), ZfoNamePart::DeliveryDateDashed) != parts.end()
        || std::find(parts.begin(), parts.end(), ZfoNamePart::DeliveryTime) != parts.end()
        || std::find(parts.begin(), parts.end(), ZfoNamePart::DeliveryTimeDotted) != parts.end();
    if (needsTime) {
        if (!ParseFieldDateTime(MessageField(document, "dmAcceptanceTime"), date) || !date.hasTime) {
            return {};
        }
        bool daylight = false;
        if (date.hasZone && !ConvertFieldTimeToCentralEurope(date, daylight)) {
            throw std::runtime_error("deliveryTimeFailed");
        }
    }
    ZfoFileName result;
    result.separator = separator;
    result.nameLength = nameLength;
    for (ZfoNamePart part : parts) {
        std::wstring value;
        wchar_t text[32];
        switch (part) {
            case ZfoNamePart::DeliveryDate:
                swprintf_s(text, L"%04u%02u%02u", date.value.wYear, date.value.wMonth, date.value.wDay);
                value = text;
                break;
            case ZfoNamePart::DeliveryDateDashed:
                swprintf_s(text, L"%04u-%02u-%02u", date.value.wYear, date.value.wMonth, date.value.wDay);
                value = text;
                break;
            case ZfoNamePart::DeliveryTime:
                swprintf_s(text, L"%02u%02u", date.value.wHour, date.value.wMinute);
                value = text;
                break;
            case ZfoNamePart::DeliveryTimeDotted:
                swprintf_s(text, L"%02u.%02u", date.value.wHour, date.value.wMinute);
                value = text;
                break;
            case ZfoNamePart::MessageId:
                if (document.identifier.empty()
                        || document.identifier.find_first_not_of(L"0123456789") != std::wstring::npos) {
                    throw std::runtime_error("invalidXml");
                }
                value = document.identifier;
                break;
            case ZfoNamePart::Direction:
                if (document.direction == MessageDirection::Received) {
                    value = GetLocalizedText(language, TXT_RECEIVED_FILE_PREFIX);
                } else if (document.direction == MessageDirection::Sent) {
                    value = GetLocalizedText(language, TXT_SENT_FILE_PREFIX);
                }
                break;
            case ZfoNamePart::OwnMailboxId:
                if (document.direction == MessageDirection::Received) {
                    value = MessageField(document, "dbIDRecipient");
                } else if (document.direction == MessageDirection::Sent) {
                    value = MessageField(document, "dbIDSender");
                }
                if (value.empty()) {
                    return {};
                }
                break;
            case ZfoNamePart::Subject:
                value = ASCII::Convert(document.subject, ASCII::ConversionOptions::SafeFileName);
                result.subjectIndex = result.values.size();
                break;
            default:
                throw std::runtime_error("unexpectedError");
        }
        result.values.push_back(std::move(value));
    }
    return result;
}

/// Reserves extension and collision-suffix characters within the configured complete filename limit.
std::wstring ZfoFileName::Stem(size_t reservedLength) const {
    size_t limit = std::min<size_t>(nameLength, 255);
    if (reservedLength >= limit) {
        return {};
    }
    size_t maximumLength = limit - reservedLength;
    std::vector<std::wstring> parts = values;
    size_t length = 0;
    size_t count = 0;
    for (const std::wstring& part : parts) {
        if (!part.empty()) {
            length += part.size();
            ++count;
        }
    }
    if (!count) {
        return {};
    }
    length += count - 1;
    if (length > maximumLength) {
        size_t excess = length - maximumLength;
        if (subjectIndex >= parts.size() || parts[subjectIndex].size() < excess) {
            return {};
        }
        parts[subjectIndex].resize(parts[subjectIndex].size() - excess);
    }
    std::wstring result;
    for (const std::wstring& part : parts) {
        if (!part.empty()) {
            if (!result.empty()) {
                result += separator;
            }
            result += part;
        }
    }
    return ZfoDocument::SafeFileName(result);
}

/// Hashes only decoded message XML, independently of the changing CMS envelope.
static std::array<BYTE, 32> MessageChecksum(const std::wstring& content) {
    std::array<BYTE, 32> checksum{};
    DWORD size = static_cast<DWORD>(checksum.size());
    if (content.size() > MAXDWORD / sizeof(wchar_t)
            || !CryptHashCertificate2(L"SHA256", 0, nullptr,
                reinterpret_cast<const BYTE*>(content.data()),
                static_cast<DWORD>(content.size() * sizeof(wchar_t)), checksum.data(), &size)) {
        throw std::runtime_error("duplicateHashFailed");
    }
    return checksum;
}

/// Rewinds a locked file before reading metadata again through the same handle.
static ZfoDocument ReadLockedMessage(HANDLE file) {
    LARGE_INTEGER start{};
    if (!SetFilePointerEx(file, start, nullptr, FILE_BEGIN)) {
        throw std::runtime_error("messageReadFailed");
    }
    return ZfoDocument::Load(file, ZfoLoadMode::Rename);
}

/// Locks both copies and compares their complete payloads again before deleting the older envelope.
/// Reuses the current file lock so its identity remains stable from initial read through modification.
static DWORD RemoveDuplicate(const ZfoRenameCandidate& older, const ZfoRenameCandidate& keeper,
        HANDLE currentOlder, HANDLE currentKeeper) {
    HANDLE rawKeeper = currentKeeper;
    if (!rawKeeper) {
        std::filesystem::path keeperPath = FileSystemPath(keeper.path);
        rawKeeper = CreateFileW(keeperPath.c_str(), GENERIC_READ, FILE_SHARE_READ, nullptr,
            OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, nullptr);
        if (rawKeeper == INVALID_HANDLE_VALUE) {
            return GetLastError();
        }
    }
    std::unique_ptr<void, decltype(&CloseHandle)> keptFile(currentKeeper ? nullptr : rawKeeper, CloseHandle);
    HANDLE rawOlder = currentOlder;
    if (!rawOlder) {
        std::filesystem::path olderPath = FileSystemPath(older.path);
        rawOlder = CreateFileW(olderPath.c_str(), GENERIC_READ | DELETE, FILE_SHARE_READ, nullptr,
            OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, nullptr);
        if (rawOlder == INVALID_HANDLE_VALUE) {
            return GetLastError();
        }
    }
    std::unique_ptr<void, decltype(&CloseHandle)> olderFile(currentOlder ? nullptr : rawOlder, CloseHandle);
    ZfoDocument kept = ReadLockedMessage(rawKeeper);
    ZfoDocument removed = ReadLockedMessage(rawOlder);
    if (!kept.envelopeTimestampReadable
            || !removed.envelopeTimestampReadable
            || kept.identifier != keeper.identifier
            || removed.identifier != keeper.identifier
            || kept.direction != keeper.direction
            || removed.direction != keeper.direction
            || kept.messageContent != removed.messageContent
            || MessageChecksum(kept.messageContent) != keeper.checksum
            || MessageChecksum(removed.messageContent) != older.checksum
            || kept.envelopeTimestamp != keeper.timestamp
            || removed.envelopeTimestamp != older.timestamp
            || removed.envelopeTimestamp > kept.envelopeTimestamp) {
        throw std::runtime_error("duplicateChanged");
    }
    FILE_DISPOSITION_INFO disposition{ TRUE };
    if (!SetFileInformationByHandle(rawOlder, FileDispositionInfo, &disposition,
            sizeof(disposition))) {
        return GetLastError();
    }
    return ERROR_SUCCESS;
}

/// Walks the directory tree without recursion or reparse points, reporting inaccessible folders.
static void CollectZfoFiles(const std::filesystem::path& folder, std::vector<std::filesystem::path>& paths,
        ZfoRenameResult& result) {
    std::vector<std::filesystem::path> folders{ folder };
    while (!folders.empty()) {
        std::filesystem::path current = std::move(folders.back());
        folders.pop_back();
        std::filesystem::path pattern = FileSystemPath(current) / L"*";
        WIN32_FIND_DATAW file{};
        HANDLE search = FindFirstFileW(pattern.c_str(), &file);
        if (search == INVALID_HANDLE_VALUE) {
            DWORD error = GetLastError();
            if (error != ERROR_FILE_NOT_FOUND) {
                result.failures.push_back(ZfoRenameFailure{ current, "openFolderFailed", error });
            }
            continue;
        }
        std::unique_ptr<void, decltype(&FindClose)> handle(search, FindClose);
        while(true) {
            if (!(file.dwFileAttributes & FILE_ATTRIBUTE_REPARSE_POINT)
                    && wcscmp(file.cFileName, L".")
                    && wcscmp(file.cFileName, L"..")) {
                std::filesystem::path path = current / file.cFileName;
                if (file.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) {
                    folders.push_back(std::move(path));
                } else if (!_wcsicmp(path.extension().c_str(), L".zfo")) {
                    paths.push_back(std::move(path));
                }
            }
            if (!FindNextFileW(search, &file)) {
                DWORD error = GetLastError();
                if (error != ERROR_NO_MORE_FILES) {
                    result.failures.push_back(ZfoRenameFailure{ current, "openFolderFailed", error });
                }
                break;
            }
        }
    }
}

/// Removes a matching older candidate, retaining both files when locking or revalidation fails.
static bool DeleteCandidate(ZfoRenameCandidate& older, const ZfoRenameCandidate& keeper,
        size_t keeperIndex, HANDLE currentOlder, HANDLE currentKeeper, ZfoRenameResult& result) {
    try {
        DWORD error = RemoveDuplicate(older, keeper, currentOlder, currentKeeper);
        if (error != ERROR_SUCCESS) {
            result.failures.push_back(ZfoRenameFailure{ older.path, "duplicateRemoveFailed", error });
            return false;
        }
        older.removed = true;
        older.keeper = keeperIndex;
        return true;
    } catch (const std::runtime_error& error) {
        result.failures.push_back(ZfoRenameFailure{ older.path, error.what() });
        return false;
    }
}

/// Resolves checksum matches against earlier surviving files, preferring the latest envelope timestamp.
static void DeduplicateCandidate(std::vector<ZfoRenameCandidate>& candidates, size_t currentIndex,
        const std::vector<size_t>& group, HANDLE currentFile, ZfoRenameResult& result) {
    ZfoRenameCandidate& current = candidates[currentIndex];
    bool uncertain = false;
    for (size_t index : group) {
        ZfoRenameCandidate& previous = candidates[index];
        if (previous.removed
                || previous.direction != current.direction
                || previous.checksum != current.checksum) {
            continue;
        }
        if (!previous.canDeduplicate || !current.canDeduplicate) {
            uncertain = true;
            continue;
        }
        bool newer = current.timestamp > previous.timestamp;
        if (current.timestamp == previous.timestamp) {
            newer = current.canonical && !previous.canonical;
        }
        if (newer) {
            DeleteCandidate(previous, current, currentIndex, nullptr, currentFile, result);
        } else if (DeleteCandidate(current, previous, index, currentFile, nullptr, result)) {
            return;
        }
    }
    if (uncertain) {
        result.failures.push_back(ZfoRenameFailure{ current.path, "duplicateUncertain" });
    }
}

/// Renames one surviving file immediately, reserving room for its extension and collision suffix.
static void RenameCandidate(ZfoRenameCandidate& candidate, HANDLE file, ZfoRenameResult& result) {
    if (candidate.removed || candidate.stem.empty()) {
        return;
    }
    const std::wstring& extension = candidate.extension;
    size_t suffix = 0;
    while(true) {
        std::wstring number;
        if (suffix) {
            number = L"[" + std::to_wstring(suffix) + L"]";
        }
        std::wstring stem = candidate.name.Stem(number.size() + extension.size());
        if (stem.empty()) {
            candidate.renameFailed = true;
            result.failures.push_back(ZfoRenameFailure{
                candidate.path, "renameFailed", ERROR_FILENAME_EXCED_RANGE });
            return;
        }
        std::filesystem::path destination = candidate.path.parent_path() / (stem + number + extension);
        if (destination == candidate.path) {
            return;
        }
        std::filesystem::path destinationPath = FileSystemPath(destination);
        size_t pathLength = destinationPath.native().size() * sizeof(wchar_t);
        std::vector<BYTE> buffer(offsetof(FILE_RENAME_INFO, FileName) + pathLength + sizeof(wchar_t));
        FILE_RENAME_INFO* rename = reinterpret_cast<FILE_RENAME_INFO*>(buffer.data());
        rename->ReplaceIfExists = FALSE;
        rename->RootDirectory = nullptr;
        rename->FileNameLength = static_cast<DWORD>(pathLength);
        memcpy(rename->FileName, destinationPath.c_str(), pathLength);
        if (SetFileInformationByHandle(file, FileRenameInfo, rename, static_cast<DWORD>(buffer.size()))) {
            candidate.path = std::move(destination);
            return;
        }
        DWORD error = GetLastError();
        if (error != ERROR_ALREADY_EXISTS && error != ERROR_FILE_EXISTS) {
            candidate.renameFailed = true;
            result.failures.push_back(ZfoRenameFailure{ candidate.path, "renameFailed", error });
            return;
        }
        ++suffix;
    }
}

/// Reports final paths after intermediate renames and chains of newer duplicate envelopes.
static void CollectRenameResults(const std::vector<ZfoRenameCandidate>& candidates, ZfoRenameResult& result) {
    for (const ZfoRenameCandidate& candidate : candidates) {
        if (candidate.removed) {
            size_t keeper = candidate.keeper;
            while (candidates[keeper].removed) {
                keeper = candidates[keeper].keeper;
            }
            result.removed.push_back(ZfoFileRename{ candidate.originalPath, candidates[keeper].path });
            continue;
        }
        if (candidate.direction == MessageDirection::Unknown) {
            ++result.unknownDirection;
        }
        if (candidate.stem.empty()) {
            ++result.missingMetadata;
        } else if (candidate.path != candidate.originalPath) {
            result.renamed.push_back(ZfoFileRename{ candidate.originalPath, candidate.path });
        } else if (!candidate.renameFailed) {
            ++result.unchanged;
        }
    }
}

/// Reads only naming metadata and payload checksums, applying each file change without waiting for the batch.
/// Matches duplicates independently of CMS signatures and retains the newest readable envelope timestamp.
ZfoRenameResult RenameZfoFiles(const std::filesystem::path& folder, const std::vector<ZfoNamePart>& parts,
        UINT nameLength, AppLanguage language, wchar_t separator, bool lowercaseExtensions,
        ZfoRenameProgressHandler progress, void* context) {
    std::filesystem::path folderPath = FileSystemPath(folder);
    DWORD attributes = GetFileAttributesW(folderPath.c_str());
    if (attributes == INVALID_FILE_ATTRIBUTES || !(attributes & FILE_ATTRIBUTE_DIRECTORY)) {
        throw std::runtime_error("openFolderFailed");
    }
    ZfoRenameResult result;
    std::vector<std::filesystem::path> paths;
    CollectZfoFiles(folder, paths, result);
    std::sort(paths.begin(), paths.end());
    result.renamed.reserve(paths.size());
    result.removed.reserve(paths.size());
    result.failures.reserve(paths.size());
    std::vector<ZfoRenameCandidate> candidates;
    candidates.reserve(paths.size());
    std::map<std::wstring, std::vector<size_t>> groups;
    for (const std::filesystem::path& path : paths) {
        if (progress) {
            progress(path, context);
        }
        std::filesystem::path filePath = FileSystemPath(path);
        HANDLE rawFile = CreateFileW(filePath.c_str(), GENERIC_READ | DELETE, FILE_SHARE_READ, nullptr,
            OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, nullptr);
        if (rawFile == INVALID_HANDLE_VALUE) {
            DWORD error = GetLastError();
            const char* reason = "messageOpenFailed";
            if (error == ERROR_FILE_NOT_FOUND || error == ERROR_PATH_NOT_FOUND) {
                reason = "messageNotFound";
            }
            result.failures.push_back(ZfoRenameFailure{ path, reason, error });
            continue;
        }
        std::unique_ptr<void, decltype(&CloseHandle)> file(rawFile, CloseHandle);
        try {
            ZfoDocument document = ZfoDocument::Load(file.get(), ZfoLoadMode::Rename);
            ZfoRenameCandidate candidate;
            candidate.originalPath = path;
            candidate.path = path;
            candidate.name = ZfoFileName::FromDocument(document, parts, nameLength, language, separator);
            candidate.extension = path.extension().wstring();
            if (lowercaseExtensions) {
                CharLowerBuffW(candidate.extension.data(), static_cast<DWORD>(candidate.extension.size()));
            }
            candidate.stem = candidate.name.Stem(candidate.extension.size());
            candidate.identifier = document.identifier;
            candidate.checksum = MessageChecksum(document.messageContent);
            candidate.timestamp = document.envelopeTimestamp;
            candidate.direction = document.direction;
            candidate.keeper = candidates.size();
            candidate.canDeduplicate = document.envelopeTimestampReadable && !document.messageContent.empty();
            candidate.canonical = path.filename() == candidate.stem + candidate.extension;
            size_t current = candidates.size();
            candidates.push_back(std::move(candidate));
            std::vector<size_t>& group = groups[document.identifier];
            DeduplicateCandidate(candidates, current, group, file.get(), result);
            RenameCandidate(candidates[current], file.get(), result);
            group.push_back(current);
        } catch (const std::runtime_error& error) {
            result.failures.push_back(ZfoRenameFailure{ path, error.what() });
        }
    }
    CollectRenameResults(candidates, result);
    return result;
}

/// Appends a localized list item and stores its filename-part value as native item data.
static void InsertPart(HWND list, ZfoNamePart part, AppLanguage language) {
    const wchar_t* text = GetLocalizedText(language, PartCaptions[static_cast<int>(part)]);
    LRESULT index = SendMessageW(list, LB_ADDSTRING, 0, reinterpret_cast<LPARAM>(text));
    if (index == LB_ERR
            || index == LB_ERRSPACE
            || SendMessageW(list, LB_SETITEMDATA, index, static_cast<LPARAM>(part)) == LB_ERR) {
        throw std::bad_alloc();
    }
}

/// Waits for an active worker before releasing its thread handle.
RenameForm::~RenameForm() {
    if (worker) {
        WaitForSingleObject(worker, INFINITE);
        CloseHandle(worker);
    }
}

/// Opens the modal naming tool with committed settings and session-only form placement.
void RenameForm::Show(MainForm& main, HINSTANCE instance, AppSettings& preferences, PersistWindowState& state,
        AppLanguage selectedLanguage) {
    viewer = &main;
    settings = &preferences;
    language = selectedLanguage;
    placement = &state;
    parts = preferences.renameParts;
    separator = preferences.renameSeparator;
    placement->SetSavingOptions(PersistWindowStateSavingOptions::None);
    placement->SetDetectionOptions(WindowDetectionOptions::NoDetection);
    placement->SetUseWindowsDefaultLocation(false);
    DLGTEMPLATE* definition = LoadSystemDialogTemplate(instance, IDD_RENAME, main.GetWindow());
    if (!definition) {
        throw std::runtime_error("unexpectedError");
    }
    INT_PTR shown = DialogBoxIndirectParamW(instance, definition, main.GetWindow(), DialogProc,
        reinterpret_cast<LPARAM>(this));
    HeapFree(GetProcessHeap(), 0, definition);
    if (shown == -1) {
        throw std::runtime_error("unexpectedError");
    }
}

/// Localizes controls, restores the selected parts and applies native Preferences styling.
void RenameForm::Initialize() {
    SetWindowTextW(window, GetLocalizedText(language, TXT_RENAME_DELIVERY_TITLE));
    SetDlgItemTextW(window, IDC_RENAME_FOLDER_LABEL, GetLocalizedText(language, TXT_RENAME_FOLDER));
    SetDlgItemTextW(window, IDC_RENAME_BROWSE, GetLocalizedText(language, TXT_RENAME_BROWSE));
    SetDlgItemTextW(window, IDC_RENAME_AVAILABLE_LABEL, GetLocalizedText(language, TXT_RENAME_AVAILABLE));
    SetDlgItemTextW(window, IDC_RENAME_SELECTED_LABEL, GetLocalizedText(language, TXT_RENAME_SELECTED));
    SetDlgItemTextW(window, IDC_RENAME_PREVIEW_LABEL, GetLocalizedText(language, TXT_RENAME_PREVIEW));
    SetDlgItemTextW(window, IDC_RENAME_NOTICE, GetLocalizedText(language, TXT_RENAME_NOTICE));
    SetStatusText(GetLocalizedText(language, TXT_READY));
    SetDlgItemTextW(window, IDOK, GetLocalizedText(language, TXT_RENAME_CONVERT));
    SetDlgItemTextW(window, IDCANCEL, GetLocalizedText(language, TXT_CLOSE));
    SetDlgItemTextW(window, IDC_RENAME_FOLDER, settings->renameFolder.c_str());
    if (!InstallSelectionEditHandler(GetDlgItem(window, IDC_RENAME_FOLDER))
            || !InstallSelectionEditHandler(GetDlgItem(window, IDC_RENAME_PREVIEW))) {
        throw std::runtime_error("unexpectedError");
    }
    SetDlgItemTextW(window, IDC_RENAME_SEPARATOR_GROUP, GetLocalizedText(language, TXT_RENAME_SEPARATOR));
    SetDlgItemTextW(window, IDC_RENAME_SPACE, GetLocalizedText(language, TXT_RENAME_SPACE));
    SetDlgItemTextW(window, IDC_RENAME_HYPHEN, GetLocalizedText(language, TXT_RENAME_HYPHEN));
    SetDlgItemTextW(window, IDC_RENAME_UNDERSCORE, GetLocalizedText(language, TXT_RENAME_UNDERSCORE));
    int choice = IDC_RENAME_SPACE;
    if (separator == L'-') {
        choice = IDC_RENAME_HYPHEN;
    } else if (separator == L'_') {
        choice = IDC_RENAME_UNDERSCORE;
    }
    CheckRadioButton(window, IDC_RENAME_SPACE, IDC_RENAME_UNDERSCORE, choice);
    UpdateWindowIcons(window, IDI_ZFOVIEWER);
    RebuildLists(0);
    ApplyStyle(false);
    if (!placement->Attach(window, "RenameForm")) {
        throw std::runtime_error("unexpectedError");
    }
}

/// Applies the system dialog font, maintains its ownership and refreshes the control layout.
void RenameForm::ApplyStyle(bool updateUi) {
    HFONT next;
    if (updateUi) {
        next = CreateSystemDialogFont(window);
    } else {
        next = reinterpret_cast<HFONT>(SendMessageW(window, WM_GETFONT, 0, 0));
    }
    if (!next) {
        return;
    }
    if (updateUi) {
        SendMessageW(window, WM_SETFONT, reinterpret_cast<WPARAM>(next), FALSE);
        for (HWND child = GetWindow(window, GW_CHILD); child; child = GetWindow(child, GW_HWNDNEXT)) {
            SendMessageW(child, WM_SETFONT, reinterpret_cast<WPARAM>(next), TRUE);
        }
    }
    if (ownsFont && font != next) {
        DeleteObject(font);
    }
    ownsFont = updateUi || ownsFont && font == next;
    font = next;
    LayoutControls();
}

/// Arranges compact, baseline-aligned controls with at most eight complete native list rows.
void RenameForm::LayoutControls() const {
    SIZE margin = DialogUnits(font, 8, 8);
    SIZE gap = DialogUnits(font, 6, 6);
    int rowGap = DialogUnits(font, 0, 1).cy;
    SIZE button = DialogButtonSize(GetDlgItem(window, IDOK), IDD_RENAME);
    SIZE close = DialogButtonSize(GetDlgItem(window, IDCANCEL), IDD_RENAME);
    button.cx = std::max(button.cx, close.cx);
    SIZE browse = DialogButtonSize(GetDlgItem(window, IDC_RENAME_BROWSE), IDD_RENAME);
    browse.cy = button.cy;
    RECT bounds{};
    RECT client{};
    GetWindowRect(window, &bounds);
    GetClientRect(window, &client);
    RECT work = WindowWorkArea(bounds);
    int frameWidth = bounds.right - bounds.left - client.right;
    int frameHeight = bounds.bottom - bounds.top - client.bottom;
    int width = std::min(DialogUnits(font, 340, 0).cx, work.right - work.left - frameWidth);
    int right = width - margin.cx;
    int labelWidth = DialogUnits(font, 48, 0).cx;
    UpdateEditMetrics(GetDlgItem(window, IDC_RENAME_FOLDER));
    UpdateEditMetrics(GetDlgItem(window, IDC_RENAME_PREVIEW));
    RECT edit = ControlRect(GetDlgItem(window, IDC_RENAME_FOLDER), window);
    int editHeight = edit.bottom - edit.top;
    int rowHeight = std::max(static_cast<int>(button.cy), editHeight);
    TEXTMETRICW metrics{};
    if (!ReadControlMetrics(GetDlgItem(window, IDC_RENAME_FOLDER_LABEL), &metrics)) {
        throw std::runtime_error("fontFailed");
    }
    int textHeight = metrics.tmHeight;
    int y = margin.cy;
    PlaceControl(GetDlgItem(window, IDC_RENAME_FOLDER_LABEL), margin.cx, y, labelWidth, textHeight);
    PlaceControl(GetDlgItem(window, IDC_RENAME_FOLDER), margin.cx + labelWidth + gap.cx, y,
        right - browse.cx - 2 * gap.cx - margin.cx - labelWidth, editHeight);
    PlaceControl(GetDlgItem(window, IDC_RENAME_BROWSE), right - browse.cx, y, browse.cx, browse.cy);
    AlignControlBaseline(GetDlgItem(window, IDC_RENAME_FOLDER_LABEL), GetDlgItem(window, IDC_RENAME_FOLDER));
    AlignControlBaseline(GetDlgItem(window, IDC_RENAME_BROWSE), GetDlgItem(window, IDC_RENAME_FOLDER));
    y += rowHeight + gap.cy;
    int arrowWidth = DialogUnits(font, 20, 0).cx;
    int columnWidth = (width - 2 * margin.cx - 2 * arrowWidth - 4 * gap.cx) / 2;
    int arrows = margin.cx + columnWidth + gap.cx;
    int selected = arrows + arrowWidth + gap.cx;
    int reorder = selected + columnWidth + gap.cx;
    PlaceControl(GetDlgItem(window, IDC_RENAME_AVAILABLE_LABEL), margin.cx, y, columnWidth, textHeight);
    PlaceControl(GetDlgItem(window, IDC_RENAME_SELECTED_LABEL), selected, y, columnWidth, textHeight);
    AlignControlBaseline(GetDlgItem(window, IDC_RENAME_SELECTED_LABEL),
        GetDlgItem(window, IDC_RENAME_AVAILABLE_LABEL));
    y += textHeight + rowGap;
    int groupHeight = textHeight + rowHeight + gap.cy;
    HWND status = GetDlgItem(window, IDC_RENAME_STATUS);
    SendMessageW(status, WM_SIZE, 0, 0);
    RECT statusBounds = ControlRect(status, window);
    int statusHeight = statusBounds.bottom - statusBounds.top;
    int remainder = groupHeight + rowHeight + button.cy + textHeight + 3 * gap.cy
        + 2 * rowGap + margin.cy + statusHeight;
    int available = work.bottom - work.top - frameHeight - y - remainder;
    HWND measuredList = GetDlgItem(window, IDC_RENAME_SELECTED);
    int itemHeight = static_cast<int>(SendMessageW(measuredList, LB_GETITEMHEIGHT, 0, 0));
    if (itemHeight <= 0) {
        throw std::runtime_error("fontFailed");
    }
    RECT listBounds = ControlRect(measuredList, window);
    RECT listClient{};
    GetClientRect(measuredList, &listClient);
    int listFrame = listBounds.bottom - listBounds.top - listClient.bottom;
    int rows = std::clamp((available - listFrame) / itemHeight, 1, 8);
    int listHeight = rows * itemHeight + listFrame;
    PlaceControl(GetDlgItem(window, IDC_RENAME_AVAILABLE), margin.cx, y, columnWidth, listHeight);
    PlaceControl(GetDlgItem(window, IDC_RENAME_SELECTED), selected, y, columnWidth, listHeight);
    int arrowsTop = y + (listHeight - 2 * button.cy - gap.cy) / 2;
    PlaceControl(GetDlgItem(window, IDC_RENAME_ADD), arrows, arrowsTop, arrowWidth, button.cy);
    PlaceControl(GetDlgItem(window, IDC_RENAME_REMOVE), arrows, arrowsTop + button.cy + gap.cy,
        arrowWidth, button.cy);
    PlaceControl(GetDlgItem(window, IDC_RENAME_UP), reorder, arrowsTop, arrowWidth, button.cy);
    PlaceControl(GetDlgItem(window, IDC_RENAME_DOWN), reorder, arrowsTop + button.cy + gap.cy,
        arrowWidth, button.cy);
    AlignControlBaseline(GetDlgItem(window, IDC_RENAME_UP), GetDlgItem(window, IDC_RENAME_ADD));
    AlignControlBaseline(GetDlgItem(window, IDC_RENAME_DOWN), GetDlgItem(window, IDC_RENAME_REMOVE));
    y += listHeight + rowGap;
    PlaceControl(GetDlgItem(window, IDC_RENAME_SEPARATOR_GROUP), margin.cx, y,
        right - margin.cx, groupHeight);
    int radioLeft = margin.cx + gap.cx;
    const int radios[] = { IDC_RENAME_SPACE, IDC_RENAME_HYPHEN, IDC_RENAME_UNDERSCORE };
    SIZE radioSize = PreferredButtonSize(GetDlgItem(window, IDC_RENAME_SPACE), SIZE{ 0, button.cy });
    SIZE hyphenSize = PreferredButtonSize(GetDlgItem(window, IDC_RENAME_HYPHEN), SIZE{ 0, button.cy });
    radioSize.cx = std::max(radioSize.cx, hyphenSize.cx);
    radioSize.cy = std::max(radioSize.cy, hyphenSize.cy);
    for (int id : radios) {
        HWND radio = GetDlgItem(window, id);
        int radioWidth = radioSize.cx;
        if (id == IDC_RENAME_UNDERSCORE) {
            radioWidth = right - gap.cx - radioLeft;
        }
        PlaceControl(radio, radioLeft, y + textHeight + rowGap, radioWidth, radioSize.cy);
        AlignControlBaseline(radio, GetDlgItem(window, IDC_RENAME_SPACE));
        radioLeft += radioSize.cx + 2 * gap.cx;
    }
    y += groupHeight + gap.cy;
    PlaceControl(GetDlgItem(window, IDC_RENAME_PREVIEW_LABEL), margin.cx, y, labelWidth, textHeight);
    PlaceControl(GetDlgItem(window, IDC_RENAME_PREVIEW), margin.cx + labelWidth + gap.cx, y,
        right - margin.cx - labelWidth - gap.cx, editHeight);
    AlignControlBaseline(GetDlgItem(window, IDC_RENAME_PREVIEW_LABEL),
        GetDlgItem(window, IDC_RENAME_PREVIEW));
    y += rowHeight + rowGap;
    PlaceControl(GetDlgItem(window, IDC_RENAME_NOTICE), margin.cx, y, right - margin.cx, textHeight);
    y += textHeight + gap.cy;
    PlaceControl(GetDlgItem(window, IDOK), right - 2 * button.cx - gap.cx, y, button.cx, button.cy);
    PlaceControl(GetDlgItem(window, IDCANCEL), right - button.cx, y, button.cx, button.cy);
    AlignControlBaseline(GetDlgItem(window, IDCANCEL), GetDlgItem(window, IDOK));
    int height = y + button.cy + margin.cy + statusHeight + frameHeight;
    SetWindowPos(window, nullptr, 0, 0, width + frameWidth, height,
        SWP_NOMOVE | SWP_NOZORDER | SWP_NOACTIVATE);
    SendMessageW(status, WM_SIZE, 0, 0);
}

/// Selects a folder through the modern picker or classic fallback and updates the folder field.
void RenameForm::BrowseFolder() const {
    std::wstring current = GetControlText(GetDlgItem(window, IDC_RENAME_FOLDER));
    std::filesystem::path selectedFolder = ChooseFolder(window,
        GetLocalizedText(language, TXT_OPEN_FOLDER_TITLE), current.c_str());
    if (!selectedFolder.empty()) {
        SetDlgItemTextW(window, IDC_RENAME_FOLDER, selectedFolder.c_str());
    }
}

/// Repopulates available and ordered parts, restores selections and refreshes the preview.
void RenameForm::RebuildLists(int selection) {
    updating = true;
    HWND available = GetDlgItem(window, IDC_RENAME_AVAILABLE);
    HWND selected = GetDlgItem(window, IDC_RENAME_SELECTED);
    int left = static_cast<int>(SendMessageW(available, LB_GETCURSEL, 0, 0));
    if (selection < 0) {
        selection = static_cast<int>(SendMessageW(selected, LB_GETCURSEL, 0, 0));
    }
    SendMessageW(available, WM_SETREDRAW, FALSE, 0);
    SendMessageW(selected, WM_SETREDRAW, FALSE, 0);
    SendMessageW(available, LB_RESETCONTENT, 0, 0);
    SendMessageW(selected, LB_RESETCONTENT, 0, 0);
    for (int value = 0; value < static_cast<int>(ZfoNamePart::Count); ++value) {
        ZfoNamePart part = static_cast<ZfoNamePart>(value);
        if (std::find(parts.begin(), parts.end(), part) == parts.end()) {
            InsertPart(available, part, language);
        }
    }
    for (ZfoNamePart part : parts) {
        InsertPart(selected, part, language);
    }
    int count = static_cast<int>(SendMessageW(available, LB_GETCOUNT, 0, 0));
    if (count) {
        SendMessageW(available, LB_SETCURSEL, std::clamp(left, 0, count - 1), 0);
    }
    if (!parts.empty()) {
        selection = std::clamp(selection, 0, static_cast<int>(parts.size()) - 1);
        SendMessageW(selected, LB_SETCURSEL, selection, 0);
    }
    SendMessageW(available, LB_SETTOPINDEX, 0, 0);
    SendMessageW(selected, LB_SETTOPINDEX, 0, 0);
    SendMessageW(available, WM_SETREDRAW, TRUE, 0);
    SendMessageW(selected, WM_SETREDRAW, TRUE, 0);
    InvalidateRect(available, nullptr, TRUE);
    InvalidateRect(selected, nullptr, TRUE);
    updating = false;
    UpdatePreview();
    UpdateButtons();
}

/// Appends the selected available part to the filename and selects its new position.
void RenameForm::AddPart() {
    HWND list = GetDlgItem(window, IDC_RENAME_AVAILABLE);
    LRESULT selection = SendMessageW(list, LB_GETCURSEL, 0, 0);
    if (selection != LB_ERR) {
        LRESULT part = SendMessageW(list, LB_GETITEMDATA, selection, 0);
        if (part == LB_ERR) {
            throw std::runtime_error("unexpectedError");
        }
        parts.push_back(static_cast<ZfoNamePart>(part));
        RebuildLists(static_cast<int>(parts.size()) - 1);
    }
}

/// Returns the selected filename part to the available list.
void RenameForm::RemovePart() {
    int selection = static_cast<int>(SendDlgItemMessageW(window, IDC_RENAME_SELECTED, LB_GETCURSEL, 0, 0));
    if (selection >= 0) {
        parts.erase(parts.begin() + selection);
        RebuildLists(selection);
    }
}

/// Moves the selected filename part by one position when the requested position exists.
void RenameForm::MovePart(int direction) {
    int selection = static_cast<int>(SendDlgItemMessageW(window, IDC_RENAME_SELECTED, LB_GETCURSEL, 0, 0));
    int next = selection + direction;
    if (selection >= 0 && next >= 0 && next < static_cast<int>(parts.size())) {
        std::swap(parts[selection], parts[next]);
        RebuildLists(next);
    }
}

/// Formats a localized example using the current parts, separator and subject-length limit.
void RenameForm::UpdatePreview() {
    ZfoDocument example;
    example.identifier = L"123456789";
    example.direction = MessageDirection::Received;
    example.subject = GetLocalizedText(language, TXT_RENAME_SAMPLE_SUBJECT);
    example.fields.push_back(ZfoField{ "dmAcceptanceTime", L"2026-12-14T17:13:00+01:00" });
    example.fields.push_back(ZfoField{ "dbIDSender", L"abc1234" });
    example.fields.push_back(ZfoField{ "dbIDRecipient", L"def5678" });
    ZfoFileName name = ZfoFileName::FromDocument(example, parts, settings->tabNameLength, language,
        separator);
    std::wstring preview = name.Stem(4);
    if (!preview.empty()) {
        preview += L".zfo";
    }
    SetDlgItemTextW(window, IDC_RENAME_PREVIEW, preview.c_str());
    SendDlgItemMessageW(window, IDC_RENAME_PREVIEW, EM_SETSEL, 0, 0);
    SendDlgItemMessageW(window, IDC_RENAME_PREVIEW, EM_SCROLLCARET, 0, 0);
}

/// Enables actions according to current selections, the folder field and worker state.
void RenameForm::UpdateButtons() {
    if (updating) {
        return;
    }
    int left = static_cast<int>(SendDlgItemMessageW(window, IDC_RENAME_AVAILABLE, LB_GETCURSEL, 0, 0));
    int right = static_cast<int>(SendDlgItemMessageW(window, IDC_RENAME_SELECTED, LB_GETCURSEL, 0, 0));
    EnableWindow(GetDlgItem(window, IDC_RENAME_ADD), !worker && left >= 0);
    EnableWindow(GetDlgItem(window, IDC_RENAME_REMOVE), !worker && right >= 0);
    EnableWindow(GetDlgItem(window, IDC_RENAME_UP), !worker && right > 0);
    EnableWindow(GetDlgItem(window, IDC_RENAME_DOWN),
        !worker && right >= 0 && right + 1 < static_cast<int>(parts.size()));
    EnableWindow(GetDlgItem(window, IDOK),
        !worker && !parts.empty() && GetWindowTextLengthW(GetDlgItem(window, IDC_RENAME_FOLDER)) > 0);
}

/// Locks configuration and Close commands while the conversion worker runs.
void RenameForm::SetBusy(bool busy) {
    const int controls[] = {
        IDC_RENAME_FOLDER,
        IDC_RENAME_BROWSE,
        IDC_RENAME_AVAILABLE,
        IDC_RENAME_SELECTED,
        IDC_RENAME_SPACE,
        IDC_RENAME_HYPHEN,
        IDC_RENAME_UNDERSCORE,
        IDCANCEL
    };
    for (int id : controls) {
        EnableWindow(GetDlgItem(window, id), !busy);
    }
    HMENU menu = GetSystemMenu(window, FALSE);
    EnableMenuItem(menu, SC_CLOSE, MF_BYCOMMAND | (busy ? MF_GRAYED : MF_ENABLED));
    DrawMenuBar(window);
    UpdateButtons();
}

/// Commits naming preferences, preserving the folder unless changed input names an existing directory.
void RenameForm::SaveConfiguration() {
    settings->renameParts = parts;
    std::wstring selectedFolder = GetControlText(GetDlgItem(window, IDC_RENAME_FOLDER));
    if (selectedFolder != settings->renameFolder) {
        std::filesystem::path selectedPath = FileSystemPath(selectedFolder);
        DWORD attributes = GetFileAttributesW(selectedPath.c_str());
        if (attributes != INVALID_FILE_ATTRIBUTES && attributes & FILE_ATTRIBUTE_DIRECTORY) {
            settings->renameFolder = std::filesystem::absolute(selectedFolder).lexically_normal().wstring();
        }
    }
    settings->renameSeparator = separator;
    if (!SaveSettings(*settings)) {
        throw std::runtime_error("settingsFailed");
    }
}

/// Validates the folder, saves configuration and starts conversion with stable worker inputs.
void RenameForm::Start() {
    if (worker || parts.empty()) {
        return;
    }
    folder = GetControlText(GetDlgItem(window, IDC_RENAME_FOLDER));
    std::filesystem::path folderPath = FileSystemPath(folder);
    DWORD attributes = GetFileAttributesW(folderPath.c_str());
    if (attributes == INVALID_FILE_ATTRIBUTES || !(attributes & FILE_ATTRIBUTE_DIRECTORY)) {
        throw std::runtime_error("openFolderFailed");
    }
    folder = std::filesystem::absolute(folder).lexically_normal();
    SetDlgItemTextW(window, IDC_RENAME_FOLDER, folder.c_str());
    SaveConfiguration();
    nameLength = settings->tabNameLength;
    lowercaseExtensions = settings->lowercaseExtensions;
    result = {};
    error.clear();
    if (!SetTimer(window, RenameTimer, 100, nullptr)) {
        throw std::runtime_error("unexpectedError");
    }
    worker = CreateThread(nullptr, 0, Convert, this, 0, nullptr);
    if (!worker) {
        KillTimer(window, RenameTimer);
        throw std::runtime_error("unexpectedError");
    }
    SetBusy(true);
}

/// Runs conversion on a COM-initialized worker and records its result or failure for the UI thread.
DWORD WINAPI RenameForm::Convert(void* parameter) {
    RenameForm* form = static_cast<RenameForm*>(parameter);
    HRESULT initialized = CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
    if (FAILED(initialized)) {
        form->error = "unexpectedError";
        return 1;
    }
    try {
        form->result = RenameZfoFiles(form->folder, form->parts, form->nameLength,
            form->language, form->separator, form->lowercaseExtensions, RecordCurrentPath, form);
    } catch (const std::exception& error) {
        form->error = error.what();
    }
    CoUninitialize();
    if (form->error.empty()) {
        return 0;
    }
    return 1;
}

/// Releases the finished worker, updates open document paths and reports the conversion result.
void RenameForm::Complete() {
    KillTimer(window, RenameTimer);
    CloseHandle(worker);
    worker = nullptr;
    SetBusy(false);
    viewer->ApplyRenamedFiles(result);
    if (!error.empty()) {
        ReportError(error.c_str());
    } else {
        ShowResult();
    }
}

/// Displays a localized error in the status bar without interrupting the dialog.
void RenameForm::ReportError(const char* key) const {
    SetStatusText(LocalizedErrorText(language, key));
}

/// Sets native status text and its complete tooltip.
void RenameForm::SetStatusText(const wchar_t* text, const wchar_t* detail) const {
    HWND status = GetDlgItem(window, IDC_RENAME_STATUS);
    SendMessageW(status, SB_SETTEXTW, 0, reinterpret_cast<LPARAM>(text));
    SendMessageW(status, SB_SETTIPTEXTW, 0, reinterpret_cast<LPARAM>(detail ? detail : text));
}

/// Publishes a source path for the UI timer without calling UI code from the worker.
void RenameForm::RecordCurrentPath(const std::filesystem::path& path, void* context) {
    RenameForm* form = static_cast<RenameForm*>(context);
    std::filesystem::path current = path;
    AcquireSRWLockExclusive(&form->progressLock);
    form->currentPath.swap(current);
    ReleaseSRWLockExclusive(&form->progressLock);
}

/// Shows the current worker path using the existing native path-caption formatter.
void RenameForm::UpdateCurrentPath() {
    std::filesystem::path path;
    AcquireSRWLockExclusive(&progressLock);
    try {
        path = currentPath;
    } catch (...) {
        ReleaseSRWLockExclusive(&progressLock);
        throw;
    }
    ReleaseSRWLockExclusive(&progressLock);
    HWND status = GetDlgItem(window, IDC_RENAME_STATUS);
    HDC dc = GetDC(status);
    if (!dc) {
        return;
    }
    HFONT statusFont = reinterpret_cast<HFONT>(SendMessageW(status, WM_GETFONT, 0, 0));
    HGDIOBJ previous = SelectObject(dc, statusFont);
    RECT bounds{};
    int borders[3]{};
    GetClientRect(status, &bounds);
    SendMessageW(status, SB_GETBORDERS, 0, reinterpret_cast<LPARAM>(borders));
    wchar_t caption[MAX_PATH + 4];
    FormatPathCaption(dc, path.c_str(), bounds.right - 2 * borders[0] - 2 * borders[2],
        caption, ARRAYSIZE(caption));
    SelectObject(dc, previous);
    ReleaseDC(status, dc);
    SetStatusText(caption, path.c_str());
}

/// Displays result counts in the status bar and warns only about file failures.
void RenameForm::ShowResult() {
    wchar_t summary[1024];
    swprintf_s(summary, GetLocalizedText(language, TXT_RENAME_DELIVERY_SUMMARY),
        result.renamed.size(), result.removed.size(), result.unchanged, result.missingMetadata,
        result.unknownDirection, result.failures.size());
    SetStatusText(summary);
    if (result.failures.empty()) {
        return;
    }
    std::wstring text;
    for (const ZfoRenameFailure& failure : result.failures) {
        if (!text.empty()) {
            text += L"\n\n";
        }
        text += failure.path.wstring() + L"\n";
        text += LocalizedErrorText(language, failure.reason);
        if (failure.error != ERROR_SUCCESS) {
            wchar_t detail[1024];
            if (FormatMessageW(FORMAT_MESSAGE_FROM_SYSTEM | FORMAT_MESSAGE_IGNORE_INSERTS, nullptr,
                    failure.error, 0, detail, ARRAYSIZE(detail), nullptr)) {
                text += L"\n";
                text += detail;
            } else {
                text += L" (" + std::to_wstring(failure.error) + L")";
            }
        }
    }
    MessageBoxW(window, text.c_str(), GetLocalizedText(language, TXT_RENAME_DELIVERY_TITLE),
        MB_OK | MB_ICONWARNING);
}

/// Routes native dialog events and prevents closing or configuration changes during conversion.
INT_PTR CALLBACK RenameForm::DialogProc(HWND window, UINT message, WPARAM wParam, LPARAM lParam) {
    RenameForm* form = reinterpret_cast<RenameForm*>(GetWindowLongPtrW(window, DWLP_USER));
    if (message == WM_INITDIALOG) {
        form = reinterpret_cast<RenameForm*>(lParam);
        form->window = window;
        SetWindowLongPtrW(window, DWLP_USER, reinterpret_cast<LONG_PTR>(form));
    }
    if (!form) {
        return FALSE;
    }
    if (message == WM_HELP) {
        SendMessageW(form->viewer->GetWindow(), WM_HELP, wParam, lParam);
        return TRUE;
    }
    try {
        if (message == WM_INITDIALOG) {
            form->Initialize();
            return TRUE;
        }
        if (message == WM_TIMER && wParam == RenameTimer) {
            if (form->worker && WaitForSingleObject(form->worker, 0) == WAIT_OBJECT_0) {
                form->Complete();
            } else if (form->worker) {
                form->UpdateCurrentPath();
            }
            return TRUE;
        }
        if (message == WM_CLOSE
                || message == WM_COMMAND && LOWORD(wParam) == IDCANCEL) {
            if (!form->worker) {
                try {
                    form->SaveConfiguration();
                } catch (const std::exception& error) {
                    form->ReportError(error.what());
                }
                EndDialog(window, IDCANCEL);
            }
            return TRUE;
        }
        if (message == WM_SYSCOMMAND && (wParam & 0xFFF0) == SC_CLOSE && form->worker) {
            return TRUE;
        }
        if (message == WM_NCDESTROY) {
            ClearWindowIcons(window);
            if (form->ownsFont) {
                DeleteObject(form->font);
            }
            form->font = nullptr;
            form->ownsFont = false;
            form->window = nullptr;
            return FALSE;
        }
        if (message == WM_DPICHANGED) {
            PostMessageW(window, RenameDpiChangedMessage, 0, 0);
            return FALSE;
        }
        if (message == RenameDpiChangedMessage) {
            form->ApplyStyle(false);
            return TRUE;
        }
        if (message == WM_SETTINGCHANGE || message == WM_THEMECHANGED) {
            form->ApplyStyle();
            return FALSE;
        }
        if (message == WM_COMMAND) {
            UINT control = LOWORD(wParam);
            UINT notification = HIWORD(wParam);
            if (control == IDC_RENAME_AVAILABLE || control == IDC_RENAME_SELECTED) {
                if (notification == LBN_SELCHANGE) {
                    form->UpdateButtons();
                } else if (notification == LBN_DBLCLK && !form->worker) {
                    if (control == IDC_RENAME_AVAILABLE) {
                        form->AddPart();
                    } else {
                        form->RemovePart();
                    }
                }
                return TRUE;
            }
            if (HIWORD(wParam) == EN_CHANGE && LOWORD(wParam) == IDC_RENAME_FOLDER) {
                form->UpdateButtons();
            }
            if (form->worker) {
                return TRUE;
            }
            switch (LOWORD(wParam)) {
                case IDC_RENAME_BROWSE:
                    form->BrowseFolder();
                    break;
                case IDC_RENAME_ADD:
                    form->AddPart();
                    break;
                case IDC_RENAME_REMOVE:
                    form->RemovePart();
                    break;
                case IDC_RENAME_UP:
                    form->MovePart(-1);
                    break;
                case IDC_RENAME_DOWN:
                    form->MovePart(1);
                    break;
                case IDC_RENAME_SPACE:
                case IDC_RENAME_HYPHEN:
                case IDC_RENAME_UNDERSCORE:
                    form->separator = L' ';
                    if (LOWORD(wParam) == IDC_RENAME_HYPHEN) {
                        form->separator = L'-';
                    } else if (LOWORD(wParam) == IDC_RENAME_UNDERSCORE) {
                        form->separator = L'_';
                    }
                    form->UpdatePreview();
                    break;
                case IDOK:
                    form->Start();
                    break;
            }
            return TRUE;
        }
    } catch (const std::exception& error) {
        form->ReportError(error.what());
        if (message == WM_INITDIALOG) {
            EndDialog(window, -1);
        }
        return TRUE;
    }
    return FALSE;
}
