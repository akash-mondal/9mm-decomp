#include "glitch/core/quaternion.h"
#include "functions.h"
#include "globals.h"

glitch::core::quaternion &glitch::core::quaternion::normalize()
{
    float amount = X;
    float amount2 = Y;
    float amount3 = Z;
    float amount4 = W;
    float amount5 = amount * amount + amount2 * amount2 + amount3 * amount3 + amount4 * amount4;
    if (amount5 == 1.0f) {
        return *this;
    }
    float amount6 = 1.0f / sqrtf(amount5);
    X = amount * amount6;
    Y = amount2 * amount6;
    Z = amount3 * amount6;
    W = amount4 * amount6;
    return *this;
}
