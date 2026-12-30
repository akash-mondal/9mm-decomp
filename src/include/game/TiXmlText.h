#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/TiXmlNode.h"

// size 0x30
struct TiXmlText : TiXmlNode {
    HEADER_INLINE virtual ~TiXmlText() HEADER_EMPTY_BODY // slot +0x00 0x21be00
    virtual void Print(__sFILE *, int) const; // slot +0x08 0x21a350
    virtual const char *Parse(const char *, TiXmlParsingData *, TiXmlEncoding); // slot +0x0C 0x21d4c0
    HEADER_INLINE virtual TiXmlText *ToText() const; // slot +0x20 0x21bc30
    HEADER_INLINE virtual TiXmlText *ToText(); // slot +0x38 0x21bc40
    virtual TiXmlNode *Clone() const; // slot +0x40 0x21b000
    virtual int Accept(TiXmlVisitor *) const; // slot +0x44 0x2197a0

    bool cdata; // +0x2C
};
SIZE_IS(TiXmlText, 0x30);
AT(TiXmlText, cdata, 0x2C);
