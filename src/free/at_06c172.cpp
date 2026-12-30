#include "functions.h"
#include "globals.h"

float LinearUpFlatDown(float value, float value2, float value3, float value4, float value5)
{
    if (value < value2) {
        return 0.0f;
    }
    if (value < value3) {
        value = value - value2;
        value3 = value3 - value2;
    } else {
        if (value < value4) {
            return 1.0f;
        }
        if (!(value < value5)) {
            return 0.0f;
        }
        value = value5 - value;
        value3 = value5 - value4;
    }
    return value / value3;
}
