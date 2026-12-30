#include "game/CSprite.h"
#include "glitch/core/rect.h"

extern float GetDeviceScaleFactor();

void CSprite::ResetClip()
{
    s_clipRect.m_unk_0 = 0;
    s_clipRect.m_unk_4 = 0;
    s_clipRect.m_unk_8 = static_cast<int>(GetDeviceScaleFactor() * 480.0f);
    s_clipRect.m_unk_C = static_cast<int>(GetDeviceScaleFactor() * 320.0f);
}
