#include "trie.h"

TrieNode::TrieNode() : index(-1) {
    for (int i = 0; i < 256; ++i) children[i] = nullptr;
}

ByteTrie::ByteTrie() { root = new TrieNode(); }
ByteTrie::~ByteTrie() { clear(root); }

void ByteTrie::clear(TrieNode* node) {
    if (!node) return;
    for (int i = 0; i < 256; ++i) {
        if (node->children[i]) clear(node->children[i]);
    }
    delete node;
}

void ByteTrie::insert(const std::vector<uint8_t>& data, int startIdx, int maxLen, int actualGlobalIndex) {
    TrieNode* curr = root;
    for (int i = 0; i < maxLen && (startIdx + i) < static_cast<int>(data.size()); ++i) {
        uint8_t byte = data[startIdx + i];
        if (!curr->children[byte]) {
            curr->children[byte] = new TrieNode();
        }
        curr = curr->children[byte];
        curr->index = actualGlobalIndex;
    }
}