#include "CRC32.h"

static uint32_t table[256];
static bool tableInit = false;

static void initTable(){
    if (tableInit) return;
    for (uint32_t i=0; i<256; ++i){
        uint32_t c = i;
        for (int j=0;j<8;++j){
            if (c & 1) c = 0xEDB88320u ^ (c >> 1);
            else c >>= 1;
        }
        table[i] = c;
    }
    tableInit = true;
}

uint32_t CRC32::compute(const std::vector<unsigned char>& data){
    return compute(data.data(), data.size());
}

uint32_t CRC32::compute(const unsigned char* data, size_t len){
    initTable();
    uint32_t c = 0xFFFFFFFFu;
    for (size_t i=0;i<len;++i){
        c = table[(c ^ data[i]) & 0xFFu] ^ (c >> 1);
        c ^= ((c & 1u) ? 0xEDB88320u : 0);
    }
    return c ^ 0xFFFFFFFFu;
}
