#define NO_DYNAMIC_LIGHT_BODY
#include "glitch/ps/PSConstants.h"
#include "glitch/collada/animation_track/CWeightEx.h"
#include "glitch/collada/animation_track/CApplicatorInfo.h"
#include "functions.h"
#include "globals.h"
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
glitch::collada::animation_track::CWeightEx glitch::collada::animation_track::CWeightEx::s_Instance;

void glitch::collada::animation_track::CWeightEx::applyBlendedValue(void *data, float *value, int value2, void *data2, glitch::collada::animation_track::CApplicatorInfo *applicatorInfo) const
{
    int i;
    *static_cast<unsigned int *>(data2) = 0;
    for (i = 0; i < value2; i = i + 1) {
        *static_cast<float *>(data2) = static_cast<float *>(data)[i] * value[i] + *static_cast<float *>(data2);
    }
}

void glitch::collada::animation_track::CWeightEx::getAddedValue(void *data, float *value, int value2, void *data2) const
{
    int i;
    *static_cast<unsigned int *>(data2) = 0;
    for (i = 0; i < value2; i = i + 1) {
        *static_cast<float *>(data2) = static_cast<float *>(data)[i] * value[i] + *static_cast<float *>(data2);
    }
}

namespace glitch {
namespace collada {
namespace animation_track {
CWeightEx::~CWeightEx()
{
}
}
}
}

namespace glitch {
namespace collada {
namespace animation_track {
void CWeightEx::applyValue(void *value, void *target, CApplicatorInfo *) const
{
    memcpy(target, value, getValueSize());
}
}
}
}

void glitch::collada::animation_track::CWeightEx::getKeyBasedValue(const glitch::collada::SAnimationAccessor &animationAccessor, int value, int value2, int value3, float value4, void *data) const
{
    getKeyBasedValueEx(animationAccessor, value2, value3, value4, data);
}

namespace glitch {
namespace collada {
namespace animation_track {
void CWeightEx::getKeyBasedValue(const SAnimationAccessor &accessor, int key, int nextKey, float ratio, void *value) const
{
    getKeyBasedValueEx(accessor, key, nextKey, ratio, value);
}
}
}
}

namespace glitch {
namespace collada {
namespace animation_track {
void CWeightEx::applyKeyBasedValue(const SAnimationAccessor &accessor, int key, int nextKey, float ratio, void *target, CApplicatorInfo *) const
{
    getKeyBasedValueEx(accessor, key, nextKey, ratio, target);
}
}
}
}

namespace glitch {
namespace collada {
namespace animation_track {
void CWeightEx::getKeyBasedValueEx(const SAnimationAccessor &accessor, int baseKey, int key, void *value)
{
    const float *keys = getKeys(accessor);
    *static_cast<float *>(value) = keys[key] - keys[baseKey];
}
}
}
}

void glitch::collada::animation_track::CWeightEx::getKeyBasedValue(const glitch::collada::SAnimationAccessor &animationAccessor, int value, void *data) const
{
    getKeyBasedValueEx(animationAccessor, value, data);
}

void glitch::collada::animation_track::CWeightEx::getKeyBasedValue(const glitch::collada::SAnimationAccessor &animationAccessor, int value, int value2, void *data) const
{
    getKeyBasedValueEx(animationAccessor, value2, data);
}

void glitch::collada::animation_track::CWeightEx::applyKeyBasedValue(const glitch::collada::SAnimationAccessor &animationAccessor, int value, void *data, glitch::collada::animation_track::CApplicatorInfo *applicatorInfo) const
{
    getKeyBasedValueEx(animationAccessor, value, data);
}

namespace glitch {
namespace collada {
namespace animation_track {
void CWeightEx::getKeyBasedValueEx(const SAnimationAccessor &accessor, int key, int nextKey, float ratio, void *value)
{
    const float *keys = getKeys(accessor);
    *static_cast<float *>(value) = keys[key] + (keys[nextKey] - keys[key]) * ratio;
}
}
}
}

void glitch::collada::animation_track::CWeightEx::applyKeyBasedValue(const glitch::collada::SAnimationAccessor &animationAccessor, int value, int value2, void *data, glitch::collada::animation_track::CApplicatorInfo *applicatorInfo) const
{
    getKeyBasedValueEx(animationAccessor, value, value2, data);
}

namespace glitch {
namespace collada {
namespace animation_track {
void CWeightEx::getKeyBasedValueEx(const SAnimationAccessor &accessor, int key, void *value)
{
    memcpy(value, getKeys(accessor) + key, sizeof(float));
}
}
}
}

namespace glitch {
namespace collada {
namespace animation_track {
void CWeightEx::applyAddedValue(void *values, float *weights, int count, void *result) const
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
void CWeightEx::getBlendedValue(void *values, float *weights, int count, void *result) const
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

void glitch::collada::animation_track::CWeightEx::getIdentityValue(void *data) const
{
    *static_cast<unsigned int *>(data) = 0;
}

int glitch::collada::animation_track::CWeightEx::getValueSize() const
{
    return 4;
}
