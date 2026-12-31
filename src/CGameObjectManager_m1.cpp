// Gameplay/Core/GameObjectManager.cpp
#define SOURCE_ROOT "/Developer/Gameloft/9mm/trunk/prj/MacOsx/"
#include "glitch/ps/PSConstants.h"
#include "game/CGameObjectManager.h"
#include "game/C9mmSceneManager.h"
#include "game/CComponentBase.h"
#include "game/CComponentBuiltinCover.h"
#include "game/CComponentFactory.h"
#include "game/CComponentLevelPool.h"
#include "game/CComponentMesh.h"
#include "game/CGameCamera.h"
#include "game/CGameObject.h"
#include "game/CGlobalRootSceneNode.h"
#include "game/CContainerCoverPoint.h"
#include "game/CZone.h"
#include "game/IComponent.h"
#include "game/CMemoryStream.h"
#include "glitch/IDevice.h"
#include "glitch/io/IFileSystem.h"
#include "glitch/io/IReadFile.h"
#include <cstdio>

extern C9mmSceneManager *g_sceneManager;

extern glitch::IDevice *g_device;

IComponentBase *GenerateComponentTemplate(int type, CMemoryStream *stream);

static const char *const kSourceFile = SOURCE_ROOT "../../src/Gameplay/Core/GameObjectManager.cpp";
static const short GOL_SIGNATURE = 0x474f;

void CComponentBuiltinCover::Load(CMemoryStream *stream)
{
    const int count = stream->ReadInt();
    m_unk_4.clear();
    for (int i = 0; i < count; ++i) {
        m_unk_4.push_back(CContainerCoverPoint());
        m_unk_4.back().Load(stream);
    }
}
static const short GOL_VERSION = 3;

static inline void Seek(CMemoryStream *stream, int pos)
{
    if (pos > stream->m_unk_8) {
        printf("assert %s failed(%d) %s\n", "pos <= m_length", 25, "../../src/IO/Memory/MemoryStream.h");
    }
    stream->m_unk_C = pos;
}

CComponentLevelPool *CGameObjectManager::GetComponentTemplateFromObject(int objectType, int componentType)
{
    if (m_unk_4.find(objectType) == m_unk_4.end()) {
        printf("assert %s failed(%d) %s\n", "m_objects.find(objectType) != m_objects.end()", 0x211, kSourceFile);
    }

    std::map<int, TObjectData> &components = m_unk_4[objectType];
    if (components.find(componentType) == components.end()) {
        return 0;
    }
    return static_cast<CComponentLevelPool *>(components[componentType].m_unk_4);
}

void CGameObjectManager::Unload()
{
    for (std::map<int, std::map<int, TObjectData> >::iterator object = m_unk_4.begin(); object != m_unk_4.end(); ++object) {
        for (std::map<int, TObjectData>::iterator component = object->second.begin(); component != std::map<int, TObjectData>::const_iterator(object->second.end()); ++component) {
            delete component->second.m_unk_4;
            component->second.m_unk_4 = 0;
        }
        object->second.clear();
    }
    m_unk_4.clear();
    m_unk_34.clear();
    m_unk_1C.clear();
}

CGameObjectManager::~CGameObjectManager()
{
    Unload();
}

void CGameObjectManager::Load()
{
    glitch::io::IReadFile *file = g_device->m_fileSystem->createAndOpenFile("gol.bin");
    if (!file) {
        printf("assert %s failed(%d) %s\n", "false && \"Game objects library failed\"", 0x4f, kSourceFile);
        return;
    }

    int size = file->getSize();
    char *buffer = new char[size];
    file->read(buffer, size);
    file->drop();

    CMemoryStream *stream = new CMemoryStream(buffer, size, true);
    if (static_cast<short>(stream->ReadShort()) != GOL_SIGNATURE) {
        return;
    }

    short version = stream->ReadShort();
    if (version != GOL_VERSION) {
        if (version < GOL_VERSION) {
            printf("assert %s failed(%d) %s\n", "false && \"Rebuild Resources\"", 0x72, kSourceFile);
        } else {
            printf("assert %s failed(%d) %s\n", "false && \"Update Game Exe\"", 0x76, kSourceFile);
        }
        return;
    }

    int objectCount = stream->ReadInt();
    std::vector<int> offsets;
    for (int i = 0; i < objectCount; ++i) {
        offsets.push_back(stream->ReadInt());
    }

    m_unk_34.clear();
    for (int i = 0; i < objectCount; ++i) {
        Seek(stream, offsets[i]);

        int objectId = stream->ReadInt();
        m_unk_1C[objectId] = std::vector<int>();
        int valueCount = stream->ReadInt();
        for (int j = 0; j < valueCount; ++j) {
            int value = stream->ReadInt();
            m_unk_1C[objectId].push_back(value);
        }

        short componentCount = stream->ReadShort();
        glitch::core::stringc name;
        stream->ReadString(name);
        m_unk_34[name] = objectId;

        if (m_unk_4.find(objectId) != m_unk_4.end()) {
            printf("assert %s failed(%d) %s\n", "m_objects.find(objectID) == m_objects.end() && \"GOL duplicate id %d\"", 0x97, kSourceFile);
        }
        m_unk_4[objectId] = std::map<int, TObjectData>();
        std::map<int, TObjectData> &components = m_unk_4[objectId];

        std::vector<int> componentTypes;
        componentTypes.clear();
        for (int j = 0; j < componentCount; ++j) {
            componentTypes.push_back(static_cast<short>(stream->ReadShort()));
            TObjectData &data = components[componentTypes[j]];
            data.m_unk_0 = static_cast<short>(stream->ReadShort()) != 0;
        }
        for (int j = 0; j < componentCount; ++j) {
            IComponentBase *componentTemplate = GenerateComponentTemplate(componentTypes[j], stream);
            components[componentTypes[j]].m_unk_4 = componentTemplate;
        }
    }
    delete stream;
}

CGameObjectManager::CGameObjectManager()
{
    Load();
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
