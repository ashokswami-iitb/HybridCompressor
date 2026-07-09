#ifndef KMP_H
#define KMP_H

#include <vector>
#include <string>
#include <cstdint>

class KMP {
private:
    std::vector<int> computeLPS(const std::string& pattern);
public:
    std::vector<size_t> search(const std::vector<uint8_t>& data, const std::string& pattern);
};

#endif