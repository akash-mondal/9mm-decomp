#include "glitch/collada/animation_track/CTextureTransformEx.h"
#include "functions.h"
#include "globals.h"
#include "glitch/collada/SAnimationAccessor.h"
#include "glitch/collada/animation_track/CApplicatorInfo.h"

void glitch::collada::animation_track::CTextureTransformEx::applyAddedValue(void *data, float *value, int value2, void *data2) const
{
    applyBlendedValueEx(data, value, value2, data2);
}

void glitch::collada::animation_track::CTextureTransformEx::getValue(const glitch::collada::SAnimationAccessor &animationAccessor, int value, void *data, int &value2, bool enabled) const
{
    getValueEx(animationAccessor, value, data, value2, enabled);
}

void glitch::collada::animation_track::CTextureTransformEx::getKeyBasedValueEx(const glitch::collada::SAnimationAccessor &animationAccessor, int value, int value2, int value3, void *data)
{
    int number = reinterpret_cast<int>(animationAccessor.getOutput(value).m_data);
    *static_cast<float *>(data) = *reinterpret_cast<float *>(number + value3 * 4) - *reinterpret_cast<float *>(number + value2 * 4);
}

void glitch::collada::animation_track::CTextureTransformEx::applyValue(const glitch::collada::SAnimationAccessor &animationAccessor, int value, void *data, glitch::collada::animation_track::CApplicatorInfo *applicatorInfo, int &value2, bool enabled) const
{
    applyValueEx(animationAccessor, value, data, applicatorInfo, value2, enabled);
}

void glitch::collada::animation_track::CTextureTransformEx::getValue(const glitch::collada::SAnimationAccessor &animationAccessor, int value, int value2, void *data, int &value3, bool enabled) const
{
    getValueEx(animationAccessor, value, value2, data, value3, enabled);
}

glitch::collada::animation_track::CTextureTransformEx::~CTextureTransformEx()
{
}

void glitch::collada::animation_track::CTextureTransformEx::getKeyBasedValueEx(const glitch::collada::SAnimationAccessor &animationAccessor, int value, int value2, int value3, float value4, void *data)
{
    float amount;
    int number = reinterpret_cast<const int *>(&animationAccessor.getOutput((int)value))[1];
    amount = *reinterpret_cast<float *>(number + (4 * ((int)value2)));
    float tmp0 = amount;
    *static_cast<float *>(data) = (tmp0) + (*reinterpret_cast<float *>(number + 4 * value3) - amount) * value4;
}

void glitch::collada::animation_track::CTextureTransformEx::getKeyBasedValueEx(const glitch::collada::SAnimationAccessor &animationAccessor, int value, int value2, int value3, int value4, float value5, void *data)
{
    float amount;
    int number = reinterpret_cast<const int *>(&animationAccessor.getOutput(value))[1];
    amount = *reinterpret_cast<float *>((number) + value3 * 4);
    float tmp0 = amount;
    *static_cast<float *>(data) = (tmp0) + (*reinterpret_cast<float *>(number + 4 * value4) - amount) * value5 - *reinterpret_cast<float *>(4 * value2 + number);
}
