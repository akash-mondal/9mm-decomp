#define NO_DYNAMIC_LIGHT_BODY
#include "glitch/ps/PSConstants.h"
#include "glitch/collada/animation_track/CVector3dEx.h"
#include "functions.h"
#include "globals.h"
#include "glitch/collada/SAnimationAccessor.h"
#include "glitch/collada/animation_track/CApplicatorInfo.h"

int glitch::collada::animation_track::CVector3dEx::getValueSize() const
{
    return 0xc;
}

void glitch::collada::animation_track::CVector3dEx::getKeyBasedValue(const glitch::collada::SAnimationAccessor &animationAccessor, int value, int value2, void *data) const
{
    getKeyBasedValueEx(animationAccessor, value, value2, data);
}

void glitch::collada::animation_track::CVector3dEx::getBlendedValue(void *data, float *value, int value2, void *data2) const
{
    getBlendedValueEx(data, value, value2, data2);
}

void glitch::collada::animation_track::CVector3dEx::getAddedValue(void *data, float *value, int value2, void *data2) const
{
    getAddedValueEx(data, value, value2, data2);
}

void glitch::collada::animation_track::CVector3dEx::getKeyBasedValueEx(const glitch::collada::SAnimationAccessor &animationAccessor, int value, void *data)
{
    unsigned int *items = reinterpret_cast<unsigned int *>(value * 0xc + reinterpret_cast<int>(animationAccessor.getOutput(0).m_data));
    *static_cast<unsigned int *>(data) = *items;
    static_cast<unsigned int *>(data)[1] = items[1];
    static_cast<unsigned int *>(data)[2] = items[2];
}

void glitch::collada::animation_track::CVector3dEx::getKeyBasedValue(const glitch::collada::SAnimationAccessor &animationAccessor, int value, int value2, int value3, float value4, void *data) const
{
    getKeyBasedValueEx(animationAccessor, value, value2, value3, value4, data);
}

void glitch::collada::animation_track::CVector3dEx::getBlendedValue(void *data, float *value, int value2, void *data2, float value3) const
{
    getBlendedValueEx(data, value, value2, data2, value3);
}

glitch::collada::animation_track::CVector3dEx glitch::collada::animation_track::CVector3dEx::s_Instance;

void glitch::collada::animation_track::CVector3dEx::applyValue(void *data, void *data2, glitch::collada::animation_track::CApplicatorInfo *applicatorInfo) const
{
    memcpy(data2, data, getValueSize());
}

glitch::collada::animation_track::CVector3dEx::~CVector3dEx()
{
}

struct SVec3Tmp { float x; float y; float z; };

void glitch::collada::animation_track::CVector3dEx::getAddedValueEx(void *data, float *value, int value2, void *data2)
{
    SVec3Tmp *v = static_cast<SVec3Tmp *>(data);
    int i = 0;
    float z = 0.0f;
    float y = 0.0f;
    float x = 0.0f;
    for (; i < value2; i = i + 1) {
        x = value[i] * v[i].x + x;
        y = value[i] * v[i].y + y;
        z = value[i] * v[i].z + z;
    }
    static_cast<float *>(data2)[0] = x;
    static_cast<float *>(data2)[1] = y;
    static_cast<float *>(data2)[2] = z;
}
