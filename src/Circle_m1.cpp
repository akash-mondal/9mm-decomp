#include "glitch/ps/PSConstants.h"
#include "game/Circle.h"
#include "glitch/IDevice.h"
#include "glitch/core/vector3d.h"
#include "glitch/video/IVideoDriver.h"
#include "glitch/video/SColor.h"
#include <cmath>

extern glitch::IDevice *g_device;

static const float SEGMENT_ANGLE = 3.1415927f / 20.0f;
static const double FULL_CIRCLE = 6.283185307179586;

// Draws the arc around the centre; an arc that is not closed also gets its two radii.
void Circle::Draw(const glitch::core::vector3df &direction, float angle)
{
    glitch::video::IVideoDriver *driver = reinterpret_cast<glitch::video::IVideoDriver *>(g_device->m_nullDriver);

    glitch::core::vector3df side = m_unk_C.crossProduct(direction).normalize();
    glitch::core::vector3df front = side.crossProduct(m_unk_C).normalize();
    const int segments = static_cast<int>(angle / SEGMENT_ANGLE) + 1;

    float sine = m_unk_28 * sin(static_cast<double>(angle));
    float cosine = m_unk_24 * cos(static_cast<double>(angle));
    glitch::core::vector3df previous = front * cosine + side * sine + m_unk_0;
    glitch::core::vector3df current = m_unk_0;
    if (angle != FULL_CIRCLE) {
        driver->draw3DLine(previous, current, glitch::video::SColor(0xff, 0xff, 0xff, 0xff));
    }

    for (int i = segments - 1; i >= 0; --i) {
        const float segmentAngle = i * angle / segments;
        const float segmentSine = m_unk_28 * sin(static_cast<double>(segmentAngle));
        const float segmentCosine = m_unk_24 * cos(static_cast<double>(segmentAngle));
        current = front * segmentCosine + side * segmentSine + m_unk_0;
        driver->draw3DLine(previous, current, glitch::video::SColor(0xff, 0xff, 0xff, 0xff));
        previous = current;
    }

    if (angle != FULL_CIRCLE) {
        current = m_unk_0;
        driver->draw3DLine(previous, current, glitch::video::SColor(0xff, 0xff, 0xff, 0xff));
    }
}
