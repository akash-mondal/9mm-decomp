#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/TiXmlNode.h"
#include "game/TiXmlString.h"

// size 0x3C
struct TiXmlDeclaration : TiXmlNode {
    virtual ~TiXmlDeclaration(); // slot +0x00 0x21ada0
    HEADER_INLINE virtual void Print(__sFILE *, int) const; // slot +0x08 0x21bc50
    virtual const char *Parse(const char *, TiXmlParsingData *, TiXmlEncoding); // slot +0x0C 0x21dad0
    HEADER_INLINE virtual TiXmlDeclaration *ToDeclaration() const; // slot +0x24 0x21bc80
    HEADER_INLINE virtual TiXmlDeclaration *ToDeclaration(); // slot +0x3C 0x21bc90
    virtual TiXmlNode *Clone() const; // slot +0x40 0x21b290
    virtual int Accept(TiXmlVisitor *) const; // slot +0x44 0x2197c0
    virtual void Print(__sFILE *, int, TiXmlString *) const; // slot +0x48 0x21b6f0

    TiXmlString version; // +0x2C
    TiXmlString encoding; // +0x30
    TiXmlString standalone; // +0x34
    bool m_unk_38; // +0x38
};
SIZE_IS(TiXmlDeclaration, 0x3C);
AT(TiXmlDeclaration, version, 0x2C);
AT(TiXmlDeclaration, m_unk_38, 0x38);
