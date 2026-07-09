#include "huffman.h"
#include "lz77.h"
#include "bitstream.h"
#include <iostream>
#include <chrono>

HuffmanNode::HuffmanNode(uint8_t d, uint64_t f) : data(d), frequency(f), left(nullptr), right(nullptr) {}
HuffmanNode::~HuffmanNode() { delete left; delete right; }

bool Compare::operator()(HuffmanNode* l, HuffmanNode* r) { return l->frequency > r->frequency; }

Huffman::Huffman() : root(nullptr) {}
Huffman::~Huffman() { delete root; }

void Huffman::buildCodes(HuffmanNode* node, std::vector<bool> current) {
    if (!node) return;
    if (!node->left && !node->right) {
        codes[node->data] = current;
    }
    current.push_back(false);
    buildCodes(node->left, current);
    current.pop_back();
    current.push_back(true);
    buildCodes(node->right, current);
}

void Huffman::buildTree(const std::vector<uint64_t>& frequencies) {
    std::priority_queue<HuffmanNode*, std::vector<HuffmanNode*>, Compare> minHeap;
    for (int i = 0; i < 256; ++i) {
        if (frequencies[i] > 0) minHeap.push(new HuffmanNode(i, frequencies[i]));
    }
    if (minHeap.empty()) return;
    while (minHeap.size() > 1) {
        auto left = minHeap.top(); minHeap.pop();
        auto right = minHeap.top(); minHeap.pop();
        auto parent = new HuffmanNode(0, left->frequency + right->frequency);
        parent->left = left;
        parent->right = right;
        minHeap.push(parent);
    }
    root = minHeap.top();
    std::vector<bool> c;
    buildCodes(root, c);
}

bool Huffman::compress(const std::string& inputPath, const std::string& outputPath, CompressionStats& stats) {
    auto startTime = std::chrono::high_resolution_clock::now();
    
    std::cout << "Reading file...\n";
    std::ifstream inFile(inputPath, std::ios::binary);
    if (!inFile) return false;
    std::vector<uint8_t> raw((std::istreambuf_iterator<char>(inFile)), std::istreambuf_iterator<char>());
    inFile.close();
    stats.originalSize = raw.size();
    std::cout << "✓ Done\n\n";

    std::cout << "Counting frequencies...\n";
    LZ77 lz;
    auto tokens = lz.compress(raw);

    std::vector<uint8_t> serialized;
    for (const auto& t : tokens) {
        serialized.push_back(t.distance & 0xFF);
        serialized.push_back((t.distance >> 8) & 0xFF);
        serialized.push_back(t.length);
        serialized.push_back(t.nextByte);
    }

    std::vector<uint64_t> freqs(256, 0);
    for (uint8_t b : serialized) freqs[b]++;
    std::cout << "✓ Done\n\n";

    std::cout << "Building Huffman Tree...\n";
    buildTree(freqs);
    std::cout << "✓ Done\n\n";

    std::cout << "Generating Huffman Codes...\n";
    std::cout << "✓ Done\n\n";

    std::cout << "Compressing...\n";
    std::ofstream outFile(outputPath, std::ios::binary);
    if (!outFile) return false;
    outFile.write("HUFFLZ", 6);

    for (int i = 0; i < 256; ++i) {
        outFile.write(reinterpret_cast<const char*>(&freqs[i]), sizeof(freqs[i]));
    }
    uint64_t size = serialized.size();
    outFile.write(reinterpret_cast<const char*>(&size), sizeof(size));

    BitWriter bw(outFile);
    for (uint8_t b : serialized) {
        for (bool bit : codes[b]) bw.writeBit(bit);
    }
    bw.flush();
    
    std::cout << "██████████████████████████████ 100%\n";
    
    outFile.seekp(0, std::ios::end);
    stats.compressedSize = outFile.tellp();
    outFile.close();

    auto endTime = std::chrono::high_resolution_clock::now();
    std::chrono::duration<double> elapsed = endTime - startTime;
    stats.duration = elapsed.count();

    return true;
}

std::vector<uint8_t> Huffman::decompressToBuffer(const std::string& inputPath, CompressionStats& stats) {
    std::ifstream inFile(inputPath, std::ios::binary);
    if (!inFile) return {};
    
    char magic[6]; inFile.read(magic, 6);
    
    std::vector<uint64_t> freqs(256);
    for (int i = 0; i < 256; ++i) inFile.read(reinterpret_cast<char*>(&freqs[i]), sizeof(freqs[i]));
    uint64_t expected; inFile.read(reinterpret_cast<char*>(&expected), sizeof(expected));

    buildTree(freqs);
    BitReader br(inFile);
    std::vector<uint8_t> serialized;
    
    for (uint64_t i = 0; i < expected; ++i) {
        HuffmanNode* curr = root;
        while (curr->left || curr->right) {
            bool bit;
            if (!br.readBit(bit)) break;
            curr = bit ? curr->right : curr->left;
        }
        serialized.push_back(curr->data);
    }
    
    inFile.seekg(0, std::ios::end);
    stats.compressedSize = inFile.tellg();
    inFile.close();

    std::vector<LZ77Token> tokens;
    for (size_t i = 0; i < serialized.size(); i += 4) {
        if (i + 4 > serialized.size()) break;
        LZ77Token t;
        t.distance = serialized[i] | (static_cast<uint16_t>(serialized[i+1]) << 8);
        t.length = serialized[i+2];
        t.nextByte = serialized[i+3];
        tokens.push_back(t);
    }
    LZ77 lz;
    auto restored = lz.decompress(tokens);
    stats.originalSize = restored.size();
    return restored;
}

bool Huffman::decompress(const std::string& inputPath, const std::string& outputPath, CompressionStats& stats) {
    auto startTime = std::chrono::high_resolution_clock::now();
    
    std::cout << "Reading Header...\n";
    std::cout << "✓ Done\n\n";
    
    std::cout << "Rebuilding Huffman Tree...\n";
    auto data = decompressToBuffer(inputPath, stats);
    std::cout << "✓ Done\n\n";
    
    if (data.empty()) return false;
    
    std::cout << "Decompressing...\n";
    std::ofstream out(outputPath, std::ios::binary);
    if (!out) return false;
    out.write(reinterpret_cast<const char*>(data.data()), data.size());
    out.close();
    
    std::cout << "██████████████████████████████ 100%\n";

    auto endTime = std::chrono::high_resolution_clock::now();
    std::chrono::duration<double> elapsed = endTime - startTime;
    stats.duration = elapsed.count();
    
    return true;
}