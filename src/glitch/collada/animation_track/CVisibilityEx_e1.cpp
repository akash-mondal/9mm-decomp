#include "glitch/collada/animation_track/CVisibilityEx.h"
#include "functions.h"
#include "globals.h"
#include "glitch/collada/SAnimationAccessor.h"

int glitch::collada::animation_track::CVisibilityEx::getValueSize() const
{
    return 4;
}

void glitch::collada::animation_track::CVisibilityEx::getKeyBasedValue(const glitch::collada::SAnimationAccessor &animationAccessor, int value, void *data) const
{
    getKeyBasedValueEx(animationAccessor, value, data);
}

void glitch::collada::animation_track::CVisibilityEx::retrieveValue(void *data, void *data2) const
{
    *static_cast<unsigned char *>(data2) = static_cast<unsigned char *>(data)[0x108] & 1;
}

void glitch::collada::animation_track::CVisibilityEx::getKeyBasedValue(const glitch::collada::SAnimationAccessor &animationAccessor, int value, int value2, void *data) const
{
    getKeyBasedValueEx(animationAccessor, value2, data);
}
