#include <iostream>
#include <string>
#include <iomanip>
#include "huffman.h"
#include "kmp.h"

int main(int argc, char* argv[]) {
    if (argc < 4) {
        std::cout << "Usage Options:\n"
                  << "  Compress:   ./hybrid_compress -c <input> <output.huff>\n"
                  << "  Decompress: ./hybrid_compress -d <input.huff> <output_restored>\n"
                  << "  KMP Search: ./hybrid_compress -s <input.huff> \"search_pattern\"\n";
        return 1;
    }

    std::string mode = argv[1];
    std::string path = argv[2];
    Huffman engine;
    CompressionStats stats;

    std::cout << std::fixed << std::setprecision(2);

    if (mode == "-c") {
        std::string outPath = argv[3];
        std::cout << "=========================================================\n";
        std::cout << "              HUFFMAN FILE COMPRESSOR\n";
        std::cout << "=========================================================\n";
        std::cout << "Input File      : " << path << "\n";
        std::cout << "Output File     : " << outPath << "\n\n";

        if (engine.compress(path, outPath, stats)) {
            double origKB = stats.originalSize / 1024.0;
            double compKB = stats.compressedSize / 1024.0;
            double savedKB = origKB - compKB;
            double ratio = (savedKB / origKB) * 100.0;

            std::cout << "---------------------------------------------------------\n";
            std::cout << "Original Size      : " << origKB << " KB\n";
            std::cout << "Compressed Size    : " << compKB << " KB\n";
            std::cout << "Space Saved        : " << savedKB << " KB\n";
            std::cout << "Compression Ratio  : " << ratio << " %\n";
            std::cout << "Time Taken         : " << stats.duration << " sec\n";
            std::cout << "---------------------------------------------------------\n\n";
            std::cout << "Compression Successful!\n";
        } else {
            std::cerr << "Compression pipeline failed execution.\n";
        }
    } 
    else if (mode == "-d") {
        std::string outPath = argv[3];
        std::cout << "=========================================================\n";
        std::cout << "             HUFFMAN FILE DECOMPRESSOR\n";
        std::cout << "=========================================================\n";
        std::cout << "Input File      : " << path << "\n";
        std::cout << "Output File     : " << outPath << "\n\n";

        if (engine.decompress(path, outPath, stats)) {
            double compKB = stats.compressedSize / 1024.0;
            double restKB = stats.originalSize / 1024.0;

            std::cout << "---------------------------------------------------------\n";
            std::cout << "Compressed Size   : " << compKB << " KB\n";
            std::cout << "Restored Size     : " << restKB << " KB\n";
            std::cout << "Time Taken         : " << stats.duration << " sec\n";
            std::cout << "---------------------------------------------------------\n\n";
            std::cout << "Decompression Successful!\n";
        } else {
            std::cerr << "Extraction framework runtime failure.\n";
        }
    } 
    else if (mode == "-s") {
        std::string pattern = argv[3];
        std::cout << "Extracting archive data to search buffer using KMP algorithm...\n";
        auto buffer = engine.decompressToBuffer(path, stats);
        if (buffer.empty()) {
            std::cerr << "Failed to parse file.\n";
            return 1;
        }
        KMP matcher;
        auto matches = matcher.search(buffer, pattern);
        std::cout << "\n=== KMP Search Query Report ===\n";
        std::cout << "Pattern: \"" << pattern << "\"\n";
        std::cout << "Total Occurrences Found: " << matches.size() << "\n";
        for (auto idx : matches) {
            std::cout << " -> Match offset index location: " << idx << " byte\n";
        }
    }
    return 0;
}