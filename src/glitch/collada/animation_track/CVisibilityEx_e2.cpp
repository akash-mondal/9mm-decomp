#include "glitch/collada/animation_track/CVisibilityEx.h"
#include "glitch/collada/SAnimationAccessor.h"
#include "glitch/collada/animation_track/CApplicatorInfo.h"
#include "functions.h"
#include "globals.h"

void glitch::collada::animation_track::CVisibilityEx::applyKeyBasedValue(const glitch::collada::SAnimationAccessor &animationAccessor, int value, int value2, void *data, glitch::collada::animation_track::CApplicatorInfo *applicatorInfo) const
{
    applyKeyBasedValueEx(animationAccessor, value2, data, applicatorInfo);
}

void glitch::collada::animation_track::CVisibilityEx::applyAddedValue(void *data, float *value, int value2, void *data2, glitch::collada::animation_track::CApplicatorInfo *applicatorInfo) const
{
    applyAddedValueEx(data, value, value2, data2);
}

void glitch::collada::animation_track::CVisibilityEx::applyKeyBasedValue(const glitch::collada::SAnimationAccessor &animationAccessor, int value, void *data, glitch::collada::animation_track::CApplicatorInfo *applicatorInfo) const
{
    applyKeyBasedValueEx(animationAccessor, value, data, applicatorInfo);
}

void glitch::collada::animation_track::CVisibilityEx::applyBlendedValue(void *data, float *value, int value2, void *data2, glitch::collada::animation_track::CApplicatorInfo *applicatorInfo) const
{
    applyBlendedValueEx(data, value, value2, data2);
}

void glitch::collada::animation_track::CVisibilityEx::applyKeyBasedValue(const glitch::collada::SAnimationAccessor &animationAccessor, int value, int value2, float value3, void *data, glitch::collada::animation_track::CApplicatorInfo *applicatorInfo) const
{
    applyKeyBasedValueEx(animationAccessor, value, value2, value3, data, applicatorInfo);
}

void glitch::collada::animation_track::CVisibilityEx::applyKeyBasedValue(const glitch::collada::SAnimationAccessor &animationAccessor, int value, int value2, int value3, float value4, void *data, glitch::collada::animation_track::CApplicatorInfo *applicatorInfo) const
{
    applyKeyBasedValueEx(animationAccessor, value2, value3, value4, data, applicatorInfo);
}
