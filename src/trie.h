#ifndef TRIE_H
#define TRIE_H

#include <cstdint>
#include <vector>

struct TrieNode {
    int index; 
    TrieNode* children[256];
    TrieNode();
};

class ByteTrie {
public:
    TrieNode* root;
    ByteTrie();
    ~ByteTrie();
    void insert(const std::vector<uint8_t>& data, int startIdx, int maxLen, int actualGlobalIndex);
    void clear(TrieNode* node);
};

#endif