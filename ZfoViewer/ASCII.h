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

#include <string>
#include <string_view>

/// Transliterates UTF-16 text using fixed character mappings and NFKD lookup data.
/// Fixed NFKD lookup data removes nonspacing marks and replaces unrepresentable characters with '?'.
/// Supplementary characters are processed as code units and removed. No current-culture casing is used.
class ASCII {

public:
    enum class ConversionOptions {
        Full, SafePath, SafeFileName, Alphanumeric
    };

    /// Returns true for a UTF-16 code unit in U+0000-U+007F, including control characters.
    static bool IsASCII(wchar_t character);

    /// Returns true when every UTF-16 code unit in text is ASCII; an empty input returns true.
    static bool IsASCII(std::wstring_view text);

    /// Returns true for code units in U+0400-U+052F, U+1C80-U+1C8F, U+2DE0-U+2DFF or U+A640-U+A69F.
    /// These ranges include Cyrillic combining marks.
    static bool IsCyrillic(wchar_t character);

    /// Converts one UTF-16 code unit using fixed transliteration mappings and NFKD lookup data.
    /// When preserveCyrillic is true, recognized Cyrillic code units are returned unchanged.
    /// Unknown normalized characters become '?'; selected signs and individual surrogates are removed.
    static std::wstring Convert(wchar_t character, bool preserveCyrillic = false);

    /// Transliterates UTF-16 text and applies the output character filter selected by options.
    /// Full retains ASCII controls; SafePath and SafeFileName filter invalid Windows characters.
    /// Alphanumeric retains ASCII letters and digits, using '_' for replacements.
    /// Path and file-name modes use spaces; they do not validate complete paths or reserved names.
    /// When preserveCyrillic is true, recognized Cyrillic code units are retained before filtering.
    /// Alphanumeric replaces them because it accepts only ASCII letters and digits.
    /// Unknown normalized characters yield '?'. Surrogate pairs are removed; unmatched surrogates use U+FFFD.
    /// Expansion tails use ASCII lowercase before a lowercase expansion, independently of locale.
    /// Filtering suppresses leading invalid characters and collapses replacement runs.
    /// trimReplacement removes at most one replacement character at each output edge when enabled.
    static std::wstring Convert(std::wstring_view text, ConversionOptions options = ConversionOptions::Full,
        bool preserveCyrillic = false, bool trimReplacement = true);

private:
    /// Prevents instantiation of this static utility class.
    ASCII() = delete;

    /// Returns the NFKD-derived ASCII expansion of character from the fixed lookup table.
    /// Returns an empty string for removed code units and '?' when no range matches.
    static std::wstring Normalize(wchar_t character);

    /// Converts ASCII uppercase letters after the first code unit of text to lowercase in place.
    /// Leaves the first code unit unchanged and does not depend on the current locale.
    static void LowerTail(std::wstring& text);

    /// Returns true for Windows invalid-path characters, including control characters.
    /// Checks the code unit only; complete path syntax is not validated.
    static bool IsInvalidPathCharacter(wchar_t character);

    /// Returns true for Windows invalid-file-name characters, including separators and wildcards.
    /// Includes the invalid-path character set and does not validate reserved file names.
    static bool IsInvalidFileNameCharacter(wchar_t character);
};
