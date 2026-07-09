#ifndef LZ77_H
#define lz77_H

#include <vector>
#include <cstdint>

struct LZ77Token {
    uint16_t distance;
    uint8_t length;
    uint8_t nextByte;
};

class LZ77 {
public:
    static const int WINDOW_SIZE = 4096;
    static const int LOOKAHEAD_SIZE = 258;
    std::vector<LZ77Token> compress(const std::vector<uint8_t>& data);
    std::vector<uint8_t> decompress(const std::vector<LZ77Token>& tokens);
};

#endif