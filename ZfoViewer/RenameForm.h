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

#pragma once

#include "ZfoViewer.h"

/// Relates a renamed or removed source path to its surviving destination.
struct ZfoFileRename {
    std::filesystem::path source;
    std::filesystem::path destination;
};

/// Records the affected file, localized error key and optional Win32 error.
struct ZfoRenameFailure {
    std::filesystem::path path;
    std::string reason;
    DWORD error = ERROR_SUCCESS;
};

/// Collects path changes, failures and counts for the modal tool and open documents.
struct ZfoRenameResult {
    /// Completed moves and removals, including the final surviving path for each removed duplicate.
    std::vector<ZfoFileRename> renamed;
    std::vector<ZfoFileRename> removed;

    /// Per-file failures retained without interrupting processing of the other files.
    std::vector<ZfoRenameFailure> failures;

    /// Unchanged names, files missing selected metadata and files with no known XML direction.
    size_t unchanged = 0;
    size_t missingMetadata = 0;
    size_t unknownDirection = 0;
};

/// Reports the source path immediately before processing each file.
using ZfoRenameProgressHandler = void (*)(const std::filesystem::path& path, void* context);

/// Processes the ZFO directory tree, retains the newest equivalent envelope and avoids name collisions.
ZfoRenameResult RenameZfoFiles(const std::filesystem::path& folder, const std::vector<ZfoNamePart>& parts,
    UINT nameLength, AppLanguage language, wchar_t separator, bool lowercaseExtensions,
    ZfoRenameProgressHandler progress = nullptr, void* context = nullptr);

class ZfoDocument;

/// Builds ordered filename components from message XML without using the original name.
class ZfoFileName {

public:
    /// Builds selected parts from XML; missing required delivery or mailbox metadata yields no name.
    /// Converts the subject to ASCII; only that part may shrink to fit the complete configured filename.
    static ZfoFileName FromDocument(const ZfoDocument& document, const std::vector<ZfoNamePart>& parts,
        UINT nameLength, AppLanguage language, wchar_t separator);

    /// Reserves extension and collision-suffix characters within the configured complete filename limit.
    std::wstring Stem(size_t reservedLength) const;

private:
    /// Ordered component values and separator; subjectIndex identifies the only value allowed to shrink.
    std::vector<std::wstring> values;
    wchar_t separator = L' ';
    UINT nameLength = 80;
    size_t subjectIndex = std::wstring::npos;
};

class MainForm;

/// Owns the modal filename builder, persisted configuration and background conversion.
class RenameForm {

public:
    /// Waits for an active worker before releasing its thread handle.
    ~RenameForm();

    /// Opens the modal naming tool with committed settings and session-only form placement.
    void Show(MainForm& viewer, HINSTANCE instance, AppSettings& settings, PersistWindowState& placement,
        AppLanguage language);

private:
    /// Native dialog, current control font and conversion thread handle.
    HWND window = nullptr;
    HFONT font = nullptr;
    HANDLE worker = nullptr;

    /// Borrowed application settings, document owner and session placement controller.
    MainForm* viewer = nullptr;
    AppSettings* settings = nullptr;
    PersistWindowState* placement = nullptr;

    /// Applied language, font ownership and suppression of notifications while lists are rebuilt.
    AppLanguage language = LANG_EN_US;
    bool ownsFont = false;
    bool updating = false;

    /// Current naming configuration and complete filename-length limit held stable during conversion.
    std::vector<ZfoNamePart> parts;
    std::filesystem::path folder;
    UINT nameLength = 80;
    wchar_t separator = L' ';
    bool lowercaseExtensions = true;

    /// Worker output, consumed by the UI thread only after the worker handle signals completion.
    ZfoRenameResult result;
    std::string error;

    /// Current source path shared with the worker; the UI timer reads it under the same lock.
    SRWLOCK progressLock = SRWLOCK_INIT;
    std::filesystem::path currentPath;

    /// Localizes controls, restores the selected parts and applies native Preferences styling.
    void Initialize();

    /// Applies the system dialog font, maintains its ownership and refreshes the control layout.
    void ApplyStyle(bool updateUi = true);

    /// Arranges compact, baseline-aligned controls with at most eight complete native list rows.
    void LayoutControls() const;

    /// Selects a folder through the modern picker or classic fallback and updates the folder field.
    void BrowseFolder() const;

    /// Repopulates available and ordered parts, restores selections and refreshes the preview.
    void RebuildLists(int selection = -1);

    /// Appends the selected available part to the filename and selects its new position.
    void AddPart();

    /// Returns the selected filename part to the available list.
    void RemovePart();

    /// Moves the selected filename part by one position when the requested position exists.
    void MovePart(int direction);

    /// Formats a localized example using the current parts, separator and subject-length limit.
    void UpdatePreview();

    /// Enables actions according to current selections, the folder field and worker state.
    void UpdateButtons();

    /// Locks configuration and Close commands while the conversion worker runs.
    void SetBusy(bool busy);

    /// Commits naming preferences, preserving the folder unless changed input names an existing directory.
    void SaveConfiguration();

    /// Validates the folder, saves configuration and starts conversion with stable worker inputs.
    void Start();

    /// Releases the finished worker, updates open document paths and reports the conversion result.
    void Complete();

    /// Displays result counts in the status bar and warns only about file failures.
    void ShowResult();

    /// Displays a localized error in the status bar without interrupting the dialog.
    void ReportError(const char* key) const;

    /// Sets native status text and its complete tooltip.
    void SetStatusText(const wchar_t* text, const wchar_t* detail = nullptr) const;

    /// Shows the current worker path using the existing native path-caption formatter.
    void UpdateCurrentPath();

    /// Publishes a source path for the UI timer without calling UI code from the worker.
    static void RecordCurrentPath(const std::filesystem::path& path, void* context);

    /// Runs conversion on a COM-initialized worker and records its result or failure for the UI thread.
    static DWORD WINAPI Convert(void* parameter);

    /// Routes native dialog events and prevents closing or configuration changes during conversion.
    static INT_PTR CALLBACK DialogProc(HWND window, UINT message, WPARAM wParam, LPARAM lParam);
};
