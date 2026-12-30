#include "glitch/ps/PSConstants.h"
#include "game/FlashEventManager.h"
#include "game/FlashArrowMenu.h"
#include "game/FlashEventableObject.h"
#include "game/IEvent.h"
#include "game/MenuState.h"
#include "game/SEventInfo.h"

struct FlashEventStorage {
    char m_unk_0[0x40];
    const EventManager *m_unk_40;
};

void FlashEventManager::Update()
{
    int eventCount = m_unk_14.size();
    for (int index = 0; index < eventCount; ++index) {
        if (m_unk_14.size() <= static_cast<unsigned int>(index)) {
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
    while (m_unk_4.end() != object) {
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
         object != m_unk_4.end(); ++object) {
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
