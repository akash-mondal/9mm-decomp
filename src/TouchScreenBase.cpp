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

void TouchScreenBase::setRect(const glitch::core::rect<short> &rect)
{
    m_rect = rect;
}

void TouchScreenBase::touchEnded(const glitch::core::position2d<short> &touch, long touchId)
{
    EvTouchScreenPress event(touch.X, touch.Y, touchId, false);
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
    if (!m_rect.isPointInside(touch))
        return;

    EvTouchScreenPress event(touch.X, touch.Y, touchId, true);
    GlobalEventManager::GetInstance()->raiseSync(event);

    if (Application::GetInstance()->m_gxStateStack.CurrentState())
    {
        TouchScreenBase *selected = 0;
        for (std::list<TouchScreenBase *>::iterator it = Application::GetInstance()->m_gxStateStack.CurrentState()->m_unk_4.begin();
             it != Application::GetInstance()->m_gxStateStack.CurrentState()->m_unk_4.end(); ++it)
        {
            if ((*it)->IsTouchInside(touch))
            {
                if (!selected || selected->m_unk_4 < (*it)->m_unk_4)
                {
                    if ((*it)->AllowBackgroundTouch())
                        (*it)->touchBegan(touch, touchId);
                    else
                        selected = *it;
                }
            }
        }
        if (selected)
            selected->touchBegan(touch, touchId);
    }
}

void TouchScreenBase::touchCancelled(const glitch::core::position2d<short> &touch, long touchId)
{
    EvTouchScreenPress event(touch.X, touch.Y, touchId, false);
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
    return m_rect.isPointInside(touch);
}

void TouchScreenBase::touchMoved(const glitch::core::position2d<short> &touch, long touchId)
{
    EvTouchScreenMove event(touch.X, touch.Y, touchId);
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
    m_unk_4 = priority;
    m_unk_10 = false;
}
