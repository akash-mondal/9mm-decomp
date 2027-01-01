// Dungeon Hunter 2 reconstruction: github.com/AdamCelermajer/DH_sc
#include "glitch/collada/CSceneNode.h"
#include "glitch/collada/SNode.h"
#include "glitch/ps/PSHalf.h"
#include "functions.h"
#include "globals.h"

namespace glitch { namespace collada {

CSceneNode::CSceneNode(const CColladaDatabase &database, SNode *node) : scene::CEmptySceneNode(-1), collada::IObject(database), m_node(node)
{
    if (m_node) {
        setName(m_node->m_unk_4);
        scene::ISceneNode::setPosition(m_node->getPosition());
        scene::ISceneNode::setRotation(m_node->getRotation());
        scene::ISceneNode::setScale(m_node->getScale());
    }
}

void CSceneNode::computeBoundingBox()
{
    bool hasBox = false;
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

void CSceneNode::resetTransform(bool isRecursive)
{
    const bool recurse = isRecursive;
    SNode *node = m_node;
    if (node) {
        setPosition(node->getPosition());
        setRotation(m_node->getRotation());
        setScale(node->getScale());
    }
    if (recurse) {
        for (ChildList::iterator it = m_children.begin(); it != m_children.end(); ++it)
            it->resetTransform(true);
    }
}

const char *CSceneNode::getUserPropertyStr() const
{
    if (m_node && m_node->m_unk_48)
        return *static_cast<const char *const *>(m_node->m_unk_48);
    return 0;
}

char *CSceneNode::getUID() const
{
    if (m_node)
        return const_cast<char *>(m_node->m_unk_0);
    return "";
}

int CSceneNode::getUserProperty() const
{
    if (m_node)
        return reinterpret_cast<int>(m_node->m_unk_48);
    return 0;
}

const char *CSceneNode::getScopeID() const
{
    if (m_node)
        return reinterpret_cast<const char *>(m_node->m_unk_8);
    return "";
}

scene::E_SCENE_NODE_TYPE CSceneNode::getType() const
{
    return static_cast<scene::E_SCENE_NODE_TYPE>(0x6e656164);
}

}}
