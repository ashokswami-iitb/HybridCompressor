#include "bitstream.h"

BitWriter::BitWriter(std::ofstream& output) : out(output), buffer(0), bitCount(0) {}
BitWriter::~BitWriter() { flush(); }

void BitWriter::writeBit(bool bit) {
    buffer = (buffer << 1) | (bit ? 1 : 0);
    bitCount++;
    if (bitCount == 8) {
        out.put(static_cast<char>(buffer));
        buffer = 0;
        bitCount = 0;
    }
}

void BitWriter::writeBits(uint32_t value, int count) {
    for (int i = count - 1; i >= 0; --i) {
        writeBit((value >> i) & 1);
    }
}

void BitWriter::flush() {
    if (bitCount > 0) {
        buffer <<= (8 - bitCount);
        out.put(static_cast<char>(buffer));
        buffer = 0;
        bitCount = 0;
    }
}

BitReader::BitReader(std::ifstream& input) : in(input), buffer(0), bitCount(0) {}

bool BitReader::readBit(bool& bit) {
    if (bitCount == 0) {
        char ch;
        if (!in.get(ch)) return false;
        buffer = static_cast<uint8_t>(ch);
        bitCount = 8;
    }
    bit = (buffer >> (bitCount - 1)) & 1;
    bitCount--;
    return true;
}