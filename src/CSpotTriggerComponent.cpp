#include "glitch/ps/PSConstants.h"
#include "game/CComponentSpotTrigger.h"
#include "game/CMemoryStream.h"
#include "game/CSpotTriggerComponent.h"
#include "game/CGameObject.h"
#include "game/CLevel.h"
#include "game/CLuaScriptManager.h"
#include "glitch/core/vector3d.h"

extern int g_ScreenW;
extern int g_ScreenH;

DEFINED_IN_HEADER(CComponentSpotTrigger::~CComponentSpotTrigger() {})

void CComponentSpotTrigger::Load(CMemoryStream *stream)
{
    m_unk_4 = stream->ReadInt();
    m_unk_8 = stream->ReadInt();
    stream->ReadString(m_unk_C);
}

void CSpotTriggerComponent::Enable(bool enabled)
{
    m_unk_D = enabled;
}

int CSpotTriggerComponent::GetType() const
{
    return 6;
}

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

void CSpotTriggerComponent::Update(int)
{
    int screenY;
    int screenX = 0;
    screenY = 0;
    const glitch::core::vector3df &position = m_gameObject->m_unk_58;
    CLevel *level = CLevel::GetLevel();

    if (level->GetScreenCoordinatesFrom3DPosition(position, screenX, screenY)) {
        if (screenX > 20 && screenX < g_ScreenW - 20 && screenY > 20 && screenY < g_ScreenH - 20) {
            if (!m_unk_1C) {
                ExecuteOnEnterScript();
                --m_unk_18;
                if (m_unk_18 <= 0)
                    Enable(false);
            }
            m_unk_1C = true;
            return;
        }
    }
    if (m_unk_1C) {
        m_unk_1C = false;
        ExecuteOnExitScript();
    }
}

void CSpotTriggerComponent::ExecuteOnEnterScript()
{
    int scriptId = m_unk_10;
    if (CLuaScriptManager::Singleton == 0) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 0xa3,
               "../../src/Gameplay/Core/Scripts/LuaScript.h");
    }
    CLuaScriptManager::Singleton->StartFunction(scriptId, 0, 0);
}

void CSpotTriggerComponent::ExecuteOnExitScript()
{
    int scriptId = m_unk_14;
    if (CLuaScriptManager::Singleton == 0) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 0xa3,
               "../../src/Gameplay/Core/Scripts/LuaScript.h");
    }
    CLuaScriptManager::Singleton->StartFunction(scriptId, 0, 0);
}

CSpotTriggerComponent::CSpotTriggerComponent(CGameObject *gameObject)
    : IComponent(gameObject)
{
}

void CSpotTriggerComponent::Load(CMemoryStream *stream)
{
    if (stream != 0) {
        m_componentSpotTrigger = new CComponentSpotTrigger();
        m_componentSpotTrigger->Load(stream);
    } else {
        m_componentSpotTrigger = static_cast<CComponentSpotTrigger *>(m_unk_8);
    }

    if (m_componentSpotTrigger == 0) {
        printf("assert %s failed(%d) %s\n", "m_pLocalTemplate", 0x2c,
               "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/Gameplay/Core/Components/SpotTriggerComponent.cpp");
    }
}

CSpotTriggerComponent::~CSpotTriggerComponent()
{
    if (m_componentSpotTrigger != 0 && m_componentSpotTrigger != m_unk_8) {
        delete m_componentSpotTrigger;
        m_componentSpotTrigger = 0;
    }
}

void CSpotTriggerComponent::ResetComponent()
{
    Enable(true);
    m_unk_1C = false;
}

void CSpotTriggerComponent::ReInit()
{
    Enable(true);
    m_unk_1C = false;
}
