#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/GLXPlayerObserver.h"

// size 0xC
struct COnline : GLXPlayerObserver {
    virtual void OnNetworkError(); // slot +0x00 0x134f20
    virtual void OnRequestTimeout(int); // slot +0x04 0x134f26
    virtual void OnRequestSuccess(int, char *, int); // slot +0x08 0x134f32
    virtual void OnRequestFailure(int, int); // slot +0x0C 0x134f2c
    virtual ~COnline(); // slot +0x14 0x134144

    COnline(char *, int); // 0x1341fa
    void Update(); // 0x134030
};
SIZE_IS(COnline, 0xC);
