#include "glitch/collada/animation_track/CFloatEx.h"
#include "glitch/collada/SAnimationAccessor.h"

namespace glitch { namespace collada { namespace animation_track {

namespace {
const float *getKeys(const SAnimationAccessor &accessor)
{
    const SAnimationAccessor::SOutput output = accessor.getOutput(0);
    return static_cast<const float *>(output.m_data);
}
}

void CFloatEx::getKeyBasedValue(const SAnimationAccessor &accessor, int key, int nextKey, float ratio, void *value) const
{
    getKeyBasedValueEx(accessor, key, nextKey, ratio, value);
}

void CFloatEx::getKeyBasedValueEx(const SAnimationAccessor &accessor, int key, int nextKey, float ratio, void *value)
{
    const float *keys = getKeys(accessor);
    *static_cast<float *>(value) = keys[key] + (keys[nextKey] - keys[key]) * ratio;
}

void CFloatEx::getKeyBasedValue(const SAnimationAccessor &accessor, int baseKey, int key, int nextKey, float ratio, void *value) const
{
    getKeyBasedValueEx(accessor, baseKey, key, nextKey, ratio, value);
}

void CFloatEx::getKeyBasedValueEx(const SAnimationAccessor &accessor, int baseKey, int key, int nextKey, float ratio, void *value)
{
    const float *keys = getKeys(accessor);
    *static_cast<float *>(value) = keys[key] + (keys[nextKey] - keys[key]) * ratio - keys[baseKey];
}

void CFloatEx::getKeyBasedValue(const SAnimationAccessor &accessor, int key, void *value) const
{
    getKeyBasedValueEx(accessor, key, value);
}

void CFloatEx::getKeyBasedValueEx(const SAnimationAccessor &accessor, int key, void *value)
{
    memcpy(value, getKeys(accessor) + key, sizeof(float));
}

void CFloatEx::getKeyBasedValue(const SAnimationAccessor &accessor, int baseKey, int key, void *value) const
{
    getKeyBasedValueEx(accessor, baseKey, key, value);
}

void CFloatEx::getKeyBasedValueEx(const SAnimationAccessor &accessor, int baseKey, int key, void *value)
{
    const float *keys = getKeys(accessor);
    *static_cast<float *>(value) = keys[key] - keys[baseKey];
}

void CFloatEx::applyValue(void *value, void *target, CApplicatorInfo *) const
{
    memcpy(target, value, getValueSize());
}

void CFloatEx::getAddedValue(void *values, float *weights, int count, void *result) const
{
    const float *source = static_cast<const float *>(values);
    float *sum = static_cast<float *>(result);
    *sum = 0.0f;
    for (int i = 0; i < count; ++i)
        *sum += source[i] * weights[i];
}

void CFloatEx::getBlendedValue(void *values, float *weights, int count, void *result) const
{
    const float *source = static_cast<const float *>(values);
    float *sum = static_cast<float *>(result);
    *sum = 0.0f;
    for (int i = 0; i < count; ++i)
        *sum += source[i] * weights[i];
}

void CFloatEx::getIdentityValue(void *value) const
{
    *static_cast<float *>(value) = 0.0f;
}

int CFloatEx::getValueSize() const
{
    return sizeof(float);
}

CFloatEx::~CFloatEx()
{
}

CFloatEx CFloatEx::s_Instance;

}}}
