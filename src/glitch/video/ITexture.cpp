// Dungeon Hunter 2 reconstruction: github.com/AdamCelermajer/DH_sc
#include "glitch/video/ITexture.h"
#include "glitch/video/STextureDesc.h"
#include "glitch/ps/PSHalf.h"
#include "functions.h"
#include "globals.h"
#include <algorithm>
#include <cstring>

namespace glitch { namespace video {

static inline unsigned int log2(unsigned int value)
{
    unsigned int result = 0xffffffff;
    while (value) {
        ++result;
        value >>= 1;
    }
    return result;
}

static inline unsigned int mipLog2(unsigned int value)
{
    unsigned int r = -1;
    while (value) {
        value >>= 1;
        ++r;
    }
    return r;
}
static inline unsigned char mipCount(const STextureDesc &desc)
{
    if (!desc.m_unk_1C)
        return 1;
    unsigned int a = mipLog2(desc.m_unk_18);
    unsigned int c = mipLog2(desc.m_unk_10);
    unsigned int b = mipLog2(desc.m_unk_14);
    return std::max(a, std::max(b, c)) + 1;
}
ITexture::ITexture(const char *name, IVideoDriver *driver, const STextureDesc &desc)
    : IReferenceCounted(0), m_unk_8(name), m_unk_C(desc.m_unk_10, desc.m_unk_14), m_unk_14(desc.m_unk_0 == ETT_3_D ? desc.m_unk_18 : 1), m_unk_18(0), m_unk_1C(0),
      m_videoDriver(driver), m_unk_24(0), m_unk_28(0xffff),
      m_unk_2A(mipCount(desc)),
      m_unk_2B(desc.m_unk_1D ? 4 : 0), m_unk_2C(0x1ffd), m_unk_2E(0), m_unk_2F(0), m_unk_30(4.0f), m_unk_34(0.0f), m_unk_38(0.0f)
{
    m_unk_24 = (m_unk_24 & ~3u) | (desc.m_unk_0 & 3);
    m_unk_24 = (m_unk_24 & ~0xcu) | ((desc.m_unk_8 & 3) << 2);
    m_unk_24 = (m_unk_24 & ~0xc00u) | ((desc.m_unk_C & 3) << 10);
    m_unk_24 = (m_unk_24 & ~0x3f0u) | ((desc.m_unk_4 & 0x3f) << 4);
    m_unk_24 = (m_unk_24 & ~0x3f000u) | ((desc.m_unk_1C ? 3 : 1) << 12) | 0x8000;
    m_unk_24 &= ~0x0ffc0000u;
    if (m_unk_24 & 0x70000000u)
        m_unk_24 &= 0x8003ffffu;
    m_unk_3C = m_unk_2A - 1;

    int *offsets = new int[m_unk_2A + 1 + ((getFaceCount() * m_unk_2A + 31) >> 5)];
    int *oldOffsets = m_unk_1C;
    m_unk_1C = offsets;
    delete[] oldOffsets;

    int offset = 0;
    const unsigned char mipmapCount = m_unk_2A;
    for (int level = 0; level != mipmapCount; ++level) {
        m_unk_1C[level] = offset;
        offset += pixel_format::computeMipmapSizeInBytes(desc.m_unk_4, desc.m_unk_10, desc.m_unk_14, desc.m_unk_18, level, desc.m_unk_8 == ETL_LINEAR_UNIFORM_PITCH);
    }
    m_unk_1C[m_unk_2A] = offset;
    setDataDirty(true);
}

void ITexture::setDataDirty(bool force) const
{
    if (m_unk_2B & 2) {
        setDataDirty(0, force);
        return;
    }
    if (m_unk_18 || force) {
        m_unk_2C |= 1;
        int *word = getDirtyBits();
        int *end = word + ((getFaceCount() * m_unk_2A + 31) >> 5);
        for (; word != end; ++word)
            *word = -1;
    }
}

void ITexture::setDataDirty(unsigned char level, bool force) const
{
    if (m_unk_18 || force) {
        m_unk_2C |= 1;
        const unsigned char faceCount = getFaceCount();
        unsigned int bit = level;
        for (int face = 0; face < faceCount; ++face) {
            getDirtyBits()[bit >> 5] |= 1 << (bit & 31);
            bit += m_unk_2A;
        }
    }
}

int ITexture::map(E_BUFFER_MAP_ACCESS access, E_TEXTURE_CUBE_MAP_FACE face, unsigned char level)
{
    if (m_unk_2E) {
        if ((m_unk_2F & 7) != face || (m_unk_2F >> 3) != level)
            return 0;
        m_unk_2E = ((m_unk_2E & 0x1f) + 1) | (m_unk_2E & 0xe0);
        if (m_unk_2B & 0x20)
            return getMappedPtr();
        return reinterpret_cast<int>(static_cast<char *>(m_unk_18) + getDataOffset(face, level));
    } else {
        if ((m_unk_2B & 8) && (access <= EBMA_3 || !m_unk_18))
            return reinterpret_cast<int>(mapImpl((access & 1) | 2, face, level));

        if (!m_unk_18)
            setData(new char[getSizeInBytes()], true, (m_unk_2B >> 1) & 1);
        if (!m_unk_18)
            return 0;

        m_unk_2E = (access << 5) | 1;
        m_unk_2F = face | (level << 3);
        if (face == 0 && level == 0)
            m_unk_2B |= 0x40;
        if (m_unk_18) {
            m_unk_2C |= 1;
            const unsigned int bit = level + face * m_unk_2A;
            getDirtyBits()[bit >> 5] |= 1 << (bit & 31);
        }
    }

    return reinterpret_cast<int>(static_cast<char *>(m_unk_18) + getDataOffset(face, level));
}

ITexture::~ITexture()
{
    setData(0, true, false);
    delete[] m_unk_1C;
}

void ITexture::setData(void *data, bool owned, bool singleLevel)
{
    bool changed;
    if (data != m_unk_18) {
        if (m_unk_18 && (m_unk_2B & 1))
            delete[] static_cast<char *>(m_unk_18);
        m_unk_18 = data;
        changed = true;
    } else {
        changed = false;
    }

    if (!m_unk_18) {
        m_unk_2B |= 1;
        if (m_unk_2B & 8)
            m_unk_2C &= ~1;
        m_unk_2C &= ~2;
        if (m_unk_2A > 1 && singleLevel)
            m_unk_2B |= 2;
        else
            m_unk_2B &= ~2;
        return;
    }

    if (owned)
        m_unk_2B |= 1;
    else
        m_unk_2B &= ~1;

    if (m_unk_2A > 1 && singleLevel) {
        if (!(m_unk_2B & 2))
            memset(&m_unk_1C[m_unk_2A + 1], 0, ((m_unk_2A + 31) >> 5) * sizeof(int));
        m_unk_2B |= 2;
    } else {
        m_unk_2B &= ~2;
    }

    if (changed)
        setDataDirty(false);
}

void ITexture::unmap() const
{
    const unsigned char count = m_unk_2E & 0x1f;
    if (count > 1) {
        m_unk_2E = (count - 1) | (m_unk_2E & 0xe0);
        return;
    }
    if (m_unk_2B & 0x20)
        unmapImpl();
    m_unk_2F = 0;
    m_unk_2E = 0;
    m_unk_2B &= ~0x40;
}

void ITexture::bind(bool force)
{
    if (!(m_unk_2B & 8) || (m_unk_2C & 1))
        bindImpl(force);
}

}}
