#include "game/CSpotTriggerComponent.h"
#include "game/CComponentSpotTrigger.h"
#include "game/CGameObject.h"
#include "game/CLevel.h"
#include "game/CLuaScriptManager.h"
#include "game/CMemoryStream.h"
#include "glitch/core/vector3d.h"

extern int g_ScreenW;
extern int g_ScreenH;

void CSpotTriggerComponent::ReInit()
{
    Enable(true);
    m_unk_1C = false;
}

void CSpotTriggerComponent::ResetComponent()
{
    Enable(true);
    m_unk_1C = false;
}

__attribute__((optnone)) CSpotTriggerComponent::~CSpotTriggerComponent()
{
    if (m_componentSpotTrigger != 0 && m_componentSpotTrigger != m_unk_8) {
        delete m_componentSpotTrigger;
        m_componentSpotTrigger = 0;
    }
}

__attribute__((optimize("O0"))) CSpotTriggerComponent::CSpotTriggerComponent(CGameObject *gameObject)
    : IComponent()
{
    m_gameObject = gameObject;
    m_unk_8 = 0;
    m_unk_C = false;
    m_unk_D = true;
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

void CSpotTriggerComponent::ExecuteOnExitScript()
{
    int scriptId = m_unk_14;
    if (CLuaScriptManager::Singleton == 0) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 0xa3,
               "../../src/Gameplay/Core/Scripts/LuaScript.h");
    }
    CLuaScriptManager::Singleton->StartFunction(scriptId, 0, 0);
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

void CSpotTriggerComponent::Update(int)
{
    int screenX = 0;
    int screenY = 0;
    const glitch::core::vector3df &position = m_gameObject->m_unk_58;
    CLevel *level = CLevel::GetLevel();

    if (level->GetScreenCoordinatesFrom3DPosition(position, screenX, screenY)
        && screenX > 20
        && screenX < g_ScreenW - 20
        && screenY > 20
        && screenY < g_ScreenH - 20) {
        if (!m_unk_1C) {
            ExecuteOnEnterScript();
            --m_unk_18;
            if (m_unk_18 <= 0)
                Enable(false);
        }
        m_unk_1C = true;
        return;
    }

    if (m_unk_1C) {
        m_unk_1C = false;
        ExecuteOnExitScript();
    }
}

int CSpotTriggerComponent::GetType() const
{
    return 6;
}

void CSpotTriggerComponent::Enable(bool enabled)
{
    m_unk_D = enabled;
}
