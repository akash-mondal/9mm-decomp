#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace vox {
// size not seen
struct VoxUtils {
    static vox::DataHandle LoadDataSourceFromFileToRAM(const char *, int, int); // 0x1d6fae
    static vox::DataHandle LoadDataSourceFromFile(const char *, int, int); // 0x1d7168
    static vox::DataHandle LoadDataSourceFromFileAsRAW(const char *, int, int); // 0x1d71b4
    static vox::DataHandle LoadDataSourceFromFileEx(const char *, int, vox::VoxSourceLoadingFlags, int); // 0x1d721a
};
}
