#ifndef BITSTREAM_H
#define BITSTREAM_H

#include <fstream>
#include <cstdint>

class BitWriter {
private:
    std::ofstream& out;
    uint8_t buffer;
    int bitCount;
public:
    explicit BitWriter(std::ofstream& output);
    ~BitWriter();
    void writeBit(bool bit);
    void writeBits(uint32_t value, int count);
    void flush();
};

class BitReader {
private:
    std::ifstream& in;
    uint8_t buffer;
    int bitCount;
public:
    explicit BitReader(std::ifstream& input);
    bool readBit(bool& bit);
};

#endif