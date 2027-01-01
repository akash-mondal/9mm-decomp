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
extern int k_004778f0[3];


extern glitch::IDevice *g_device;

void CHighwayComponent::Load(CMemoryStream *stream)
{
    if (stream != 0)
    {
        void *memory = ::operator new(sizeof(CComponentHighway));
        m_componentHighway = new (memory) CComponentHighway();
        m_componentHighway->Load(stream);
    }
    else
    {
        m_componentHighway = static_cast<CComponentHighway *>(m_unk_8);
    }

    if (m_componentHighway == 0)
        printf("assert %s failed(%d) %s\n", "m_pLocalTemplate", 0x5f, "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/Gameplay/Core/Components/HighwayComponent.cpp");

    char nodeName[64];
    glitch::scene::ISceneNode *lastNode = 0;
    for (unsigned int i = 0; i < m_componentHighway->m_unk_4.size(); ++i)
    {
        SegmentInfo info;
        lastNode = 0;
        for (int j = 0; j < m_componentHighway->m_unk_4[i].m_unk_4; ++j)
        {
            glitch::scene::ISceneNode *node = ConstructColladaScene(m_componentHighway->m_unk_4[i].m_unk_0.c_str());
            lastNode = node;
            node->setVisible(false);
            lastNode = node;
            m_gameObject->GetSceneNode()->addChild(node);
            info.m_unk_4.push_back(node);

            std::vector<glitch::scene::ISceneNode *> signNodes;
            std::vector<int> signTypes;
            const char *patterns[3] = {
                "RoadSign_Left_%03d-node",
                "RoadSign_Right_%03d-node",
                "RoadSign_Top_%03d-node"
            };
            for (int t = 0; t < 3; ++t)
            {
                for (int s = 0;; ++s)
                {
                    glitch::scene::ISceneNode *signNode = node->getSceneNodeFromUID(nodeName);
                    sprintf(nodeName, patterns[t], s);
                    if (signNode == 0)
                        break;
                    signNodes.push_back(signNode);
                    signTypes.push_back(k_004778f0[t]);
                }
            }
            info.m_unk_10.push_back(signNodes);
            info.m_unk_1C.push_back(signTypes);
        }

        if (lastNode != 0)
        {
            const glitch::core::aabbox3df &bbox = lastNode->getBoundingBox();
            info.m_unk_0 = bbox.MaxEdge.Y;
        }
        m_unk_14.push_back(info);
    }

    const glitch::core::stringc &order = m_componentHighway->m_unk_10;
    int len = static_cast<int>(order.size());
    size_t pos = order.find_first_not_of(" ,;", 0);
    while (pos != glitch::core::stringc::npos && static_cast<int>(pos) < len)
    {
        Segment seg;
        sscanf(order.c_str() + pos, "%d", &seg.m_unk_0);
        --seg.m_unk_0;
        seg.m_unk_4 = m_unk_14[seg.m_unk_0].m_unk_0;
        seg.m_unk_8 = m_unk_14[seg.m_unk_0].m_unk_4[0];
        m_unk_20.push_back(seg);
        pos = order.find_first_of(" ,;", pos);
        if (pos == glitch::core::stringc::npos)
            break;
        pos = order.find_first_not_of(" ,;", pos);
    }

    m_unk_2C = 0;
    m_unk_30 = 0;
    m_unk_34 = 0.0f;
    m_unk_38 = m_componentHighway->m_unk_14;
    m_unk_3C = 3.4028235e+38f;
    m_unk_40 = -1;
    m_unk_44 = -1.0f;
}

void CHighwayComponent::Update(int dtMs)
{
    m_unk_2C += dtMs;
    m_unk_34 += static_cast<float>(dtMs) * m_unk_38 * 0.02777778f;

    while (m_unk_34 >= m_unk_20[m_unk_30].m_unk_4)
    {
        m_unk_34 -= m_unk_20[m_unk_30].m_unk_4;
        int nextIdx = m_unk_30 + 1;
        int numSegments = static_cast<int>(m_unk_20.size());
        if (nextIdx < 0)
            nextIdx += numSegments;
        else if (nextIdx >= numSegments)
            nextIdx -= numSegments;
        m_unk_30 = nextIdx;
    }

    float minDist = 100000.0f;
    float backDist = -1000.0f;
    glitch::scene::CCameraSceneNode *camera = g_device->m_unk_1C->m_cameraSceneNode;
    if (camera != 0)
    {
        const glitch::core::vector3df &direction = camera->getViewFrustum().m_planes[glitch::scene::SViewFrustum::PLANE_FAR].Normal;
        float dot = m_gameObject->m_unk_A8.X * direction.X +
                    m_gameObject->m_unk_A8.Y * direction.Y +
                    m_gameObject->m_unk_A8.Z * direction.Z;
        if (dot < 0.0f)
        {
            minDist = 1000.0f;
            backDist = -100000.0f;
        }
    }

    float curDist = -m_unk_34;
    unsigned int curIdx = m_unk_30;
    int curInt = static_cast<int>(curDist);
    while (static_cast<float>(curInt) > backDist)
    {
        int prevIdx = curIdx - 1;
        int numSegments = static_cast<int>(m_unk_20.size());
        if (prevIdx < 0)
            curIdx = prevIdx + numSegments;
        else if (prevIdx >= numSegments)
            curIdx = prevIdx - numSegments;
        else
            curIdx = prevIdx;
        curDist = static_cast<float>(curInt) - m_unk_20[curIdx].m_unk_4;
        curInt = static_cast<int>(curDist);
    }

    for (unsigned int i = 0; i < m_unk_14.size(); ++i)
    {
        for (unsigned int j = 0; j < m_unk_14[i].m_unk_4.size(); ++j)
        {
            m_unk_14[i].m_unk_4[j]->setVisible(false);
            m_unk_14[i].m_unk_28 = 0;
        }
    }

    float nearestSignDist = 3.4028235e+38f;
    int nearestSignType = -1;
    EvGeneric ev;
    int idx = curIdx;
    int curDistInt = curInt;
    while (true)
    {
        glitch::core::vector3df pos;
        float distF = static_cast<float>(curDistInt);
        Segment &seg = m_unk_20[idx];
        if (distF < minDist)
        {
            SegmentInfo &info = m_unk_14[seg.m_unk_0];
            unsigned int used = static_cast<unsigned int>(info.m_unk_28);
            if (used < info.m_unk_4.size())
            {
                glitch::scene::ISceneNode *node = info.m_unk_4[used];
                std::vector<glitch::scene::ISceneNode *> &signNodes = info.m_unk_10[used];
                std::vector<int> &signTypes = info.m_unk_1C[used];
                info.m_unk_28 = static_cast<int>(used + 1);
                node->setVisible(true);

                pos = m_componentHighway->m_unk_18 + glitch::core::vector3df(0.0f, distF, 0.0f);
                node->setPosition(pos);

                for (unsigned int s = 0; s < signNodes.size(); ++s)
                {
                    const glitch::core::vector3df &signPos = signNodes[s]->getPosition();
                    float signDist = distF + signPos.Y;
                    const int isNearer = signDist > -200.0f && signDist < nearestSignDist;
                    if (isNearer)
                    {
                        nearestSignType = signTypes[s];
                        nearestSignDist = signDist;
                    }
                }
            }
        }

        int numSegments = static_cast<int>(m_unk_20.size());
        int nextIdx = idx + 1;
        if (nextIdx < 0)
            nextIdx += numSegments;
        else if (nextIdx >= numSegments)
            nextIdx -= numSegments;
        idx = nextIdx;
        if (idx == curIdx)
            break;
        curDistInt = static_cast<int>(seg.m_unk_4 + distF);
    }

    if (m_unk_44 > 0.0f && nearestSignDist < m_unk_44 && m_unk_44 < m_unk_3C)
    {
        ev.m_unk_4 = 0x23;
        if (GlobalEventManager::Singleton == 0)
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x6b, "../../src/Gameplay/Core/EventsManager/EventManager.h");
        GlobalEventManager::Singleton->raiseSync(ev);
        m_unk_44 = -1.0f;
    }

    m_unk_3C = nearestSignDist;
    m_unk_40 = nearestSignType;
}
