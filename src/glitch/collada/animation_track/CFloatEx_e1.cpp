#include "glitch/collada/animation_track/CFloatEx.h"
#include "functions.h"
#include "globals.h"
#include "glitch/collada/SAnimationAccessor.h"

int glitch::collada::animation_track::CFloatEx::getValueSize() const
{
    return 4;
}

void glitch::collada::animation_track::CFloatEx::getIdentityValue(void *data) const
{
    *static_cast<unsigned int *>(data) = 0;
}

void glitch::collada::animation_track::CFloatEx::getKeyBasedValue(const glitch::collada::SAnimationAccessor &animationAccessor, int value, void *data) const
{
    getKeyBasedValueEx(animationAccessor, value, data);
}

void glitch::collada::animation_track::CFloatEx::getKeyBasedValue(const glitch::collada::SAnimationAccessor &animationAccessor, int value, int value2, void *data) const
{
    getKeyBasedValueEx(animationAccessor, value, value2, data);
}

glitch::collada::animation_track::CFloatEx glitch::collada::animation_track::CFloatEx::s_Instance;
