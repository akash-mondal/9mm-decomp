#include "glitch/ps/PSConstants.h"
#include "game/CGesture.h"
#include "game/CLevel.h"
#include "game/FingerSlideTrace.h"
#include "glitch/core/vector2d.h"
#include <cstdio>

CGesture *CGesture::Singleton[4];

CGesture::~CGesture()
{
    if (!Singleton[0]) {
        std::printf("assert %s failed(%d) %s\n", "Singleton", 0x2d,
                    "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/Game/Gameplay/Gestures.cpp");
    }
    Singleton[0] = 0;
}

CGesture::CGesture()
    : m_unk_8(0)
    , m_unk_C(0)
    , m_unk_10(0)
    , m_unk_14(0)
{
    if (Singleton[0]) {
        std::printf("assert %s failed(%d) %s\n", "0 == Singleton", 0x28,
                    "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/Game/Gameplay/Gestures.cpp");
    }
    Singleton[0] = this;
}

void CGesture::Reset()
{
    m_unk_4 = 0;
    CGesture::SKey k1;
    memset(&k1, 0, sizeof(k1));
    m_unk_18.resize(0, k1);
    CGesture::SKey k2;
    memset(&k2, 0, sizeof(k2));
    m_unk_24.resize(0, k2);
    if (CLevel::GetLevel())
        CLevel::GetLevel()->m_fingerSlideTrace.Reset();
}
