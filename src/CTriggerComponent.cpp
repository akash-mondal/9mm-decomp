#include "game/CComponentTrigger.h"
#include "functions.h"
#include "globals.h"
#include "game/CMemoryStream.h"
#include "game/CTriggerComponent.h"
#include "game/CComponentBase.h"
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
#include "game/CTriggerShapeBox.h"
#include "glitch/core/line3d.h"

static inline glitch::core::matrix4::eConstructor InitializeTriggerBox(glitch::core::aabbox3df &box)
{
    box.MinEdge.X = -1.0f;
    box.MinEdge.Y = -1.0f;
    box.MinEdge.Z = -1.0f;
    box.MaxEdge.X = 1.0f;
    box.MaxEdge.Y = 1.0f;
    box.MaxEdge.Z = 1.0f;
    return glitch::core::matrix4::E_CONSTRUCTOR_2;
}

DEFINED_IN_HEADER(CComponentTrigger::~CComponentTrigger() {})

void CComponentTrigger::Load(CMemoryStream *memoryStream)
{
    m_unk_4 = memoryStream->ReadInt();
    m_unk_8.X = memoryStream->ReadFloat();
    m_unk_8.Y = memoryStream->ReadFloat();
    m_unk_8.Z = memoryStream->ReadFloat();
    m_unk_14.X = memoryStream->ReadFloat();
    m_unk_14.Y = memoryStream->ReadFloat();
    m_unk_14.Z = memoryStream->ReadFloat();
    m_unk_20 = memoryStream->ReadInt();
    m_unk_24 = memoryStream->ReadChar() != '\0';
    memoryStream->ReadString(m_unk_28);
    m_unk_2C = memoryStream->ReadInt();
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
            shape->m_unk_10 = shape->m_unk_4.Y + height;
            shape->m_unk_14 = shape->m_unk_4.Y + height;
            shape->m_unk_18 = shape->m_unk_4.Z + height;
            shape->m_unk_1C = cylinderComponent->m_componentBuiltinCylinder.m_unk_4
                * owner->m_scale.Z;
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
    oldCapsule.m_unk_0.X = m_gameObject->m_unk_C0.X;
    oldCapsule.m_unk_0.Y = m_gameObject->m_unk_C0.Y;
    oldCapsule.m_unk_0.Z = m_gameObject->m_unk_C0.Z;
    const float oldHeight = m_gameObject->GetHeight();
    oldCapsule.m_unk_C.X = m_gameObject->m_unk_C0.X + oldHeight;
    oldCapsule.m_unk_C.Y = m_gameObject->m_unk_C0.Y + oldHeight;
    oldCapsule.m_unk_C.Z = m_gameObject->m_unk_C0.Z + oldHeight;
    oldCapsule.m_unk_18 = m_gameObject->GetRadius();

    Capsule currentCapsule;
    currentCapsule.m_unk_0.X = m_gameObject->m_unk_58.X;
    currentCapsule.m_unk_0.Y = m_gameObject->m_unk_58.Y;
    currentCapsule.m_unk_0.Z = m_gameObject->m_unk_58.Z;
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
        transitionCapsule.m_unk_0.X = m_gameObject->m_unk_C0.X;
        transitionCapsule.m_unk_0.Y = m_gameObject->m_unk_C0.Y;
        transitionCapsule.m_unk_0.Z = m_gameObject->m_unk_C0.Z;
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
    componentBase->m_unk_8.X = m_componentTrigger->m_unk_8.X;
    componentBase->m_unk_8.Y = m_componentTrigger->m_unk_8.Y;
    componentBase->m_unk_8.Z = m_componentTrigger->m_unk_8.Z;
    componentBase->m_unk_14 = glitch::core::vector3df(0.0f, 0.0f, 0.0f);
    componentBase->m_unk_20.X = m_componentTrigger->m_unk_14.X;
    componentBase->m_unk_20.Y = m_componentTrigger->m_unk_14.Y;
    componentBase->m_unk_20.Z = m_componentTrigger->m_unk_14.Z;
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

bool CTriggerShapeBox::IntersectWith(const Capsule &capsule)
{
    glitch::core::line3df line;
    line.start.X = capsule.m_unk_0.X * m_unk_1C.M[0] + capsule.m_unk_0.Y * m_unk_1C.M[4] + capsule.m_unk_0.Z * m_unk_1C.M[8] + m_unk_1C.M[12];
    line.start.Y = capsule.m_unk_0.X * m_unk_1C.M[1] + capsule.m_unk_0.Y * m_unk_1C.M[5] + capsule.m_unk_0.Z * m_unk_1C.M[9] + m_unk_1C.M[13];
    line.start.Z = capsule.m_unk_0.X * m_unk_1C.M[2] + capsule.m_unk_0.Y * m_unk_1C.M[6] + capsule.m_unk_0.Z * m_unk_1C.M[10] + m_unk_1C.M[14];
    line.end.X = capsule.m_unk_C.X * m_unk_1C.M[0] + capsule.m_unk_C.Y * m_unk_1C.M[4] + capsule.m_unk_C.Z * m_unk_1C.M[8] + m_unk_1C.M[12];
    line.end.Y = capsule.m_unk_C.X * m_unk_1C.M[1] + capsule.m_unk_C.Y * m_unk_1C.M[5] + capsule.m_unk_C.Z * m_unk_1C.M[9] + m_unk_1C.M[13];
    line.end.Z = capsule.m_unk_C.X * m_unk_1C.M[2] + capsule.m_unk_C.Y * m_unk_1C.M[6] + capsule.m_unk_C.Z * m_unk_1C.M[10] + m_unk_1C.M[14];

    float startTime;
    float endTime;
    return m_unk_4.intersectsWithSegment(line, startTime, endTime);
}

void CTriggerComponent::SaveSave(CMemoryStream *memoryStream)
{
    memoryStream->Write(m_unk_18);
}

void CTriggerComponent::SaveLoad(CMemoryStream *memoryStream)
{
    memoryStream->Read(m_unk_18);
}

CTriggerShapeBox::CTriggerShapeBox(CGameObject *object, const CComponentBuiltinBox *component)
    : m_unk_1C(InitializeTriggerBox(m_unk_4))
{
    const glitch::core::vector3df &size = component->m_unk_4;
    m_unk_4.MinEdge = glitch::core::vector3df(size.X * -0.5f, size.Y * -0.5f, 0.0f);
    m_unk_4.MaxEdge = glitch::core::vector3df(size.X * 0.5f, size.Y * 0.5f, size.Z);

    glitch::core::matrix4 transform(glitch::core::matrix4::E_CONSTRUCTOR_2);
    transform.M[12] = object->m_unk_58.X;
    transform.M[13] = object->m_unk_58.Y;
    transform.M[14] = object->m_unk_58.Z;
    transform.definitelyIdentityMatrix = false;

    const float degreesToRadians = 0.017453292519943295f;
    const glitch::core::vector3df rotation(
        object->m_unk_64.X * degreesToRadians,
        object->m_unk_64.Y * degreesToRadians,
        object->m_unk_64.Z * degreesToRadians);
    transform.setRotationRadians(rotation);
    transform.postScale(object->m_scale);
    transform.getInverse(m_unk_1C);
}

bool CTriggerShapeAABB::IntersectWith(const Capsule &capsule)
{
    glitch::core::line3d<float> a_line3d;
    float amount;
    float amount2;
    a_line3d.start.X = capsule.m_unk_0.X;
    a_line3d.start.Y = capsule.m_unk_0.Y;
    a_line3d.start.Z = capsule.m_unk_0.Z;
    a_line3d.end.X = capsule.m_unk_C.X;
    a_line3d.end.Y = capsule.m_unk_C.Y;
    a_line3d.end.Z = capsule.m_unk_C.Z;
    return m_unk_4.intersectsWithSegment(a_line3d, *&amount, amount2);
}

bool CTriggerShapeCylinder::IntersectWith(const Capsule &capsule)
{
    if (capsule.m_unk_0.Z > m_unk_18 || m_unk_4.Z > capsule.m_unk_C.Z)
        return false;

    const float deltaX = m_unk_4.X - capsule.m_unk_0.X;
    const float deltaY = m_unk_4.Y - capsule.m_unk_0.Y;
    const float radius = m_unk_1C + capsule.m_unk_18;
    return !(deltaX * deltaX + deltaY * deltaY > radius * radius);
}

int CTriggerComponent::GetType() const
{
    return 5;
}
