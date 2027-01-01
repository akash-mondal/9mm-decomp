#include "glitch/ps/PSConstants.h"
#include "game/CHighwayComponent.h"
#include "game/CComponentHighway.h"
#include "glitch/scene/ISceneNode.h"
#include "game/CContainerSegment.h"
#include "game/CGameObject.h"
#include "game/CLevel.h"
#include "game/EventManager.h"
#include "game/IEvent.h"
#include "glitch/core/vector3d.h"
#include <cstdio>
#include "game/EvGeneric.h"
#include "game/GlobalEventManager.h"
#include "glitch/IDevice.h"
#include "glitch/scene/CSceneManager.h"
#include "glitch/scene/CCameraSceneNode.h"


CHighwayComponent::CHighwayComponent(CGameObject *gameObject)
    : IComponent(gameObject), m_componentHighway(NULL)
{
    m_unk_2C = 0;
    m_unk_30 = 0;
    m_unk_34 = 0.0f;
    m_unk_38 = 100.0f;
    m_unk_3C = 3.4028235e38f;
    m_unk_40 = -1;
    m_unk_44 = -1.0f;
}

void CHighwayComponent::ResetComponent()
{
    m_unk_2C = 0;
    m_unk_30 = 0;
    m_unk_34 = 0.0f;
    m_unk_38 = m_componentHighway->m_unk_14;
    m_unk_3C = 3.4028235e38f;
    m_unk_40 = -1;
    m_unk_44 = -1.0f;
}

int CHighwayComponent::GetType() const
{
    return 10;
}

void CHighwayComponent::WaitForSign(int signSeconds)
{
    m_unk_44 = static_cast<float>(signSeconds) * m_unk_38 * 0.02777778f;
}

void CHighwayComponent::Init()
{
}

void CHighwayComponent::ReInit()
{
}

void CHighwayComponent::OnEvent(int, const void *)
{
}

CHighwayComponent::~CHighwayComponent()
{
    if (m_componentHighway != NULL && m_componentHighway != m_unk_8) {
        delete m_componentHighway;
    }

    for (int i = 0; i < m_unk_14.size(); ++i) {
        for (int j = 0; j < m_unk_14[i].m_unk_4.size(); ++j) {
            m_unk_14[i].m_unk_4[j]->remove();
            m_unk_14[i].m_unk_4[j]->drop();
        }
    }
}


extern glitch::scene::ISceneNode *ConstructColladaScene(const char *path);


extern glitch::IDevice *g_device;

template<class T> static inline int WrapIndex(int index, const std::vector<T> &items)
{
    const int count = items.size();
    if (index < 0)
        index += count;
    else if (index >= count)
        index -= count;
    return index;
}

template<class T> static inline T &GetAt(std::vector<T> &items, int index)
{
    return items[index];
}

static inline bool IsDifferent(const int &a, const int &b)
{
    return a != b;
}

void CHighwayComponent::Load(CMemoryStream *stream)
{
    if (stream) {
        m_componentHighway = new CComponentHighway();
        m_componentHighway->Load(stream);
    } else {
        m_componentHighway = static_cast<CComponentHighway *>(m_unk_8);
    }
    if (!m_componentHighway)
        printf("assert %s failed(%d) %s\n", "m_pLocalTemplate", 0x5f, "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/Gameplay/Core/Components/HighwayComponent.cpp");

    for (int i = 0; i < m_componentHighway->m_unk_4.size(); ++i) {
        SegmentInfo info;
        glitch::scene::ISceneNode *node;
        for (int j = 0; j < m_componentHighway->m_unk_4[i].m_unk_4; ++j) {
            node = ConstructColladaScene(m_componentHighway->m_unk_4[i].m_unk_0.c_str());
            node->setVisible(false);
            m_gameObject->GetSceneNode()->addChild(node);
            info.m_unk_4.push_back(node);

            std::vector<glitch::scene::ISceneNode *> signNodes;
            std::vector<int> signTypes;
            const char *patterns[] = { "RoadSign_Left_%03d-node", "RoadSign_Right_%03d-node", "RoadSign_Top_%03d-node" };
            static const int search_type[] = { 0, 1, 2 };
            for (int type = 0; type < 3; ++type) {
                for (int sign = 0;; ++sign) {
                    char nodeName[64];
                    sprintf(nodeName, patterns[type], sign);
                    glitch::scene::ISceneNode *signNode = node->getSceneNodeFromUID(nodeName);
                    if (!signNode)
                        break;
                    signNodes.push_back(signNode);
                    signTypes.push_back(search_type[type]);
                }
            }
            info.m_unk_10.push_back(signNodes);
            info.m_unk_1C.push_back(signTypes);
        }
        if (node)
            info.m_unk_0 = node->getBoundingBox().MaxEdge.Y;
        m_unk_14.push_back(info);
    }

    const glitch::core::stringc &order = m_componentHighway->m_unk_10;
    const int length = order.length();
    int position = order.find_first_not_of(" ,;", 0);
    while (position != -1 && position < length) {
        Segment segment;
        sscanf(order.c_str() + position, "%d", &segment.m_unk_0);
        --segment.m_unk_0;
        segment.m_unk_4 = m_unk_14[segment.m_unk_0].m_unk_0;
        segment.m_unk_8 = m_unk_14[segment.m_unk_0].m_unk_4[0];
        m_unk_20.push_back(segment);
        position = order.find_first_of(" ,;", position);
        if (position == -1)
            break;
        position = order.find_first_not_of(" ,;", position);
    }

    m_unk_2C = 0;
    m_unk_30 = 0;
    m_unk_34 = 0.0f;
    m_unk_38 = m_componentHighway->m_unk_14;
    m_unk_3C = 3.4028235e38f;
    m_unk_40 = -1;
    m_unk_44 = -1.0f;
}

static inline bool inl0(const float signDistance, float nearestDistance) { return signDistance < nearestDistance; }

void CHighwayComponent::Update(int dt)
{
    m_unk_2C += dt;
    m_unk_34 += dt * m_unk_38 * 0.02777778f;
    while (m_unk_34 >= m_unk_20[m_unk_30].m_unk_4) {
        m_unk_34 -= m_unk_20[m_unk_30].m_unk_4;
        m_unk_30 = WrapIndex(m_unk_30 + 1, m_unk_20);
    }

    glitch::scene::CCameraSceneNode *camera = g_device->m_unk_1C->m_cameraSceneNode;
    bool isBehind = false;
    if (camera)
        isBehind = m_gameObject->m_unk_A8.dotProduct(camera->getViewFrustum().m_planes[glitch::scene::SViewFrustum::PLANE_FAR].Normal) < 0.0f;
    float maxDistance;
    float minDistance;
    if (!isBehind) {
        maxDistance = 100000.0f;
        minDistance = -1000.0f;
    } else {
        maxDistance = 1000.0f;
        minDistance = -100000.0f;
    }

    int first = m_unk_30;
    int distance = -m_unk_34;
    while (distance > minDistance) {
        first = WrapIndex(first - 1, m_unk_20);
        distance -= m_unk_20[first].m_unk_4;
    }

    for (unsigned int i = 0; i < m_unk_14.size(); ++i) {
        for (unsigned int j = 0; j < m_unk_14[i].m_unk_4.size(); ++j) {
            m_unk_14[i].m_unk_4[j]->setVisible(false);
            m_unk_14[i].m_unk_28 = 0;
        }
    }

    float nearestDistance = 3.4028235e38f;
    int nearestType = -1;
    int index = first;
    int current = distance;
    do {
        const glitch::core::vector3df offset(0.0f, current, 0.0f);
        const Segment &segment = m_unk_20[index];
        SegmentInfo &info = m_unk_14[segment.m_unk_0];
        if (offset.Y < maxDistance) {
            if (info.m_unk_28 < info.m_unk_4.size()) {
                const int used = info.m_unk_28;
                glitch::scene::ISceneNode *node = info.m_unk_4[used];
                std::vector<glitch::scene::ISceneNode *> &signNodes = info.m_unk_10[used];
                std::vector<int> &signTypes = info.m_unk_1C[used];
                ++info.m_unk_28;
                node->setVisible(true);
                node->setPosition(offset + m_componentHighway->m_unk_18);
                for (unsigned int i = 0; i < signNodes.size(); ++i) {
                    const float signDistance = offset.Y + signNodes[i]->getPosition().Y;
                    if (signDistance > -200.0f && inl0(signDistance, nearestDistance)) {
                        nearestType = signTypes[i];
                        nearestDistance = signDistance;
                    }
                }
            }
        }
        current = segment.m_unk_4 + offset.Y;
        index = WrapIndex(index + 1, m_unk_20);
    } while (IsDifferent(((int)index), first));

    if (m_unk_44 > 0.0f && m_unk_44 > nearestDistance && m_unk_44 < m_unk_3C) {
        GlobalEventManager::GetInstance()->raiseSync(EvGeneric(0x23));
        m_unk_44 = -1.0f;
    }
    m_unk_3C = nearestDistance;
    m_unk_40 = nearestType;
}
