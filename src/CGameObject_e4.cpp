#include "game/CGameObject.h"
#include "game/CLevel.h"
#include "game/TMaterial.h"
#include "game/CZone.h"
#include "game/CZoneSceneNode.h"
#include "game/IComponentEventListener.h"
#include "game/GlobalEventManager.h"
#include "glitch/core/CMatrix4.h"
#include "glitch/core/quaternion.h"
#include "glitch/core/triangle3d.h"
#include "glitch/core/vector3d.h"
#include "glitch/scene/IMesh.h"
#include "glitch/scene/ISceneNode.h"
#include "glitch/scene/CMeshSceneNode.h"
#include <stdio.h>

extern GlobalEventManager** g_005146e0;

void CGameObject::DetachPlayerEventsFromGlobalEventManager()
{
    if (!m_unk_175)
        return;

    for (std::map<unsigned int, std::set<IEventRecv*> >::iterator it = m_unk_4.begin();
         it != m_unk_4.end(); ++it) {
        if (!*g_005146e0) {
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x6b,
                   "../../src/Gameplay/Core/EventsManager/EventManager.h");
        }
        (*g_005146e0)->detach(it->first, static_cast<IEventRecv*>(this));
    }
}

void CGameObject::AttachAllEventsFromZone(CZone* zone)
{
    if (m_unk_175)
        return;

    for (std::map<unsigned int, std::set<IEventRecv*> >::iterator it = m_unk_4.begin();
         it != m_unk_4.end(); ++it) {
        zone->attach(it->first, static_cast<IEventRecv*>(this));
    }
}

void CGameObject::SetZone(CZone* zone)
{
    if (m_unk_CC == zone)
        return;

    if (m_unk_CC != 0) {
        if (!m_unk_175)
            m_unk_CC->RemoveObject(this);
        DetachAllEventsFromZone(m_unk_CC);
    } else {
        DetachEventsFromGlobalEventManager();
    }

    m_unk_CC = zone;
    if (zone == 0)
        return;

    if (!m_unk_175)
        zone->AddObject(this);

    if (m_sceneNode != 0 && m_unk_48 == 0)
        m_unk_CC->m_zoneSceneNode->addChild(m_sceneNode);

    AttachAllEventsFromZone(m_unk_CC);
}

void CGameObject::Invalidate()
{
    m_unk_50 = false;
    SetZone(0);
    SetVisible(false);
}

void CGameObject::ChangeZone(CZone* zone)
{
    CZone* oldZone = m_unk_CC;
    if (oldZone == zone)
        return;

    CZone* zones[2] = { oldZone, zone };
    for (int i = 0; i < m_componentListenerArray.m_unk_30; ++i)
        m_componentListenerArray.pad_0[i]->OnEvent(0x10, zones);

    if (m_unk_174) {
        if (m_unk_CC->m_unk_8C > 0)
            m_unk_CC->UnregisterActive();
        zone->RegisterActive();
    }

    SetZone(zone);
}

void CGameObject::SetPositionInternal(const glitch::core::vector3df& position)
{
    m_unk_C0 = m_unk_58;
    m_unk_58 = position;

    if (m_unk_CC == 0)
        return;

    glitch::core::vector3df start(m_unk_C0.X + 0.0f, m_unk_C0.Y + 0.0f,
                                 m_unk_C0.Z + 10.0f);
    glitch::core::vector3df end(position.X + 0.0f, position.Y + 0.0f,
                               position.Z + 10.0f);

    CZone* newZone = m_unk_CC->CheckChangedZone(start, end, 0);
    if (newZone == m_unk_CC)
        return;

    if (GetComponent(0x21) == 0)
        GetComponent(0x22);
    ChangeZone(newZone);
}

void CGameObject::SetPosition(const glitch::core::vector3df& position)
{
    SetPositionInternal(position);
    if (m_sceneNode != 0)
        m_sceneNode->setPosition(position);
}

void CGameObject::SnapToCollision()
{
    glitch::core::vector3df position = m_unk_58;
    glitch::core::vector3df hitPosition(0.0f, 0.0f, 0.0f);
    glitch::core::triangle3df hitTriangle = {};
    glitch::core::vector3df end(position.X, position.Y, position.Z - 10000.0f);
    ECollisionTypes collisionType;

    CLevel::GetLevel()->CollisionCheck(position, m_unk_CC, end, hitPosition,
                                       hitTriangle, collisionType, true);
    position.Z = hitPosition.Z;
    SetPosition(position);
}

void CGameObject::OnEvent(int event, const void* data)
{
    for (int i = 0; i < m_componentListenerArray.m_unk_30; ++i)
        m_componentListenerArray.pad_0[i]->OnEvent(event, data);
}

void CGameObject::Enable(bool enabled)
{
    if (m_unk_13C == enabled)
        return;

    SetVisible(enabled);
    m_unk_13C = enabled;

    if (m_unk_CC != 0 && m_unk_CC->m_unk_8C > 0) {
        if (enabled) {
            for (int i = 0; i < m_componentListenerArray.m_unk_30; ++i)
                m_componentListenerArray.pad_0[i]->OnEvent(0x11, 0);
        } else {
            for (int i = 0; i < m_componentListenerArray.m_unk_30; ++i)
                m_componentListenerArray.pad_0[i]->OnEvent(0x12, 0);
        }
    }

    if (m_unk_13C) {
        char eventData = 1;
        for (int i = 0; i < m_componentListenerArray.m_unk_30; ++i)
            m_componentListenerArray.pad_0[i]->OnEvent(0x15, &eventData);
        return;
    }

    char eventData = 0;
    for (int i = 0; i < m_componentListenerArray.m_unk_30; ++i)
        m_componentListenerArray.pad_0[i]->OnEvent(0x15, &eventData);
}

void CGameObject::BindParamsFromRTT(glitch::scene::ISceneNode* node)
{
    if (node->getType() == 0x6d656164 ||
        node->getType() == 0x73656164 ||
        node->getType() == 0x4d656164) {
        glitch::scene::IMesh* mesh =
            static_cast<glitch::scene::CMeshSceneNode*>(node)->getMesh().get();
        bool paramsFound = false;
        int materialCount = mesh->getMeshBufferCount();
        for (int i = 0; i < materialCount; ++i) {
            boost::intrusive_ptr<glitch::video::CMaterial> material = mesh->getMaterial(i);
            if (SetMaterialParamsFromRTT(material))
                paramsFound = true;
        }
        if (paramsFound)
            node->setRenderingLayer(0x2710);
    }

    for (glitch::scene::ISceneNode::ChildList::iterator child = node->m_children.begin(); child != node->m_children.end(); ++child)
        BindParamsFromRTT(&*child);
}

CGameObject::~CGameObject()
{
}

void CGameObject::GetQuaternionRotation(glitch::core::quaternion& rotation) const
{
    if (m_sceneNode != 0) {
        rotation = m_sceneNode->getRotation();
        return;
    }

    glitch::core::matrix4 matrix(glitch::core::matrix4::E_CONSTRUCTOR_0);
    for (int i = 0; i < 16; ++i)
        matrix.M[i] = 0.0f;
    matrix.M[0] = 1.0f;
    matrix.M[5] = 1.0f;
    matrix.M[10] = 1.0f;
    matrix.M[15] = 1.0f;
    matrix.definitelyIdentityMatrix = true;

    const float degreesToRadians = 0.017453292f;
    glitch::core::vector3df radians(m_unk_64.X * degreesToRadians,
                                   m_unk_64.Y * degreesToRadians,
                                   m_unk_64.Z * degreesToRadians);
    matrix.setRotationRadians(radians);
    rotation = matrix;
}

void CGameObject::SetNode(glitch::scene::ISceneNode* node)
{
    if (node != 0) {
        node->setPosition(m_unk_58);

        glitch::core::quaternion rotation = { 0.0f, 0.0f, 0.0f, 1.0f };
        GetQuaternionRotation(rotation);
        node->setRotation(rotation);
        node->setScale(m_scale);
        node->setID(m_unk_54);
    }

    m_sceneNode = node;
}
