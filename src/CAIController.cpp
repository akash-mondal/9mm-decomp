#include "game/CAIController.h"
#include "game/CAIGroup.h"
#include "game/CAwarenessComponent.h"
#include "game/CGameObject.h"
#include "game/CZone.h"
#include "game/EvGeneric.h"
#include "game/GlobalEventManager.h"
#include "functions.h"
#include "globals.h"
#include <cstdio>

static const char *const kAIControllerFile =
    "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/Gameplay/Core/AI/AIController.cpp";

CAIController *CAIController::Singleton = 0;

struct SAISettings {
    int m_unk_0;
    int m_unk_4;
};

CAIController::CAIController(void *settings)
    : m_unk_4(),
      m_unk_1C(),
      m_unk_34(0.0f, 0.0f, 0.0f),
      m_unk_58()
{
    if (Singleton) {
        printf("assert %s failed(%d) %s\n", "0 == Singleton", 0x22, kAIControllerFile);
    }
    Singleton = this;
    m_unk_50 = settings;
    m_unk_4C = 1;
}

CAIController::~CAIController()
{
    ClearAll();
    if (!Singleton) {
        printf("assert %s failed(%d) %s\n", "Singleton", 0x2f, kAIControllerFile);
    }
    Singleton = 0;
}

void CAIController::ClearAll()
{
    m_unk_4.clear();
    m_unk_1C.clear();
    const int count = static_cast<int>(m_unk_58.size());
    for (int i = 0; i < count; ++i) {
        CAIGroup *group = m_unk_58[i];
        if (group) {
            delete group;
            m_unk_58[i] = 0;
        }
    }
    m_unk_58.clear();
}

void CAIController::Reset()
{
    m_unk_4.clear();
    m_unk_1C.clear();
    m_unk_54 = true;
}

static inline bool helper_12998c_1(CGameObject*obj) { return !obj; }

static inline CGameObject* helper_12998c_2(CGameObject*obj) { return (CGameObject*)obj; }

static inline bool helper_12998c_0(CGameObject*obj) { return helper_12998c_1((helper_12998c_2(obj))); }

void CAIController::RegisterEnemy(CGameObject *obj)
{
    if (helper_12998c_0(obj)) {
        printf("assert %s failed(%d) %s\n", "obj", 0x4f, kAIControllerFile);
    }
    CAIGroup *group;
    if (m_unk_4.find(obj) == m_unk_4.end()) {
        m_unk_4[obj] = obj;
        const int scaled = static_cast<int>((static_cast<unsigned int>(static_cast<SAISettings *>(m_unk_50)->m_unk_4) * static_cast<unsigned int>(m_unk_4.size())) / 100U);
        m_unk_4C = scaled > 0 ? scaled : 1;
        CAIGroup *group = obj->GetGroup();
        if (group) {
            group->Activate(obj);
        }
    }
}

void CAIController::UnregisterEnemy(CGameObject *obj)
{
    if (!obj) {
        printf("assert %s failed(%d) %s\n", "obj", 0x74, kAIControllerFile);
    }
    if (read_again(m_unk_48) == reinterpret_cast<int>(obj)) {
        m_unk_48 = 0;
    }
    if (m_unk_4.find(obj) != m_unk_4.end()) {
        m_unk_4.erase(obj);
        const int scaled = static_cast<int>((static_cast<unsigned int>(static_cast<SAISettings *>(m_unk_50)->m_unk_4) * static_cast<unsigned int>(m_unk_4.size())) / 100U);
        m_unk_4C = scaled > 0 ? scaled : 1;
        if (m_unk_4.empty()) {
            EvGeneric event(0x1e);
            if (!GlobalEventManager::Singleton) {
                printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x6b,
                    "../../src/Gameplay/Core/EventsManager/EventManager.h");
            }
            GlobalEventManager::Singleton->raiseSync(event);
        }
        CAIGroup *group = obj->GetGroup();
        if (group) {
            group->Deactivate(obj);
        }
    }
}

CAIGroup *CAIController::GetGroupById(int id)
{
    const int count = static_cast<int>(m_unk_58.size());
    for (int i = 0; i < count; ++i) {
        CAIGroup *group = m_unk_58[i];
        if (group->m_unk_0 == id) {
            return group;
        }
    }
    return 0;
}

void CAIController::AlertEnemies(CGameObject *exclude)
{
    __typeof__(m_unk_4.begin()) first_5 = m_unk_4.begin(), last_5 = m_unk_4.end();
    for (std::map<void *, CGameObject *>::iterator it = m_unk_4.begin(); it != m_unk_4.end(); ++it) {
        CGameObject *obj = it->second;
        if (obj && exclude != obj && obj->m_awarenessComponent && !obj->m_awarenessComponent->m_unk_54) {
            obj->m_awarenessComponent->Alert(true, false);
        }
    }
}


CAIGroup *CAIController::CreateGroup(int value)
{
    CAIGroup *aiGroup = new CAIGroup(value);
    CAIGroup *aiGroup2 = aiGroup;
    m_unk_58.push_back(aiGroup2);
    return aiGroup2;
}

void CAIController::Update(int dt)
{
    const int count = static_cast<int>(m_unk_58.size());
    for (int i = 0; i < count; ++i) {
        m_unk_58[i]->Update(dt);
    }
}

void CAIController::RegisterLastPositionOfTarget(const glitch::core::vector3df &pos, CGameObject *gameObject, CZone *zone)
{
    m_unk_34.X = pos.X;
    m_unk_34.Y = pos.Y;
    m_unk_34.Z = pos.Z;
    m_gameObject = gameObject;
    m_zone = zone;
}
