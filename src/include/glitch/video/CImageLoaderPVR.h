#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/video/IImageLoader.h"

namespace glitch { namespace video {
// size 0xC
struct CImageLoaderPVR : glitch::video::IImageLoader {
    struct CDataInfo;
    // size about 0x10 (never allocated alone)
    struct CDataInfo : glitch::video::IImageLoader::IDataInfo {
        CDataInfo(const void *header, const glitch::video::STextureDesc &desc, int size) : m_fileDataSize(size)
        {
            m_unk_4 = header;
            m_unk_8 = &desc;
        }
        HEADER_INLINE virtual ~CDataInfo(); // slot +0x00 0x3a6f2e
        HEADER_INLINE virtual int getFileDataSize() const; // slot +0x08 0x3a6ee2
        HEADER_INLINE virtual int getFilePitch(unsigned char) const; // slot +0x0C 0x3a6eee
        HEADER_INLINE virtual bool isLittleEndian() const; // slot +0x10 0x3a6ef6
        HEADER_INLINE virtual bool needsFlip() const; // slot +0x14 0x3a6f00

        int m_fileDataSize; // +0xC
    };
    virtual ~CImageLoaderPVR(); // slot +0x00 0x3a6d6c
    virtual bool isALoadableFileExtension(const char *) const; // slot +0x0C 0x3a6b88
    virtual bool isALoadableFileFormat(glitch::io::IReadFile *) const; // slot +0x10 0x3a661a
    virtual boost::intrusive_ptr<glitch::video::CImage> loadImage(glitch::io::IReadFile *) const; // slot +0x14 0x3a6bca
    HEADER_INLINE virtual bool hasTextureLoadInterface(); // slot +0x18 0x3a6ed8
    virtual bool loadTextureHeader(glitch::io::IReadFile *, glitch::video::STextureDesc &) const; // slot +0x1C 0x3a68e0
    virtual bool loadTextureData(glitch::io::IReadFile *, const boost::intrusive_ptr<glitch::video::ITexture> &, const glitch::video::STextureDesc &) const; // slot +0x20 0x3a6daa

    explicit CImageLoaderPVR(glitch::video::IVideoDriver *driver);
    glitch::video::IVideoDriver *m_videoDriver; // +0x8
};
}}
SIZE_IS(glitch::video::CImageLoaderPVR, 0xC);
AT(glitch::video::CImageLoaderPVR, m_videoDriver, 0x8);
SIZE_IS(glitch::video::CImageLoaderPVR::CDataInfo, 0x10); // estimated
AT(glitch::video::CImageLoaderPVR::CDataInfo, m_fileDataSize, 0xC);
