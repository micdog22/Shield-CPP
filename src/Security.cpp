#include "Security.h"
#include "CRC32.h"
#include <windows.h>
#include <fstream>
#include <vector>
#include <filesystem>

namespace fs = std::filesystem;

namespace Security {

bool DebuggerDetected() {
    if (IsDebuggerPresent()) return true;
    BOOL dbg = FALSE;
    if (CheckRemoteDebuggerPresent(GetCurrentProcess(), &dbg) && dbg) return true;
    return false;
}

std::string GetSelfPath() {
    char buf[MAX_PATH] = {0};
    GetModuleFileNameA(nullptr, buf, MAX_PATH);
    return std::string(buf);
}

static std::vector<unsigned char> readAll(const std::string& path) {
    std::ifstream f(path, std::ios::binary);
    return std::vector<unsigned char>((std::istreambuf_iterator<char>(f)), std::istreambuf_iterator<char>());
}

bool SelfIntegrityOK() {
    auto self = GetSelfPath();
    auto dir  = fs::path(self).parent_path();
    auto hashFile = dir / "self.crc32";

    auto bytes = readAll(self);
    if (bytes.empty()) return false;
    uint32_t crc = CRC32::compute(bytes);

    if (!fs::exists(hashFile)) {
        std::ofstream o(hashFile.string(), std::ios::binary);
        o.write(reinterpret_cast<const char*>(&crc), sizeof(crc));
        return true;
    }

    uint32_t stored=0;
    {
        std::ifstream i(hashFile.string(), std::ios::binary);
        i.read(reinterpret_cast<char*>(&stored), sizeof(stored));
        if (!i) return false;
    }
    return stored == crc;
}

} // namespace Security
