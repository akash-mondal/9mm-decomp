#include "glitch/collada/animation_track/CTextureTransformEx.h"
#include "functions.h"
#include "globals.h"

void glitch::collada::animation_track::CTextureTransformEx::applyAddedValue(void *data, float *value, int value2, void *data2) const
{
    applyBlendedValueEx(data, value, value2, data2);
}
