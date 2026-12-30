#include "glitch/collada/animation_track/CWeightEx.h"
#include "functions.h"
#include "globals.h"
#include "glitch/collada/SAnimationAccessor.h"
#include "glitch/collada/animation_track/CApplicatorInfo.h"

int glitch::collada::animation_track::CWeightEx::getValueSize() const
{
    return 4;
}

void glitch::collada::animation_track::CWeightEx::getKeyBasedValue(const glitch::collada::SAnimationAccessor &animationAccessor, int value, void *data) const
{
    getKeyBasedValueEx(animationAccessor, value, data);
}

void glitch::collada::animation_track::CWeightEx::getIdentityValue(void *data) const
{
    *static_cast<unsigned int *>(data) = 0;
}

void glitch::collada::animation_track::CWeightEx::getKeyBasedValue(const glitch::collada::SAnimationAccessor &animationAccessor, int value, int value2, void *data) const
{
    getKeyBasedValueEx(animationAccessor, value2, data);
}

void glitch::collada::animation_track::CWeightEx::applyKeyBasedValue(const glitch::collada::SAnimationAccessor &animationAccessor, int value, void *data, glitch::collada::animation_track::CApplicatorInfo *applicatorInfo) const
{
    getKeyBasedValueEx(animationAccessor, value, data);
}

void glitch::collada::animation_track::CWeightEx::applyKeyBasedValue(const glitch::collada::SAnimationAccessor &animationAccessor, int value, int value2, void *data, glitch::collada::animation_track::CApplicatorInfo *applicatorInfo) const
{
    getKeyBasedValueEx(animationAccessor, value, value2, data);
}

void glitch::collada::animation_track::CWeightEx::getKeyBasedValue(const glitch::collada::SAnimationAccessor &animationAccessor, int value, int value2, int value3, float value4, void *data) const
{
    getKeyBasedValueEx(animationAccessor, value2, value3, value4, data);
}

glitch::collada::animation_track::CWeightEx glitch::collada::animation_track::CWeightEx::s_Instance;
