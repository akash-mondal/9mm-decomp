#include "glitch/ps/PSConstants.h"
#include "game/CSprite.h"
#include "glitch/core/rect.h"

extern float GetDeviceScaleFactor();

glitch::core::recti CSprite::s_clipRect;

void CSprite::ResetClip()
{
    s_clipRect.m_unk_0 = 0;
    s_clipRect.m_unk_4 = 0;
    s_clipRect.m_unk_8 = static_cast<int>(0.0f + GetDeviceScaleFactor() * 480.0f);
    s_clipRect.m_unk_C = static_cast<int>(0.0f + GetDeviceScaleFactor() * 320.0f);
}
