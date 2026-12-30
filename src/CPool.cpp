#include "game/CPool.h"
#include "game/CGameObject.h"
#include "game/MpManager.h"
#include <algorithm>
#include <stdio.h>
#include "functions.h"
#include "globals.h"
#include "game/CGlobalRootSceneNode.h"



int CPool::GetElement(bool recycle, bool isPersistent)
{
    CGameObject *element = NULL;

    if (m_unk_10.size() != 0) {
        element = m_unk_10.front();
        m_unk_10.pop_front();
        if (isPersistent) {
            m_unk_20.push_back(element);
        } else {
            m_unk_18.push_back(element);
        }
    } else if (recycle && m_unk_18.size() != 0) {
        if (!MpManager::Singleton) {
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 110,
                   "../../src/MultiplayerManager/MpManager.h");
        }
        if (!MpManager::Singleton->IsMultiplayerGame() || m_unk_8 >= m_unk_4) {
            FreeElement(m_unk_18.front());
            element = reinterpret_cast<CGameObject *>(GetElement(true, isPersistent));
        }
    }

    if (element != NULL) {
        element->Enable(true);
        element->Validate();
        return reinterpret_cast<int>(element);
    }

    if (m_unk_8 < m_unk_4) {
        int available = m_unk_4 - m_unk_8;
        int minStep = std::min(available, m_unk_8 + 3);
        int halfGrow = (m_unk_8 * 3) / 2;
        int growBy = std::min(std::max(minStep, halfGrow), available);
        if (growBy > 0) {
            Resize(growBy + m_unk_8);
            element = reinterpret_cast<CGameObject *>(GetElement(recycle, isPersistent));
        }
    }

    return reinterpret_cast<int>(element);
}

void CPool::Init()
{
    Clear();
    Resize(m_unk_0);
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
