// Dungeon Hunter 2 reconstruction: github.com/AdamCelermajer/DH_sc
#include "glitch/collada/animation_track/CVector3dEx.h"
#include "glitch/collada/SAnimationAccessor.h"
#include "glitch/core/vector3d.h"
#include "glitch/core/irrMath.h"
#include "functions.h"

namespace glitch { namespace collada { namespace animation_track {

static inline const core::vector3df *getKeys(const SAnimationAccessor &accessor)
{
    return static_cast<const core::vector3df *>(accessor.getOutput(0).m_data);
}

void CVector3dEx::getBlendedValueEx(void *values, float *weights, int count, void *result)
{
    const core::vector3df *source = static_cast<const core::vector3df *>(values);
    core::vector3df *target = static_cast<core::vector3df *>(result);
    if (count >= 3) {
        core::vector3df value = source[0];
        float total = weights[0];
        for (int i = 1; i < count; ++i) {
            total += weights[i];
            value = core::lerp(value, source[i], weights[i] / total);
        }
        *target = value;
    } else if (count == 2) {
        *target = core::lerp(source[0], source[1], weights[1] / (weights[1] + weights[0]));
    } else if (count == 1) {
        *target = source[0];
    }
}

void CVector3dEx::getBlendedValueEx(void *values, float *weights, int count, void *result, float ratio)
{
    core::vector3df value(0.0f, 0.0f, 0.0f);
    getBlendedValueEx(values, weights, count, &value);
    core::vector3df *target = static_cast<core::vector3df *>(result);
    *target = value * ratio + *target * (1.0f - ratio);
}

void CVector3dEx::getKeyBasedValueEx(const SAnimationAccessor &accessor, int baseKey, int key, void *result)
{
    const core::vector3df *keys = getKeys(accessor);
    core::vector3df v = keys[key];
    *static_cast<core::vector3df *>(result) = v - keys[baseKey];
}

void CVector3dEx::getKeyBasedValueEx(const SAnimationAccessor &accessor, int baseKey, int key, int nextKey, float ratio, void *result)
{
    const core::vector3df *keys = getKeys(accessor);
    const core::vector3df from = keys[key];
    const core::vector3df to = keys[nextKey];
    *static_cast<core::vector3df *>(result) = core::lerp(from, to, ratio) - keys[baseKey];
}

void CVector3dEx::getKeyBasedValueEx(const SAnimationAccessor &accessor, int key, void *result, float ratio)
{
    core::vector3df value(0.0f, 0.0f, 0.0f);
    getKeyBasedValueEx(accessor, key, &value);
    core::vector3df *target = static_cast<core::vector3df *>(result);
    *target = value * ratio + *target * (1.0f - ratio);
}

void CVector3dEx::getKeyBasedValueEx(const SAnimationAccessor &accessor, int key, int nextKey, float ratio, void *result)
{
    const core::vector3df *keys = getKeys(accessor);
    *static_cast<core::vector3df *>(result) = core::lerp(keys[key], keys[nextKey], ratio);
}

void CVector3dEx::getKeyBasedValueEx(const SAnimationAccessor &accessor, int key, int nextKey, float ratio, void *result, float weight)
{
    core::vector3df value(0.0f, 0.0f, 0.0f);
    getKeyBasedValueEx(accessor, key, nextKey, ratio, &value);
    core::vector3df *target = static_cast<core::vector3df *>(result);
    *target = value * weight + *target * (1.0f - weight);
}

}}}
