#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

// size about 0x34 (never allocated alone)
struct FingerSlideTrace {
    HEADER_IMPLICIT(~FingerSlideTrace();) // 0x115ac
    FingerSlideTrace(); // 0x15c576
    void SetFadingOut(bool); // 0x15c1de
    void DrawCircle(float, int, int); // 0x15c1ec
    void DrawLine(int, int, int, int, int, int); // 0x15c2da
    void Draw(); // 0x15c474
    void Update(int); // 0x15c542
    void Reset(); // 0x15c664

    int m_unk_0; // +0x0
    bool m_fadingOut; // +0x4
    boost::intrusive_ptr<glitch::video::ITexture> m_unk_8; // +0x8
    std::deque<glitch::core::position2d<int> > m_unk_C; // +0xC
};
SIZE_IS(FingerSlideTrace, 0x34); // estimated
AT(FingerSlideTrace, m_unk_0, 0x0);
AT(FingerSlideTrace, m_unk_C, 0xC);
