#pragma once
// The render list template of CSceneManager.h, for the files that have their own copy.
#include "glitch/scene/CSceneManager.h"
#include "glitch/scene/ISceneNode.h"

namespace glitch { namespace scene {

// Every node can ask for the node behind it, so the list gets an empty entry at its end.
template<typename M0> void CSceneManager::renderList(E_SCENE_NODE_RENDER_PASS pass, std::vector<M0, core::SAllocator<M0> > &list, bool clearList, bool testCulling)
{
    m_unk_160 = pass;

    const int count = list.size();
    list.push_back(M0());

    setNextRenderedNode(list[0].getRenderedNode());
    for (int i = 0; i != count;) {
        ++i;
        setNextRenderedNode(list[i].getRenderedNode());
        if (!testCulling || !m_unk_9C.m_sceneNode || !isCulled(m_unk_9C.m_sceneNode))
            m_unk_9C.m_sceneNode->render(m_unk_9C.m_unk_4);
    }
    setNextRenderedNode(list.back().getRenderedNode());

    if (clearList)
        list.resize(0);
    else
        list.pop_back();
}

} }
