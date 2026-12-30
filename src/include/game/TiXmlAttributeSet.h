#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/TiXmlAttribute.h"

// size about 0x24 (never allocated alone)
struct TiXmlAttributeSet {
    ~TiXmlAttributeSet(); // 0x21a470
    TiXmlAttributeSet *Find(const char *) const; // 0x219820
    void Add(TiXmlAttribute *); // 0x21a220

    TiXmlAttribute sentinel; // +0x0
};
SIZE_IS(TiXmlAttributeSet, 0x24); // estimated
AT(TiXmlAttributeSet, sentinel, 0x0);
