// Dungeon Hunter 2 reconstruction: github.com/AdamCelermajer/DH_sc
#include "slim/XmlBase.h"
#include "slim/XmlNode.h"

namespace slim {

XmlBase::XmlBase() throw()
{
}

XmlNode *XmlNode::addChild(const char *name, NodeType type)
{
    if (type != static_cast<NodeType>(1) && type != static_cast<NodeType>(2)) {
        return 0;
    }
    XmlNode *child = new XmlNode(type, this);
    if (name != 0) {
        child->m_unk_0 = name;
    }
    m_unk_18.push_back(child);
    return child;
}

} // namespace slim
