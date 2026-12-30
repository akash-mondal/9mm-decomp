#include "glitch/ps/PSConstants.h"
#include "game/Circle.h"
#include "glitch/IDevice.h"
#include "glitch/core/vector3d.h"
#include "glitch/video/IVideoDriver.h"
#include "glitch/video/SColor.h"
#include <cmath>

extern glitch::IDevice *g_device;

static const float kPiFloat = 3.1415927f;
static const double kTwoPiDouble = 6.283185307179586;

void Circle::Draw(const glitch::core::vector3df &refDir, float angle)
{
    glitch::video::IVideoDriver *driver = reinterpret_cast<glitch::video::IVideoDriver *>(g_device->m_nullDriver);

    glitch::core::vector3df normal(m_unk_C, m_unk_10, m_unk_14);
    glitch::core::vector3df center(m_unk_0, m_unk_4, m_unk_8);

    glitch::core::vector3df side(
        normal.Y * refDir.Z - refDir.Y * normal.Z,
        refDir.X * normal.Z - refDir.Z * normal.X,
        refDir.Y * normal.X - refDir.X * normal.Y);
    side.normalize();

    glitch::core::vector3df up(
        side.Y * normal.Z - side.Z * normal.Y,
        side.Z * normal.X - normal.Z * side.X,
        side.X * normal.Y - normal.X * side.Y);
    up.normalize();

    int segments = static_cast<int>(angle / (kPiFloat / 20.0f)) + 1;
    double angleD = static_cast<double>(angle);
    float sinVal = static_cast<float>(static_cast<double>(m_unk_28) * std::sin(angleD));
    float cosVal = static_cast<float>(static_cast<double>(m_unk_24) * std::cos(angleD));

    glitch::core::vector3df prevPoint(
        side.X * sinVal + cosVal * up.X + center.X,
        side.Y * sinVal + up.Y * cosVal + center.Y,
        side.Z * sinVal + up.Z * cosVal + center.Z);

    glitch::video::SColor white;
    white.Red = 0xff;
    white.Green = 0xff;
    white.Blue = 0xff;
    white.Alpha = 0xff;

    if (angleD != kTwoPiDouble) {
        driver->draw3DLine(prevPoint, center, white);
    }

    float totalSegs = static_cast<float>(segments);
    while (--segments >= 0) {
        double stepAngle = static_cast<double>((static_cast<float>(segments) * angle) / totalSegs);
        float s = static_cast<float>(static_cast<double>(m_unk_28) * std::sin(stepAngle));
        float c = static_cast<float>(static_cast<double>(m_unk_24) * std::cos(stepAngle));
        glitch::core::vector3df curPoint(
            side.X * s + c * up.X + center.X,
            side.Y * s + up.Y * c + center.Y,
            side.Z * s + up.Z * c + center.Z);
        driver->draw3DLine(prevPoint, curPoint, white);
        prevPoint = curPoint;
    }

    if (angleD != kTwoPiDouble) {
        driver->draw3DLine(prevPoint, center, white);
    }
}
