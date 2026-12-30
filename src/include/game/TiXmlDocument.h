#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/TiXmlNode.h"
#include "game/TiXmlString.h"

// size 0x48
struct TiXmlDocument : TiXmlNode {
    virtual ~TiXmlDocument(); // slot +0x00 0x21ab50
    virtual void Print(__sFILE *, int) const; // slot +0x08 0x219a30
    virtual const char *Parse(const char *, TiXmlParsingData *, TiXmlEncoding); // slot +0x0C 0x21e4c0
    HEADER_INLINE virtual TiXmlDocument *ToDocument() const; // slot +0x10 0x21bcc0
    HEADER_INLINE virtual TiXmlDocument *ToDocument(); // slot +0x28 0x21bcd0
    virtual TiXmlNode *Clone() const; // slot +0x40 0x21b3b0
    virtual int Accept(TiXmlVisitor *) const; // slot +0x44 0x2199c0

    TiXmlDocument(bool); // 0x21b1c0
    void SetError(int, const char *, TiXmlParsingData *, TiXmlEncoding); // 0x21c7c0

    bool error; // +0x2C
    int errorId; // +0x30
    TiXmlString errorDesc; // +0x34
    int tabsize; // +0x38
    int errorRow; // +0x3C
    int errorCol; // +0x40
    bool useMicrosoftBOM; // +0x44
    bool m_unk_45; // +0x45
};
SIZE_IS(TiXmlDocument, 0x48);
AT(TiXmlDocument, error, 0x2C);
AT(TiXmlDocument, errorRow, 0x3C);
AT(TiXmlDocument, m_unk_45, 0x45);
