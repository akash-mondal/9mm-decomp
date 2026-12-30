#include "game/CSpotTriggerComponent.h"
#include "game/CComponentSpotTrigger.h"
#include "game/CGameObject.h"
#include "game/CLuaScriptManager.h"

void CSpotTriggerComponent::Init()
{
    Enable(true);
    m_unk_1C = false;
    m_unk_18 = m_componentSpotTrigger->m_unk_8;

    const glitch::core::stringc &script = m_componentSpotTrigger->m_unk_C;
    const char *buffer = script.c_str();
    const int bufferSize = static_cast<int>(script.size());
    if (!CLuaScriptManager::Singleton) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 0xa3,
               "../../src/Gameplay/Core/Scripts/LuaScript.h");
    }
    CLuaScriptManager::Singleton->LoadFromBuffer(buffer, bufferSize, "spotTrigger", true);

    char name[128];

    sprintf(name, "Obj%d_OnEnter", m_gameObject->m_unk_54);
    if (!CLuaScriptManager::Singleton) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 0xa3,
               "../../src/Gameplay/Core/Scripts/LuaScript.h");
    }
    m_unk_10 = CLuaScriptManager::Singleton->GetFuncRef(name);

    sprintf(name, "Obj%d_OnExit", m_gameObject->m_unk_54);
    if (!CLuaScriptManager::Singleton) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 0xa3,
               "../../src/Gameplay/Core/Scripts/LuaScript.h");
    }
    m_unk_14 = CLuaScriptManager::Singleton->GetFuncRef(name);
}
