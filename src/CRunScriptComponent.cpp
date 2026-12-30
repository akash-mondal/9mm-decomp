#include "game/CRunScriptComponent.h"
#include "game/CComponentRunScript.h"
#include "game/CMemoryStream.h"
#include "game/CLuaScriptManager.h"
#include "game/CGameObject.h"
#include "game/CHealthComponent.h"

extern char g_00522428;

void CRunScriptComponent::ResetComponent()
{
    m_unk_14 = -1;
}

void CRunScriptComponent::Init()
{
    ReInit();
}

void CRunScriptComponent::Update(int)
{
}

CRunScriptComponent::~CRunScriptComponent()
{
    *reinterpret_cast<void **>(this) = &g_00522428;

    if (m_componentRunScript != 0 && m_componentRunScript != m_unk_8) {
        delete m_componentRunScript;
    }
}

void CRunScriptComponent::Load(CMemoryStream *stream)
{
    if (stream != 0) {
        m_componentRunScript = new CComponentRunScript();
        stream->ReadString(m_componentRunScript->m_unk_4);
    } else {
        m_componentRunScript = static_cast<CComponentRunScript *>(m_unk_8);
    }

    const char *buffer = m_componentRunScript->m_unk_4.c_str();
    int bufferSize = static_cast<int>(m_componentRunScript->m_unk_4.length());
    if (CLuaScriptManager::Singleton == 0) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 0xa3,
               "../../src/Gameplay/Core/Scripts/LuaScript.h");
    }
    CLuaScriptManager::Singleton->LoadFromBuffer(buffer, bufferSize, "runScript", true);
}

void CRunScriptComponent::OnEvent(int event, const void *)
{
    if (event == 10 && m_unk_14 >= 0) {
        if (CLuaScriptManager::Singleton == 0) {
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 0xa3,
                   "../../src/Gameplay/Core/Scripts/LuaScript.h");
        }
        CLuaScriptManager::Singleton->StartFunction(m_unk_14, 0, 0);
    }
}

void CRunScriptComponent::ReInit()
{
    if (m_unk_14 >= 0) {
        CHealthComponent *healthComp =
            static_cast<CHealthComponent *>(m_gameObject->GetComponent(0x11));
        if (healthComp != 0) {
            healthComp->m_unk_A0.RemoveComponent(this);
        }
    }

    char name[128];
    sprintf(name, "Obj%d_OnDead", m_gameObject->m_unk_54);
    if (CLuaScriptManager::Singleton == 0) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 0xa3,
               "../../src/Gameplay/Core/Scripts/LuaScript.h");
    }
    m_unk_14 = CLuaScriptManager::Singleton->GetFuncRef(name);
    if (m_unk_14 >= 0) {
        CHealthComponent *healthComp =
            static_cast<CHealthComponent *>(m_gameObject->GetComponent(0x11));
        if (healthComp == 0) {
            printf("assert %s failed(%d) %s\n", "healthComp", 0x60,
                   "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/Gameplay/Core/Components/RunScriptComponent.cpp");
        }
        healthComp->m_unk_A0.AddComponent(this);
    }
}

CRunScriptComponent::CRunScriptComponent(CGameObject *gameObject)
{
    m_gameObject = gameObject;
    m_unk_8 = 0;
    m_unk_C = false;
    m_unk_D = true;
    *reinterpret_cast<void **>(this) = &g_00522428;
    m_unk_14 = -1;
}

int CRunScriptComponent::GetType() const
{
    return 20;
}
