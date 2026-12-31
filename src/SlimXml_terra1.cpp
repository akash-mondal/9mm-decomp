// Dungeon Hunter 2 reconstruction: github.com/AdamCelermajer/DH_sc
#include "slim/XmlBase.h"
#include "slim/XmlNode.h"

namespace slim {

struct XmlAttribute : XmlBase {};

XmlBase::XmlBase() throw()
{
}

XmlNode::XmlNode(NodeType type, XmlNode *parent) throw()
    : m_unk_8(type), m_xmlNode(parent)
{
}

std::string *XmlNode::addAttribute(const char *name, const char *value)
{
    XmlAttribute *attr = new XmlAttribute();
    if (name != 0) {
        attr->m_unk_0.assign(name);
    }
    if (value != 0) {
        attr->m_unk_4.assign(value);
    }
    m_unk_C.push_back(attr);
    return &attr->m_unk_0;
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
