#include "game/ILevelPool.h"
#include "game/CComponentLevelPool.h"
#include "game/CGameObject.h"
#include "game/CGameObjectManager.h"
#include "game/CPool.h"
#include "game/CTemplateLevelPool.h"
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

template<typename M0>
void ILevelPool::LoadInternal(M0 *levelPool)
{
    for (unsigned int i = 0; i < levelPool->m_unk_4.size(); ++i) {
        CContainerPool &container = levelPool->m_unk_4[i];
        bool found = false;
        for (int j = 0; j < static_cast<int>(m_unk_C.size()); ++j) {
            CPool *pool = m_unk_C[j];
            if (pool->m_unk_C == container.m_unk_0) {
                pool->m_unk_0 = container.m_unk_4;
                pool->m_unk_4 = container.m_unk_8;
                found = true;
                break;
            }
        }
        if (found)
            continue;

        CPool *pool = new CPool(m_gameObjectManager, &container);
        m_unk_C.push_back(pool);
        CComponentLevelPool *effect = m_gameObjectManager->GetComponentTemplateFromObject(container.m_unk_0, 0x47);
        if (effect) {
            const glitch::core::stringc &name = *reinterpret_cast<const glitch::core::stringc *>(&effect->m_unk_4);
            m_unk_18[name] = static_cast<int>(m_unk_C.size()) - 1;
        }
    }
}

void ILevelPool::Load(CTemplateLevelPool *pool)
{
    LoadInternal(pool);
}

void ILevelPool::Load(CComponentLevelPool *pool)
{
    LoadInternal(pool);
}
