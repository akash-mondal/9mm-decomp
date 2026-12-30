#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "slim/XmlBase.h"

namespace slim {
// size 0x20
struct XmlNode : slim::XmlBase {
    XmlNode(slim::NodeType, slim::XmlNode *) throw(); // 0x1fd3b8
    ~XmlNode(); // 0x1fdb0a
    std::string *addAttribute(const char *, const char *); // 0x1fd4e0
    slim::XmlNode *addChild(const char *, slim::NodeType); // 0x1fd66a
    slim::XmlNode *findFirstChild(const char *, std::_List_const_iterator<slim::XmlNode *> &) const; // 0x1fd8c4
    slim::XmlNode *findChild(const char *) const; // 0x1fd95c
    slim::XmlNode *findNextChild(const char *, std::_List_const_iterator<slim::XmlNode *> &) const; // 0x1fd9ec
    void clearAttribute(); // 0x1fdab0
    void clearChild(); // 0x1fdbae

    slim::NodeType m_unk_8; // +0x8
    std::list<slim::XmlAttribute *> m_unk_C; // +0xC
    slim::XmlNode *m_xmlNode; // +0x14
    std::list<slim::XmlNode *> m_unk_18; // +0x18
};
}
SIZE_IS(slim::XmlNode, 0x20);
AT(slim::XmlNode, m_unk_8, 0x8);
AT(slim::XmlNode, m_unk_18, 0x18);
