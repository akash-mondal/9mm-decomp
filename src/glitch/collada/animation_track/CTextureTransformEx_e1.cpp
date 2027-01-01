#define NO_DYNAMIC_LIGHT_BODY
#include "glitch/ps/PSConstants.h"
#include "glitch/collada/animation_track/CTextureTransformEx.h"
#include "glitch/collada/animation_track/CApplicatorInfo.h"
#include "functions.h"
#include "globals.h"
#include "glitch/collada/SAnimationAccessor.h"

void glitch::collada::animation_track::CTextureTransformEx::applyValue(void *data, void *data2, glitch::collada::animation_track::CApplicatorInfo *applicatorInfo) const
{
    applyValueEx(data2, *reinterpret_cast<glitch::collada::animation_track::CTextureTransformEx::SData *>(data), 0);
}

void glitch::collada::animation_track::CTextureTransformEx::retrieveValue(void *data, void *data2) const
{
}

void glitch::collada::animation_track::CTextureTransformEx::getKeyBasedValue(const glitch::collada::SAnimationAccessor &animationAccessor, int value, int value2, float value3, void *data) const
{
}

void glitch::collada::animation_track::CTextureTransformEx::getBlendedValue(void *data, float *value, int value2, void *data2) const
{
    getBlendedValueEx(data, value, value2, data2);
}

void glitch::collada::animation_track::CTextureTransformEx::getKeyBasedValue(const glitch::collada::SAnimationAccessor &animationAccessor, int value, int value2, void *data) const
{
}

void glitch::collada::animation_track::CTextureTransformEx::getKeyBasedValue(const glitch::collada::SAnimationAccessor &animationAccessor, int value, int value2, int value3, float value4, void *data) const
{
}

void glitch::collada::animation_track::CTextureTransformEx::getKeyBasedValue(const glitch::collada::SAnimationAccessor &animationAccessor, int value, void *data) const
{
}

int glitch::collada::animation_track::CTextureTransformEx::getValueSize() const
{
    return 0x14;
}

void glitch::collada::animation_track::CTextureTransformEx::applyBlendedValue(void *data, float *value, int value2, void *data2) const
{
    applyBlendedValueEx(data, value, value2, data2);
}

void glitch::collada::animation_track::CTextureTransformEx::getAddedValue(void *data, float *value, int value2, void *data2) const
{
    getBlendedValueEx(data, value, value2, data2);
}

glitch::collada::animation_track::CTextureTransformEx glitch::collada::animation_track::CTextureTransformEx::s_Instance;

glitch::collada::animation_track::CTextureTransformEx::~CTextureTransformEx()
{
}
