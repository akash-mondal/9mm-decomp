#include "glitch/ps/PSConstants.h"
#include "game/FlashEventManager.h"
#include "game/Application.h"
#include "game/EvKeyboard.h"
#include "game/EvMouseMove.h"
#include "game/EvTouchScreenMove.h"
#include "game/EvTouchScreenPress.h"
#include "game/FlashArrowMenu.h"
#include "game/FlashEventableObject.h"
#include "game/FlashManager.h"
#include "game/IEvent.h"
#include "game/MenuState.h"
#include "game/SEventInfo.h"
#include "game/gxGameState.h"

float GetDeviceScaleFactor();

struct FlashEventStorage {
    char m_unk_0[0x40];
    const EventManager *m_unk_40;
};

void FlashEventManager::Update()
{
    int eventCount = m_unk_14.size();
    for (int index = 0; index < eventCount; ++index) {
        if (static_cast<unsigned int>(index) >= m_unk_14.size()) {
            break;
        }

        FlashEventStorage *event =
            reinterpret_cast<FlashEventStorage *>(&m_unk_14[index]);
        ProcessEventAsync(reinterpret_cast<const IEvent *>(event), event->m_unk_40);
    }
    m_unk_14.clear();

    std::list<SEventInfo>::iterator event = m_unk_C.begin();
    while (m_unk_C.end() != event) {
        if (m_menuState) {
            m_menuState->HandleEvent(*event);
            if (!m_unk_C.size()) {
                break;
            }
        }

        if (event->m_unk_8) {
            event->m_unk_8 = false;
        }

        if (event->m_unk_C == 2) {
            event = m_unk_C.erase(event);
        } else {
            ++event;
        }
    }

    std::list<FlashEventableObject *>::iterator object = m_unk_4.begin();
    while (object != m_unk_4.end()) {
        (*object)->Update();
        ++object;
    }
}

FlashEventManager::~FlashEventManager()
{
}

void FlashEventManager::RemoveAllObjects()
{
    m_unk_4.clear();
}

void FlashEventManager::OnInterrupt(bool)
{
    ClearAllEvents();

    for (std::list<FlashEventableObject *>::iterator object = m_unk_4.begin();
         object != std::list<FlashEventableObject *>::const_iterator(m_unk_4.end()); ++object) {
        FlashEventableObject *eventObject = *object;
        if (eventObject->m_unk_4 != FlashEventableObject::E_STATE_1 &&
            eventObject->m_unk_4 != FlashEventableObject::E_STATE_4) {
            eventObject->SetState(FlashEventableObject::E_STATE_0);
        }

        if (eventObject->m_unk_C == 12) {
            FlashArrowMenu *arrowMenu = static_cast<FlashArrowMenu *>(eventObject);
            arrowMenu->ResetInitialContentPos();
            arrowMenu->EndSlide(false);
        }
    }
}

void FlashEventManager::Remove(FlashEventableObject *eventObject)
{
    for (std::list<FlashEventableObject *>::iterator object = m_unk_4.begin();
         object != m_unk_4.end(); ++object) {
        if (*object == eventObject) {
            m_unk_4.erase(object);
            break;
        }
    }
}

FlashEventableObject *FlashEventManager::GetObject(int objectId)
{
    const int id = objectId;
    for (std::list<FlashEventableObject *>::iterator object = m_unk_4.begin();
         object != m_unk_4.end(); ++object) {
        FlashEventableObject *eventObject = *object;
        if (eventObject->m_unk_8 == id) {
            return eventObject;
        }
    }
    return NULL;
}

void FlashEventManager::Add(FlashEventableObject *button)
{
    if (button == NULL) {
        printf("assert %s failed(%d) %s\n", "button != NULL", 0x75,
               "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/Game/Menu/FlashEventManager.cpp");
    }
    m_unk_4.push_back(button);
}

void FlashEventManager::ClearAllEvents()
{
    m_unk_14.clear();
    m_unk_C.clear();
}

void FlashEventManager::SetMenuBehavior(FlashEventManager::MenuBehavior behavior)
{
    m_menuBehavior = behavior;
}

void FlashEventManager::SetHandler(MenuState *menuState)
{
    m_menuState = menuState;
    if (menuState) {
        menuState->SetupMenuForInput();
    }
}

FlashEventManager::FlashEventManager()
    : m_menuState(0)
    , m_menuBehavior(MENU_BEHAVIOR_0)
{
}

enum
{
    STATE_PLAYING = 1,

    OBJECT_TYPE_2 = 2,
    OBJECT_TYPE_3 = 3,
    OBJECT_TYPE_10 = 10,
    OBJECT_TYPE_17 = 17,

    OBJECT_257 = 0x101,
    OBJECT_274 = 0x112,
    OBJECT_479 = 0x1df,
    OBJECT_485 = 0x1e5,
    OBJECT_495 = 0x1ef
};

static inline bool IsUsable(const FlashEventableObject *object)
{
    return object->m_unk_4 != FlashEventableObject::E_STATE_4 && object->m_unk_4 != FlashEventableObject::E_STATE_1;
}

static inline bool IsType(const FlashEventableObject *object, int type)
{
    return object->m_unk_C == type;
}

void FlashEventManager::ProcessEventAsync(const IEvent *event, const EventManager *)
{
    SEventInfo info;

    if (event->m_unk_4 == EVENT_TOUCH_PRESS) {
        const EvTouchScreenPress *press = static_cast<const EvTouchScreenPress *>(event);
        if (press->m_isPressed) {
            for (std::list<FlashEventableObject *>::iterator object = m_unk_4.begin(); object != m_unk_4.end(); ++object) {
                if (Application::GetInstance()->m_gxStateStack.CurrentState()->isKindOf(STATE_PLAYING)
                    && FlashManager::GetInstance()->GetCurrentMenuName() == "Hud") {
                    if ((*object)->IsPointIn(press->m_x, press->m_y) && IsUsable(*object)
                        && (IsType(*object, OBJECT_TYPE_2) || IsType(*object, OBJECT_TYPE_3))) {
                        (*object)->SetState(FlashEventableObject::E_STATE_2);
                        info.m_unk_8 = true;
                        info.m_unk_C = 0;
                        info.m_unk_4 = press->m_touchId;
                        info.m_weaponSwitcher = *object;
                        info.m_unk_10 = info.m_unk_18 = press->m_x;
                        info.m_unk_14 = info.m_unk_1C = press->m_y;
                        info.m_unk_20 = (*object)->m_unk_8;
                        info.m_unk_24 = false;
                        m_unk_C.push_back(info);
                        return;
                    }
                } else {
                    if ((*object)->IsPointIn(press->m_x, press->m_y) && IsUsable(*object)) {
                        (*object)->SetState(FlashEventableObject::E_STATE_2);
                        info.m_unk_8 = true;
                        info.m_unk_C = 0;
                        info.m_unk_4 = press->m_touchId;
                        info.m_weaponSwitcher = *object;
                        info.m_unk_10 = info.m_unk_18 = press->m_x;
                        info.m_unk_14 = info.m_unk_1C = press->m_y;
                        info.m_unk_20 = (*object)->m_unk_8;
                        info.m_unk_24 = false;
                        m_unk_C.push_back(info);
                        return;
                    }
                }
            }
        } else {
            for (std::list<SEventInfo>::iterator touch = m_unk_C.begin(); touch != m_unk_C.end();) {
                if (press->m_touchId == touch->m_unk_4) {
                    touch->m_unk_C = 2;
                    touch->m_unk_18 = press->m_x;
                    touch->m_unk_1C = press->m_y;
                    const bool isInside = touch->m_weaponSwitcher->IsPointIn(press->m_x, press->m_y);
                    touch->m_unk_24 = !isInside;
                    if (IsUsable(touch->m_weaponSwitcher)) {
                        if (m_menuBehavior == MENU_BEHAVIOR_0) {
                            touch->m_weaponSwitcher->SetState(FlashEventableObject::E_STATE_3);
                        } else if (m_menuBehavior == MENU_BEHAVIOR_1) {
                            if (!isInside) {
                                const int id = touch->m_weaponSwitcher->m_unk_8;
                                if (IsType(touch->m_weaponSwitcher, OBJECT_TYPE_10) || IsType(touch->m_weaponSwitcher, OBJECT_TYPE_17) || id == OBJECT_274) {
                                    touch->m_weaponSwitcher->SetState(FlashEventableObject::E_STATE_3);
                                } else if (id == OBJECT_257 || id == OBJECT_479 || id == OBJECT_485 || id == OBJECT_495) {
                                    touch->m_weaponSwitcher->SetState(FlashEventableObject::E_STATE_3);
                                } else {
                                    touch->m_weaponSwitcher->SetState(FlashEventableObject::E_STATE_0);
                                    touch = m_unk_C.erase(touch);
                                    continue;
                                }
                            } else {
                                touch->m_weaponSwitcher->SetState(FlashEventableObject::E_STATE_3);
                            }
                        }
                    }
                }
                ++touch;
            }
        }
    } else if (event->m_unk_4 == EVENT_TOUCH_MOVE) {
        const EvTouchScreenMove *move = static_cast<const EvTouchScreenMove *>(event);
        if (m_menuBehavior == MENU_BEHAVIOR_0) {
            for (std::list<SEventInfo>::iterator touch = m_unk_C.begin(); touch != m_unk_C.end(); ++touch) {
                if (move->m_touchId == touch->m_unk_4) {
                    touch->m_unk_C = 1;
                    touch->m_unk_18 = move->m_x;
                    touch->m_unk_1C = move->m_y;
                    touch->m_unk_24 = !touch->m_weaponSwitcher->IsPointIn(touch->m_unk_18, touch->m_unk_1C);
                    break;
                }
            }
        } else if (m_menuBehavior == MENU_BEHAVIOR_1) {
            for (std::list<FlashEventableObject *>::iterator object = m_unk_4.begin(); object != m_unk_4.end(); ++object) {
                if ((*object)->IsPointIn(move->m_x, move->m_y)) {
                    if (IsUsable(*object)) {
                    (*object)->SetState(FlashEventableObject::E_STATE_2);
                    info.m_unk_8 = true;
                    info.m_unk_C = 0;
                    info.m_unk_4 = move->m_touchId;
                    info.m_weaponSwitcher = *object;
                    info.m_unk_10 = info.m_unk_18 = move->m_x;
                    info.m_unk_14 = info.m_unk_1C = move->m_y;
                    info.m_unk_20 = (*object)->m_unk_8;
                    info.m_unk_24 = false;
                    for (std::list<SEventInfo>::iterator touch = m_unk_C.begin(); touch != m_unk_C.end();) {
                        if (touch->m_unk_20 == info.m_unk_20)
                            touch = m_unk_C.erase(touch);
                        else
                            ++touch;
                    }
                    m_unk_C.push_back(info);
                    break;
                }
                }
            }

            for (std::list<SEventInfo>::iterator touch = m_unk_C.begin(); touch != std::list<SEventInfo>::const_iterator(m_unk_C.end());) {
                if (move->m_touchId == touch->m_unk_4) {
                    const bool isInside = touch->m_weaponSwitcher->IsPointIn(move->m_x, move->m_y);
                    touch->m_unk_24 = !isInside;
                    if (IsUsable(touch->m_weaponSwitcher) && !isInside) {
                        const int id = touch->m_weaponSwitcher->m_unk_8;
                        if (id == OBJECT_274) {
                            touch->m_weaponSwitcher->SetState(FlashEventableObject::E_STATE_3);
                            touch->m_unk_C = 2;
                            touch->m_unk_18 = move->m_x;
                            touch->m_unk_1C = move->m_y;
                        } else if (IsType(touch->m_weaponSwitcher, OBJECT_TYPE_10) || IsType(touch->m_weaponSwitcher, OBJECT_TYPE_17)) {
                            touch->m_weaponSwitcher->SetState(FlashEventableObject::E_STATE_2);
                            touch->m_unk_C = 0;
                            touch->m_unk_18 = move->m_x;
                            touch->m_unk_1C = move->m_y;
                        } else if (id != OBJECT_257 && id != OBJECT_479
                            && id != OBJECT_485 && id != OBJECT_495) {
                            touch->m_weaponSwitcher->SetState(FlashEventableObject::E_STATE_0);
                            touch = m_unk_C.erase(touch);
                            continue;
                        }
                    }
                }
                ++touch;
            }
        }
    } else if (event->m_unk_4 == EVENT_MOUSE_MOVE
        && ((!Application::GetInstance()->m_gxStateStack.CurrentState()->isKindOf(STATE_PLAYING)
                && FlashManager::GetInstance()->GetCurrentMenuName() != "Hud")
            || FlashManager::GetInstance()->GetCurrentMenuName() == "IGMWeaponSelectMenu"
            || FlashManager::GetInstance()->GetCurrentMenuName() == "ConfrimForActionMenuState")) {
        const EvMouseMove *move = static_cast<const EvMouseMove *>(event);
        const float x = move->m_x / GetDeviceScaleFactor();
        const float y = move->m_y / GetDeviceScaleFactor();
        for (std::list<FlashEventableObject *>::iterator object = m_unk_4.begin(); std::list<FlashEventableObject *>::const_iterator(m_unk_4.end()) != std::list<FlashEventableObject *>::const_iterator(object); ++object) {
            if ((*object)->IsPointIn(static_cast<int>(x), static_cast<int>(y))) {
            if (IsUsable(*object)) {
                info.m_unk_8 = false;
                info.m_unk_C = 0;
                info.m_unk_4 = event->m_unk_4;
                info.m_weaponSwitcher = *object;
                info.m_unk_10 = info.m_unk_18 = static_cast<int>(x);
                info.m_unk_14 = info.m_unk_1C = static_cast<int>(y);
                info.m_unk_20 = (*object)->m_unk_8;
                info.m_unk_24 = false;
                if (m_menuState)
                    m_menuState->HandleMouseMoveEvent(info);
                return;
            }
            }
        }
    } else if (event->m_unk_4 == EVENT_KEYBOARD) {
        if (m_menuState)
            m_menuState->HandleKeyboardEvent(static_cast<EvKeyboard *>(const_cast<IEvent *>(event)));
    }
}

void FlashEventManager::ProcessEventSync(const IEvent *event, const EventManager *)
{
    const unsigned int evSize = event->GetSize();
    if (evSize > sizeof(EventHolder))
        printf("assert %s failed(%d) %s\n", "evSize <= sizeof(EventHolder)", 141, "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/Game/Menu/FlashEventManager.cpp");

    EventHolder holder;
    memcpy(&holder, event, evSize);
    m_unk_14.push_back(holder);
}
