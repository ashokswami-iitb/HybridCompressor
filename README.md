HybridCompressor

A command-line file compression tool written in C++17 that combines LZ77 (dictionary-based compression) with Huffman coding (entropy encoding) into a single hybrid pipeline. It also supports fast pattern search directly over compressed archives using the KMP (Knuth-Morris-Pratt) algorithm — no need to fully decompress a file to search its contents.

How it works

Compression happens in two stages:


LZ77 scans the input with a sliding window (4 KB window, 258-byte lookahead) and replaces repeated byte sequences with (distance, length, nextByte) tokens, eliminating redundancy.
Huffman coding then builds an optimal prefix-code tree over the LZ77 token stream and packs it down to the bit level, assigning shorter codes to more frequent byte patterns.


The result is written to a custom .huff archive containing a magic header, the Huffman frequency table, and the bit-packed token stream — everything needed to fully reconstruct the original file on decompression.

For search, the archive is decompressed straight into an in-memory buffer and scanned with KMP in linear time, so querying a compressed file doesn't require writing a decompressed copy to disk.

Features


Compress any file using the LZ77 + Huffman hybrid pipeline
Decompress .huff archives back to their original, byte-identical form
Search for a text pattern inside a compressed archive without fully extracting it
Reports compression stats: original size, compressed size, space saved, compression ratio, and time taken


Build

Requires CMake ≥ 3.12 and a C++17 compiler.

bashmkdir build && cd build
cmake ..
cmake --build .

This produces the hybrid_compress executable inside build/.

Usage

bash# Compress a file
./hybrid_compress -c <input> <output.huff>

# Decompress a .huff archive
./hybrid_compress -d <input.huff> <output_restored>

# Search for a pattern inside a compressed archive
./hybrid_compress -s <input.huff> "search_pattern"

Example

bash./hybrid_compress -c notes.txt notes.huff
./hybrid_compress -d notes.huff notes_restored.txt
./hybrid_compress -s notes.huff "TODO"

Project Structure

src/
├── main.cpp       # CLI entry point (-c / -d / -s modes)
├── lz77.h/.cpp     # LZ77 sliding-window dictionary compression
├── huffman.h/.cpp  # Huffman tree construction + encode/decode, archive I/O
├── bitstream.h/.cpp# Bit-level reader/writer used for the packed archive format
├── kmp.h/.cpp      # KMP pattern search over decompressed buffers
└── trie.h/.cpp     # Byte-trie scaffolding, intended for accelerating LZ77 match-finding (not yet wired into the compression path)

Roadmap


Wire ByteTrie into LZ77::compress to replace the current brute-force window search with trie-accelerated match finding for large files
Multi-threaded compression for large inputs


License

MIT
