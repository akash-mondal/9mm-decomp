// glitch/collada/CSceneNode_m1.cpp
#include "glitch/collada/CSceneNode.h"

namespace glitch { namespace collada {

void CSceneNode::computeBoundingBox()
{
    bool hasBox = false;
    typedef boost::intrusive::list_impl<boost::intrusive::listopt<boost::intrusive::detail::base_hook_traits<glitch::scene::ISceneNode, boost::intrusive::list_node_traits<void *>, (boost::intrusive::link_mode_type)1, glitch::scene::ISceneNode, 1>, unsigned long, true> > ChildList;

    for (ChildList::iterator it = m_children.begin(); it != m_children.end(); ++it) {
        int type = static_cast<int>(it->getType());
        if (type == 0x6d656164 || type == 0x73656164 || type == 0x4d656164 || type == 0x6e656164) {
            if (type == 0x6e656164)
                static_cast<CSceneNode *>(&(*it))->computeBoundingBox();

            if (!hasBox) {
                m_boundingBox = it->getBoundingBox();
                it->getRelativeTransformation().transformBoxEx(m_boundingBox);
                hasBox = true;
            } else {
                core::aabbox3df box = it->getBoundingBox();
                it->getRelativeTransformation().transformBoxEx(box);
                m_boundingBox.addInternalBox(box);
            }
        }
    }
}

}}
