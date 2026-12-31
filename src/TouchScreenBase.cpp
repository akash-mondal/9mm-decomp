#include "game/EvTouchScreenMove.h"
#include "game/EvTouchScreenPress.h"
#include "game/TouchScreenBase.h"
#include "game/Application.h"
#include "game/GlobalEventManager.h"
#include "game/gxGameState.h"
#include "glitch/core/position2d.h"
#include "glitch/core/rect.h"
#include "functions.h"
#include "globals.h"

int EvTouchScreenMove::GetSize() const
{
    return 16;
}

int EvTouchScreenPress::GetSize() const
{
    return 0x14;
}

bool TouchScreenBase::AllowBackgroundTouch()
{
    return m_unk_10;
}

void TouchScreenBase::ResetTouch()
{
}

void TouchScreenBase::setRect(const glitch::core::rect<short> &a1)
{
    m_rect = *reinterpret_cast<const short *>(&a1);
    m_unk_A = reinterpret_cast<const short *>(&a1)[1];
    m_unk_C = reinterpret_cast<const short *>(&a1)[2];
    m_unk_E = reinterpret_cast<const short *>(&a1)[3];
}

void TouchScreenBase::touchEnded(const glitch::core::position2d<short> &touch, long touchId)
{
    EvTouchScreenPress event;
    event.m_unk_4 = EVENT_TOUCH_PRESS;
    event.m_x = touch.X;
    event.m_y = touch.Y;
    event.m_touchId = touchId;
    event.m_isPressed = false;
    GlobalEventManager::GetInstance()->raiseSync(event);

    if (Application::GetInstance()->m_gxStateStack.CurrentState())
    {
        for (std::list<TouchScreenBase *>::iterator it = Application::GetInstance()->m_gxStateStack.CurrentState()->m_unk_4.begin();
             it != Application::GetInstance()->m_gxStateStack.CurrentState()->m_unk_4.end(); ++it)
            (*it)->touchEnded(touch, touchId);
    }
}

void TouchScreenBase::touchBegan(const glitch::core::position2d<short> &touch, long touchId)
{
    const short x = touch.X;
    const short y = touch.Y;
    const short left = m_rect;
    const short top = m_unk_A;
    const short right = m_unk_C;
    const short bottom = m_unk_E;
    if (left > x || top > y || x > right || y > bottom)
        return;

    EvTouchScreenPress event;
    event.m_unk_4 = EVENT_TOUCH_PRESS;
    event.m_x = x;
    event.m_y = y;
    event.m_touchId = touchId;
    event.m_isPressed = true;
    GlobalEventManager::GetInstance()->raiseSync(event);

    TouchScreenBase *selected = 0;
    if (Application::GetInstance()->m_gxStateStack.CurrentState())
    {
        for (std::list<TouchScreenBase *>::iterator it = Application::GetInstance()->m_gxStateStack.CurrentState()->m_unk_4.begin();
             it != Application::GetInstance()->m_gxStateStack.CurrentState()->m_unk_4.end(); ++it)
        {
            TouchScreenBase *candidate = *it;
            if (!candidate->IsTouchInside(touch))
                continue;
            if (selected && selected->m_unk_4 >= candidate->m_unk_4)
                continue;
            if (!candidate->AllowBackgroundTouch())
            {
                selected = candidate;
                continue;
            }
            candidate->touchBegan(touch, touchId);
        }
    }

    if (selected)
        selected->touchBegan(touch, touchId);
}

void TouchScreenBase::touchCancelled(const glitch::core::position2d<short> &touch, long touchId)
{
    EvTouchScreenPress event;
    event.m_unk_4 = EVENT_TOUCH_PRESS;
    event.m_x = touch.X;
    event.m_y = touch.Y;
    event.m_touchId = touchId;
    event.m_isPressed = false;
    GlobalEventManager::GetInstance()->raiseSync(event);

    if (Application::GetInstance()->m_gxStateStack.CurrentState())
    {
        for (std::list<TouchScreenBase *>::iterator it = Application::GetInstance()->m_gxStateStack.CurrentState()->m_unk_4.begin();
             it != Application::GetInstance()->m_gxStateStack.CurrentState()->m_unk_4.end(); ++it)
            (*it)->touchCancelled(touch, touchId);
    }
}

bool TouchScreenBase::IsTouchInside(const glitch::core::position2d<short> &touch)
{
    return m_rect <= touch.X && m_unk_A <= touch.Y && touch.X <= m_unk_C && touch.Y <= m_unk_E;
}

void TouchScreenBase::touchMoved(const glitch::core::position2d<short> &touch, long touchId)
{
    EvTouchScreenMove event;
    event.m_unk_4 = EVENT_TOUCH_MOVE;
    event.m_x = touch.X;
    event.m_y = touch.Y;
    event.m_touchId = touchId;
    GlobalEventManager::GetInstance()->raiseSync(event);

    if (Application::GetInstance()->m_gxStateStack.CurrentState())
    {
        for (std::list<TouchScreenBase *>::iterator it = Application::GetInstance()->m_gxStateStack.CurrentState()->m_unk_4.begin();
             it != Application::GetInstance()->m_gxStateStack.CurrentState()->m_unk_4.end(); ++it)
            (*it)->touchMoved(touch, touchId);
    }
}

TouchScreenBase::~TouchScreenBase()
{
}

void TouchScreenBase::update(float)
{
}

TouchScreenBase::TouchScreenBase(E_TouchPriority priority)
{
    m_rect = 0;
    m_unk_A = 0;
    m_unk_C = 0;
    m_unk_E = 0;
    m_unk_4 = priority;
    m_unk_10 = false;
}
