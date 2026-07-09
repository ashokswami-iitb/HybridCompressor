#include "kmp.h"

std::vector<int> KMP::computeLPS(const std::string& pattern) {
    int m = pattern.length();
    std::vector<int> lps(m, 0);
    int len = 0, i = 1;
    while (i < m) {
        if (pattern[i] == pattern[len]) {
            lps[i++] = ++len;
        } else {
            if (len != 0) len = lps[len - 1];
            else lps[i++] = 0;
        }
    }
    return lps;
}

std::vector<size_t> KMP::search(const std::vector<uint8_t>& data, const std::string& pattern) {
    std::vector<size_t> matches;
    if (pattern.empty() || data.empty()) return matches;
    auto lps = computeLPS(pattern);
    size_t n = data.size(), m = pattern.length(), i = 0, j = 0;

    while (i < n) {
        if (static_cast<char>(data[i]) == pattern[j]) { i++; j++; }
        if (j == m) {
            matches.push_back(i - j);
            j = lps[j - 1];
        } else if (i < n && static_cast<char>(data[i]) != pattern[j]) {
            if (j != 0) j = lps[j - 1];
            else i++;
        }
    }
    return matches;
}