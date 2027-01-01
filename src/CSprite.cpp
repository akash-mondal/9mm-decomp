#include "glitch/ps/PSConstants.h"
#include "game/CSprite.h"
#include "glitch/core/rect.h"

extern float GetDeviceScaleFactor();

glitch::core::recti CSprite::s_clipRect;

void CSprite::ResetClip()
{
    s_clipRect.UpperLeftCorner.X = 0;
    s_clipRect.UpperLeftCorner.Y = 0;
    s_clipRect.LowerRightCorner.X = static_cast<int>(0.0f + GetDeviceScaleFactor() * 480.0f);
    s_clipRect.LowerRightCorner.Y = static_cast<int>(0.0f + GetDeviceScaleFactor() * 320.0f);
}
