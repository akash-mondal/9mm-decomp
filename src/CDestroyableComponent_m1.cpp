#include "game/CDestroyableComponent.h"
#include "game/CComponentDestroyable.h"
#include "game/CGameObject.h"
#include "game/CLuaScriptManager.h"
#include "glitch/scene/ISceneNode.h"

void CDestroyableComponent::Init()
{
    InitAnimations();
    InitSounds();

    m_unk_60 = m_gameObject->GetSceneNode()->getSceneNodeFromUID(
        m_componentDestroyable->m_unk_30.c_str());
    m_unk_64 = m_gameObject->GetSceneNode()->getSceneNodeFromUID(
        m_componentDestroyable->m_unk_38.c_str());

    if (!m_unk_60) {
        glitch::core::stringc nodeName = m_componentDestroyable->m_unk_30 + "-node";
        m_unk_60 = m_gameObject->GetSceneNode()->getSceneNodeFromUID(nodeName.c_str());
    }

    if (!m_unk_64) {
        glitch::core::stringc nodeName = m_componentDestroyable->m_unk_38 + "-node";
        m_unk_64 = m_gameObject->GetSceneNode()->getSceneNodeFromUID(nodeName.c_str());
    }

    const glitch::core::stringc &script = m_componentDestroyable->m_unk_48;
    if (!CLuaScriptManager::Singleton) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 0xa3,
               "../../src/Gameplay/Core/Scripts/LuaScript.h");
    }
    CLuaScriptManager::Singleton->LoadFromBuffer(
        script.c_str(), static_cast<int>(script.size()), "destroyableScript", true);

    char funcName[128];
    std::sprintf(funcName, "Obj%d_OnEnter", m_gameObject->m_unk_54);
    if (!CLuaScriptManager::Singleton) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 0xa3,
               "../../src/Gameplay/Core/Scripts/LuaScript.h");
    }
    m_unk_58 = CLuaScriptManager::Singleton->GetFuncRef(funcName);

    std::sprintf(funcName, "Obj%d_OnExit", m_gameObject->m_unk_54);
    if (!CLuaScriptManager::Singleton) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 0xa3,
               "../../src/Gameplay/Core/Scripts/LuaScript.h");
    }
    m_unk_5C = CLuaScriptManager::Singleton->GetFuncRef(funcName);

    m_componentDestroyable->m_unk_4 = m_unk_68;
    m_unk_6C = 0;
}
