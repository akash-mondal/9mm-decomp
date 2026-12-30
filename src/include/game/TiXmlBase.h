#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

// size 0x10
struct TiXmlBase {
    HEADER_INLINE virtual ~TiXmlBase() HEADER_EMPTY_BODY // slot +0x00 0x21bd00
    virtual void Print(__sFILE *, int) const = 0; // slot +0x08
    virtual const char *Parse(const char *, TiXmlParsingData *, TiXmlEncoding) = 0; // slot +0x0C

    static void EncodeString(const TiXmlString &, TiXmlString *); // 0x219e20
    static bool StringEqual(const char *, const char *, bool, TiXmlEncoding); // 0x21c160
    static const char *SkipWhiteSpace(const char *, TiXmlEncoding); // 0x21c2b0
    static int GetEntity(const char *, char *, int *, TiXmlEncoding); // 0x21c400
    static const char *ReadText(const char *, TiXmlString *, bool, const char *, bool, TiXmlEncoding); // 0x21d0e0
    static const char *ReadName(const char *, TiXmlString *, TiXmlEncoding); // 0x21d6c0

    static unsigned char errorString[96]; // 0x51a760
    static unsigned char utf8ByteTable[1024]; // 0x47ed80
    static unsigned char condenseWhiteSpace[24]; // 0x51a748
    static unsigned char entity[60]; // 0x51a7c0

    int row; // +0x4
    int col; // +0x8
    void *userData; // +0xC
};
SIZE_IS(TiXmlBase, 0x10);
AT(TiXmlBase, row, 0x4);
AT(TiXmlBase, userData, 0xC);
