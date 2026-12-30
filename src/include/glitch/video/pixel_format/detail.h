#pragma once
#include "std.h"
#include "fwd.h"

namespace glitch { namespace video { namespace pixel_format { namespace detail {

enum E_FORMAT_FLAG {
    EFF_ALPHA = 0x01,
    EFF_FLOAT = 0x02,
    EFF_LUMINANCE = 0x04,
    EFF_COMPRESSED = 0x08,
    EFF_DEPTH = 0x10,
    EFF_STENCIL = 0x20,
    EFF_PACKED = 0x40
};

enum E_COMPONENT_TYPE {
    ECT_UNSIGNED_BYTE = 0,
    ECT_UNSIGNED_SHORT = 1,
    ECT_UNSIGNED_INT = 2,
    ECT_HALF_FLOAT = 3,
    ECT_FLOAT = 4,
    ECT_UNKNOWN = 0xff
};

struct SPixelFormatDescription {
    unsigned int Flags;
    unsigned int Masks[4];
    unsigned char ComponentType;
    unsigned char BytesPerBlock;
    unsigned char BitsPerPixel;
    unsigned char ComponentCount;
    unsigned char Bits[4];
    unsigned char Shifts[4];
    unsigned char ByteIndices[4];
    unsigned char BlockWidth;
    unsigned char BlockHeight;
    unsigned char BlockDepth;
    unsigned char MinimumSize;
};

extern const SPixelFormatDescription PFDTable[EPF_36 + 1]; // 0x495fc0

}}}}
