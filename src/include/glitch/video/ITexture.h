#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/IReferenceCounted.h"
#include "glitch/core/dimension2d.h"

namespace glitch { namespace video {
// size about 0x40 (never allocated alone)
struct ITexture : glitch::IReferenceCounted {
    virtual ~ITexture(); // slot +0x00 0x3c6f9e
    virtual bool bindImpl(bool) = 0; // slot +0x0C
    virtual void unbindImpl() = 0; // slot +0x10
    virtual void *mapImpl(unsigned char, glitch::video::E_TEXTURE_CUBE_MAP_FACE, unsigned char) = 0; // slot +0x14
    virtual void unmapImpl() const = 0; // slot +0x18
    virtual int getMappedPtr() const = 0; // slot +0x1C
    virtual void generateMipmapsImpl() = 0; // slot +0x20

    ITexture(const char *, glitch::video::IVideoDriver *, const glitch::video::STextureDesc &); // 0x3c7002
    // inlined everywhere in the original; a filter with mipmaps (2 and up) needs a texture that has some
    FORCE_INLINE void setMinFilter(int filter)
    {
        if (filter != ((m_unk_24 >> 12) & 7) && (m_unk_2A > 1 || filter <= 1)) {
            m_unk_24 = (m_unk_24 & ~0x7000u) | ((filter & 7) << 12);
            m_unk_2C |= 4;
        }
    }
    FORCE_INLINE void setMagFilter(int filter)
    {
        if (filter != ((m_unk_24 >> 15) & 7)) {
            m_unk_24 = (m_unk_24 & ~0x38000u) | ((filter & 7) << 15);
            m_unk_2C |= 8;
        }
    }
    HEADER_INLINE void setWrap(glitch::video::E_TEXTURE_CLAMP); // 0x35f172
    FORCE_INLINE unsigned char getFaceCount() const { return (m_unk_24 & 3) == ETT_CUBE_MAP ? 6 : 1; }
    HEADER_INLINE int getSizeInBytes() const; // 0x389d72
    HEADER_INLINE int getPitch(unsigned char) const; // 0x389e66
    void bind(bool); // 0x3c6e36
    // one bit for every mipmap of every face, stored behind the offsets
    FORCE_INLINE int *getDirtyBits() const { return &m_unk_1C[m_unk_2A + 1]; }
    FORCE_INLINE int getDataOffset(int face, unsigned char level) const
    {
        if (m_unk_2B & 2)
            return face * (m_unk_1C[1] - m_unk_1C[0]);
        return face * ((m_unk_1C[m_unk_2A] + 127) & ~127) + m_unk_1C[level];
    }
    FORCE_INLINE void unbind()
    {
        if (m_unk_2B & 8)
            unbindImpl();
    }
    FORCE_INLINE glitch::core::dimension2di getSize() const { return m_unk_C; }
    void unmap() const; // 0x3c6e60
    void setData(void *, bool, bool); // 0x3c6ea2
    int map(glitch::video::E_BUFFER_MAP_ACCESS, glitch::video::E_TEXTURE_CUBE_MAP_FACE, unsigned char); // 0x3c72a6
    __attribute__((__noinline__)) void setDataDirty(unsigned char, bool) const; // 0x3c74fa
    HEADER_INLINE void setDataDirty(bool) const; // 0x3c7580

    glitch::core::stringc m_unk_8; // +0x8
    glitch::core::dimension2di m_unk_C; // +0xC
    unsigned int m_unk_14; // +0x14
    void *m_unk_18; // +0x18
    int *m_unk_1C; // +0x1C
    glitch::video::IVideoDriver *m_videoDriver; // +0x20
    unsigned int m_unk_24; // +0x24
    unsigned short m_unk_28; // +0x28
    unsigned char m_unk_2A; // +0x2A
    mutable unsigned char m_unk_2B; // +0x2B
    mutable unsigned short m_unk_2C; // +0x2C
    mutable unsigned char m_unk_2E; // +0x2E
    mutable unsigned char m_unk_2F; // +0x2F
    float m_unk_30; // +0x30
    float m_unk_34; // +0x34
    float m_unk_38; // +0x38
    float m_unk_3C; // +0x3C
};
}}
SIZE_IS(glitch::video::ITexture, 0x40); // estimated
AT(glitch::video::ITexture, m_unk_8, 0x8);
AT(glitch::video::ITexture, m_unk_2A, 0x2A);
AT(glitch::video::ITexture, m_unk_3C, 0x3C);
