#include "glitch/collada/animation_track/CVisibilityEx.h"
#include "functions.h"
#include "globals.h"
#include "glitch/collada/SAnimationAccessor.h"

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

glitch::collada::animation_track::CVisibilityEx glitch::collada::animation_track::CVisibilityEx::s_Instance;
