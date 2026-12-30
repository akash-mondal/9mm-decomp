#include "glitch/collada/CAnimationTrackEx.h"
#include "functions.h"
#include "globals.h"

void glitch::collada::CAnimationTrackEx::retrieveValue(void *data, void *data2) const
{
    memcpy(data2, data, getValueSize());
}
