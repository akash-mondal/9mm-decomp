#define NO_DYNAMIC_LIGHT_BODY
#include "glitch/ps/PSConstants.h"
#include "glitch/collada/animation_track/CVisibilityEx.h"
#include "functions.h"
#include "globals.h"
#include "glitch/collada/SAnimationAccessor.h"
#include "glitch/scene/ISceneNode.h"

namespace glitch { namespace collada { namespace animation_track {

namespace {
template<int Components>
inline void copyKey(const float *source, float *target)
{
    for (int i = 0; i < Components; ++i)
        target[i] = source[i];
}

const float *getKeys(const SAnimationAccessor &accessor)
{
    const SAnimationAccessor::SOutput &output = accessor.getOutput(0);
    return static_cast<const float *>(output.m_data);
}
}

}}}

int glitch::collada::animation_track::CVisibilityEx::getValueSize() const
{
    return 4;
}

void glitch::collada::animation_track::CVisibilityEx::getKeyBasedValue(const glitch::collada::SAnimationAccessor &animationAccessor, int value, void *data) const
{
    getKeyBasedValueEx(animationAccessor, value, data);
}

void glitch::collada::animation_track::CVisibilityEx::retrieveValue(void *data, void *data2) const
{
    *static_cast<unsigned char *>(data2) = static_cast<unsigned char *>(data)[0x108] & 1;
}

void glitch::collada::animation_track::CVisibilityEx::getKeyBasedValue(const glitch::collada::SAnimationAccessor &animationAccessor, int value, int value2, void *data) const
{
    getKeyBasedValueEx(animationAccessor, value2, data);
}

void glitch::collada::animation_track::CVisibilityEx::getIdentityValue(void *data) const
{
    *static_cast<unsigned int *>(data) = 1;
}

void glitch::collada::animation_track::CVisibilityEx::getKeyBasedValue(const glitch::collada::SAnimationAccessor &animationAccessor, int value, int value2, float value3, void *data) const
{
    getKeyBasedValueEx(animationAccessor, value, value2, value3, data);
}

void glitch::collada::animation_track::CVisibilityEx::getKeyBasedValue(const glitch::collada::SAnimationAccessor &animationAccessor, int value, int value2, int value3, float value4, void *data) const
{
    getKeyBasedValueEx(animationAccessor, value2, value3, value4, data);
}

void glitch::collada::animation_track::CVisibilityEx::getAddedValue(void *data, float *value, int value2, void *data2) const
{
    int i;
    *static_cast<unsigned int *>(data2) = 0;
    for (i = 0; i < value2; i = i + 1) {
        if (value[i] != 0.0f && static_cast<int *>(data)[i] == 1) {
            *static_cast<unsigned int *>(data2) = 1;
            break;
        }
    }
}

void glitch::collada::animation_track::CVisibilityEx::getBlendedValue(void *data, float *value, int value2, void *data2) const
{
    int i;
    *static_cast<unsigned int *>(data2) = 1;
    for (i = 0; i < value2; i = i + 1) {
        if (value[i] != 0.0f && !static_cast<int *>(data)[i]) {
            *static_cast<unsigned int *>(data2) = 0;
            break;
        }
    }
}

namespace glitch { namespace collada { namespace animation_track {

void CVisibilityEx::applyKeyBasedValueEx(const SAnimationAccessor &accessor, int key, int, float, void *target, CApplicatorInfo *)
{
    const float visibility = getKeys(accessor)[key];
    static_cast<scene::ISceneNode *>(target)->setVisible(visibility >= 1.0f);
}

void CVisibilityEx::applyKeyBasedValueEx(const SAnimationAccessor &accessor, int key, void *target, CApplicatorInfo *)
{
    float visibility;
    copyKey<1>(getKeys(accessor) + key, &visibility);
    static_cast<scene::ISceneNode *>(target)->setVisible(visibility >= 1.0f);
}

void CVisibilityEx::applyValue(void *value, void *target, CApplicatorInfo *) const
{
    static_cast<scene::ISceneNode *>(target)->setVisible(*static_cast<const bool *>(value));
}

void CVisibilityEx::applyBlendedValueEx(void *values, float *weights, int count, void *target)
{
    scene::ISceneNode *node = static_cast<scene::ISceneNode *>(target);
    const int *visible = static_cast<const int *>(values);
    node->setVisible(true);
    for (int i = 0; i < count; ++i) {
        if (weights[i] != 0.0f && !visible[i]) {
            node->setVisible(false);
            return;
        }
    }
}

void CVisibilityEx::applyAddedValueEx(void *values, float *weights, int count, void *target)
{
    scene::ISceneNode *node = static_cast<scene::ISceneNode *>(target);
    const int *visible = static_cast<const int *>(values);
    node->setVisible(false);
    for (int i = 0; i < count; ++i) {
        if (weights[i] != 0.0f && !visible[i]) {
            node->setVisible(true);
            return;
        }
    }
}

CVisibilityEx::~CVisibilityEx()
{
}

void CVisibilityEx::getKeyBasedValueEx(const SAnimationAccessor &accessor, int key, int, float, void *value)
{
    float visibility;
    memcpy(&visibility, getKeys(accessor) + key, sizeof(float));
    *static_cast<int *>(value) = visibility >= 1.0f;
}

void CVisibilityEx::getKeyBasedValueEx(const SAnimationAccessor &accessor, int key, void *value)
{
    float visibility;
    memcpy(&visibility, getKeys(accessor) + key, sizeof(float));
    *static_cast<int *>(value) = visibility >= 1.0f;
}

}}}

glitch::collada::animation_track::CVisibilityEx glitch::collada::animation_track::CVisibilityEx::s_Instance;
