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

template <>
PositionDeque::~deque() __attribute__((noinline));
template <>
void PositionDeque::_M_destroy_data_aux(iterator, iterator) __attribute__((noinline));
template <>
void PositionDeque::_M_erase_at_end(iterator) __attribute__((noinline));

FingerSlideTrace::~FingerSlideTrace()
{
}

void FingerSlideTrace::SetFadingOut(bool fadingOut)
{
    m_fadingOut = fadingOut;
}

void FingerSlideTrace::DrawCircle(float radius, int x, int y)
{
    glitch::video::IVideoDriver *driver = g_device->m_nullDriver;
    glitch::core::recti source;
    source.m_unk_0 = 0;
    source.m_unk_4 = 0;
    source.m_unk_8 = 0x20;
    source.m_unk_C = 0x20;
    float diameter = radius + radius;
    float verticalScale = GetDeviceScaleFactor();
    float horizontalScale = GetDeviceScaleFactor();
    int top = static_cast<int>((static_cast<float>(y) - radius) * GetDeviceScaleFactor());
    int left = static_cast<int>((static_cast<float>(x) - radius) * GetDeviceScaleFactor());

    glitch::core::recti destination;
    destination.m_unk_0 = left;
    destination.m_unk_4 = top;
    destination.m_unk_8 = left + static_cast<int>(diameter * horizontalScale);
    destination.m_unk_C = top + static_cast<int>(diameter * verticalScale);

    glitch::video::C2DDriver::draw2DImage(
        driver, m_unk_8, destination, source, 0, 0, true);
}

void FingerSlideTrace::Draw()
{
    if (m_unk_C.empty())
        return;

    int color = 3;
    for (std::deque<glitch::core::position2d<int> >::iterator current = m_unk_C.begin();
         current != m_unk_C.end() - 1;
         ++current)
    {
        std::deque<glitch::core::position2d<int> >::iterator next = current + 1;
        DrawLine(current->X, current->Y, color, next->X, next->Y, color);
        ++color;
    }
}

void FingerSlideTrace::Update(int)
{
    if (!m_fadingOut)
        return;

    PositionDequeAccess &deque = static_cast<PositionDequeAccess &>(m_unk_C);
    glitch::core::position2d<int> *current = deque._M_impl._M_start._M_cur;
    if (deque._M_impl._M_finish._M_cur == current)
        return;

    if (current == deque._M_impl._M_start._M_last - 1) {
        DequePopFrontAuxRaw(&m_unk_C);
        return;
    }

    deque._M_impl._M_start._M_cur = current + 1;
}

FingerSlideTrace::FingerSlideTrace()
    : m_unk_0(10)
    , m_fadingOut(false)
    , m_unk_8()
    , m_unk_C()
{
    m_unk_8 = g_device->m_nullDriver->m_textureManager->getTexture("spot.tga", 0);
}

void FingerSlideTrace::Reset()
{
    m_unk_C.clear();
    m_fadingOut = false;
}
