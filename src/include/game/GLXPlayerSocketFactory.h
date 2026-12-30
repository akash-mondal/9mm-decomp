#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

// size not seen
struct GLXPlayerSocketFactory {
    static CIPhoneSocket *GetSocket(char *, int, GLXPlayerSocketObserver *); // 0x204be0
};
