#include "glitch/ps/PSConstants.h"
#include "glitch/collada/animation_track/CFloatEx.h"
#include "glitch/collada/SAnimationAccessor.h"

namespace glitch {
namespace collada {
namespace animation_track {
namespace {
const float *getKeys(const SAnimationAccessor &accessor)
{
    const SAnimationAccessor::SOutput output = accessor.getOutput(0);
    return static_cast<const float *>(output.m_data);
}
}
}
}
}
namespace glitch {
namespace collada {
namespace animation_track {
CFloatEx CFloatEx::s_Instance;
}
}
}

namespace glitch {
namespace collada {
namespace animation_track {
CFloatEx::~CFloatEx()
{
}
}
}
}

namespace glitch {
namespace collada {
namespace animation_track {
void CFloatEx::getKeyBasedValue(const SAnimationAccessor &accessor, int key, void *value) const
{
    getKeyBasedValueEx(accessor, key, value);
}
}
}
}

namespace glitch {
namespace collada {
namespace animation_track {
void CFloatEx::getKeyBasedValueEx(const SAnimationAccessor &accessor, int key, void *value)
{
    memcpy(value, getKeys(accessor) + key, sizeof(float));
}
}
}
}

namespace glitch {
namespace collada {
namespace animation_track {
void CFloatEx::getKeyBasedValue(const SAnimationAccessor &accessor, int baseKey, int key, void *value) const
{
    getKeyBasedValueEx(accessor, baseKey, key, value);
}
}
}
}

namespace glitch {
namespace collada {
namespace animation_track {
void CFloatEx::getKeyBasedValueEx(const SAnimationAccessor &accessor, int baseKey, int key, void *value)
{
    const float *keys = getKeys(accessor);
    *static_cast<float *>(value) = keys[key] - keys[baseKey];
}
}
}
}

namespace glitch {
namespace collada {
namespace animation_track {
void CFloatEx::getKeyBasedValue(const SAnimationAccessor &accessor, int key, int nextKey, float ratio, void *value) const
{
    getKeyBasedValueEx(accessor, key, nextKey, ratio, value);
}
}
}
}

namespace glitch {
namespace collada {
namespace animation_track {
void CFloatEx::getKeyBasedValueEx(const SAnimationAccessor &accessor, int key, int nextKey, float ratio, void *value)
{
    const float *keys = getKeys(accessor);
    *static_cast<float *>(value) = keys[key] + (keys[nextKey] - keys[key]) * ratio;
}
}
}
}

namespace glitch {
namespace collada {
namespace animation_track {
void CFloatEx::getKeyBasedValue(const SAnimationAccessor &accessor, int baseKey, int key, int nextKey, float ratio, void *value) const
{
    getKeyBasedValueEx(accessor, baseKey, key, nextKey, ratio, value);
}
}
}
}

namespace glitch {
namespace collada {
namespace animation_track {
void CFloatEx::getKeyBasedValueEx(const SAnimationAccessor &accessor, int baseKey, int key, int nextKey, float ratio, void *value)
{
    const float *keys = getKeys(accessor);
    *static_cast<float *>(value) = keys[key] + (keys[nextKey] - keys[key]) * ratio - keys[baseKey];
}
}
}
}

namespace glitch {
namespace collada {
namespace animation_track {
void CFloatEx::applyValue(void *value, void *target, CApplicatorInfo *) const
{
    memcpy(target, value, getValueSize());
}
}
}
}

namespace glitch {
namespace collada {
namespace animation_track {
void CFloatEx::getAddedValue(void *values, float *weights, int count, void *result) const
{
    const float *source = static_cast<const float *>(values);
    float *sum = static_cast<float *>(result);
    *sum = 0.0f;
    for (int i = 0; i < count; ++i)
        *sum += source[i] * weights[i];
}
}
}
}

namespace glitch {
namespace collada {
namespace animation_track {
void CFloatEx::getBlendedValue(void *values, float *weights, int count, void *result) const
{
    const float *source = static_cast<const float *>(values);
    float *sum = static_cast<float *>(result);
    *sum = 0.0f;
    for (int i = 0; i < count; ++i)
        *sum += source[i] * weights[i];
}
}
}
}

namespace glitch {
namespace collada {
namespace animation_track {
void CFloatEx::getIdentityValue(void *value) const
{
    *static_cast<float *>(value) = 0.0f;
}
}
}
}

namespace glitch {
namespace collada {
namespace animation_track {
int CFloatEx::getValueSize() const
{
    return sizeof(float);
}
}
}
}
