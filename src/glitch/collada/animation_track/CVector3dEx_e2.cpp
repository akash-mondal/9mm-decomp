#include "glitch/collada/animation_track/CVector3dEx.h"
#include "glitch/collada/SAnimationAccessor.h"
#include "functions.h"
#include "globals.h"

void glitch::collada::animation_track::CVector3dEx::getKeyBasedValue(const glitch::collada::SAnimationAccessor &animationAccessor, int value, void *data, float value2) const
{
    getKeyBasedValueEx(animationAccessor, value, data, value2);
}

void glitch::collada::animation_track::CVector3dEx::getKeyBasedValue(const glitch::collada::SAnimationAccessor &animationAccessor, int value, void *data) const
{
    getKeyBasedValueEx(animationAccessor, value, data);
}

void glitch::collada::animation_track::CVector3dEx::getKeyBasedValue(const glitch::collada::SAnimationAccessor &animationAccessor, int value, int value2, float value3, void *data, float value4) const
{
    getKeyBasedValueEx(animationAccessor, value, value2, value3, data, value4);
}

void glitch::collada::animation_track::CVector3dEx::getKeyBasedValue(const glitch::collada::SAnimationAccessor &animationAccessor, int value, int value2, float value3, void *data) const
{
    getKeyBasedValueEx(animationAccessor, value, value2, value3, data);
}

glitch::collada::animation_track::CVector3dEx::~CVector3dEx()
{
}
