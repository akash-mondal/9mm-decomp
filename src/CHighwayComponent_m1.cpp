#include "game/CHighwayComponent.h"
#include "game/CComponentHighway.h"
#include "game/CContainerSegment.h"
#include "game/CGameObject.h"
#include "game/CLevel.h"
#include "game/EventManager.h"
#include "game/IEvent.h"
#include "glitch/core/vector3d.h"
#include "glitch/scene/ISceneNode.h"
#include <cstdio>

extern glitch::scene::ISceneNode *ConstructColladaScene(const char *path);
extern int k_004778f0[3];
#include "game/EvGeneric.h"
#include "game/GlobalEventManager.h"
#include "glitch/IDevice.h"
#include "glitch/scene/CSceneManager.h"
#include "glitch/scene/CCameraSceneNode.h"

extern glitch::IDevice *g_device;

void CHighwayComponent::Load(CMemoryStream *stream)
{
    if (stream != 0)
    {
        m_componentHighway = new CComponentHighway();
        m_componentHighway->Load(stream);
    }
    else
    {
        m_componentHighway = static_cast<CComponentHighway *>(m_unk_8);
    }

    if (m_componentHighway == 0)
        printf("assert %s failed(%d) %s\n", "m_pLocalTemplate", 0x5f, "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/Gameplay/Core/Components/HighwayComponent.cpp");

    char nodeName[64];
    for (unsigned int i = 0; i < m_componentHighway->m_unk_4.size(); ++i)
    {
        SegmentInfo info;
        glitch::scene::ISceneNode *lastNode = 0;
        const CContainerSegment &segDef = m_componentHighway->m_unk_4[i];
        for (int j = 0; j < segDef.m_unk_4; ++j)
        {
            glitch::scene::ISceneNode *node = ConstructColladaScene(segDef.m_unk_0.c_str());
            lastNode = node;
            node->setVisible(false);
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
                    sprintf(nodeName, patterns[t], s);
                    glitch::scene::ISceneNode *signNode = node->getSceneNodeFromUID(nodeName);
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
        int numSegments = static_cast<int>(m_unk_20.size());
        int nextIdx = m_unk_30 + 1;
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
    int curIdx = m_unk_30;
    while (static_cast<float>(static_cast<int>(curDist)) > backDist)
    {
        int numSegments = static_cast<int>(m_unk_20.size());
        int prevIdx = curIdx - 1;
        if (prevIdx < 0)
            curIdx = prevIdx + numSegments;
        else if (prevIdx >= numSegments)
            curIdx = prevIdx - numSegments;
        else
            curIdx = prevIdx;
        curDist = static_cast<float>(static_cast<int>(curDist)) - m_unk_20[curIdx].m_unk_4;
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
    int idx = curIdx;
    int curDistInt = static_cast<int>(curDist);
    while (true)
    {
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

                glitch::core::vector3df pos;
                pos.X = m_componentHighway->m_unk_18.X + 0.0f;
                pos.Y = distF + m_componentHighway->m_unk_18.Y;
                pos.Z = m_componentHighway->m_unk_18.Z + 0.0f;
                node->setPosition(pos);

                for (unsigned int s = 0; s < signNodes.size(); ++s)
                {
                    const glitch::core::vector3df &signPos = signNodes[s]->getPosition();
                    float signDist = distF + signPos.Y;
                    if (signDist > -200.0f && signDist < nearestSignDist)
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
        EvGeneric ev;
        ev.m_unk_4 = 0x23;
        if (GlobalEventManager::Singleton == 0)
            printf("assert %s failed(%d) %s\n", "0 != Singleton", 0x6b, "../../src/Gameplay/Core/EventsManager/EventManager.h");
        GlobalEventManager::Singleton->raiseSync(ev);
        m_unk_44 = -1.0f;
    }

    m_unk_3C = nearestSignDist;
    m_unk_40 = nearestSignType;
}
