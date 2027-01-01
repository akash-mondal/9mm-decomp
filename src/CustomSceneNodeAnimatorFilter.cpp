#define COPIES_OF_HEADER_BODIES // the functions named here stand in the header; this file carries their copies: CustomSceneNodeAnimatorFilter::~CustomSceneNodeAnimatorFilter
#include "game/CustomSceneNodeAnimatorFilter.h"
#include "game/CContainerFilterNode.h"
#include "glitch/collada/ISceneNodeAnimator.h"
#include <cstdio>
#include <cstring>

bool AreNodesNameEqual(const char *a, const char *b);

// Collects the targets of the animator that belong to one of the nodes
int CustomSceneNodeAnimatorFilter::CompileFilter(const std::vector<CContainerFilterNode> &nodes, glitch::collada::ISceneNodeAnimator *animator)
{
    static const int k_maxFilters = 128;
    int targets[k_maxFilters];

    if (m_unk_8)
    {
        delete[] m_unk_8;
        m_unk_8 = 0;
    }
    m_unk_C = 0;
    for (int i = 0; i < animator->getTargetCount(); i++)
    {
        const char *name = animator->getBindURI(i);
        for (unsigned int j = 0; j < nodes.size(); j++)
        {
            if (AreNodesNameEqual(name, nodes[j].m_unk_0.c_str()))
            {
                if (m_unk_C >= k_maxFilters)
                    printf("assert %s failed(%d) %s\n", "m_filterTargetsCount < k_maxFilters", 107, "../../src/Gameplay/Glitch/SceneNodes/CustomSceneNodeAnimator.h");
                targets[m_unk_C] = i;
                m_unk_C++;
            }
        }
    }
    if (!m_unk_C)
        return 0;
    m_unk_8 = new int[m_unk_C];
    memcpy(m_unk_8, targets, m_unk_C * sizeof(int));
    return m_unk_C;
}
