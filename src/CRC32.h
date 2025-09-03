#pragma once
#include <cstdint>
#include <vector>

class CRC32 {
public:
    static uint32_t compute(const std::vector<unsigned char>& data);
    static uint32_t compute(const unsigned char* data, size_t len);
};
