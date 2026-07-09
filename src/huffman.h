#ifndef HUFFMAN_H
#define HUFFMAN_H

#include <vector>
#include <string>
#include <unordered_map>
#include <queue>
#include <cstdint>

struct HuffmanNode {
    uint8_t data;
    uint64_t frequency;
    HuffmanNode *left, *right;
    HuffmanNode(uint8_t d, uint64_t f);
    ~HuffmanNode();
};

struct Compare {
    bool operator()(HuffmanNode* l, HuffmanNode* r);
};

struct CompressionStats {
    uint64_t originalSize = 0;
    uint64_t compressedSize = 0;
    double duration = 0.0;
};

class Huffman {
private:
    std::unordered_map<uint8_t, std::vector<bool>> codes;
    HuffmanNode* root;
    void buildCodes(HuffmanNode* node, std::vector<bool> current);
public:
    Huffman();
    ~Huffman();
    void buildTree(const std::vector<uint64_t>& frequencies);
    bool compress(const std::string& inputPath, const std::string& outputPath, CompressionStats& stats);
    std::vector<uint8_t> decompressToBuffer(const std::string& inputPath, CompressionStats& stats);
    bool decompress(const std::string& inputPath, const std::string& outputPath, CompressionStats& stats);
};

#endif