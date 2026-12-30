#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/IReferenceCounted.h"

namespace glitch { namespace video {
// size about 0x8 (never allocated alone)
struct IImageLoader : glitch::IReferenceCounted {
    struct IDataInfo;
    struct ITextureDataLoading;
    // size about 0xC (never allocated alone)
    struct IDataInfo {
        virtual ~IDataInfo(); // slot +0x00 0x3c6072
        virtual int getFileDataSize() const = 0; // slot +0x08
        virtual int getFilePitch(unsigned char) const = 0; // slot +0x0C
        virtual bool isLittleEndian() const = 0; // slot +0x10
        virtual bool needsFlip() const = 0; // slot +0x14

        int m_unk_4; // +0x4
        int m_unk_8; // +0x8
    };
    // size about 0x24 (never allocated alone)
    struct ITextureDataLoading {
        bool read(void *, unsigned int); // 0x3c6080
        static bool load(glitch::io::IReadFile *, const glitch::video::IImageLoader::IDataInfo &, const glitch::video::STextureDesc &, glitch::video::SLoadInfo &); // 0x3c644e
        HEADER_INLINE int getFilePitch(unsigned char) const; // 0x3c6c68
        HEADER_INLINE int getSourceStep(unsigned char) const; // 0x3c6cd6

        char pad_0[4]; // +0x0
        int m_unk_4; // +0x4
        int m_unk_8; // +0x8
        int m_unk_C; // +0xC
        int m_unk_10; // +0x10
        char pad_14[8]; // +0x14
        int m_unk_1C; // +0x1C
        bool m_unk_20; // +0x20
        char pad_21[1]; // +0x21
        bool m_unk_22; // +0x22
        char pad_23[1]; // +0x23
    };
    HEADER_INLINE virtual ~IImageLoader() HEADER_EMPTY_BODY // slot +0x00 0x36ade0
    virtual bool isALoadableFileExtension(const char *) const = 0; // slot +0x0C
    virtual bool isALoadableFileFormat(glitch::io::IReadFile *) const = 0; // slot +0x10
    virtual boost::intrusive_ptr<glitch::video::CImage> loadImage(glitch::io::IReadFile *) const = 0; // slot +0x14
    HEADER_INLINE virtual bool hasTextureLoadInterface(); // slot +0x18 0x36adb2
    HEADER_INLINE virtual bool loadTextureHeader(glitch::io::IReadFile *, glitch::video::STextureDesc &) const; // slot +0x1C 0x36adba
    HEADER_INLINE virtual bool loadTextureData(glitch::io::IReadFile *, const boost::intrusive_ptr<glitch::video::ITexture> &, const glitch::video::STextureDesc &) const; // slot +0x20 0x36adc2

    static bool loadData(glitch::io::IReadFile *, const glitch::video::IImageLoader::IDataInfo &, const glitch::video::STextureDesc &, const boost::intrusive_ptr<glitch::video::ITexture> &); // 0x3c675a
};
}}
SIZE_IS(glitch::video::IImageLoader, 0x8); // estimated
SIZE_IS(glitch::video::IImageLoader::IDataInfo, 0xC); // estimated
AT(glitch::video::IImageLoader::IDataInfo, m_unk_4, 0x4);
AT(glitch::video::IImageLoader::IDataInfo, m_unk_8, 0x8);
SIZE_IS(glitch::video::IImageLoader::ITextureDataLoading, 0x24); // estimated
AT(glitch::video::IImageLoader::ITextureDataLoading, m_unk_4, 0x4);
AT(glitch::video::IImageLoader::ITextureDataLoading, m_unk_10, 0x10);
AT(glitch::video::IImageLoader::ITextureDataLoading, m_unk_22, 0x22);
