#include "glitch/collada/animation_track/CWeightEx.h"
#include "functions.h"
#include "globals.h"
#include "glitch/collada/SAnimationAccessor.h"
#include "glitch/collada/animation_track/CApplicatorInfo.h"

namespace glitch { namespace collada { namespace animation_track {

namespace {
const float *getKeys(const SAnimationAccessor &accessor)
{
    const SAnimationAccessor::SOutput output = accessor.getOutput(0);
    return static_cast<const float *>(output.m_data);
}
}

}}}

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

namespace glitch { namespace collada { namespace animation_track {

void CWeightEx::applyValue(void *value, void *target, CApplicatorInfo *) const
{
    memcpy(target, value, getValueSize());
}

void CWeightEx::getKeyBasedValue(const SAnimationAccessor &accessor, int key, int nextKey, float ratio, void *value) const
{
    getKeyBasedValueEx(accessor, key, nextKey, ratio, value);
}

void CWeightEx::applyKeyBasedValue(const SAnimationAccessor &accessor, int key, int nextKey, float ratio, void *target, CApplicatorInfo *) const
{
    getKeyBasedValueEx(accessor, key, nextKey, ratio, target);
}

void CWeightEx::getKeyBasedValueEx(const SAnimationAccessor &accessor, int key, int nextKey, float ratio, void *value)
{
    const float *keys = getKeys(accessor);
    *static_cast<float *>(value) = keys[key] + (keys[nextKey] - keys[key]) * ratio;
}

void CWeightEx::getKeyBasedValueEx(const SAnimationAccessor &accessor, int key, void *value)
{
    memcpy(value, getKeys(accessor) + key, sizeof(float));
}

void CWeightEx::getKeyBasedValueEx(const SAnimationAccessor &accessor, int baseKey, int key, void *value)
{
    const float *keys = getKeys(accessor);
    *static_cast<float *>(value) = keys[key] - keys[baseKey];
}

void CWeightEx::applyAddedValue(void *values, float *weights, int count, void *result) const
{
    const float *source = static_cast<const float *>(values);
    float *sum = static_cast<float *>(result);
    *sum = 0.0f;
    for (int i = 0; i < count; ++i)
        *sum += source[i] * weights[i];
}

void CWeightEx::getBlendedValue(void *values, float *weights, int count, void *result) const
{
    const float *source = static_cast<const float *>(values);
    float *sum = static_cast<float *>(result);
    *sum = 0.0f;
    for (int i = 0; i < count; ++i)
        *sum += source[i] * weights[i];
}

CWeightEx::~CWeightEx()
{
}

}}}

glitch::collada::animation_track::CWeightEx glitch::collada::animation_track::CWeightEx::s_Instance;
