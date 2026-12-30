#include "game/CInteractiveComponent.h"
#include "game/CComponentInteractive.h"
#include "game/CMemoryStream.h"
#include "game/CLuaScriptManager.h"
#include "game/CGameObject.h"
#include "game/C9mmSceneManager.h"
#include "game/CGlobalRootSceneNode.h"
#include "glitch/core/CMatrix4.h"
#include "glitch/core/quaternion.h"
#include "glitch/scene/ISceneNode.h"

extern C9mmSceneManager *g_sceneManager;
glitch::scene::ISceneNode *ConstructColladaScene(const char *);

void CInteractiveComponent::Load(CMemoryStream *stream)
{
    if (stream != 0) {
        m_componentInteractive = new CComponentInteractive();
        m_componentInteractive->Load(stream);
    } else {
        m_componentInteractive = static_cast<CComponentInteractive *>(m_unk_8);
    }

    if (m_componentInteractive == 0) {
        printf("assert %s failed(%d) %s\n", "m_pLocalTemplate", 102,
               "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/Gameplay/Core/Components/InteractiveComponent.cpp");
    }

    m_unk_30 = m_componentInteractive->m_unk_8;
    m_unk_34 = m_componentInteractive->m_unk_C;
    m_unk_38 = m_componentInteractive->m_unk_10;
    m_unk_3C = m_componentInteractive->m_unk_14;
    m_unk_4C = m_componentInteractive->m_unk_1C;
    if (m_unk_4C == 3 && !m_componentInteractive->m_unk_20.empty()) {
        m_sceneNode = ConstructColladaScene(m_componentInteractive->m_unk_20.c_str());
        if (m_sceneNode == 0) {
            m_unk_4C = 0;
        } else {
            m_sceneNodeAnimator = m_sceneNode->getAnimators().front();

            glitch::core::matrix4 matrix(glitch::core::matrix4::E_CONSTRUCTOR_2);
            const float degToRad = 0.017453292f;
            glitch::core::vector3df rotation;
            rotation.X = m_gameObject->m_unk_64.X * degToRad;
            rotation.Y = m_gameObject->m_unk_64.Y * degToRad;
            rotation.Z = m_gameObject->m_unk_64.Z * degToRad;
            matrix.setRotationRadians(rotation);

            glitch::core::quaternion quaternion;
            quaternion = matrix;
            m_sceneNode->setRotation(quaternion);
            m_sceneNode->setPosition(m_gameObject->m_unk_58);
            g_sceneManager->m_globalRootSceneNode->addChild(m_sceneNode);
        }
    }

    m_unk_D = m_componentInteractive->m_unk_4;

    if (CLuaScriptManager::Singleton == 0) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 163,
               "../../src/Gameplay/Core/Scripts/LuaScript.h");
    }
    CLuaScriptManager::Singleton->LoadFromBuffer(
        m_componentInteractive->m_unk_18.c_str(),
        static_cast<int>(m_componentInteractive->m_unk_18.length()),
        "interactive", true);

    char name[128];
    sprintf(name, "Obj%d_OnEnter", m_gameObject->m_unk_54);
    if (CLuaScriptManager::Singleton == 0) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 163,
               "../../src/Gameplay/Core/Scripts/LuaScript.h");
    }
    m_unk_40 = CLuaScriptManager::Singleton->GetFuncRef(name);

    sprintf(name, "Obj%d_OnExit", m_gameObject->m_unk_54);
    if (CLuaScriptManager::Singleton == 0) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 163,
               "../../src/Gameplay/Core/Scripts/LuaScript.h");
    }
    m_unk_44 = CLuaScriptManager::Singleton->GetFuncRef(name);

    sprintf(name, "Obj%d_WhileOut", m_gameObject->m_unk_54);
    if (CLuaScriptManager::Singleton == 0) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 163,
               "../../src/Gameplay/Core/Scripts/LuaScript.h");
    }
    m_unk_48 = CLuaScriptManager::Singleton->GetFuncRef(name);
}
