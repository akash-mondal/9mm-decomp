#include "game/ILevelPool.h"
#include "game/CGameObject.h"
#include "game/CPool.h"
#include <cstdio>

ILevelPool::ILevelPool()
{
    m_gameObjectManager = 0;
}

CGameObject *ILevelPool::GetElementByIndex(int index, bool activate, bool force)
{
    return m_unk_C[index]->GetElement(activate, force);
}

void ILevelPool::Destroy()
{
    const int count = m_unk_C.size();
    for (int i = 0; i < count; ++i) {
        if (m_unk_C[i]) {
            delete m_unk_C[i];
            m_unk_C[i] = 0;
        }
    }
    m_unk_C.clear();
}

void ILevelPool::InitPools()
{
    const int count = m_unk_C.size();
    for (int i = 0; i < count; ++i)
        m_unk_C[i]->Init();
}

void ILevelPool::Reset()
{
    const int count = m_unk_C.size();
    for (int i = 0; i < count; ++i)
        m_unk_C[i]->Clear();
}

CGameObject *ILevelPool::GetElementById(int id, bool activate, bool force)
{
    const int count = m_unk_C.size();
    for (int i = 0; i < count; ++i) {
        if (m_unk_C[i]->m_unk_C == id)
            return m_unk_C[i]->GetElement(activate, force);
    }
    return 0;
}

void ILevelPool::Update(int deltaTime)
{
    const int count = m_unk_C.size();
    for (int i = 0; i < count; ++i)
        m_unk_C[i]->Update(deltaTime);
}

void ILevelPool::FreeEffectsInArea(glitch::core::aabbox3df &area)
{
    for (std::map<glitch::core::stringc, int>::iterator it = m_unk_18.begin(); it != m_unk_18.end(); ++it)
        m_unk_C[it->second]->FreeElementsInArea(area);
}

int ILevelPool::GetPoolIndexForEffect(const char *name)
{
    std::map<glitch::core::stringc, int>::iterator it = m_unk_18.find(name);
    if (it != m_unk_18.end())
        return it->second;
    printf("assert %s failed(%d) %s\n", "false && \"Effect not found. Add an Effect Object in the Pool!\"", 0xd4,
        "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/Game/Level/LevelPool.cpp");
    return -1;
}

ILevelPool::~ILevelPool()
{
    m_gameObjectManager = 0;
}

void ILevelPool::Load(CTemplateLevelPool *pool)
{
    LoadInternal(pool);
}

void ILevelPool::Load(CComponentLevelPool *pool)
{
    LoadInternal(pool);
}
