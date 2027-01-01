// Dungeon Hunter 2 reconstruction: github.com/AdamCelermajer/DH_sc
#include "glitch/video/CImageLoaderPVR.h"
#include "glitch/io/IReadFile.h"
#include "glitch/os/Printer.h"
#include "glitch/video/CImage.h"
#include "glitch/video/CTextureManager.h"
#include "glitch/video/ITexture.h"
#include "glitch/video/IVideoDriver.h"
#include "glitch/video/STextureDesc.h"
#include "glitch/video/pixel_format/detail.h"
#include "glitch/ps/PSHalf.h"
#include "functions.h"
#include "globals.h"
#include <algorithm>
#include <cstring>
#include <memory>

namespace glitch { namespace video {

namespace {

// the header of a PVR file (version 2)
struct SPVRHeader {
    unsigned int headerSize;
    unsigned int height;
    unsigned int width;
    unsigned int mipmapCount; // without the largest level
    unsigned int flags;
    unsigned int dataSize; // of one surface
    unsigned int bitsPerPixel;
    unsigned int redMask;
    unsigned int greenMask;
    unsigned int blueMask;
    unsigned int alphaMask;
    char magic[4];
    unsigned int surfaceCount;
};

enum {
    PVR_PIXEL_FORMAT = 0xff,
    PVR_MIPMAPS = 0x100,
    PVR_TWIDDLED = 0x200,
    PVR_CUBE_MAP = 0x1000,
    PVR_VOLUME = 0x4000,
    PVR_ALPHA = 0x8000
};

inline unsigned int log2(unsigned int value)
{
    unsigned int result = 0xffffffff;
    while (value) {
        ++result;
        value >>= 1;
    }
    return result;
}

inline unsigned int getSkippedLevelCount(const CTextureManager *manager, const char *fileName)
{
    return manager->m_unk_78 ? manager->m_unk_78(fileName) : 0;
}

bool readPVRHeader(io::IReadFile *file, SPVRHeader &header, bool &isBTEX)
{
    file->seek(0);
    isBTEX = false;

    unsigned int start[2] = {0, 0};
    file->read(start, sizeof(start));
    int size;
    if (memcmp(start, "BTEXpvr", 8) == 0) {
        size = file->read(&header, sizeof(header));
        isBTEX = true;
    } else {
        header.headerSize = start[0];
        header.height = start[1];
        size = file->read(&header.width, sizeof(header) - sizeof(start)) + sizeof(start);
    }

    if (size != sizeof(header) || memcmp(header.magic, "PVR!", 4) != 0 || header.headerSize != sizeof(header))
        return false;
    if ((header.flags & PVR_MIPMAPS) && header.mipmapCount == 0)
        return false;
    if ((header.flags & PVR_CUBE_MAP) && header.surfaceCount != 6)
        return false;
    if (header.flags & PVR_MIPMAPS) {
        const unsigned int depth = (header.flags & PVR_VOLUME) ? header.surfaceCount : 1;
        if (std::max(log2(depth), std::max(log2(header.height), log2(header.width))) != header.mipmapCount) {
            os::Printer::logf(ELOGL_3, "loading %s: incomplete mipmap chain not supported", file->getFileName());
            return false;
        }
    }
    return true;
}

}

CImageLoaderPVR::CImageLoaderPVR(IVideoDriver *driver) : m_videoDriver(driver)
{
}

CImageLoaderPVR::CDataInfo::~CDataInfo()
{
}

bool CImageLoaderPVR::CDataInfo::needsFlip() const
{
    return false;
}

bool CImageLoaderPVR::CDataInfo::isLittleEndian() const
{
    return true;
}

int CImageLoaderPVR::CDataInfo::getFilePitch(unsigned char) const
{
    return 0;
}

int CImageLoaderPVR::CDataInfo::getFileDataSize() const
{
    return m_fileDataSize;
}

bool CImageLoaderPVR::hasTextureLoadInterface()
{
    return true;
}

bool CImageLoaderPVR::loadTextureData(io::IReadFile *file, const boost::intrusive_ptr<ITexture> &texture, const STextureDesc &desc) const
{
    SPVRHeader header;
    bool isBTEX;
    if (!readPVRHeader(file, header, isBTEX))
        return false;

    // skip the levels that are larger than the texture
    while (header.width > desc.m_unk_10) {
        int width = header.width;
        int height = header.height;
        const unsigned int format = header.flags & PVR_PIXEL_FORMAT;
        if (format == 24) {
            const int minWidth = 16;
            const int minHeight = 8;
            width = std::max(width, minWidth);
            height = std::max(width, minHeight);
        } else if (format == 25) {
            const int minWidth = 8;
            const int minHeight = 8;
            width = std::max(width, minWidth);
            height = std::max(width, minHeight);
        }
        file->seek((height * width * header.bitsPerPixel + 7) >> 3, true);
        header.width >>= 1;
        header.height >>= 1;
    }

    const CDataInfo info(&header, desc, file->getSize() - (isBTEX ? 8 : 0) - sizeof(SPVRHeader));
    return loadData(file, info, desc, texture);
}

CImageLoaderPVR *createImageLoaderPVR(IVideoDriver *driver)
{
    return new CImageLoaderPVR(driver);
}

CImageLoaderPVR::~CImageLoaderPVR()
{
}

boost::intrusive_ptr<CImage> CImageLoaderPVR::loadImage(io::IReadFile *file) const
{
    SPVRHeader header;
    bool isBTEX;
    if (!readPVRHeader(file, header, isBTEX))
        return boost::intrusive_ptr<CImage>();

    std::auto_ptr<char> data(new char[header.dataSize]);
    if (static_cast<unsigned int>(file->read(data.get(), header.dataSize)) != header.dataSize) {
        os::Printer::log("corrupt PVR file", file->getFileName(), ELOGL_3);
        return boost::intrusive_ptr<CImage>();
    }

    E_PIXEL_FORMAT format;
    switch (header.flags & PVR_PIXEL_FORMAT) {
    case 16:
        format = EPF_R4_G4_B4_A4;
        break;
    case 1:
        format = EPF_A1_R5_G5_B5;
        break;
    case 17:
        format = EPF_R5_G5_B5_A1;
        break;
    case 18:
        format = EPF_R8_G8_B8_A8;
        break;
    case 19:
        format = EPF_R5_G6_B5;
        break;
    case 21:
        format = EPF_R8_G8_B8;
        break;
    case 22:
        format = EPF_L8;
        break;
    case 23:
        format = EPF_L8_A8;
        break;
    case 24:
        format = (header.flags & PVR_ALPHA) ? EPF_COMPRESSED_RGBA_PVRTC_2_BPP : EPF_COMPRESSED_RGB_PVRTC_2_BPP;
        break;
    case 25:
        format = (header.flags & PVR_ALPHA) ? EPF_COMPRESSED_RGBA_PVRTC_4_BPP : EPF_COMPRESSED_RGB_PVRTC_4_BPP;
        break;
    default:
        os::Printer::log("PVR loader", "unsupported format", ELOGL_3);
        return boost::intrusive_ptr<CImage>();
    }

    const core::dimension2di size(header.width, header.height);
    boost::intrusive_ptr<CImage> image(new CImage(format, size, data.get(), header.dataSize, header.mipmapCount, true, true));
    data.release();
    return image;
}

bool CImageLoaderPVR::isALoadableFileExtension(const char *text) const
{
    return strstr(text, ".pvr") || strstr(text, ".btex");
}

bool CImageLoaderPVR::loadTextureHeader(io::IReadFile *file, STextureDesc &desc) const
{
    SPVRHeader header;
    bool isBTEX;
    if (!readPVRHeader(file, header, isBTEX))
        return false;
    const bool btex = isBTEX;

    IVideoDriver *driver = m_videoDriver;
    if (header.flags & PVR_CUBE_MAP)
        desc.m_unk_0 = ETT_CUBE_MAP;
    else
        if (header.flags & PVR_VOLUME)
            desc.m_unk_0 = 1;
        else
            desc.m_unk_0 = 0;
    desc.m_unk_8 = ETL_LINEAR;
    desc.m_unk_10 = header.width;
    desc.m_unk_14 = header.height;
    desc.m_unk_18 = desc.m_unk_0 == ETT_3_D ? header.surfaceCount : 1;
    desc.m_unk_1C = (header.flags & PVR_MIPMAPS) != 0;

    const unsigned int dataSize = file->getSize() - (btex ? 8 : 0) - sizeof(SPVRHeader);
    const unsigned int expectedSize = header.dataSize * (desc.m_unk_0 == ETT_CUBE_MAP ? 6 : 1);
    if (dataSize != expectedSize) {
        os::Printer::logf(ELOGL_3, "loading %s: file size mismatches header info", file->getFileName());
        return false;
    }

    switch (header.flags & PVR_PIXEL_FORMAT) {
    case 0:
        desc.m_unk_4 = EPF_A4_R4_G4_B4;
        break;
    case 1:
        desc.m_unk_4 = EPF_A1_R5_G5_B5;
        break;
    case 2:
    case 19:
        desc.m_unk_4 = EPF_R5_G6_B5;
        break;
    case 4:
    case 21:
        desc.m_unk_4 = EPF_R8_G8_B8;
        break;
    case 5:
    case 26:
        desc.m_unk_4 = EPF_B8_G8_R8_A8;
        break;
    case 7:
    case 22:
        desc.m_unk_4 = EPF_L8;
        break;
    case 8:
    case 23:
        desc.m_unk_4 = EPF_L8_A8;
        break;
    case 12:
    case 24:
        desc.m_unk_4 = (header.flags & PVR_ALPHA) ? EPF_COMPRESSED_RGBA_PVRTC_2_BPP : EPF_COMPRESSED_RGB_PVRTC_2_BPP;
        break;
    case 13:
    case 25:
        desc.m_unk_4 = (header.flags & PVR_ALPHA) ? EPF_COMPRESSED_RGBA_PVRTC_4_BPP : EPF_COMPRESSED_RGB_PVRTC_4_BPP;
        break;
    case 16:
        desc.m_unk_4 = EPF_R4_G4_B4_A4;
        break;
    case 17:
        desc.m_unk_4 = EPF_R5_G5_B5_A1;
        break;
    case 18:
        desc.m_unk_4 = EPF_R8_G8_B8_A8;
        break;
    case 32:
        desc.m_unk_4 = (header.flags & PVR_ALPHA) ? EPF_COMPRESSED_RGBA_S3_TC_DXT1 : EPF_COMPRESSED_RGB_S3_TC_DXT1;
        break;
    case 33:
    case 34:
        desc.m_unk_4 = EPF_COMPRESSED_RGBA_S3_TC_DXT3;
        break;
    case 35:
    case 36:
        desc.m_unk_4 = EPF_COMPRESSED_RGBA_S3_TC_DXT5;
        break;
    case 42:
        desc.m_unk_4 = EPF_A2_B10_G10_R10;
        break;
    case 57:
        desc.m_unk_4 = EPF_A8;
        break;
    case 59:
        desc.m_unk_4 = EPF_L16;
        break;
    case 80:
        desc.m_unk_4 = EPF_RGBA32_F;
        break;
    case 83:
        desc.m_unk_4 = EPF_RGB32_F;
        break;
    case 86:
        desc.m_unk_4 = EPF_RGBA16_F;
        break;
    default:
        os::Printer::logf(ELOGL_3, "loading %s: pixel format %0x02u not supported", file->getFileName(), header.flags & PVR_PIXEL_FORMAT);
        return false;
    }

    const bool twiddleError = (header.flags & PVR_TWIDDLED) != 0 && !(pixel_format::detail::PFDTable[desc.m_unk_4].Flags & 8);
    if (twiddleError) {
        os::Printer::logf(ELOGL_3, "loading %s: twiddled format not supported", file->getFileName());
        return false;
    }

    // the texture manager may ask for a smaller texture
    unsigned int skippedLevels = std::min(getSkippedLevelCount(driver->m_textureManager, file->getFileName()), header.mipmapCount);
    while (skippedLevels--) {
        desc.m_unk_10 = static_cast<int>(desc.m_unk_10) / 2;
        desc.m_unk_14 = static_cast<int>(desc.m_unk_14) / 2;
    }
    return true;
}

bool CImageLoaderPVR::isALoadableFileFormat(io::IReadFile *file) const
{
    if (!file)
        return false;

    const long position = file->getPos();
    SPVRHeader header;
    const int size = file->read(&header, sizeof(header));
    file->seek(position);
    if (size == sizeof(header) && header.headerSize == sizeof(header) && memcmp(header.magic, "PVR!", 4) == 0)
        return true;
    return memcmp(&header, "BTEXpvr", 8) == 0;
}

}}
