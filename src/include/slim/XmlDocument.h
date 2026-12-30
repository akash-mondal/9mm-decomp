#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "slim/XmlNode.h"

namespace slim {
// size about 0x20 (never allocated alone)
struct XmlDocument : slim::XmlNode {
    XmlDocument(); // 0x1fda8c
    bool findLabel(const char *&, unsigned long, const char *&, unsigned long &); // 0x1fd3ee
    void parseLabel(slim::XmlNode *, const char *, unsigned long); // 0x1fd55c
    bool parse(const char *, unsigned long); // 0x1fd6e4
    bool loadFromMemory(const char *, unsigned long); // 0x1fdc40
};
}
SIZE_IS(slim::XmlDocument, 0x20); // estimated
