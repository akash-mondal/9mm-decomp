#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/TiXmlNode.h"

// size 0x2C
struct TiXmlUnknown : TiXmlNode {
    HEADER_INLINE virtual ~TiXmlUnknown() HEADER_EMPTY_BODY // slot +0x00 0x21bd70
    virtual void Print(__sFILE *, int) const; // slot +0x08 0x219880
    virtual const char *Parse(const char *, TiXmlParsingData *, TiXmlEncoding); // slot +0x0C 0x21ca00
    HEADER_INLINE virtual TiXmlUnknown *ToUnknown() const; // slot +0x1C 0x21bca0
    HEADER_INLINE virtual TiXmlUnknown *ToUnknown(); // slot +0x34 0x21bcb0
    virtual TiXmlNode *Clone() const; // slot +0x40 0x21ae70
    virtual int Accept(TiXmlVisitor *) const; // slot +0x44 0x2197e0
};
SIZE_IS(TiXmlUnknown, 0x2C);
