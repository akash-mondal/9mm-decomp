#include "glitch/ps/PSConstants.h"
#include "game/FingerSlideTrace.h"
#include "glitch/IDevice.h"
#include "glitch/core/position2d.h"
#include "glitch/core/rect.h"
#include "glitch/video/C2DDriver.h"
#include "glitch/video/CNullDriver.h"
#include "glitch/video/CTextureManager.h"
#include "glitch/video/ITexture.h"

extern glitch::IDevice *g_device;
extern float GetDeviceScaleFactor();
extern "C" void DequePopFrontAuxRaw(void *);
#pragma redefine_extname DequePopFrontAuxRaw __ZNSt5dequeIN6glitch4core10position2dIiEESaIS3_EE16_M_pop_front_auxEv

typedef std::deque<glitch::core::position2d<int> > PositionDeque;
static_assert(sizeof(glitch::core::position2d<int>) == 8, "position2d size");

struct PositionDequeAccess : PositionDeque {
    using PositionDeque::_M_impl;
};
static_assert(__builtin_offsetof(FingerSlideTrace, m_unk_C) == 0xC, "deque offset");
static_assert(__builtin_offsetof(PositionDequeAccess, _M_impl._M_start._M_cur) == 8, "start offset");
static_assert(__builtin_offsetof(PositionDequeAccess, _M_impl._M_start._M_last) == 16, "last offset");
static_assert(__builtin_offsetof(PositionDequeAccess, _M_impl._M_finish._M_cur) == 24, "finish offset");

void FingerSlideTrace::Reset()
{
    m_unk_C.clear();
    m_fadingOut = false;
}

FingerSlideTrace::FingerSlideTrace()
    : m_unk_0(10)
    , m_fadingOut(false)
    , m_unk_8()
    , m_unk_C()
{
    m_unk_8 = g_device->m_nullDriver->m_textureManager->getTexture("spot.tga", 0);
}

static inline std::deque<glitch::core::position2d<int> >::iterator EndMinusOne(std::deque<glitch::core::position2d<int> > &d)
{
    std::deque<glitch::core::position2d<int> >::iterator e = d.end();
    --e;
    return e;
}

void FingerSlideTrace::Draw()
{
    if (m_unk_C.empty())
        return;

    int color = 3;
    for (std::deque<glitch::core::position2d<int> >::iterator current = m_unk_C.begin();
         current != EndMinusOne(m_unk_C);
         ++current)
    {
        std::deque<glitch::core::position2d<int> >::iterator next = current + 1;
        DrawLine(current->X, current->Y, color, next->X, next->Y, color);
        ++color;
    }
}

void FingerSlideTrace::DrawCircle(float radius, int x, int y)
{
    glitch::video::IVideoDriver *driver = g_device->m_nullDriver;
    glitch::core::recti source;
    source.UpperLeftCorner.X = 0;
    source.UpperLeftCorner.Y = 0;
    source.LowerRightCorner.X = 0x20;
    source.LowerRightCorner.Y = 0x20;
    float diameter = radius + radius;
    float verticalScale = GetDeviceScaleFactor();
    float horizontalScale = GetDeviceScaleFactor();
    float topScale = GetDeviceScaleFactor();
    int top = static_cast<int>((static_cast<float>(y) - radius) * topScale);
    float leftScale = GetDeviceScaleFactor();
    int left = static_cast<int>((static_cast<float>(x) - radius) * leftScale);

    glitch::core::recti destination;
    destination.UpperLeftCorner.X = left;
    destination.UpperLeftCorner.Y = top;
    destination.LowerRightCorner.X = left + static_cast<int>(diameter * horizontalScale);
    destination.LowerRightCorner.Y = top + static_cast<int>(diameter * verticalScale);

    glitch::video::C2DDriver::draw2DImage(
        driver, m_unk_8, destination, source, 0, 0, true);
}

void FingerSlideTrace::SetFadingOut(bool fadingOut)
{
    m_fadingOut = fadingOut;
}

DEFINED_IN_HEADER(FingerSlideTrace::~FingerSlideTrace() {})
