#include "lz77.h"
#include <algorithm>

std::vector<LZ77Token> LZ77::compress(const std::vector<uint8_t>& data) {
    std::vector<LZ77Token> tokens;
    int size = static_cast<int>(data.size());
    int cursor = 0;

    while (cursor < size) {
        int matchLen = 0;
        int matchDist = 0;
        int searchStart = std::max(0, cursor - WINDOW_SIZE);

        for (int i = searchStart; i < cursor; ++i) {
            int len = 0;
            while (len < LOOKAHEAD_SIZE && (cursor + len) < size && data[i + len] == data[cursor + len]) {
                len++;
            }
            if (len > matchLen) {
                matchLen = len;
                matchDist = cursor - i;
            }
        }

        LZ77Token token;
        token.distance = static_cast<uint16_t>(matchDist);
        token.length = static_cast<uint8_t>(matchLen);
        cursor += matchLen;

        if (cursor < size) {
            token.nextByte = data[cursor];
            cursor++;
        } else {
            token.nextByte = 0;
        }
        tokens.push_back(token);
    }
    return tokens;
}

std::vector<uint8_t> LZ77::decompress(const std::vector<LZ77Token>& tokens) {
    std::vector<uint8_t> data;
    for (const auto& token : tokens) {
        if (token.distance > 0) {
            int startIdx = static_cast<int>(data.size()) - token.distance;
            for (int i = 0; i < token.length; ++i) {
                data.push_back(data[startIdx + i]);
            }
        }
        if (token.distance > 0 || token.length > 0 || token.nextByte != 0) {
            data.push_back(token.nextByte);
        }
    }
    return data;
}