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

#include "ASCII.h"
#include <iterator>

struct ASCIIRange {
    wchar_t first;
    wchar_t last;
    const wchar_t* text;
};

static constexpr ASCIIRange NORMALIZATION_RANGES[] = {
    ASCIIRange{ 0x00A0, 0x00A0, L" " },
    ASCIIRange{ 0x00A8, 0x00A8, L" " },
    ASCIIRange{ 0x00AF, 0x00AF, L" " },
    ASCIIRange{ 0x00B4, 0x00B4, L" " },
    ASCIIRange{ 0x00B8, 0x00B8, L" " },
    ASCIIRange{ 0x00BC, 0x00BC, L"1?4" },
    ASCIIRange{ 0x00BD, 0x00BD, L"1?2" },
    ASCIIRange{ 0x00BE, 0x00BE, L"3?4" },
    ASCIIRange{ 0x02B0, 0x02B0, L"h" },
    ASCIIRange{ 0x02B2, 0x02B2, L"j" },
    ASCIIRange{ 0x02B3, 0x02B3, L"r" },
    ASCIIRange{ 0x02B7, 0x02B7, L"w" },
    ASCIIRange{ 0x02B8, 0x02B8, L"y" },
    ASCIIRange{ 0x02D8, 0x02DD, L" " },
    ASCIIRange{ 0x02E1, 0x02E1, L"l" },
    ASCIIRange{ 0x02E2, 0x02E2, L"s" },
    ASCIIRange{ 0x02E3, 0x02E3, L"x" },
    ASCIIRange{ 0x0300, 0x036F, L"" },
    ASCIIRange{ 0x037A, 0x037A, L" " },
    ASCIIRange{ 0x037E, 0x037E, L";" },
    ASCIIRange{ 0x0384, 0x0385, L" " },
    ASCIIRange{ 0x0483, 0x0486, L"" },
    ASCIIRange{ 0x0587, 0x0587, L"??" },
    ASCIIRange{ 0x0591, 0x05BD, L"" },
    ASCIIRange{ 0x05BF, 0x05BF, L"" },
    ASCIIRange{ 0x05C1, 0x05C2, L"" },
    ASCIIRange{ 0x05C4, 0x05C5, L"" },
    ASCIIRange{ 0x05C7, 0x05C7, L"" },
    ASCIIRange{ 0x0610, 0x0615, L"" },
    ASCIIRange{ 0x064B, 0x065E, L"" },
    ASCIIRange{ 0x0670, 0x0670, L"" },
    ASCIIRange{ 0x0675, 0x0678, L"??" },
    ASCIIRange{ 0x06D6, 0x06DC, L"" },
    ASCIIRange{ 0x06DF, 0x06E4, L"" },
    ASCIIRange{ 0x06E7, 0x06E8, L"" },
    ASCIIRange{ 0x06EA, 0x06ED, L"" },
    ASCIIRange{ 0x0711, 0x0711, L"" },
    ASCIIRange{ 0x0730, 0x074A, L"" },
    ASCIIRange{ 0x07A6, 0x07B0, L"" },
    ASCIIRange{ 0x07EB, 0x07F3, L"" },
    ASCIIRange{ 0x0901, 0x0902, L"" },
    ASCIIRange{ 0x093C, 0x093C, L"" },
    ASCIIRange{ 0x0941, 0x0948, L"" },
    ASCIIRange{ 0x094D, 0x094D, L"" },
    ASCIIRange{ 0x0951, 0x0954, L"" },
    ASCIIRange{ 0x0962, 0x0963, L"" },
    ASCIIRange{ 0x0981, 0x0981, L"" },
    ASCIIRange{ 0x09BC, 0x09BC, L"" },
    ASCIIRange{ 0x09C1, 0x09C4, L"" },
    ASCIIRange{ 0x09CB, 0x09CC, L"??" },
    ASCIIRange{ 0x09CD, 0x09CD, L"" },
    ASCIIRange{ 0x09E2, 0x09E3, L"" },
    ASCIIRange{ 0x0A01, 0x0A02, L"" },
    ASCIIRange{ 0x0A3C, 0x0A3C, L"" },
    ASCIIRange{ 0x0A41, 0x0A42, L"" },
    ASCIIRange{ 0x0A47, 0x0A48, L"" },
    ASCIIRange{ 0x0A4B, 0x0A4D, L"" },
    ASCIIRange{ 0x0A70, 0x0A71, L"" },
    ASCIIRange{ 0x0A81, 0x0A82, L"" },
    ASCIIRange{ 0x0ABC, 0x0ABC, L"" },
    ASCIIRange{ 0x0AC1, 0x0AC5, L"" },
    ASCIIRange{ 0x0AC7, 0x0AC8, L"" },
    ASCIIRange{ 0x0ACD, 0x0ACD, L"" },
    ASCIIRange{ 0x0AE2, 0x0AE3, L"" },
    ASCIIRange{ 0x0B01, 0x0B01, L"" },
    ASCIIRange{ 0x0B3C, 0x0B3C, L"" },
    ASCIIRange{ 0x0B3F, 0x0B3F, L"" },
    ASCIIRange{ 0x0B41, 0x0B43, L"" },
    ASCIIRange{ 0x0B4B, 0x0B4C, L"??" },
    ASCIIRange{ 0x0B4D, 0x0B4D, L"" },
    ASCIIRange{ 0x0B56, 0x0B56, L"" },
    ASCIIRange{ 0x0B82, 0x0B82, L"" },
    ASCIIRange{ 0x0B94, 0x0B94, L"??" },
    ASCIIRange{ 0x0BC0, 0x0BC0, L"" },
    ASCIIRange{ 0x0BCA, 0x0BCC, L"??" },
    ASCIIRange{ 0x0BCD, 0x0BCD, L"" },
    ASCIIRange{ 0x0C3E, 0x0C40, L"" },
    ASCIIRange{ 0x0C46, 0x0C48, L"" },
    ASCIIRange{ 0x0C4A, 0x0C4D, L"" },
    ASCIIRange{ 0x0C55, 0x0C56, L"" },
    ASCIIRange{ 0x0CBC, 0x0CBC, L"" },
    ASCIIRange{ 0x0CBF, 0x0CBF, L"" },
    ASCIIRange{ 0x0CC6, 0x0CC6, L"" },
    ASCIIRange{ 0x0CCB, 0x0CCB, L"??" },
    ASCIIRange{ 0x0CCC, 0x0CCD, L"" },
    ASCIIRange{ 0x0CE2, 0x0CE3, L"" },
    ASCIIRange{ 0x0D41, 0x0D43, L"" },
    ASCIIRange{ 0x0D4A, 0x0D4C, L"??" },
    ASCIIRange{ 0x0D4D, 0x0D4D, L"" },
    ASCIIRange{ 0x0DCA, 0x0DCA, L"" },
    ASCIIRange{ 0x0DD2, 0x0DD4, L"" },
    ASCIIRange{ 0x0DD6, 0x0DD6, L"" },
    ASCIIRange{ 0x0DDC, 0x0DDE, L"??" },
    ASCIIRange{ 0x0E31, 0x0E31, L"" },
    ASCIIRange{ 0x0E34, 0x0E3A, L"" },
    ASCIIRange{ 0x0E47, 0x0E4E, L"" },
    ASCIIRange{ 0x0EB1, 0x0EB1, L"" },
    ASCIIRange{ 0x0EB4, 0x0EB9, L"" },
    ASCIIRange{ 0x0EBB, 0x0EBC, L"" },
    ASCIIRange{ 0x0EC8, 0x0ECD, L"" },
    ASCIIRange{ 0x0EDC, 0x0EDD, L"??" },
    ASCIIRange{ 0x0F18, 0x0F19, L"" },
    ASCIIRange{ 0x0F35, 0x0F35, L"" },
    ASCIIRange{ 0x0F37, 0x0F37, L"" },
    ASCIIRange{ 0x0F39, 0x0F39, L"" },
    ASCIIRange{ 0x0F71, 0x0F7E, L"" },
    ASCIIRange{ 0x0F80, 0x0F84, L"" },
    ASCIIRange{ 0x0F86, 0x0F87, L"" },
    ASCIIRange{ 0x0F90, 0x0F97, L"" },
    ASCIIRange{ 0x0F99, 0x0FBC, L"" },
    ASCIIRange{ 0x0FC6, 0x0FC6, L"" },
    ASCIIRange{ 0x102D, 0x1030, L"" },
    ASCIIRange{ 0x1032, 0x1032, L"" },
    ASCIIRange{ 0x1036, 0x1037, L"" },
    ASCIIRange{ 0x1039, 0x1039, L"" },
    ASCIIRange{ 0x1058, 0x1059, L"" },
    ASCIIRange{ 0x135F, 0x135F, L"" },
    ASCIIRange{ 0x1712, 0x1714, L"" },
    ASCIIRange{ 0x1732, 0x1734, L"" },
    ASCIIRange{ 0x1752, 0x1753, L"" },
    ASCIIRange{ 0x1772, 0x1773, L"" },
    ASCIIRange{ 0x17B7, 0x17BD, L"" },
    ASCIIRange{ 0x17C6, 0x17C6, L"" },
    ASCIIRange{ 0x17C9, 0x17D3, L"" },
    ASCIIRange{ 0x17DD, 0x17DD, L"" },
    ASCIIRange{ 0x180B, 0x180D, L"" },
    ASCIIRange{ 0x18A9, 0x18A9, L"" },
    ASCIIRange{ 0x1920, 0x1922, L"" },
    ASCIIRange{ 0x1927, 0x1928, L"" },
    ASCIIRange{ 0x1932, 0x1932, L"" },
    ASCIIRange{ 0x1939, 0x193B, L"" },
    ASCIIRange{ 0x1A17, 0x1A18, L"" },
    ASCIIRange{ 0x1B00, 0x1B03, L"" },
    ASCIIRange{ 0x1B06, 0x1B06, L"??" },
    ASCIIRange{ 0x1B08, 0x1B08, L"??" },
    ASCIIRange{ 0x1B0A, 0x1B0A, L"??" },
    ASCIIRange{ 0x1B0C, 0x1B0C, L"??" },
    ASCIIRange{ 0x1B0E, 0x1B0E, L"??" },
    ASCIIRange{ 0x1B12, 0x1B12, L"??" },
    ASCIIRange{ 0x1B34, 0x1B34, L"" },
    ASCIIRange{ 0x1B36, 0x1B3A, L"" },
    ASCIIRange{ 0x1B3C, 0x1B3C, L"" },
    ASCIIRange{ 0x1B40, 0x1B41, L"??" },
    ASCIIRange{ 0x1B42, 0x1B42, L"" },
    ASCIIRange{ 0x1B6B, 0x1B73, L"" },
    ASCIIRange{ 0x1D2C, 0x1D2C, L"A" },
    ASCIIRange{ 0x1D2E, 0x1D2E, L"B" },
    ASCIIRange{ 0x1D30, 0x1D30, L"D" },
    ASCIIRange{ 0x1D31, 0x1D31, L"E" },
    ASCIIRange{ 0x1D33, 0x1D33, L"G" },
    ASCIIRange{ 0x1D34, 0x1D34, L"H" },
    ASCIIRange{ 0x1D35, 0x1D35, L"I" },
    ASCIIRange{ 0x1D36, 0x1D36, L"J" },
    ASCIIRange{ 0x1D37, 0x1D37, L"K" },
    ASCIIRange{ 0x1D38, 0x1D38, L"L" },
    ASCIIRange{ 0x1D39, 0x1D39, L"M" },
    ASCIIRange{ 0x1D3A, 0x1D3A, L"N" },
    ASCIIRange{ 0x1D3C, 0x1D3C, L"O" },
    ASCIIRange{ 0x1D3E, 0x1D3E, L"P" },
    ASCIIRange{ 0x1D3F, 0x1D3F, L"R" },
    ASCIIRange{ 0x1D40, 0x1D40, L"T" },
    ASCIIRange{ 0x1D41, 0x1D41, L"U" },
    ASCIIRange{ 0x1D42, 0x1D42, L"W" },
    ASCIIRange{ 0x1D43, 0x1D43, L"a" },
    ASCIIRange{ 0x1D47, 0x1D47, L"b" },
    ASCIIRange{ 0x1D48, 0x1D48, L"d" },
    ASCIIRange{ 0x1D49, 0x1D49, L"e" },
    ASCIIRange{ 0x1D4D, 0x1D4D, L"g" },
    ASCIIRange{ 0x1D4F, 0x1D4F, L"k" },
    ASCIIRange{ 0x1D50, 0x1D50, L"m" },
    ASCIIRange{ 0x1D52, 0x1D52, L"o" },
    ASCIIRange{ 0x1D56, 0x1D56, L"p" },
    ASCIIRange{ 0x1D57, 0x1D57, L"t" },
    ASCIIRange{ 0x1D58, 0x1D58, L"u" },
    ASCIIRange{ 0x1D5B, 0x1D5B, L"v" },
    ASCIIRange{ 0x1D9C, 0x1D9C, L"c" },
    ASCIIRange{ 0x1DA0, 0x1DA0, L"f" },
    ASCIIRange{ 0x1DBB, 0x1DBB, L"z" },
    ASCIIRange{ 0x1DC0, 0x1DCA, L"" },
    ASCIIRange{ 0x1DFE, 0x1DFF, L"" },
    ASCIIRange{ 0x1FBD, 0x1FBD, L" " },
    ASCIIRange{ 0x1FBF, 0x1FC1, L" " },
    ASCIIRange{ 0x1FCD, 0x1FCF, L" " },
    ASCIIRange{ 0x1FDD, 0x1FDF, L" " },
    ASCIIRange{ 0x1FED, 0x1FEE, L" " },
    ASCIIRange{ 0x1FEF, 0x1FEF, L"`" },
    ASCIIRange{ 0x1FFD, 0x1FFE, L" " },
    ASCIIRange{ 0x2000, 0x200A, L" " },
    ASCIIRange{ 0x2017, 0x2017, L" " },
    ASCIIRange{ 0x2024, 0x2024, L"." },
    ASCIIRange{ 0x2025, 0x2025, L".." },
    ASCIIRange{ 0x2026, 0x2026, L"..." },
    ASCIIRange{ 0x202F, 0x202F, L" " },
    ASCIIRange{ 0x2034, 0x2034, L"???" },
    ASCIIRange{ 0x2037, 0x2037, L"???" },
    ASCIIRange{ 0x203E, 0x203E, L" " },
    ASCIIRange{ 0x2057, 0x2057, L"????" },
    ASCIIRange{ 0x205F, 0x205F, L" " },
    ASCIIRange{ 0x20A8, 0x20A8, L"Rs" },
    ASCIIRange{ 0x20D0, 0x20DC, L"" },
    ASCIIRange{ 0x20E1, 0x20E1, L"" },
    ASCIIRange{ 0x20E5, 0x20EF, L"" },
    ASCIIRange{ 0x2100, 0x2100, L"a/c" },
    ASCIIRange{ 0x2101, 0x2101, L"a/s" },
    ASCIIRange{ 0x2102, 0x2102, L"C" },
    ASCIIRange{ 0x2103, 0x2103, L"?C" },
    ASCIIRange{ 0x2105, 0x2105, L"c/o" },
    ASCIIRange{ 0x2106, 0x2106, L"c/u" },
    ASCIIRange{ 0x2109, 0x2109, L"?F" },
    ASCIIRange{ 0x210A, 0x210A, L"g" },
    ASCIIRange{ 0x210B, 0x210D, L"H" },
    ASCIIRange{ 0x210E, 0x210E, L"h" },
    ASCIIRange{ 0x2110, 0x2111, L"I" },
    ASCIIRange{ 0x2112, 0x2112, L"L" },
    ASCIIRange{ 0x2113, 0x2113, L"l" },
    ASCIIRange{ 0x2115, 0x2115, L"N" },
    ASCIIRange{ 0x2116, 0x2116, L"No" },
    ASCIIRange{ 0x2119, 0x2119, L"P" },
    ASCIIRange{ 0x211A, 0x211A, L"Q" },
    ASCIIRange{ 0x211B, 0x211D, L"R" },
    ASCIIRange{ 0x2120, 0x2120, L"SM" },
    ASCIIRange{ 0x2121, 0x2121, L"TEL" },
    ASCIIRange{ 0x2122, 0x2122, L"TM" },
    ASCIIRange{ 0x2124, 0x2124, L"Z" },
    ASCIIRange{ 0x2128, 0x2128, L"Z" },
    ASCIIRange{ 0x212A, 0x212A, L"K" },
    ASCIIRange{ 0x212B, 0x212B, L"A" },
    ASCIIRange{ 0x212C, 0x212C, L"B" },
    ASCIIRange{ 0x212D, 0x212D, L"C" },
    ASCIIRange{ 0x212F, 0x212F, L"e" },
    ASCIIRange{ 0x2130, 0x2130, L"E" },
    ASCIIRange{ 0x2131, 0x2131, L"F" },
    ASCIIRange{ 0x2133, 0x2133, L"M" },
    ASCIIRange{ 0x2134, 0x2134, L"o" },
    ASCIIRange{ 0x2139, 0x2139, L"i" },
    ASCIIRange{ 0x213B, 0x213B, L"FAX" },
    ASCIIRange{ 0x2145, 0x2145, L"D" },
    ASCIIRange{ 0x2146, 0x2146, L"d" },
    ASCIIRange{ 0x2147, 0x2147, L"e" },
    ASCIIRange{ 0x2148, 0x2148, L"i" },
    ASCIIRange{ 0x2149, 0x2149, L"j" },
    ASCIIRange{ 0x2153, 0x2153, L"1?3" },
    ASCIIRange{ 0x2154, 0x2154, L"2?3" },
    ASCIIRange{ 0x2155, 0x2155, L"1?5" },
    ASCIIRange{ 0x2156, 0x2156, L"2?5" },
    ASCIIRange{ 0x2157, 0x2157, L"3?5" },
    ASCIIRange{ 0x2158, 0x2158, L"4?5" },
    ASCIIRange{ 0x2159, 0x2159, L"1?6" },
    ASCIIRange{ 0x215A, 0x215A, L"5?6" },
    ASCIIRange{ 0x215B, 0x215B, L"1?8" },
    ASCIIRange{ 0x215C, 0x215C, L"3?8" },
    ASCIIRange{ 0x215D, 0x215D, L"5?8" },
    ASCIIRange{ 0x215E, 0x215E, L"7?8" },
    ASCIIRange{ 0x215F, 0x215F, L"1?" },
    ASCIIRange{ 0x2160, 0x2160, L"I" },
    ASCIIRange{ 0x2161, 0x2161, L"II" },
    ASCIIRange{ 0x2162, 0x2162, L"III" },
    ASCIIRange{ 0x2163, 0x2163, L"IV" },
    ASCIIRange{ 0x2164, 0x2164, L"V" },
    ASCIIRange{ 0x2165, 0x2165, L"VI" },
    ASCIIRange{ 0x2166, 0x2166, L"VII" },
    ASCIIRange{ 0x2167, 0x2167, L"VIII" },
    ASCIIRange{ 0x2168, 0x2168, L"IX" },
    ASCIIRange{ 0x2169, 0x2169, L"X" },
    ASCIIRange{ 0x216A, 0x216A, L"XI" },
    ASCIIRange{ 0x216B, 0x216B, L"XII" },
    ASCIIRange{ 0x216C, 0x216C, L"L" },
    ASCIIRange{ 0x216D, 0x216D, L"C" },
    ASCIIRange{ 0x216E, 0x216E, L"D" },
    ASCIIRange{ 0x216F, 0x216F, L"M" },
    ASCIIRange{ 0x2170, 0x2170, L"i" },
    ASCIIRange{ 0x2171, 0x2171, L"ii" },
    ASCIIRange{ 0x2172, 0x2172, L"iii" },
    ASCIIRange{ 0x2173, 0x2173, L"iv" },
    ASCIIRange{ 0x2174, 0x2174, L"v" },
    ASCIIRange{ 0x2175, 0x2175, L"vi" },
    ASCIIRange{ 0x2176, 0x2176, L"vii" },
    ASCIIRange{ 0x2177, 0x2177, L"viii" },
    ASCIIRange{ 0x2178, 0x2178, L"ix" },
    ASCIIRange{ 0x2179, 0x2179, L"x" },
    ASCIIRange{ 0x217A, 0x217A, L"xi" },
    ASCIIRange{ 0x217B, 0x217B, L"xii" },
    ASCIIRange{ 0x217C, 0x217C, L"l" },
    ASCIIRange{ 0x217D, 0x217D, L"c" },
    ASCIIRange{ 0x217E, 0x217E, L"d" },
    ASCIIRange{ 0x217F, 0x217F, L"m" },
    ASCIIRange{ 0x222C, 0x222C, L"??" },
    ASCIIRange{ 0x222D, 0x222D, L"???" },
    ASCIIRange{ 0x222F, 0x222F, L"??" },
    ASCIIRange{ 0x2230, 0x2230, L"???" },
    ASCIIRange{ 0x2260, 0x2260, L"=" },
    ASCIIRange{ 0x226E, 0x226E, L"<" },
    ASCIIRange{ 0x226F, 0x226F, L">" },
    ASCIIRange{ 0x2A0C, 0x2A0C, L"????" },
    ASCIIRange{ 0x2A74, 0x2A74, L"::=" },
    ASCIIRange{ 0x2A75, 0x2A75, L"==" },
    ASCIIRange{ 0x2A76, 0x2A76, L"===" },
    ASCIIRange{ 0x3000, 0x3000, L" " },
    ASCIIRange{ 0x302A, 0x302F, L"" },
    ASCIIRange{ 0x3099, 0x309A, L"" },
    ASCIIRange{ 0x309B, 0x309C, L" " },
    ASCIIRange{ 0x309F, 0x309F, L"??" },
    ASCIIRange{ 0x30FF, 0x30FF, L"??" },
    ASCIIRange{ 0x3200, 0x320D, L"(?)" },
    ASCIIRange{ 0x320E, 0x321C, L"(??)" },
    ASCIIRange{ 0x321D, 0x321D, L"(?????)" },
    ASCIIRange{ 0x321E, 0x321E, L"(????)" },
    ASCIIRange{ 0x3220, 0x3243, L"(?)" },
    ASCIIRange{ 0x3250, 0x3250, L"PTE" },
    ASCIIRange{ 0x3251, 0x3251, L"21" },
    ASCIIRange{ 0x3252, 0x3252, L"22" },
    ASCIIRange{ 0x3253, 0x3253, L"23" },
    ASCIIRange{ 0x3254, 0x3254, L"24" },
    ASCIIRange{ 0x3255, 0x3255, L"25" },
    ASCIIRange{ 0x3256, 0x3256, L"26" },
    ASCIIRange{ 0x3257, 0x3257, L"27" },
    ASCIIRange{ 0x3258, 0x3258, L"28" },
    ASCIIRange{ 0x3259, 0x3259, L"29" },
    ASCIIRange{ 0x325A, 0x325A, L"30" },
    ASCIIRange{ 0x325B, 0x325B, L"31" },
    ASCIIRange{ 0x325C, 0x325C, L"32" },
    ASCIIRange{ 0x325D, 0x325D, L"33" },
    ASCIIRange{ 0x325E, 0x325E, L"34" },
    ASCIIRange{ 0x325F, 0x325F, L"35" },
    ASCIIRange{ 0x326E, 0x327B, L"??" },
    ASCIIRange{ 0x327C, 0x327C, L"?????" },
    ASCIIRange{ 0x327D, 0x327D, L"????" },
    ASCIIRange{ 0x327E, 0x327E, L"??" },
    ASCIIRange{ 0x32B1, 0x32B1, L"36" },
    ASCIIRange{ 0x32B2, 0x32B2, L"37" },
    ASCIIRange{ 0x32B3, 0x32B3, L"38" },
    ASCIIRange{ 0x32B4, 0x32B4, L"39" },
    ASCIIRange{ 0x32B5, 0x32B5, L"40" },
    ASCIIRange{ 0x32B6, 0x32B6, L"41" },
    ASCIIRange{ 0x32B7, 0x32B7, L"42" },
    ASCIIRange{ 0x32B8, 0x32B8, L"43" },
    ASCIIRange{ 0x32B9, 0x32B9, L"44" },
    ASCIIRange{ 0x32BA, 0x32BA, L"45" },
    ASCIIRange{ 0x32BB, 0x32BB, L"46" },
    ASCIIRange{ 0x32BC, 0x32BC, L"47" },
    ASCIIRange{ 0x32BD, 0x32BD, L"48" },
    ASCIIRange{ 0x32BE, 0x32BE, L"49" },
    ASCIIRange{ 0x32BF, 0x32BF, L"50" },
    ASCIIRange{ 0x32C0, 0x32C0, L"1?" },
    ASCIIRange{ 0x32C1, 0x32C1, L"2?" },
    ASCIIRange{ 0x32C2, 0x32C2, L"3?" },
    ASCIIRange{ 0x32C3, 0x32C3, L"4?" },
    ASCIIRange{ 0x32C4, 0x32C4, L"5?" },
    ASCIIRange{ 0x32C5, 0x32C5, L"6?" },
    ASCIIRange{ 0x32C6, 0x32C6, L"7?" },
    ASCIIRange{ 0x32C7, 0x32C7, L"8?" },
    ASCIIRange{ 0x32C8, 0x32C8, L"9?" },
    ASCIIRange{ 0x32C9, 0x32C9, L"10?" },
    ASCIIRange{ 0x32CA, 0x32CA, L"11?" },
    ASCIIRange{ 0x32CB, 0x32CB, L"12?" },
    ASCIIRange{ 0x32CC, 0x32CC, L"Hg" },
    ASCIIRange{ 0x32CD, 0x32CD, L"erg" },
    ASCIIRange{ 0x32CE, 0x32CE, L"eV" },
    ASCIIRange{ 0x32CF, 0x32CF, L"LTD" },
    ASCIIRange{ 0x3300, 0x3302, L"????" },
    ASCIIRange{ 0x3303, 0x3303, L"???" },
    ASCIIRange{ 0x3304, 0x3304, L"????" },
    ASCIIRange{ 0x3305, 0x3306, L"???" },
    ASCIIRange{ 0x3307, 0x3307, L"?????" },
    ASCIIRange{ 0x3308, 0x3308, L"????" },
    ASCIIRange{ 0x3309, 0x330B, L"???" },
    ASCIIRange{ 0x330C, 0x330D, L"????" },
    ASCIIRange{ 0x330E, 0x330F, L"???" },
    ASCIIRange{ 0x3310, 0x3310, L"??" },
    ASCIIRange{ 0x3311, 0x3311, L"???" },
    ASCIIRange{ 0x3312, 0x3313, L"????" },
    ASCIIRange{ 0x3314, 0x3314, L"??" },
    ASCIIRange{ 0x3315, 0x3315, L"?????" },
    ASCIIRange{ 0x3316, 0x3316, L"??????" },
    ASCIIRange{ 0x3317, 0x3317, L"?????" },
    ASCIIRange{ 0x3318, 0x3318, L"???" },
    ASCIIRange{ 0x3319, 0x331A, L"?????" },
    ASCIIRange{ 0x331B, 0x331B, L"????" },
    ASCIIRange{ 0x331C, 0x331E, L"???" },
    ASCIIRange{ 0x331F, 0x331F, L"????" },
    ASCIIRange{ 0x3320, 0x3320, L"?????" },
    ASCIIRange{ 0x3321, 0x3321, L"????" },
    ASCIIRange{ 0x3322, 0x3324, L"???" },
    ASCIIRange{ 0x3325, 0x3328, L"??" },
    ASCIIRange{ 0x3329, 0x332A, L"???" },
    ASCIIRange{ 0x332B, 0x332B, L"?????" },
    ASCIIRange{ 0x332C, 0x332C, L"???" },
    ASCIIRange{ 0x332D, 0x332D, L"????" },
    ASCIIRange{ 0x332E, 0x332E, L"?????" },
    ASCIIRange{ 0x332F, 0x332F, L"???" },
    ASCIIRange{ 0x3330, 0x3331, L"??" },
    ASCIIRange{ 0x3332, 0x3332, L"?????" },
    ASCIIRange{ 0x3333, 0x3333, L"????" },
    ASCIIRange{ 0x3334, 0x3334, L"?????" },
    ASCIIRange{ 0x3335, 0x3335, L"???" },
    ASCIIRange{ 0x3336, 0x3336, L"?????" },
    ASCIIRange{ 0x3337, 0x3337, L"??" },
    ASCIIRange{ 0x3338, 0x333C, L"???" },
    ASCIIRange{ 0x333D, 0x333D, L"????" },
    ASCIIRange{ 0x333E, 0x333E, L"???" },
    ASCIIRange{ 0x333F, 0x333F, L"??" },
    ASCIIRange{ 0x3340, 0x3342, L"???" },
    ASCIIRange{ 0x3343, 0x3343, L"????" },
    ASCIIRange{ 0x3344, 0x3346, L"???" },
    ASCIIRange{ 0x3347, 0x3347, L"?????" },
    ASCIIRange{ 0x3348, 0x3348, L"????" },
    ASCIIRange{ 0x3349, 0x3349, L"??" },
    ASCIIRange{ 0x334A, 0x334A, L"?????" },
    ASCIIRange{ 0x334B, 0x334B, L"??" },
    ASCIIRange{ 0x334C, 0x334D, L"????" },
    ASCIIRange{ 0x334E, 0x3350, L"???" },
    ASCIIRange{ 0x3351, 0x3351, L"????" },
    ASCIIRange{ 0x3352, 0x3352, L"??" },
    ASCIIRange{ 0x3353, 0x3353, L"???" },
    ASCIIRange{ 0x3354, 0x3354, L"????" },
    ASCIIRange{ 0x3355, 0x3355, L"??" },
    ASCIIRange{ 0x3356, 0x3356, L"?????" },
    ASCIIRange{ 0x3357, 0x3357, L"???" },
    ASCIIRange{ 0x3358, 0x3358, L"0?" },
    ASCIIRange{ 0x3359, 0x3359, L"1?" },
    ASCIIRange{ 0x335A, 0x335A, L"2?" },
    ASCIIRange{ 0x335B, 0x335B, L"3?" },
    ASCIIRange{ 0x335C, 0x335C, L"4?" },
    ASCIIRange{ 0x335D, 0x335D, L"5?" },
    ASCIIRange{ 0x335E, 0x335E, L"6?" },
    ASCIIRange{ 0x335F, 0x335F, L"7?" },
    ASCIIRange{ 0x3360, 0x3360, L"8?" },
    ASCIIRange{ 0x3361, 0x3361, L"9?" },
    ASCIIRange{ 0x3362, 0x3362, L"10?" },
    ASCIIRange{ 0x3363, 0x3363, L"11?" },
    ASCIIRange{ 0x3364, 0x3364, L"12?" },
    ASCIIRange{ 0x3365, 0x3365, L"13?" },
    ASCIIRange{ 0x3366, 0x3366, L"14?" },
    ASCIIRange{ 0x3367, 0x3367, L"15?" },
    ASCIIRange{ 0x3368, 0x3368, L"16?" },
    ASCIIRange{ 0x3369, 0x3369, L"17?" },
    ASCIIRange{ 0x336A, 0x336A, L"18?" },
    ASCIIRange{ 0x336B, 0x336B, L"19?" },
    ASCIIRange{ 0x336C, 0x336C, L"20?" },
    ASCIIRange{ 0x336D, 0x336D, L"21?" },
    ASCIIRange{ 0x336E, 0x336E, L"22?" },
    ASCIIRange{ 0x336F, 0x336F, L"23?" },
    ASCIIRange{ 0x3370, 0x3370, L"24?" },
    ASCIIRange{ 0x3371, 0x3371, L"hPa" },
    ASCIIRange{ 0x3372, 0x3372, L"da" },
    ASCIIRange{ 0x3373, 0x3373, L"AU" },
    ASCIIRange{ 0x3374, 0x3374, L"bar" },
    ASCIIRange{ 0x3375, 0x3375, L"oV" },
    ASCIIRange{ 0x3376, 0x3376, L"pc" },
    ASCIIRange{ 0x3377, 0x3377, L"dm" },
    ASCIIRange{ 0x3378, 0x3378, L"dm2" },
    ASCIIRange{ 0x3379, 0x3379, L"dm3" },
    ASCIIRange{ 0x337A, 0x337A, L"IU" },
    ASCIIRange{ 0x337B, 0x337E, L"??" },
    ASCIIRange{ 0x337F, 0x337F, L"????" },
    ASCIIRange{ 0x3380, 0x3380, L"pA" },
    ASCIIRange{ 0x3381, 0x3381, L"nA" },
    ASCIIRange{ 0x3382, 0x3382, L"?A" },
    ASCIIRange{ 0x3383, 0x3383, L"mA" },
    ASCIIRange{ 0x3384, 0x3384, L"kA" },
    ASCIIRange{ 0x3385, 0x3385, L"KB" },
    ASCIIRange{ 0x3386, 0x3386, L"MB" },
    ASCIIRange{ 0x3387, 0x3387, L"GB" },
    ASCIIRange{ 0x3388, 0x3388, L"cal" },
    ASCIIRange{ 0x3389, 0x3389, L"kcal" },
    ASCIIRange{ 0x338A, 0x338A, L"pF" },
    ASCIIRange{ 0x338B, 0x338B, L"nF" },
    ASCIIRange{ 0x338C, 0x338C, L"?F" },
    ASCIIRange{ 0x338D, 0x338D, L"?g" },
    ASCIIRange{ 0x338E, 0x338E, L"mg" },
    ASCIIRange{ 0x338F, 0x338F, L"kg" },
    ASCIIRange{ 0x3390, 0x3390, L"Hz" },
    ASCIIRange{ 0x3391, 0x3391, L"kHz" },
    ASCIIRange{ 0x3392, 0x3392, L"MHz" },
    ASCIIRange{ 0x3393, 0x3393, L"GHz" },
    ASCIIRange{ 0x3394, 0x3394, L"THz" },
    ASCIIRange{ 0x3395, 0x3395, L"?l" },
    ASCIIRange{ 0x3396, 0x3396, L"ml" },
    ASCIIRange{ 0x3397, 0x3397, L"dl" },
    ASCIIRange{ 0x3398, 0x3398, L"kl" },
    ASCIIRange{ 0x3399, 0x3399, L"fm" },
    ASCIIRange{ 0x339A, 0x339A, L"nm" },
    ASCIIRange{ 0x339B, 0x339B, L"?m" },
    ASCIIRange{ 0x339C, 0x339C, L"mm" },
    ASCIIRange{ 0x339D, 0x339D, L"cm" },
    ASCIIRange{ 0x339E, 0x339E, L"km" },
    ASCIIRange{ 0x339F, 0x339F, L"mm2" },
    ASCIIRange{ 0x33A0, 0x33A0, L"cm2" },
    ASCIIRange{ 0x33A1, 0x33A1, L"m2" },
    ASCIIRange{ 0x33A2, 0x33A2, L"km2" },
    ASCIIRange{ 0x33A3, 0x33A3, L"mm3" },
    ASCIIRange{ 0x33A4, 0x33A4, L"cm3" },
    ASCIIRange{ 0x33A5, 0x33A5, L"m3" },
    ASCIIRange{ 0x33A6, 0x33A6, L"km3" },
    ASCIIRange{ 0x33A7, 0x33A7, L"m?s" },
    ASCIIRange{ 0x33A8, 0x33A8, L"m?s2" },
    ASCIIRange{ 0x33A9, 0x33A9, L"Pa" },
    ASCIIRange{ 0x33AA, 0x33AA, L"kPa" },
    ASCIIRange{ 0x33AB, 0x33AB, L"MPa" },
    ASCIIRange{ 0x33AC, 0x33AC, L"GPa" },
    ASCIIRange{ 0x33AD, 0x33AD, L"rad" },
    ASCIIRange{ 0x33AE, 0x33AE, L"rad?s" },
    ASCIIRange{ 0x33AF, 0x33AF, L"rad?s2" },
    ASCIIRange{ 0x33B0, 0x33B0, L"ps" },
    ASCIIRange{ 0x33B1, 0x33B1, L"ns" },
    ASCIIRange{ 0x33B2, 0x33B2, L"?s" },
    ASCIIRange{ 0x33B3, 0x33B3, L"ms" },
    ASCIIRange{ 0x33B4, 0x33B4, L"pV" },
    ASCIIRange{ 0x33B5, 0x33B5, L"nV" },
    ASCIIRange{ 0x33B6, 0x33B6, L"?V" },
    ASCIIRange{ 0x33B7, 0x33B7, L"mV" },
    ASCIIRange{ 0x33B8, 0x33B8, L"kV" },
    ASCIIRange{ 0x33B9, 0x33B9, L"MV" },
    ASCIIRange{ 0x33BA, 0x33BA, L"pW" },
    ASCIIRange{ 0x33BB, 0x33BB, L"nW" },
    ASCIIRange{ 0x33BC, 0x33BC, L"?W" },
    ASCIIRange{ 0x33BD, 0x33BD, L"mW" },
    ASCIIRange{ 0x33BE, 0x33BE, L"kW" },
    ASCIIRange{ 0x33BF, 0x33BF, L"MW" },
    ASCIIRange{ 0x33C0, 0x33C0, L"k?" },
    ASCIIRange{ 0x33C1, 0x33C1, L"M?" },
    ASCIIRange{ 0x33C2, 0x33C2, L"a.m." },
    ASCIIRange{ 0x33C3, 0x33C3, L"Bq" },
    ASCIIRange{ 0x33C4, 0x33C4, L"cc" },
    ASCIIRange{ 0x33C5, 0x33C5, L"cd" },
    ASCIIRange{ 0x33C6, 0x33C6, L"C?kg" },
    ASCIIRange{ 0x33C7, 0x33C7, L"Co." },
    ASCIIRange{ 0x33C8, 0x33C8, L"dB" },
    ASCIIRange{ 0x33C9, 0x33C9, L"Gy" },
    ASCIIRange{ 0x33CA, 0x33CA, L"ha" },
    ASCIIRange{ 0x33CB, 0x33CB, L"HP" },
    ASCIIRange{ 0x33CC, 0x33CC, L"in" },
    ASCIIRange{ 0x33CD, 0x33CD, L"KK" },
    ASCIIRange{ 0x33CE, 0x33CE, L"KM" },
    ASCIIRange{ 0x33CF, 0x33CF, L"kt" },
    ASCIIRange{ 0x33D0, 0x33D0, L"lm" },
    ASCIIRange{ 0x33D1, 0x33D1, L"ln" },
    ASCIIRange{ 0x33D2, 0x33D2, L"log" },
    ASCIIRange{ 0x33D3, 0x33D3, L"lx" },
    ASCIIRange{ 0x33D4, 0x33D4, L"mb" },
    ASCIIRange{ 0x33D5, 0x33D5, L"mil" },
    ASCIIRange{ 0x33D6, 0x33D6, L"mol" },
    ASCIIRange{ 0x33D7, 0x33D7, L"PH" },
    ASCIIRange{ 0x33D8, 0x33D8, L"p.m." },
    ASCIIRange{ 0x33D9, 0x33D9, L"PPM" },
    ASCIIRange{ 0x33DA, 0x33DA, L"PR" },
    ASCIIRange{ 0x33DB, 0x33DB, L"sr" },
    ASCIIRange{ 0x33DC, 0x33DC, L"Sv" },
    ASCIIRange{ 0x33DD, 0x33DD, L"Wb" },
    ASCIIRange{ 0x33DE, 0x33DE, L"V?m" },
    ASCIIRange{ 0x33DF, 0x33DF, L"A?m" },
    ASCIIRange{ 0x33E0, 0x33E0, L"1?" },
    ASCIIRange{ 0x33E1, 0x33E1, L"2?" },
    ASCIIRange{ 0x33E2, 0x33E2, L"3?" },
    ASCIIRange{ 0x33E3, 0x33E3, L"4?" },
    ASCIIRange{ 0x33E4, 0x33E4, L"5?" },
    ASCIIRange{ 0x33E5, 0x33E5, L"6?" },
    ASCIIRange{ 0x33E6, 0x33E6, L"7?" },
    ASCIIRange{ 0x33E7, 0x33E7, L"8?" },
    ASCIIRange{ 0x33E8, 0x33E8, L"9?" },
    ASCIIRange{ 0x33E9, 0x33E9, L"10?" },
    ASCIIRange{ 0x33EA, 0x33EA, L"11?" },
    ASCIIRange{ 0x33EB, 0x33EB, L"12?" },
    ASCIIRange{ 0x33EC, 0x33EC, L"13?" },
    ASCIIRange{ 0x33ED, 0x33ED, L"14?" },
    ASCIIRange{ 0x33EE, 0x33EE, L"15?" },
    ASCIIRange{ 0x33EF, 0x33EF, L"16?" },
    ASCIIRange{ 0x33F0, 0x33F0, L"17?" },
    ASCIIRange{ 0x33F1, 0x33F1, L"18?" },
    ASCIIRange{ 0x33F2, 0x33F2, L"19?" },
    ASCIIRange{ 0x33F3, 0x33F3, L"20?" },
    ASCIIRange{ 0x33F4, 0x33F4, L"21?" },
    ASCIIRange{ 0x33F5, 0x33F5, L"22?" },
    ASCIIRange{ 0x33F6, 0x33F6, L"23?" },
    ASCIIRange{ 0x33F7, 0x33F7, L"24?" },
    ASCIIRange{ 0x33F8, 0x33F8, L"25?" },
    ASCIIRange{ 0x33F9, 0x33F9, L"26?" },
    ASCIIRange{ 0x33FA, 0x33FA, L"27?" },
    ASCIIRange{ 0x33FB, 0x33FB, L"28?" },
    ASCIIRange{ 0x33FC, 0x33FC, L"29?" },
    ASCIIRange{ 0x33FD, 0x33FD, L"30?" },
    ASCIIRange{ 0x33FE, 0x33FE, L"31?" },
    ASCIIRange{ 0x33FF, 0x33FF, L"gal" },
    ASCIIRange{ 0xA806, 0xA806, L"" },
    ASCIIRange{ 0xA80B, 0xA80B, L"" },
    ASCIIRange{ 0xA825, 0xA826, L"" },
    ASCIIRange{ 0xAC00, 0xAC00, L"??" },
    ASCIIRange{ 0xAC01, 0xAC1B, L"???" },
    ASCIIRange{ 0xAC1C, 0xAC1C, L"??" },
    ASCIIRange{ 0xAC1D, 0xAC37, L"???" },
    ASCIIRange{ 0xAC38, 0xAC38, L"??" },
    ASCIIRange{ 0xAC39, 0xAC53, L"???" },
    ASCIIRange{ 0xAC54, 0xAC54, L"??" },
    ASCIIRange{ 0xAC55, 0xAC6F, L"???" },
    ASCIIRange{ 0xAC70, 0xAC70, L"??" },
    ASCIIRange{ 0xAC71, 0xAC8B, L"???" },
    ASCIIRange{ 0xAC8C, 0xAC8C, L"??" },
    ASCIIRange{ 0xAC8D, 0xACA7, L"???" },
    ASCIIRange{ 0xACA8, 0xACA8, L"??" },
    ASCIIRange{ 0xACA9, 0xACC3, L"???" },
    ASCIIRange{ 0xACC4, 0xACC4, L"??" },
    ASCIIRange{ 0xACC5, 0xACDF, L"???" },
    ASCIIRange{ 0xACE0, 0xACE0, L"??" },
    ASCIIRange{ 0xACE1, 0xACFB, L"???" },
    ASCIIRange{ 0xACFC, 0xACFC, L"??" },
    ASCIIRange{ 0xACFD, 0xAD17, L"???" },
    ASCIIRange{ 0xAD18, 0xAD18, L"??" },
    ASCIIRange{ 0xAD19, 0xAD33, L"???" },
    ASCIIRange{ 0xAD34, 0xAD34, L"??" },
    ASCIIRange{ 0xAD35, 0xAD4F, L"???" },
    ASCIIRange{ 0xAD50, 0xAD50, L"??" },
    ASCIIRange{ 0xAD51, 0xAD6B, L"???" },
    ASCIIRange{ 0xAD6C, 0xAD6C, L"??" },
    ASCIIRange{ 0xAD6D, 0xAD87, L"???" },
    ASCIIRange{ 0xAD88, 0xAD88, L"??" },
    ASCIIRange{ 0xAD89, 0xADA3, L"???" },
    ASCIIRange{ 0xADA4, 0xADA4, L"??" },
    ASCIIRange{ 0xADA5, 0xADBF, L"???" },
    ASCIIRange{ 0xADC0, 0xADC0, L"??" },
    ASCIIRange{ 0xADC1, 0xADDB, L"???" },
    ASCIIRange{ 0xADDC, 0xADDC, L"??" },
    ASCIIRange{ 0xADDD, 0xADF7, L"???" },
    ASCIIRange{ 0xADF8, 0xADF8, L"??" },
    ASCIIRange{ 0xADF9, 0xAE13, L"???" },
    ASCIIRange{ 0xAE14, 0xAE14, L"??" },
    ASCIIRange{ 0xAE15, 0xAE2F, L"???" },
    ASCIIRange{ 0xAE30, 0xAE30, L"??" },
    ASCIIRange{ 0xAE31, 0xAE4B, L"???" },
    ASCIIRange{ 0xAE4C, 0xAE4C, L"??" },
    ASCIIRange{ 0xAE4D, 0xAE67, L"???" },
    ASCIIRange{ 0xAE68, 0xAE68, L"??" },
    ASCIIRange{ 0xAE69, 0xAE83, L"???" },
    ASCIIRange{ 0xAE84, 0xAE84, L"??" },
    ASCIIRange{ 0xAE85, 0xAE9F, L"???" },
    ASCIIRange{ 0xAEA0, 0xAEA0, L"??" },
    ASCIIRange{ 0xAEA1, 0xAEBB, L"???" },
    ASCIIRange{ 0xAEBC, 0xAEBC, L"??" },
    ASCIIRange{ 0xAEBD, 0xAED7, L"???" },
    ASCIIRange{ 0xAED8, 0xAED8, L"??" },
    ASCIIRange{ 0xAED9, 0xAEF3, L"???" },
    ASCIIRange{ 0xAEF4, 0xAEF4, L"??" },
    ASCIIRange{ 0xAEF5, 0xAF0F, L"???" },
    ASCIIRange{ 0xAF10, 0xAF10, L"??" },
    ASCIIRange{ 0xAF11, 0xAF2B, L"???" },
    ASCIIRange{ 0xAF2C, 0xAF2C, L"??" },
    ASCIIRange{ 0xAF2D, 0xAF47, L"???" },
    ASCIIRange{ 0xAF48, 0xAF48, L"??" },
    ASCIIRange{ 0xAF49, 0xAF63, L"???" },
    ASCIIRange{ 0xAF64, 0xAF64, L"??" },
    ASCIIRange{ 0xAF65, 0xAF7F, L"???" },
    ASCIIRange{ 0xAF80, 0xAF80, L"??" },
    ASCIIRange{ 0xAF81, 0xAF9B, L"???" },
    ASCIIRange{ 0xAF9C, 0xAF9C, L"??" },
    ASCIIRange{ 0xAF9D, 0xAFB7, L"???" },
    ASCIIRange{ 0xAFB8, 0xAFB8, L"??" },
    ASCIIRange{ 0xAFB9, 0xAFD3, L"???" },
    ASCIIRange{ 0xAFD4, 0xAFD4, L"??" },
    ASCIIRange{ 0xAFD5, 0xAFEF, L"???" },
    ASCIIRange{ 0xAFF0, 0xAFF0, L"??" },
    ASCIIRange{ 0xAFF1, 0xB00B, L"???" },
    ASCIIRange{ 0xB00C, 0xB00C, L"??" },
    ASCIIRange{ 0xB00D, 0xB027, L"???" },
    ASCIIRange{ 0xB028, 0xB028, L"??" },
    ASCIIRange{ 0xB029, 0xB043, L"???" },
    ASCIIRange{ 0xB044, 0xB044, L"??" },
    ASCIIRange{ 0xB045, 0xB05F, L"???" },
    ASCIIRange{ 0xB060, 0xB060, L"??" },
    ASCIIRange{ 0xB061, 0xB07B, L"???" },
    ASCIIRange{ 0xB07C, 0xB07C, L"??" },
    ASCIIRange{ 0xB07D, 0xB097, L"???" },
    ASCIIRange{ 0xB098, 0xB098, L"??" },
    ASCIIRange{ 0xB099, 0xB0B3, L"???" },
    ASCIIRange{ 0xB0B4, 0xB0B4, L"??" },
    ASCIIRange{ 0xB0B5, 0xB0CF, L"???" },
    ASCIIRange{ 0xB0D0, 0xB0D0, L"??" },
    ASCIIRange{ 0xB0D1, 0xB0EB, L"???" },
    ASCIIRange{ 0xB0EC, 0xB0EC, L"??" },
    ASCIIRange{ 0xB0ED, 0xB107, L"???" },
    ASCIIRange{ 0xB108, 0xB108, L"??" },
    ASCIIRange{ 0xB109, 0xB123, L"???" },
    ASCIIRange{ 0xB124, 0xB124, L"??" },
    ASCIIRange{ 0xB125, 0xB13F, L"???" },
    ASCIIRange{ 0xB140, 0xB140, L"??" },
    ASCIIRange{ 0xB141, 0xB15B, L"???" },
    ASCIIRange{ 0xB15C, 0xB15C, L"??" },
    ASCIIRange{ 0xB15D, 0xB177, L"???" },
    ASCIIRange{ 0xB178, 0xB178, L"??" },
    ASCIIRange{ 0xB179, 0xB193, L"???" },
    ASCIIRange{ 0xB194, 0xB194, L"??" },
    ASCIIRange{ 0xB195, 0xB1AF, L"???" },
    ASCIIRange{ 0xB1B0, 0xB1B0, L"??" },
    ASCIIRange{ 0xB1B1, 0xB1CB, L"???" },
    ASCIIRange{ 0xB1CC, 0xB1CC, L"??" },
    ASCIIRange{ 0xB1CD, 0xB1E7, L"???" },
    ASCIIRange{ 0xB1E8, 0xB1E8, L"??" },
    ASCIIRange{ 0xB1E9, 0xB203, L"???" },
    ASCIIRange{ 0xB204, 0xB204, L"??" },
    ASCIIRange{ 0xB205, 0xB21F, L"???" },
    ASCIIRange{ 0xB220, 0xB220, L"??" },
    ASCIIRange{ 0xB221, 0xB23B, L"???" },
    ASCIIRange{ 0xB23C, 0xB23C, L"??" },
    ASCIIRange{ 0xB23D, 0xB257, L"???" },
    ASCIIRange{ 0xB258, 0xB258, L"??" },
    ASCIIRange{ 0xB259, 0xB273, L"???" },
    ASCIIRange{ 0xB274, 0xB274, L"??" },
    ASCIIRange{ 0xB275, 0xB28F, L"???" },
    ASCIIRange{ 0xB290, 0xB290, L"??" },
    ASCIIRange{ 0xB291, 0xB2AB, L"???" },
    ASCIIRange{ 0xB2AC, 0xB2AC, L"??" },
    ASCIIRange{ 0xB2AD, 0xB2C7, L"???" },
    ASCIIRange{ 0xB2C8, 0xB2C8, L"??" },
    ASCIIRange{ 0xB2C9, 0xB2E3, L"???" },
    ASCIIRange{ 0xB2E4, 0xB2E4, L"??" },
    ASCIIRange{ 0xB2E5, 0xB2FF, L"???" },
    ASCIIRange{ 0xB300, 0xB300, L"??" },
    ASCIIRange{ 0xB301, 0xB31B, L"???" },
    ASCIIRange{ 0xB31C, 0xB31C, L"??" },
    ASCIIRange{ 0xB31D, 0xB337, L"???" },
    ASCIIRange{ 0xB338, 0xB338, L"??" },
    ASCIIRange{ 0xB339, 0xB353, L"???" },
    ASCIIRange{ 0xB354, 0xB354, L"??" },
    ASCIIRange{ 0xB355, 0xB36F, L"???" },
    ASCIIRange{ 0xB370, 0xB370, L"??" },
    ASCIIRange{ 0xB371, 0xB38B, L"???" },
    ASCIIRange{ 0xB38C, 0xB38C, L"??" },
    ASCIIRange{ 0xB38D, 0xB3A7, L"???" },
    ASCIIRange{ 0xB3A8, 0xB3A8, L"??" },
    ASCIIRange{ 0xB3A9, 0xB3C3, L"???" },
    ASCIIRange{ 0xB3C4, 0xB3C4, L"??" },
    ASCIIRange{ 0xB3C5, 0xB3DF, L"???" },
    ASCIIRange{ 0xB3E0, 0xB3E0, L"??" },
    ASCIIRange{ 0xB3E1, 0xB3FB, L"???" },
    ASCIIRange{ 0xB3FC, 0xB3FC, L"??" },
    ASCIIRange{ 0xB3FD, 0xB417, L"???" },
    ASCIIRange{ 0xB418, 0xB418, L"??" },
    ASCIIRange{ 0xB419, 0xB433, L"???" },
    ASCIIRange{ 0xB434, 0xB434, L"??" },
    ASCIIRange{ 0xB435, 0xB44F, L"???" },
    ASCIIRange{ 0xB450, 0xB450, L"??" },
    ASCIIRange{ 0xB451, 0xB46B, L"???" },
    ASCIIRange{ 0xB46C, 0xB46C, L"??" },
    ASCIIRange{ 0xB46D, 0xB487, L"???" },
    ASCIIRange{ 0xB488, 0xB488, L"??" },
    ASCIIRange{ 0xB489, 0xB4A3, L"???" },
    ASCIIRange{ 0xB4A4, 0xB4A4, L"??" },
    ASCIIRange{ 0xB4A5, 0xB4BF, L"???" },
    ASCIIRange{ 0xB4C0, 0xB4C0, L"??" },
    ASCIIRange{ 0xB4C1, 0xB4DB, L"???" },
    ASCIIRange{ 0xB4DC, 0xB4DC, L"??" },
    ASCIIRange{ 0xB4DD, 0xB4F7, L"???" },
    ASCIIRange{ 0xB4F8, 0xB4F8, L"??" },
    ASCIIRange{ 0xB4F9, 0xB513, L"???" },
    ASCIIRange{ 0xB514, 0xB514, L"??" },
    ASCIIRange{ 0xB515, 0xB52F, L"???" },
    ASCIIRange{ 0xB530, 0xB530, L"??" },
    ASCIIRange{ 0xB531, 0xB54B, L"???" },
    ASCIIRange{ 0xB54C, 0xB54C, L"??" },
    ASCIIRange{ 0xB54D, 0xB567, L"???" },
    ASCIIRange{ 0xB568, 0xB568, L"??" },
    ASCIIRange{ 0xB569, 0xB583, L"???" },
    ASCIIRange{ 0xB584, 0xB584, L"??" },
    ASCIIRange{ 0xB585, 0xB59F, L"???" },
    ASCIIRange{ 0xB5A0, 0xB5A0, L"??" },
    ASCIIRange{ 0xB5A1, 0xB5BB, L"???" },
    ASCIIRange{ 0xB5BC, 0xB5BC, L"??" },
    ASCIIRange{ 0xB5BD, 0xB5D7, L"???" },
    ASCIIRange{ 0xB5D8, 0xB5D8, L"??" },
    ASCIIRange{ 0xB5D9, 0xB5F3, L"???" },
    ASCIIRange{ 0xB5F4, 0xB5F4, L"??" },
    ASCIIRange{ 0xB5F5, 0xB60F, L"???" },
    ASCIIRange{ 0xB610, 0xB610, L"??" },
    ASCIIRange{ 0xB611, 0xB62B, L"???" },
    ASCIIRange{ 0xB62C, 0xB62C, L"??" },
    ASCIIRange{ 0xB62D, 0xB647, L"???" },
    ASCIIRange{ 0xB648, 0xB648, L"??" },
    ASCIIRange{ 0xB649, 0xB663, L"???" },
    ASCIIRange{ 0xB664, 0xB664, L"??" },
    ASCIIRange{ 0xB665, 0xB67F, L"???" },
    ASCIIRange{ 0xB680, 0xB680, L"??" },
    ASCIIRange{ 0xB681, 0xB69B, L"???" },
    ASCIIRange{ 0xB69C, 0xB69C, L"??" },
    ASCIIRange{ 0xB69D, 0xB6B7, L"???" },
    ASCIIRange{ 0xB6B8, 0xB6B8, L"??" },
    ASCIIRange{ 0xB6B9, 0xB6D3, L"???" },
    ASCIIRange{ 0xB6D4, 0xB6D4, L"??" },
    ASCIIRange{ 0xB6D5, 0xB6EF, L"???" },
    ASCIIRange{ 0xB6F0, 0xB6F0, L"??" },
    ASCIIRange{ 0xB6F1, 0xB70B, L"???" },
    ASCIIRange{ 0xB70C, 0xB70C, L"??" },
    ASCIIRange{ 0xB70D, 0xB727, L"???" },
    ASCIIRange{ 0xB728, 0xB728, L"??" },
    ASCIIRange{ 0xB729, 0xB743, L"???" },
    ASCIIRange{ 0xB744, 0xB744, L"??" },
    ASCIIRange{ 0xB745, 0xB75F, L"???" },
    ASCIIRange{ 0xB760, 0xB760, L"??" },
    ASCIIRange{ 0xB761, 0xB77B, L"???" },
    ASCIIRange{ 0xB77C, 0xB77C, L"??" },
    ASCIIRange{ 0xB77D, 0xB797, L"???" },
    ASCIIRange{ 0xB798, 0xB798, L"??" },
    ASCIIRange{ 0xB799, 0xB7B3, L"???" },
    ASCIIRange{ 0xB7B4, 0xB7B4, L"??" },
    ASCIIRange{ 0xB7B5, 0xB7CF, L"???" },
    ASCIIRange{ 0xB7D0, 0xB7D0, L"??" },
    ASCIIRange{ 0xB7D1, 0xB7EB, L"???" },
    ASCIIRange{ 0xB7EC, 0xB7EC, L"??" },
    ASCIIRange{ 0xB7ED, 0xB807, L"???" },
    ASCIIRange{ 0xB808, 0xB808, L"??" },
    ASCIIRange{ 0xB809, 0xB823, L"???" },
    ASCIIRange{ 0xB824, 0xB824, L"??" },
    ASCIIRange{ 0xB825, 0xB83F, L"???" },
    ASCIIRange{ 0xB840, 0xB840, L"??" },
    ASCIIRange{ 0xB841, 0xB85B, L"???" },
    ASCIIRange{ 0xB85C, 0xB85C, L"??" },
    ASCIIRange{ 0xB85D, 0xB877, L"???" },
    ASCIIRange{ 0xB878, 0xB878, L"??" },
    ASCIIRange{ 0xB879, 0xB893, L"???" },
    ASCIIRange{ 0xB894, 0xB894, L"??" },
    ASCIIRange{ 0xB895, 0xB8AF, L"???" },
    ASCIIRange{ 0xB8B0, 0xB8B0, L"??" },
    ASCIIRange{ 0xB8B1, 0xB8CB, L"???" },
    ASCIIRange{ 0xB8CC, 0xB8CC, L"??" },
    ASCIIRange{ 0xB8CD, 0xB8E7, L"???" },
    ASCIIRange{ 0xB8E8, 0xB8E8, L"??" },
    ASCIIRange{ 0xB8E9, 0xB903, L"???" },
    ASCIIRange{ 0xB904, 0xB904, L"??" },
    ASCIIRange{ 0xB905, 0xB91F, L"???" },
    ASCIIRange{ 0xB920, 0xB920, L"??" },
    ASCIIRange{ 0xB921, 0xB93B, L"???" },
    ASCIIRange{ 0xB93C, 0xB93C, L"??" },
    ASCIIRange{ 0xB93D, 0xB957, L"???" },
    ASCIIRange{ 0xB958, 0xB958, L"??" },
    ASCIIRange{ 0xB959, 0xB973, L"???" },
    ASCIIRange{ 0xB974, 0xB974, L"??" },
    ASCIIRange{ 0xB975, 0xB98F, L"???" },
    ASCIIRange{ 0xB990, 0xB990, L"??" },
    ASCIIRange{ 0xB991, 0xB9AB, L"???" },
    ASCIIRange{ 0xB9AC, 0xB9AC, L"??" },
    ASCIIRange{ 0xB9AD, 0xB9C7, L"???" },
    ASCIIRange{ 0xB9C8, 0xB9C8, L"??" },
    ASCIIRange{ 0xB9C9, 0xB9E3, L"???" },
    ASCIIRange{ 0xB9E4, 0xB9E4, L"??" },
    ASCIIRange{ 0xB9E5, 0xB9FF, L"???" },
    ASCIIRange{ 0xBA00, 0xBA00, L"??" },
    ASCIIRange{ 0xBA01, 0xBA1B, L"???" },
    ASCIIRange{ 0xBA1C, 0xBA1C, L"??" },
    ASCIIRange{ 0xBA1D, 0xBA37, L"???" },
    ASCIIRange{ 0xBA38, 0xBA38, L"??" },
    ASCIIRange{ 0xBA39, 0xBA53, L"???" },
    ASCIIRange{ 0xBA54, 0xBA54, L"??" },
    ASCIIRange{ 0xBA55, 0xBA6F, L"???" },
    ASCIIRange{ 0xBA70, 0xBA70, L"??" },
    ASCIIRange{ 0xBA71, 0xBA8B, L"???" },
    ASCIIRange{ 0xBA8C, 0xBA8C, L"??" },
    ASCIIRange{ 0xBA8D, 0xBAA7, L"???" },
    ASCIIRange{ 0xBAA8, 0xBAA8, L"??" },
    ASCIIRange{ 0xBAA9, 0xBAC3, L"???" },
    ASCIIRange{ 0xBAC4, 0xBAC4, L"??" },
    ASCIIRange{ 0xBAC5, 0xBADF, L"???" },
    ASCIIRange{ 0xBAE0, 0xBAE0, L"??" },
    ASCIIRange{ 0xBAE1, 0xBAFB, L"???" },
    ASCIIRange{ 0xBAFC, 0xBAFC, L"??" },
    ASCIIRange{ 0xBAFD, 0xBB17, L"???" },
    ASCIIRange{ 0xBB18, 0xBB18, L"??" },
    ASCIIRange{ 0xBB19, 0xBB33, L"???" },
    ASCIIRange{ 0xBB34, 0xBB34, L"??" },
    ASCIIRange{ 0xBB35, 0xBB4F, L"???" },
    ASCIIRange{ 0xBB50, 0xBB50, L"??" },
    ASCIIRange{ 0xBB51, 0xBB6B, L"???" },
    ASCIIRange{ 0xBB6C, 0xBB6C, L"??" },
    ASCIIRange{ 0xBB6D, 0xBB87, L"???" },
    ASCIIRange{ 0xBB88, 0xBB88, L"??" },
    ASCIIRange{ 0xBB89, 0xBBA3, L"???" },
    ASCIIRange{ 0xBBA4, 0xBBA4, L"??" },
    ASCIIRange{ 0xBBA5, 0xBBBF, L"???" },
    ASCIIRange{ 0xBBC0, 0xBBC0, L"??" },
    ASCIIRange{ 0xBBC1, 0xBBDB, L"???" },
    ASCIIRange{ 0xBBDC, 0xBBDC, L"??" },
    ASCIIRange{ 0xBBDD, 0xBBF7, L"???" },
    ASCIIRange{ 0xBBF8, 0xBBF8, L"??" },
    ASCIIRange{ 0xBBF9, 0xBC13, L"???" },
    ASCIIRange{ 0xBC14, 0xBC14, L"??" },
    ASCIIRange{ 0xBC15, 0xBC2F, L"???" },
    ASCIIRange{ 0xBC30, 0xBC30, L"??" },
    ASCIIRange{ 0xBC31, 0xBC4B, L"???" },
    ASCIIRange{ 0xBC4C, 0xBC4C, L"??" },
    ASCIIRange{ 0xBC4D, 0xBC67, L"???" },
    ASCIIRange{ 0xBC68, 0xBC68, L"??" },
    ASCIIRange{ 0xBC69, 0xBC83, L"???" },
    ASCIIRange{ 0xBC84, 0xBC84, L"??" },
    ASCIIRange{ 0xBC85, 0xBC9F, L"???" },
    ASCIIRange{ 0xBCA0, 0xBCA0, L"??" },
    ASCIIRange{ 0xBCA1, 0xBCBB, L"???" },
    ASCIIRange{ 0xBCBC, 0xBCBC, L"??" },
    ASCIIRange{ 0xBCBD, 0xBCD7, L"???" },
    ASCIIRange{ 0xBCD8, 0xBCD8, L"??" },
    ASCIIRange{ 0xBCD9, 0xBCF3, L"???" },
    ASCIIRange{ 0xBCF4, 0xBCF4, L"??" },
    ASCIIRange{ 0xBCF5, 0xBD0F, L"???" },
    ASCIIRange{ 0xBD10, 0xBD10, L"??" },
    ASCIIRange{ 0xBD11, 0xBD2B, L"???" },
    ASCIIRange{ 0xBD2C, 0xBD2C, L"??" },
    ASCIIRange{ 0xBD2D, 0xBD47, L"???" },
    ASCIIRange{ 0xBD48, 0xBD48, L"??" },
    ASCIIRange{ 0xBD49, 0xBD63, L"???" },
    ASCIIRange{ 0xBD64, 0xBD64, L"??" },
    ASCIIRange{ 0xBD65, 0xBD7F, L"???" },
    ASCIIRange{ 0xBD80, 0xBD80, L"??" },
    ASCIIRange{ 0xBD81, 0xBD9B, L"???" },
    ASCIIRange{ 0xBD9C, 0xBD9C, L"??" },
    ASCIIRange{ 0xBD9D, 0xBDB7, L"???" },
    ASCIIRange{ 0xBDB8, 0xBDB8, L"??" },
    ASCIIRange{ 0xBDB9, 0xBDD3, L"???" },
    ASCIIRange{ 0xBDD4, 0xBDD4, L"??" },
    ASCIIRange{ 0xBDD5, 0xBDEF, L"???" },
    ASCIIRange{ 0xBDF0, 0xBDF0, L"??" },
    ASCIIRange{ 0xBDF1, 0xBE0B, L"???" },
    ASCIIRange{ 0xBE0C, 0xBE0C, L"??" },
    ASCIIRange{ 0xBE0D, 0xBE27, L"???" },
    ASCIIRange{ 0xBE28, 0xBE28, L"??" },
    ASCIIRange{ 0xBE29, 0xBE43, L"???" },
    ASCIIRange{ 0xBE44, 0xBE44, L"??" },
    ASCIIRange{ 0xBE45, 0xBE5F, L"???" },
    ASCIIRange{ 0xBE60, 0xBE60, L"??" },
    ASCIIRange{ 0xBE61, 0xBE7B, L"???" },
    ASCIIRange{ 0xBE7C, 0xBE7C, L"??" },
    ASCIIRange{ 0xBE7D, 0xBE97, L"???" },
    ASCIIRange{ 0xBE98, 0xBE98, L"??" },
    ASCIIRange{ 0xBE99, 0xBEB3, L"???" },
    ASCIIRange{ 0xBEB4, 0xBEB4, L"??" },
    ASCIIRange{ 0xBEB5, 0xBECF, L"???" },
    ASCIIRange{ 0xBED0, 0xBED0, L"??" },
    ASCIIRange{ 0xBED1, 0xBEEB, L"???" },
    ASCIIRange{ 0xBEEC, 0xBEEC, L"??" },
    ASCIIRange{ 0xBEED, 0xBF07, L"???" },
    ASCIIRange{ 0xBF08, 0xBF08, L"??" },
    ASCIIRange{ 0xBF09, 0xBF23, L"???" },
    ASCIIRange{ 0xBF24, 0xBF24, L"??" },
    ASCIIRange{ 0xBF25, 0xBF3F, L"???" },
    ASCIIRange{ 0xBF40, 0xBF40, L"??" },
    ASCIIRange{ 0xBF41, 0xBF5B, L"???" },
    ASCIIRange{ 0xBF5C, 0xBF5C, L"??" },
    ASCIIRange{ 0xBF5D, 0xBF77, L"???" },
    ASCIIRange{ 0xBF78, 0xBF78, L"??" },
    ASCIIRange{ 0xBF79, 0xBF93, L"???" },
    ASCIIRange{ 0xBF94, 0xBF94, L"??" },
    ASCIIRange{ 0xBF95, 0xBFAF, L"???" },
    ASCIIRange{ 0xBFB0, 0xBFB0, L"??" },
    ASCIIRange{ 0xBFB1, 0xBFCB, L"???" },
    ASCIIRange{ 0xBFCC, 0xBFCC, L"??" },
    ASCIIRange{ 0xBFCD, 0xBFE7, L"???" },
    ASCIIRange{ 0xBFE8, 0xBFE8, L"??" },
    ASCIIRange{ 0xBFE9, 0xC003, L"???" },
    ASCIIRange{ 0xC004, 0xC004, L"??" },
    ASCIIRange{ 0xC005, 0xC01F, L"???" },
    ASCIIRange{ 0xC020, 0xC020, L"??" },
    ASCIIRange{ 0xC021, 0xC03B, L"???" },
    ASCIIRange{ 0xC03C, 0xC03C, L"??" },
    ASCIIRange{ 0xC03D, 0xC057, L"???" },
    ASCIIRange{ 0xC058, 0xC058, L"??" },
    ASCIIRange{ 0xC059, 0xC073, L"???" },
    ASCIIRange{ 0xC074, 0xC074, L"??" },
    ASCIIRange{ 0xC075, 0xC08F, L"???" },
    ASCIIRange{ 0xC090, 0xC090, L"??" },
    ASCIIRange{ 0xC091, 0xC0AB, L"???" },
    ASCIIRange{ 0xC0AC, 0xC0AC, L"??" },
    ASCIIRange{ 0xC0AD, 0xC0C7, L"???" },
    ASCIIRange{ 0xC0C8, 0xC0C8, L"??" },
    ASCIIRange{ 0xC0C9, 0xC0E3, L"???" },
    ASCIIRange{ 0xC0E4, 0xC0E4, L"??" },
    ASCIIRange{ 0xC0E5, 0xC0FF, L"???" },
    ASCIIRange{ 0xC100, 0xC100, L"??" },
    ASCIIRange{ 0xC101, 0xC11B, L"???" },
    ASCIIRange{ 0xC11C, 0xC11C, L"??" },
    ASCIIRange{ 0xC11D, 0xC137, L"???" },
    ASCIIRange{ 0xC138, 0xC138, L"??" },
    ASCIIRange{ 0xC139, 0xC153, L"???" },
    ASCIIRange{ 0xC154, 0xC154, L"??" },
    ASCIIRange{ 0xC155, 0xC16F, L"???" },
    ASCIIRange{ 0xC170, 0xC170, L"??" },
    ASCIIRange{ 0xC171, 0xC18B, L"???" },
    ASCIIRange{ 0xC18C, 0xC18C, L"??" },
    ASCIIRange{ 0xC18D, 0xC1A7, L"???" },
    ASCIIRange{ 0xC1A8, 0xC1A8, L"??" },
    ASCIIRange{ 0xC1A9, 0xC1C3, L"???" },
    ASCIIRange{ 0xC1C4, 0xC1C4, L"??" },
    ASCIIRange{ 0xC1C5, 0xC1DF, L"???" },
    ASCIIRange{ 0xC1E0, 0xC1E0, L"??" },
    ASCIIRange{ 0xC1E1, 0xC1FB, L"???" },
    ASCIIRange{ 0xC1FC, 0xC1FC, L"??" },
    ASCIIRange{ 0xC1FD, 0xC217, L"???" },
    ASCIIRange{ 0xC218, 0xC218, L"??" },
    ASCIIRange{ 0xC219, 0xC233, L"???" },
    ASCIIRange{ 0xC234, 0xC234, L"??" },
    ASCIIRange{ 0xC235, 0xC24F, L"???" },
    ASCIIRange{ 0xC250, 0xC250, L"??" },
    ASCIIRange{ 0xC251, 0xC26B, L"???" },
    ASCIIRange{ 0xC26C, 0xC26C, L"??" },
    ASCIIRange{ 0xC26D, 0xC287, L"???" },
    ASCIIRange{ 0xC288, 0xC288, L"??" },
    ASCIIRange{ 0xC289, 0xC2A3, L"???" },
    ASCIIRange{ 0xC2A4, 0xC2A4, L"??" },
    ASCIIRange{ 0xC2A5, 0xC2BF, L"???" },
    ASCIIRange{ 0xC2C0, 0xC2C0, L"??" },
    ASCIIRange{ 0xC2C1, 0xC2DB, L"???" },
    ASCIIRange{ 0xC2DC, 0xC2DC, L"??" },
    ASCIIRange{ 0xC2DD, 0xC2F7, L"???" },
    ASCIIRange{ 0xC2F8, 0xC2F8, L"??" },
    ASCIIRange{ 0xC2F9, 0xC313, L"???" },
    ASCIIRange{ 0xC314, 0xC314, L"??" },
    ASCIIRange{ 0xC315, 0xC32F, L"???" },
    ASCIIRange{ 0xC330, 0xC330, L"??" },
    ASCIIRange{ 0xC331, 0xC34B, L"???" },
    ASCIIRange{ 0xC34C, 0xC34C, L"??" },
    ASCIIRange{ 0xC34D, 0xC367, L"???" },
    ASCIIRange{ 0xC368, 0xC368, L"??" },
    ASCIIRange{ 0xC369, 0xC383, L"???" },
    ASCIIRange{ 0xC384, 0xC384, L"??" },
    ASCIIRange{ 0xC385, 0xC39F, L"???" },
    ASCIIRange{ 0xC3A0, 0xC3A0, L"??" },
    ASCIIRange{ 0xC3A1, 0xC3BB, L"???" },
    ASCIIRange{ 0xC3BC, 0xC3BC, L"??" },
    ASCIIRange{ 0xC3BD, 0xC3D7, L"???" },
    ASCIIRange{ 0xC3D8, 0xC3D8, L"??" },
    ASCIIRange{ 0xC3D9, 0xC3F3, L"???" },
    ASCIIRange{ 0xC3F4, 0xC3F4, L"??" },
    ASCIIRange{ 0xC3F5, 0xC40F, L"???" },
    ASCIIRange{ 0xC410, 0xC410, L"??" },
    ASCIIRange{ 0xC411, 0xC42B, L"???" },
    ASCIIRange{ 0xC42C, 0xC42C, L"??" },
    ASCIIRange{ 0xC42D, 0xC447, L"???" },
    ASCIIRange{ 0xC448, 0xC448, L"??" },
    ASCIIRange{ 0xC449, 0xC463, L"???" },
    ASCIIRange{ 0xC464, 0xC464, L"??" },
    ASCIIRange{ 0xC465, 0xC47F, L"???" },
    ASCIIRange{ 0xC480, 0xC480, L"??" },
    ASCIIRange{ 0xC481, 0xC49B, L"???" },
    ASCIIRange{ 0xC49C, 0xC49C, L"??" },
    ASCIIRange{ 0xC49D, 0xC4B7, L"???" },
    ASCIIRange{ 0xC4B8, 0xC4B8, L"??" },
    ASCIIRange{ 0xC4B9, 0xC4D3, L"???" },
    ASCIIRange{ 0xC4D4, 0xC4D4, L"??" },
    ASCIIRange{ 0xC4D5, 0xC4EF, L"???" },
    ASCIIRange{ 0xC4F0, 0xC4F0, L"??" },
    ASCIIRange{ 0xC4F1, 0xC50B, L"???" },
    ASCIIRange{ 0xC50C, 0xC50C, L"??" },
    ASCIIRange{ 0xC50D, 0xC527, L"???" },
    ASCIIRange{ 0xC528, 0xC528, L"??" },
    ASCIIRange{ 0xC529, 0xC543, L"???" },
    ASCIIRange{ 0xC544, 0xC544, L"??" },
    ASCIIRange{ 0xC545, 0xC55F, L"???" },
    ASCIIRange{ 0xC560, 0xC560, L"??" },
    ASCIIRange{ 0xC561, 0xC57B, L"???" },
    ASCIIRange{ 0xC57C, 0xC57C, L"??" },
    ASCIIRange{ 0xC57D, 0xC597, L"???" },
    ASCIIRange{ 0xC598, 0xC598, L"??" },
    ASCIIRange{ 0xC599, 0xC5B3, L"???" },
    ASCIIRange{ 0xC5B4, 0xC5B4, L"??" },
    ASCIIRange{ 0xC5B5, 0xC5CF, L"???" },
    ASCIIRange{ 0xC5D0, 0xC5D0, L"??" },
    ASCIIRange{ 0xC5D1, 0xC5EB, L"???" },
    ASCIIRange{ 0xC5EC, 0xC5EC, L"??" },
    ASCIIRange{ 0xC5ED, 0xC607, L"???" },
    ASCIIRange{ 0xC608, 0xC608, L"??" },
    ASCIIRange{ 0xC609, 0xC623, L"???" },
    ASCIIRange{ 0xC624, 0xC624, L"??" },
    ASCIIRange{ 0xC625, 0xC63F, L"???" },
    ASCIIRange{ 0xC640, 0xC640, L"??" },
    ASCIIRange{ 0xC641, 0xC65B, L"???" },
    ASCIIRange{ 0xC65C, 0xC65C, L"??" },
    ASCIIRange{ 0xC65D, 0xC677, L"???" },
    ASCIIRange{ 0xC678, 0xC678, L"??" },
    ASCIIRange{ 0xC679, 0xC693, L"???" },
    ASCIIRange{ 0xC694, 0xC694, L"??" },
    ASCIIRange{ 0xC695, 0xC6AF, L"???" },
    ASCIIRange{ 0xC6B0, 0xC6B0, L"??" },
    ASCIIRange{ 0xC6B1, 0xC6CB, L"???" },
    ASCIIRange{ 0xC6CC, 0xC6CC, L"??" },
    ASCIIRange{ 0xC6CD, 0xC6E7, L"???" },
    ASCIIRange{ 0xC6E8, 0xC6E8, L"??" },
    ASCIIRange{ 0xC6E9, 0xC703, L"???" },
    ASCIIRange{ 0xC704, 0xC704, L"??" },
    ASCIIRange{ 0xC705, 0xC71F, L"???" },
    ASCIIRange{ 0xC720, 0xC720, L"??" },
    ASCIIRange{ 0xC721, 0xC73B, L"???" },
    ASCIIRange{ 0xC73C, 0xC73C, L"??" },
    ASCIIRange{ 0xC73D, 0xC757, L"???" },
    ASCIIRange{ 0xC758, 0xC758, L"??" },
    ASCIIRange{ 0xC759, 0xC773, L"???" },
    ASCIIRange{ 0xC774, 0xC774, L"??" },
    ASCIIRange{ 0xC775, 0xC78F, L"???" },
    ASCIIRange{ 0xC790, 0xC790, L"??" },
    ASCIIRange{ 0xC791, 0xC7AB, L"???" },
    ASCIIRange{ 0xC7AC, 0xC7AC, L"??" },
    ASCIIRange{ 0xC7AD, 0xC7C7, L"???" },
    ASCIIRange{ 0xC7C8, 0xC7C8, L"??" },
    ASCIIRange{ 0xC7C9, 0xC7E3, L"???" },
    ASCIIRange{ 0xC7E4, 0xC7E4, L"??" },
    ASCIIRange{ 0xC7E5, 0xC7FF, L"???" },
    ASCIIRange{ 0xC800, 0xC800, L"??" },
    ASCIIRange{ 0xC801, 0xC81B, L"???" },
    ASCIIRange{ 0xC81C, 0xC81C, L"??" },
    ASCIIRange{ 0xC81D, 0xC837, L"???" },
    ASCIIRange{ 0xC838, 0xC838, L"??" },
    ASCIIRange{ 0xC839, 0xC853, L"???" },
    ASCIIRange{ 0xC854, 0xC854, L"??" },
    ASCIIRange{ 0xC855, 0xC86F, L"???" },
    ASCIIRange{ 0xC870, 0xC870, L"??" },
    ASCIIRange{ 0xC871, 0xC88B, L"???" },
    ASCIIRange{ 0xC88C, 0xC88C, L"??" },
    ASCIIRange{ 0xC88D, 0xC8A7, L"???" },
    ASCIIRange{ 0xC8A8, 0xC8A8, L"??" },
    ASCIIRange{ 0xC8A9, 0xC8C3, L"???" },
    ASCIIRange{ 0xC8C4, 0xC8C4, L"??" },
    ASCIIRange{ 0xC8C5, 0xC8DF, L"???" },
    ASCIIRange{ 0xC8E0, 0xC8E0, L"??" },
    ASCIIRange{ 0xC8E1, 0xC8FB, L"???" },
    ASCIIRange{ 0xC8FC, 0xC8FC, L"??" },
    ASCIIRange{ 0xC8FD, 0xC917, L"???" },
    ASCIIRange{ 0xC918, 0xC918, L"??" },
    ASCIIRange{ 0xC919, 0xC933, L"???" },
    ASCIIRange{ 0xC934, 0xC934, L"??" },
    ASCIIRange{ 0xC935, 0xC94F, L"???" },
    ASCIIRange{ 0xC950, 0xC950, L"??" },
    ASCIIRange{ 0xC951, 0xC96B, L"???" },
    ASCIIRange{ 0xC96C, 0xC96C, L"??" },
    ASCIIRange{ 0xC96D, 0xC987, L"???" },
    ASCIIRange{ 0xC988, 0xC988, L"??" },
    ASCIIRange{ 0xC989, 0xC9A3, L"???" },
    ASCIIRange{ 0xC9A4, 0xC9A4, L"??" },
    ASCIIRange{ 0xC9A5, 0xC9BF, L"???" },
    ASCIIRange{ 0xC9C0, 0xC9C0, L"??" },
    ASCIIRange{ 0xC9C1, 0xC9DB, L"???" },
    ASCIIRange{ 0xC9DC, 0xC9DC, L"??" },
    ASCIIRange{ 0xC9DD, 0xC9F7, L"???" },
    ASCIIRange{ 0xC9F8, 0xC9F8, L"??" },
    ASCIIRange{ 0xC9F9, 0xCA13, L"???" },
    ASCIIRange{ 0xCA14, 0xCA14, L"??" },
    ASCIIRange{ 0xCA15, 0xCA2F, L"???" },
    ASCIIRange{ 0xCA30, 0xCA30, L"??" },
    ASCIIRange{ 0xCA31, 0xCA4B, L"???" },
    ASCIIRange{ 0xCA4C, 0xCA4C, L"??" },
    ASCIIRange{ 0xCA4D, 0xCA67, L"???" },
    ASCIIRange{ 0xCA68, 0xCA68, L"??" },
    ASCIIRange{ 0xCA69, 0xCA83, L"???" },
    ASCIIRange{ 0xCA84, 0xCA84, L"??" },
    ASCIIRange{ 0xCA85, 0xCA9F, L"???" },
    ASCIIRange{ 0xCAA0, 0xCAA0, L"??" },
    ASCIIRange{ 0xCAA1, 0xCABB, L"???" },
    ASCIIRange{ 0xCABC, 0xCABC, L"??" },
    ASCIIRange{ 0xCABD, 0xCAD7, L"???" },
    ASCIIRange{ 0xCAD8, 0xCAD8, L"??" },
    ASCIIRange{ 0xCAD9, 0xCAF3, L"???" },
    ASCIIRange{ 0xCAF4, 0xCAF4, L"??" },
    ASCIIRange{ 0xCAF5, 0xCB0F, L"???" },
    ASCIIRange{ 0xCB10, 0xCB10, L"??" },
    ASCIIRange{ 0xCB11, 0xCB2B, L"???" },
    ASCIIRange{ 0xCB2C, 0xCB2C, L"??" },
    ASCIIRange{ 0xCB2D, 0xCB47, L"???" },
    ASCIIRange{ 0xCB48, 0xCB48, L"??" },
    ASCIIRange{ 0xCB49, 0xCB63, L"???" },
    ASCIIRange{ 0xCB64, 0xCB64, L"??" },
    ASCIIRange{ 0xCB65, 0xCB7F, L"???" },
    ASCIIRange{ 0xCB80, 0xCB80, L"??" },
    ASCIIRange{ 0xCB81, 0xCB9B, L"???" },
    ASCIIRange{ 0xCB9C, 0xCB9C, L"??" },
    ASCIIRange{ 0xCB9D, 0xCBB7, L"???" },
    ASCIIRange{ 0xCBB8, 0xCBB8, L"??" },
    ASCIIRange{ 0xCBB9, 0xCBD3, L"???" },
    ASCIIRange{ 0xCBD4, 0xCBD4, L"??" },
    ASCIIRange{ 0xCBD5, 0xCBEF, L"???" },
    ASCIIRange{ 0xCBF0, 0xCBF0, L"??" },
    ASCIIRange{ 0xCBF1, 0xCC0B, L"???" },
    ASCIIRange{ 0xCC0C, 0xCC0C, L"??" },
    ASCIIRange{ 0xCC0D, 0xCC27, L"???" },
    ASCIIRange{ 0xCC28, 0xCC28, L"??" },
    ASCIIRange{ 0xCC29, 0xCC43, L"???" },
    ASCIIRange{ 0xCC44, 0xCC44, L"??" },
    ASCIIRange{ 0xCC45, 0xCC5F, L"???" },
    ASCIIRange{ 0xCC60, 0xCC60, L"??" },
    ASCIIRange{ 0xCC61, 0xCC7B, L"???" },
    ASCIIRange{ 0xCC7C, 0xCC7C, L"??" },
    ASCIIRange{ 0xCC7D, 0xCC97, L"???" },
    ASCIIRange{ 0xCC98, 0xCC98, L"??" },
    ASCIIRange{ 0xCC99, 0xCCB3, L"???" },
    ASCIIRange{ 0xCCB4, 0xCCB4, L"??" },
    ASCIIRange{ 0xCCB5, 0xCCCF, L"???" },
    ASCIIRange{ 0xCCD0, 0xCCD0, L"??" },
    ASCIIRange{ 0xCCD1, 0xCCEB, L"???" },
    ASCIIRange{ 0xCCEC, 0xCCEC, L"??" },
    ASCIIRange{ 0xCCED, 0xCD07, L"???" },
    ASCIIRange{ 0xCD08, 0xCD08, L"??" },
    ASCIIRange{ 0xCD09, 0xCD23, L"???" },
    ASCIIRange{ 0xCD24, 0xCD24, L"??" },
    ASCIIRange{ 0xCD25, 0xCD3F, L"???" },
    ASCIIRange{ 0xCD40, 0xCD40, L"??" },
    ASCIIRange{ 0xCD41, 0xCD5B, L"???" },
    ASCIIRange{ 0xCD5C, 0xCD5C, L"??" },
    ASCIIRange{ 0xCD5D, 0xCD77, L"???" },
    ASCIIRange{ 0xCD78, 0xCD78, L"??" },
    ASCIIRange{ 0xCD79, 0xCD93, L"???" },
    ASCIIRange{ 0xCD94, 0xCD94, L"??" },
    ASCIIRange{ 0xCD95, 0xCDAF, L"???" },
    ASCIIRange{ 0xCDB0, 0xCDB0, L"??" },
    ASCIIRange{ 0xCDB1, 0xCDCB, L"???" },
    ASCIIRange{ 0xCDCC, 0xCDCC, L"??" },
    ASCIIRange{ 0xCDCD, 0xCDE7, L"???" },
    ASCIIRange{ 0xCDE8, 0xCDE8, L"??" },
    ASCIIRange{ 0xCDE9, 0xCE03, L"???" },
    ASCIIRange{ 0xCE04, 0xCE04, L"??" },
    ASCIIRange{ 0xCE05, 0xCE1F, L"???" },
    ASCIIRange{ 0xCE20, 0xCE20, L"??" },
    ASCIIRange{ 0xCE21, 0xCE3B, L"???" },
    ASCIIRange{ 0xCE3C, 0xCE3C, L"??" },
    ASCIIRange{ 0xCE3D, 0xCE57, L"???" },
    ASCIIRange{ 0xCE58, 0xCE58, L"??" },
    ASCIIRange{ 0xCE59, 0xCE73, L"???" },
    ASCIIRange{ 0xCE74, 0xCE74, L"??" },
    ASCIIRange{ 0xCE75, 0xCE8F, L"???" },
    ASCIIRange{ 0xCE90, 0xCE90, L"??" },
    ASCIIRange{ 0xCE91, 0xCEAB, L"???" },
    ASCIIRange{ 0xCEAC, 0xCEAC, L"??" },
    ASCIIRange{ 0xCEAD, 0xCEC7, L"???" },
    ASCIIRange{ 0xCEC8, 0xCEC8, L"??" },
    ASCIIRange{ 0xCEC9, 0xCEE3, L"???" },
    ASCIIRange{ 0xCEE4, 0xCEE4, L"??" },
    ASCIIRange{ 0xCEE5, 0xCEFF, L"???" },
    ASCIIRange{ 0xCF00, 0xCF00, L"??" },
    ASCIIRange{ 0xCF01, 0xCF1B, L"???" },
    ASCIIRange{ 0xCF1C, 0xCF1C, L"??" },
    ASCIIRange{ 0xCF1D, 0xCF37, L"???" },
    ASCIIRange{ 0xCF38, 0xCF38, L"??" },
    ASCIIRange{ 0xCF39, 0xCF53, L"???" },
    ASCIIRange{ 0xCF54, 0xCF54, L"??" },
    ASCIIRange{ 0xCF55, 0xCF6F, L"???" },
    ASCIIRange{ 0xCF70, 0xCF70, L"??" },
    ASCIIRange{ 0xCF71, 0xCF8B, L"???" },
    ASCIIRange{ 0xCF8C, 0xCF8C, L"??" },
    ASCIIRange{ 0xCF8D, 0xCFA7, L"???" },
    ASCIIRange{ 0xCFA8, 0xCFA8, L"??" },
    ASCIIRange{ 0xCFA9, 0xCFC3, L"???" },
    ASCIIRange{ 0xCFC4, 0xCFC4, L"??" },
    ASCIIRange{ 0xCFC5, 0xCFDF, L"???" },
    ASCIIRange{ 0xCFE0, 0xCFE0, L"??" },
    ASCIIRange{ 0xCFE1, 0xCFFB, L"???" },
    ASCIIRange{ 0xCFFC, 0xCFFC, L"??" },
    ASCIIRange{ 0xCFFD, 0xD017, L"???" },
    ASCIIRange{ 0xD018, 0xD018, L"??" },
    ASCIIRange{ 0xD019, 0xD033, L"???" },
    ASCIIRange{ 0xD034, 0xD034, L"??" },
    ASCIIRange{ 0xD035, 0xD04F, L"???" },
    ASCIIRange{ 0xD050, 0xD050, L"??" },
    ASCIIRange{ 0xD051, 0xD06B, L"???" },
    ASCIIRange{ 0xD06C, 0xD06C, L"??" },
    ASCIIRange{ 0xD06D, 0xD087, L"???" },
    ASCIIRange{ 0xD088, 0xD088, L"??" },
    ASCIIRange{ 0xD089, 0xD0A3, L"???" },
    ASCIIRange{ 0xD0A4, 0xD0A4, L"??" },
    ASCIIRange{ 0xD0A5, 0xD0BF, L"???" },
    ASCIIRange{ 0xD0C0, 0xD0C0, L"??" },
    ASCIIRange{ 0xD0C1, 0xD0DB, L"???" },
    ASCIIRange{ 0xD0DC, 0xD0DC, L"??" },
    ASCIIRange{ 0xD0DD, 0xD0F7, L"???" },
    ASCIIRange{ 0xD0F8, 0xD0F8, L"??" },
    ASCIIRange{ 0xD0F9, 0xD113, L"???" },
    ASCIIRange{ 0xD114, 0xD114, L"??" },
    ASCIIRange{ 0xD115, 0xD12F, L"???" },
    ASCIIRange{ 0xD130, 0xD130, L"??" },
    ASCIIRange{ 0xD131, 0xD14B, L"???" },
    ASCIIRange{ 0xD14C, 0xD14C, L"??" },
    ASCIIRange{ 0xD14D, 0xD167, L"???" },
    ASCIIRange{ 0xD168, 0xD168, L"??" },
    ASCIIRange{ 0xD169, 0xD183, L"???" },
    ASCIIRange{ 0xD184, 0xD184, L"??" },
    ASCIIRange{ 0xD185, 0xD19F, L"???" },
    ASCIIRange{ 0xD1A0, 0xD1A0, L"??" },
    ASCIIRange{ 0xD1A1, 0xD1BB, L"???" },
    ASCIIRange{ 0xD1BC, 0xD1BC, L"??" },
    ASCIIRange{ 0xD1BD, 0xD1D7, L"???" },
    ASCIIRange{ 0xD1D8, 0xD1D8, L"??" },
    ASCIIRange{ 0xD1D9, 0xD1F3, L"???" },
    ASCIIRange{ 0xD1F4, 0xD1F4, L"??" },
    ASCIIRange{ 0xD1F5, 0xD20F, L"???" },
    ASCIIRange{ 0xD210, 0xD210, L"??" },
    ASCIIRange{ 0xD211, 0xD22B, L"???" },
    ASCIIRange{ 0xD22C, 0xD22C, L"??" },
    ASCIIRange{ 0xD22D, 0xD247, L"???" },
    ASCIIRange{ 0xD248, 0xD248, L"??" },
    ASCIIRange{ 0xD249, 0xD263, L"???" },
    ASCIIRange{ 0xD264, 0xD264, L"??" },
    ASCIIRange{ 0xD265, 0xD27F, L"???" },
    ASCIIRange{ 0xD280, 0xD280, L"??" },
    ASCIIRange{ 0xD281, 0xD29B, L"???" },
    ASCIIRange{ 0xD29C, 0xD29C, L"??" },
    ASCIIRange{ 0xD29D, 0xD2B7, L"???" },
    ASCIIRange{ 0xD2B8, 0xD2B8, L"??" },
    ASCIIRange{ 0xD2B9, 0xD2D3, L"???" },
    ASCIIRange{ 0xD2D4, 0xD2D4, L"??" },
    ASCIIRange{ 0xD2D5, 0xD2EF, L"???" },
    ASCIIRange{ 0xD2F0, 0xD2F0, L"??" },
    ASCIIRange{ 0xD2F1, 0xD30B, L"???" },
    ASCIIRange{ 0xD30C, 0xD30C, L"??" },
    ASCIIRange{ 0xD30D, 0xD327, L"???" },
    ASCIIRange{ 0xD328, 0xD328, L"??" },
    ASCIIRange{ 0xD329, 0xD343, L"???" },
    ASCIIRange{ 0xD344, 0xD344, L"??" },
    ASCIIRange{ 0xD345, 0xD35F, L"???" },
    ASCIIRange{ 0xD360, 0xD360, L"??" },
    ASCIIRange{ 0xD361, 0xD37B, L"???" },
    ASCIIRange{ 0xD37C, 0xD37C, L"??" },
    ASCIIRange{ 0xD37D, 0xD397, L"???" },
    ASCIIRange{ 0xD398, 0xD398, L"??" },
    ASCIIRange{ 0xD399, 0xD3B3, L"???" },
    ASCIIRange{ 0xD3B4, 0xD3B4, L"??" },
    ASCIIRange{ 0xD3B5, 0xD3CF, L"???" },
    ASCIIRange{ 0xD3D0, 0xD3D0, L"??" },
    ASCIIRange{ 0xD3D1, 0xD3EB, L"???" },
    ASCIIRange{ 0xD3EC, 0xD3EC, L"??" },
    ASCIIRange{ 0xD3ED, 0xD407, L"???" },
    ASCIIRange{ 0xD408, 0xD408, L"??" },
    ASCIIRange{ 0xD409, 0xD423, L"???" },
    ASCIIRange{ 0xD424, 0xD424, L"??" },
    ASCIIRange{ 0xD425, 0xD43F, L"???" },
    ASCIIRange{ 0xD440, 0xD440, L"??" },
    ASCIIRange{ 0xD441, 0xD45B, L"???" },
    ASCIIRange{ 0xD45C, 0xD45C, L"??" },
    ASCIIRange{ 0xD45D, 0xD477, L"???" },
    ASCIIRange{ 0xD478, 0xD478, L"??" },
    ASCIIRange{ 0xD479, 0xD493, L"???" },
    ASCIIRange{ 0xD494, 0xD494, L"??" },
    ASCIIRange{ 0xD495, 0xD4AF, L"???" },
    ASCIIRange{ 0xD4B0, 0xD4B0, L"??" },
    ASCIIRange{ 0xD4B1, 0xD4CB, L"???" },
    ASCIIRange{ 0xD4CC, 0xD4CC, L"??" },
    ASCIIRange{ 0xD4CD, 0xD4E7, L"???" },
    ASCIIRange{ 0xD4E8, 0xD4E8, L"??" },
    ASCIIRange{ 0xD4E9, 0xD503, L"???" },
    ASCIIRange{ 0xD504, 0xD504, L"??" },
    ASCIIRange{ 0xD505, 0xD51F, L"???" },
    ASCIIRange{ 0xD520, 0xD520, L"??" },
    ASCIIRange{ 0xD521, 0xD53B, L"???" },
    ASCIIRange{ 0xD53C, 0xD53C, L"??" },
    ASCIIRange{ 0xD53D, 0xD557, L"???" },
    ASCIIRange{ 0xD558, 0xD558, L"??" },
    ASCIIRange{ 0xD559, 0xD573, L"???" },
    ASCIIRange{ 0xD574, 0xD574, L"??" },
    ASCIIRange{ 0xD575, 0xD58F, L"???" },
    ASCIIRange{ 0xD590, 0xD590, L"??" },
    ASCIIRange{ 0xD591, 0xD5AB, L"???" },
    ASCIIRange{ 0xD5AC, 0xD5AC, L"??" },
    ASCIIRange{ 0xD5AD, 0xD5C7, L"???" },
    ASCIIRange{ 0xD5C8, 0xD5C8, L"??" },
    ASCIIRange{ 0xD5C9, 0xD5E3, L"???" },
    ASCIIRange{ 0xD5E4, 0xD5E4, L"??" },
    ASCIIRange{ 0xD5E5, 0xD5FF, L"???" },
    ASCIIRange{ 0xD600, 0xD600, L"??" },
    ASCIIRange{ 0xD601, 0xD61B, L"???" },
    ASCIIRange{ 0xD61C, 0xD61C, L"??" },
    ASCIIRange{ 0xD61D, 0xD637, L"???" },
    ASCIIRange{ 0xD638, 0xD638, L"??" },
    ASCIIRange{ 0xD639, 0xD653, L"???" },
    ASCIIRange{ 0xD654, 0xD654, L"??" },
    ASCIIRange{ 0xD655, 0xD66F, L"???" },
    ASCIIRange{ 0xD670, 0xD670, L"??" },
    ASCIIRange{ 0xD671, 0xD68B, L"???" },
    ASCIIRange{ 0xD68C, 0xD68C, L"??" },
    ASCIIRange{ 0xD68D, 0xD6A7, L"???" },
    ASCIIRange{ 0xD6A8, 0xD6A8, L"??" },
    ASCIIRange{ 0xD6A9, 0xD6C3, L"???" },
    ASCIIRange{ 0xD6C4, 0xD6C4, L"??" },
    ASCIIRange{ 0xD6C5, 0xD6DF, L"???" },
    ASCIIRange{ 0xD6E0, 0xD6E0, L"??" },
    ASCIIRange{ 0xD6E1, 0xD6FB, L"???" },
    ASCIIRange{ 0xD6FC, 0xD6FC, L"??" },
    ASCIIRange{ 0xD6FD, 0xD717, L"???" },
    ASCIIRange{ 0xD718, 0xD718, L"??" },
    ASCIIRange{ 0xD719, 0xD733, L"???" },
    ASCIIRange{ 0xD734, 0xD734, L"??" },
    ASCIIRange{ 0xD735, 0xD74F, L"???" },
    ASCIIRange{ 0xD750, 0xD750, L"??" },
    ASCIIRange{ 0xD751, 0xD76B, L"???" },
    ASCIIRange{ 0xD76C, 0xD76C, L"??" },
    ASCIIRange{ 0xD76D, 0xD787, L"???" },
    ASCIIRange{ 0xD788, 0xD788, L"??" },
    ASCIIRange{ 0xD789, 0xD7A3, L"???" },
    ASCIIRange{ 0xD800, 0xDFFF, L"" },
    ASCIIRange{ 0xFACF, 0xFAD1, L"??" },
    ASCIIRange{ 0xFAD5, 0xFAD7, L"??" },
    ASCIIRange{ 0xFB05, 0xFB05, L"st" },
    ASCIIRange{ 0xFB13, 0xFB17, L"??" },
    ASCIIRange{ 0xFB1E, 0xFB1E, L"" },
    ASCIIRange{ 0xFB29, 0xFB29, L"+" },
    ASCIIRange{ 0xFB4F, 0xFB4F, L"??" },
    ASCIIRange{ 0xFBDD, 0xFBDD, L"??" },
    ASCIIRange{ 0xFBEA, 0xFBFB, L"??" },
    ASCIIRange{ 0xFC00, 0xFC5A, L"??" },
    ASCIIRange{ 0xFC5E, 0xFC63, L" " },
    ASCIIRange{ 0xFC64, 0xFC8F, L"??" },
    ASCIIRange{ 0xFC91, 0xFCD8, L"??" },
    ASCIIRange{ 0xFCDA, 0xFCF1, L"??" },
    ASCIIRange{ 0xFCF5, 0xFD3B, L"??" },
    ASCIIRange{ 0xFD50, 0xFD8F, L"???" },
    ASCIIRange{ 0xFD92, 0xFDC7, L"???" },
    ASCIIRange{ 0xFDD0, 0xFDEF, L"" },
    ASCIIRange{ 0xFDF0, 0xFDF1, L"???" },
    ASCIIRange{ 0xFDF2, 0xFDF8, L"????" },
    ASCIIRange{ 0xFDF9, 0xFDF9, L"???" },
    ASCIIRange{ 0xFDFA, 0xFDFA, L"??? ???? ???? ????" },
    ASCIIRange{ 0xFDFB, 0xFDFB, L"?? ?????" },
    ASCIIRange{ 0xFDFC, 0xFDFC, L"????" },
    ASCIIRange{ 0xFE00, 0xFE0F, L"" },
    ASCIIRange{ 0xFE10, 0xFE10, L"," },
    ASCIIRange{ 0xFE13, 0xFE13, L":" },
    ASCIIRange{ 0xFE14, 0xFE14, L";" },
    ASCIIRange{ 0xFE15, 0xFE15, L"!" },
    ASCIIRange{ 0xFE19, 0xFE19, L"..." },
    ASCIIRange{ 0xFE20, 0xFE23, L"" },
    ASCIIRange{ 0xFE30, 0xFE30, L".." },
    ASCIIRange{ 0xFE33, 0xFE34, L"_" },
    ASCIIRange{ 0xFE35, 0xFE35, L"(" },
    ASCIIRange{ 0xFE36, 0xFE36, L")" },
    ASCIIRange{ 0xFE37, 0xFE37, L"{" },
    ASCIIRange{ 0xFE38, 0xFE38, L"}" },
    ASCIIRange{ 0xFE47, 0xFE47, L"[" },
    ASCIIRange{ 0xFE48, 0xFE48, L"]" },
    ASCIIRange{ 0xFE49, 0xFE4C, L" " },
    ASCIIRange{ 0xFE4D, 0xFE4F, L"_" },
    ASCIIRange{ 0xFE50, 0xFE50, L"," },
    ASCIIRange{ 0xFE52, 0xFE52, L"." },
    ASCIIRange{ 0xFE54, 0xFE54, L";" },
    ASCIIRange{ 0xFE55, 0xFE55, L":" },
    ASCIIRange{ 0xFE57, 0xFE57, L"!" },
    ASCIIRange{ 0xFE59, 0xFE59, L"(" },
    ASCIIRange{ 0xFE5A, 0xFE5A, L")" },
    ASCIIRange{ 0xFE5B, 0xFE5B, L"{" },
    ASCIIRange{ 0xFE5C, 0xFE5C, L"}" },
    ASCIIRange{ 0xFE5F, 0xFE5F, L"#" },
    ASCIIRange{ 0xFE60, 0xFE60, L"&" },
    ASCIIRange{ 0xFE61, 0xFE61, L"*" },
    ASCIIRange{ 0xFE62, 0xFE62, L"+" },
    ASCIIRange{ 0xFE63, 0xFE63, L"-" },
    ASCIIRange{ 0xFE64, 0xFE64, L"<" },
    ASCIIRange{ 0xFE65, 0xFE65, L">" },
    ASCIIRange{ 0xFE66, 0xFE66, L"=" },
    ASCIIRange{ 0xFE68, 0xFE68, L"\\" },
    ASCIIRange{ 0xFE69, 0xFE69, L"$" },
    ASCIIRange{ 0xFE6A, 0xFE6A, L"%" },
    ASCIIRange{ 0xFE6B, 0xFE6B, L"@" },
    ASCIIRange{ 0xFE70, 0xFE70, L" " },
    ASCIIRange{ 0xFE72, 0xFE72, L" " },
    ASCIIRange{ 0xFE74, 0xFE74, L" " },
    ASCIIRange{ 0xFE76, 0xFE76, L" " },
    ASCIIRange{ 0xFE78, 0xFE78, L" " },
    ASCIIRange{ 0xFE7A, 0xFE7A, L" " },
    ASCIIRange{ 0xFE7C, 0xFE7C, L" " },
    ASCIIRange{ 0xFE7E, 0xFE7E, L" " },
    ASCIIRange{ 0xFEF5, 0xFEFC, L"??" },
    ASCIIRange{ 0xFF40, 0xFF40, L"`" },
    ASCIIRange{ 0xFF5C, 0xFF5C, L"|" },
    ASCIIRange{ 0xFF9E, 0xFF9F, L"" },
    ASCIIRange{ 0xFFE3, 0xFFE3, L" " },
    ASCIIRange{ 0xFFFE, 0xFFFF, L"" },
};

/// Returns the NFKD-derived ASCII expansion of character from the fixed lookup table.
/// Returns an empty string for removed code units and '?' when no range matches.
std::wstring ASCII::Normalize(wchar_t character) {
    std::size_t first = 0;
    std::size_t last = std::size(NORMALIZATION_RANGES);
    while (first < last) {
        std::size_t middle = first + (last - first) / 2;
        const ASCIIRange& range = NORMALIZATION_RANGES[middle];
        if (character < range.first) {
            last = middle;
        } else if (character > range.last) {
            first = middle + 1;
        } else {
            return range.text;
        }
    }
    return L"?";
}

/// Converts ASCII uppercase letters after the first code unit of text to lowercase in place.
/// Leaves the first code unit unchanged and does not depend on the current locale.
void ASCII::LowerTail(std::wstring& text) {
    for (std::size_t index = 1; index < text.size(); index++) {
        if (text[index] >= L'A' && text[index] <= L'Z') {
            text[index] += L'a' - L'A';
        }
    }
}

/// Returns true for Windows invalid-path characters, including control characters.
/// Checks the code unit only; complete path syntax is not validated.
bool ASCII::IsInvalidPathCharacter(wchar_t character) {
    return character < 32 || character == L'"' || character == L'<' || character == L'>' || character == L'|';
}

/// Returns true for Windows invalid-file-name characters, including separators and wildcards.
/// Includes the invalid-path character set and does not validate reserved file names.
bool ASCII::IsInvalidFileNameCharacter(wchar_t character) {
    return IsInvalidPathCharacter(character)
        || character == L':'
        || character == L'*'
        || character == L'?'
        || character == L'\\'
        || character == L'/';
}

/// Returns true for a UTF-16 code unit in U+0000-U+007F, including control characters.
bool ASCII::IsASCII(wchar_t character) {
    return character < 128;
}

/// Returns true when every UTF-16 code unit in text is ASCII; an empty input returns true.
bool ASCII::IsASCII(std::wstring_view text) {
    for (wchar_t character : text) {
        if (!IsASCII(character)) {
            return false;
        }
    }
    return true;
}

/// Returns true for code units in U+0400-U+052F, U+1C80-U+1C8F, U+2DE0-U+2DFF or U+A640-U+A69F.
/// These ranges include Cyrillic combining marks.
bool ASCII::IsCyrillic(wchar_t character) {
    return character >= 0x0400 && character <= 0x052F
        || character >= 0x1C80 && character <= 0x1C8F
        || character >= 0x2DE0 && character <= 0x2DFF
        || character >= 0xA640 && character <= 0xA69F;
}

/// Converts one UTF-16 code unit using fixed transliteration mappings and NFKD lookup data.
/// When preserveCyrillic is true, recognized Cyrillic code units are returned unchanged.
/// Unknown normalized characters become '?'; selected signs and individual surrogates are removed.
std::wstring ASCII::Convert(wchar_t character, bool preserveCyrillic) {
    if (IsASCII(character) || preserveCyrillic && IsCyrillic(character)) {
        return std::wstring(1, character);
    }
    switch (character) {
        case 0x00C0: // À  [LATIN CAPITAL LETTER A WITH GRAVE]
        case 0x00C1: // Á  [LATIN CAPITAL LETTER A WITH ACUTE]
        case 0x00C2: // Â  [LATIN CAPITAL LETTER A WITH CIRCUMFLEX]
        case 0x00C3: // Ã  [LATIN CAPITAL LETTER A WITH TILDE]
        case 0x00C4: // Ä  [LATIN CAPITAL LETTER A WITH DIAERESIS]
        case 0x00C5: // Å  [LATIN CAPITAL LETTER A WITH RING ABOVE]
        case 0x0100: // Ā  [LATIN CAPITAL LETTER A WITH MACRON]
        case 0x0102: // Ă  [LATIN CAPITAL LETTER A WITH BREVE]
        case 0x0104: // Ą  [LATIN CAPITAL LETTER A WITH OGONEK]
        case 0x01CD: // Ǎ  [LATIN CAPITAL LETTER A WITH CARON]
        case 0x01DE: // Ǟ  [LATIN CAPITAL LETTER A WITH DIAERESIS AND MACRON]
        case 0x01E0: // Ǡ  [LATIN CAPITAL LETTER A WITH DOT ABOVE AND MACRON]
        case 0x01FA: // Ǻ  [LATIN CAPITAL LETTER A WITH RING ABOVE AND ACUTE]
        case 0x0200: // Ȁ  [LATIN CAPITAL LETTER A WITH DOUBLE GRAVE]
        case 0x0202: // Ȃ  [LATIN CAPITAL LETTER A WITH INVERTED BREVE]
        case 0x0226: // Ȧ  [LATIN CAPITAL LETTER A WITH DOT ABOVE]
        case 0x023A: // Ⱥ  [LATIN CAPITAL LETTER A WITH STROKE]
        case 0x1D00: // ᴀ  [LATIN LETTER SMALL CAPITAL A]
        case 0x1E00: // Ḁ  [LATIN CAPITAL LETTER A WITH RING BELOW]
        case 0x1EA0: // Ạ  [LATIN CAPITAL LETTER A WITH DOT BELOW]
        case 0x1EA2: // Ả  [LATIN CAPITAL LETTER A WITH HOOK ABOVE]
        case 0x1EA4: // Ấ  [LATIN CAPITAL LETTER A WITH CIRCUMFLEX AND ACUTE]
        case 0x1EA6: // Ầ  [LATIN CAPITAL LETTER A WITH CIRCUMFLEX AND GRAVE]
        case 0x1EA8: // Ẩ  [LATIN CAPITAL LETTER A WITH CIRCUMFLEX AND HOOK ABOVE]
        case 0x1EAA: // Ẫ  [LATIN CAPITAL LETTER A WITH CIRCUMFLEX AND TILDE]
        case 0x1EAC: // Ậ  [LATIN CAPITAL LETTER A WITH CIRCUMFLEX AND DOT BELOW]
        case 0x1EAE: // Ắ  [LATIN CAPITAL LETTER A WITH BREVE AND ACUTE]
        case 0x1EB0: // Ằ  [LATIN CAPITAL LETTER A WITH BREVE AND GRAVE]
        case 0x1EB2: // Ẳ  [LATIN CAPITAL LETTER A WITH BREVE AND HOOK ABOVE]
        case 0x1EB4: // Ẵ  [LATIN CAPITAL LETTER A WITH BREVE AND TILDE]
        case 0x1EB6: // Ặ  [LATIN CAPITAL LETTER A WITH BREVE AND DOT BELOW]
        case 0x24B6: // Ⓐ  [CIRCLED LATIN CAPITAL LETTER A]
        case 0xFF21: // Ａ  [FULLWIDTH LATIN CAPITAL LETTER A]
        case 0x0391: // Α  [GREEK CAPITAL LETTER ALPHA]
        case 0x0386: // Ά  [GREEK CAPITAL LETTER ALPHA WITH TONOS]
        case 0x2C80: // Ⲁ  [COPTIC CAPITAL LETTER ALFA]
        case 0x2C6D: // Ɑ  [LATIN CAPITAL LETTER ALPHA]
        case 0x0410: // А  [CYRILLIC CAPITAL LETTER A]
        case 0x2C00: // Ⰰ  [GLAGOLITIC CAPITAL LETTER AZU]
        case 0x2C2D: // Ⱝ  [GLAGOLITIC CAPITAL LETTER TROKUTASTI A]
        case 0x16A8: // ᚨ  [RUNIC LETTER ANSUZ A]
        case 0x16AA: // ᚪ  [RUNIC LETTER AC A]
        case 0x16AB: // ᚫ  [RUNIC LETTER AESC]
        case 0x16AC: // ᚬ  [RUNIC LETTER LONG-BRANCH-OSS O]
        case 0x16AD: // ᚭ  [RUNIC LETTER SHORT-TWIG-OSS O]
        case 0x16C6: // ᛆ  [RUNIC LETTER SHORT-TWIG-AR A]
        case 0x16F8: // ᛸ  [RUNIC LETTER FRANKS CASKET AESC]
            return L"A";
        case 0x00E0: // à  [LATIN SMALL LETTER A WITH GRAVE]
        case 0x00E1: // á  [LATIN SMALL LETTER A WITH ACUTE]
        case 0x00E2: // â  [LATIN SMALL LETTER A WITH CIRCUMFLEX]
        case 0x00E3: // ã  [LATIN SMALL LETTER A WITH TILDE]
        case 0x00E4: // ä  [LATIN SMALL LETTER A WITH DIAERESIS]
        case 0x00E5: // å  [LATIN SMALL LETTER A WITH RING ABOVE]
        case 0x0101: // ā  [LATIN SMALL LETTER A WITH MACRON]
        case 0x0103: // ă  [LATIN SMALL LETTER A WITH BREVE]
        case 0x0105: // ą  [LATIN SMALL LETTER A WITH OGONEK]
        case 0x01CE: // ǎ  [LATIN SMALL LETTER A WITH CARON]
        case 0x01DF: // ǟ  [LATIN SMALL LETTER A WITH DIAERESIS AND MACRON]
        case 0x01E1: // ǡ  [LATIN SMALL LETTER A WITH DOT ABOVE AND MACRON]
        case 0x01FB: // ǻ  [LATIN SMALL LETTER A WITH RING ABOVE AND ACUTE]
        case 0x0201: // ȁ  [LATIN SMALL LETTER A WITH DOUBLE GRAVE]
        case 0x0203: // ȃ  [LATIN SMALL LETTER A WITH INVERTED BREVE]
        case 0x0227: // ȧ  [LATIN SMALL LETTER A WITH DOT ABOVE]
        case 0x0250: // ɐ  [LATIN SMALL LETTER TURNED A]
        case 0x1D8F: // ᶏ  [LATIN SMALL LETTER A WITH RETROFLEX HOOK]
        case 0x1E01: // ḁ  [LATIN SMALL LETTER A WITH RING BELOW]
        case 0x1E9A: // ẚ  [LATIN SMALL LETTER A WITH RIGHT HALF RING]
        case 0x1EA1: // ạ  [LATIN SMALL LETTER A WITH DOT BELOW]
        case 0x1EA3: // ả  [LATIN SMALL LETTER A WITH HOOK ABOVE]
        case 0x1EA5: // ấ  [LATIN SMALL LETTER A WITH CIRCUMFLEX AND ACUTE]
        case 0x1EA7: // ầ  [LATIN SMALL LETTER A WITH CIRCUMFLEX AND GRAVE]
        case 0x1EA9: // ẩ  [LATIN SMALL LETTER A WITH CIRCUMFLEX AND HOOK ABOVE]
        case 0x1EAB: // ẫ  [LATIN SMALL LETTER A WITH CIRCUMFLEX AND TILDE]
        case 0x1EAD: // ậ  [LATIN SMALL LETTER A WITH CIRCUMFLEX AND DOT BELOW]
        case 0x1EAF: // ắ  [LATIN SMALL LETTER A WITH BREVE AND ACUTE]
        case 0x1EB1: // ằ  [LATIN SMALL LETTER A WITH BREVE AND GRAVE]
        case 0x1EB3: // ẳ  [LATIN SMALL LETTER A WITH BREVE AND HOOK ABOVE]
        case 0x1EB5: // ẵ  [LATIN SMALL LETTER A WITH BREVE AND TILDE]
        case 0x1EB7: // ặ  [LATIN SMALL LETTER A WITH BREVE AND DOT BELOW]
        case 0x2090: // ₐ  [LATIN SUBSCRIPT SMALL LETTER A]
        case 0x24D0: // ⓐ  [CIRCLED LATIN SMALL LETTER A]
        case 0x2C65: // ⱥ  [LATIN SMALL LETTER A WITH STROKE]
        case 0x2C6F: // Ɐ  [LATIN CAPITAL LETTER TURNED A]
        case 0xFF41: // ａ  [FULLWIDTH LATIN SMALL LETTER A]
        case 0x00AA: // ª  [FEMININE ORDINAL INDICATOR]
        case 0x03B1: // α  [GREEK SMALL LETTER ALPHA]
        case 0x03AC: // ά  [GREEK SMALL LETTER ALPHA WITH TONOS]
        case 0x2C81: // ⲁ  [COPTIC SMALL LETTER ALFA]
        case 0x0251: // ɑ  [LATIN SMALL LETTER ALPHA]
        case 0x0252: // ɒ  [LATIN SMALL LETTER TURNED ALPHA]
        case 0x1D90: // ᶐ  [LATIN SMALL LETTER ALPHA WITH RETROFLEX HOOK]
        case 0x1D45: // ᵅ  [MODIFIER LETTER SMALL ALPHA]
        case 0x1D9B: // ᶛ  [MODIFIER LETTER SMALL TURNED ALPHA]
        case 0x0430: // а  [CYRILLIC SMALL LETTER A]
        case 0x2C30: // ⰰ  [GLAGOLITIC SMALL LETTER AZU]
        case 0x2C5D: // ⱝ  [GLAGOLITIC SMALL LETTER TROKUTASTI A]
            return L"a";
        case 0xA732: // Ꜳ  [LATIN CAPITAL LETTER AA]
            return L"AA";
        case 0x16F7: // ᛷ  [RUNIC LETTER FRANKS CASKET AC]
            return L"AC";
        case 0x00C6: // Æ  [LATIN CAPITAL LETTER AE]
        case 0x01E2: // Ǣ  [LATIN CAPITAL LETTER AE WITH MACRON]
        case 0x01FC: // Ǽ  [LATIN CAPITAL LETTER AE WITH ACUTE]
        case 0x1D01: // ᴁ  [LATIN LETTER SMALL CAPITAL AE]
        case 0x16C5: // ᛅ  [RUNIC LETTER LONG-BRANCH-AR AE]
            return L"AE";
        case 0xA734: // Ꜵ  [LATIN CAPITAL LETTER AO]
            return L"AO";
        case 0xA736: // Ꜷ  [LATIN CAPITAL LETTER AU]
            return L"AU";
        case 0xA738: // Ꜹ  [LATIN CAPITAL LETTER AV]
        case 0xA73A: // Ꜻ  [LATIN CAPITAL LETTER AV WITH HORIZONTAL BAR]
            return L"AV";
        case 0xA73C: // Ꜽ  [LATIN CAPITAL LETTER AY]
            return L"AY";
        case 0x249C: // ⒜  [PARENTHESIZED LATIN SMALL LETTER A]
            return L"(a)";
        case 0xA733: // ꜳ  [LATIN SMALL LETTER AA]
            return L"aa";
        case 0x00E6: // æ  [LATIN SMALL LETTER AE]
        case 0x01E3: // ǣ  [LATIN SMALL LETTER AE WITH MACRON]
        case 0x01FD: // ǽ  [LATIN SMALL LETTER AE WITH ACUTE]
        case 0x1D02: // ᴂ  [LATIN SMALL LETTER TURNED AE]
            return L"ae";
        case 0xA735: // ꜵ  [LATIN SMALL LETTER AO]
            return L"ao";
        case 0xA737: // ꜷ  [LATIN SMALL LETTER AU]
            return L"au";
        case 0xA739: // ꜹ  [LATIN SMALL LETTER AV]
        case 0xA73B: // ꜻ  [LATIN SMALL LETTER AV WITH HORIZONTAL BAR]
            return L"av";
        case 0xA73D: // ꜽ  [LATIN SMALL LETTER AY]
            return L"ay";
        case 0x0181: // Ɓ  [LATIN CAPITAL LETTER B WITH HOOK]
        case 0x0182: // Ƃ  [LATIN CAPITAL LETTER B WITH TOPBAR]
        case 0x0243: // Ƀ  [LATIN CAPITAL LETTER B WITH STROKE]
        case 0x0299: // ʙ  [LATIN LETTER SMALL CAPITAL B]
        case 0x1D03: // ᴃ  [LATIN LETTER SMALL CAPITAL BARRED B]
        case 0x1E02: // Ḃ  [LATIN CAPITAL LETTER B WITH DOT ABOVE]
        case 0x1E04: // Ḅ  [LATIN CAPITAL LETTER B WITH DOT BELOW]
        case 0x1E06: // Ḇ  [LATIN CAPITAL LETTER B WITH LINE BELOW]
        case 0x24B7: // Ⓑ  [CIRCLED LATIN CAPITAL LETTER B]
        case 0xFF22: // Ｂ  [FULLWIDTH LATIN CAPITAL LETTER B]
        case 0x0392: // Β  [GREEK CAPITAL LETTER BETA]
        case 0xA7B4: // Ꞵ  [LATIN CAPITAL LETTER BETA]
        case 0x0411: // Б  [CYRILLIC CAPITAL LETTER BE]
        case 0x2C01: // Ⰱ  [GLAGOLITIC CAPITAL LETTER BUKY]
        case 0x16D2: // ᛒ  [RUNIC LETTER BERKANAN BEORC BJARKAN B]
        case 0x16D3: // ᛓ  [RUNIC LETTER SHORT-TWIG-BJARKAN B]
            return L"B";
        case 0x0180: // ƀ  [LATIN SMALL LETTER B WITH STROKE]
        case 0x0183: // ƃ  [LATIN SMALL LETTER B WITH TOPBAR]
        case 0x0253: // ɓ  [LATIN SMALL LETTER B WITH HOOK]
        case 0x1D6C: // ᵬ  [LATIN SMALL LETTER B WITH MIDDLE TILDE]
        case 0x1D80: // ᶀ  [LATIN SMALL LETTER B WITH PALATAL HOOK]
        case 0x1E03: // ḃ  [LATIN SMALL LETTER B WITH DOT ABOVE]
        case 0x1E05: // ḅ  [LATIN SMALL LETTER B WITH DOT BELOW]
        case 0x1E07: // ḇ  [LATIN SMALL LETTER B WITH LINE BELOW]
        case 0x24D1: // ⓑ  [CIRCLED LATIN SMALL LETTER B]
        case 0xFF42: // ｂ  [FULLWIDTH LATIN SMALL LETTER B]
        case 0x03B2: // β  [GREEK SMALL LETTER BETA]
        case 0x03D0: // ϐ  [GREEK BETA SYMBOL]
        case 0x1D5D: // ᵝ  [MODIFIER LETTER SMALL BETA]
        case 0x1D66: // ᵦ  [GREEK SUBSCRIPT SMALL LETTER BETA]
        case 0xA7B5: // ꞵ  [LATIN SMALL LETTER BETA]
        case 0x0431: // б  [CYRILLIC SMALL LETTER BE]
        case 0x2C31: // ⰱ  [GLAGOLITIC SMALL LETTER BUKY]
            return L"b";
        case 0x249D: // ⒝  [PARENTHESIZED LATIN SMALL LETTER B]
            return L"(b)";
        case 0x00C7: // Ç  [LATIN CAPITAL LETTER C WITH CEDILLA]
        case 0x0106: // Ć  [LATIN CAPITAL LETTER C WITH ACUTE]
        case 0x0108: // Ĉ  [LATIN CAPITAL LETTER C WITH CIRCUMFLEX]
        case 0x010A: // Ċ  [LATIN CAPITAL LETTER C WITH DOT ABOVE]
        case 0x010C: // Č  [LATIN CAPITAL LETTER C WITH CARON]
        case 0x0187: // Ƈ  [LATIN CAPITAL LETTER C WITH HOOK]
        case 0x023B: // Ȼ  [LATIN CAPITAL LETTER C WITH STROKE]
        case 0x0297: // ʗ  [LATIN LETTER STRETCHED C]
        case 0x1D04: // ᴄ  [LATIN LETTER SMALL CAPITAL C]
        case 0x1E08: // Ḉ  [LATIN CAPITAL LETTER C WITH CEDILLA AND ACUTE]
        case 0x24B8: // Ⓒ  [CIRCLED LATIN CAPITAL LETTER C]
        case 0xFF23: // Ｃ  [FULLWIDTH LATIN CAPITAL LETTER C]
        case 0x16CD: // ᛍ  [RUNIC LETTER C]
        case 0x16B3: // ᚳ  [RUNIC LETTER CEN]
            return L"C";
        case 0x00E7: // ç  [LATIN SMALL LETTER C WITH CEDILLA]
        case 0x0107: // ć  [LATIN SMALL LETTER C WITH ACUTE]
        case 0x0109: // ĉ  [LATIN SMALL LETTER C WITH CIRCUMFLEX]
        case 0x010B: // ċ  [LATIN SMALL LETTER C WITH DOT ABOVE]
        case 0x010D: // č  [LATIN SMALL LETTER C WITH CARON]
        case 0x0188: // ƈ  [LATIN SMALL LETTER C WITH HOOK]
        case 0x023C: // ȼ  [LATIN SMALL LETTER C WITH STROKE]
        case 0x0255: // ɕ  [LATIN SMALL LETTER C WITH CURL]
        case 0x1E09: // ḉ  [LATIN SMALL LETTER C WITH CEDILLA AND ACUTE]
        case 0x2184: // ↄ  [LATIN SMALL LETTER REVERSED C]
        case 0x24D2: // ⓒ  [CIRCLED LATIN SMALL LETTER C]
        case 0xA73E: // Ꜿ  [LATIN CAPITAL LETTER REVERSED C WITH DOT]
        case 0xA73F: // ꜿ  [LATIN SMALL LETTER REVERSED C WITH DOT]
        case 0xFF43: // ｃ  [FULLWIDTH LATIN SMALL LETTER C]
        case 0x00A2: // ¢  [CENT SIGN]
            return L"c";
        case 0x249E: // ⒞  [PARENTHESIZED LATIN SMALL LETTER C]
            return L"(c)";
        case 0x00D0: // Ð  [LATIN CAPITAL LETTER ETH]
        case 0x010E: // Ď  [LATIN CAPITAL LETTER D WITH CARON]
        case 0x0110: // Đ  [LATIN CAPITAL LETTER D WITH STROKE]
        case 0x0189: // Ɖ  [LATIN CAPITAL LETTER AFRICAN D]
        case 0x018A: // Ɗ  [LATIN CAPITAL LETTER D WITH HOOK]
        case 0x018B: // Ƌ  [LATIN CAPITAL LETTER D WITH TOPBAR]
        case 0x1D05: // ᴅ  [LATIN LETTER SMALL CAPITAL D]
        case 0x1D06: // ᴆ  [LATIN LETTER SMALL CAPITAL ETH]
        case 0x1E0A: // Ḋ  [LATIN CAPITAL LETTER D WITH DOT ABOVE]
        case 0x1E0C: // Ḍ  [LATIN CAPITAL LETTER D WITH DOT BELOW]
        case 0x1E0E: // Ḏ  [LATIN CAPITAL LETTER D WITH LINE BELOW]
        case 0x1E10: // Ḑ  [LATIN CAPITAL LETTER D WITH CEDILLA]
        case 0x1E12: // Ḓ  [LATIN CAPITAL LETTER D WITH CIRCUMFLEX BELOW]
        case 0x24B9: // Ⓓ  [CIRCLED LATIN CAPITAL LETTER D]
        case 0xA779: // Ꝺ  [LATIN CAPITAL LETTER INSULAR D]
        case 0xFF24: // Ｄ  [FULLWIDTH LATIN CAPITAL LETTER D]
        case 0x0394: // Δ  [GREEK CAPITAL LETTER DELTA]
        case 0x2C86: // Ⲇ  [COPTIC CAPITAL LETTER DALDA]
        case 0x0414: // Д  [CYRILLIC CAPITAL LETTER DE]
        case 0x2C04: // Ⰴ  [GLAGOLITIC CAPITAL LETTER DOBRO]
        case 0x16DE: // ᛞ  [RUNIC LETTER DAGAZ DAEG D]
        case 0x16D1: // ᛑ  [RUNIC LETTER D]
            return L"D";
        case 0x00F0: // ð  [LATIN SMALL LETTER ETH]
        case 0x010F: // ď  [LATIN SMALL LETTER D WITH CARON]
        case 0x0111: // đ  [LATIN SMALL LETTER D WITH STROKE]
        case 0x018C: // ƌ  [LATIN SMALL LETTER D WITH TOPBAR]
        case 0x0221: // ȡ  [LATIN SMALL LETTER D WITH CURL]
        case 0x0256: // ɖ  [LATIN SMALL LETTER D WITH TAIL]
        case 0x0257: // ɗ  [LATIN SMALL LETTER D WITH HOOK]
        case 0x1D6D: // ᵭ  [LATIN SMALL LETTER D WITH MIDDLE TILDE]
        case 0x1D81: // ᶁ  [LATIN SMALL LETTER D WITH PALATAL HOOK]
        case 0x1D91: // ᶑ  [LATIN SMALL LETTER D WITH HOOK AND TAIL]
        case 0x1E0B: // ḋ  [LATIN SMALL LETTER D WITH DOT ABOVE]
        case 0x1E0D: // ḍ  [LATIN SMALL LETTER D WITH DOT BELOW]
        case 0x1E0F: // ḏ  [LATIN SMALL LETTER D WITH LINE BELOW]
        case 0x1E11: // ḑ  [LATIN SMALL LETTER D WITH CEDILLA]
        case 0x1E13: // ḓ  [LATIN SMALL LETTER D WITH CIRCUMFLEX BELOW]
        case 0x24D3: // ⓓ  [CIRCLED LATIN SMALL LETTER D]
        case 0xA77A: // ꝺ  [LATIN SMALL LETTER INSULAR D]
        case 0xFF44: // ｄ  [FULLWIDTH LATIN SMALL LETTER D]
        case 0x03B4: // δ  [GREEK SMALL LETTER DELTA]
        case 0x1D5F: // ᵟ  [MODIFIER LETTER SMALL DELTA]
        case 0x2C87: // ⲇ  [COPTIC SMALL LETTER DALDA]
        case 0x1E9F: // ẟ  [LATIN SMALL LETTER DELTA]
        case 0x018D: // ƍ  [LATIN SMALL LETTER TURNED DELTA]
        case 0x0434: // д  [CYRILLIC SMALL LETTER DE]
        case 0x1C81: // ᲁ  [CYRILLIC SMALL LETTER LONG-LEGGED DE]
        case 0x2C34: // ⰴ  [GLAGOLITIC SMALL LETTER DOBRO]
            return L"d";
        case 0x01C4: // Ǆ  [LATIN CAPITAL LETTER DZ WITH CARON]
        case 0x01F1: // Ǳ  [LATIN CAPITAL LETTER DZ]
        case 0xA682: // Ꚃ  [CYRILLIC CAPITAL LETTER DZWE]
        case 0x0405: // Ѕ  [CYRILLIC CAPITAL LETTER DZE]
        case 0xA644: // Ꙅ  [CYRILLIC CAPITAL LETTER REVERSED DZE]
        case 0x0402: // Ђ  [CYRILLIC CAPITAL LETTER DJE]
        case 0x0403: // Ѓ  [CYRILLIC CAPITAL LETTER GJE]
        case 0xA648: // Ꙉ  [CYRILLIC CAPITAL LETTER DJERV]
        case 0x040F: // Џ  [CYRILLIC CAPITAL LETTER DZHE]
        case 0xA642: // Ꙃ  [CYRILLIC CAPITAL LETTER DZELO]
        case 0x2C07: // Ⰷ  [GLAGOLITIC CAPITAL LETTER DZELO]
        case 0x2C0C: // Ⰼ  [GLAGOLITIC CAPITAL LETTER DJERVI]
            return L"DZ";
        case 0x01C5: // ǅ  [LATIN CAPITAL LETTER D WITH SMALL LETTER Z WITH CARON]
        case 0x01F2: // ǲ  [LATIN CAPITAL LETTER D WITH SMALL LETTER Z]
            return L"Dz";
        case 0x249F: // ⒟  [PARENTHESIZED LATIN SMALL LETTER D]
            return L"(d)";
        case 0x0238: // ȸ  [LATIN SMALL LETTER DB DIGRAPH]
            return L"db";
        case 0x01C6: // ǆ  [LATIN SMALL LETTER DZ WITH CARON]
        case 0x01F3: // ǳ  [LATIN SMALL LETTER DZ]
        case 0x02A3: // ʣ  [LATIN SMALL LETTER DZ DIGRAPH]
        case 0x02A5: // ʥ  [LATIN SMALL LETTER DZ DIGRAPH WITH CURL]
        case 0xA683: // ꚃ  [CYRILLIC SMALL LETTER DZWE]
        case 0x0455: // ѕ  [CYRILLIC SMALL LETTER DZE]
        case 0xA645: // ꙅ  [CYRILLIC SMALL LETTER REVERSED DZE]
        case 0x0452: // ђ  [CYRILLIC SMALL LETTER DJE]
        case 0x0453: // ѓ  [CYRILLIC SMALL LETTER GJE]
        case 0xA649: // ꙉ  [CYRILLIC SMALL LETTER DJERV]
        case 0x045F: // џ  [CYRILLIC SMALL LETTER DZHE]
        case 0xA643: // ꙃ  [CYRILLIC SMALL LETTER DZELO]
        case 0x2C37: // ⰷ  [GLAGOLITIC SMALL LETTER DZELO]
        case 0x2C3C: // ⰼ  [GLAGOLITIC SMALL LETTER DJERVI]
            return L"dz";
        case 0x00C8: // È  [LATIN CAPITAL LETTER E WITH GRAVE]
        case 0x00C9: // É  [LATIN CAPITAL LETTER E WITH ACUTE]
        case 0x00CA: // Ê  [LATIN CAPITAL LETTER E WITH CIRCUMFLEX]
        case 0x00CB: // Ë  [LATIN CAPITAL LETTER E WITH DIAERESIS]
        case 0x0112: // Ē  [LATIN CAPITAL LETTER E WITH MACRON]
        case 0x0114: // Ĕ  [LATIN CAPITAL LETTER E WITH BREVE]
        case 0x0116: // Ė  [LATIN CAPITAL LETTER E WITH DOT ABOVE]
        case 0x0118: // Ę  [LATIN CAPITAL LETTER E WITH OGONEK]
        case 0x011A: // Ě  [LATIN CAPITAL LETTER E WITH CARON]
        case 0x018E: // Ǝ  [LATIN CAPITAL LETTER REVERSED E]
        case 0x0190: // Ɛ  [LATIN CAPITAL LETTER OPEN E]
        case 0x0204: // Ȅ  [LATIN CAPITAL LETTER E WITH DOUBLE GRAVE]
        case 0x0206: // Ȇ  [LATIN CAPITAL LETTER E WITH INVERTED BREVE]
        case 0x0228: // Ȩ  [LATIN CAPITAL LETTER E WITH CEDILLA]
        case 0x0246: // Ɇ  [LATIN CAPITAL LETTER E WITH STROKE]
        case 0x1D07: // ᴇ  [LATIN LETTER SMALL CAPITAL E]
        case 0x1E14: // Ḕ  [LATIN CAPITAL LETTER E WITH MACRON AND GRAVE]
        case 0x1E16: // Ḗ  [LATIN CAPITAL LETTER E WITH MACRON AND ACUTE]
        case 0x1E18: // Ḙ  [LATIN CAPITAL LETTER E WITH CIRCUMFLEX BELOW]
        case 0x1E1A: // Ḛ  [LATIN CAPITAL LETTER E WITH TILDE BELOW]
        case 0x1E1C: // Ḝ  [LATIN CAPITAL LETTER E WITH CEDILLA AND BREVE]
        case 0x1EB8: // Ẹ  [LATIN CAPITAL LETTER E WITH DOT BELOW]
        case 0x1EBA: // Ẻ  [LATIN CAPITAL LETTER E WITH HOOK ABOVE]
        case 0x1EBC: // Ẽ  [LATIN CAPITAL LETTER E WITH TILDE]
        case 0x1EBE: // Ế  [LATIN CAPITAL LETTER E WITH CIRCUMFLEX AND ACUTE]
        case 0x1EC0: // Ề  [LATIN CAPITAL LETTER E WITH CIRCUMFLEX AND GRAVE]
        case 0x1EC2: // Ể  [LATIN CAPITAL LETTER E WITH CIRCUMFLEX AND HOOK ABOVE]
        case 0x1EC4: // Ễ  [LATIN CAPITAL LETTER E WITH CIRCUMFLEX AND TILDE]
        case 0x1EC6: // Ệ  [LATIN CAPITAL LETTER E WITH CIRCUMFLEX AND DOT BELOW]
        case 0x24BA: // Ⓔ  [CIRCLED LATIN CAPITAL LETTER E]
        case 0x2C7B: // ⱻ  [LATIN LETTER SMALL CAPITAL TURNED E]
        case 0xFF25: // Ｅ  [FULLWIDTH LATIN CAPITAL LETTER E]
        case 0x018F: // Ə  [LATIN CAPITAL LETTER SCHWA]
        case 0x0259: // ə  [LATIN SMALL LETTER SCHWA]
        case 0x025A: // ɚ  [LATIN SMALL LETTER SCHWA WITH HOOK]
        case 0x1D95: // ᶕ  [LATIN SMALL LETTER SCHWA WITH RETROFLEX HOOK]
        case 0x2094: // ₔ  [LATIN SUBSCRIPT SMALL LETTER SCHWA]
        case 0x0395: // Ε  [GREEK CAPITAL LETTER EPSILON]
        case 0x0388: // Έ  [GREEK CAPITAL LETTER EPSILON WITH TONOS]
        case 0x2C88: // Ⲉ  [COPTIC CAPITAL LETTER EIE]
        case 0x0415: // Е  [CYRILLIC CAPITAL LETTER IE]
        case 0x0400: // Ѐ  [CYRILLIC CAPITAL LETTER IE WITH GRAVE]
        case 0x042D: // Э  [CYRILLIC CAPITAL LETTER E]
        case 0x0466: // Ѧ  [CYRILLIC CAPITAL LETTER LITTLE YUS]
        case 0xA658: // Ꙙ  [CYRILLIC CAPITAL LETTER CLOSED LITTLE YUS]
        case 0x2C05: // Ⰵ  [GLAGOLITIC CAPITAL LETTER YESTU]
        case 0x2C24: // Ⱔ  [GLAGOLITIC CAPITAL LETTER SMALL YUS]
        case 0x2C25: // Ⱕ  [GLAGOLITIC CAPITAL LETTER SMALL YUS WITH TAIL]
        case 0x16D6: // ᛖ  [RUNIC LETTER EHWAZ EH E]
        case 0x16C2: // ᛂ  [RUNIC LETTER E]
        case 0x16B6: // ᚶ  [RUNIC LETTER ENG]
        case 0x16E0: // ᛠ  [RUNIC LETTER EAR]
            return L"E";
        case 0x16F6: // ᛶ  [RUNIC LETTER FRANKS CASKET EH]
            return L"EH";
        case 0x00E8: // è  [LATIN SMALL LETTER E WITH GRAVE]
        case 0x00E9: // é  [LATIN SMALL LETTER E WITH ACUTE]
        case 0x00EA: // ê  [LATIN SMALL LETTER E WITH CIRCUMFLEX]
        case 0x00EB: // ë  [LATIN SMALL LETTER E WITH DIAERESIS]
        case 0x0113: // ē  [LATIN SMALL LETTER E WITH MACRON]
        case 0x0115: // ĕ  [LATIN SMALL LETTER E WITH BREVE]
        case 0x0117: // ė  [LATIN SMALL LETTER E WITH DOT ABOVE]
        case 0x0119: // ę  [LATIN SMALL LETTER E WITH OGONEK]
        case 0x011B: // ě  [LATIN SMALL LETTER E WITH CARON]
        case 0x01DD: // ǝ  [LATIN SMALL LETTER TURNED E]
        case 0x0205: // ȅ  [LATIN SMALL LETTER E WITH DOUBLE GRAVE]
        case 0x0207: // ȇ  [LATIN SMALL LETTER E WITH INVERTED BREVE]
        case 0x0229: // ȩ  [LATIN SMALL LETTER E WITH CEDILLA]
        case 0x0247: // ɇ  [LATIN SMALL LETTER E WITH STROKE]
        case 0x0258: // ɘ  [LATIN SMALL LETTER REVERSED E]
        case 0x025B: // ɛ  [LATIN SMALL LETTER OPEN E]
        case 0x025C: // ɜ  [LATIN SMALL LETTER REVERSED OPEN E]
        case 0x025D: // ɝ  [LATIN SMALL LETTER REVERSED OPEN E WITH HOOK]
        case 0x025E: // ɞ  [LATIN SMALL LETTER CLOSED REVERSED OPEN E]
        case 0x029A: // ʚ  [LATIN SMALL LETTER CLOSED OPEN E]
        case 0x1D08: // ᴈ  [LATIN SMALL LETTER TURNED OPEN E]
        case 0x1D92: // ᶒ  [LATIN SMALL LETTER E WITH RETROFLEX HOOK]
        case 0x1D93: // ᶓ  [LATIN SMALL LETTER OPEN E WITH RETROFLEX HOOK]
        case 0x1D94: // ᶔ  [LATIN SMALL LETTER REVERSED OPEN E WITH RETROFLEX HOOK]
        case 0x1E15: // ḕ  [LATIN SMALL LETTER E WITH MACRON AND GRAVE]
        case 0x1E17: // ḗ  [LATIN SMALL LETTER E WITH MACRON AND ACUTE]
        case 0x1E19: // ḙ  [LATIN SMALL LETTER E WITH CIRCUMFLEX BELOW]
        case 0x1E1B: // ḛ  [LATIN SMALL LETTER E WITH TILDE BELOW]
        case 0x1E1D: // ḝ  [LATIN SMALL LETTER E WITH CEDILLA AND BREVE]
        case 0x1EB9: // ẹ  [LATIN SMALL LETTER E WITH DOT BELOW]
        case 0x1EBB: // ẻ  [LATIN SMALL LETTER E WITH HOOK ABOVE]
        case 0x1EBD: // ẽ  [LATIN SMALL LETTER E WITH TILDE]
        case 0x1EBF: // ế  [LATIN SMALL LETTER E WITH CIRCUMFLEX AND ACUTE]
        case 0x1EC1: // ề  [LATIN SMALL LETTER E WITH CIRCUMFLEX AND GRAVE]
        case 0x1EC3: // ể  [LATIN SMALL LETTER E WITH CIRCUMFLEX AND HOOK ABOVE]
        case 0x1EC5: // ễ  [LATIN SMALL LETTER E WITH CIRCUMFLEX AND TILDE]
        case 0x1EC7: // ệ  [LATIN SMALL LETTER E WITH CIRCUMFLEX AND DOT BELOW]
        case 0x2091: // ₑ  [LATIN SUBSCRIPT SMALL LETTER E]
        case 0x24D4: // ⓔ  [CIRCLED LATIN SMALL LETTER E]
        case 0x2C78: // ⱸ  [LATIN SMALL LETTER E WITH NOTCH]
        case 0xFF45: // ｅ  [FULLWIDTH LATIN SMALL LETTER E]
        case 0x03B5: // ε  [GREEK SMALL LETTER EPSILON]
        case 0x03AD: // έ  [GREEK SMALL LETTER EPSILON WITH TONOS]
        case 0x03F5: // ϵ  [GREEK LUNATE EPSILON SYMBOL]
        case 0x03F6: // ϶  [GREEK REVERSED LUNATE EPSILON SYMBOL]
        case 0x2C89: // ⲉ  [COPTIC SMALL LETTER EIE]
        case 0x0435: // е  [CYRILLIC SMALL LETTER IE]
        case 0x0450: // ѐ  [CYRILLIC SMALL LETTER IE WITH GRAVE]
        case 0x044D: // э  [CYRILLIC SMALL LETTER E]
        case 0x0467: // ѧ  [CYRILLIC SMALL LETTER LITTLE YUS]
        case 0xA659: // ꙙ  [CYRILLIC SMALL LETTER CLOSED LITTLE YUS]
        case 0x2C35: // ⰵ  [GLAGOLITIC SMALL LETTER YESTU]
        case 0x2C54: // ⱔ  [GLAGOLITIC SMALL LETTER SMALL YUS]
        case 0x2C55: // ⱕ  [GLAGOLITIC SMALL LETTER SMALL YUS WITH TAIL]
            return L"e";
        case 0x24A0: // ⒠  [PARENTHESIZED LATIN SMALL LETTER E]
            return L"(e)";
        case 0x0191: // Ƒ  [LATIN CAPITAL LETTER F WITH HOOK]
        case 0x1E1E: // Ḟ  [LATIN CAPITAL LETTER F WITH DOT ABOVE]
        case 0x24BB: // Ⓕ  [CIRCLED LATIN CAPITAL LETTER F]
        case 0xA730: // ꜰ  [LATIN LETTER SMALL CAPITAL F]
        case 0xA77B: // Ꝼ  [LATIN CAPITAL LETTER INSULAR F]
        case 0xA7FB: // ꟻ  [LATIN EPIGRAPHIC LETTER REVERSED F]
        case 0xFF26: // Ｆ  [FULLWIDTH LATIN CAPITAL LETTER F]
        case 0x03A6: // Φ  [GREEK CAPITAL LETTER PHI]
        case 0x2CAA: // Ⲫ  [COPTIC CAPITAL LETTER FI]
        case 0x0424: // Ф  [CYRILLIC CAPITAL LETTER EF]
        case 0x2C17: // Ⱇ  [GLAGOLITIC CAPITAL LETTER FRITU]
        case 0x16A0: // ᚠ  [RUNIC LETTER FEHU FEOH FE F]
            return L"F";
        case 0x0192: // ƒ  [LATIN SMALL LETTER F WITH HOOK]
        case 0x1D6E: // ᵮ  [LATIN SMALL LETTER F WITH MIDDLE TILDE]
        case 0x1D82: // ᶂ  [LATIN SMALL LETTER F WITH PALATAL HOOK]
        case 0x1E1F: // ḟ  [LATIN SMALL LETTER F WITH DOT ABOVE]
        case 0x1E9B: // ẛ  [LATIN SMALL LETTER LONG S WITH DOT ABOVE]
        case 0x24D5: // ⓕ  [CIRCLED LATIN SMALL LETTER F]
        case 0xA77C: // ꝼ  [LATIN SMALL LETTER INSULAR F]
        case 0xFF46: // ｆ  [FULLWIDTH LATIN SMALL LETTER F]
        case 0x03C6: // φ  [GREEK SMALL LETTER PHI]
        case 0x2CAB: // ⲫ  [COPTIC SMALL LETTER FI]
        case 0x2C77: // ⱷ  [LATIN SMALL LETTER TAILLESS PHI]
        case 0x0278: // ɸ  [LATIN SMALL LETTER PHI]
        case 0x1D60: // ᵠ  [MODIFIER LETTER SMALL GREEK PHI]
        case 0x1D69: // ᵩ  [GREEK SUBSCRIPT SMALL LETTER PHI]
        case 0x1DB2: // ᶲ  [MODIFIER LETTER SMALL PHI]
        case 0x0444: // ф  [CYRILLIC SMALL LETTER EF]
        case 0x2C47: // ⱇ  [GLAGOLITIC SMALL LETTER FRITU]
            return L"f";
        case 0x24A1: // ⒡  [PARENTHESIZED LATIN SMALL LETTER F]
            return L"(f)";
        case 0xFB00: // ﬀ  [LATIN SMALL LIGATURE FF]
            return L"ff";
        case 0xFB03: // ﬃ  [LATIN SMALL LIGATURE FFI]
            return L"ffi";
        case 0xFB04: // ﬄ  [LATIN SMALL LIGATURE FFL]
            return L"ffl";
        case 0xFB01: // ﬁ  [LATIN SMALL LIGATURE FI]
            return L"fi";
        case 0xFB02: // ﬂ  [LATIN SMALL LIGATURE FL]
            return L"fl";
        case 0x011C: // Ĝ  [LATIN CAPITAL LETTER G WITH CIRCUMFLEX]
        case 0x011E: // Ğ  [LATIN CAPITAL LETTER G WITH BREVE]
        case 0x0120: // Ġ  [LATIN CAPITAL LETTER G WITH DOT ABOVE]
        case 0x0122: // Ģ  [LATIN CAPITAL LETTER G WITH CEDILLA]
        case 0x0193: // Ɠ  [LATIN CAPITAL LETTER G WITH HOOK]
        case 0x01E4: // Ǥ  [LATIN CAPITAL LETTER G WITH STROKE]
        case 0x01E5: // ǥ  [LATIN SMALL LETTER G WITH STROKE]
        case 0x01E6: // Ǧ  [LATIN CAPITAL LETTER G WITH CARON]
        case 0x01E7: // ǧ  [LATIN SMALL LETTER G WITH CARON]
        case 0x01F4: // Ǵ  [LATIN CAPITAL LETTER G WITH ACUTE]
        case 0x0262: // ɢ  [LATIN LETTER SMALL CAPITAL G]
        case 0x029B: // ʛ  [LATIN LETTER SMALL CAPITAL G WITH HOOK]
        case 0x1E20: // Ḡ  [LATIN CAPITAL LETTER G WITH MACRON]
        case 0x24BC: // Ⓖ  [CIRCLED LATIN CAPITAL LETTER G]
        case 0xA77D: // Ᵹ  [LATIN CAPITAL LETTER INSULAR G]
        case 0xA77E: // Ꝿ  [LATIN CAPITAL LETTER TURNED INSULAR G]
        case 0xFF27: // Ｇ  [FULLWIDTH LATIN CAPITAL LETTER G]
        case 0x0393: // Γ  [GREEK CAPITAL LETTER GAMMA]
        case 0x1D26: // ᴦ  [GREEK LETTER SMALL CAPITAL GAMMA]
        case 0x2C84: // Ⲅ  [COPTIC CAPITAL LETTER GAMMA]
        case 0x0413: // Г  [CYRILLIC CAPITAL LETTER GHE]
        case 0x0490: // Ґ  [CYRILLIC CAPITAL LETTER GHE WITH UPTURN]
        case 0x2C03: // Ⰳ  [GLAGOLITIC CAPITAL LETTER GLAGOLI]
        case 0x16B7: // ᚷ  [RUNIC LETTER GEBO GYFU G]
        case 0x16B5: // ᚵ  [RUNIC LETTER G]
        case 0x16B8: // ᚸ  [RUNIC LETTER GAR]
            return L"G";
        case 0x011D: // ĝ  [LATIN SMALL LETTER G WITH CIRCUMFLEX]
        case 0x011F: // ğ  [LATIN SMALL LETTER G WITH BREVE]
        case 0x0121: // ġ  [LATIN SMALL LETTER G WITH DOT ABOVE]
        case 0x0123: // ģ  [LATIN SMALL LETTER G WITH CEDILLA]
        case 0x01F5: // ǵ  [LATIN SMALL LETTER G WITH ACUTE]
        case 0x0260: // ɠ  [LATIN SMALL LETTER G WITH HOOK]
        case 0x0261: // ɡ  [LATIN SMALL LETTER SCRIPT G]
        case 0x1D77: // ᵷ  [LATIN SMALL LETTER TURNED G]
        case 0x1D79: // ᵹ  [LATIN SMALL LETTER INSULAR G]
        case 0x1D83: // ᶃ  [LATIN SMALL LETTER G WITH PALATAL HOOK]
        case 0x1E21: // ḡ  [LATIN SMALL LETTER G WITH MACRON]
        case 0x24D6: // ⓖ  [CIRCLED LATIN SMALL LETTER G]
        case 0xA77F: // ꝿ  [LATIN SMALL LETTER TURNED INSULAR G]
        case 0xFF47: // ｇ  [FULLWIDTH LATIN SMALL LETTER G]
        case 0x03B3: // γ  [GREEK SMALL LETTER GAMMA]
        case 0x1D5E: // ᵞ  [MODIFIER LETTER SMALL GREEK GAMMA]
        case 0x1D67: // ᵧ  [GREEK SUBSCRIPT SMALL LETTER GAMMA]
        case 0x2C85: // ⲅ  [COPTIC SMALL LETTER GAMMA]
        case 0x0433: // г  [CYRILLIC SMALL LETTER GHE]
        case 0x0491: // ґ  [CYRILLIC SMALL LETTER GHE WITH UPTURN]
        case 0x2C33: // ⰳ  [GLAGOLITIC SMALL LETTER GLAGOLI]
            return L"g";
        case 0x24A2: // ⒢  [PARENTHESIZED LATIN SMALL LETTER G]
            return L"(g)";
        case 0x0124: // Ĥ  [LATIN CAPITAL LETTER H WITH CIRCUMFLEX]
        case 0x0126: // Ħ  [LATIN CAPITAL LETTER H WITH STROKE]
        case 0x021E: // Ȟ  [LATIN CAPITAL LETTER H WITH CARON]
        case 0x029C: // ʜ  [LATIN LETTER SMALL CAPITAL H]
        case 0x1E22: // Ḣ  [LATIN CAPITAL LETTER H WITH DOT ABOVE]
        case 0x1E24: // Ḥ  [LATIN CAPITAL LETTER H WITH DOT BELOW]
        case 0x1E26: // Ḧ  [LATIN CAPITAL LETTER H WITH DIAERESIS]
        case 0x1E28: // Ḩ  [LATIN CAPITAL LETTER H WITH CEDILLA]
        case 0x1E2A: // Ḫ  [LATIN CAPITAL LETTER H WITH BREVE BELOW]
        case 0x24BD: // Ⓗ  [CIRCLED LATIN CAPITAL LETTER H]
        case 0x2C67: // Ⱨ  [LATIN CAPITAL LETTER H WITH DESCENDER]
        case 0x2C75: // Ⱶ  [LATIN CAPITAL LETTER HALF H]
        case 0xFF28: // Ｈ  [FULLWIDTH LATIN CAPITAL LETTER H]
        case 0x0370: // Ͱ  [GREEK CAPITAL LETTER HETA]
        case 0x16BA: // ᚺ  [RUNIC LETTER HAGLAZ H]
        case 0x16BB: // ᚻ  [RUNIC LETTER HAEGL H]
        case 0x16BC: // ᚼ  [RUNIC LETTER LONG-BRANCH-HAGALL H]
        case 0x16BD: // ᚽ  [RUNIC LETTER SHORT-TWIG-HAGALL H]
            return L"H";
        case 0x0125: // ĥ  [LATIN SMALL LETTER H WITH CIRCUMFLEX]
        case 0x0127: // ħ  [LATIN SMALL LETTER H WITH STROKE]
        case 0x021F: // ȟ  [LATIN SMALL LETTER H WITH CARON]
        case 0x0265: // ɥ  [LATIN SMALL LETTER TURNED H]
        case 0x0266: // ɦ  [LATIN SMALL LETTER H WITH HOOK]
        case 0x02AE: // ʮ  [LATIN SMALL LETTER TURNED H WITH FISHHOOK]
        case 0x02AF: // ʯ  [LATIN SMALL LETTER TURNED H WITH FISHHOOK AND TAIL]
        case 0x1E23: // ḣ  [LATIN SMALL LETTER H WITH DOT ABOVE]
        case 0x1E25: // ḥ  [LATIN SMALL LETTER H WITH DOT BELOW]
        case 0x1E27: // ḧ  [LATIN SMALL LETTER H WITH DIAERESIS]
        case 0x1E29: // ḩ  [LATIN SMALL LETTER H WITH CEDILLA]
        case 0x1E2B: // ḫ  [LATIN SMALL LETTER H WITH BREVE BELOW]
        case 0x1E96: // ẖ  [LATIN SMALL LETTER H WITH LINE BELOW]
        case 0x24D7: // ⓗ  [CIRCLED LATIN SMALL LETTER H]
        case 0x2C68: // ⱨ  [LATIN SMALL LETTER H WITH DESCENDER]
        case 0x2C76: // ⱶ  [LATIN SMALL LETTER HALF H]
        case 0xFF48: // ｈ  [FULLWIDTH LATIN SMALL LETTER H]
        case 0x0371: // ͱ  [GREEK SMALL LETTER HETA]
            return L"h";
        case 0x01F6: // Ƕ  [LATIN CAPITAL LETTER HWAIR]
            return L"HV";
        case 0x24A3: // ⒣  [PARENTHESIZED LATIN SMALL LETTER H]
            return L"(h)";
        case 0x0195: // ƕ  [LATIN SMALL LETTER HV]
            return L"hv";
        case 0x00CC: // Ì  [LATIN CAPITAL LETTER I WITH GRAVE]
        case 0x00CD: // Í  [LATIN CAPITAL LETTER I WITH ACUTE]
        case 0x00CE: // Î  [LATIN CAPITAL LETTER I WITH CIRCUMFLEX]
        case 0x00CF: // Ï  [LATIN CAPITAL LETTER I WITH DIAERESIS]
        case 0x0128: // Ĩ  [LATIN CAPITAL LETTER I WITH TILDE]
        case 0x012A: // Ī  [LATIN CAPITAL LETTER I WITH MACRON]
        case 0x012C: // Ĭ  [LATIN CAPITAL LETTER I WITH BREVE]
        case 0x012E: // Į  [LATIN CAPITAL LETTER I WITH OGONEK]
        case 0x0130: // İ  [LATIN CAPITAL LETTER I WITH DOT ABOVE]
        case 0x0196: // Ɩ  [LATIN CAPITAL LETTER IOTA]
        case 0x0197: // Ɨ  [LATIN CAPITAL LETTER I WITH STROKE]
        case 0x01CF: // Ǐ  [LATIN CAPITAL LETTER I WITH CARON]
        case 0x0208: // Ȉ  [LATIN CAPITAL LETTER I WITH DOUBLE GRAVE]
        case 0x020A: // Ȋ  [LATIN CAPITAL LETTER I WITH INVERTED BREVE]
        case 0x026A: // ɪ  [LATIN LETTER SMALL CAPITAL I]
        case 0x1D7B: // ᵻ  [LATIN SMALL CAPITAL LETTER I WITH STROKE]
        case 0x1E2C: // Ḭ  [LATIN CAPITAL LETTER I WITH TILDE BELOW]
        case 0x1E2E: // Ḯ  [LATIN CAPITAL LETTER I WITH DIAERESIS AND ACUTE]
        case 0x1EC8: // Ỉ  [LATIN CAPITAL LETTER I WITH HOOK ABOVE]
        case 0x1ECA: // Ị  [LATIN CAPITAL LETTER I WITH DOT BELOW]
        case 0x24BE: // Ⓘ  [CIRCLED LATIN CAPITAL LETTER I]
        case 0xA7FE: // ꟾ  [LATIN EPIGRAPHIC LETTER I LONGA]
        case 0xFF29: // Ｉ  [FULLWIDTH LATIN CAPITAL LETTER I]
        case 0x0406: // І  [CYRILLIC CAPITAL LETTER BYELORUSSIAN-UKRAINIAN I]
        case 0x0397: // Η  [GREEK CAPITAL LETTER ETA]
        case 0x0389: // Ή  [GREEK CAPITAL LETTER ETA WITH TONOS]
        case 0x0399: // Ι  [GREEK CAPITAL LETTER IOTA]
        case 0x038A: // Ί  [GREEK CAPITAL LETTER IOTA WITH TONOS]
        case 0x03AA: // Ϊ  [GREEK CAPITAL LETTER IOTA WITH DIALYTIKA]
        case 0x0418: // И  [CYRILLIC CAPITAL LETTER I]
        case 0x040D: // Ѝ  [CYRILLIC CAPITAL LETTER I WITH GRAVE]
        case 0x042B: // Ы  [CYRILLIC CAPITAL LETTER YERU]
        case 0xA650: // Ꙑ  [CYRILLIC CAPITAL LETTER YERU WITH BACK YER]
        case 0xA65E: // Ꙟ  [CYRILLIC CAPITAL LETTER YN]
        case 0x0474: // Ѵ  [CYRILLIC CAPITAL LETTER IZHITSA]
        case 0x0476: // Ѷ  [CYRILLIC CAPITAL LETTER IZHITSA WITH DOUBLE GRAVE ACCENT]
        case 0xA646: // Ꙇ  [CYRILLIC CAPITAL LETTER IOTA]
        case 0x2C09: // Ⰹ  [GLAGOLITIC CAPITAL LETTER IZHE]
        case 0x2C0A: // Ⰺ  [GLAGOLITIC CAPITAL LETTER INITIAL IZHE]
        case 0x2C0B: // Ⰻ  [GLAGOLITIC CAPITAL LETTER I]
        case 0x2C1F: // Ⱏ  [GLAGOLITIC CAPITAL LETTER YERU]
        case 0x2C2B: // Ⱛ  [GLAGOLITIC CAPITAL LETTER IZHITSA]
        case 0x16C1: // ᛁ  [RUNIC LETTER ISAZ IS ISS I]
        case 0x16C7: // ᛇ  [RUNIC LETTER IWAZ EOH]
            return L"I";
        case 0x00EC: // ì  [LATIN SMALL LETTER I WITH GRAVE]
        case 0x00ED: // í  [LATIN SMALL LETTER I WITH ACUTE]
        case 0x00EE: // î  [LATIN SMALL LETTER I WITH CIRCUMFLEX]
        case 0x00EF: // ï  [LATIN SMALL LETTER I WITH DIAERESIS]
        case 0x0129: // ĩ  [LATIN SMALL LETTER I WITH TILDE]
        case 0x012B: // ī  [LATIN SMALL LETTER I WITH MACRON]
        case 0x012D: // ĭ  [LATIN SMALL LETTER I WITH BREVE]
        case 0x012F: // į  [LATIN SMALL LETTER I WITH OGONEK]
        case 0x0131: // ı  [LATIN SMALL LETTER DOTLESS I]
        case 0x01D0: // ǐ  [LATIN SMALL LETTER I WITH CARON]
        case 0x0209: // ȉ  [LATIN SMALL LETTER I WITH DOUBLE GRAVE]
        case 0x020B: // ȋ  [LATIN SMALL LETTER I WITH INVERTED BREVE]
        case 0x0268: // ɨ  [LATIN SMALL LETTER I WITH STROKE]
        case 0x1D09: // ᴉ  [LATIN SMALL LETTER TURNED I]
        case 0x1D62: // ᵢ  [LATIN SUBSCRIPT SMALL LETTER I]
        case 0x1D7C: // ᵼ  [LATIN SMALL LETTER IOTA WITH STROKE]
        case 0x1D96: // ᶖ  [LATIN SMALL LETTER I WITH RETROFLEX HOOK]
        case 0x1E2D: // ḭ  [LATIN SMALL LETTER I WITH TILDE BELOW]
        case 0x1E2F: // ḯ  [LATIN SMALL LETTER I WITH DIAERESIS AND ACUTE]
        case 0x1EC9: // ỉ  [LATIN SMALL LETTER I WITH HOOK ABOVE]
        case 0x1ECB: // ị  [LATIN SMALL LETTER I WITH DOT BELOW]
        case 0x2071: // ⁱ  [SUPERSCRIPT LATIN SMALL LETTER I]
        case 0x24D8: // ⓘ  [CIRCLED LATIN SMALL LETTER I]
        case 0xFF49: // ｉ  [FULLWIDTH LATIN SMALL LETTER I]
        case 0x0456: // і  [CYRILLIC SMALL LETTER BYELORUSSIAN-UKRAINIAN I]
        case 0x03B7: // η  [GREEK SMALL LETTER ETA]
        case 0x03AE: // ή  [GREEK SMALL LETTER ETA WITH TONOS]
        case 0x03B9: // ι  [GREEK SMALL LETTER IOTA]
        case 0x03AF: // ί  [GREEK SMALL LETTER IOTA WITH TONOS]
        case 0x03CA: // ϊ  [GREEK SMALL LETTER IOTA WITH DIALYTIKA]
        case 0x0438: // и  [CYRILLIC SMALL LETTER I]
        case 0x045D: // ѝ  [CYRILLIC SMALL LETTER I WITH GRAVE]
        case 0x044B: // ы  [CYRILLIC SMALL LETTER YERU]
        case 0xA651: // ꙑ  [CYRILLIC SMALL LETTER YERU WITH BACK YER]
        case 0xA65F: // ꙟ  [CYRILLIC SMALL LETTER YN]
        case 0x0475: // ѵ  [CYRILLIC SMALL LETTER IZHITSA]
        case 0x0477: // ѷ  [CYRILLIC SMALL LETTER IZHITSA WITH DOUBLE GRAVE ACCENT]
        case 0xA647: // ꙇ  [CYRILLIC SMALL LETTER IOTA]
        case 0x2C39: // ⰹ  [GLAGOLITIC SMALL LETTER IZHE]
        case 0x2C3A: // ⰺ  [GLAGOLITIC SMALL LETTER INITIAL IZHE]
        case 0x2C3B: // ⰻ  [GLAGOLITIC SMALL LETTER I]
        case 0x2C4F: // ⱏ  [GLAGOLITIC SMALL LETTER YERU]
        case 0x2C5B: // ⱛ  [GLAGOLITIC SMALL LETTER IZHITSA]
            return L"i";
        case 0x0132: // Ĳ  [LATIN CAPITAL LIGATURE IJ]
            return L"IJ";
        case 0x24A4: // ⒤  [PARENTHESIZED LATIN SMALL LETTER I]
            return L"(i)";
        case 0x0133: // ĳ  [LATIN SMALL LIGATURE IJ]
            return L"ij";
        case 0x16F5: // ᛵ  [RUNIC LETTER FRANKS CASKET IS]
            return L"IS";
        case 0x0134: // Ĵ  [LATIN CAPITAL LETTER J WITH CIRCUMFLEX]
        case 0x0248: // Ɉ  [LATIN CAPITAL LETTER J WITH STROKE]
        case 0x1D0A: // ᴊ  [LATIN LETTER SMALL CAPITAL J]
        case 0x24BF: // Ⓙ  [CIRCLED LATIN CAPITAL LETTER J]
        case 0xFF2A: // Ｊ  [FULLWIDTH LATIN CAPITAL LETTER J]
        case 0x16C3: // ᛃ  [RUNIC LETTER JERAN J]
        case 0x16C4: // ᛄ  [RUNIC LETTER GER]
        case 0x16E1: // ᛡ  [RUNIC LETTER IOR]
            return L"J";
        case 0x0135: // ĵ  [LATIN SMALL LETTER J WITH CIRCUMFLEX]
        case 0x01F0: // ǰ  [LATIN SMALL LETTER J WITH CARON]
        case 0x0237: // ȷ  [LATIN SMALL LETTER DOTLESS J]
        case 0x0249: // ɉ  [LATIN SMALL LETTER J WITH STROKE]
        case 0x025F: // ɟ  [LATIN SMALL LETTER DOTLESS J WITH STROKE]
        case 0x0284: // ʄ  [LATIN SMALL LETTER DOTLESS J WITH STROKE AND HOOK]
        case 0x029D: // ʝ  [LATIN SMALL LETTER J WITH CROSSED-TAIL]
        case 0x24D9: // ⓙ  [CIRCLED LATIN SMALL LETTER J]
        case 0x2C7C: // ⱼ  [LATIN SUBSCRIPT SMALL LETTER J]
        case 0xFF4A: // ｊ  [FULLWIDTH LATIN SMALL LETTER J]
            return L"j";
        case 0x24A5: // ⒥  [PARENTHESIZED LATIN SMALL LETTER J]
            return L"(j)";
        case 0x0136: // Ķ  [LATIN CAPITAL LETTER K WITH CEDILLA]
        case 0x0198: // Ƙ  [LATIN CAPITAL LETTER K WITH HOOK]
        case 0x01E8: // Ǩ  [LATIN CAPITAL LETTER K WITH CARON]
        case 0x1D0B: // ᴋ  [LATIN LETTER SMALL CAPITAL K]
        case 0x1E30: // Ḱ  [LATIN CAPITAL LETTER K WITH ACUTE]
        case 0x1E32: // Ḳ  [LATIN CAPITAL LETTER K WITH DOT BELOW]
        case 0x1E34: // Ḵ  [LATIN CAPITAL LETTER K WITH LINE BELOW]
        case 0x24C0: // Ⓚ  [CIRCLED LATIN CAPITAL LETTER K]
        case 0x2C69: // Ⱪ  [LATIN CAPITAL LETTER K WITH DESCENDER]
        case 0xA740: // Ꝁ  [LATIN CAPITAL LETTER K WITH STROKE]
        case 0xA742: // Ꝃ  [LATIN CAPITAL LETTER K WITH DIAGONAL STROKE]
        case 0xA744: // Ꝅ  [LATIN CAPITAL LETTER K WITH STROKE AND DIAGONAL STROKE]
        case 0xFF2B: // Ｋ  [FULLWIDTH LATIN CAPITAL LETTER K]
        case 0x039A: // Κ  [GREEK CAPITAL LETTER KAPPA]
        case 0x2C94: // Ⲕ  [COPTIC CAPITAL LETTER KAPA]
        case 0x041A: // К  [CYRILLIC CAPITAL LETTER KA]
        case 0x040C: // Ќ  [CYRILLIC CAPITAL LETTER KJE]
        case 0x2C0D: // Ⰽ  [GLAGOLITIC CAPITAL LETTER KAKO]
        case 0x16B2: // ᚲ  [RUNIC LETTER KAUNA]
        case 0x16B4: // ᚴ  [RUNIC LETTER KAUN K]
        case 0x16E3: // ᛣ  [RUNIC LETTER CALC]
        case 0x16F1: // ᛱ  [RUNIC LETTER K]
            return L"K";
        case 0x16E4: // ᛤ  [RUNIC LETTER CEALC]
            return L"KK";
        case 0x16E2: // ᛢ  [RUNIC LETTER CWEORTH]
            return L"KW";
        case 0x0137: // ķ  [LATIN SMALL LETTER K WITH CEDILLA]
        case 0x0199: // ƙ  [LATIN SMALL LETTER K WITH HOOK]
        case 0x01E9: // ǩ  [LATIN SMALL LETTER K WITH CARON]
        case 0x029E: // ʞ  [LATIN SMALL LETTER TURNED K]
        case 0x1D84: // ᶄ  [LATIN SMALL LETTER K WITH PALATAL HOOK]
        case 0x1E31: // ḱ  [LATIN SMALL LETTER K WITH ACUTE]
        case 0x1E33: // ḳ  [LATIN SMALL LETTER K WITH DOT BELOW]
        case 0x1E35: // ḵ  [LATIN SMALL LETTER K WITH LINE BELOW]
        case 0x24DA: // ⓚ  [CIRCLED LATIN SMALL LETTER K]
        case 0x2C6A: // ⱪ  [LATIN SMALL LETTER K WITH DESCENDER]
        case 0xA741: // ꝁ  [LATIN SMALL LETTER K WITH STROKE]
        case 0xA743: // ꝃ  [LATIN SMALL LETTER K WITH DIAGONAL STROKE]
        case 0xA745: // ꝅ  [LATIN SMALL LETTER K WITH STROKE AND DIAGONAL STROKE]
        case 0xFF4B: // ｋ  [FULLWIDTH LATIN SMALL LETTER K]
        case 0x03BA: // κ  [GREEK SMALL LETTER KAPPA]
        case 0x03F0: // ϰ  [GREEK KAPPA SYMBOL]
        case 0x2C95: // ⲕ  [COPTIC SMALL LETTER KAPA]
        case 0x043A: // к  [CYRILLIC SMALL LETTER KA]
        case 0x045C: // ќ  [CYRILLIC SMALL LETTER KJE]
        case 0x2C3D: // ⰽ  [GLAGOLITIC SMALL LETTER KAKO]
            return L"k";
        case 0x24A6: // ⒦  [PARENTHESIZED LATIN SMALL LETTER K]
            return L"(k)";
        case 0x0139: // Ĺ  [LATIN CAPITAL LETTER L WITH ACUTE]
        case 0x013B: // Ļ  [LATIN CAPITAL LETTER L WITH CEDILLA]
        case 0x013D: // Ľ  [LATIN CAPITAL LETTER L WITH CARON]
        case 0x013F: // Ŀ  [LATIN CAPITAL LETTER L WITH MIDDLE DOT]
        case 0x0141: // Ł  [LATIN CAPITAL LETTER L WITH STROKE]
        case 0x023D: // Ƚ  [LATIN CAPITAL LETTER L WITH BAR]
        case 0x029F: // ʟ  [LATIN LETTER SMALL CAPITAL L]
        case 0x1D0C: // ᴌ  [LATIN LETTER SMALL CAPITAL L WITH STROKE]
        case 0x1E36: // Ḷ  [LATIN CAPITAL LETTER L WITH DOT BELOW]
        case 0x1E38: // Ḹ  [LATIN CAPITAL LETTER L WITH DOT BELOW AND MACRON]
        case 0x1E3A: // Ḻ  [LATIN CAPITAL LETTER L WITH LINE BELOW]
        case 0x1E3C: // Ḽ  [LATIN CAPITAL LETTER L WITH CIRCUMFLEX BELOW]
        case 0x24C1: // Ⓛ  [CIRCLED LATIN CAPITAL LETTER L]
        case 0x2C60: // Ⱡ  [LATIN CAPITAL LETTER L WITH DOUBLE BAR]
        case 0x2C62: // Ɫ  [LATIN CAPITAL LETTER L WITH MIDDLE TILDE]
        case 0xA746: // Ꝇ  [LATIN CAPITAL LETTER BROKEN L]
        case 0xA748: // Ꝉ  [LATIN CAPITAL LETTER L WITH HIGH STROKE]
        case 0xA780: // Ꞁ  [LATIN CAPITAL LETTER TURNED L]
        case 0xFF2C: // Ｌ  [FULLWIDTH LATIN CAPITAL LETTER L]
        case 0x039B: // Λ  [GREEK CAPITAL LETTER LAMDA]
        case 0x1D27: // ᴧ  [GREEK LETTER SMALL CAPITAL LAMDA]
        case 0x2C96: // Ⲗ  [COPTIC CAPITAL LETTER LAULA]
        case 0x041B: // Л  [CYRILLIC CAPITAL LETTER EL]
        case 0x0409: // Љ  [CYRILLIC CAPITAL LETTER LJE]
        case 0x2C0E: // Ⰾ  [GLAGOLITIC CAPITAL LETTER LJUDIJE]
        case 0x16DA: // ᛚ  [RUNIC LETTER LAUKAZ LAGU LOGR L]
        case 0x16DB: // ᛛ  [RUNIC LETTER DOTTED-L]
            return L"L";
        case 0x013A: // ĺ  [LATIN SMALL LETTER L WITH ACUTE]
        case 0x013C: // ļ  [LATIN SMALL LETTER L WITH CEDILLA]
        case 0x013E: // ľ  [LATIN SMALL LETTER L WITH CARON]
        case 0x0140: // ŀ  [LATIN SMALL LETTER L WITH MIDDLE DOT]
        case 0x0142: // ł  [LATIN SMALL LETTER L WITH STROKE]
        case 0x019A: // ƚ  [LATIN SMALL LETTER L WITH BAR]
        case 0x0234: // ȴ  [LATIN SMALL LETTER L WITH CURL]
        case 0x026B: // ɫ  [LATIN SMALL LETTER L WITH MIDDLE TILDE]
        case 0x026C: // ɬ  [LATIN SMALL LETTER L WITH BELT]
        case 0x026D: // ɭ  [LATIN SMALL LETTER L WITH RETROFLEX HOOK]
        case 0x1D85: // ᶅ  [LATIN SMALL LETTER L WITH PALATAL HOOK]
        case 0x1E37: // ḷ  [LATIN SMALL LETTER L WITH DOT BELOW]
        case 0x1E39: // ḹ  [LATIN SMALL LETTER L WITH DOT BELOW AND MACRON]
        case 0x1E3B: // ḻ  [LATIN SMALL LETTER L WITH LINE BELOW]
        case 0x1E3D: // ḽ  [LATIN SMALL LETTER L WITH CIRCUMFLEX BELOW]
        case 0x24DB: // ⓛ  [CIRCLED LATIN SMALL LETTER L]
        case 0x2C61: // ⱡ  [LATIN SMALL LETTER L WITH DOUBLE BAR]
        case 0xA747: // ꝇ  [LATIN SMALL LETTER BROKEN L]
        case 0xA749: // ꝉ  [LATIN SMALL LETTER L WITH HIGH STROKE]
        case 0xA781: // ꞁ  [LATIN SMALL LETTER TURNED L]
        case 0xFF4C: // ｌ  [FULLWIDTH LATIN SMALL LETTER L]
        case 0x03BB: // λ  [GREEK SMALL LETTER LAMDA]
        case 0x2C97: // ⲗ  [COPTIC SMALL LETTER LAULA]
        case 0x043B: // л  [CYRILLIC SMALL LETTER EL]
        case 0x0459: // љ  [CYRILLIC SMALL LETTER LJE]
        case 0x2C3E: // ⰾ  [GLAGOLITIC SMALL LETTER LJUDIJE]
            return L"l";
        case 0x01C7: // Ǉ  [LATIN CAPITAL LETTER LJ]
            return L"LJ";
        case 0x1EFA: // Ỻ  [LATIN CAPITAL LETTER MIDDLE-WELSH LL]
            return L"LL";
        case 0x01C8: // ǈ  [LATIN CAPITAL LETTER L WITH SMALL LETTER J]
            return L"Lj";
        case 0x24A7: // ⒧  [PARENTHESIZED LATIN SMALL LETTER L]
            return L"(l)";
        case 0x01C9: // ǉ  [LATIN SMALL LETTER LJ]
            return L"lj";
        case 0x1EFB: // ỻ  [LATIN SMALL LETTER MIDDLE-WELSH LL]
            return L"ll";
        case 0x02AA: // ʪ  [LATIN SMALL LETTER LS DIGRAPH]
            return L"ls";
        case 0x02AB: // ʫ  [LATIN SMALL LETTER LZ DIGRAPH]
            return L"lz";
        case 0x019C: // Ɯ  [LATIN CAPITAL LETTER TURNED M]
        case 0x1D0D: // ᴍ  [LATIN LETTER SMALL CAPITAL M]
        case 0x1E3E: // Ḿ  [LATIN CAPITAL LETTER M WITH ACUTE]
        case 0x1E40: // Ṁ  [LATIN CAPITAL LETTER M WITH DOT ABOVE]
        case 0x1E42: // Ṃ  [LATIN CAPITAL LETTER M WITH DOT BELOW]
        case 0x24C2: // Ⓜ  [CIRCLED LATIN CAPITAL LETTER M]
        case 0x2C6E: // Ɱ  [LATIN CAPITAL LETTER M WITH HOOK]
        case 0xA7FD: // ꟽ  [LATIN EPIGRAPHIC LETTER INVERTED M]
        case 0xA7FF: // ꟿ  [LATIN EPIGRAPHIC LETTER ARCHAIC M]
        case 0xFF2D: // Ｍ  [FULLWIDTH LATIN CAPITAL LETTER M]
        case 0x039C: // Μ  [GREEK CAPITAL LETTER MU]
        case 0x2C98: // Ⲙ  [COPTIC CAPITAL LETTER MI]
        case 0x041C: // М  [CYRILLIC CAPITAL LETTER EM]
        case 0x2C0F: // Ⰿ  [GLAGOLITIC CAPITAL LETTER MYSLITE]
        case 0x2C2E: // Ⱞ  [GLAGOLITIC CAPITAL LETTER LATINATE MYSLITE]
        case 0x16D7: // ᛗ  [RUNIC LETTER MANNAZ MAN M]
        case 0x16D8: // ᛘ  [RUNIC LETTER LONG-BRANCH-MADR M]
        case 0x16D9: // ᛙ  [RUNIC LETTER SHORT-TWIG-MADR M]
            return L"M";
        case 0x026F: // ɯ  [LATIN SMALL LETTER TURNED M]
        case 0x0270: // ɰ  [LATIN SMALL LETTER TURNED M WITH LONG LEG]
        case 0x0271: // ɱ  [LATIN SMALL LETTER M WITH HOOK]
        case 0x1D6F: // ᵯ  [LATIN SMALL LETTER M WITH MIDDLE TILDE]
        case 0x1D86: // ᶆ  [LATIN SMALL LETTER M WITH PALATAL HOOK]
        case 0x1E3F: // ḿ  [LATIN SMALL LETTER M WITH ACUTE]
        case 0x1E41: // ṁ  [LATIN SMALL LETTER M WITH DOT ABOVE]
        case 0x1E43: // ṃ  [LATIN SMALL LETTER M WITH DOT BELOW]
        case 0x24DC: // ⓜ  [CIRCLED LATIN SMALL LETTER M]
        case 0xFF4D: // ｍ  [FULLWIDTH LATIN SMALL LETTER M]
        case 0x03BC: // μ  [GREEK SMALL LETTER MU]
        case 0x00B5: // µ  [MICRO SIGN]
        case 0x2C99: // ⲙ  [COPTIC SMALL LETTER MI]
        case 0x043C: // м  [CYRILLIC SMALL LETTER EM]
        case 0x2C3F: // ⰿ  [GLAGOLITIC SMALL LETTER MYSLITE]
        case 0x2C5E: // ⱞ  [GLAGOLITIC SMALL LETTER LATINATE MYSLITE]
            return L"m";
        case 0x24A8: // ⒨  [PARENTHESIZED LATIN SMALL LETTER M]
            return L"(m)";
        case 0x00D1: // Ñ  [LATIN CAPITAL LETTER N WITH TILDE]
        case 0x0143: // Ń  [LATIN CAPITAL LETTER N WITH ACUTE]
        case 0x0145: // Ņ  [LATIN CAPITAL LETTER N WITH CEDILLA]
        case 0x0147: // Ň  [LATIN CAPITAL LETTER N WITH CARON]
        case 0x014A: // Ŋ  [LATIN CAPITAL LETTER ENG]
        case 0x019D: // Ɲ  [LATIN CAPITAL LETTER N WITH LEFT HOOK]
        case 0x01F8: // Ǹ  [LATIN CAPITAL LETTER N WITH GRAVE]
        case 0x0220: // Ƞ  [LATIN CAPITAL LETTER N WITH LONG RIGHT LEG]
        case 0x0274: // ɴ  [LATIN LETTER SMALL CAPITAL N]
        case 0x1D0E: // ᴎ  [LATIN LETTER SMALL CAPITAL REVERSED N]
        case 0x1E44: // Ṅ  [LATIN CAPITAL LETTER N WITH DOT ABOVE]
        case 0x1E46: // Ṇ  [LATIN CAPITAL LETTER N WITH DOT BELOW]
        case 0x1E48: // Ṉ  [LATIN CAPITAL LETTER N WITH LINE BELOW]
        case 0x1E4A: // Ṋ  [LATIN CAPITAL LETTER N WITH CIRCUMFLEX BELOW]
        case 0x24C3: // Ⓝ  [CIRCLED LATIN CAPITAL LETTER N]
        case 0xFF2E: // Ｎ  [FULLWIDTH LATIN CAPITAL LETTER N]
        case 0x039D: // Ν  [GREEK CAPITAL LETTER NU]
        case 0x2C9A: // Ⲛ  [COPTIC CAPITAL LETTER NI]
        case 0x041D: // Н  [CYRILLIC CAPITAL LETTER EN]
        case 0x040A: // Њ  [CYRILLIC CAPITAL LETTER NJE]
        case 0x2C10: // Ⱀ  [GLAGOLITIC CAPITAL LETTER NASHI]
        case 0x16BE: // ᚾ  [RUNIC LETTER NAUDIZ NYD NAUD N]
        case 0x16DC: // ᛜ  [RUNIC LETTER INGWAZ]
        case 0x16DD: // ᛝ  [RUNIC LETTER ING]
        case 0x16BF: // ᚿ  [RUNIC LETTER SHORT-TWIG-NAUD N]
        case 0x16C0: // ᛀ  [RUNIC LETTER DOTTED-N]
            return L"N";
        case 0x00F1: // ñ  [LATIN SMALL LETTER N WITH TILDE]
        case 0x0144: // ń  [LATIN SMALL LETTER N WITH ACUTE]
        case 0x0146: // ņ  [LATIN SMALL LETTER N WITH CEDILLA]
        case 0x0148: // ň  [LATIN SMALL LETTER N WITH CARON]
        case 0x0149: // ŉ  [LATIN SMALL LETTER N PRECEDED BY APOSTROPHE]
        case 0x014B: // ŋ  [LATIN SMALL LETTER ENG]
        case 0x019E: // ƞ  [LATIN SMALL LETTER N WITH LONG RIGHT LEG]
        case 0x01F9: // ǹ  [LATIN SMALL LETTER N WITH GRAVE]
        case 0x0235: // ȵ  [LATIN SMALL LETTER N WITH CURL]
        case 0x0272: // ɲ  [LATIN SMALL LETTER N WITH LEFT HOOK]
        case 0x0273: // ɳ  [LATIN SMALL LETTER N WITH RETROFLEX HOOK]
        case 0x1D70: // ᵰ  [LATIN SMALL LETTER N WITH MIDDLE TILDE]
        case 0x1D87: // ᶇ  [LATIN SMALL LETTER N WITH PALATAL HOOK]
        case 0x1E45: // ṅ  [LATIN SMALL LETTER N WITH DOT ABOVE]
        case 0x1E47: // ṇ  [LATIN SMALL LETTER N WITH DOT BELOW]
        case 0x1E49: // ṉ  [LATIN SMALL LETTER N WITH LINE BELOW]
        case 0x1E4B: // ṋ  [LATIN SMALL LETTER N WITH CIRCUMFLEX BELOW]
        case 0x207F: // ⁿ  [SUPERSCRIPT LATIN SMALL LETTER N]
        case 0x24DD: // ⓝ  [CIRCLED LATIN SMALL LETTER N]
        case 0xFF4E: // ｎ  [FULLWIDTH LATIN SMALL LETTER N]
        case 0x03BD: // ν  [GREEK SMALL LETTER NU]
        case 0x2C9B: // ⲛ  [COPTIC SMALL LETTER NI]
        case 0x043D: // н  [CYRILLIC SMALL LETTER EN]
        case 0x045A: // њ  [CYRILLIC SMALL LETTER NJE]
        case 0x2C40: // ⱀ  [GLAGOLITIC SMALL LETTER NASHI]
            return L"n";
        case 0x01CA: // Ǌ  [LATIN CAPITAL LETTER NJ]
            return L"NJ";
        case 0x01CB: // ǋ  [LATIN CAPITAL LETTER N WITH SMALL LETTER J]
            return L"Nj";
        case 0x24A9: // ⒩  [PARENTHESIZED LATIN SMALL LETTER N]
            return L"(n)";
        case 0x01CC: // ǌ  [LATIN SMALL LETTER NJ]
            return L"nj";
        case 0x00D2: // Ò  [LATIN CAPITAL LETTER O WITH GRAVE]
        case 0x00D3: // Ó  [LATIN CAPITAL LETTER O WITH ACUTE]
        case 0x00D4: // Ô  [LATIN CAPITAL LETTER O WITH CIRCUMFLEX]
        case 0x00D5: // Õ  [LATIN CAPITAL LETTER O WITH TILDE]
        case 0x00D6: // Ö  [LATIN CAPITAL LETTER O WITH DIAERESIS]
        case 0x00D8: // Ø  [LATIN CAPITAL LETTER O WITH STROKE]
        case 0x014C: // Ō  [LATIN CAPITAL LETTER O WITH MACRON]
        case 0x014E: // Ŏ  [LATIN CAPITAL LETTER O WITH BREVE]
        case 0x0150: // Ő  [LATIN CAPITAL LETTER O WITH DOUBLE ACUTE]
        case 0x0186: // Ɔ  [LATIN CAPITAL LETTER OPEN O]
        case 0x019F: // Ɵ  [LATIN CAPITAL LETTER O WITH MIDDLE TILDE]
        case 0x01A0: // Ơ  [LATIN CAPITAL LETTER O WITH HORN]
        case 0x01D1: // Ǒ  [LATIN CAPITAL LETTER O WITH CARON]
        case 0x01EA: // Ǫ  [LATIN CAPITAL LETTER O WITH OGONEK]
        case 0x01EC: // Ǭ  [LATIN CAPITAL LETTER O WITH OGONEK AND MACRON]
        case 0x01FE: // Ǿ  [LATIN CAPITAL LETTER O WITH STROKE AND ACUTE]
        case 0x020C: // Ȍ  [LATIN CAPITAL LETTER O WITH DOUBLE GRAVE]
        case 0x020E: // Ȏ  [LATIN CAPITAL LETTER O WITH INVERTED BREVE]
        case 0x022A: // Ȫ  [LATIN CAPITAL LETTER O WITH DIAERESIS AND MACRON]
        case 0x022C: // Ȭ  [LATIN CAPITAL LETTER O WITH TILDE AND MACRON]
        case 0x022E: // Ȯ  [LATIN CAPITAL LETTER O WITH DOT ABOVE]
        case 0x0230: // Ȱ  [LATIN CAPITAL LETTER O WITH DOT ABOVE AND MACRON]
        case 0x1D0F: // ᴏ  [LATIN LETTER SMALL CAPITAL O]
        case 0x1D10: // ᴐ  [LATIN LETTER SMALL CAPITAL OPEN O]
        case 0x1E4C: // Ṍ  [LATIN CAPITAL LETTER O WITH TILDE AND ACUTE]
        case 0x1E4E: // Ṏ  [LATIN CAPITAL LETTER O WITH TILDE AND DIAERESIS]
        case 0x1E50: // Ṑ  [LATIN CAPITAL LETTER O WITH MACRON AND GRAVE]
        case 0x1E52: // Ṓ  [LATIN CAPITAL LETTER O WITH MACRON AND ACUTE]
        case 0x1ECC: // Ọ  [LATIN CAPITAL LETTER O WITH DOT BELOW]
        case 0x1ECE: // Ỏ  [LATIN CAPITAL LETTER O WITH HOOK ABOVE]
        case 0x1ED0: // Ố  [LATIN CAPITAL LETTER O WITH CIRCUMFLEX AND ACUTE]
        case 0x1ED2: // Ồ  [LATIN CAPITAL LETTER O WITH CIRCUMFLEX AND GRAVE]
        case 0x1ED4: // Ổ  [LATIN CAPITAL LETTER O WITH CIRCUMFLEX AND HOOK ABOVE]
        case 0x1ED6: // Ỗ  [LATIN CAPITAL LETTER O WITH CIRCUMFLEX AND TILDE]
        case 0x1ED8: // Ộ  [LATIN CAPITAL LETTER O WITH CIRCUMFLEX AND DOT BELOW]
        case 0x1EDA: // Ớ  [LATIN CAPITAL LETTER O WITH HORN AND ACUTE]
        case 0x1EDC: // Ờ  [LATIN CAPITAL LETTER O WITH HORN AND GRAVE]
        case 0x1EDE: // Ở  [LATIN CAPITAL LETTER O WITH HORN AND HOOK ABOVE]
        case 0x1EE0: // Ỡ  [LATIN CAPITAL LETTER O WITH HORN AND TILDE]
        case 0x1EE2: // Ợ  [LATIN CAPITAL LETTER O WITH HORN AND DOT BELOW]
        case 0x24C4: // Ⓞ  [CIRCLED LATIN CAPITAL LETTER O]
        case 0xA74A: // Ꝋ  [LATIN CAPITAL LETTER O WITH LONG STROKE OVERLAY]
        case 0xA74C: // Ꝍ  [LATIN CAPITAL LETTER O WITH LOOP]
        case 0xFF2F: // Ｏ  [FULLWIDTH LATIN CAPITAL LETTER O]
        case 0x039F: // Ο  [GREEK CAPITAL LETTER OMICRON]
        case 0x038C: // Ό  [GREEK CAPITAL LETTER OMICRON WITH TONOS]
        case 0x2C9E: // Ⲟ  [COPTIC CAPITAL LETTER O]
        case 0x03A9: // Ω  [GREEK CAPITAL LETTER OMEGA]
        case 0x038F: // Ώ  [GREEK CAPITAL LETTER OMEGA WITH TONOS]
        case 0xA7B6: // Ꞷ  [LATIN CAPITAL LETTER OMEGA]
        case 0x041E: // О  [CYRILLIC CAPITAL LETTER O]
        case 0x046A: // Ѫ  [CYRILLIC CAPITAL LETTER BIG YUS]
        case 0xA65A: // Ꙛ  [CYRILLIC CAPITAL LETTER BLENDED YUS]
        case 0x0460: // Ѡ  [CYRILLIC CAPITAL LETTER OMEGA]
        case 0x047C: // Ѽ  [CYRILLIC CAPITAL LETTER OMEGA WITH TITLO]
        case 0xA64C: // Ꙍ  [CYRILLIC CAPITAL LETTER BROAD OMEGA]
        case 0x047A: // Ѻ  [CYRILLIC CAPITAL LETTER ROUND OMEGA]
        case 0x2C11: // Ⱁ  [GLAGOLITIC CAPITAL LETTER ONU]
        case 0x2C19: // Ⱉ  [GLAGOLITIC CAPITAL LETTER OTU]
        case 0x2C28: // Ⱘ  [GLAGOLITIC CAPITAL LETTER BIG YUS]
        case 0x16DF: // ᛟ  [RUNIC LETTER OTHALAN ETHEL O]
        case 0x16AE: // ᚮ  [RUNIC LETTER O]
        case 0x16A9: // ᚩ  [RUNIC LETTER OS O]
        case 0x16B0: // ᚰ  [RUNIC LETTER ON]
            return L"O";
        case 0x00F2: // ò  [LATIN SMALL LETTER O WITH GRAVE]
        case 0x00F3: // ó  [LATIN SMALL LETTER O WITH ACUTE]
        case 0x00F4: // ô  [LATIN SMALL LETTER O WITH CIRCUMFLEX]
        case 0x00F5: // õ  [LATIN SMALL LETTER O WITH TILDE]
        case 0x00F6: // ö  [LATIN SMALL LETTER O WITH DIAERESIS]
        case 0x00F8: // ø  [LATIN SMALL LETTER O WITH STROKE]
        case 0x014D: // ō  [LATIN SMALL LETTER O WITH MACRON]
        case 0x014F: // ŏ  [LATIN SMALL LETTER O WITH BREVE]
        case 0x0151: // ő  [LATIN SMALL LETTER O WITH DOUBLE ACUTE]
        case 0x01A1: // ơ  [LATIN SMALL LETTER O WITH HORN]
        case 0x01D2: // ǒ  [LATIN SMALL LETTER O WITH CARON]
        case 0x01EB: // ǫ  [LATIN SMALL LETTER O WITH OGONEK]
        case 0x01ED: // ǭ  [LATIN SMALL LETTER O WITH OGONEK AND MACRON]
        case 0x01FF: // ǿ  [LATIN SMALL LETTER O WITH STROKE AND ACUTE]
        case 0x020D: // ȍ  [LATIN SMALL LETTER O WITH DOUBLE GRAVE]
        case 0x020F: // ȏ  [LATIN SMALL LETTER O WITH INVERTED BREVE]
        case 0x022B: // ȫ  [LATIN SMALL LETTER O WITH DIAERESIS AND MACRON]
        case 0x022D: // ȭ  [LATIN SMALL LETTER O WITH TILDE AND MACRON]
        case 0x022F: // ȯ  [LATIN SMALL LETTER O WITH DOT ABOVE]
        case 0x0231: // ȱ  [LATIN SMALL LETTER O WITH DOT ABOVE AND MACRON]
        case 0x0254: // ɔ  [LATIN SMALL LETTER OPEN O]
        case 0x0275: // ɵ  [LATIN SMALL LETTER BARRED O]
        case 0x1D16: // ᴖ  [LATIN SMALL LETTER TOP HALF O]
        case 0x1D17: // ᴗ  [LATIN SMALL LETTER BOTTOM HALF O]
        case 0x1D97: // ᶗ  [LATIN SMALL LETTER OPEN O WITH RETROFLEX HOOK]
        case 0x1E4D: // ṍ  [LATIN SMALL LETTER O WITH TILDE AND ACUTE]
        case 0x1E4F: // ṏ  [LATIN SMALL LETTER O WITH TILDE AND DIAERESIS]
        case 0x1E51: // ṑ  [LATIN SMALL LETTER O WITH MACRON AND GRAVE]
        case 0x1E53: // ṓ  [LATIN SMALL LETTER O WITH MACRON AND ACUTE]
        case 0x1ECD: // ọ  [LATIN SMALL LETTER O WITH DOT BELOW]
        case 0x1ECF: // ỏ  [LATIN SMALL LETTER O WITH HOOK ABOVE]
        case 0x1ED1: // ố  [LATIN SMALL LETTER O WITH CIRCUMFLEX AND ACUTE]
        case 0x1ED3: // ồ  [LATIN SMALL LETTER O WITH CIRCUMFLEX AND GRAVE]
        case 0x1ED5: // ổ  [LATIN SMALL LETTER O WITH CIRCUMFLEX AND HOOK ABOVE]
        case 0x1ED7: // ỗ  [LATIN SMALL LETTER O WITH CIRCUMFLEX AND TILDE]
        case 0x1ED9: // ộ  [LATIN SMALL LETTER O WITH CIRCUMFLEX AND DOT BELOW]
        case 0x1EDB: // ớ  [LATIN SMALL LETTER O WITH HORN AND ACUTE]
        case 0x1EDD: // ờ  [LATIN SMALL LETTER O WITH HORN AND GRAVE]
        case 0x1EDF: // ở  [LATIN SMALL LETTER O WITH HORN AND HOOK ABOVE]
        case 0x1EE1: // ỡ  [LATIN SMALL LETTER O WITH HORN AND TILDE]
        case 0x1EE3: // ợ  [LATIN SMALL LETTER O WITH HORN AND DOT BELOW]
        case 0x2092: // ₒ  [LATIN SUBSCRIPT SMALL LETTER O]
        case 0x24DE: // ⓞ  [CIRCLED LATIN SMALL LETTER O]
        case 0x2C7A: // ⱺ  [LATIN SMALL LETTER O WITH LOW RING INSIDE]
        case 0xA74B: // ꝋ  [LATIN SMALL LETTER O WITH LONG STROKE OVERLAY]
        case 0xA74D: // ꝍ  [LATIN SMALL LETTER O WITH LOOP]
        case 0xFF4F: // ｏ  [FULLWIDTH LATIN SMALL LETTER O]
        case 0x00BA: // º  [MASCULINE ORDINAL INDICATOR]
        case 0x03BF: // ο  [GREEK SMALL LETTER OMICRON]
        case 0x03CC: // ό  [GREEK SMALL LETTER OMICRON WITH TONOS]
        case 0x2C9F: // ⲟ  [COPTIC SMALL LETTER O]
        case 0x03C9: // ω  [GREEK SMALL LETTER OMEGA]
        case 0x03CE: // ώ  [GREEK SMALL LETTER OMEGA WITH TONOS]
        case 0xA7B7: // ꞷ  [LATIN SMALL LETTER OMEGA]
        case 0x0277: // ɷ  [LATIN SMALL LETTER CLOSED OMEGA]
        case 0x043E: // о  [CYRILLIC SMALL LETTER O]
        case 0x046B: // ѫ  [CYRILLIC SMALL LETTER BIG YUS]
        case 0xA65B: // ꙛ  [CYRILLIC SMALL LETTER BLENDED YUS]
        case 0x0461: // ѡ  [CYRILLIC SMALL LETTER OMEGA]
        case 0x047D: // ѽ  [CYRILLIC SMALL LETTER OMEGA WITH TITLO]
        case 0xA64D: // ꙍ  [CYRILLIC SMALL LETTER BROAD OMEGA]
        case 0x047B: // ѻ  [CYRILLIC SMALL LETTER ROUND OMEGA]
        case 0x2C41: // ⱁ  [GLAGOLITIC SMALL LETTER ONU]
        case 0x2C49: // ⱉ  [GLAGOLITIC SMALL LETTER OTU]
        case 0x2C58: // ⱘ  [GLAGOLITIC SMALL LETTER BIG YUS]
            return L"o";
        case 0x0152: // Œ  [LATIN CAPITAL LIGATURE OE]
        case 0x0276: // ɶ  [LATIN LETTER SMALL CAPITAL OE]
        case 0x16AF: // ᚯ  [RUNIC LETTER OE]
            return L"OE";
        case 0xA74E: // Ꝏ  [LATIN CAPITAL LETTER OO]
        case 0x16F3: // ᛳ  [RUNIC LETTER OO]
            return L"OO";
        case 0x16F4: // ᛴ  [RUNIC LETTER FRANKS CASKET OS]
            return L"OS";
        case 0x0222: // Ȣ  [LATIN CAPITAL LETTER OU]
        case 0x1D15: // ᴕ  [LATIN LETTER SMALL CAPITAL OU]
            return L"OU";
        case 0x24AA: // ⒪  [PARENTHESIZED LATIN SMALL LETTER O]
            return L"(o)";
        case 0x0153: // œ  [LATIN SMALL LIGATURE OE]
        case 0x1D14: // ᴔ  [LATIN SMALL LETTER TURNED OE]
            return L"oe";
        case 0xA74F: // ꝏ  [LATIN SMALL LETTER OO]
            return L"oo";
        case 0x0223: // ȣ  [LATIN SMALL LETTER OU]
            return L"ou";
        case 0x01A4: // Ƥ  [LATIN CAPITAL LETTER P WITH HOOK]
        case 0x1D18: // ᴘ  [LATIN LETTER SMALL CAPITAL P]
        case 0x1E54: // Ṕ  [LATIN CAPITAL LETTER P WITH ACUTE]
        case 0x1E56: // Ṗ  [LATIN CAPITAL LETTER P WITH DOT ABOVE]
        case 0x24C5: // Ⓟ  [CIRCLED LATIN CAPITAL LETTER P]
        case 0x2C63: // Ᵽ  [LATIN CAPITAL LETTER P WITH STROKE]
        case 0xA750: // Ꝑ  [LATIN CAPITAL LETTER P WITH STROKE THROUGH DESCENDER]
        case 0xA752: // Ꝓ  [LATIN CAPITAL LETTER P WITH FLOURISH]
        case 0xA754: // Ꝕ  [LATIN CAPITAL LETTER P WITH SQUIRREL TAIL]
        case 0xFF30: // Ｐ  [FULLWIDTH LATIN CAPITAL LETTER P]
        case 0x03A0: // Π  [GREEK CAPITAL LETTER PI]
        case 0x2CA0: // Ⲡ  [COPTIC CAPITAL LETTER PI]
        case 0x041F: // П  [CYRILLIC CAPITAL LETTER PE]
        case 0x2C12: // Ⱂ  [GLAGOLITIC CAPITAL LETTER POKOJI]
        case 0x2C1A: // Ⱊ  [GLAGOLITIC CAPITAL LETTER PE]
        case 0x16C8: // ᛈ  [RUNIC LETTER PERTHO PEORTH P]
        case 0x16D4: // ᛔ  [RUNIC LETTER DOTTED-P]
        case 0x16D5: // ᛕ  [RUNIC LETTER OPEN-P]
            return L"P";
        case 0x01A5: // ƥ  [LATIN SMALL LETTER P WITH HOOK]
        case 0x1D71: // ᵱ  [LATIN SMALL LETTER P WITH MIDDLE TILDE]
        case 0x1D7D: // ᵽ  [LATIN SMALL LETTER P WITH STROKE]
        case 0x1D88: // ᶈ  [LATIN SMALL LETTER P WITH PALATAL HOOK]
        case 0x1E55: // ṕ  [LATIN SMALL LETTER P WITH ACUTE]
        case 0x1E57: // ṗ  [LATIN SMALL LETTER P WITH DOT ABOVE]
        case 0x24DF: // ⓟ  [CIRCLED LATIN SMALL LETTER P]
        case 0xA751: // ꝑ  [LATIN SMALL LETTER P WITH STROKE THROUGH DESCENDER]
        case 0xA753: // ꝓ  [LATIN SMALL LETTER P WITH FLOURISH]
        case 0xA755: // ꝕ  [LATIN SMALL LETTER P WITH SQUIRREL TAIL]
        case 0xA7FC: // ꟼ  [LATIN EPIGRAPHIC LETTER REVERSED P]
        case 0xFF50: // ｐ  [FULLWIDTH LATIN SMALL LETTER P]
        case 0x03C0: // π  [GREEK SMALL LETTER PI]
        case 0x03D6: // ϖ  [GREEK PI SYMBOL]
        case 0x2CA1: // ⲡ  [COPTIC SMALL LETTER PI]
        case 0x043F: // п  [CYRILLIC SMALL LETTER PE]
        case 0x2C42: // ⱂ  [GLAGOLITIC SMALL LETTER POKOJI]
        case 0x2C4A: // ⱊ  [GLAGOLITIC SMALL LETTER PE]
            return L"p";
        case 0x24AB: // ⒫  [PARENTHESIZED LATIN SMALL LETTER P]
            return L"(p)";
        case 0x024A: // Ɋ  [LATIN CAPITAL LETTER SMALL Q WITH HOOK TAIL]
        case 0x24C6: // Ⓠ  [CIRCLED LATIN CAPITAL LETTER Q]
        case 0xA756: // Ꝗ  [LATIN CAPITAL LETTER Q WITH STROKE THROUGH DESCENDER]
        case 0xA758: // Ꝙ  [LATIN CAPITAL LETTER Q WITH DIAGONAL STROKE]
        case 0xFF31: // Ｑ  [FULLWIDTH LATIN CAPITAL LETTER Q]
        case 0x03D8: // Ϙ  [GREEK LETTER ARCHAIC KOPPA]
        case 0x03DE: // Ϟ  [GREEK LETTER KOPPA]
        case 0x16E9: // ᛩ  [RUNIC LETTER Q]
            return L"Q";
        case 0x0138: // ĸ  [LATIN SMALL LETTER KRA]
        case 0x024B: // ɋ  [LATIN SMALL LETTER Q WITH HOOK TAIL]
        case 0x02A0: // ʠ  [LATIN SMALL LETTER Q WITH HOOK]
        case 0x24E0: // ⓠ  [CIRCLED LATIN SMALL LETTER Q]
        case 0xA757: // ꝗ  [LATIN SMALL LETTER Q WITH STROKE THROUGH DESCENDER]
        case 0xA759: // ꝙ  [LATIN SMALL LETTER Q WITH DIAGONAL STROKE]
        case 0xFF51: // ｑ  [FULLWIDTH LATIN SMALL LETTER Q]
        case 0x03D9: // ϙ  [GREEK SMALL LETTER ARCHAIC KOPPA]
        case 0x03DF: // ϟ  [GREEK SMALL LETTER KOPPA]
            return L"q";
        case 0x24AC: // ⒬  [PARENTHESIZED LATIN SMALL LETTER Q]
            return L"(q)";
        case 0x0239: // ȹ  [LATIN SMALL LETTER QP DIGRAPH]
            return L"qp";
        case 0x0154: // Ŕ  [LATIN CAPITAL LETTER R WITH ACUTE]
        case 0x0156: // Ŗ  [LATIN CAPITAL LETTER R WITH CEDILLA]
        case 0x0158: // Ř  [LATIN CAPITAL LETTER R WITH CARON]
        case 0x0210: // Ȑ  [LATIN CAPITAL LETTER R WITH DOUBLE GRAVE]
        case 0x0212: // Ȓ  [LATIN CAPITAL LETTER R WITH INVERTED BREVE]
        case 0x024C: // Ɍ  [LATIN CAPITAL LETTER R WITH STROKE]
        case 0x0280: // ʀ  [LATIN LETTER SMALL CAPITAL R]
        case 0x0281: // ʁ  [LATIN LETTER SMALL CAPITAL INVERTED R]
        case 0x1D19: // ᴙ  [LATIN LETTER SMALL CAPITAL REVERSED R]
        case 0x1D1A: // ᴚ  [LATIN LETTER SMALL CAPITAL TURNED R]
        case 0x1E58: // Ṙ  [LATIN CAPITAL LETTER R WITH DOT ABOVE]
        case 0x1E5A: // Ṛ  [LATIN CAPITAL LETTER R WITH DOT BELOW]
        case 0x1E5C: // Ṝ  [LATIN CAPITAL LETTER R WITH DOT BELOW AND MACRON]
        case 0x1E5E: // Ṟ  [LATIN CAPITAL LETTER R WITH LINE BELOW]
        case 0x24C7: // Ⓡ  [CIRCLED LATIN CAPITAL LETTER R]
        case 0x2C64: // Ɽ  [LATIN CAPITAL LETTER R WITH TAIL]
        case 0xA75A: // Ꝛ  [LATIN CAPITAL LETTER R ROTUNDA]
        case 0xA782: // Ꞃ  [LATIN CAPITAL LETTER INSULAR R]
        case 0xFF32: // Ｒ  [FULLWIDTH LATIN CAPITAL LETTER R]
        case 0x03A1: // Ρ  [GREEK CAPITAL LETTER RHO]
        case 0x1FEC: // Ῥ  [GREEK CAPITAL LETTER RHO WITH DASIA]
        case 0x1D29: // ᴩ  [GREEK LETTER SMALL CAPITAL RHO]
        case 0x2CA2: // Ⲣ  [COPTIC CAPITAL LETTER RO]
        case 0x0420: // Р  [CYRILLIC CAPITAL LETTER ER]
        case 0x2C13: // Ⱃ  [GLAGOLITIC CAPITAL LETTER RITSI]
        case 0x16B1: // ᚱ  [RUNIC LETTER RAIDO RAD REID R]
        case 0x16E6: // ᛦ  [RUNIC LETTER LONG-BRANCH-YR]
        case 0x16E7: // ᛧ  [RUNIC LETTER SHORT-TWIG-YR]
        case 0x16E8: // ᛨ  [RUNIC LETTER ICELANDIC-YR]
            return L"R";
        case 0x0155: // ŕ  [LATIN SMALL LETTER R WITH ACUTE]
        case 0x0157: // ŗ  [LATIN SMALL LETTER R WITH CEDILLA]
        case 0x0159: // ř  [LATIN SMALL LETTER R WITH CARON]
        case 0x0211: // ȑ  [LATIN SMALL LETTER R WITH DOUBLE GRAVE]
        case 0x0213: // ȓ  [LATIN SMALL LETTER R WITH INVERTED BREVE]
        case 0x024D: // ɍ  [LATIN SMALL LETTER R WITH STROKE]
        case 0x027C: // ɼ  [LATIN SMALL LETTER R WITH LONG LEG]
        case 0x027D: // ɽ  [LATIN SMALL LETTER R WITH TAIL]
        case 0x027E: // ɾ  [LATIN SMALL LETTER R WITH FISHHOOK]
        case 0x027F: // ɿ  [LATIN SMALL LETTER REVERSED R WITH FISHHOOK]
        case 0x1D63: // ᵣ  [LATIN SUBSCRIPT SMALL LETTER R]
        case 0x1D72: // ᵲ  [LATIN SMALL LETTER R WITH MIDDLE TILDE]
        case 0x1D73: // ᵳ  [LATIN SMALL LETTER R WITH FISHHOOK AND MIDDLE TILDE]
        case 0x1D89: // ᶉ  [LATIN SMALL LETTER R WITH PALATAL HOOK]
        case 0x1E59: // ṙ  [LATIN SMALL LETTER R WITH DOT ABOVE]
        case 0x1E5B: // ṛ  [LATIN SMALL LETTER R WITH DOT BELOW]
        case 0x1E5D: // ṝ  [LATIN SMALL LETTER R WITH DOT BELOW AND MACRON]
        case 0x1E5F: // ṟ  [LATIN SMALL LETTER R WITH LINE BELOW]
        case 0x24E1: // ⓡ  [CIRCLED LATIN SMALL LETTER R]
        case 0xA75B: // ꝛ  [LATIN SMALL LETTER R ROTUNDA]
        case 0xA783: // ꞃ  [LATIN SMALL LETTER INSULAR R]
        case 0xFF52: // ｒ  [FULLWIDTH LATIN SMALL LETTER R]
        case 0x03C1: // ρ  [GREEK SMALL LETTER RHO]
        case 0x1FE4: // ῤ  [GREEK SMALL LETTER RHO WITH PSILI]
        case 0x1FE5: // ῥ  [GREEK SMALL LETTER RHO WITH DASIA]
        case 0x03F1: // ϱ  [GREEK RHO SYMBOL]
        case 0x03FC: // ϼ  [GREEK RHO WITH STROKE SYMBOL]
        case 0x1D68: // ᵨ  [GREEK SUBSCRIPT SMALL LETTER RHO]
        case 0x2CA3: // ⲣ  [COPTIC SMALL LETTER RO]
        case 0x0440: // р  [CYRILLIC SMALL LETTER ER]
        case 0x2C43: // ⱃ  [GLAGOLITIC SMALL LETTER RITSI]
            return L"r";
        case 0x24AD: // ⒭  [PARENTHESIZED LATIN SMALL LETTER R]
            return L"(r)";
        case 0x015A: // Ś  [LATIN CAPITAL LETTER S WITH ACUTE]
        case 0x015C: // Ŝ  [LATIN CAPITAL LETTER S WITH CIRCUMFLEX]
        case 0x015E: // Ş  [LATIN CAPITAL LETTER S WITH CEDILLA]
        case 0x0160: // Š  [LATIN CAPITAL LETTER S WITH CARON]
        case 0x0218: // Ș  [LATIN CAPITAL LETTER S WITH COMMA BELOW]
        case 0x1E60: // Ṡ  [LATIN CAPITAL LETTER S WITH DOT ABOVE]
        case 0x1E62: // Ṣ  [LATIN CAPITAL LETTER S WITH DOT BELOW]
        case 0x1E64: // Ṥ  [LATIN CAPITAL LETTER S WITH ACUTE AND DOT ABOVE]
        case 0x1E66: // Ṧ  [LATIN CAPITAL LETTER S WITH CARON AND DOT ABOVE]
        case 0x1E68: // Ṩ  [LATIN CAPITAL LETTER S WITH DOT BELOW AND DOT ABOVE]
        case 0x24C8: // Ⓢ  [CIRCLED LATIN CAPITAL LETTER S]
        case 0xA731: // ꜱ  [LATIN LETTER SMALL CAPITAL S]
        case 0xA785: // ꞅ  [LATIN SMALL LETTER INSULAR S]
        case 0xFF33: // Ｓ  [FULLWIDTH LATIN CAPITAL LETTER S]
        case 0x03A3: // Σ  [GREEK CAPITAL LETTER SIGMA]
        case 0x03F9: // Ϲ  [GREEK CAPITAL LUNATE SIGMA SYMBOL]
        case 0x0421: // С  [CYRILLIC CAPITAL LETTER ES]
        case 0x2C14: // Ⱄ  [GLAGOLITIC CAPITAL LETTER SLOVO]
        case 0x16CA: // ᛊ  [RUNIC LETTER SOWILO S]
        case 0x16CB: // ᛋ  [RUNIC LETTER SIGEL LONG-BRANCH-SOL S]
        case 0x16CC: // ᛌ  [RUNIC LETTER SHORT-TWIG-SOL S]
            return L"S";
        case 0x015B: // ś  [LATIN SMALL LETTER S WITH ACUTE]
        case 0x015D: // ŝ  [LATIN SMALL LETTER S WITH CIRCUMFLEX]
        case 0x015F: // ş  [LATIN SMALL LETTER S WITH CEDILLA]
        case 0x0161: // š  [LATIN SMALL LETTER S WITH CARON]
        case 0x017F: // ſ  [LATIN SMALL LETTER LONG S]
        case 0x0219: // ș  [LATIN SMALL LETTER S WITH COMMA BELOW]
        case 0x023F: // ȿ  [LATIN SMALL LETTER S WITH SWASH TAIL]
        case 0x0282: // ʂ  [LATIN SMALL LETTER S WITH HOOK]
        case 0x1D74: // ᵴ  [LATIN SMALL LETTER S WITH MIDDLE TILDE]
        case 0x1D8A: // ᶊ  [LATIN SMALL LETTER S WITH PALATAL HOOK]
        case 0x1E61: // ṡ  [LATIN SMALL LETTER S WITH DOT ABOVE]
        case 0x1E63: // ṣ  [LATIN SMALL LETTER S WITH DOT BELOW]
        case 0x1E65: // ṥ  [LATIN SMALL LETTER S WITH ACUTE AND DOT ABOVE]
        case 0x1E67: // ṧ  [LATIN SMALL LETTER S WITH CARON AND DOT ABOVE]
        case 0x1E69: // ṩ  [LATIN SMALL LETTER S WITH DOT BELOW AND DOT ABOVE]
        case 0x1E9C: // ẜ  [LATIN SMALL LETTER LONG S WITH DIAGONAL STROKE]
        case 0x1E9D: // ẝ  [LATIN SMALL LETTER LONG S WITH HIGH STROKE]
        case 0x24E2: // ⓢ  [CIRCLED LATIN SMALL LETTER S]
        case 0xA784: // Ꞅ  [LATIN CAPITAL LETTER INSULAR S]
        case 0xFF53: // ｓ  [FULLWIDTH LATIN SMALL LETTER S]
        case 0x03C3: // σ  [GREEK SMALL LETTER SIGMA]
        case 0x03C2: // ς  [GREEK SMALL LETTER FINAL SIGMA]
        case 0x03F2: // ϲ  [GREEK LUNATE SIGMA SYMBOL]
        case 0x0441: // с  [CYRILLIC SMALL LETTER ES]
        case 0x2C44: // ⱄ  [GLAGOLITIC SMALL LETTER SLOVO]
            return L"s";
        case 0x1E9E: // ẞ  [LATIN CAPITAL LETTER SHARP S]
            return L"SS";
        case 0x16E5: // ᛥ  [RUNIC LETTER STAN]
            return L"ST";
        case 0x24AE: // ⒮  [PARENTHESIZED LATIN SMALL LETTER S]
            return L"(s)";
        case 0x00DF: // ß  [LATIN SMALL LETTER SHARP S]
            return L"ss";
        case 0xFB06: // ﬆ  [LATIN SMALL LIGATURE ST]
            return L"st";
        case 0x0162: // Ţ  [LATIN CAPITAL LETTER T WITH CEDILLA]
        case 0x0164: // Ť  [LATIN CAPITAL LETTER T WITH CARON]
        case 0x0166: // Ŧ  [LATIN CAPITAL LETTER T WITH STROKE]
        case 0x01AC: // Ƭ  [LATIN CAPITAL LETTER T WITH HOOK]
        case 0x01AE: // Ʈ  [LATIN CAPITAL LETTER T WITH RETROFLEX HOOK]
        case 0x021A: // Ț  [LATIN CAPITAL LETTER T WITH COMMA BELOW]
        case 0x023E: // Ⱦ  [LATIN CAPITAL LETTER T WITH DIAGONAL STROKE]
        case 0x1D1B: // ᴛ  [LATIN LETTER SMALL CAPITAL T]
        case 0x1E6A: // Ṫ  [LATIN CAPITAL LETTER T WITH DOT ABOVE]
        case 0x1E6C: // Ṭ  [LATIN CAPITAL LETTER T WITH DOT BELOW]
        case 0x1E6E: // Ṯ  [LATIN CAPITAL LETTER T WITH LINE BELOW]
        case 0x1E70: // Ṱ  [LATIN CAPITAL LETTER T WITH CIRCUMFLEX BELOW]
        case 0x24C9: // Ⓣ  [CIRCLED LATIN CAPITAL LETTER T]
        case 0xA786: // Ꞇ  [LATIN CAPITAL LETTER INSULAR T]
        case 0xFF34: // Ｔ  [FULLWIDTH LATIN CAPITAL LETTER T]
        case 0x03A4: // Τ  [GREEK CAPITAL LETTER TAU]
        case 0x2CA6: // Ⲧ  [COPTIC CAPITAL LETTER TAU]
        case 0x0422: // Т  [CYRILLIC CAPITAL LETTER TE]
        case 0x2C15: // Ⱅ  [GLAGOLITIC CAPITAL LETTER TVRIDO]
        case 0x16CF: // ᛏ  [RUNIC LETTER TIWAZ TIR TYR T]
        case 0x16D0: // ᛐ  [RUNIC LETTER SHORT-TWIG-TYR T]
            return L"T";
        case 0x0163: // ţ  [LATIN SMALL LETTER T WITH CEDILLA]
        case 0x0165: // ť  [LATIN SMALL LETTER T WITH CARON]
        case 0x0167: // ŧ  [LATIN SMALL LETTER T WITH STROKE]
        case 0x01AB: // ƫ  [LATIN SMALL LETTER T WITH PALATAL HOOK]
        case 0x01AD: // ƭ  [LATIN SMALL LETTER T WITH HOOK]
        case 0x021B: // ț  [LATIN SMALL LETTER T WITH COMMA BELOW]
        case 0x0236: // ȶ  [LATIN SMALL LETTER T WITH CURL]
        case 0x0287: // ʇ  [LATIN SMALL LETTER TURNED T]
        case 0x0288: // ʈ  [LATIN SMALL LETTER T WITH RETROFLEX HOOK]
        case 0x1D75: // ᵵ  [LATIN SMALL LETTER T WITH MIDDLE TILDE]
        case 0x1E6B: // ṫ  [LATIN SMALL LETTER T WITH DOT ABOVE]
        case 0x1E6D: // ṭ  [LATIN SMALL LETTER T WITH DOT BELOW]
        case 0x1E6F: // ṯ  [LATIN SMALL LETTER T WITH LINE BELOW]
        case 0x1E71: // ṱ  [LATIN SMALL LETTER T WITH CIRCUMFLEX BELOW]
        case 0x1E97: // ẗ  [LATIN SMALL LETTER T WITH DIAERESIS]
        case 0x24E3: // ⓣ  [CIRCLED LATIN SMALL LETTER T]
        case 0x2C66: // ⱦ  [LATIN SMALL LETTER T WITH DIAGONAL STROKE]
        case 0xFF54: // ｔ  [FULLWIDTH LATIN SMALL LETTER T]
        case 0x03C4: // τ  [GREEK SMALL LETTER TAU]
        case 0x2CA7: // ⲧ  [COPTIC SMALL LETTER TAU]
        case 0x0442: // т  [CYRILLIC SMALL LETTER TE]
        case 0x1C84: // ᲄ  [CYRILLIC SMALL LETTER TALL TE]
        case 0x1C85: // ᲅ  [CYRILLIC SMALL LETTER THREE-LEGGED TE]
        case 0x2C45: // ⱅ  [GLAGOLITIC SMALL LETTER TVRIDO]
            return L"t";
        case 0x00DE: // Þ  [LATIN CAPITAL LETTER THORN]
        case 0xA766: // Ꝧ  [LATIN CAPITAL LETTER THORN WITH STROKE THROUGH DESCENDER]
        case 0x0398: // Θ  [GREEK CAPITAL LETTER THETA]
        case 0x03F4: // ϴ  [GREEK CAPITAL THETA SYMBOL]
        case 0x2C90: // Ⲑ  [COPTIC CAPITAL LETTER THETHE]
        case 0x0472: // Ѳ  [CYRILLIC CAPITAL LETTER FITA]
        case 0x2C2A: // Ⱚ  [GLAGOLITIC CAPITAL LETTER FITA]
        case 0x16A6: // ᚦ  [RUNIC LETTER THURISAZ THURS THORN]
        case 0x16A7: // ᚧ  [RUNIC LETTER ETH]
            return L"TH";
        case 0xA728: // Ꜩ  [LATIN CAPITAL LETTER TZ]
            return L"TZ";
        case 0x24AF: // ⒯  [PARENTHESIZED LATIN SMALL LETTER T]
            return L"(t)";
        case 0x02A8: // ʨ  [LATIN SMALL LETTER TC DIGRAPH WITH CURL]
            return L"tc";
        case 0x00FE: // þ  [LATIN SMALL LETTER THORN]
        case 0x1D7A: // ᵺ  [LATIN SMALL LETTER TH WITH STRIKETHROUGH]
        case 0xA767: // ꝧ  [LATIN SMALL LETTER THORN WITH STROKE THROUGH DESCENDER]
        case 0x03B8: // θ  [GREEK SMALL LETTER THETA]
        case 0x03D1: // ϑ  [GREEK THETA SYMBOL]
        case 0x1DBF: // ᶿ  [MODIFIER LETTER SMALL THETA]
        case 0x2C91: // ⲑ  [COPTIC SMALL LETTER THETHE]
        case 0x0473: // ѳ  [CYRILLIC SMALL LETTER FITA]
        case 0x2C5A: // ⱚ  [GLAGOLITIC SMALL LETTER FITA]
            return L"th";
        case 0x02A6: // ʦ  [LATIN SMALL LETTER TS DIGRAPH]
        case 0x0446: // ц  [CYRILLIC SMALL LETTER TSE]
        case 0x045B: // ћ  [CYRILLIC SMALL LETTER TSHE]
        case 0x2C4C: // ⱌ  [GLAGOLITIC SMALL LETTER TSI]
            return L"ts";
        case 0xA729: // ꜩ  [LATIN SMALL LETTER TZ]
            return L"tz";
        case 0x00D9: // Ù  [LATIN CAPITAL LETTER U WITH GRAVE]
        case 0x00DA: // Ú  [LATIN CAPITAL LETTER U WITH ACUTE]
        case 0x00DB: // Û  [LATIN CAPITAL LETTER U WITH CIRCUMFLEX]
        case 0x00DC: // Ü  [LATIN CAPITAL LETTER U WITH DIAERESIS]
        case 0x0168: // Ũ  [LATIN CAPITAL LETTER U WITH TILDE]
        case 0x016A: // Ū  [LATIN CAPITAL LETTER U WITH MACRON]
        case 0x016C: // Ŭ  [LATIN CAPITAL LETTER U WITH BREVE]
        case 0x016E: // Ů  [LATIN CAPITAL LETTER U WITH RING ABOVE]
        case 0x0170: // Ű  [LATIN CAPITAL LETTER U WITH DOUBLE ACUTE]
        case 0x0172: // Ų  [LATIN CAPITAL LETTER U WITH OGONEK]
        case 0x01AF: // Ư  [LATIN CAPITAL LETTER U WITH HORN]
        case 0x01D3: // Ǔ  [LATIN CAPITAL LETTER U WITH CARON]
        case 0x01D5: // Ǖ  [LATIN CAPITAL LETTER U WITH DIAERESIS AND MACRON]
        case 0x01D7: // Ǘ  [LATIN CAPITAL LETTER U WITH DIAERESIS AND ACUTE]
        case 0x01D9: // Ǚ  [LATIN CAPITAL LETTER U WITH DIAERESIS AND CARON]
        case 0x01DB: // Ǜ  [LATIN CAPITAL LETTER U WITH DIAERESIS AND GRAVE]
        case 0x0214: // Ȕ  [LATIN CAPITAL LETTER U WITH DOUBLE GRAVE]
        case 0x0216: // Ȗ  [LATIN CAPITAL LETTER U WITH INVERTED BREVE]
        case 0x0244: // Ʉ  [LATIN CAPITAL LETTER U BAR]
        case 0x1D1C: // ᴜ  [LATIN LETTER SMALL CAPITAL U]
        case 0x1D7E: // ᵾ  [LATIN SMALL CAPITAL LETTER U WITH STROKE]
        case 0x1E72: // Ṳ  [LATIN CAPITAL LETTER U WITH DIAERESIS BELOW]
        case 0x1E74: // Ṵ  [LATIN CAPITAL LETTER U WITH TILDE BELOW]
        case 0x1E76: // Ṷ  [LATIN CAPITAL LETTER U WITH CIRCUMFLEX BELOW]
        case 0x1E78: // Ṹ  [LATIN CAPITAL LETTER U WITH TILDE AND ACUTE]
        case 0x1E7A: // Ṻ  [LATIN CAPITAL LETTER U WITH MACRON AND DIAERESIS]
        case 0x1EE4: // Ụ  [LATIN CAPITAL LETTER U WITH DOT BELOW]
        case 0x1EE6: // Ủ  [LATIN CAPITAL LETTER U WITH HOOK ABOVE]
        case 0x1EE8: // Ứ  [LATIN CAPITAL LETTER U WITH HORN AND ACUTE]
        case 0x1EEA: // Ừ  [LATIN CAPITAL LETTER U WITH HORN AND GRAVE]
        case 0x1EEC: // Ử  [LATIN CAPITAL LETTER U WITH HORN AND HOOK ABOVE]
        case 0x1EEE: // Ữ  [LATIN CAPITAL LETTER U WITH HORN AND TILDE]
        case 0x1EF0: // Ự  [LATIN CAPITAL LETTER U WITH HORN AND DOT BELOW]
        case 0x24CA: // Ⓤ  [CIRCLED LATIN CAPITAL LETTER U]
        case 0xFF35: // Ｕ  [FULLWIDTH LATIN CAPITAL LETTER U]
        case 0x01B1: // Ʊ  [LATIN CAPITAL LETTER UPSILON]
        case 0x0423: // У  [CYRILLIC CAPITAL LETTER U]
        case 0x040E: // Ў  [CYRILLIC CAPITAL LETTER SHORT U]
        case 0x2CA8: // Ⲩ  [COPTIC CAPITAL LETTER UA]
        case 0x0478: // Ѹ  [CYRILLIC CAPITAL LETTER UK]
        case 0xA64A: // Ꙋ  [CYRILLIC CAPITAL LETTER MONOGRAPH UK]
        case 0x2C16: // Ⱆ  [GLAGOLITIC CAPITAL LETTER UKU]
        case 0x16A2: // ᚢ  [RUNIC LETTER URUZ UR U]
            return L"U";
        case 0x00F9: // ù  [LATIN SMALL LETTER U WITH GRAVE]
        case 0x00FA: // ú  [LATIN SMALL LETTER U WITH ACUTE]
        case 0x00FB: // û  [LATIN SMALL LETTER U WITH CIRCUMFLEX]
        case 0x00FC: // ü  [LATIN SMALL LETTER U WITH DIAERESIS]
        case 0x0169: // ũ  [LATIN SMALL LETTER U WITH TILDE]
        case 0x016B: // ū  [LATIN SMALL LETTER U WITH MACRON]
        case 0x016D: // ŭ  [LATIN SMALL LETTER U WITH BREVE]
        case 0x016F: // ů  [LATIN SMALL LETTER U WITH RING ABOVE]
        case 0x0171: // ű  [LATIN SMALL LETTER U WITH DOUBLE ACUTE]
        case 0x0173: // ų  [LATIN SMALL LETTER U WITH OGONEK]
        case 0x01B0: // ư  [LATIN SMALL LETTER U WITH HORN]
        case 0x01D4: // ǔ  [LATIN SMALL LETTER U WITH CARON]
        case 0x01D6: // ǖ  [LATIN SMALL LETTER U WITH DIAERESIS AND MACRON]
        case 0x01D8: // ǘ  [LATIN SMALL LETTER U WITH DIAERESIS AND ACUTE]
        case 0x01DA: // ǚ  [LATIN SMALL LETTER U WITH DIAERESIS AND CARON]
        case 0x01DC: // ǜ  [LATIN SMALL LETTER U WITH DIAERESIS AND GRAVE]
        case 0x0215: // ȕ  [LATIN SMALL LETTER U WITH DOUBLE GRAVE]
        case 0x0217: // ȗ  [LATIN SMALL LETTER U WITH INVERTED BREVE]
        case 0x0289: // ʉ  [LATIN SMALL LETTER U BAR]
        case 0x1D64: // ᵤ  [LATIN SUBSCRIPT SMALL LETTER U]
        case 0x1D99: // ᶙ  [LATIN SMALL LETTER U WITH RETROFLEX HOOK]
        case 0x1E73: // ṳ  [LATIN SMALL LETTER U WITH DIAERESIS BELOW]
        case 0x1E75: // ṵ  [LATIN SMALL LETTER U WITH TILDE BELOW]
        case 0x1E77: // ṷ  [LATIN SMALL LETTER U WITH CIRCUMFLEX BELOW]
        case 0x1E79: // ṹ  [LATIN SMALL LETTER U WITH TILDE AND ACUTE]
        case 0x1E7B: // ṻ  [LATIN SMALL LETTER U WITH MACRON AND DIAERESIS]
        case 0x1EE5: // ụ  [LATIN SMALL LETTER U WITH DOT BELOW]
        case 0x1EE7: // ủ  [LATIN SMALL LETTER U WITH HOOK ABOVE]
        case 0x1EE9: // ứ  [LATIN SMALL LETTER U WITH HORN AND ACUTE]
        case 0x1EEB: // ừ  [LATIN SMALL LETTER U WITH HORN AND GRAVE]
        case 0x1EED: // ử  [LATIN SMALL LETTER U WITH HORN AND HOOK ABOVE]
        case 0x1EEF: // ữ  [LATIN SMALL LETTER U WITH HORN AND TILDE]
        case 0x1EF1: // ự  [LATIN SMALL LETTER U WITH HORN AND DOT BELOW]
        case 0x24E4: // ⓤ  [CIRCLED LATIN SMALL LETTER U]
        case 0xFF55: // ｕ  [FULLWIDTH LATIN SMALL LETTER U]
        case 0x028A: // ʊ  [LATIN SMALL LETTER UPSILON]
        case 0x1DB7: // ᶷ  [MODIFIER LETTER SMALL UPSILON]
        case 0x1D7F: // ᵿ  [LATIN SMALL LETTER UPSILON WITH STROKE]
        case 0x0443: // у  [CYRILLIC SMALL LETTER U]
        case 0x045E: // ў  [CYRILLIC SMALL LETTER SHORT U]
        case 0x2CA9: // ⲩ  [COPTIC SMALL LETTER UA]
        case 0x0479: // ѹ  [CYRILLIC SMALL LETTER UK]
        case 0xA64B: // ꙋ  [CYRILLIC SMALL LETTER MONOGRAPH UK]
        case 0x2C46: // ⱆ  [GLAGOLITIC SMALL LETTER UKU]
            return L"u";
        case 0x24B0: // ⒰  [PARENTHESIZED LATIN SMALL LETTER U]
            return L"(u)";
        case 0x1D6B: // ᵫ  [LATIN SMALL LETTER UE]
            return L"ue";
        case 0x01B2: // Ʋ  [LATIN CAPITAL LETTER V WITH HOOK]
        case 0x0245: // Ʌ  [LATIN CAPITAL LETTER TURNED V]
        case 0x1D20: // ᴠ  [LATIN LETTER SMALL CAPITAL V]
        case 0x1E7C: // Ṽ  [LATIN CAPITAL LETTER V WITH TILDE]
        case 0x1E7E: // Ṿ  [LATIN CAPITAL LETTER V WITH DOT BELOW]
        case 0x1EFC: // Ỽ  [LATIN CAPITAL LETTER MIDDLE-WELSH V]
        case 0x24CB: // Ⓥ  [CIRCLED LATIN CAPITAL LETTER V]
        case 0xA75E: // Ꝟ  [LATIN CAPITAL LETTER V WITH DIAGONAL STROKE]
        case 0xA768: // Ꝩ  [LATIN CAPITAL LETTER VEND]
        case 0xFF36: // Ｖ  [FULLWIDTH LATIN CAPITAL LETTER V]
        case 0x0412: // В  [CYRILLIC CAPITAL LETTER VE]
        case 0x2C02: // Ⰲ  [GLAGOLITIC CAPITAL LETTER VEDE]
        case 0x16A1: // ᚡ  [RUNIC LETTER V]
            return L"V";
        case 0x028B: // ʋ  [LATIN SMALL LETTER V WITH HOOK]
        case 0x028C: // ʌ  [LATIN SMALL LETTER TURNED V]
        case 0x1D65: // ᵥ  [LATIN SUBSCRIPT SMALL LETTER V]
        case 0x1D8C: // ᶌ  [LATIN SMALL LETTER V WITH PALATAL HOOK]
        case 0x1E7D: // ṽ  [LATIN SMALL LETTER V WITH TILDE]
        case 0x1E7F: // ṿ  [LATIN SMALL LETTER V WITH DOT BELOW]
        case 0x24E5: // ⓥ  [CIRCLED LATIN SMALL LETTER V]
        case 0x2C71: // ⱱ  [LATIN SMALL LETTER V WITH RIGHT HOOK]
        case 0x2C74: // ⱴ  [LATIN SMALL LETTER V WITH CURL]
        case 0xA75F: // ꝟ  [LATIN SMALL LETTER V WITH DIAGONAL STROKE]
        case 0xFF56: // ｖ  [FULLWIDTH LATIN SMALL LETTER V]
        case 0x0432: // в  [CYRILLIC SMALL LETTER VE]
        case 0x1C80: // ᲀ  [CYRILLIC SMALL LETTER ROUNDED VE]
        case 0x2C32: // ⰲ  [GLAGOLITIC SMALL LETTER VEDE]
            return L"v";
        case 0xA760: // Ꝡ  [LATIN CAPITAL LETTER VY]
            return L"VY";
        case 0x24B1: // ⒱  [PARENTHESIZED LATIN SMALL LETTER V]
            return L"(v)";
        case 0xA761: // ꝡ  [LATIN SMALL LETTER VY]
            return L"vy";
        case 0x0174: // Ŵ  [LATIN CAPITAL LETTER W WITH CIRCUMFLEX]
        case 0x01F7: // Ƿ  [LATIN CAPITAL LETTER WYNN]
        case 0x1D21: // ᴡ  [LATIN LETTER SMALL CAPITAL W]
        case 0x1E80: // Ẁ  [LATIN CAPITAL LETTER W WITH GRAVE]
        case 0x1E82: // Ẃ  [LATIN CAPITAL LETTER W WITH ACUTE]
        case 0x1E84: // Ẅ  [LATIN CAPITAL LETTER W WITH DIAERESIS]
        case 0x1E86: // Ẇ  [LATIN CAPITAL LETTER W WITH DOT ABOVE]
        case 0x1E88: // Ẉ  [LATIN CAPITAL LETTER W WITH DOT BELOW]
        case 0x24CC: // Ⓦ  [CIRCLED LATIN CAPITAL LETTER W]
        case 0x2C72: // Ⱳ  [LATIN CAPITAL LETTER W WITH HOOK]
        case 0xFF37: // Ｗ  [FULLWIDTH LATIN CAPITAL LETTER W]
        case 0x16B9: // ᚹ  [RUNIC LETTER WUNJO WYNN W]
        case 0x16A5: // ᚥ  [RUNIC LETTER W]
            return L"W";
        case 0x0175: // ŵ  [LATIN SMALL LETTER W WITH CIRCUMFLEX]
        case 0x01BF: // ƿ  [LATIN LETTER WYNN]
        case 0x028D: // ʍ  [LATIN SMALL LETTER TURNED W]
        case 0x1E81: // ẁ  [LATIN SMALL LETTER W WITH GRAVE]
        case 0x1E83: // ẃ  [LATIN SMALL LETTER W WITH ACUTE]
        case 0x1E85: // ẅ  [LATIN SMALL LETTER W WITH DIAERESIS]
        case 0x1E87: // ẇ  [LATIN SMALL LETTER W WITH DOT ABOVE]
        case 0x1E89: // ẉ  [LATIN SMALL LETTER W WITH DOT BELOW]
        case 0x1E98: // ẘ  [LATIN SMALL LETTER W WITH RING ABOVE]
        case 0x24E6: // ⓦ  [CIRCLED LATIN SMALL LETTER W]
        case 0x2C73: // ⱳ  [LATIN SMALL LETTER W WITH HOOK]
        case 0xFF57: // ｗ  [FULLWIDTH LATIN SMALL LETTER W]
            return L"w";
        case 0x24B2: // ⒲  [PARENTHESIZED LATIN SMALL LETTER W]
            return L"(w)";
        case 0x1E8A: // Ẋ  [LATIN CAPITAL LETTER X WITH DOT ABOVE]
        case 0x1E8C: // Ẍ  [LATIN CAPITAL LETTER X WITH DIAERESIS]
        case 0x24CD: // Ⓧ  [CIRCLED LATIN CAPITAL LETTER X]
        case 0xFF38: // Ｘ  [FULLWIDTH LATIN CAPITAL LETTER X]
        case 0x16EA: // ᛪ  [RUNIC LETTER X]
            return L"X";
        case 0x1D8D: // ᶍ  [LATIN SMALL LETTER X WITH PALATAL HOOK]
        case 0x1E8B: // ẋ  [LATIN SMALL LETTER X WITH DOT ABOVE]
        case 0x1E8D: // ẍ  [LATIN SMALL LETTER X WITH DIAERESIS]
        case 0x2093: // ₓ  [LATIN SUBSCRIPT SMALL LETTER X]
        case 0x24E7: // ⓧ  [CIRCLED LATIN SMALL LETTER X]
        case 0xFF58: // ｘ  [FULLWIDTH LATIN SMALL LETTER X]
            return L"x";
        case 0x24B3: // ⒳  [PARENTHESIZED LATIN SMALL LETTER X]
            return L"(x)";
        case 0x00DD: // Ý  [LATIN CAPITAL LETTER Y WITH ACUTE]
        case 0x0176: // Ŷ  [LATIN CAPITAL LETTER Y WITH CIRCUMFLEX]
        case 0x0178: // Ÿ  [LATIN CAPITAL LETTER Y WITH DIAERESIS]
        case 0x01B3: // Ƴ  [LATIN CAPITAL LETTER Y WITH HOOK]
        case 0x0232: // Ȳ  [LATIN CAPITAL LETTER Y WITH MACRON]
        case 0x024E: // Ɏ  [LATIN CAPITAL LETTER Y WITH STROKE]
        case 0x028F: // ʏ  [LATIN LETTER SMALL CAPITAL Y]
        case 0x1E8E: // Ẏ  [LATIN CAPITAL LETTER Y WITH DOT ABOVE]
        case 0x1EF2: // Ỳ  [LATIN CAPITAL LETTER Y WITH GRAVE]
        case 0x1EF4: // Ỵ  [LATIN CAPITAL LETTER Y WITH DOT BELOW]
        case 0x1EF6: // Ỷ  [LATIN CAPITAL LETTER Y WITH HOOK ABOVE]
        case 0x1EF8: // Ỹ  [LATIN CAPITAL LETTER Y WITH TILDE]
        case 0x1EFE: // Ỿ  [LATIN CAPITAL LETTER Y WITH LOOP]
        case 0x24CE: // Ⓨ  [CIRCLED LATIN CAPITAL LETTER Y]
        case 0xFF39: // Ｙ  [FULLWIDTH LATIN CAPITAL LETTER Y]
        case 0x03A5: // Υ  [GREEK CAPITAL LETTER UPSILON]
        case 0x03D2: // ϒ  [GREEK UPSILON WITH HOOK SYMBOL]
        case 0x038E: // Ύ  [GREEK CAPITAL LETTER UPSILON WITH TONOS]
        case 0x03AB: // Ϋ  [GREEK CAPITAL LETTER UPSILON WITH DIALYTIKA]
        case 0x0419: // Й  [CYRILLIC CAPITAL LETTER SHORT I]
        case 0x16A4: // ᚤ  [RUNIC LETTER Y]
        case 0x16A3: // ᚣ  [RUNIC LETTER YR]
            return L"Y";
        case 0x00FD: // ý  [LATIN SMALL LETTER Y WITH ACUTE]
        case 0x00FF: // ÿ  [LATIN SMALL LETTER Y WITH DIAERESIS]
        case 0x0177: // ŷ  [LATIN SMALL LETTER Y WITH CIRCUMFLEX]
        case 0x01B4: // ƴ  [LATIN SMALL LETTER Y WITH HOOK]
        case 0x0233: // ȳ  [LATIN SMALL LETTER Y WITH MACRON]
        case 0x024F: // ɏ  [LATIN SMALL LETTER Y WITH STROKE]
        case 0x028E: // ʎ  [LATIN SMALL LETTER TURNED Y]
        case 0x1E8F: // ẏ  [LATIN SMALL LETTER Y WITH DOT ABOVE]
        case 0x1E99: // ẙ  [LATIN SMALL LETTER Y WITH RING ABOVE]
        case 0x1EF3: // ỳ  [LATIN SMALL LETTER Y WITH GRAVE]
        case 0x1EF5: // ỵ  [LATIN SMALL LETTER Y WITH DOT BELOW]
        case 0x1EF7: // ỷ  [LATIN SMALL LETTER Y WITH HOOK ABOVE]
        case 0x1EF9: // ỹ  [LATIN SMALL LETTER Y WITH TILDE]
        case 0x1EFF: // ỿ  [LATIN SMALL LETTER Y WITH LOOP]
        case 0x24E8: // ⓨ  [CIRCLED LATIN SMALL LETTER Y]
        case 0xFF59: // ｙ  [FULLWIDTH LATIN SMALL LETTER Y]
        case 0x03C5: // υ  [GREEK SMALL LETTER UPSILON]
        case 0x03CD: // ύ  [GREEK SMALL LETTER UPSILON WITH TONOS]
        case 0x03CB: // ϋ  [GREEK SMALL LETTER UPSILON WITH DIALYTIKA]
        case 0x0439: // й  [CYRILLIC SMALL LETTER SHORT I]
            return L"y";
        case 0x24B4: // ⒴  [PARENTHESIZED LATIN SMALL LETTER Y]
            return L"(y)";
        case 0x0179: // Ź  [LATIN CAPITAL LETTER Z WITH ACUTE]
        case 0x017B: // Ż  [LATIN CAPITAL LETTER Z WITH DOT ABOVE]
        case 0x017D: // Ž  [LATIN CAPITAL LETTER Z WITH CARON]
        case 0x01B5: // Ƶ  [LATIN CAPITAL LETTER Z WITH STROKE]
        case 0x021C: // Ȝ  [LATIN CAPITAL LETTER YOGH]
        case 0x0224: // Ȥ  [LATIN CAPITAL LETTER Z WITH HOOK]
        case 0x1D22: // ᴢ  [LATIN LETTER SMALL CAPITAL Z]
        case 0x1E90: // Ẑ  [LATIN CAPITAL LETTER Z WITH CIRCUMFLEX]
        case 0x1E92: // Ẓ  [LATIN CAPITAL LETTER Z WITH DOT BELOW]
        case 0x1E94: // Ẕ  [LATIN CAPITAL LETTER Z WITH LINE BELOW]
        case 0x24CF: // Ⓩ  [CIRCLED LATIN CAPITAL LETTER Z]
        case 0x2C6B: // Ⱬ  [LATIN CAPITAL LETTER Z WITH DESCENDER]
        case 0xA762: // Ꝣ  [LATIN CAPITAL LETTER VISIGOTHIC Z]
        case 0xFF3A: // Ｚ  [FULLWIDTH LATIN CAPITAL LETTER Z]
        case 0x0396: // Ζ  [GREEK CAPITAL LETTER ZETA]
        case 0x2C8A: // Ⲋ  [COPTIC CAPITAL LETTER SOU]
        case 0x0417: // З  [CYRILLIC CAPITAL LETTER ZE]
        case 0xA640: // Ꙁ  [CYRILLIC CAPITAL LETTER ZEMLYA]
        case 0x2C08: // Ⰸ  [GLAGOLITIC CAPITAL LETTER ZEMLJA]
        case 0x16C9: // ᛉ  [RUNIC LETTER ALGIZ EOLHX]
        case 0x16CE: // ᛎ  [RUNIC LETTER Z]
            return L"Z";
        case 0x017A: // ź  [LATIN SMALL LETTER Z WITH ACUTE]
        case 0x017C: // ż  [LATIN SMALL LETTER Z WITH DOT ABOVE]
        case 0x017E: // ž  [LATIN SMALL LETTER Z WITH CARON]
        case 0x01B6: // ƶ  [LATIN SMALL LETTER Z WITH STROKE]
        case 0x021D: // ȝ  [LATIN SMALL LETTER YOGH]
        case 0x0225: // ȥ  [LATIN SMALL LETTER Z WITH HOOK]
        case 0x0240: // ɀ  [LATIN SMALL LETTER Z WITH SWASH TAIL]
        case 0x0290: // ʐ  [LATIN SMALL LETTER Z WITH RETROFLEX HOOK]
        case 0x0291: // ʑ  [LATIN SMALL LETTER Z WITH CURL]
        case 0x1D76: // ᵶ  [LATIN SMALL LETTER Z WITH MIDDLE TILDE]
        case 0x1D8E: // ᶎ  [LATIN SMALL LETTER Z WITH PALATAL HOOK]
        case 0x1E91: // ẑ  [LATIN SMALL LETTER Z WITH CIRCUMFLEX]
        case 0x1E93: // ẓ  [LATIN SMALL LETTER Z WITH DOT BELOW]
        case 0x1E95: // ẕ  [LATIN SMALL LETTER Z WITH LINE BELOW]
        case 0x24E9: // ⓩ  [CIRCLED LATIN SMALL LETTER Z]
        case 0x2C6C: // ⱬ  [LATIN SMALL LETTER Z WITH DESCENDER]
        case 0xA763: // ꝣ  [LATIN SMALL LETTER VISIGOTHIC Z]
        case 0xFF5A: // ｚ  [FULLWIDTH LATIN SMALL LETTER Z]
        case 0x03B6: // ζ  [GREEK SMALL LETTER ZETA]
        case 0x2C8B: // ⲋ  [COPTIC SMALL LETTER SOU]
        case 0x0437: // з  [CYRILLIC SMALL LETTER ZE]
        case 0xA641: // ꙁ  [CYRILLIC SMALL LETTER ZEMLYA]
        case 0x2C38: // ⰸ  [GLAGOLITIC SMALL LETTER ZEMLJA]
            return L"z";
        case 0x24B5: // ⒵  [PARENTHESIZED LATIN SMALL LETTER Z]
            return L"(z)";
        case 0x2070: // ⁰  [SUPERSCRIPT ZERO]
        case 0x2080: // ₀  [SUBSCRIPT ZERO]
        case 0x24EA: // ⓪  [CIRCLED DIGIT ZERO]
        case 0x24FF: // ⓿  [NEGATIVE CIRCLED DIGIT ZERO]
        case 0xFF10: // ０  [FULLWIDTH DIGIT ZERO]
            return L"0";
        case 0x00B9: // ¹  [SUPERSCRIPT ONE]
        case 0x2081: // ₁  [SUBSCRIPT ONE]
        case 0x2460: // ①  [CIRCLED DIGIT ONE]
        case 0x24F5: // ⓵  [DOUBLE CIRCLED DIGIT ONE]
        case 0x2776: // ❶  [DINGBAT NEGATIVE CIRCLED DIGIT ONE]
        case 0x2780: // ➀  [DINGBAT CIRCLED SANS-SERIF DIGIT ONE]
        case 0x278A: // ➊  [DINGBAT NEGATIVE CIRCLED SANS-SERIF DIGIT ONE]
        case 0xFF11: // １  [FULLWIDTH DIGIT ONE]
            return L"1";
        case 0x2488: // ⒈  [DIGIT ONE FULL STOP]
            return L"1.";
        case 0x2474: // ⑴  [PARENTHESIZED DIGIT ONE]
            return L"(1)";
        case 0x00B2: // ²  [SUPERSCRIPT TWO]
        case 0x2082: // ₂  [SUBSCRIPT TWO]
        case 0x2461: // ②  [CIRCLED DIGIT TWO]
        case 0x24F6: // ⓶  [DOUBLE CIRCLED DIGIT TWO]
        case 0x2777: // ❷  [DINGBAT NEGATIVE CIRCLED DIGIT TWO]
        case 0x2781: // ➁  [DINGBAT CIRCLED SANS-SERIF DIGIT TWO]
        case 0x278B: // ➋  [DINGBAT NEGATIVE CIRCLED SANS-SERIF DIGIT TWO]
        case 0xFF12: // ２  [FULLWIDTH DIGIT TWO]
            return L"2";
        case 0x2489: // ⒉  [DIGIT TWO FULL STOP]
            return L"2.";
        case 0x2475: // ⑵  [PARENTHESIZED DIGIT TWO]
            return L"(2)";
        case 0x00B3: // ³  [SUPERSCRIPT THREE]
        case 0x2083: // ₃  [SUBSCRIPT THREE]
        case 0x2462: // ③  [CIRCLED DIGIT THREE]
        case 0x24F7: // ⓷  [DOUBLE CIRCLED DIGIT THREE]
        case 0x2778: // ❸  [DINGBAT NEGATIVE CIRCLED DIGIT THREE]
        case 0x2782: // ➂  [DINGBAT CIRCLED SANS-SERIF DIGIT THREE]
        case 0x278C: // ➌  [DINGBAT NEGATIVE CIRCLED SANS-SERIF DIGIT THREE]
        case 0xFF13: // ３  [FULLWIDTH DIGIT THREE]
            return L"3";
        case 0x248A: // ⒊  [DIGIT THREE FULL STOP]
            return L"3.";
        case 0x2476: // ⑶  [PARENTHESIZED DIGIT THREE]
            return L"(3)";
        case 0x2074: // ⁴  [SUPERSCRIPT FOUR]
        case 0x2084: // ₄  [SUBSCRIPT FOUR]
        case 0x2463: // ④  [CIRCLED DIGIT FOUR]
        case 0x24F8: // ⓸  [DOUBLE CIRCLED DIGIT FOUR]
        case 0x2779: // ❹  [DINGBAT NEGATIVE CIRCLED DIGIT FOUR]
        case 0x2783: // ➃  [DINGBAT CIRCLED SANS-SERIF DIGIT FOUR]
        case 0x278D: // ➍  [DINGBAT NEGATIVE CIRCLED SANS-SERIF DIGIT FOUR]
        case 0xFF14: // ４  [FULLWIDTH DIGIT FOUR]
            return L"4";
        case 0x248B: // ⒋  [DIGIT FOUR FULL STOP]
            return L"4.";
        case 0x2477: // ⑷  [PARENTHESIZED DIGIT FOUR]
            return L"(4)";
        case 0x2075: // ⁵  [SUPERSCRIPT FIVE]
        case 0x2085: // ₅  [SUBSCRIPT FIVE]
        case 0x2464: // ⑤  [CIRCLED DIGIT FIVE]
        case 0x24F9: // ⓹  [DOUBLE CIRCLED DIGIT FIVE]
        case 0x277A: // ❺  [DINGBAT NEGATIVE CIRCLED DIGIT FIVE]
        case 0x2784: // ➄  [DINGBAT CIRCLED SANS-SERIF DIGIT FIVE]
        case 0x278E: // ➎  [DINGBAT NEGATIVE CIRCLED SANS-SERIF DIGIT FIVE]
        case 0xFF15: // ５  [FULLWIDTH DIGIT FIVE]
            return L"5";
        case 0x248C: // ⒌  [DIGIT FIVE FULL STOP]
            return L"5.";
        case 0x2478: // ⑸  [PARENTHESIZED DIGIT FIVE]
            return L"(5)";
        case 0x2076: // ⁶  [SUPERSCRIPT SIX]
        case 0x2086: // ₆  [SUBSCRIPT SIX]
        case 0x2465: // ⑥  [CIRCLED DIGIT SIX]
        case 0x24FA: // ⓺  [DOUBLE CIRCLED DIGIT SIX]
        case 0x277B: // ❻  [DINGBAT NEGATIVE CIRCLED DIGIT SIX]
        case 0x2785: // ➅  [DINGBAT CIRCLED SANS-SERIF DIGIT SIX]
        case 0x278F: // ➏  [DINGBAT NEGATIVE CIRCLED SANS-SERIF DIGIT SIX]
        case 0xFF16: // ６  [FULLWIDTH DIGIT SIX]
            return L"6";
        case 0x248D: // ⒍  [DIGIT SIX FULL STOP]
            return L"6.";
        case 0x2479: // ⑹  [PARENTHESIZED DIGIT SIX]
            return L"(6)";
        case 0x2077: // ⁷  [SUPERSCRIPT SEVEN]
        case 0x2087: // ₇  [SUBSCRIPT SEVEN]
        case 0x2466: // ⑦  [CIRCLED DIGIT SEVEN]
        case 0x24FB: // ⓻  [DOUBLE CIRCLED DIGIT SEVEN]
        case 0x277C: // ❼  [DINGBAT NEGATIVE CIRCLED DIGIT SEVEN]
        case 0x2786: // ➆  [DINGBAT CIRCLED SANS-SERIF DIGIT SEVEN]
        case 0x2790: // ➐  [DINGBAT NEGATIVE CIRCLED SANS-SERIF DIGIT SEVEN]
        case 0xFF17: // ７  [FULLWIDTH DIGIT SEVEN]
            return L"7";
        case 0x248E: // ⒎  [DIGIT SEVEN FULL STOP]
            return L"7.";
        case 0x247A: // ⑺  [PARENTHESIZED DIGIT SEVEN]
            return L"(7)";
        case 0x2078: // ⁸  [SUPERSCRIPT EIGHT]
        case 0x2088: // ₈  [SUBSCRIPT EIGHT]
        case 0x2467: // ⑧  [CIRCLED DIGIT EIGHT]
        case 0x24FC: // ⓼  [DOUBLE CIRCLED DIGIT EIGHT]
        case 0x277D: // ❽  [DINGBAT NEGATIVE CIRCLED DIGIT EIGHT]
        case 0x2787: // ➇  [DINGBAT CIRCLED SANS-SERIF DIGIT EIGHT]
        case 0x2791: // ➑  [DINGBAT NEGATIVE CIRCLED SANS-SERIF DIGIT EIGHT]
        case 0xFF18: // ８  [FULLWIDTH DIGIT EIGHT]
            return L"8";
        case 0x248F: // ⒏  [DIGIT EIGHT FULL STOP]
            return L"8.";
        case 0x247B: // ⑻  [PARENTHESIZED DIGIT EIGHT]
            return L"(8)";
        case 0x2079: // ⁹  [SUPERSCRIPT NINE]
        case 0x2089: // ₉  [SUBSCRIPT NINE]
        case 0x2468: // ⑨  [CIRCLED DIGIT NINE]
        case 0x24FD: // ⓽  [DOUBLE CIRCLED DIGIT NINE]
        case 0x277E: // ❾  [DINGBAT NEGATIVE CIRCLED DIGIT NINE]
        case 0x2788: // ➈  [DINGBAT CIRCLED SANS-SERIF DIGIT NINE]
        case 0x2792: // ➒  [DINGBAT NEGATIVE CIRCLED SANS-SERIF DIGIT NINE]
        case 0xFF19: // ９  [FULLWIDTH DIGIT NINE]
            return L"9";
        case 0x2490: // ⒐  [DIGIT NINE FULL STOP]
            return L"9.";
        case 0x247C: // ⑼  [PARENTHESIZED DIGIT NINE]
            return L"(9)";
        case 0x2469: // ⑩  [CIRCLED NUMBER TEN]
        case 0x24FE: // ⓾  [DOUBLE CIRCLED NUMBER TEN]
        case 0x277F: // ❿  [DINGBAT NEGATIVE CIRCLED NUMBER TEN]
        case 0x2789: // ➉  [DINGBAT CIRCLED SANS-SERIF NUMBER TEN]
        case 0x2793: // ➓  [DINGBAT NEGATIVE CIRCLED SANS-SERIF NUMBER TEN]
            return L"10";
        case 0x2491: // ⒑  [NUMBER TEN FULL STOP]
            return L"10.";
        case 0x247D: // ⑽  [PARENTHESIZED NUMBER TEN]
            return L"(10)";
        case 0x246A: // ⑪  [CIRCLED NUMBER ELEVEN]
        case 0x24EB: // ⓫  [NEGATIVE CIRCLED NUMBER ELEVEN]
            return L"11";
        case 0x2492: // ⒒  [NUMBER ELEVEN FULL STOP]
            return L"11.";
        case 0x247E: // ⑾  [PARENTHESIZED NUMBER ELEVEN]
            return L"(11)";
        case 0x246B: // ⑫  [CIRCLED NUMBER TWELVE]
        case 0x24EC: // ⓬  [NEGATIVE CIRCLED NUMBER TWELVE]
            return L"12";
        case 0x2493: // ⒓  [NUMBER TWELVE FULL STOP]
            return L"12.";
        case 0x247F: // ⑿  [PARENTHESIZED NUMBER TWELVE]
            return L"(12)";
        case 0x246C: // ⑬  [CIRCLED NUMBER THIRTEEN]
        case 0x24ED: // ⓭  [NEGATIVE CIRCLED NUMBER THIRTEEN]
            return L"13";
        case 0x2494: // ⒔  [NUMBER THIRTEEN FULL STOP]
            return L"13.";
        case 0x2480: // ⒀  [PARENTHESIZED NUMBER THIRTEEN]
            return L"(13)";
        case 0x246D: // ⑭  [CIRCLED NUMBER FOURTEEN]
        case 0x24EE: // ⓮  [NEGATIVE CIRCLED NUMBER FOURTEEN]
            return L"14";
        case 0x2495: // ⒕  [NUMBER FOURTEEN FULL STOP]
            return L"14.";
        case 0x2481: // ⒁  [PARENTHESIZED NUMBER FOURTEEN]
            return L"(14)";
        case 0x246E: // ⑮  [CIRCLED NUMBER FIFTEEN]
        case 0x24EF: // ⓯  [NEGATIVE CIRCLED NUMBER FIFTEEN]
            return L"15";
        case 0x2496: // ⒖  [NUMBER FIFTEEN FULL STOP]
            return L"15.";
        case 0x2482: // ⒂  [PARENTHESIZED NUMBER FIFTEEN]
            return L"(15)";
        case 0x246F: // ⑯  [CIRCLED NUMBER SIXTEEN]
        case 0x24F0: // ⓰  [NEGATIVE CIRCLED NUMBER SIXTEEN]
            return L"16";
        case 0x2497: // ⒗  [NUMBER SIXTEEN FULL STOP]
            return L"16.";
        case 0x2483: // ⒃  [PARENTHESIZED NUMBER SIXTEEN]
            return L"(16)";
        case 0x2470: // ⑰  [CIRCLED NUMBER SEVENTEEN]
        case 0x24F1: // ⓱  [NEGATIVE CIRCLED NUMBER SEVENTEEN]
        case 0x16EE: // ᛮ  [RUNIC ARLAUG SYMBOL]
            return L"17";
        case 0x2498: // ⒘  [NUMBER SEVENTEEN FULL STOP]
            return L"17.";
        case 0x2484: // ⒄  [PARENTHESIZED NUMBER SEVENTEEN]
            return L"(17)";
        case 0x2471: // ⑱  [CIRCLED NUMBER EIGHTEEN]
        case 0x24F2: // ⓲  [NEGATIVE CIRCLED NUMBER EIGHTEEN]
        case 0x16EF: // ᛯ  [RUNIC TVIMADUR SYMBOL]
            return L"18";
        case 0x2499: // ⒙  [NUMBER EIGHTEEN FULL STOP]
            return L"18.";
        case 0x2485: // ⒅  [PARENTHESIZED NUMBER EIGHTEEN]
            return L"(18)";
        case 0x2472: // ⑲  [CIRCLED NUMBER NINETEEN]
        case 0x24F3: // ⓳  [NEGATIVE CIRCLED NUMBER NINETEEN]
        case 0x16F0: // ᛰ  [RUNIC BELGTHOR SYMBOL]
            return L"19";
        case 0x249A: // ⒚  [NUMBER NINETEEN FULL STOP]
            return L"19.";
        case 0x2486: // ⒆  [PARENTHESIZED NUMBER NINETEEN]
            return L"(19)";
        case 0x2473: // ⑳  [CIRCLED NUMBER TWENTY]
        case 0x24F4: // ⓴  [NEGATIVE CIRCLED NUMBER TWENTY]
            return L"20";
        case 0x249B: // ⒛  [NUMBER TWENTY FULL STOP]
            return L"20.";
        case 0x2487: // ⒇  [PARENTHESIZED NUMBER TWENTY]
            return L"(20)";
        case 0x00AB: // «  [LEFT-POINTING DOUBLE ANGLE QUOTATION MARK]
        case 0x00BB: // »  [RIGHT-POINTING DOUBLE ANGLE QUOTATION MARK]
        case 0x201C: // “  [LEFT DOUBLE QUOTATION MARK]
        case 0x201D: // ”  [RIGHT DOUBLE QUOTATION MARK]
        case 0x201E: // „  [DOUBLE LOW-9 QUOTATION MARK]
        case 0x2033: // ″  [DOUBLE PRIME]
        case 0x2036: // ‶  [REVERSED DOUBLE PRIME]
        case 0x275D: // ❝  [HEAVY DOUBLE TURNED COMMA QUOTATION MARK ORNAMENT]
        case 0x275E: // ❞  [HEAVY DOUBLE COMMA QUOTATION MARK ORNAMENT]
        case 0x276E: // ❮  [HEAVY LEFT-POINTING ANGLE QUOTATION MARK ORNAMENT]
        case 0x276F: // ❯  [HEAVY RIGHT-POINTING ANGLE QUOTATION MARK ORNAMENT]
        case 0xFF02: // ＂  [FULLWIDTH QUOTATION MARK]
            return L"\"";
        case 0x2018: // ‘  [LEFT SINGLE QUOTATION MARK]
        case 0x2019: // ’  [RIGHT SINGLE QUOTATION MARK]
        case 0x201A: // ‚  [SINGLE LOW-9 QUOTATION MARK]
        case 0x201B: // ‛  [SINGLE HIGH-REVERSED-9 QUOTATION MARK]
        case 0x2032: // ′  [PRIME]
        case 0x2035: // ‵  [REVERSED PRIME]
        case 0x2039: // ‹  [SINGLE LEFT-POINTING ANGLE QUOTATION MARK]
        case 0x203A: // ›  [SINGLE RIGHT-POINTING ANGLE QUOTATION MARK]
        case 0x275B: // ❛  [HEAVY SINGLE TURNED COMMA QUOTATION MARK ORNAMENT]
        case 0x275C: // ❜  [HEAVY SINGLE COMMA QUOTATION MARK ORNAMENT]
        case 0xFF07: // ＇  [FULLWIDTH APOSTROPHE]
            return L"\'";
        case 0x2010: // ‐  [HYPHEN]
        case 0x2011: // ‑  [NON-BREAKING HYPHEN]
        case 0x2012: // ‒  [FIGURE DASH]
        case 0x2013: // –  [EN DASH]
        case 0x2014: // —  [EM DASH]
        case 0x207B: // ⁻  [SUPERSCRIPT MINUS]
        case 0x208B: // ₋  [SUBSCRIPT MINUS]
        case 0xFF0D: // －  [FULLWIDTH HYPHEN-MINUS]
            return L"-";
        case 0x2045: // ⁅  [LEFT SQUARE BRACKET WITH QUILL]
        case 0x2772: // ❲  [LIGHT LEFT TORTOISE SHELL BRACKET ORNAMENT]
        case 0xFF3B: // ［  [FULLWIDTH LEFT SQUARE BRACKET]
            return L"[";
        case 0x2046: // ⁆  [RIGHT SQUARE BRACKET WITH QUILL]
        case 0x2773: // ❳  [LIGHT RIGHT TORTOISE SHELL BRACKET ORNAMENT]
        case 0xFF3D: // ］  [FULLWIDTH RIGHT SQUARE BRACKET]
            return L"]";
        case 0x207D: // ⁽  [SUPERSCRIPT LEFT PARENTHESIS]
        case 0x208D: // ₍  [SUBSCRIPT LEFT PARENTHESIS]
        case 0x2768: // ❨  [MEDIUM LEFT PARENTHESIS ORNAMENT]
        case 0x276A: // ❪  [MEDIUM FLATTENED LEFT PARENTHESIS ORNAMENT]
        case 0xFF08: // （  [FULLWIDTH LEFT PARENTHESIS]
            return L"(";
        case 0x2E28: // ⸨  [LEFT DOUBLE PARENTHESIS]
            return L"((";
        case 0x207E: // ⁾  [SUPERSCRIPT RIGHT PARENTHESIS]
        case 0x208E: // ₎  [SUBSCRIPT RIGHT PARENTHESIS]
        case 0x2769: // ❩  [MEDIUM RIGHT PARENTHESIS ORNAMENT]
        case 0x276B: // ❫  [MEDIUM FLATTENED RIGHT PARENTHESIS ORNAMENT]
        case 0xFF09: // ）  [FULLWIDTH RIGHT PARENTHESIS]
            return L")";
        case 0x2E29: // ⸩  [RIGHT DOUBLE PARENTHESIS]
            return L"))";
        case 0x276C: // ❬  [MEDIUM LEFT-POINTING ANGLE BRACKET ORNAMENT]
        case 0x2770: // ❰  [HEAVY LEFT-POINTING ANGLE BRACKET ORNAMENT]
        case 0xFF1C: // ＜  [FULLWIDTH LESS-THAN SIGN]
            return L"<";
        case 0x276D: // ❭  [MEDIUM RIGHT-POINTING ANGLE BRACKET ORNAMENT]
        case 0x2771: // ❱  [HEAVY RIGHT-POINTING ANGLE BRACKET ORNAMENT]
        case 0xFF1E: // ＞  [FULLWIDTH GREATER-THAN SIGN]
            return L">";
        case 0x2774: // ❴  [MEDIUM LEFT CURLY BRACKET ORNAMENT]
        case 0xFF5B: // ｛  [FULLWIDTH LEFT CURLY BRACKET]
            return L"{";
        case 0x2775: // ❵  [MEDIUM RIGHT CURLY BRACKET ORNAMENT]
        case 0xFF5D: // ｝  [FULLWIDTH RIGHT CURLY BRACKET]
            return L"}";
        case 0x207A: // ⁺  [SUPERSCRIPT PLUS SIGN]
        case 0x208A: // ₊  [SUBSCRIPT PLUS SIGN]
        case 0xFF0B: // ＋  [FULLWIDTH PLUS SIGN]
        case 0x2020: // †  [DAGGER]
        case 0x16ED: // ᛭  [RUNIC CROSS PUNCTUATION]
            return L"+";
        case 0x207C: // ⁼  [SUPERSCRIPT EQUALS SIGN]
        case 0x208C: // ₌  [SUBSCRIPT EQUALS SIGN]
        case 0xFF1D: // ＝  [FULLWIDTH EQUALS SIGN]
            return L"=";
        case 0xFF01: // ！  [FULLWIDTH EXCLAMATION MARK]
            return L"!";
        case 0x203C: // ‼  [DOUBLE EXCLAMATION MARK]
            return L"!!";
        case 0x2049: // ⁉  [EXCLAMATION QUESTION MARK]
            return L"!?";
        case 0xFF03: // ＃  [FULLWIDTH NUMBER SIGN]
            return L"#";
        case 0xFF04: // ＄  [FULLWIDTH DOLLAR SIGN]
            return L"$";
        case 0x2052: // ⁒  [COMMERCIAL MINUS SIGN]
        case 0xFF05: // ％  [FULLWIDTH PERCENT SIGN]
            return L"%";
        case 0xFF06: // ＆  [FULLWIDTH AMPERSAND]
            return L"&";
        case 0x204E: // ⁎  [LOW ASTERISK]
        case 0xFF0A: // ＊  [FULLWIDTH ASTERISK]
            return L"*";
        case 0xFF0C: // ，  [FULLWIDTH COMMA]
            return L",";
        case 0xFF0E: // ．  [FULLWIDTH FULL STOP]
        case 0x16EB: // ᛫  [RUNIC SINGLE PUNCTUATION]
            return L".";
        case 0x2044: // ⁄  [FRACTION SLASH]
        case 0xFF0F: // ／  [FULLWIDTH SOLIDUS]
            return L"/";
        case 0xFF1A: // ：  [FULLWIDTH COLON]
        case 0x16EC: // ᛬  [RUNIC MULTIPLE PUNCTUATION]
            return L":";
        case 0x204F: // ⁏  [REVERSED SEMICOLON]
        case 0xFF1B: // ；  [FULLWIDTH SEMICOLON]
            return L";";
        case 0xFF1F: // ？  [FULLWIDTH QUESTION MARK]
            return L"?";
        case 0x2047: // ⁇  [DOUBLE QUESTION MARK]
            return L"??";
        case 0x2048: // ⁈  [QUESTION EXCLAMATION MARK]
            return L"?!";
        case 0xFF20: // ＠  [FULLWIDTH COMMERCIAL AT]
            return L"@";
        case 0xFF3C: // ＼  [FULLWIDTH REVERSE SOLIDUS]
            return L"\\";
        case 0x2038: // ‸  [CARET]
        case 0xFF3E: // ＾  [FULLWIDTH CIRCUMFLEX ACCENT]
            return L"^";
        case 0xFF3F: // ＿  [FULLWIDTH LOW LINE]
            return L"_";
        case 0x2053: // ⁓  [SWUNG DASH]
        case 0xFF5E: // ～  [FULLWIDTH TILDE]
            return L"~";
        case 0x039E: // Ξ  [GREEK CAPITAL LETTER XI]
        case 0x046E: // Ѯ  [CYRILLIC CAPITAL LETTER KSI]
        case 0x2C9C: // Ⲝ  [COPTIC CAPITAL LETTER KSI]
            return L"KS";
        case 0x03BE: // ξ  [GREEK SMALL LETTER XI]
        case 0x046F: // ѯ  [CYRILLIC SMALL LETTER KSI]
        case 0x2C9D: // ⲝ  [COPTIC SMALL LETTER KSI]
            return L"ks";
        case 0x03A8: // Ψ  [GREEK CAPITAL LETTER PSI]
        case 0x1D2A: // ᴪ  [GREEK LETTER SMALL CAPITAL PSI]
        case 0x2CAE: // Ⲯ  [COPTIC CAPITAL LETTER PSI]
        case 0x0470: // Ѱ  [CYRILLIC CAPITAL LETTER PSI]
            return L"PS";
        case 0x03C8: // ψ  [GREEK SMALL LETTER PSI]
        case 0x2CAF: // ⲯ  [COPTIC SMALL LETTER PSI]
        case 0x0471: // ѱ  [CYRILLIC SMALL LETTER PSI]
            return L"ps";
        case 0x0401: // Ё  [CYRILLIC CAPITAL LETTER IO]
        case 0x046C: // Ѭ  [CYRILLIC CAPITAL LETTER IOTIFIED BIG YUS]
        case 0x2C26: // Ⱖ  [GLAGOLITIC CAPITAL LETTER YO]
        case 0x2C29: // Ⱙ  [GLAGOLITIC CAPITAL LETTER IOTATED BIG YUS]
            return L"YO";
        case 0x0451: // ё  [CYRILLIC SMALL LETTER IO]
        case 0x046D: // ѭ  [CYRILLIC SMALL LETTER IOTIFIED BIG YUS]
        case 0x2C56: // ⱖ  [GLAGOLITIC SMALL LETTER YO]
        case 0x2C59: // ⱙ  [GLAGOLITIC SMALL LETTER IOTATED BIG YUS]
            return L"yo";
        case 0x0404: // Є  [CYRILLIC CAPITAL LETTER UKRAINIAN IE]
        case 0x0464: // Ѥ  [CYRILLIC CAPITAL LETTER IOTIFIED E]
        case 0xA656: // Ꙗ  [CYRILLIC CAPITAL LETTER IOTIFIED A]
        case 0x0462: // Ѣ  [CYRILLIC CAPITAL LETTER YAT]
        case 0xA652: // Ꙓ  [CYRILLIC CAPITAL LETTER IOTIFIED YAT]
        case 0x2C21: // Ⱑ  [GLAGOLITIC CAPITAL LETTER YATI]
            return L"YE";
        case 0x0454: // є  [CYRILLIC SMALL LETTER UKRAINIAN IE]
        case 0x0465: // ѥ  [CYRILLIC SMALL LETTER IOTIFIED E]
        case 0xA657: // ꙗ  [CYRILLIC SMALL LETTER IOTIFIED A]
        case 0x0463: // ѣ  [CYRILLIC SMALL LETTER YAT]
        case 0x1C87: // ᲇ  [CYRILLIC SMALL LETTER TALL YAT]
        case 0xA653: // ꙓ  [CYRILLIC SMALL LETTER IOTIFIED YAT]
        case 0x2C51: // ⱑ  [GLAGOLITIC SMALL LETTER YATI]
            return L"ye";
        case 0x0468: // Ѩ  [CYRILLIC CAPITAL LETTER IOTIFIED LITTLE YUS]
        case 0xA65C: // Ꙝ  [CYRILLIC CAPITAL LETTER IOTIFIED CLOSED LITTLE YUS]
        case 0x2C27: // Ⱗ  [GLAGOLITIC CAPITAL LETTER IOTATED SMALL YUS]
            return L"YEN";
        case 0x0469: // ѩ  [CYRILLIC SMALL LETTER IOTIFIED LITTLE YUS]
        case 0xA65D: // ꙝ  [CYRILLIC SMALL LETTER IOTIFIED CLOSED LITTLE YUS]
        case 0x2C57: // ⱗ  [GLAGOLITIC SMALL LETTER IOTATED SMALL YUS]
            return L"yen";
        case 0x0407: // Ї  [CYRILLIC CAPITAL LETTER YI]
            return L"YI";
        case 0x0457: // ї  [CYRILLIC SMALL LETTER YI]
            return L"yi";
        case 0x0416: // Ж  [CYRILLIC CAPITAL LETTER ZHE]
        case 0x2C06: // Ⰶ  [GLAGOLITIC CAPITAL LETTER ZHIVETE]
            return L"ZH";
        case 0x0436: // ж  [CYRILLIC SMALL LETTER ZHE]
        case 0x2C36: // ⰶ  [GLAGOLITIC SMALL LETTER ZHIVETE]
            return L"zh";
        case 0x03A7: // Χ  [GREEK CAPITAL LETTER CHI]
        case 0x2CAC: // Ⲭ  [COPTIC CAPITAL LETTER KHI]
        case 0x0425: // Х  [CYRILLIC CAPITAL LETTER HA]
        case 0x2C18: // Ⱈ  [GLAGOLITIC CAPITAL LETTER HERU]
        case 0x2C22: // Ⱒ  [GLAGOLITIC CAPITAL LETTER SPIDERY HA]
            return L"KH";
        case 0x03C7: // χ  [GREEK SMALL LETTER CHI]
        case 0x1D61: // ᵡ  [MODIFIER LETTER SMALL CHI]
        case 0x1D6A: // ᵪ  [GREEK SUBSCRIPT SMALL LETTER CHI]
        case 0x2CAD: // ⲭ  [COPTIC SMALL LETTER KHI]
        case 0x0445: // х  [CYRILLIC SMALL LETTER HA]
        case 0x2C48: // ⱈ  [GLAGOLITIC SMALL LETTER HERU]
        case 0x2C52: // ⱒ  [GLAGOLITIC SMALL LETTER SPIDERY HA]
            return L"kh";
        case 0x0426: // Ц  [CYRILLIC CAPITAL LETTER TSE]
        case 0x040B: // Ћ  [CYRILLIC CAPITAL LETTER TSHE]
        case 0x2C1C: // Ⱌ  [GLAGOLITIC CAPITAL LETTER TSI]
            return L"TS";
        case 0x0427: // Ч  [CYRILLIC CAPITAL LETTER CHE]
        case 0x2C1D: // Ⱍ  [GLAGOLITIC CAPITAL LETTER CHRIVI]
        case 0x2C2F: // Ⱟ  [GLAGOLITIC CAPITAL LETTER CAUDATE CHRIVI]
            return L"CH";
        case 0x0447: // ч  [CYRILLIC SMALL LETTER CHE]
        case 0x2C4D: // ⱍ  [GLAGOLITIC SMALL LETTER CHRIVI]
        case 0x2C5F: // ⱟ  [GLAGOLITIC SMALL LETTER CAUDATE CHRIVI]
            return L"ch";
        case 0x0428: // Ш  [CYRILLIC CAPITAL LETTER SHA]
        case 0x2C1E: // Ⱎ  [GLAGOLITIC CAPITAL LETTER SHA]
        case 0x16F2: // ᛲ  [RUNIC LETTER SH]
            return L"SH";
        case 0x0448: // ш  [CYRILLIC SMALL LETTER SHA]
        case 0x2C4E: // ⱎ  [GLAGOLITIC SMALL LETTER SHA]
            return L"sh";
        case 0x0429: // Щ  [CYRILLIC CAPITAL LETTER SHCHA]
            return L"SHCH";
        case 0x0449: // щ  [CYRILLIC SMALL LETTER SHCHA]
            return L"shch";
        case 0x042E: // Ю  [CYRILLIC CAPITAL LETTER YU]
        case 0x2C23: // Ⱓ  [GLAGOLITIC CAPITAL LETTER YU]
            return L"YU";
        case 0x044E: // ю  [CYRILLIC SMALL LETTER YU]
        case 0x2C53: // ⱓ  [GLAGOLITIC SMALL LETTER YU]
            return L"yu";
        case 0x042F: // Я  [CYRILLIC CAPITAL LETTER YA]
            return L"YA";
        case 0x044F: // я  [CYRILLIC SMALL LETTER YA]
            return L"ya";
        case 0x2C1B: // Ⱋ  [GLAGOLITIC CAPITAL LETTER SHTA]
            return L"SHT";
        case 0x2C4B: // ⱋ  [GLAGOLITIC SMALL LETTER SHTA]
            return L"sht";
        case 0x042A: // Ъ  [CYRILLIC CAPITAL LETTER HARD SIGN]
        case 0x044A: // ъ  [CYRILLIC SMALL LETTER HARD SIGN]
        case 0x1C86: // ᲆ  [CYRILLIC SMALL LETTER TALL HARD SIGN]
        case 0x042C: // Ь  [CYRILLIC CAPITAL LETTER SOFT SIGN]
        case 0x044C: // ь  [CYRILLIC SMALL LETTER SOFT SIGN]
        case 0x2C20: // Ⱐ  [GLAGOLITIC CAPITAL LETTER YERI]
        case 0x2C50: // ⱐ  [GLAGOLITIC SMALL LETTER YERI]
        case 0x2C2C: // Ⱜ  [GLAGOLITIC CAPITAL LETTER SHTAPIC]
        case 0x2C5C: // ⱜ  [GLAGOLITIC SMALL LETTER SHTAPIC]
            return L"";
        default:
            return Normalize(character);
    }
}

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
std::wstring ASCII::Convert(std::wstring_view text, ConversionOptions options, bool preserveCyrillic,
        bool trimReplacement) {
    std::wstring combined;
    std::wstring buffer;
    std::wstring recent;
    combined.reserve(text.size());
    for (std::size_t index = 0; index < text.size(); index++) {
        wchar_t character = text[index];
        if (character >= 0xD800
                && character <= 0xDBFF
                && (index + 1 == text.size() || text[index + 1] < 0xDC00 || text[index + 1] > 0xDFFF)) {
            character = 0xFFFD;
        } else if (character >= 0xDC00
                && character <= 0xDFFF
                && (index == 0 || text[index - 1] < 0xD800 || text[index - 1] > 0xDBFF)) {
            character = 0xFFFD;
        }
        recent = Convert(character, preserveCyrillic);
        if (buffer.size() > 1 && !recent.empty() && recent[0] >= L'a' && recent[0] <= L'z') {
            LowerTail(buffer);
        }
        combined += buffer;
        buffer = recent;
    }
    if (buffer.size() > 1 && !recent.empty() && recent[0] >= L'a' && recent[0] <= L'z') {
        LowerTail(buffer);
    }
    combined += buffer;
    std::wstring result;
    result.reserve(combined.size());
    wchar_t replacement = options == ConversionOptions::Alphanumeric ? L'_' : L' ';
    for (wchar_t character : combined) {
        bool replace = false;
        if (options == ConversionOptions::SafePath) {
            replace = IsInvalidPathCharacter(character);
        } else if (options == ConversionOptions::SafeFileName) {
            replace = IsInvalidFileNameCharacter(character);
        } else if (options == ConversionOptions::Alphanumeric) {
            replace = !(character >= L'0' && character <= L'9'
                || character >= L'A' && character <= L'Z'
                || character >= L'a' && character <= L'z');
        }
        if (!replace) {
            result += character;
        } else if (!result.empty() && result.back() != replacement) {
            result += replacement;
        }
    }
    if (trimReplacement && !result.empty() && result.back() == replacement) {
        result.pop_back();
    }
    if (trimReplacement && !result.empty() && result.front() == replacement) {
        result.erase(result.begin());
    }
    return result;
}
