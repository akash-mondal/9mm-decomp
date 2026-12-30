#include "game/FingerSlideTrace.h"
#include "glitch/core/position2d.h"
#include "glitch/video/ITexture.h"

void FingerSlideTrace::Update(int)
{
    if (m_fadingOut && !m_unk_C.empty())
        m_unk_C.pop_front();
}
