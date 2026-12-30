#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace vox {
// size not seen
struct StringCompare {
    bool operator()(const std::basic_string<char, std::char_traits<char>, vox::SAllocator<char> > &a, const std::basic_string<char, std::char_traits<char>, vox::SAllocator<char> > &b) const { return a < b; }
};
}
