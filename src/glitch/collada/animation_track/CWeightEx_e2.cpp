#include "glitch/collada/animation_track/CWeightEx.h"
#include "glitch/collada/animation_track/CApplicatorInfo.h"
#include "functions.h"
#include "globals.h"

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

glitch::collada::animation_track::CWeightEx::~CWeightEx()
{
}
