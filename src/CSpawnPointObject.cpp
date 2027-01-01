#include "glitch/ps/PSConstants.h"
#include "game/CSpawnPointObject.h"
#include "game/CLevel.h"
#include "game/CLuaScriptManager.h"
#include "game/CTemplateSpawnpoint.h"

unsigned char CSpawnPointObject::startPointSet[3];

void CSpawnPointObject::Init(CZone *zone)
{
    CGameObject::Init(zone);

    if (!startPointSet[0]) {
        m_unk_20C = true;
        startPointSet[0] = 1;
        int id = m_unk_54;
        CLevel::GetLevel()->m_unk_84 = id;
        id = m_unk_54;
        CLevel::GetLevel()->m_unk_88 = id;
    }

    char functionName[128];
    sprintf(functionName, "Obj%d_OnEnter", m_unk_54);
    if (!CLuaScriptManager::Singleton)
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 0xa3, "../../src/Gameplay/Core/Scripts/LuaScript.h");
    m_unk_220 = CLuaScriptManager::Singleton->GetFuncRef(functionName);
    ReInit(zone);
}

void CSpawnPointObject::SpawnedHere()
{
    int functionRef = m_unk_220;
    if (functionRef >= 0) {
        if (!CLuaScriptManager::Singleton)
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 0xa3, "../../src/Gameplay/Core/Scripts/LuaScript.h");
        CLuaScriptManager::Singleton->StartFunction(functionRef, 0, 0);
    }
}

CSpawnPointObject::CSpawnPointObject()
    : CGameObject(0x351c),
      m_unk_20C(false),
      m_unk_218(true),
      m_templateSpawnpoint(new CTemplateSpawnpoint())
{
}

CSpawnPointObject::~CSpawnPointObject()
{
}

void CSpawnPointObject::Create(CMemoryStream *stream)
{
    m_templateSpawnpoint->Load(stream);
    InitComponentBase(m_templateSpawnpoint, false);

    const char *buffer = m_templateSpawnpoint->m_unk_30.c_str();
    int bufferSize = m_templateSpawnpoint->m_unk_30.size();
    if (!CLuaScriptManager::Singleton)
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 0xa3, "../../src/Gameplay/Core/Scripts/LuaScript.h");
    CLuaScriptManager::Singleton->LoadFromBuffer(buffer, bufferSize, "spawnpoint", true);
}

void CSpawnPointObject::ResetObject()
{
    CGameObject::ResetObject();
}

void CSpawnPointObject::Update(int elapsed)
{
    CGameObject::Update(elapsed);
}

void CSpawnPointObject::ReInit(CZone *zone)
{
    CGameObject::ReInit(zone);
    m_unk_218 = m_templateSpawnpoint->m_unk_2F;
}

bool CSpawnPointObject::IsForCops()
{
    return m_templateSpawnpoint->m_unk_2E;
}

bool CSpawnPointObject::IsLevelStartPoint() const
{
    return m_templateSpawnpoint->m_unk_2D;
}
