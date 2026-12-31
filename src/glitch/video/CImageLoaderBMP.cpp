// Copyright (C) 2002-2009 Nikolaus Gebhardt
// This file is part of the "Irrlicht Engine".
// For conditions of distribution and use, see copyright notice in irrlicht.h
// Altered: the version of the Glitch engine, with bit fields and its own pixel formats.
#include "glitch/video/CImageLoaderBMP.h"
#include "functions.h"
#include "globals.h"
#include "glitch/core/SScopedEnableProcessBufferHeapExcess.h"
#include "glitch/core/SScopedProcessArray.h"
#include "glitch/io/IReadFile.h"
#include "glitch/os/Printer.h"
#include "glitch/video/CImage.h"
#include "glitch/video/pixel_format/detail.h"

namespace glitch {
namespace video {

namespace {

enum { BMP_ID = 0x4d42 };
enum { COMPRESSION_RLE8 = 1, COMPRESSION_RLE4 = 2, COMPRESSION_BIT_FIELDS = 3 };

const E_PIXEL_FORMAT FORMAT_R5G6B5 = static_cast<E_PIXEL_FORMAT>(6);
const E_PIXEL_FORMAT FORMAT_B5G6R5 = static_cast<E_PIXEL_FORMAT>(7);
const E_PIXEL_FORMAT FORMAT_A1R5G5B5 = static_cast<E_PIXEL_FORMAT>(8);
const E_PIXEL_FORMAT FORMAT_R5G5B5A1 = static_cast<E_PIXEL_FORMAT>(9);
const E_PIXEL_FORMAT FORMAT_R8G8B8 = static_cast<E_PIXEL_FORMAT>(10);
const E_PIXEL_FORMAT FORMAT_B8G8R8 = static_cast<E_PIXEL_FORMAT>(11);
const E_PIXEL_FORMAT FORMAT_A8R8G8B8 = static_cast<E_PIXEL_FORMAT>(13);
const E_PIXEL_FORMAT FORMAT_UNKNOWN = static_cast<E_PIXEL_FORMAT>(0x24);

#pragma pack(push, 1)
struct SBMPHeader {
    unsigned short Id;
    unsigned int FileSize;
    unsigned int Reserved;
    unsigned int BitmapDataOffset;
    unsigned int BitmapHeaderSize;
    unsigned int Width;
    unsigned int Height;
    unsigned short Planes;
    unsigned short BPP;
    unsigned int Compression;
    unsigned int BitmapDataSize;
    unsigned int PixelPerMeterX;
    unsigned int PixelPerMeterY;
    unsigned int Colors;
    unsigned int ImportantColors;
};
#pragma pack(pop)

void decompress4BitRLE(boost::scoped_array<unsigned int> &bmpData, int size, int width, int height, int pitch)
{
    const int lineWidth = (width + 1) / 2 + pitch;
    unsigned char *source = reinterpret_cast<unsigned char *>(bmpData.get());
    unsigned char *p = reinterpret_cast<unsigned char *>(bmpData.get());
    unsigned char *newBmp = reinterpret_cast<unsigned char *>(new unsigned int[(lineWidth * height + 3) / 4]);
    unsigned char *d = newBmp;
    unsigned char *destEnd = newBmp + lineWidth * height;
    int line = 0;
    int shift = 4;

    while (source - p < size && d < destEnd) {
        if (*p == 0) {
            ++p;
            switch (*p) {
            case 0: // end of line
                ++p;
                ++line;
                d = newBmp + line * lineWidth;
                shift = 4;
                break;
            case 1: // end of bmp
                bmpData.reset(reinterpret_cast<unsigned int *>(newBmp));
                return;
            case 2: {
                ++p;
                const int x = *p;
                ++p;
                const int y = *p;
                ++p;
                d += x / 2 + y * lineWidth;
                shift = x % 2 == 0 ? 4 : 0;
                break;
            }
            default: { // absolute mode
                const int count = *p;
                ++p;
                const int readAdditional = (2 - count % 2) % 2;
                int readShift = 4;
                for (int i = 0; i < count; ++i) {
                    const int color = (*p >> readShift) & 0x0f;
                    readShift -= 4;
                    if (readShift < 0) {
                        ++*p;
                        readShift = 4;
                    }

                    const unsigned char mask = 0x0f << shift;
                    *d = (*d & ~mask) | ((color << shift) & mask);
                    shift -= 4;
                    if (shift < 0) {
                        shift = 4;
                        ++d;
                    }
                }
                for (int i = 0; i < readAdditional; ++i) {
                    ++p;
                }
            }
            }
        } else {
            const int count = *p;
            ++p;
            int color1 = *p;
            color1 = color1 & 0x0f;
            int color2 = *p;
            color2 = (color2 >> 4) & 0x0f;
            ++p;
            for (int i = 0; i < count; ++i) {
                const unsigned char mask = 0x0f << shift;
                const unsigned char toSet = (shift == 0 ? color1 : color2) << shift;
                *d = (*d & ~mask) | (toSet & mask);
                shift -= 4;
                if (shift < 0) {
                    shift = 4;
                    ++d;
                }
            }
        }
    }
    bmpData.reset(reinterpret_cast<unsigned int *>(newBmp));
    return;
}

void decompress8BitRLE(boost::scoped_array<unsigned int> &bmpData, int size, int width, int height, int pitch)
{
    unsigned char *source = reinterpret_cast<unsigned char *>(bmpData.get());
    unsigned char *p = reinterpret_cast<unsigned char *>(bmpData.get());
    unsigned char *newBmp = reinterpret_cast<unsigned char *>(new unsigned int[((width + pitch) * height + 3) / 4]);
    unsigned char *d = newBmp;
    unsigned char *destEnd = newBmp + (width + pitch) * height;
    int line = 0;

    while (source - p < size && d < destEnd) {
        if (*p == 0) {
            ++p;
            switch (*p) {
            case 0: // end of line
                ++p;
                ++line;
                d = newBmp + line * (width + pitch);
                break;
            case 1: // end of bmp
                bmpData.reset(reinterpret_cast<unsigned int *>(newBmp));
                return;
            case 2: // delta
                ++p;
                d += *p;
                ++p;
                d += *p * (width + pitch);
                ++p;
                break;
            default: { // absolute mode
                const int count = *p;
                ++p;
                const int readAdditional = (2 - count % 2) % 2;
                for (int i = 0; i < count; ++i) {
                    *d = *p;
                    ++p;
                    ++d;
                }
                for (int i = 0; i < readAdditional; ++i) {
                    ++p;
                }
            }
            }
        } else {
            const int count = *p;
            ++p;
            const unsigned char color = *p;
            ++p;
            for (int i = 0; i < count; ++i) {
                *d = color;
                ++d;
            }
        }
    }
    bmpData.reset(reinterpret_cast<unsigned int *>(newBmp));
    return;
}

}

boost::intrusive_ptr<CImage> CImageLoaderBMP::loadImage(io::IReadFile *file) const
{
    SBMPHeader header;
    file->read(&header, sizeof(header));

    if (header.Id != BMP_ID) {
        return 0;
    }
    if (header.Compression > COMPRESSION_BIT_FIELDS) {
        os::Printer::log("Compression mode not supported.", ELOGL_3);
        return 0;
    }

    // adjust the size of the bitmap data to a dword boundary
    header.BitmapDataSize += (4 - header.BitmapDataSize % 4) % 4;

    const long position = file->getPos();
    const int paletteSize = (header.BitmapDataOffset - position) / 4;
    core::SScopedEnableProcessBufferHeapExcess heapExcess(true);
    core::SScopedProcessArray<unsigned int> paletteData;
    if (paletteSize) {
        paletteData.reset(paletteSize);
        file->read(paletteData.get(), paletteSize * sizeof(unsigned int));
    }

    if (!header.BitmapDataSize) {
        // some tools simply do not set it
        header.BitmapDataSize = file->getSize() - header.BitmapDataOffset;
    }
    file->seek(header.BitmapDataOffset, false);

    float t = header.Width * (header.BPP / 8.0f);
    int widthInBytes = static_cast<int>(t);
    t -= widthInBytes;
    if (t != 0.0f) {
        ++widthInBytes;
    }
    const int lineData = widthInBytes + (4 - widthInBytes % 4) % 4;
    const int pitch = lineData - widthInBytes;

    boost::scoped_array<unsigned int> bmpData(new unsigned int[(header.BitmapDataSize + 3) / 4]);
    file->read(bmpData.get(), header.BitmapDataSize);

    switch (header.Compression) {
    case COMPRESSION_RLE8:
        decompress8BitRLE(bmpData, header.BitmapDataSize, header.Width, header.Height, pitch);
        break;
    case COMPRESSION_RLE4:
        decompress4BitRLE(bmpData, header.BitmapDataSize, header.Width, header.Height, pitch);
        break;
    }

    boost::intrusive_ptr<CImage> image;
    switch (header.BPP) {
    case 1:
    case 4:
    case 8:
        image = new CImage(FORMAT_R5G5B5A1, core::dimension2di(header.Width, header.Height));
        if (image) {
            core::SScopedProcessArray<unsigned short> palette(paletteSize);
            if (header.BPP == 1) {
                palette[0] = pixel_format::detail::PFDTable[FORMAT_R5G5B5A1].Masks[3];
                palette[1] = 0xffff;
            } else {
                const unsigned int alphaMask = pixel_format::detail::PFDTable[FORMAT_A8R8G8B8].Masks[3];
                for (int i = 0; i < paletteSize; ++i) {
                    paletteData[i] |= alphaMask;
                }
                pixel_format::convert(FORMAT_A8R8G8B8, paletteData.get(), paletteSize * sizeof(unsigned int), FORMAT_R5G5B5A1, palette.get(), paletteSize * 2, paletteSize, 1, false);
            }
            pixel_format::unpackPalettized(bmpData.get(), header.BPP, FORMAT_R5G5B5A1, palette.get(), image->m_unk_8, header.Width, header.Height, true);
        }
        break;

    case 16: {
        E_PIXEL_FORMAT format = FORMAT_A1R5G5B5;
        E_PIXEL_FORMAT imageFormat = FORMAT_R5G5B5A1;
        unsigned int alphaMask = 0x8000;
        bool setAlpha = true;
        if (header.Compression == COMPRESSION_BIT_FIELDS) {
            const unsigned int redMask = paletteData[0];
            const unsigned int greenMask = paletteData[1];
            const unsigned int blueMask = paletteData[2];
            alphaMask = static_cast<unsigned short>(~(redMask | greenMask | blueMask));
            if (paletteSize > 3) {
                setAlpha = paletteData[3] != alphaMask;
            }
            format = pixel_format::getFormat(redMask, greenMask, blueMask, alphaMask);
            if (format == FORMAT_UNKNOWN) {
                os::Printer::log("BMP format not supported", ELOGL_3);
                break;
            }
            if (format == FORMAT_A1R5G5B5) {
                imageFormat = FORMAT_R5G5B5A1;
            } else if (format == FORMAT_R5G6B5) {
                imageFormat = FORMAT_B5G6R5;
            } else {
                imageFormat = format;
            }
        }
        if (setAlpha && alphaMask) {
            unsigned char *row = reinterpret_cast<unsigned char *>(bmpData.get());
            unsigned char *end = row + lineData * header.Height;
            for (; row != end; row += lineData) {
                unsigned short *pixel = reinterpret_cast<unsigned short *>(row);
                for (int x = header.Width; x; --x) {
                    *pixel++ |= alphaMask;
                }
            }
        }
        image = new CImage(imageFormat, core::dimension2di(header.Width, header.Height));
        if (image) {
            pixel_format::convert(format, bmpData.get(), lineData, image->m_unk_20, image->m_unk_8, image->m_unk_18, header.Width, header.Height, true);
        }
        break;
    }

    case 24:
        image = new CImage(FORMAT_R8G8B8, core::dimension2di(header.Width, header.Height));
        if (image) {
            pixel_format::convert(FORMAT_B8G8R8, bmpData.get(), lineData, image->m_unk_20, image->m_unk_8, image->m_unk_18, header.Width, header.Height, true);
        }
        break;

    case 32: {
        E_PIXEL_FORMAT format = FORMAT_A8R8G8B8;
        if (header.Compression == COMPRESSION_BIT_FIELDS) {
            const unsigned int redMask = paletteData[0];
            const unsigned int greenMask = paletteData[1];
            const unsigned int blueMask = paletteData[2];
            const unsigned int alphaMask = ~(redMask | greenMask | blueMask);
            bool setAlpha = false;
            if (paletteSize > 3) {
                setAlpha = paletteData[3] != alphaMask;
            }
            format = pixel_format::getFormat(redMask, greenMask, blueMask, alphaMask);
            if (format == FORMAT_UNKNOWN) {
                os::Printer::log("BMP format not supported", ELOGL_3);
                return 0;
            }
            if (setAlpha && alphaMask) {
                unsigned char *row = reinterpret_cast<unsigned char *>(bmpData.get());
                unsigned char *end = row + lineData * header.Height;
                for (; row != end; row += lineData) {
                    unsigned int *pixel = reinterpret_cast<unsigned int *>(row);
                    for (int x = header.Width; x; --x) {
                        *pixel++ |= alphaMask;
                    }
                }
            }
        }
        image = new CImage(format, core::dimension2di(header.Width, header.Height));
        if (image) {
            pixel_format::convert(format, bmpData.get(), lineData, image->m_unk_20, image->m_unk_8, image->m_unk_18, header.Width, header.Height, true);
        }
        break;
    }

    default:
        break;
    }
    return image;
}

CImageLoaderBMP *createImageLoaderBMP()
{
    return new CImageLoaderBMP;
}

bool CImageLoaderBMP::isALoadableFileExtension(const char *fileName) const
{
    return strstr(fileName, ".bmp") != 0 || strstr(fileName, ".BMP") != 0;
}

bool CImageLoaderBMP::isALoadableFileFormat(io::IReadFile *file) const
{
    unsigned short id;
    file->read(&id, sizeof(id));
    return id == BMP_ID;
}

namespace pixel_format {

bool unpackPalettized(const void *data, unsigned char bitsPerIndex, E_PIXEL_FORMAT format, const void *palette, void *target, unsigned int width, unsigned int height, bool flip)
{
    return unpackPalettized(data, (width * bitsPerIndex + 7) / 8, bitsPerIndex, format, palette, target, computePitch(format, width), width, height, flip);
}

}

}
}
