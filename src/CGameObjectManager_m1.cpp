#include "glitch/ps/PSConstants.h"
#include "game/CGameObjectManager.h"
#include "game/C9mmSceneManager.h"
#include "game/CComponentBase.h"
#include "game/CComponentBuiltinCover.h"
#include "game/CComponentFactory.h"
#include "game/CComponentMesh.h"
#include "game/CGameCamera.h"
#include "game/CGameObject.h"
#include "game/CGlobalRootSceneNode.h"
#include "game/CContainerCoverPoint.h"
#include "game/CZone.h"
#include "game/IComponent.h"

extern C9mmSceneManager *g_sceneManager;

CGameObject *CGameObjectManager::CreateObjectFromLibrary(int objectType, CZone *zone, const char *meshName)
{
    CGameObject *gameObject = 0;
    if (objectType >= 0) {
        gameObject = new CGameObject(static_cast<short>(objectType));

        if (m_unk_4.find(objectType) == m_unk_4.end())
            printf("assert %s failed(%d) %s\n", "m_objects.find(objectType) != m_objects.end()", 0x149,
                   "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/Gameplay/Core/GameObjectManager.cpp");

        std::map<int, CGameObjectManager::TObjectData> &objectData = m_unk_4[objectType];
        for (std::map<int, CGameObjectManager::TObjectData>::iterator it = objectData.begin(); it != objectData.end(); ++it) {
            CGameObjectManager::TObjectData &data = it->second;
            switch (it->first) {
            case 0:
                gameObject->InitComponentBase(static_cast<CComponentBase *>(data.m_unk_4), false);
                break;
            case 1: {
                CComponentMesh *mesh = static_cast<CComponentMesh *>(data.m_unk_4);
                if (meshName != 0) {
                    CComponentMesh component(*mesh);
                    component.m_unk_4 = meshName;
                    gameObject->InitComponentMesh(&component);
                } else {
                    gameObject->InitComponentMesh(mesh);
                }
                break;
            }
            default: {
                IComponent *component = CComponentFactory::CreateComponent(it->first, gameObject, data.m_unk_4);
                if (component != 0) {
                    component->Load(0);
                    gameObject->AddComponent(component);
                }
                break;
            }
            }
        }

        if (zone != 0)
            gameObject->SetZone(zone);
    }
    return gameObject;
}

CGameCamera *CGameObjectManager::CreateObject(int objectType, CMemoryStream *stream, CZone *zone)
{
    CGameObject *gameObject;
    if (objectType == 0x34df)
        gameObject = new CGameCamera();
    else
        gameObject = new CGameObject(static_cast<short>(objectType));

    if (m_unk_4.find(objectType) == m_unk_4.end())
        printf("assert %s failed(%d) %s\n", "m_objects.find(objectType) != m_objects.end()", 0x19a,
               "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/Gameplay/Core/GameObjectManager.cpp");

    std::map<int, CGameObjectManager::TObjectData> &objectData = m_unk_4[objectType];
    for (std::map<int, CGameObjectManager::TObjectData>::iterator it = objectData.begin(); it != objectData.end(); ++it) {
        CGameObjectManager::TObjectData &data = it->second;
        switch (it->first) {
        case 0:
            if (data.m_unk_0) {
                gameObject->InitComponentBase(static_cast<CComponentBase *>(data.m_unk_4), false);
            } else {
                CComponentBase *component = new CComponentBase();
                component->Load(stream);
                gameObject->InitComponentBase(component, true);
            }
            break;
        case 1:
            if (data.m_unk_0) {
                gameObject->InitComponentMesh(static_cast<CComponentMesh *>(data.m_unk_4));
            } else {
                CComponentMesh component;
                component.Load(stream);
                gameObject->InitComponentMesh(&component);
            }
            break;
        case 0x4c:
            if (data.m_unk_0) {
                gameObject->InitComponentCover(static_cast<CComponentBuiltinCover *>(data.m_unk_4));
            } else {
                CComponentBuiltinCover component;
                component.Load(stream);
                gameObject->InitComponentCover(&component);
            }
            break;
        default: {
            IComponent *component = CComponentFactory::CreateComponent(it->first, gameObject, data.m_unk_4);
            if (component != 0) {
                if (data.m_unk_0)
                    component->Load(0);
                else
                    component->Load(stream);
                gameObject->AddComponent(component);
            }
            break;
        }
        }
    }

    if (zone != 0) {
        gameObject->SetZone(zone);
        gameObject->m_unk_D0 = zone;
    } else {
        CGlobalRootSceneNode *rootNode = g_sceneManager->m_globalRootSceneNode;
        rootNode->addChild(gameObject->GetSceneNode());
    }

    return static_cast<CGameCamera *>(gameObject);
}
