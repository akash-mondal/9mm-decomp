#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/TiXmlNode.h"

// size 0x30
struct TiXmlComment : TiXmlNode {
    virtual ~TiXmlComment(); // slot +0x00 0x21aa20
    virtual void Print(__sFILE *, int) const; // slot +0x08 0x219900
    virtual const char *Parse(const char *, TiXmlParsingData *, TiXmlEncoding); // slot +0x0C 0x21c8a0
    HEADER_INLINE virtual TiXmlComment *ToComment() const; // slot +0x18 0x21bc10
    HEADER_INLINE virtual TiXmlComment *ToComment(); // slot +0x30 0x21bc20
    virtual TiXmlNode *Clone() const; // slot +0x40 0x21af30
    virtual int Accept(TiXmlVisitor *) const; // slot +0x44 0x219780

    bool m_unk_2C; // +0x2C
};
SIZE_IS(TiXmlComment, 0x30);
AT(TiXmlComment, m_unk_2C, 0x2C);
