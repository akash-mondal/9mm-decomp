// glitch/video/SColor.cpp
#include "glitch/video/SColor.h"
#include "glitch/core/irrMath.h"

namespace glitch {
namespace video {

SColor SColor::getInterpolated(const SColor &other, float d) const
{
    const float inv = 1.0f - core::clamp(d, 0.0f, 1.0f);
    return SColor(core::clamp(core::lerp<float>(Alpha, other.Alpha, inv), 0.0f, 255.0f), core::clamp(core::lerp<float>(Red, other.Red, inv), 0.0f, 255.0f), core::clamp(core::lerp<float>(Green, other.Green, inv), 0.0f, 255.0f), core::clamp(core::lerp<float>(Blue, other.Blue, inv), 0.0f, 255.0f));
}

}
}
