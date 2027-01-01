// Dungeon Hunter 2 reconstruction: github.com/AdamCelermajer/DH_sc
// Copyright (C) 2002-2009 Nikolaus Gebhardt / Thomas Alten
// This file is part of the "Irrlicht Engine".
// For conditions of distribution and use, see copyright notice in irrlicht.h
// Altered: the image of the Glitch engine, with mipmaps and more pixel formats.
#include "glitch/video/CImage.h"
#include <algorithm>
#include <cmath>
#include <cstring>
#include <boost/scoped_array.hpp>
#include "functions.h"
#include "glitch/core/position2d.h"
#include "glitch/core/rect.h"
#include "glitch/video/SColor.h"
#include "glitch/video/pixel_format/detail.h"

namespace glitch { namespace video {

using pixel_format::detail::PFDTable;

// the bytes of an A8R8G8B8 word
union SA8R8G8B8 {
    struct {
        unsigned char m_alpha;
        unsigned char m_red;
        unsigned char m_green;
        unsigned char m_blue;
    } m_bytes;
    unsigned int m_value;
};

static inline SColor A8R8G8B8toSColor(unsigned int value)
{
    SColor color;
    color.set(value, value >> 8, value >> 16, value >> 24);
    return color;
}

SColor R5G6B5toSColor(unsigned short value)
{
    const int v = value;
    SA8R8G8B8 color;
    color.m_bytes.m_alpha = 0xff;
    color.m_bytes.m_green = ((v & 0x07e0) >> 2) | ((v & 0x07e0) >> 8);
    color.m_bytes.m_blue = ((v & 0x001f) << 3) | ((v & 0x001f) >> 2);
    color.m_bytes.m_red = ((v & 0xf800) >> 8) | ((v & 0xf800) >> 13);
    return SColor(color.m_value);
}

SColor A1R5G5B5toSColor(unsigned short value)
{
    const unsigned char alpha = static_cast<unsigned char>(static_cast<short>(value) >> 15);
    const unsigned char red = static_cast<unsigned char>(((value & 0x7c00) >> 7) | ((value & 0x7c00) >> 12));
    const unsigned char green = static_cast<unsigned char>(((value & 0x03e0) >> 2) | ((value & 0x03e0) >> 8));
    const unsigned char blue = static_cast<unsigned char>(((value & 0x001f) << 3) | ((value & 0x001f) >> 2));
    return SColor(alpha | (red << 8) | (green << 16) | (blue << 24));
}

static inline unsigned short toA1R5G5B5(const SColor &color)
{
    const unsigned int blue = color.Blue;
    return static_cast<unsigned int>(((color.Alpha & 0x80) << 8) | ((color.Red & 0xf8) << 7) | ((color.Green & 0xf8) << 2)) | (blue >> 3);
}

static inline unsigned int toR5G6B5(const SColor &color)
{
    const unsigned int blue = color.Blue;
    return static_cast<unsigned int>(((color.Red & 0xf8) << 8) | ((color.Green & 0xfc) << 3)) | (blue >> 3);
}

static inline unsigned int packBytes(const unsigned char &first, const unsigned char &second, const unsigned char &third, const unsigned char &fourth)
{
    unsigned char bytes[4];
    bytes[0] = first;
    bytes[1] = second;
    bytes[2] = third;
    bytes[3] = fourth;
    return *reinterpret_cast<const unsigned int *>(bytes);
}

static inline void memset32(void *target, unsigned int value, unsigned int size)
{
    unsigned int *words = static_cast<unsigned int *>(target);
    unsigned int i = size >> (2 + 3);
    while (i) {
        words[0] = value;
        words[1] = value;
        words[2] = value;
        words[3] = value;
        words[4] = value;
        words[5] = value;
        words[6] = value;
        words[7] = value;
        words += 8;
        --i;
    }
    i = (size >> 2) & 7;
    while (i) {
        words[0] = value;
        words += 1;
        --i;
    }
}

static inline int getLevelSize(int size, unsigned char level)
{
    if (size > 0)
        size = std::max(1u, static_cast<unsigned int>(size) >> level);
    return size;
}

void CImage::copyToScalingBoxFilter(const boost::intrusive_ptr<CImage> &target, int bias)
{
    copyToScaling(target, bias);
}

void CImage::copyToScaling(const boost::intrusive_ptr<CImage> &target, int bias)
{
    if (!target)
        return;

    if (target->m_unk_10.Width == m_unk_10.Width && target->m_unk_10.Height == m_unk_10.Height) {
        const int w = target->m_unk_10.Width;
        const int h = target->m_unk_10.Height;
        core::position2d<int> pos(0, 0);
        copyTo(target, pos, core::recti(0, 0, w, h), 0, 0);
    } else {
        copyToScaling(target->m_unk_8, target->m_unk_10.Width, target->m_unk_10.Height, target->m_unk_20, bias, 0);
    }
}

void CImage::copyTo(const boost::intrusive_ptr<CImage> &target, const core::position2d<int> &position, const core::recti &sourceRect, const core::recti *clipRect, unsigned int level)
{
    if (level > target->m_unk_24)
        return;

    core::recti clip;
    if (clipRect) {
        clip = *clipRect;
    } else {
        const int w = getLevelSize(target->m_unk_10.Width, level);
        const int h = getLevelSize(target->m_unk_10.Height, level);
        clip = core::recti(0, 0, w, h);
    }

    const int x0 = position.X;
    if (clip.LowerRightCorner.X < x0)
        return;
    const int y0 = position.Y;
    if (clip.LowerRightCorner.Y < y0)
        return;

    int x = x0;
    int y = y0;
    core::recti source(sourceRect);
    int left = source.UpperLeftCorner.X;
    if (x < clip.UpperLeftCorner.X) {
        const int shift = clip.UpperLeftCorner.X - x;
        x -= shift; // sic
        left += shift;
    }
    int top = source.UpperLeftCorner.Y;
    if (y < clip.UpperLeftCorner.Y) {
        const int shift = clip.UpperLeftCorner.Y - y;
        y -= shift; // sic
        top += shift;
    }
    const int right = x + source.LowerRightCorner.X - left;
    if (clip.LowerRightCorner.X < right)
        source.LowerRightCorner.X -= right - clip.LowerRightCorner.X;
    const int bottom = y + source.LowerRightCorner.Y - top;
    if (clip.LowerRightCorner.Y < bottom)
        source.LowerRightCorner.Y -= bottom - clip.LowerRightCorner.Y;

    const int width = source.LowerRightCorner.X - left;
    const int height = source.LowerRightCorner.Y - top;
    if (width <= 0 || height <= 0)
        return;

    const unsigned char *sourceData = m_unk_8;
    const unsigned int sourcePitch = m_unk_18;
    const unsigned char sourceBytes = PFDTable[m_unk_20].BytesPerBlock;
    unsigned char *targetData;
    unsigned int targetPitch;
    if (level != 0) {
        targetData = target->m_unk_C[level - 1];
        targetPitch = pixel_format::computePitch(target->m_unk_20, getLevelSize(target->m_unk_10.Width, level));
    } else {
        targetData = target->m_unk_8;
        targetPitch = target->m_unk_18;
    }
    pixel_format::convert(m_unk_20, sourceData + source.UpperLeftCorner.Y * sourcePitch + source.UpperLeftCorner.X * sourceBytes, m_unk_18,
        target->m_unk_20, targetData + targetPitch * y + x * PFDTable[target->m_unk_20].BytesPerBlock, targetPitch, width, height, false);
}

void CImage::fill(const SColor &color)
{
    unsigned int value;
    switch (m_unk_20) {
    case EPF_A1_R5_G5_B5:
        value = toA1R5G5B5(color);
        value |= value << 16;
        break;
    case EPF_R5_G6_B5:
        value |= value << 16;
        value = toR5G6B5(color);
        break;
    case EPF_A8_R8_G8_B8:
        value = packBytes(color.Alpha, color.Red, color.Green, color.Blue);
        break;
    case EPF_R8_G8_B8_A8:
        value = packBytes(color.Red, color.Green, color.Blue, color.Alpha);
        break;
    case EPF_B8_G8_R8_A8:
        value = packBytes(color.Blue, color.Green, color.Red, color.Alpha);
        break;
    default:
        return;
    }
    memset32(m_unk_8, value, m_unk_1C);
}

static inline bool isDirectlyScalable(E_PIXEL_FORMAT format)
{
    return !(PFDTable[format].Flags & pixel_format::detail::EFF_PACKED) && PFDTable[format].BitsPerPixel == 32;
}

// The mean of the source pixels under each target pixel, weighted by the part that is covered.
void CImage::copyToScaling(void *target, unsigned int width, unsigned int height, E_PIXEL_FORMAT format, unsigned int pitch, int bias)
{
    if (!target || !width || !height)
        return;

    if (pitch == 0)
        pitch = pixel_format::computePitch(format, width);

    const unsigned char *source = m_unk_8;
    unsigned int sourcePitch = m_unk_18;
    E_PIXEL_FORMAT sourceFormat = m_unk_20;
    const bool isFlag8 = m_unk_10.Width == static_cast<int>(width) && m_unk_10.Height == static_cast<int>(height) && bias == 0;
    if (isFlag8) {
        pixel_format::convert(m_unk_20, m_unk_8, m_unk_18, format, target, pitch, width, height, false);
        return;
    }

    const E_PIXEL_FORMAT intermediateFormat = EPF_R8_G8_B8_A8;
    boost::scoped_array<unsigned char> sourceBuffer;
    if (isDirectlyScalable(sourceFormat)) {
    } else {
        sourcePitch = pixel_format::computePitch(intermediateFormat, m_unk_10.Width);
        sourceBuffer.reset(new unsigned char[sourcePitch * m_unk_10.Height]);
        pixel_format::convert(m_unk_20, m_unk_8, m_unk_18, intermediateFormat, sourceBuffer.get(), sourcePitch, m_unk_10.Width, m_unk_10.Height, false);
        source = sourceBuffer.get();
        sourceFormat = intermediateFormat;
    }

    E_PIXEL_FORMAT scaledFormat = format;
    unsigned char *scaled = static_cast<unsigned char *>(target);
    unsigned int scaledPitch = pitch;
    boost::scoped_array<unsigned char> scaledBuffer;
    if (isDirectlyScalable(format)) {
    } else {
        scaledPitch = pixel_format::computePitch(intermediateFormat, width);
        scaledBuffer.reset(new unsigned char[scaledPitch * height]);
        scaled = scaledBuffer.get();
        scaledFormat = intermediateFormat;
    }

    unsigned char swizzle[4];
    pixel_format::computeRelativeSwizzleTable(sourceFormat, scaledFormat, swizzle);

    const float scaleX = m_unk_10.Width / static_cast<float>(width);
    const float scaleY = m_unk_10.Height / static_cast<float>(height);
    const float offset = static_cast<float>(bias);
    unsigned char *targetRow = scaled;
    float top = 0.0f;
    for (unsigned int y = 0; y < height; ++y) {
        const float bottom = (y + 1) * scaleY;
        const float firstRow = floorf(top + 0.0001f);
        const unsigned char *sourceRow = source + static_cast<int>(firstRow) * sourcePitch;
        float left = 0.0f;
        for (unsigned int x = 0; x != width; ++x) {
            float total = 0.0f;
            float sums[4] = { 0.0f, 0.0f, 0.0f, 0.0f };
            const float right = (x + 1) * scaleX;
            const float firstColumn = floorf(left + 0.0001f);
            const unsigned char *row = sourceRow + static_cast<int>(firstColumn) * 4;
            for (float sourceY = firstRow; sourceY < bottom; sourceY += 1.0f) {
                float rowWeight = 1.0f;
                if (sourceY < top)
                    rowWeight = 1.0f + sourceY - top;
                else if (sourceY + 1.0f > bottom)
                    rowWeight = bottom - sourceY;
                const unsigned char *pixel = row;
                for (float sourceX = firstColumn; sourceX < right; sourceX += 1.0f) {
                    float weight = rowWeight;
                    if (sourceX < left)
                        weight *= sourceX + 1.0f - left;
                    else if (sourceX + 1.0f > right)
                        weight *= right - sourceX;
                    if (weight == 1.0f) {
                        sums[0] += pixel[0];
                        sums[1] += pixel[1];
                        sums[2] += pixel[2];
                        sums[3] += pixel[3];
                        total += 1.0f;
                    } else {
                        sums[0] += pixel[0] * weight;
                        sums[1] += pixel[1] * weight;
                        sums[2] += pixel[2] * weight;
                        sums[3] += pixel[3] * weight;
                        total += weight;
                    }
                    pixel += 4;
                }
                row += sourcePitch;
            }
            targetRow[x * 4] = static_cast<unsigned char>((offset + sums[swizzle[0]]) / total);
            targetRow[x * 4 + 1] = static_cast<unsigned char>((offset + sums[swizzle[1]]) / total);
            targetRow[x * 4 + 2] = static_cast<unsigned char>((offset + sums[swizzle[2]]) / total);
            targetRow[x * 4 + 3] = static_cast<unsigned char>((offset + sums[swizzle[3]]) / total);
            left = right;
        }
        targetRow += scaledPitch;
        top = bottom;
    }

    if (scaled != static_cast<unsigned char *>(target) && scaledBuffer.get())
        pixel_format::convert(scaledFormat, scaled, scaledPitch, format, target, pitch, width, height, false);
}

void CImage::setPixel(unsigned int x, unsigned int y, const SColor &color)
{
    if (x >= static_cast<unsigned int>(m_unk_10.Width) || y >= static_cast<unsigned int>(m_unk_10.Height))
        return;

    switch (m_unk_20) {
    case EPF_A1_R5_G5_B5: {
        unsigned char *row = m_unk_8 + y * m_unk_18;
        *reinterpret_cast<unsigned short *>(row + (x << 1)) = toA1R5G5B5(color);
        break;
    }
    case EPF_R5_G6_B5: {
        unsigned char *row = m_unk_8 + y * m_unk_18;
        *reinterpret_cast<unsigned short *>(row + (x << 1)) = toR5G6B5(color);
        break;
    }
    case EPF_R8_G8_B8: {
        unsigned char *pixel = m_unk_8 + y * m_unk_18 + x * 3;
        pixel[0] = color.Red;
        pixel[1] = color.Green;
        pixel[2] = color.Blue;
        break;
    }
    case EPF_A8_R8_G8_B8: {
        unsigned int *row = reinterpret_cast<unsigned int *>(m_unk_8 + y * m_unk_18);
        row[x] = packBytes(color.Alpha, color.Red, color.Green, color.Blue);
        break;
    }
    case EPF_R8_G8_B8_A8: {
        unsigned int *row = reinterpret_cast<unsigned int *>(m_unk_8 + y * m_unk_18);
        row[x] = packBytes(color.Red, color.Green, color.Blue, color.Alpha);
        break;
    }
    case EPF_A8: {
        unsigned char *row = m_unk_8 + y * m_unk_18;
        row[x] = color.Alpha;
        break;
    }
    default:
        break;
    }
}

static inline SColor unpackA8R8G8B8(unsigned int value)
{
    SColor color;
    color.set(value, value >> 24, value >> 16, value >> 8);
    return color;
}

static inline SColor unpackA8R8G8B8Test(unsigned int value)
{
    SColor color;
    color.set(value, value >> 24, value >> 16, value >> 8);
    return color;
}

static inline SColor unpackB8G8R8A8Test(unsigned int value)
{
    SColor color;
    color.set(value >> 24, value, value >> 8, value >> 16);
    return color;
}

SColor CImage::getPixel(unsigned int x, unsigned int y) const
{
    if (x >= static_cast<unsigned int>(m_unk_10.Width) || y >= static_cast<unsigned int>(m_unk_10.Height))
        return SColor(0, 0, 0, 0);

    switch (m_unk_20) {
    case EPF_A1_R5_G5_B5:
        return A1R5G5B5toSColor(reinterpret_cast<const unsigned short *>(m_unk_8)[y * m_unk_10.Width + x]);
    case EPF_R5_G6_B5:
        return R5G6B5toSColor(reinterpret_cast<const unsigned short *>(m_unk_8)[y * m_unk_10.Width + x]);
    case EPF_A8_R8_G8_B8:
        return unpackA8R8G8B8Test(reinterpret_cast<const unsigned int *>(m_unk_8)[y * m_unk_10.Width + x]);
    case EPF_B8_G8_R8_A8:
        return unpackB8G8R8A8Test(reinterpret_cast<const unsigned int *>(m_unk_8)[y * m_unk_10.Width + x]);
    case EPF_R8_G8_B8: {
        const unsigned char *pixel = m_unk_8 + (y * m_unk_10.Width + x) * 3;
        return SColor(255, pixel[0], pixel[1], pixel[2]);
    }
    case EPF_A8:
        return SColor(m_unk_8[y * m_unk_10.Width + x], 0, 0, 0);
    default:
        return SColor(0, 0, 0, 0);
    }
}

// The levels stand in one block behind the image itself.
CImage::CImage(E_PIXEL_FORMAT format, const core::dimension2di &size, void *data, unsigned int dataSize, unsigned int levelCount, bool useForeignMemory, bool deleteMemory)
    : IReferenceCounted(0), m_unk_8(0), m_unk_C(0), m_unk_10(size), m_unk_1C(dataSize), m_unk_20(format), m_unk_24(levelCount), m_unk_28(false), m_unk_29(deleteMemory)
{
    if (useForeignMemory) {
        m_unk_8 = reinterpret_cast<unsigned char *>(0xbadf00d);
        initData(false);
        m_unk_8 = static_cast<unsigned char *>(data);
    } else {
        m_unk_8 = 0;
        initData(false);
        memcpy(m_unk_8, data, dataSize);
    }

    if (m_unk_24) {
        m_unk_C = new unsigned char *[m_unk_24 + 1];
        unsigned char *level = m_unk_8;
        const int width = m_unk_10.Width;
        const int height = m_unk_10.Height;
        unsigned int i = 0;
        for (; i < m_unk_24; ++i) {
            level += pixel_format::computeMipmapSizeInBytes(format, width, height, static_cast<unsigned char>(i), false);
            m_unk_C[i] = level;
        }
        m_unk_C[i] = 0;
    }
}

CImage::CImage(E_PIXEL_FORMAT format, const core::dimension2di &size)
    : IReferenceCounted(0), m_unk_8(0), m_unk_C(0), m_unk_10(size), m_unk_18(0), m_unk_1C(0), m_unk_20(format), m_unk_24(0), m_unk_28(false), m_unk_29(true)
{
    initData(true);
}

CImage::CImage(E_PIXEL_FORMAT format, const boost::intrusive_ptr<CImage> &source)
    : IReferenceCounted(0), m_unk_8(0), m_unk_C(0), m_unk_18(0), m_unk_1C(0), m_unk_20(format), m_unk_24(0), m_unk_28(false), m_unk_29(true)
{
    if (!source)
        return;

    m_unk_10 = source->m_unk_10;
    m_unk_28 = source->m_unk_28;
    initData(true);
    if (!pixel_format::convert(source->m_unk_20, source->m_unk_8, source->m_unk_18, m_unk_20, m_unk_8, m_unk_18, m_unk_10.Width, m_unk_10.Height, false)) {
        m_unk_20 = EPF_36;
        delete[] m_unk_8;
        m_unk_8 = 0;
        if (m_unk_C) {
            if (m_unk_28) {
                for (int i = 0; m_unk_C[i]; ++i) {
                    delete[] m_unk_C[i];
                    m_unk_C[i] = 0;
                }
            }
            delete[] m_unk_C;
        }
        m_unk_29 = false;
        m_unk_10 = core::dimension2di(0, 0);
        m_unk_1C = 0;
    }
}

void CImage::initData(bool allocMipmaps)
{
    unsigned int pitch = pixel_format::computePitch(m_unk_20, m_unk_10.Width);
    m_unk_18 = pitch;
    if (m_unk_1C == 0) {
        m_unk_1C = pitch * m_unk_10.Height;
    }
    if (m_unk_8 == 0) {
        m_unk_8 = new unsigned char[m_unk_1C];
    }

    if (allocMipmaps) {
        m_unk_24 = 0;
        if (m_unk_28 && m_unk_C == 0) {
            unsigned int w = m_unk_10.Width;
            unsigned int h = m_unk_10.Height;
            while (w != 1 || h != 1) {
                if (w >= 2) {
                    w >>= 1;
                }
                if (h >= 2) {
                    h >>= 1;
                }
                ++m_unk_24;
            }

            m_unk_C = new unsigned char *[m_unk_24 + 1];

            w = m_unk_10.Width;
            h = m_unk_10.Height;
            int level = 0;
            while (w != 1 || h != 1) {
                if (w >= 2) {
                    w >>= 1;
                }
                if (h >= 2) {
                    h >>= 1;
                }
                unsigned int bpp = PFDTable[m_unk_20].BytesPerBlock;
                unsigned int size = bpp * w * h;
                m_unk_C[level] = new unsigned char[size];
                memset(m_unk_C[level], level * 0xf, size);
                ++level;
            }
            m_unk_C[level] = 0;
        }
    }
}


CImage::~CImage()
{
    if (m_unk_29) {
        delete[] m_unk_8;
        if (m_unk_C) {
            if (m_unk_28) {
                for (int i = 0; m_unk_C[i]; ++i) {
                    delete[] m_unk_C[i];
                    m_unk_C[i] = 0;
                }
            }
            delete[] m_unk_C;
        }
    }
}

}}
