#include "glitch/collada/IAnimationTrackEx.h"
#include "functions.h"
#include "globals.h"
#include "glitch/collada/SAnimationAccessor.h"
#include "glitch/collada/animation_track/CApplicatorInfo.h"

void glitch::collada::IAnimationTrackEx::getAddedValue(void *data, float *value, int value2, void *data2, float value3) const
{
}

void glitch::collada::IAnimationTrackEx::getBlendedValue(void *data, float *value, int value2, void *data2, float value3) const
{
}

void glitch::collada::IAnimationTrackEx::applyBlendedValue(void *data, float *value, int value2, void *data2, glitch::collada::animation_track::CApplicatorInfo *applicatorInfo, float value3) const
{
}

void glitch::collada::IAnimationTrackEx::getKeyBasedValue(const glitch::collada::SAnimationAccessor &animationAccessor, int value, void *data, float value2) const
{
}

void glitch::collada::IAnimationTrackEx::applyKeyBasedValue(const glitch::collada::SAnimationAccessor &animationAccessor, int value, void *data, glitch::collada::animation_track::CApplicatorInfo *applicatorInfo, float value2) const
{
}

void glitch::collada::IAnimationTrackEx::applyKeyBasedValue(const glitch::collada::SAnimationAccessor &animationAccessor, int value, int value2, float value3, void *data, glitch::collada::animation_track::CApplicatorInfo *applicatorInfo, float value4) const
{
}

void glitch::collada::IAnimationTrackEx::applyAddedValue(void *data, float *value, int value2, void *data2, glitch::collada::animation_track::CApplicatorInfo *applicatorInfo, float value3) const
{
}

void glitch::collada::IAnimationTrackEx::getKeyBasedValue(const glitch::collada::SAnimationAccessor &animationAccessor, int value, int value2, float value3, void *data, float value4) const
{
}

void glitch::collada::IAnimationTrackEx::applyAddedValue(void *data, float *value, int value2, void *data2, glitch::collada::animation_track::CApplicatorInfo *applicatorInfo) const
{
}

void glitch::collada::IAnimationTrackEx::applyBlendedValue(void *data, float *value, int value2, void *data2, glitch::collada::animation_track::CApplicatorInfo *applicatorInfo) const
{
}

void glitch::collada::IAnimationTrackEx::applyKeyBasedValue(const glitch::collada::SAnimationAccessor &animationAccessor, int value, int value2, void *data) const
{
    getKeyBasedValue(animationAccessor, value, value2, data);
}

void glitch::collada::IAnimationTrackEx::applyKeyBasedValue(const glitch::collada::SAnimationAccessor &animationAccessor, int value, void *data, glitch::collada::animation_track::CApplicatorInfo *applicatorInfo) const
{
    getKeyBasedValue(animationAccessor, value, data);
}

void glitch::collada::IAnimationTrackEx::applyKeyBasedValue(const glitch::collada::SAnimationAccessor &animationAccessor, int value, int value2, int value3, float value4, void *data) const
{
    getKeyBasedValue(animationAccessor, value, value2, value3, value4, data);
}

void glitch::collada::IAnimationTrackEx::applyKeyBasedValue(const glitch::collada::SAnimationAccessor &animationAccessor, int value, int value2, float value3, void *data, glitch::collada::animation_track::CApplicatorInfo *applicatorInfo) const
{
    getKeyBasedValue(animationAccessor, value, value2, value3, data);
}
