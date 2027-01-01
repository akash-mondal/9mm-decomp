#include "slim/XmlNode.h"

extern "C" void __assert_rtn(const char *, const char *, int, const char *) __attribute__((noreturn));

namespace slim {

struct XmlAttribute : XmlBase {
};

#define SOURCE_FILE "extern/GLXPlayer/platform/macosx/libGLXPlayer/../../../src/Online/3rdParty/XMLParser/SlimXml.cpp"
#define XML_ASSERT(expression, line) (__builtin_expect(!(expression), 0) ? __assert_rtn(__func__, SOURCE_FILE, line, #expression) : (void)0)

void XmlNode::clearChild()
{
    for (std::list<XmlNode *>::iterator it = m_unk_18.begin(); it != m_unk_18.end(); ++it) {
        XmlNode *child = *it;
        XML_ASSERT(child != NULL, 0x56);
        delete child;
    }
    m_unk_18.clear();
}

XmlNode::~XmlNode()
{
    clearAttribute();
    clearChild();
}

void XmlNode::clearAttribute()
{
    for (std::list<XmlAttribute *>::iterator it = m_unk_C.begin(); it != m_unk_C.end(); ++it)
        delete *it;
    m_unk_C.clear();
}

XmlNode *XmlNode::findNextChild(const char *name,
                                std::_List_const_iterator<XmlNode *> &it) const
{
    XML_ASSERT(name != NULL, 0x3e);

    if (!(it != m_unk_18.end())) {
        return NULL;
    }
    while (++it != m_unk_18.end()) {
        XmlNode *child = *it;
        XML_ASSERT(child != NULL, 0x44);
        if (!child->m_unk_0.compare(name)) {
            return child;
        }
    }
    return NULL;
}


XmlNode *XmlNode::findChild(const char *name) const
{
    XML_ASSERT(name != NULL, 0x19);

    for (std::_List_const_iterator<XmlNode *> it = m_unk_18.begin(); it != m_unk_18.end(); ++it) {
        XmlNode *child = *it;
        XML_ASSERT(child != NULL, 0x1f);
        if (!child->m_unk_0.compare(name))
            return child;
    }
    return NULL;
}

XmlNode *XmlNode::findFirstChild(const char *name,
                                 std::_List_const_iterator<XmlNode *> &it) const
{
    XML_ASSERT(name != NULL, 0x2b);

    for (it = m_unk_18.begin(); it != m_unk_18.end(); ++it) {
        XmlNode *child = *it;
        XML_ASSERT(child != NULL, 0x30);
        if (!child->m_unk_0.compare(name))
            return child;
    }
    return NULL;
}

XmlNode *XmlNode::addChild(const char *name, NodeType type)
{
    if (type != NODE_TYPE_1 && type != NODE_TYPE_2)
        return NULL;

    XmlNode *child = new XmlNode(type, this);
    if (name)
        child->m_unk_0.assign(name);
    m_unk_18.push_back(child);
    return child;
}

std::string *XmlNode::addAttribute(const char *name, const char *value)
{
    XmlAttribute *attribute = new XmlAttribute;
    if (name)
        attribute->m_unk_0.assign(name);
    if (value)
        attribute->m_unk_4.assign(value);
    m_unk_C.push_back(attribute);
    return &attribute->m_unk_0;
}

XmlNode::XmlNode(NodeType type, XmlNode *parent) throw()
    : m_unk_8(type), m_xmlNode(parent)
{
}

}
