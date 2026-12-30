#include "glitch/collada/animation_track/CWeightEx.h"
#include "functions.h"
#include "globals.h"
#include "glitch/collada/SAnimationAccessor.h"

int glitch::collada::animation_track::CWeightEx::getValueSize() const
{
    return 4;
}

void glitch::collada::animation_track::CWeightEx::getKeyBasedValue(const glitch::collada::SAnimationAccessor &animationAccessor, int value, void *data) const
{
    getKeyBasedValueEx(animationAccessor, value, data);
}
