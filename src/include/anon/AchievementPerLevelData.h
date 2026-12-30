#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace {
// size not seen
struct AchievementPerLevelData {
    static bool Save(const std::vector<int> &); // 0x17ffe3

    static unsigned char FILE_NAME[24]; // 0x5298a8
};
}
