#include "game/CTriggerComponent.h"
#include "game/CBoxNodeComponent.h"
#include "game/CComponentBase.h"
#include "game/CComponentBuiltinBox.h"
#include "game/CComponentBuiltinCylinder.h"
#include "game/CComponentTrigger.h"
#include "game/CCylinderNodeComponent.h"
#include "game/CGameObject.h"
#include "game/CLevel.h"
#include "game/CLuaScriptManager.h"
#include "game/CMemoryStream.h"
#include "game/CTriggerShapeAABB.h"
#include "game/CTriggerShapeBox.h"
#include "game/CTriggerShapeCylinder.h"
#include "game/Capsule.h"
#include "glitch/core/line3d.h"
#include <stdio.h>

#define TRIGGER_COMPONENT_SOURCE "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/Gameplay/Core/Components/TriggerComponent.cpp"

enum ETriggerAction { ACTION_WHILE_IN, ACTION_WHILE_OUT, ACTION_EXIT, ACTION_ENTER };
static const int BOX_NODE_COMPONENT = 0x40;
static const int CYLINDER_NODE_COMPONENT = 0x42;

DEFINED_IN_HEADER(CComponentTrigger::~CComponentTrigger() {})

int CTriggerComponent::GetType() const
{
    return 5;
}

bool CTriggerShapeCylinder::IntersectWith(const Capsule &capsule)
{
    if (capsule.m_unk_0.Z > m_unk_4.m_unk_C.Z || m_unk_4.m_unk_0.Z > capsule.m_unk_C.Z)
        return false;

    const float deltaX = m_unk_4.m_unk_0.X - capsule.m_unk_0.X;
    const float deltaY = m_unk_4.m_unk_0.Y - capsule.m_unk_0.Y;
    const float radius = m_unk_4.m_unk_18 + capsule.m_unk_18;
    return !(deltaX * deltaX + deltaY * deltaY > radius * radius);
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

CTriggerShapeBox::CTriggerShapeBox(CGameObject *object, const CComponentBuiltinBox *box)
    : m_unk_1C(glitch::core::matrix4::E_CONSTRUCTOR_2)
{
    m_unk_4.MinEdge = glitch::core::vector3df(box->m_unk_4.X * -0.5f, box->m_unk_4.Y * -0.5f, 0.0f);
    m_unk_4.MaxEdge = glitch::core::vector3df(box->m_unk_4.X * 0.5f, box->m_unk_4.Y * 0.5f, box->m_unk_4.Z);

    glitch::core::matrix4 transform(glitch::core::matrix4::E_CONSTRUCTOR_2);
    transform.setTranslation(object->m_unk_58);
    transform.setRotationDegrees(object->m_unk_64);
    transform.postScale(object->m_scale);
    transform.getInverse(m_unk_1C);
}

void CTriggerComponent::ResetComponent()
{
    m_unk_18 = m_componentTrigger->m_unk_20;
    IComponent::m_gameObject->Enable(m_componentTrigger->m_unk_24);
}

void CTriggerComponent::SaveLoad(CMemoryStream *memoryStream)
{
    memoryStream->Read(m_unk_18);
}

void CTriggerComponent::SaveSave(CMemoryStream *memoryStream)
{
    memoryStream->Write(m_unk_18);
}

CTriggerComponent::~CTriggerComponent()
{
    if (m_triggerShapeCylinder)
        delete m_triggerShapeCylinder;
    if (m_componentTrigger && m_componentTrigger != m_unk_8)
        delete m_componentTrigger;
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

CTriggerShapeAABB::CTriggerShapeAABB(CGameObject *object, const CComponentBuiltinBox *box)
{
    m_unk_4.MinEdge = glitch::core::vector3df(box->m_unk_4.X * -0.5f, box->m_unk_4.Y * -0.5f, 0.0f);
    m_unk_4.MaxEdge = glitch::core::vector3df(box->m_unk_4.X * 0.5f, box->m_unk_4.Y * 0.5f, box->m_unk_4.Z);

    glitch::core::matrix4 transform(glitch::core::matrix4::E_CONSTRUCTOR_2);
    transform.setTranslation(object->m_unk_58);
    transform.postScale(object->m_scale);
    transform.transformBox(m_unk_4);
}

CTriggerComponent::CTriggerComponent(CGameObject *gameObject)
    : IComponent(gameObject), m_gameObject(NULL), m_triggerShapeCylinder(NULL),
      m_unk_20(-1), m_unk_24(-1), m_unk_28(-1), m_unk_2C(-1)
{
}

void CTriggerComponent::Load(CMemoryStream *stream)
{
    if (stream) {
        m_componentTrigger = new CComponentTrigger();
        m_componentTrigger->Load(stream);
    } else {
        m_componentTrigger = static_cast<CComponentTrigger *>(m_unk_8);
    }
    if (!m_componentTrigger)
        printf("assert %s failed(%d) %s\n", "m_pLocalTemplate", 62, TRIGGER_COMPONENT_SOURCE);

    CComponentBase *base = new CComponentBase();
    base->m_unk_4 = m_componentTrigger->m_unk_4;
    base->m_unk_8 = m_componentTrigger->m_unk_8;
    base->m_unk_20 = m_componentTrigger->m_unk_14;
    base->m_unk_2C = m_componentTrigger->m_unk_24;
    IComponent::m_gameObject->InitComponentBase(base, true);

    const char *script = m_componentTrigger->m_unk_28.c_str();
    const int scriptLength = m_componentTrigger->m_unk_28.length();
    CLuaScriptManager::GetInstance()->LoadFromBuffer(script, scriptLength, "trigger", true);

    char name[128];
    sprintf(name, "Obj%d_OnEnter", m_componentTrigger->m_unk_4);
    m_unk_20 = CLuaScriptManager::GetInstance()->GetFuncRef(name);
    sprintf(name, "Obj%d_OnExit", m_componentTrigger->m_unk_4);
    m_unk_24 = CLuaScriptManager::GetInstance()->GetFuncRef(name);
    sprintf(name, "Obj%d_WhileIn", m_componentTrigger->m_unk_4);
    m_unk_28 = CLuaScriptManager::GetInstance()->GetFuncRef(name);
    sprintf(name, "Obj%d_WhileOut", m_componentTrigger->m_unk_4);
    m_unk_2C = CLuaScriptManager::GetInstance()->GetFuncRef(name);
}

void CTriggerComponent::DoAction(int action)
{
    int function;
    switch (action) {
    case ACTION_ENTER:
        function = m_unk_20;
        if (function < 0)
            return;
        CLuaScriptManager::GetInstance()->StartFunction(function, 0, NULL);
        break;
    case ACTION_EXIT:
        function = m_unk_24;
        if (function < 0)
            return;
        CLuaScriptManager::GetInstance()->StartFunction(function, 0, NULL);
        break;
    case ACTION_WHILE_IN:
        function = m_unk_28;
        if (function < 0)
            return;
        CLuaScriptManager::GetInstance()->StartFunction(function, 0, NULL);
        break;
    case ACTION_WHILE_OUT:
        function = m_unk_2C;
        if (function < 0)
            return;
        CLuaScriptManager::GetInstance()->StartFunction(function, 0, NULL);
        break;
    }

    if (m_unk_18 > 0) {
        --m_unk_18;
        if (m_unk_18 == 0)
            IComponent::m_gameObject->Enable(false);
    }
}

void CTriggerComponent::Update(int)
{
    if (!m_unk_D || !m_gameObject || !m_triggerShapeCylinder)
        return;

    Capsule previous;
    Capsule current;
    previous.m_unk_0 = m_gameObject->m_unk_C0;
    previous.m_unk_C = m_gameObject->m_unk_C0 + m_gameObject->GetHeight();
    previous.m_unk_18 = m_gameObject->GetRadius();
    current.m_unk_0 = m_gameObject->m_unk_58;
    current.m_unk_C = m_gameObject->m_unk_58 + m_gameObject->GetHeight();
    current.m_unk_18 = m_gameObject->GetRadius();

    const bool wasInside = m_triggerShapeCylinder->IntersectWith(previous);
    const bool isInside = m_triggerShapeCylinder->IntersectWith(current);

    if (!wasInside) {
        if (!isInside) {
            // fast objects can cross the whole trigger in one frame
            Capsule path;
            path.m_unk_0 = m_gameObject->m_unk_C0;
            path.m_unk_C = m_gameObject->m_unk_58;
            if (m_triggerShapeCylinder->IntersectWith(path)) {
                if (m_unk_20 >= 0)
                    DoAction(ACTION_ENTER);
                if (m_unk_24 >= 0)
                    DoAction(ACTION_EXIT);
            } else if (m_unk_2C >= 0) {
                DoAction(ACTION_WHILE_OUT);
            }
        } else if (m_unk_20 >= 0) {
            DoAction(ACTION_ENTER);
        }
    } else {
        if (!isInside) {
            if (m_unk_24 >= 0)
                DoAction(ACTION_EXIT);
        } else if (m_unk_28 >= 0) {
            DoAction(ACTION_WHILE_IN);
        }
    }
}

void CTriggerComponent::Init()
{
    m_unk_18 = m_componentTrigger->m_unk_20;

    const int targetId = m_componentTrigger->m_unk_2C;
    if (targetId < 0) {
        m_gameObject = CLevel::GetLevel()->GetPlayer();
    } else {
        CGameObject *targetObj = CLevel::GetLevel()->FindObjectInRooms(targetId);
        if (!targetObj)
            printf("assert %s failed(%d) %s\n", "targetObj", 103, TRIGGER_COMPONENT_SOURCE);
        m_gameObject = targetObj;
    }

    if (!m_unk_C) {
        CBoxNodeComponent *box = static_cast<CBoxNodeComponent *>(IComponent::m_gameObject->GetComponent(BOX_NODE_COMPONENT));
        if (box) {
            m_triggerShapeCylinder = new CTriggerShapeAABB(IComponent::m_gameObject, &box->m_componentBuiltinBox);
            return;
        }

        CCylinderNodeComponent *cylinder =
            static_cast<CCylinderNodeComponent *>(IComponent::m_gameObject->GetComponent(CYLINDER_NODE_COMPONENT));
        if (cylinder) {
            m_triggerShapeCylinder = new CTriggerShapeCylinder(IComponent::m_gameObject, &cylinder->m_componentBuiltinCylinder);
            return;
        }
    }

    IComponent::m_gameObject->Enable(m_componentTrigger->m_unk_24);
    m_unk_C = true;
}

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

CComponentTrigger::CComponentTrigger()
{
}
