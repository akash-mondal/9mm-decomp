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

        const void *m_unk_4; // +0x4, the header of the file
        const glitch::video::STextureDesc *m_unk_8; // +0x8
    };
    // size about 0x24 (never allocated alone)
    struct ITextureDataLoading {
        ITextureDataLoading() : m_unk_4(0), m_unk_8(0), m_unk_C(0), m_unk_10(0), m_unk_14(0), m_unk_18(0), m_unk_1C(0), m_unk_20(false), m_unk_21(1), m_unk_22(false) {}
        virtual ~ITextureDataLoading() {} // slot +0x00
        virtual bool preprocess() = 0; // slot +0x08
        virtual bool process(glitch::video::E_TEXTURE_CUBE_MAP_FACE, unsigned char) = 0; // slot +0x0C

        bool read(void *, unsigned int); // 0x3c6080
        bool load(glitch::io::IReadFile *, const glitch::video::IImageLoader::IDataInfo &, const glitch::video::STextureDesc &, glitch::video::SLoadInfo &); // 0x3c644e
        HEADER_INLINE int getFilePitch(unsigned char) const; // 0x3c6c68
        HEADER_INLINE int getSourceStep(unsigned char) const; // 0x3c6cd6

        glitch::io::IReadFile *m_unk_4; // +0x4
        const glitch::video::IImageLoader::IDataInfo *m_unk_8; // +0x8
        const glitch::video::STextureDesc *m_unk_C; // +0xC
        glitch::video::SLoadInfo *m_unk_10; // +0x10
        char *m_unk_14; // +0x14, where the level is read from
        char *m_unk_18; // +0x18, where the level is written to
        int m_unk_1C; // +0x1C, bytes per row of the source
        bool m_unk_20; // +0x20, failed
        unsigned char m_unk_21; // +0x21, levels in the file
        mutable bool m_unk_22; // +0x22, the pitch was computed
        char pad_23[1]; // +0x23
    };
    HEADER_IMPLICIT(HEADER_INLINE virtual ~IImageLoader();) // slot +0x00 0x36ade0
    virtual bool isALoadableFileExtension(const char *) const = 0; // slot +0x0C
    virtual bool isALoadableFileFormat(glitch::io::IReadFile *) const = 0; // slot +0x10
    virtual boost::intrusive_ptr<glitch::video::CImage> loadImage(glitch::io::IReadFile *) const = 0; // slot +0x14
    HEADER_INLINE virtual bool hasTextureLoadInterface() HEADER_BODY({ return false; }) // slot +0x18 0x36adb2
    HEADER_INLINE virtual bool loadTextureHeader(glitch::io::IReadFile *, glitch::video::STextureDesc &) const HEADER_BODY({ return false; }) // slot +0x1C 0x36adba
    HEADER_INLINE virtual bool loadTextureData(glitch::io::IReadFile *, const boost::intrusive_ptr<glitch::video::ITexture> &, const glitch::video::STextureDesc &) const HEADER_BODY({ return false; }) // slot +0x20 0x36adc2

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
