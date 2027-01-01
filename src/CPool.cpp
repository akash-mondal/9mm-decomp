#include "game/CGlobalRootSceneNode.h"
#include "game/CPool.h"
#include "game/MpManager.h"
#include "game/CContainerPool.h"
#include "game/CEffectComponent.h"
#include "game/CGameObject.h"
#include "game/CGameObjectManager.h"
#include "functions.h"
#include "globals.h"
#include <algorithm>
#include <list>
#include <stdio.h>

static const int EFFECT_COMPONENT = 0x47;

CPool::CPool(CGameObjectManager *gameObjectManager, CContainerPool *container)
    : m_unk_8(0), m_gameObjectManager(gameObjectManager)
{
    m_unk_C = container->m_unk_0;
    m_unk_0 = container->m_unk_4;
    m_unk_4 = container->m_unk_8;
}

CGameObject *CPool::CreatePoolElement()
{
    CGameObject *gameObject = m_gameObjectManager->CreateObjectFromLibrary(m_unk_C, 0, 0);
    CGlobalRootSceneNode *globalRootSceneNode = g_sceneManager->m_globalRootSceneNode;
    globalRootSceneNode->addChild(gameObject->GetSceneNode());
    gameObject->Init(0);
    gameObject->Enable(0);
    gameObject->m_pool = this;
    gameObject->Invalidate();
    return gameObject;
}

void CPool::Update(unsigned int time)
{
    std::list<CGameObject *>::iterator it = m_unk_18.begin();
    while (it != m_unk_18.end()) {
        CGameObject *element = *it++;
        if (!element->m_unk_CC)
            element->Update(time);
    }

    it = m_unk_20.begin();
    while (it != m_unk_20.end()) {
        CGameObject *element = *it++;
        if (!element->m_unk_CC)
            element->Update(time);
    }
}

CPool::~CPool()
{
    for (std::list<CGameObject *>::iterator it = m_unk_10.begin(); it != m_unk_10.end(); ++it) {
        if (*it) {
            delete *it;
            *it = NULL;
        }
    }

    for (std::list<CGameObject *>::iterator it = m_unk_18.begin(); it != m_unk_18.end(); ++it) {
        if (*it) {
            delete *it;
            *it = NULL;
        }
    }

    for (std::list<CGameObject *>::iterator it = m_unk_20.begin(); it != m_unk_20.end(); ++it) {
        if (*it) {
            delete *it;
            *it = NULL;
        }
    }
}

void CPool::Clear()
{
    for (std::list<CGameObject *>::iterator it = m_unk_18.begin(); it != m_unk_18.end(); ++it) {
        CEffectComponent *effect = static_cast<CEffectComponent *>((*it)->GetComponent(EFFECT_COMPONENT));
        if (effect)
            effect->Restart(true);
        (*it)->Enable(false);
        (*it)->SetZone(NULL);
        (*it)->Invalidate();
        m_unk_10.push_back(*it);
    }
    m_unk_18.clear();

    for (std::list<CGameObject *>::iterator it = m_unk_20.begin(); it != m_unk_20.end(); ++it) {
        CEffectComponent *effect = static_cast<CEffectComponent *>((*it)->GetComponent(EFFECT_COMPONENT));
        if (effect)
            effect->Restart(true);
        (*it)->Enable(false);
        (*it)->SetZone(NULL);
        (*it)->Invalidate();
        m_unk_10.push_back(*it);
    }
    m_unk_20.clear();
}

void CPool::Resize(int value)
{
    CGameObject *gameObject;
    int number = m_unk_8;
    if (value > number) do {
        m_unk_8 = (int)(number + 1);
        gameObject = CreatePoolElement();
        m_unk_10.push_back(*&gameObject);
        number = m_unk_8;
    } while (number < value);
}

void CPool::Init()
{
    Clear();
    Resize(m_unk_0);
}

void CPool::FreeElement(CGameObject *element)
{
    CGameObject *found = NULL;

    std::list<CGameObject *>::iterator it = std::find(m_unk_18.begin(), m_unk_18.end(), element);
    if (it != m_unk_18.end()) {
        found = *it;
        m_unk_18.erase(it);
    }

    if (!found) {
        it = std::find(m_unk_20.begin(), m_unk_20.end(), element);
        if (it != m_unk_20.end()) {
            found = *it;
            m_unk_20.erase(it);
        }
    }

    if (!found)
        printf("assert %s failed(%d) %s\n", "found", 184, "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/Gameplay/Core/Pool/Pool.cpp");

    element->Enable(false);
    element->Invalidate();
    m_unk_10.push_back(element);
}

void CPool::FreeElementsInArea(glitch::core::aabbox3df &area)
{
    std::list<CGameObject *>::iterator it;
    it = m_unk_18.begin();
    while (!(m_unk_18.end() == it)) {
        CGameObject *element = *it++;
        if (element->GetSceneNode() && area.isPointInside(element->GetSceneNode()->getAbsolutePosition())) {
            FreeElement(element);
        }
    }
}


CGameObject *CPool::GetElement(bool recycle, bool isPersistent)
{
    CGameObject *element = NULL;

    if (m_unk_10.size() != 0) {
        element = m_unk_10.front();
        m_unk_10.pop_front();
        if (!isPersistent)
            m_unk_18.push_back(element);
        else
            m_unk_20.push_back(element);
    } else if (recycle && m_unk_18.size() != 0) {
        if (!MpManager::GetInstance()->IsMultiplayerGame() || m_unk_8 >= m_unk_4) {
            FreeElement(m_unk_18.front());
            return GetElement(true, isPersistent);
        }
    }

    if (!element && m_unk_8 < m_unk_4) {
        int available = m_unk_4 - m_unk_8;
        int minStep = std::min(m_unk_8 + 3, available);
        int halfSize = m_unk_8 * 3 / 2;
        int growBy = std::min(available, std::max(halfSize, minStep));
        if (growBy > 0) {
            Resize(m_unk_8 + growBy);
            return GetElement(recycle, isPersistent);
        }
    }
    if (element) {
        element->Enable(true);
        element->Validate();
    }
    return element;
}
