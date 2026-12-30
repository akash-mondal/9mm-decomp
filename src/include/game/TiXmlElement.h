#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/TiXmlAttributeSet.h"
#include "game/TiXmlNode.h"

// size 0x54
struct TiXmlElement : TiXmlNode {
    virtual ~TiXmlElement(); // slot +0x00 0x21acd0
    virtual void Print(__sFILE *, int) const; // slot +0x08 0x219b40
    virtual const char *Parse(const char *, TiXmlParsingData *, TiXmlEncoding); // slot +0x0C 0x21dfb0
    HEADER_INLINE virtual TiXmlElement *ToElement() const; // slot +0x14 0x21bbf0
    HEADER_INLINE virtual TiXmlElement *ToElement(); // slot +0x2C 0x21bc00
    virtual TiXmlNode *Clone() const; // slot +0x40 0x21b540
    virtual int Accept(TiXmlVisitor *) const; // slot +0x44 0x219ac0

    TiXmlElement(const char *, bool); // 0x21b0e0
    int QueryDoubleAttribute(const char *, double *) const; // 0x21a0c0
    int QueryIntAttribute(const char *, int *) const; // 0x21a140
    glitch::core::stringw *Attribute(const char *) const; // 0x21a1c0
    void SetAttribute(const char *, const char *); // 0x21a710
    const char *ReadValue(const char *, TiXmlParsingData *, TiXmlEncoding); // 0x21ce40

    TiXmlAttributeSet attributeSet; // +0x2C
    bool m_unk_50; // +0x50
};
SIZE_IS(TiXmlElement, 0x54);
AT(TiXmlElement, attributeSet, 0x2C);
AT(TiXmlElement, m_unk_50, 0x50);
