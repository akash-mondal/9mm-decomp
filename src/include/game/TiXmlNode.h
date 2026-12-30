#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/TiXmlBase.h"
#include "game/TiXmlString.h"

// size 0x2C
struct TiXmlNode : TiXmlBase {
    enum NodeType { NODE_TYPE_0 = 0, NODE_TYPE_1 = 1, NODE_TYPE_2 = 2, NODE_TYPE_3 = 3, NODE_TYPE_4 = 4, NODE_TYPE_5 = 5 }; // values seen in the code, names unknown
    virtual ~TiXmlNode(); // slot +0x00 0x21a310
    HEADER_INLINE virtual TiXmlDocument *ToDocument() const; // slot +0x10 0x21bb30
    HEADER_INLINE virtual TiXmlElement *ToElement() const; // slot +0x14 0x21bb40
    HEADER_INLINE virtual TiXmlComment *ToComment() const; // slot +0x18 0x21bb50
    HEADER_INLINE virtual TiXmlUnknown *ToUnknown() const; // slot +0x1C 0x21bb60
    HEADER_INLINE virtual TiXmlText *ToText() const; // slot +0x20 0x21bb70
    HEADER_INLINE virtual TiXmlDeclaration *ToDeclaration() const; // slot +0x24 0x21bb80
    HEADER_INLINE virtual TiXmlDocument *ToDocument(); // slot +0x28 0x21bb90
    HEADER_INLINE virtual TiXmlElement *ToElement(); // slot +0x2C 0x21bba0
    HEADER_INLINE virtual TiXmlComment *ToComment(); // slot +0x30 0x21bbb0
    HEADER_INLINE virtual TiXmlUnknown *ToUnknown(); // slot +0x34 0x21bbc0
    HEADER_INLINE virtual TiXmlText *ToText(); // slot +0x38 0x21bbd0
    HEADER_INLINE virtual TiXmlDeclaration *ToDeclaration(); // slot +0x3C 0x21bbe0
    virtual TiXmlNode *Clone() const = 0; // slot +0x40
    virtual int Accept(TiXmlVisitor *) const = 0; // slot +0x44

    TiXmlNode(TiXmlNode::NodeType); // 0x219680
    TiXmlElement *NextSiblingElement() const; // 0x2196e0
    TiXmlDocument *GetDocument() const; // 0x219730
    TiXmlNode *LinkEndChild(TiXmlNode *); // 0x21a530
    TiXmlElement *Identify(const char *, TiXmlEncoding); // 0x21cb90

    TiXmlNode *parent; // +0x10
    TiXmlNode::NodeType type; // +0x14
    TiXmlNode *firstChild; // +0x18
    TiXmlNode *lastChild; // +0x1C
    TiXmlString value; // +0x20
    TiXmlNode *prev; // +0x24
    TiXmlNode *next; // +0x28
};
SIZE_IS(TiXmlNode, 0x2C);
AT(TiXmlNode, parent, 0x10);
AT(TiXmlNode, lastChild, 0x1C);
AT(TiXmlNode, next, 0x28);
