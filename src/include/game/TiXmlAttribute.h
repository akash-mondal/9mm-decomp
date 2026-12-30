#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/TiXmlBase.h"
#include "game/TiXmlString.h"

// size 0x24
struct TiXmlAttribute : TiXmlBase {
    HEADER_INLINE virtual ~TiXmlAttribute() HEADER_EMPTY_BODY // slot +0x00 0x21e820
    HEADER_INLINE virtual void Print(__sFILE *, int) const; // slot +0x08 0x21e7f0
    virtual const char *Parse(const char *, TiXmlParsingData *, TiXmlEncoding); // slot +0x0C 0x21d830

    void Print(__sFILE *, int, TiXmlString *) const; // 0x21b930

    TiXmlDocument *document; // +0x10
    TiXmlString name; // +0x14
    TiXmlString value; // +0x18
    TiXmlAttribute *prev; // +0x1C
    TiXmlAttribute *next; // +0x20
};
SIZE_IS(TiXmlAttribute, 0x24);
AT(TiXmlAttribute, document, 0x10);
AT(TiXmlAttribute, value, 0x18);
AT(TiXmlAttribute, next, 0x20);
