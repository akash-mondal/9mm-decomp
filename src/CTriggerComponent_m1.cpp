#include "game/CTriggerComponent.h"
#include "game/CComponentBase.h"
#include "game/CComponentTrigger.h"
#include "game/CMemoryStream.h"
#include "game/CGameObject.h"
#include "game/CLevel.h"
#include "game/CLuaScriptManager.h"
#include "game/CComponentBuiltinBox.h"
#include "game/CComponentBuiltinCylinder.h"
#include "game/CBoxNodeComponent.h"
#include "game/CCylinderNodeComponent.h"
#include "game/CTriggerShapeAABB.h"
#include "game/CTriggerShapeCylinder.h"
#include "game/Capsule.h"
#include "glitch/core/vector3d.h"

void CTriggerComponent::Load(CMemoryStream *stream)
{
    if (stream != 0) {
        m_componentTrigger = new CComponentTrigger();
        m_componentTrigger->Load(stream);
    } else {
        m_componentTrigger = static_cast<CComponentTrigger *>(m_unk_8);
    }

    if (m_componentTrigger == 0) {
        printf("assert %s failed(%d) %s\n", "m_pLocalTemplate", 0x3e,
               "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/Gameplay/Core/Components/TriggerComponent.cpp");
    }

    CComponentBase *componentBase = new CComponentBase;
    componentBase->m_unk_4 = m_componentTrigger->m_unk_4;
    componentBase->m_unk_8.X = m_componentTrigger->m_unk_8;
    componentBase->m_unk_8.Y = m_componentTrigger->m_unk_C;
    componentBase->m_unk_8.Z = m_componentTrigger->m_unk_10;
    componentBase->m_unk_14 = glitch::core::vector3df(0.0f, 0.0f, 0.0f);
    componentBase->m_unk_20.X = m_componentTrigger->m_unk_14;
    componentBase->m_unk_20.Y = m_componentTrigger->m_unk_18;
    componentBase->m_unk_20.Z = m_componentTrigger->m_unk_1C;
    componentBase->m_unk_2C = m_componentTrigger->m_unk_24;
    IComponent::m_gameObject->InitComponentBase(componentBase, true);

    const char *script = m_componentTrigger->m_unk_28.c_str();
    const int scriptLength = static_cast<int>(m_componentTrigger->m_unk_28.length());
    if (CLuaScriptManager::Singleton == 0) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 0xa3,
               "../../src/Gameplay/Core/Scripts/LuaScript.h");
    }
    CLuaScriptManager::Singleton->LoadFromBuffer(script, scriptLength, "trigger", true);

    char name[128];

    sprintf(name, "Obj%d_OnEnter", m_componentTrigger->m_unk_4);
    if (CLuaScriptManager::Singleton == 0) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 0xa3,
               "../../src/Gameplay/Core/Scripts/LuaScript.h");
    }
    m_unk_20 = CLuaScriptManager::Singleton->GetFuncRef(name);

    sprintf(name, "Obj%d_OnExit", m_componentTrigger->m_unk_4);
    if (CLuaScriptManager::Singleton == 0) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 0xa3,
               "../../src/Gameplay/Core/Scripts/LuaScript.h");
    }
    m_unk_24 = CLuaScriptManager::Singleton->GetFuncRef(name);

    sprintf(name, "Obj%d_WhileIn", m_componentTrigger->m_unk_4);
    if (CLuaScriptManager::Singleton == 0) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 0xa3,
               "../../src/Gameplay/Core/Scripts/LuaScript.h");
    }
    m_unk_28 = CLuaScriptManager::Singleton->GetFuncRef(name);

    sprintf(name, "Obj%d_WhileOut", m_componentTrigger->m_unk_4);
    if (CLuaScriptManager::Singleton == 0) {
        printf("assert %s failed(%d) %s\n", "0 != Singleton", 0xa3,
               "../../src/Gameplay/Core/Scripts/LuaScript.h");
    }
    m_unk_2C = CLuaScriptManager::Singleton->GetFuncRef(name);
}

void CTriggerComponent::Init()
{
    m_unk_18 = m_componentTrigger->m_unk_20;

    const int targetId = m_componentTrigger->m_unk_2C;
    if (targetId < 0) {
        m_gameObject = CLevel::GetLevel()->GetPlayer();
    } else {
        CGameObject *targetObject = CLevel::GetLevel()->FindObjectInRooms(targetId);
        if (targetObject == 0) {
            printf("assert %s failed(%d) %s\n", "targetObj", 0x67,
                   "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/Gameplay/Core/Components/TriggerComponent.cpp");
        }
        m_gameObject = targetObject;
    }

    if (m_unk_C == 0) {
        IComponent *component = IComponent::m_gameObject->GetComponent(0x40);
        if (component != 0) {
            CBoxNodeComponent *boxComponent = static_cast<CBoxNodeComponent *>(component);
            CTriggerShapeAABB *shape = new CTriggerShapeAABB(
                IComponent::m_gameObject, &boxComponent->m_componentBuiltinBox);
            shape->m_unk_4.MinEdge.X = -1.0f;
            m_triggerShapeCylinder = reinterpret_cast<CTriggerShapeCylinder *>(shape);
            return;
        }

        component = IComponent::m_gameObject->GetComponent(0x42);
        if (component != 0) {
            CCylinderNodeComponent *cylinderComponent = static_cast<CCylinderNodeComponent *>(component);
            CTriggerShapeCylinder *shape = new CTriggerShapeCylinder();
            CGameObject *owner = IComponent::m_gameObject;
            shape->m_unk_4.X = owner->m_unk_58.X;
            shape->m_unk_4.Y = owner->m_unk_58.Y;
            shape->m_unk_4.Z = owner->m_unk_58.Z;

            const float height = cylinderComponent->m_componentBuiltinCylinder.m_unk_8
                * owner->m_scale.Z;
            shape->m_unk_10 = height + shape->m_unk_4.X;
            shape->m_unk_14 = height + shape->m_unk_4.Y;
            shape->m_unk_18 = shape->m_unk_4.Z + height;
            shape->m_unk_1C = cylinderComponent->m_componentBuiltinCylinder.m_unk_4
                * owner->m_scale.Z;
            shape->m_unk_10 = -1.0f;
            m_triggerShapeCylinder = shape;
            return;
        }
    }

    IComponent::m_gameObject->Enable(m_componentTrigger->m_unk_24);
    m_unk_C = 1;
}

void CTriggerComponent::Update(int)
{
    if (!m_unk_D)
        return;
    if (m_gameObject == 0)
        return;
    if (m_triggerShapeCylinder == 0)
        return;

    Capsule oldCapsule;
    oldCapsule.m_unk_0 = m_gameObject->m_unk_C0.X;
    oldCapsule.m_unk_4 = m_gameObject->m_unk_C0.Y;
    oldCapsule.m_unk_8 = m_gameObject->m_unk_C0.Z;
    const float oldHeight = m_gameObject->GetHeight();
    oldCapsule.m_unk_C.X = m_gameObject->m_unk_C0.X + oldHeight;
    oldCapsule.m_unk_C.Y = m_gameObject->m_unk_C0.Y + oldHeight;
    oldCapsule.m_unk_C.Z = m_gameObject->m_unk_C0.Z + oldHeight;
    oldCapsule.m_unk_18 = m_gameObject->GetRadius();

    Capsule currentCapsule;
    currentCapsule.m_unk_0 = m_gameObject->m_unk_58.X;
    currentCapsule.m_unk_4 = m_gameObject->m_unk_58.Y;
    currentCapsule.m_unk_8 = m_gameObject->m_unk_58.Z;
    const float currentHeight = m_gameObject->GetHeight();
    currentCapsule.m_unk_C.X = m_gameObject->m_unk_58.X + currentHeight;
    currentCapsule.m_unk_C.Y = m_gameObject->m_unk_58.Y + currentHeight;
    currentCapsule.m_unk_C.Z = m_gameObject->m_unk_58.Z + currentHeight;
    currentCapsule.m_unk_18 = m_gameObject->GetRadius();

    const bool intersectsOld = m_triggerShapeCylinder->IntersectWith(oldCapsule);
    const bool intersectsCurrent = m_triggerShapeCylinder->IntersectWith(currentCapsule);

    if (intersectsOld) {
        if (intersectsCurrent) {
            if (m_unk_28 >= 0)
                DoAction(0);
            return;
        }
    } else {
        if (intersectsCurrent) {
            if (m_unk_20 >= 0)
                DoAction(3);
            return;
        }

        Capsule transitionCapsule;
        transitionCapsule.m_unk_0 = m_gameObject->m_unk_C0.X;
        transitionCapsule.m_unk_4 = m_gameObject->m_unk_C0.Y;
        transitionCapsule.m_unk_8 = m_gameObject->m_unk_C0.Z;
        transitionCapsule.m_unk_C = m_gameObject->m_unk_58;
        transitionCapsule.m_unk_18 = 0.0f;

        if (!m_triggerShapeCylinder->IntersectWith(transitionCapsule)) {
            if (m_unk_2C >= 0)
                DoAction(1);
            return;
        }

        if (m_unk_20 >= 0)
            DoAction(3);
    }

    if (m_unk_24 >= 0)
        DoAction(2);
}
