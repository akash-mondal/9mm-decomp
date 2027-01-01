#include "std.h"
#include "fwd.h"
#include "glitch/core/SScopedEnableProcessBufferHeapExcess.h"
#include "glitch/core/SScopedProcessArray.h"
#include "glitch/os/Printer.h"
#include "glitch/video/pixel_format/detail.h"
#include "glitch/io/CAttributes.h"
#include "glitch/video/S3DVertex.h"
// The set of headers decides the numbers of the declarations, and these the order of some stack slots.
#include <algorithm>
#include "glitch/IObject.h"
#include "glitch/irrString.h"
#include <string.h>

void PVRTCDecompress(const void *, int, int, int, unsigned char *);

namespace glitch { namespace video {

const char *const *getStringsInternal(E_PIXEL_FORMAT *)
{
    static const char *const names[] = {
        "L8", "L16", "A8", "A8L8", "L8A8", "R5G6B5", "A4R4G4B4", "R4G4B4A4", "A1R5G5B5", "R5G5B5A1", "R8G8B8", "B8G8R8", "A8R8G8B8",
        "B8G8R8A8", "R8G8B8A8", "A8B8G8R8", "A2B10G10R10", "COMPRESSED_RGB_S3TC_DXT1", "COMPRESSED_RGBA_S3TC_DXT1",
        "COMPRESSED_RGBA_S3TC_DXT3", "COMPRESSED_RGBA_S3TC_DXT5", "COMPRESSED_RGB_PVRTC_2BPP", "COMPRESSED_RGBA_PVRTC_2BPP",
        "COMPRESSED_RGB_PVRTC_4BPP", "COMPRESSED_RGBA_PVRTC_4BPP", "RGB16F", "RGBA16F", "RGB32F", "RGBA32F", "DEPTH16", "DEPTH24",
        "DEPTH32", "DEPTH24_STENCIL8", "STENCIL1", "STENCIL4", "STENCIL8", 0
    };
    return names;
}

namespace pixel_format {

bool convert(E_PIXEL_FORMAT srcFormat, const void *src, unsigned int srcPitch, E_PIXEL_FORMAT dstFormat, void *dst, unsigned int dstPitch,
    unsigned int width, unsigned int height, bool flip);

namespace detail {

const SPixelFormatDescription PFDTable[EPF_36 + 1] = {
    { 0x04, { 0x000000ff, 0x000000ff, 0x000000ff, 0 }, 0, 1, 8, 1, { 8, 8, 8, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 255 }, 1, 1, 1, 0 },
    { 0x04, { 0x0000ffff, 0x0000ffff, 0x0000ffff, 0 }, 1, 2, 16, 1, { 16, 16, 16, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 255 }, 1, 1, 1, 0 },
    { 0x01, { 0, 0, 0, 0x000000ff }, 0, 1, 8, 1, { 0, 0, 0, 8 }, { 0, 0, 0, 0 }, { 255, 255, 255, 0 }, 1, 1, 1, 0 },
    { 0x05, { 0x0000ff00, 0x0000ff00, 0x0000ff00, 0x000000ff }, 0, 2, 16, 2, { 8, 0, 0, 8 }, { 8, 0, 0, 0 }, { 1, 1, 1, 0 }, 1, 1, 1, 0 },
    { 0x05, { 0x000000ff, 0x000000ff, 0x000000ff, 0x0000ff00 }, 0, 2, 16, 2, { 8, 0, 0, 8 }, { 0, 0, 0, 8 }, { 0, 0, 0, 1 }, 1, 1, 1, 0 },
    { 0x40, { 0x0000f800, 0x000007e0, 0x0000001f, 0 }, 1, 2, 16, 3, { 5, 6, 5, 0 }, { 11, 5, 0, 0 }, { 255, 255, 255, 255 }, 1, 1, 1, 0 },
    { 0x41, { 0x00000f00, 0x000000f0, 0x0000000f, 0x0000f000 }, 1, 2, 16, 4, { 4, 4, 4, 4 }, { 8, 4, 0, 12 }, { 255, 255, 255, 255 }, 1, 1, 1, 0 },
    { 0x41, { 0x0000f000, 0x00000f00, 0x000000f0, 0x0000000f }, 1, 2, 16, 4, { 4, 4, 4, 4 }, { 12, 8, 4, 0 }, { 255, 255, 255, 255 }, 1, 1, 1, 0 },
    { 0x41, { 0x00007c00, 0x000003e0, 0x0000001f, 0x00008000 }, 1, 2, 16, 4, { 5, 5, 5, 1 }, { 10, 5, 0, 15 }, { 255, 255, 255, 255 }, 1, 1, 1, 0 },
    { 0x41, { 0x0000f800, 0x000007c0, 0x0000003e, 0x00000001 }, 1, 2, 16, 4, { 5, 5, 5, 1 }, { 11, 6, 1, 0 }, { 255, 255, 255, 255 }, 1, 1, 1, 0 },
    { 0x00, { 0x000000ff, 0x0000ff00, 0x00ff0000, 0 }, 0, 3, 24, 3, { 8, 8, 8, 0 }, { 0, 8, 16, 0 }, { 0, 1, 2, 255 }, 1, 1, 1, 0 },
    { 0x00, { 0x00ff0000, 0x0000ff00, 0x000000ff, 0 }, 0, 3, 24, 3, { 8, 8, 8, 0 }, { 16, 8, 0, 0 }, { 2, 1, 0, 255 }, 1, 1, 1, 0 },
    { 0x01, { 0x0000ff00, 0x00ff0000, 0xff000000, 0x000000ff }, 0, 4, 32, 4, { 8, 8, 8, 8 }, { 8, 16, 24, 0 }, { 1, 2, 3, 0 }, 1, 1, 1, 0 },
    { 0x01, { 0x00ff0000, 0x0000ff00, 0x000000ff, 0xff000000 }, 0, 4, 32, 4, { 8, 8, 8, 8 }, { 16, 8, 0, 24 }, { 2, 1, 0, 3 }, 1, 1, 1, 0 },
    { 0x01, { 0x000000ff, 0x0000ff00, 0x00ff0000, 0xff000000 }, 0, 4, 32, 4, { 8, 8, 8, 8 }, { 0, 8, 16, 24 }, { 0, 1, 2, 3 }, 1, 1, 1, 0 },
    { 0x01, { 0xff000000, 0x00ff0000, 0x0000ff00, 0x000000ff }, 0, 4, 32, 4, { 8, 8, 8, 8 }, { 24, 16, 8, 0 }, { 3, 2, 1, 0 }, 1, 1, 1, 0 },
    { 0x41, { 0x000003ff, 0x000ffc00, 0x3ff00000, 0xc0000000 }, 2, 4, 32, 4, { 10, 10, 10, 2 }, { 0, 10, 20, 30 }, { 255, 255, 255, 255 }, 1, 1, 1, 0 },
    { 0x08, { 0, 0, 0, 0 }, 0, 8, 4, 3, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 255, 255, 255, 255 }, 4, 4, 1, 0 },
    { 0x09, { 0, 0, 0, 0 }, 0, 8, 4, 4, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 255, 255, 255, 255 }, 4, 4, 1, 0 },
    { 0x09, { 0, 0, 0, 0 }, 0, 16, 8, 4, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 255, 255, 255, 255 }, 4, 4, 1, 0 },
    { 0x09, { 0, 0, 0, 0 }, 0, 16, 8, 4, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 255, 255, 255, 255 }, 4, 4, 1, 0 },
    { 0x08, { 0, 0, 0, 0 }, 0, 8, 2, 3, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 255, 255, 255, 255 }, 8, 4, 1, 32 },
    { 0x09, { 0, 0, 0, 0 }, 0, 8, 2, 4, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 255, 255, 255, 255 }, 8, 4, 1, 32 },
    { 0x08, { 0, 0, 0, 0 }, 0, 8, 4, 3, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 255, 255, 255, 255 }, 4, 4, 1, 32 },
    { 0x09, { 0, 0, 0, 0 }, 0, 8, 4, 4, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 255, 255, 255, 255 }, 4, 4, 1, 32 },
    { 0x02, { 0, 0, 0, 0 }, 3, 6, 48, 3, { 16, 16, 16, 0 }, { 0, 0, 0, 0 }, { 0, 1, 2, 255 }, 1, 1, 1, 0 },
    { 0x03, { 0, 0, 0, 0 }, 3, 8, 64, 4, { 16, 16, 16, 16 }, { 0, 0, 0, 0 }, { 0, 1, 2, 3 }, 1, 1, 1, 0 },
    { 0x02, { 0, 0, 0, 0 }, 4, 12, 96, 3, { 32, 32, 32, 0 }, { 0, 0, 0, 0 }, { 0, 1, 2, 255 }, 1, 1, 1, 0 },
    { 0x02, { 0, 0, 0, 0 }, 4, 16, 128, 4, { 32, 32, 32, 32 }, { 0, 0, 0, 0 }, { 0, 1, 2, 3 }, 1, 1, 1, 0 },
    { 0x10, { 0x0000ffff, 0, 0, 0 }, 1, 2, 16, 1, { 16, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 255, 255, 255 }, 1, 1, 1, 0 },
    { 0x50, { 0xffffff00, 0, 0, 0 }, 2, 4, 32, 1, { 24, 0, 0, 0 }, { 8, 0, 0, 0 }, { 0, 255, 255, 255 }, 1, 1, 1, 0 },
    { 0x10, { 0xffffffff, 0, 0, 0 }, 2, 4, 32, 1, { 32, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 255, 255, 255 }, 1, 1, 1, 0 },
    { 0x70, { 0xffffff00, 0x000000ff, 0, 0 }, 2, 4, 32, 2, { 24, 8, 0, 0 }, { 8, 0, 0, 0 }, { 255, 255, 255, 255 }, 1, 1, 1, 0 },
    { 0x60, { 0xfffffffe, 0, 0, 0 }, 255, 1, 1, 1, { 1, 0, 0, 0 }, { 0, 0, 0, 0 }, { 255, 255, 255, 255 }, 1, 1, 1, 0 },
    { 0x60, { 0xfffffff8, 0, 0, 0 }, 255, 1, 4, 1, { 4, 0, 0, 0 }, { 0, 0, 0, 0 }, { 255, 255, 255, 255 }, 1, 1, 1, 0 },
    { 0x20, { 0xfffffff0, 0, 0, 0 }, 0, 1, 8, 1, { 8, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 255, 255, 255 }, 1, 1, 1, 0 },
    { 0x00, { 0, 0, 0, 0 }, 0, 0, 0, 0, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 255, 255, 255, 255 }, 0, 0, 0, 0 },
};

}

namespace {

// The formats index the table as signed numbers.
inline const detail::SPixelFormatDescription &getDescription(int format)
{
    return detail::PFDTable[format];
}

inline const char *getFormatName(E_PIXEL_FORMAT format)
{
    return static_cast<short>(format) != EPF_36 ? getStringsInternal(0)[format] : "unknown";
}

}

unsigned char *computeRelativeSwizzleTable(E_PIXEL_FORMAT srcFormat, E_PIXEL_FORMAT dstFormat, unsigned char *table)
{
    const detail::SPixelFormatDescription &src = getDescription(srcFormat);
    const detail::SPixelFormatDescription &dst = getDescription(dstFormat);
    table[dst.ByteIndices[0]] = src.ByteIndices[0];
    if (!(dst.Flags & detail::EFF_LUMINANCE)) {
        table[dst.ByteIndices[1]] = src.ByteIndices[1];
        table[dst.ByteIndices[2]] = src.ByteIndices[2];
    }
    if ((src.Flags & detail::EFF_ALPHA) && (dst.Flags & detail::EFF_ALPHA))
        table[dst.ByteIndices[3]] = src.ByteIndices[3];
    return table;
}

E_PIXEL_FORMAT getFormat(unsigned int redMask, unsigned int greenMask, unsigned int blueMask, unsigned int alphaMask)
{
    for (int i = 0; i < EPF_36 + 1; ++i) {
        const detail::SPixelFormatDescription &description = detail::PFDTable[i];
        if (description.Masks[0] == redMask && description.Masks[1] == greenMask && description.Masks[2] == blueMask
            && description.Masks[3] == alphaMask)
            return static_cast<E_PIXEL_FORMAT>(i);
    }
    return EPF_36;
}

int computePitch(E_PIXEL_FORMAT format, unsigned int width)
{
    const detail::SPixelFormatDescription &description = getDescription(format);
    const unsigned int blockWidth = description.BlockWidth;
    unsigned int pitch = width;
    if (blockWidth > 1) {
        pitch = (pitch + blockWidth - 1) / blockWidth;
        pitch *= description.BytesPerBlock;
    } else {
        pitch *= description.BitsPerPixel;
        pitch >>= 3;
    }
    return pitch;
}

namespace {

const float LuminanceWeights[3] = { 0.3f, 0.59f, 0.11f };

struct SPackedRGBtoLuminanceConverter {
    SPackedRGBtoLuminanceConverter(E_PIXEL_FORMAT format)
    {
        const detail::SPixelFormatDescription &description = getDescription(format);
        for (int i = 0; i < 3; ++i) {
            Masks[i] = description.Masks[i];
            Shifts[i] = description.Shifts[i];
            Scales[i] = LuminanceWeights[i] / (description.Masks[i] >> Shifts[i]);
        }
    }

    float getLuminance(unsigned int pixel) const
    {
        return ((pixel & Masks[0]) >> Shifts[0]) * Scales[0] + ((pixel & Masks[1]) >> Shifts[1]) * Scales[1]
            + ((pixel & Masks[2]) >> Shifts[2]) * Scales[2];
    }

    float Scales[3];
    unsigned int Masks[3];
    unsigned char Shifts[3];
    unsigned char AlphaShift;
    unsigned int AlphaMask;
    float AlphaScale;
    unsigned int AlphaFill;
};

struct SPackedRGBtoLuminanceAlphaConverter : SPackedRGBtoLuminanceConverter {
    SPackedRGBtoLuminanceAlphaConverter(E_PIXEL_FORMAT format) : SPackedRGBtoLuminanceConverter(format)
    {
        AlphaShift = getDescription(format).Shifts[3];
        AlphaMask = getDescription(format).Masks[3];
        AlphaScale = 255.0f / (AlphaMask >> AlphaShift);
        AlphaFill = getDescription(format).Flags & detail::EFF_ALPHA ? 0 : AlphaMask >> AlphaShift;
    }

    float getAlpha(unsigned int pixel) const
    {
        return (((pixel & AlphaMask) >> AlphaShift) | AlphaFill) * AlphaScale;
    }
};

template<typename T> inline T swapBytes(const T &value)
{
    T swapped = 0;
    const unsigned char *from = reinterpret_cast<const unsigned char *>(&value + 1);
    unsigned char *to = reinterpret_cast<unsigned char *>(&swapped);
    for (unsigned int i = 0; i < sizeof(T); ++i)
        *to++ = *--from;
    return swapped;
}

}

bool swapBytes(E_PIXEL_FORMAT format, const void *src, unsigned int size, bool alreadySwapped, void *dst)
{
    if ((getDescription(format).Flags & detail::EFF_COMPRESSED) || alreadySwapped)
        return false;
    const int type = getDescription(format).ComponentType;
    if (type == detail::ECT_UNSIGNED_BYTE)
        return false;

    const unsigned int *from = static_cast<const unsigned int *>(src);
    const unsigned int *const end = reinterpret_cast<const unsigned int *>(static_cast<const unsigned char *>(src) + (size & ~3));
    unsigned int *to = static_cast<unsigned int *>(dst);
    if (type == detail::ECT_UNSIGNED_SHORT || type == detail::ECT_HALF_FLOAT) {
        while (from != end) {
            const unsigned int pair = *from++;
            *to++ = ((pair & 0xff00ff00) >> 8) | ((pair & 0x00ff00ff) << 8);
        }
        if (size & 3)
            *reinterpret_cast<unsigned short *>(to) = swapBytes(*reinterpret_cast<const unsigned short *>(from));
    } else {
        for (unsigned int *swapped = to; from != end; ++swapped) {
            const unsigned int &value = *from++;
            unsigned int &result = *swapped;
            result = swapBytes(value);
        }
    }
    return true;
}

namespace {

enum E_COMPONENT {
    EC_RED,
    EC_GREEN,
    EC_BLUE,
    EC_ALPHA
};

inline unsigned int getAlphaFill(E_PIXEL_FORMAT srcFormat, E_PIXEL_FORMAT dstFormat)
{
    return !(getDescription(dstFormat).Flags & detail::EFF_ALPHA) || (getDescription(srcFormat).Flags & detail::EFF_ALPHA) ? 0 : 0xffffffff;
}

inline unsigned int getFill(E_PIXEL_FORMAT srcFormat, E_PIXEL_FORMAT dstFormat) { return getAlphaFill(srcFormat, dstFormat); }

struct SPackedConverterBase {
    static const unsigned short OneBitCvtTable[2];
    static const unsigned short TwoBitsCvtTable[4];
    static const unsigned short FourBitsCvtTable[16];

    // Tables that spread a component of a few bits evenly over 16 bits.
    static void setCvtTable(const unsigned short *&table, unsigned char bits)
    {
        switch (bits) {
        case 1: table = OneBitCvtTable; break;
        case 2: table = TwoBitsCvtTable; break;
        case 4: table = FourBitsCvtTable; break;
        default: table = 0; break;
        }
    }

    SPackedConverterBase(E_PIXEL_FORMAT srcFormat, E_PIXEL_FORMAT dstFormat)
        : AlphaFill(getFill(srcFormat, dstFormat))
    {
        const detail::SPixelFormatDescription &src = getDescription(srcFormat);
        const detail::SPixelFormatDescription &dst = getDescription(dstFormat);
        for (int i = 0; i < 4; ++i) {
            DstMasks[i] = dst.Masks[i];
            SrcShifts[i] = src.Shifts[i];
            DstShifts[i] = dst.Shifts[i];
            if (src.Bits[i] > dst.Bits[i])
                SrcShifts[i] += src.Bits[i] - dst.Bits[i];
            else if (dst.Bits[i] <= 2 * src.Bits[i])
                DstShifts[i] += dst.Bits[i] - src.Bits[i];
        }
        AlphaFill &= DstMasks[3];
    }

    unsigned int DstMasks[4];
    unsigned char SrcShifts[4];
    unsigned char DstShifts[4];
    unsigned int AlphaFill;
};

const unsigned short SPackedConverterBase::OneBitCvtTable[2] = { 0x0000, 0xffff };
const unsigned short SPackedConverterBase::TwoBitsCvtTable[4] = { 0x0000, 0x5555, 0xaaaa, 0xffff };
const unsigned short SPackedConverterBase::FourBitsCvtTable[16] = {
    0x0000, 0x1111, 0x2222, 0x3333, 0x4444, 0x5555, 0x6666, 0x7777,
    0x8888, 0x9999, 0xaaaa, 0xbbbb, 0xcccc, 0xdddd, 0xeeee, 0xffff
};

// Components that keep their width or become smaller.
template<typename Derived, typename Base> struct SRGBPackedConverter : Base {
    SRGBPackedConverter(E_PIXEL_FORMAT srcFormat, E_PIXEL_FORMAT dstFormat) : Base(srcFormat, dstFormat) {}

    unsigned int getRGB(unsigned int pixel) const
    {
        return this->template getComponent<0>(pixel) | this->template getComponent<1>(pixel) | this->template getComponent<2>(pixel);
    }

    template<int I> unsigned int getComponent(unsigned int pixel) const { return this->template convertComponent<I>(pixel); }
    template<int I> unsigned int convertComponent(unsigned int pixel) const
    {
        return ((pixel >> this->SrcShifts[I]) << this->DstShifts[I]) & this->DstMasks[I];
    }
};

// Components that become up to twice as wide: the upper bits are repeated in the new lower bits.
template<typename Derived, typename Base> struct SRGBUpscalePackedConverter : Base {
    SRGBUpscalePackedConverter(E_PIXEL_FORMAT srcFormat, E_PIXEL_FORMAT dstFormat) : Base(srcFormat, dstFormat)
    {
        const detail::SPixelFormatDescription &src = getDescription(srcFormat);
        const detail::SPixelFormatDescription &dst = getDescription(dstFormat);
        for (E_COMPONENT component = EC_RED; component < EC_ALPHA; component = static_cast<E_COMPONENT>(component + 1)) {
            const int i = component;
            const unsigned char srcBits = src.Bits[i];
            const unsigned char dstBits = dst.Bits[i];
            SrcMasks[component] = src.Masks[i];
            const unsigned char missing = 2 * srcBits - dstBits;
            RepeatMasks[component] = (SrcMasks[component] << missing) & SrcMasks[component];
            RepeatSrcShifts[component] = missing + this->SrcShifts[i];
            RepeatDstShifts[component] = dst.Shifts[i];
        }
    }

    unsigned int getRGB(unsigned int pixel) const
    {
        return this->template getComponent<0>(pixel) | this->template getComponent<1>(pixel) | this->template getComponent<2>(pixel);
    }

    template<int I> unsigned int getComponent(unsigned int pixel) const { return this->template convertComponent<I>(pixel); }
    template<int I> unsigned int convertComponent(unsigned int pixel) const
    {
        return ((((pixel & SrcMasks[I]) >> this->SrcShifts[I]) << this->DstShifts[I])
            | (((pixel & RepeatMasks[I]) >> RepeatSrcShifts[I]) << RepeatDstShifts[I])) & this->DstMasks[I];
    }

    unsigned int SrcMasks[3];
    unsigned int RepeatMasks[3];
    unsigned char RepeatSrcShifts[3];
    unsigned char RepeatDstShifts[3];
};

// Components that become more than twice as wide.
template<typename Derived, typename Base> struct SRGBIndexedPackedConverter : Base {
    SRGBIndexedPackedConverter(E_PIXEL_FORMAT srcFormat, E_PIXEL_FORMAT dstFormat) : Base(srcFormat, dstFormat)
    {
        const detail::SPixelFormatDescription &src = getDescription(srcFormat);
        const detail::SPixelFormatDescription &dst = getDescription(dstFormat);
        for (E_COMPONENT component = EC_RED; component < EC_ALPHA; component = static_cast<E_COMPONENT>(component + 1)) {
            const int i = component;
            SrcMasks[component] = src.Masks[i];
            SPackedConverterBase::setCvtTable(CvtTables[component], src.Bits[i]);
            CvtShifts[component] = 16 - dst.Bits[i];
        }
    }

    unsigned int getRGB(unsigned int pixel) const
    {
        return this->template getComponent<0>(pixel) | this->template getComponent<1>(pixel) | this->template getComponent<2>(pixel);
    }

    template<int I> unsigned int getComponent(unsigned int pixel) const { return this->template convertComponent<I>(pixel); }
    template<int I> unsigned int convertComponent(unsigned int pixel) const
    {
        return ((CvtTables[I][(pixel & SrcMasks[I]) >> this->SrcShifts[I]] >> CvtShifts[I]) << this->DstShifts[I]) & this->DstMasks[I];
    }

    const unsigned short *CvtTables[3];
    unsigned int SrcMasks[3];
    unsigned char CvtShifts[3];
};

template<typename Derived, typename RGBConverter> struct SAlphaPackedConverter : RGBConverter {
    SAlphaPackedConverter(E_PIXEL_FORMAT srcFormat, E_PIXEL_FORMAT dstFormat) : RGBConverter(srcFormat, dstFormat) {}

    unsigned int operator()(unsigned int pixel) const
    {
        return this->getRGB(pixel) | this->AlphaFill | (((pixel >> this->SrcShifts[3]) << this->DstShifts[3]) & this->DstMasks[3]);
    }
};

template<typename Derived, typename RGBConverter> struct SAlphaUpscalePackedConverter : RGBConverter {
    SAlphaUpscalePackedConverter(E_PIXEL_FORMAT srcFormat, E_PIXEL_FORMAT dstFormat) : RGBConverter(srcFormat, dstFormat)
    {
        const detail::SPixelFormatDescription &src = getDescription(srcFormat);
        const detail::SPixelFormatDescription &dst = getDescription(dstFormat);
        AlphaSrcMask = src.Masks[3];
        const unsigned char missing = 2 * src.Bits[3] - dst.Bits[3];
        AlphaRepeatMask = (AlphaSrcMask << missing) & AlphaSrcMask;
        AlphaRepeatSrcShift = missing + this->SrcShifts[3];
        AlphaRepeatDstShift = dst.Shifts[3];
    }

    unsigned int operator()(unsigned int pixel) const
    {
        return this->getRGB(pixel) | this->AlphaFill | (((((pixel & AlphaSrcMask) >> this->SrcShifts[3]) << this->DstShifts[3])
                | (((pixel & AlphaRepeatMask) >> AlphaRepeatSrcShift) << AlphaRepeatDstShift)) & this->DstMasks[3]);
    }

    unsigned char AlphaRepeatSrcShift;
    unsigned char AlphaRepeatDstShift;
    unsigned int AlphaSrcMask;
    unsigned int AlphaRepeatMask;
};

template<typename Derived, typename RGBConverter> struct SAlphaIndexedPackedConverter : RGBConverter {
    SAlphaIndexedPackedConverter(E_PIXEL_FORMAT srcFormat, E_PIXEL_FORMAT dstFormat) : RGBConverter(srcFormat, dstFormat)
    {
        const detail::SPixelFormatDescription &src = getDescription(srcFormat);
        const detail::SPixelFormatDescription &dst = getDescription(dstFormat);
        AlphaSrcMask = src.Masks[3];
        SPackedConverterBase::setCvtTable(AlphaCvtTable, src.Bits[3]);
        AlphaCvtShift = 16 - dst.Bits[3];
    }

    unsigned int operator()(unsigned int pixel) const
    {
        return this->getRGB(pixel) | this->AlphaFill | (((AlphaCvtTable[(pixel & AlphaSrcMask) >> this->SrcShifts[3]] >> AlphaCvtShift) << this->DstShifts[3]) & this->DstMasks[3]);
    }

    unsigned char AlphaCvtShift;
    const unsigned short *AlphaCvtTable;
    unsigned int AlphaSrcMask;
};

template<E_PACKED_CONVERTER_TYPE Type, typename Derived, typename Base> struct SRGBConverterSelector;
template<typename Derived, typename Base> struct SRGBConverterSelector<EPCT_0, Derived, Base> { typedef SRGBPackedConverter<Derived, Base> Type; };
template<typename Derived, typename Base> struct SRGBConverterSelector<EPCT_1, Derived, Base> { typedef SRGBUpscalePackedConverter<Derived, Base> Type; };
template<typename Derived, typename Base> struct SRGBConverterSelector<EPCT_2, Derived, Base> { typedef SRGBIndexedPackedConverter<Derived, Base> Type; };

template<E_PACKED_CONVERTER_TYPE Type, typename Derived, typename RGBConverter> struct SAlphaConverterSelector;
template<typename Derived, typename RGBConverter> struct SAlphaConverterSelector<EPCT_0, Derived, RGBConverter> { typedef SAlphaPackedConverter<Derived, RGBConverter> Type; };
template<typename Derived, typename RGBConverter> struct SAlphaConverterSelector<EPCT_1, Derived, RGBConverter> { typedef SAlphaUpscalePackedConverter<Derived, RGBConverter> Type; };
template<typename Derived, typename RGBConverter> struct SAlphaConverterSelector<EPCT_2, Derived, RGBConverter> { typedef SAlphaIndexedPackedConverter<Derived, RGBConverter> Type; };

template<E_PACKED_CONVERTER_TYPE RGBType, E_PACKED_CONVERTER_TYPE AlphaType> struct SPackedConverter
    : SAlphaConverterSelector<AlphaType, SPackedConverter<RGBType, AlphaType>,
          typename SRGBConverterSelector<RGBType, SPackedConverter<RGBType, AlphaType>, SPackedConverterBase>::Type>::Type {
    typedef typename SAlphaConverterSelector<AlphaType, SPackedConverter<RGBType, AlphaType>,
        typename SRGBConverterSelector<RGBType, SPackedConverter<RGBType, AlphaType>, SPackedConverterBase>::Type>::Type Base;

    SPackedConverter(E_PIXEL_FORMAT srcFormat, E_PIXEL_FORMAT dstFormat) : Base(srcFormat, dstFormat) {}
};

}

namespace {

inline bool isPowerOfTwo(unsigned int value)
{
    return (value & (value - 1)) == 0;
}

template<typename T>
bool unpack(const unsigned char *src, unsigned int srcPitch, int bitsPerIndex, const T *palette, T *dst, unsigned int dstPitch,
    unsigned int width, unsigned int height, bool flip)
{
    const unsigned char mask = (1 << bitsPerIndex) - 1;
    const unsigned char firstShift = 8 - bitsPerIndex;
    int step = dstPitch;
    if (flip) {
        step = -static_cast<int>(dstPitch);
        dst = reinterpret_cast<T *>(reinterpret_cast<unsigned char *>(dst) + (height - 1) * dstPitch);
    }
    unsigned char shift = firstShift;
    for (; height != 0; --height) {
        const unsigned char *indices = src;
        for (unsigned int x = 0; x != width; ++x) {
            dst[x] = palette[(*indices >> shift) & mask];
            if (shift == 0) {
                ++indices;
                shift = firstShift;
            } else {
                shift >>= bitsPerIndex;
            }
        }
        src += srcPitch;
        dst = reinterpret_cast<T *>(reinterpret_cast<unsigned char *>(dst) + step);
    }
    return true;
}

}

template <class T>
static bool unpackIndexedRows(const unsigned char *src, unsigned int srcPitch, int bitsPerIndex, const T *palette, T *dst, unsigned int dstPitch,
    unsigned int width, unsigned int height, bool flip)
{
    unsigned char *row = reinterpret_cast<unsigned char *>(dst);
    const unsigned char mask = (1 << bitsPerIndex) - 1;
    const unsigned char initialShift = 8 - bitsPerIndex;
    int pitch = dstPitch;
    if (flip) {
        pitch = -pitch;
        row += (height - 1) * dstPitch;
    }
    const unsigned char *s = src;
    unsigned char shift = initialShift;
    for (; height != 0; --height) {
        const unsigned char *p = s;
        for (unsigned int x = 0; x != width; ++x) {
            const int index = (*p >> shift) & mask;
            reinterpret_cast<T *>(row)[x] = palette[index];
            if (shift == 0) {
                ++p;
                shift = initialShift;
            } else {
                shift >>= bitsPerIndex;
            }
        }
        s += srcPitch;
        row += pitch;
    }
    return true;
}

bool unpackPalettized(const void *src, unsigned int srcPitch, unsigned char bitsPerIndex, E_PIXEL_FORMAT paletteFormat, const void *palette,
    void *dst, unsigned int dstPitch, unsigned int width, unsigned int height, bool flip)
{
    if (src == dst) {
        os::Printer::log("in-place unpacking of palettized image not supported", ELOGL_3);
        return false;
    }
    if (!isPowerOfTwo(bitsPerIndex) || bitsPerIndex > 8) {
        os::Printer::log("invalid bpp value", "should be 1, 2, 4 or 8", ELOGL_3);
        return false;
    }

    switch (getDescription(paletteFormat).BytesPerBlock) {
    case 1:
        return unpackIndexedRows(static_cast<const unsigned char *>(src), srcPitch, bitsPerIndex, static_cast<const unsigned char *>(palette),
            static_cast<unsigned char *>(dst), dstPitch, width, height, flip);
    case 2:
        return unpackIndexedRows(static_cast<const unsigned char *>(src), srcPitch, bitsPerIndex, static_cast<const unsigned short *>(palette),
            static_cast<unsigned short *>(dst), dstPitch, width, height, flip);
    case 4:
        return unpackIndexedRows(static_cast<const unsigned char *>(src), srcPitch, bitsPerIndex, static_cast<const unsigned int *>(palette),
            static_cast<unsigned int *>(dst), dstPitch, width, height, flip);
    default:
        os::Printer::log("palette format not supported", getFormatName(paletteFormat), ELOGL_3);
        return false;
    }
}

namespace {

// The unsigned integer type that holds a whole pixel.
inline int getPackedType(E_PIXEL_FORMAT format)
{
    const detail::SPixelFormatDescription &description = getDescription(format);
    int type = description.ComponentType;
    const unsigned char count = description.ComponentCount;
    if ((getDescription(format).Flags & detail::EFF_PACKED) || count == 1)
        return type;
    if (type == detail::ECT_UNSIGNED_BYTE)
        type = count < 3 ? detail::ECT_UNSIGNED_SHORT : detail::ECT_UNSIGNED_INT;
    else
        type = type == detail::ECT_UNSIGNED_SHORT ? (count == 2 ? detail::ECT_UNSIGNED_INT : detail::ECT_UNKNOWN) : detail::ECT_UNKNOWN;
    return type;
}

template<typename T> inline float getMaxValue() { return static_cast<T>(~static_cast<T>(0)); }

// How a pixel is taken from memory: Type is the unit in which the source is addressed.
template<typename T> struct SPixelReader {
    typedef T Type;
    static unsigned int read(const void *pixel) { return *static_cast<const T *>(pixel); }
};

template<> struct SPixelReader<unsigned int> {
    typedef unsigned int Type;
    static unsigned int read(const void *pixel)
    {
        const unsigned int value = *static_cast<const unsigned int *>(pixel);
        return value;
    }
};

struct SPixelReader24 {
    typedef unsigned char Type;
    static unsigned int read(const void *pixel)
    {
        union {
            unsigned char Bytes[4];
            unsigned int Value;
        } loaded;
        loaded.Bytes[0] = static_cast<const unsigned char *>(pixel)[0];
        loaded.Bytes[1] = static_cast<const unsigned char *>(pixel)[1];
        loaded.Bytes[2] = static_cast<const unsigned char *>(pixel)[2];
        return loaded.Value;
    }
};
// Copies the components of one pixel in the order of the destination.
template<typename T, int ComponentCount> struct SSwizzler;

template<typename T> struct SSwizzler<T, 2> {
    static void swizzle(T *dst, const T *src, const unsigned char *table)
    {
        dst[0] = src[table[0]];
        dst[1] = src[table[1]];
    }
};

template<typename T> struct SSwizzler<T, 3> {
    static void swizzle(T *dst, const T *src, const unsigned char *table)
    {
        dst[0] = src[table[0]];
        dst[1] = src[table[1]];
        dst[2] = src[table[2]];
    }
};

template<typename T> struct SSwizzler<T, 4> {
    static void swizzle(T *dst, const T *src, const unsigned char *table)
    {
        dst[0] = src[table[0]];
        dst[1] = src[table[1]];
        dst[2] = src[table[2]];
        dst[3] = src[table[3]];
    }
};

template<typename Converter>
inline typename Converter::Dst *convertPixel(const Converter &convert, const typename Converter::Src *src, typename Converter::Dst *dst)
{
    return convert(src, dst);
}

// The three pixel loops were inlined by force in the original: the stack slots of its instances follow the order that
// only an inlining from the inside to the outside (before convertPixels itself) gives.
template<typename Converter>
__attribute__((__always_inline__)) inline void flipPixelsInPlace(const Converter &convert, typename Converter::Dst *dst, unsigned int srcPitch, unsigned int dstPitch, unsigned int width, unsigned int height, unsigned int pixelSize)
{
    typedef typename Converter::Src Src;
    typedef typename Converter::Dst Dst;
    const int step = -static_cast<int>(dstPitch);
    Dst *lower = reinterpret_cast<Dst *>(reinterpret_cast<unsigned char *>(dst) + (height - 1) * dstPitch);
    for (Dst *upper = dst; lower >= upper; upper = reinterpret_cast<Dst *>(reinterpret_cast<unsigned char *>(upper) + srcPitch), lower = reinterpret_cast<Dst *>(reinterpret_cast<unsigned char *>(lower) + step)) {
        Dst *upperPixel = upper;
        Dst *lowerPixel = lower;
        for (unsigned int i = width; i != 0; --i) {
            Dst converted[4];
            convert(reinterpret_cast<const Src *>(lowerPixel), converted);
            lowerPixel = convert(reinterpret_cast<const Src *>(upperPixel), lowerPixel);
            memcpy(upperPixel, converted, pixelSize);
            upperPixel = reinterpret_cast<Dst *>(reinterpret_cast<unsigned char *>(upperPixel) + pixelSize);
        }
    }
}

template<typename Converter>
__attribute__((__always_inline__)) inline void convertPixelsInPlace(const Converter &convert, const typename Converter::Src *src, unsigned int srcPitch, typename Converter::Dst *dst, unsigned int dstPitch, unsigned int width, unsigned int height, unsigned int pixelSize)
{
    typedef typename Converter::Src Src;
    typedef typename Converter::Dst Dst;
    for (; height != 0; --height) {
        const Src *srcPixel = src;
        Dst *dstPixel = dst;
        for (unsigned int i = width; i != 0; --i) {
            Src pixel[4];
            memcpy(pixel, srcPixel, pixelSize);
            dstPixel = convert(pixel, dstPixel);
            srcPixel = reinterpret_cast<const Src *>(reinterpret_cast<const unsigned char *>(srcPixel) + pixelSize);
        }
        src = reinterpret_cast<const Src *>(reinterpret_cast<const unsigned char *>(src) + srcPitch);
        dst = reinterpret_cast<Dst *>(reinterpret_cast<unsigned char *>(dst) + dstPitch);
    }
}

template<typename Converter>
__attribute__((__always_inline__)) inline void convertRows(const Converter &convert, const typename Converter::Src *src, unsigned int srcPitch, typename Converter::Dst *dst, unsigned int dstPitch, unsigned int width, unsigned int height, bool flip, const unsigned int &pixelSize)
{
    typedef typename Converter::Src Src;
    typedef typename Converter::Dst Dst;
    int step = dstPitch;
    if (flip) {
        step = -step;
        dst = reinterpret_cast<Dst *>(reinterpret_cast<unsigned char *>(dst) + (height - 1) * dstPitch);
    }
    for (; height != 0; --height) {
        const Src *srcPixel = src;
        Dst *dstPixel = dst;
        for (unsigned int i = width; i != 0; --i) {
            dstPixel = convert(srcPixel, dstPixel);
            srcPixel = reinterpret_cast<const Src *>(reinterpret_cast<const unsigned char *>(srcPixel) + pixelSize);
        }
        src = reinterpret_cast<const Src *>(reinterpret_cast<const unsigned char *>(src) + srcPitch);
        dst = reinterpret_cast<Dst *>(reinterpret_cast<unsigned char *>(dst) + step);
    }
}

template<typename Converter>
__attribute__((__always_inline__)) inline void convertMixedRows(const Converter &convert, const typename Converter::Src *src, unsigned int srcPitch, typename Converter::Dst *dst, unsigned int dstPitch, unsigned int width, unsigned int height, const bool &flip, unsigned int pixelSize)
{
    typedef typename Converter::Src Src;
    typedef typename Converter::Dst Dst;
    int step = dstPitch;
    if (flip) {
        step = -step;
        dst = reinterpret_cast<Dst *>(reinterpret_cast<unsigned char *>(dst) + (height - 1) * dstPitch);
    }
    for (; height != 0; --height) {
        const Src *srcPixel = src;
        Dst *dstPixel = dst;
        for (unsigned int i = width; i != 0; --i) {
            dstPixel = convert(srcPixel, dstPixel);
            srcPixel = reinterpret_cast<const Src *>(reinterpret_cast<const unsigned char *>(srcPixel) + pixelSize);
        }
        src = reinterpret_cast<const Src *>(reinterpret_cast<const unsigned char *>(src) + srcPitch);
        dst = reinterpret_cast<Dst *>(reinterpret_cast<unsigned char *>(dst) + step);
    }
}

template<typename Converter>
bool convertPixels(const Converter &convert, E_PIXEL_FORMAT srcFormat, const typename Converter::Src *src, unsigned int srcPitch, typename Converter::Dst *dst, unsigned int dstPitch,
    unsigned int width, unsigned int height, bool flip)
{
    if (sizeof(typename Converter::Src) == sizeof(typename Converter::Dst)) {
    const unsigned int pixelSize = getDescription(srcFormat).BytesPerBlock;

    if (sizeof(typename Converter::Src) == sizeof(typename Converter::Dst) && static_cast<const void *>(src) == static_cast<const void *>(dst)) {
        if (flip)
            flipPixelsInPlace(convert, dst, srcPitch, dstPitch, width, height, pixelSize);
        else
            convertPixelsInPlace(convert, src, srcPitch, dst, dstPitch, width, height, pixelSize);
    } else {
        convertRows(convert, src, srcPitch, dst, dstPitch, width, height, flip, pixelSize);
    }
    } else {
        convertMixedRows(convert, src, srcPitch, dst, dstPitch, width, height, flip, getDescription(srcFormat).BytesPerBlock);
    }
    return true;
}

template<typename SrcType, typename DstType> struct SLuminanceConverter : SPackedRGBtoLuminanceConverter {
    typedef SrcType Src;
    typedef DstType Dst;

    SLuminanceConverter(E_PIXEL_FORMAT srcFormat, E_PIXEL_FORMAT) : SPackedRGBtoLuminanceConverter(srcFormat) {}
    Dst *operator()(const Src *src, Dst *dst) const
    {
        *dst = static_cast<Dst>(getLuminance(*src) * getMaxValue<Dst>());
        return dst + 1;
    }
};

template<typename SrcType, typename DstType> struct SLuminanceAlphaConverter : SPackedRGBtoLuminanceAlphaConverter {
    typedef SrcType Src;
    typedef DstType Dst;

    SLuminanceAlphaConverter(E_PIXEL_FORMAT srcFormat, E_PIXEL_FORMAT) : SPackedRGBtoLuminanceAlphaConverter(srcFormat) {}
    Dst *operator()(const Src *src, Dst *dst) const
    {
        dst[0] = static_cast<Dst>(getLuminance(*src) * getMaxValue<Dst>());
        dst[1] = static_cast<Dst>(getAlpha(*src));
        return dst + 2;
    }
};

// Only the formats with 8 bits have an alpha component beside the luminance.
template<typename Src>
bool convertToLuminance8(E_PIXEL_FORMAT srcFormat, const Src *src, unsigned int srcPitch, E_PIXEL_FORMAT dstFormat, unsigned char *dst, unsigned int dstPitch,
    unsigned int width, unsigned int height, bool flip)
{
    if (getDescription(dstFormat).Flags & detail::EFF_ALPHA) {
        const SLuminanceAlphaConverter<Src, unsigned char> converter(srcFormat, dstFormat);
        return convertPixels(converter, srcFormat, src, srcPitch, dst, dstPitch, width, height, flip);
    }
    {
        const SLuminanceConverter<Src, unsigned char> converter(srcFormat, dstFormat);
        return convertPixels(converter, srcFormat, src, srcPitch, dst, dstPitch, width, height, flip);
    }
}

bool convertRGBtoLuminance(E_PIXEL_FORMAT srcFormat, const void *src, unsigned int srcPitch, E_PIXEL_FORMAT dstFormat, void *dst, unsigned int dstPitch,
    unsigned int width, unsigned int height, bool flip)
{
    switch (getPackedType(srcFormat) * 4 | getDescription(dstFormat).ComponentType) {
    case detail::ECT_UNSIGNED_SHORT * 4 | detail::ECT_UNSIGNED_BYTE:
        return convertToLuminance8(srcFormat, static_cast<const unsigned short *>(src), srcPitch, dstFormat, static_cast<unsigned char *>(dst), dstPitch, width, height, flip);
    case detail::ECT_UNSIGNED_INT * 4 | detail::ECT_UNSIGNED_BYTE:
        return convertToLuminance8(srcFormat, static_cast<const unsigned int *>(src), srcPitch, dstFormat, static_cast<unsigned char *>(dst), dstPitch, width, height, flip);
    case detail::ECT_UNSIGNED_SHORT * 4 | detail::ECT_UNSIGNED_SHORT: {
        const SLuminanceConverter<unsigned short, unsigned short> converter(srcFormat, dstFormat);
        return convertPixels(converter, srcFormat, static_cast<const unsigned short *>(src), srcPitch, static_cast<unsigned short *>(dst), dstPitch, width, height, flip);
    }
    case detail::ECT_UNSIGNED_INT * 4 | detail::ECT_UNSIGNED_SHORT: {
        const SLuminanceConverter<unsigned int, unsigned short> converter(srcFormat, dstFormat);
        return convertPixels(converter, srcFormat, static_cast<const unsigned int *>(src), srcPitch, static_cast<unsigned short *>(dst), dstPitch, width, height, flip);
    }
    default:
        os::Printer::log("conversion to luminance from float format not implemented yet", ELOGL_3);
        return false;
    }
}

}

int computeSizeInBytes(E_PIXEL_FORMAT format, unsigned int width, unsigned int height)
{
    const detail::SPixelFormatDescription &description = getDescription(format);
    const unsigned int pitch = computePitch(format, width);
    const unsigned int blockHeight = description.BlockHeight;
    const unsigned int size = blockHeight > 1 ? (height + blockHeight - 1) / blockHeight * pitch : height * pitch;
    return std::max(size, static_cast<unsigned int>(description.MinimumSize));
}

int computeMipmapSizeInBytes(E_PIXEL_FORMAT format, unsigned int width, unsigned int height, unsigned int depth, unsigned char level, bool keepWidth)
{
    const unsigned int levelWidth = keepWidth ? width : std::max(width >> level, 1u);
    const unsigned int levelHeight = std::max(height >> level, 1u);
    const unsigned int levelDepth = std::max(depth >> level, 1u);
    return computeSizeInBytes(format, levelWidth, levelHeight) * levelDepth;
}

int computeMipmapSizeInBytes(E_PIXEL_FORMAT format, unsigned int width, unsigned int height, unsigned char level, bool keepWidth)
{
    const unsigned int levelWidth = keepWidth ? width : std::max(width >> level, 1u);
    const unsigned int levelHeight = std::max(height >> level, 1u);
    return computeSizeInBytes(format, levelWidth, levelHeight);
}

namespace {

bool copy(E_PIXEL_FORMAT format, const void *src, unsigned int srcPitch, void *dst, unsigned int dstPitch, unsigned int width, unsigned int height, bool flip)
{
    if ((getDescription(format).Flags & detail::EFF_COMPRESSED) && flip) {
        os::Printer::log("flipping compressed pixel format not supported", ELOGL_3);
        return false;
    }

    const unsigned int rowSize = computePitch(format, width);
    unsigned int rows = height / getDescription(format).BlockHeight;
    if (src == dst) {
        if (srcPitch != dstPitch) {
            os::Printer::log("Bad conversion parameters", "in-place conversion with different pitch", ELOGL_3);
            return false;
        }
        if (flip) {
            const int step = -static_cast<int>(dstPitch);
            unsigned char *lower = static_cast<unsigned char *>(dst) + (rows - 1) * dstPitch;
            core::SScopedEnableProcessBufferHeapExcess heapExcess(true);
            void *const row = core::allocProcessBuffer(rowSize);
            for (unsigned char *upper = static_cast<unsigned char *>(const_cast<void *>(src)); lower >= upper; lower += step, upper += srcPitch) {
                memcpy(row, lower, rowSize);
                memcpy(lower, upper, rowSize);
                memcpy(upper, row, rowSize);
            }
            if (row)
                core::releaseProcessBuffer(row);
        }
        return true;
    }

    if (!flip && rowSize == srcPitch && srcPitch == dstPitch) {
        dstPitch *= rows;
        memcpy(dst, src, dstPitch);
        return true;
    }
    int step = dstPitch;
    if (flip) {
        step = -step;
        dst = static_cast<unsigned char *>(dst) + (rows - 1) * dstPitch;
    }
    for (; rows != 0; --rows) {
        memcpy(dst, src, rowSize);
        src = static_cast<const unsigned char *>(src) + srcPitch;
        dst = static_cast<unsigned char *>(dst) + step;
    }
    return true;
}

}

namespace {

// Reads a pixel, converts it as a whole and writes it.
template<typename PackedConverter, typename Reader, typename DstType> struct SPackedPixelConverter : PackedConverter {
    typedef typename Reader::Type Src;
    typedef DstType Dst;

    SPackedPixelConverter(E_PIXEL_FORMAT srcFormat, E_PIXEL_FORMAT dstFormat) : PackedConverter(srcFormat, dstFormat) {}
    Dst *operator()(const Src *src, Dst *dst) const
    {
        *dst = convertPixel(Reader::read(src));
        return dst + 1;
    }
    unsigned int convertPixel(unsigned int pixel) const { return PackedConverter::operator()(pixel); }
};

// Nothing to widen: only shifts and masks.
template<typename Reader, typename DstType> struct SPackedPixelConverter<SPackedConverter<EPCT_0, EPCT_0>, Reader, DstType> : SPackedConverter<EPCT_0, EPCT_0> {
    typedef typename Reader::Type Src;
    typedef DstType Dst;
    typedef SPackedConverter<EPCT_0, EPCT_0> PackedConverter;

    SPackedPixelConverter(E_PIXEL_FORMAT srcFormat, E_PIXEL_FORMAT dstFormat) : PackedConverter(srcFormat, dstFormat) {}
    Dst *operator()(const Src *src, void * dst) const
    {
        *static_cast<Dst *>(dst) = convertPixel(Reader::read(src));
        return static_cast<Dst *>(dst) + 1;
    }
    unsigned int convertPixel(unsigned int pixel) const { return PackedConverter::operator()(pixel); }
};

// Sizes of one component in both formats.
struct SComponentBits {
    unsigned char Src;
    unsigned char Dst;
};

template<typename Src, typename Dst>
bool convertPackedImpl(E_PIXEL_FORMAT srcFormat, const Src *src, unsigned int srcPitch, E_PIXEL_FORMAT dstFormat, Dst *dst, unsigned int dstPitch,
    unsigned int width, unsigned int height, bool flip)
{
    // A component that is missing in the source needs no widening.
    unsigned char greenSrc;
    unsigned char greenDst;
    SComponentBits green;
    unsigned char srcGreenBits;
    bool keepGreen;
    SComponentBits alpha;
    unsigned char srcAlphaBits;
    bool keepAlpha;

    greenSrc = getDescription(srcFormat).Bits[1];
    greenDst = getDescription(dstFormat).Bits[1];
    srcGreenBits = greenSrc;
    if (srcGreenBits == 0)
        srcGreenBits = greenDst;
    if (greenDst == 0)
        keepGreen = true;
    else
        keepGreen = srcGreenBits >= greenDst;
    if (keepGreen) {
        alpha.Src = getDescription(srcFormat).Bits[3];
        alpha.Dst = getDescription(dstFormat).Bits[3];
        srcAlphaBits = alpha.Src;
        if (srcAlphaBits == 0)
            srcAlphaBits = alpha.Dst;
        if (alpha.Dst == 0)
            keepAlpha = true;
        else
            keepAlpha = srcAlphaBits >= alpha.Dst;
        if (keepAlpha) {
            const SPackedPixelConverter<SPackedConverter<EPCT_0, EPCT_0>, SPixelReader<Src>, Dst> converter(srcFormat, dstFormat);
            return convertPixels(converter, srcFormat, src, srcPitch, dst, dstPitch, width, height, flip);
        }
        // The factor belongs to the other side, as below: the last converter is never used.
        if (srcAlphaBits < 2 * alpha.Dst) {
            const SPackedPixelConverter<SPackedConverter<EPCT_0, EPCT_2>, SPixelReader<Src>, Dst> converter(srcFormat, dstFormat);
            return convertPixels(converter, srcFormat, src, srcPitch, dst, dstPitch, width, height, flip);
        }
        {
            const SPackedPixelConverter<SPackedConverter<EPCT_0, EPCT_1>, SPixelReader<Src>, Dst> converter(srcFormat, dstFormat);
            return convertPixels(converter, srcFormat, src, srcPitch, dst, dstPitch, width, height, flip);
        }
    }
    if (2 * srcGreenBits < greenDst) {
        const SPackedPixelConverter<SPackedConverter<EPCT_2, EPCT_0>, SPixelReader<Src>, Dst> converter(srcFormat, dstFormat);
        return convertPixels(converter, srcFormat, src, srcPitch, dst, dstPitch, width, height, flip);
    }

    alpha.Src = getDescription(srcFormat).Bits[3];
    alpha.Dst = getDescription(dstFormat).Bits[3];
    srcAlphaBits = alpha.Src;
    if (srcAlphaBits == 0)
        srcAlphaBits = alpha.Dst;
    if (alpha.Dst == 0)
        keepAlpha = true;
    else
        keepAlpha = srcAlphaBits >= alpha.Dst;
    if (keepAlpha) {
        const SPackedPixelConverter<SPackedConverter<EPCT_1, EPCT_0>, SPixelReader<Src>, Dst> converter(srcFormat, dstFormat);
        return convertPixels(converter, srcFormat, src, srcPitch, dst, dstPitch, width, height, flip);
    }
    if (2 * srcAlphaBits < alpha.Dst) {
        const SPackedPixelConverter<SPackedConverter<EPCT_1, EPCT_2>, SPixelReader<Src>, Dst> converter(srcFormat, dstFormat);
        return convertPixels(converter, srcFormat, src, srcPitch, dst, dstPitch, width, height, flip);
    }
    {
        const SPackedPixelConverter<SPackedConverter<EPCT_1, EPCT_1>, SPixelReader<Src>, Dst> converter(srcFormat, dstFormat);
        return convertPixels(converter, srcFormat, src, srcPitch, dst, dstPitch, width, height, flip);
    }
}

#define PACKED_CASE(SrcType, DstType, Src, Dst) \
    case SrcType * 4 | DstType: \
        return convertPackedImpl(srcFormat, static_cast<const Src *>(src), srcPitch, dstFormat, static_cast<Dst *>(dst), dstPitch, width, height, flip)

bool convertPacked(E_PIXEL_FORMAT srcFormat, const void *src, unsigned int srcPitch, E_PIXEL_FORMAT dstFormat, void *dst, unsigned int dstPitch,
    unsigned int width, unsigned int height, bool flip)
{
    switch (getPackedType(srcFormat) * 4 | getPackedType(dstFormat)) {
    PACKED_CASE(detail::ECT_UNSIGNED_BYTE, detail::ECT_UNSIGNED_BYTE, unsigned char, unsigned char);
    PACKED_CASE(detail::ECT_UNSIGNED_BYTE, detail::ECT_UNSIGNED_SHORT, unsigned char, unsigned short);
    PACKED_CASE(detail::ECT_UNSIGNED_BYTE, detail::ECT_UNSIGNED_INT, unsigned char, unsigned int);
    PACKED_CASE(detail::ECT_UNSIGNED_SHORT, detail::ECT_UNSIGNED_BYTE, unsigned short, unsigned char);
    PACKED_CASE(detail::ECT_UNSIGNED_SHORT, detail::ECT_UNSIGNED_SHORT, unsigned short, unsigned short);
    PACKED_CASE(detail::ECT_UNSIGNED_SHORT, detail::ECT_UNSIGNED_INT, unsigned short, unsigned int);
    PACKED_CASE(detail::ECT_UNSIGNED_INT, detail::ECT_UNSIGNED_BYTE, unsigned int, unsigned char);
    PACKED_CASE(detail::ECT_UNSIGNED_INT, detail::ECT_UNSIGNED_SHORT, unsigned int, unsigned short);
    PACKED_CASE(detail::ECT_UNSIGNED_INT, detail::ECT_UNSIGNED_INT, unsigned int, unsigned int);
    default:
        return false;
    }
}

}
namespace {

// Components of the same type only change their places: Table[i] is the place of component i of the destination in the source.
template<typename T, int Count> struct SSwizzleConverter {
    typedef T Src;
    typedef T Dst;

    SSwizzleConverter(E_PIXEL_FORMAT srcFormat, E_PIXEL_FORMAT dstFormat) { computeRelativeSwizzleTable(srcFormat, dstFormat, Table); }
    T *operator()(const T *src, T *dst) const
    {
        SSwizzler<T, Count>::swizzle(dst, src, Table);
        return dst + Count;
    }

    unsigned char Table[4];
};

template<typename T>
bool swizzle(E_PIXEL_FORMAT srcFormat, const T *src, unsigned int srcPitch, E_PIXEL_FORMAT dstFormat, T *dst, unsigned int dstPitch,
    unsigned int width, unsigned int height, bool flip)
{
    switch (getDescription(dstFormat).ComponentCount) {
    case 2: {
        const SSwizzleConverter<T, 2> converter(srcFormat, dstFormat);
        return convertPixels(converter, srcFormat, src, srcPitch, dst, dstPitch, width, height, flip);
    }
    case 3: {
        const SSwizzleConverter<T, 3> converter(srcFormat, dstFormat);
        return convertPixels(converter, srcFormat, src, srcPitch, dst, dstPitch, width, height, flip);
    }
    case 4: {
        const SSwizzleConverter<T, 4> converter(srcFormat, dstFormat);
        return convertPixels(converter, srcFormat, src, srcPitch, dst, dstPitch, width, height, flip);
    }
    default: return false;
    }
}

template<typename Dst>
bool convertPacked24(E_PIXEL_FORMAT srcFormat, const void *src, unsigned int srcPitch, E_PIXEL_FORMAT dstFormat, void *dst, unsigned int dstPitch,
    unsigned int width, unsigned int height, bool flip)
{
    if (getDescription(dstFormat).Bits[1] > 8) {
        const SPackedPixelConverter<SPackedConverter<EPCT_1, EPCT_0>, SPixelReader24, Dst> converter(srcFormat, dstFormat);
        return convertPixels(converter, srcFormat, static_cast<const unsigned char *>(src), srcPitch, static_cast<Dst *>(dst), dstPitch, width, height, flip);
    }
    {
        const SPackedPixelConverter<SPackedConverter<EPCT_0, EPCT_0>, SPixelReader24, Dst> converter(srcFormat, dstFormat);
        return convertPixels(converter, srcFormat, static_cast<const unsigned char *>(src), srcPitch, static_cast<Dst *>(dst), dstPitch, width, height, flip);
    }
}

bool decompress(E_PIXEL_FORMAT srcFormat, const void *src, unsigned int srcPitch, E_PIXEL_FORMAT dstFormat, void *dst, unsigned int dstPitch,
    unsigned int width, unsigned int height, bool flip);

}

bool convert(E_PIXEL_FORMAT srcFormat, const void *src, unsigned int srcPitch, E_PIXEL_FORMAT dstFormat, void *dst, unsigned int dstPitch,
    unsigned int width, unsigned int height, bool flip)
{
    if (srcPitch == 0)
        srcPitch = computePitch(srcFormat, width);
    if (dstPitch == 0)
        dstPitch = computePitch(dstFormat, width);
    if (srcFormat == dstFormat)
        return copy(srcFormat, src, srcPitch, dst, dstPitch, width, height, flip);
    if (src == dst && (computePitch(srcFormat, width) != computePitch(dstFormat, width) || srcPitch != dstPitch)) {
        os::Printer::log("in place conversion with different format pitches not supported", ELOGL_3);
        return false;
    }

    const unsigned int dstFlags = getDescription(dstFormat).Flags;
    if (dstFlags & detail::EFF_COMPRESSED) {
        os::Printer::log("Compressed destination format not supported", getFormatName(dstFormat), ELOGL_3);
        return false;
    }
    const unsigned int srcFlags = getDescription(srcFormat).Flags;
    if (srcFlags & detail::EFF_COMPRESSED)
        return decompress(srcFormat, src, srcPitch, dstFormat, dst, dstPitch, width, height, flip);

    if ((dstFlags & detail::EFF_LUMINANCE) && !(srcFlags & detail::EFF_LUMINANCE))
        return convertRGBtoLuminance(srcFormat, src, srcPitch, dstFormat, dst, dstPitch, width, height, flip);

    if (getDescription(srcFormat).ComponentType == getDescription(dstFormat).ComponentType && !(srcFlags & detail::EFF_PACKED) && !(dstFlags & detail::EFF_PACKED)
        && (!(dstFlags & detail::EFF_ALPHA) || (srcFlags & detail::EFF_ALPHA)) && srcFormat != EPF_A8 && dstFormat != EPF_A8) {
        switch (getDescription(srcFormat).ComponentType) {
        case detail::ECT_UNSIGNED_BYTE:
            return swizzle(srcFormat, static_cast<const unsigned char *>(src), srcPitch, dstFormat, static_cast<unsigned char *>(dst), dstPitch, width, height, flip);
        case detail::ECT_UNSIGNED_SHORT:
        case detail::ECT_HALF_FLOAT:
            return swizzle(srcFormat, static_cast<const unsigned short *>(src), srcPitch, dstFormat, static_cast<unsigned short *>(dst), dstPitch, width, height, flip);
        case detail::ECT_UNSIGNED_INT:
        case detail::ECT_FLOAT:
            return swizzle(srcFormat, static_cast<const unsigned int *>(src), srcPitch, dstFormat, static_cast<unsigned int *>(dst), dstPitch, width, height, flip);
        default:
            return false;
        }
    }
    if ((srcFlags & detail::EFF_FLOAT) || (dstFlags & detail::EFF_FLOAT)) {
        os::Printer::log("handling floating point conversion (except swizzle from RGBA to RGB with same component type) not implemented yet", ELOGL_3);
        return false;
    }

    if (srcFormat == EPF_R8_G8_B8 || srcFormat == EPF_B8_G8_R8) {
        switch (getPackedType(dstFormat)) {
        case detail::ECT_UNSIGNED_BYTE:
            return convertPacked24<unsigned char>(srcFormat, src, srcPitch, dstFormat, dst, dstPitch, width, height, flip);
        case detail::ECT_UNSIGNED_SHORT:
            return convertPacked24<unsigned short>(srcFormat, src, srcPitch, dstFormat, dst, dstPitch, width, height, flip);
        case detail::ECT_UNSIGNED_INT:
            return convertPacked24<unsigned int>(srcFormat, src, srcPitch, dstFormat, dst, dstPitch, width, height, flip);
        default:
            return false;
        }
    }
    return convertPacked(srcFormat, src, srcPitch, dstFormat, dst, dstPitch, width, height, flip);
}

namespace {

bool decompress(E_PIXEL_FORMAT srcFormat, const void *src, unsigned int srcPitch, E_PIXEL_FORMAT dstFormat, void *dst, unsigned int dstPitch,
    unsigned int width, unsigned int height, bool flip)
{
    if (srcFormat >= EPF_COMPRESSED_RGB_S3_TC_DXT1 && srcFormat <= EPF_COMPRESSED_RGBA_S3_TC_DXT5) {
        os::Printer::log("decompression of DXT formats not implemented", ELOGL_3);
        return false;
    }
    if (static_cast<unsigned int>(computePitch(srcFormat, width)) != srcPitch) {
        os::Printer::log("decompressing PVRTC formats with non \"natural\" pitch size not supported", ELOGL_3);
        return false;
    }

    const unsigned int naturalPitch = computePitch(dstFormat, width);
    boost::scoped_array<unsigned char> buffer;
    void *decompressed = dst;
    if (dstFormat != EPF_R8_G8_B8_A8 || naturalPitch != dstPitch) {
        os::Printer::log("slow path decompression", "destination is not R8G8B8A8 or does not have the \"natural\" pitch of that format", ELOGL_2);
        buffer.reset(new unsigned char[4 * width * height]);
        decompressed = buffer.get();
    }
    PVRTCDecompress(src, srcFormat == EPF_COMPRESSED_RGB_PVRTC_2_BPP || srcFormat == EPF_COMPRESSED_RGBA_PVRTC_2_BPP, width, height, static_cast<unsigned char *>(decompressed));

    if (buffer)
        return convert(EPF_R8_G8_B8_A8, buffer.get(), naturalPitch, dstFormat, dst, dstPitch, width, height, flip);
    if (flip)
        return convert(EPF_R8_G8_B8_A8, decompressed, naturalPitch, dstFormat, dst, dstPitch, width, height, true);
    return true;
}

}

}}}
