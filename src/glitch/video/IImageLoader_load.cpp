// Dungeon Hunter 2 reconstruction: github.com/AdamCelermajer/DH_sc
#include "glitch/video/IImageLoader.h"
#include "glitch/io/IReadFile.h"
#include "glitch/os/Printer.h"
#include "glitch/video/ITexture.h"
#include "glitch/video/STextureDesc.h"
#include "glitch/video/anon/CPerFaceLoading.h"
#include "glitch/video/anon/CPerLevelRemapLoading.h"
#include "glitch/video/anon/CWholeLoading.h"
#include "glitch/video/anon/SLoadInfo.h"
#include "glitch/video/pixel_format/detail.h"
#include "functions.h"
#include <algorithm>

namespace glitch { namespace video {

IImageLoader::IDataInfo::~IDataInfo() {}

inline void SMapTextureWrite::reset(const boost::intrusive_ptr<ITexture> &texture, unsigned char level, E_TEXTURE_CUBE_MAP_FACE face, E_BUFFER_MAP_ACCESS access)
{
    if (m_unk_4)
        m_texture->unmap();
    m_texture = texture;
    if (texture)
        m_unk_4 = texture->map(access, face, level);
}

static inline int clampedIShift(int v, int s)
{
    return std::max(v >> s, 1);
}

static inline unsigned int clampedUShift(unsigned int v, int s)
{
    return std::max(v >> s, 1u);
}

int IImageLoader::ITextureDataLoading::getSourceStep(unsigned char level) const
{
    if (m_unk_22)
        return pixel_format::computeMipmapSizeInBytes(m_unk_C->m_unk_4, m_unk_C->m_unk_10, m_unk_C->m_unk_14, m_unk_C->m_unk_18, level, m_unk_C->m_unk_8 == 1);

    const int lvl = level;
    const ITexture *texture = m_unk_10->m_texture.get();
    const int height = clampedIShift(texture->m_unk_C.Height, lvl);
    const unsigned int depth = clampedUShift(texture->m_unk_14, lvl);
    return height * m_unk_1C * depth;
}

inline int IImageLoader::ITextureDataLoading::getFilePitch(unsigned char level) const
{
    int pitch = m_unk_8->getFilePitch(level);
    if (pitch == 0) {
        pitch = pixel_format::computePitch(m_unk_C->m_unk_4, std::max(static_cast<int>(m_unk_C->m_unk_10) >> level, 1));
        m_unk_22 = true;
    } else {
        m_unk_22 = false;
    }
    return pitch;
}

namespace {

inline E_PIXEL_FORMAT getFormat(const ITexture *texture)
{
    return static_cast<E_PIXEL_FORMAT>((texture->m_unk_24 >> 4) & 0x3f);
}

inline int log2(unsigned int value)
{
    int result = -1;
    while (value) {
        value >>= 1;
        ++result;
    }
    return result;
}

inline int log2(int value)
{
    int result = -1;
    while (value) {
        value >>= 1;
        ++result;
    }
    return result;
}

bool CPerFaceLoading::preprocess()
{
    if (m_unk_10->m_texture->m_unk_18)
        m_unk_10->m_texture->setDataDirty(false);

    const ITexture *texture = m_unk_10->m_texture.get();
    const char *const start = static_cast<const char *>(texture->m_unk_18);
    const int faces = texture->getFaceCount();
    for (int face = 0; face < faces; ++face) {
        const int *offsets = texture->m_unk_1C;
        if (texture->m_unk_2B & 2) {
            const int size = offsets[1] - offsets[0];
            if (!read(m_unk_14 + (static_cast<const char *>(texture->m_unk_18) + face * size - start), size))
                return false;
        } else {
            const int size = offsets[texture->m_unk_2A];
            if (!read(m_unk_14 + (static_cast<const char *>(texture->m_unk_18) + ((size + 127) & ~127) * face + offsets[0] - start), size))
                return false;
        }
    }
    return m_unk_10->m_unk_C;
}

bool CWholeLoading::preprocess()
{
    if (m_unk_10->m_texture->m_unk_18)
        m_unk_10->m_texture->setDataDirty(false);

    const int size = m_unk_10->m_unk_8 ? m_unk_8->getFileDataSize() : m_unk_10->m_texture->getSizeInBytes();
    return read(m_unk_14, size) && m_unk_10->m_unk_C;
}

}

bool IImageLoader::loadData(io::IReadFile *file, const IDataInfo &source, const STextureDesc &desc, const boost::intrusive_ptr<ITexture> &texture)
{
    SLoadInfo info;
    info.m_unk_D = !source.isLittleEndian()
        && !(pixel_format::detail::PFDTable[desc.m_unk_4].Flags & 8) && pixel_format::detail::PFDTable[desc.m_unk_4].ComponentType != 0;

    const int pitch = source.getFilePitch(0);
    const ITexture *raw = texture.get();
    const E_PIXEL_FORMAT format = getFormat(raw);
    bool perFace;
    if (pixel_format::detail::PFDTable[desc.m_unk_4].BitsPerPixel == pixel_format::detail::PFDTable[format].BitsPerPixel
        && (pitch == 0 || pitch == pixel_format::computePitch(format, raw->m_unk_C.Width))) {
        const int size = source.getFileDataSize();
        perFace = size != raw->getSizeInBytes();
        info.m_unk_C = desc.m_unk_4 != getFormat(raw);
    } else {
        info.m_unk_8.reset(new char[source.getFileDataSize()]);
        if (!info.m_unk_8) {
            os::Printer::logf(ELOGL_3, "loading %s: out of memory", file->getFileName());
            return false;
        }
        info.m_unk_C = true;
        perFace = false;
    }

    const bool superfluous = texture->m_unk_2A <= 1 && desc.m_unk_1C;
    info.reset(texture, 0, ETCMF_0, (info.m_unk_C && !info.m_unk_8) || info.m_unk_D ? EBMA_5 : EBMA_4);
    if (!info.m_unk_4) {
        os::Printer::logf(ELOGL_3, "loading %s: map failed", file->getFileName());
        return false;
    }

    if ((texture->m_unk_2B & 0x40) && !superfluous) {
        if (perFace) {
            CPerFaceLoading loading;
            return loading.load(file, source, desc, info);
        }
        CWholeLoading loading;
        return loading.load(file, source, desc, info);
    }

    if (superfluous)
        os::Printer::logf(ELOGL_2, "loading %s: superfluous texture data (texture file has mipmaps but texture requests none)", file->getFileName());
    CPerLevelRemapLoading loading;
    return loading.load(file, source, desc, info);
}

template<typename T>
static inline const T &atLeastOne(const T &value, int shift)
{
    return std::max(value >> shift, static_cast<T>(1));
}

bool IImageLoader::ITextureDataLoading::load(io::IReadFile *file, const IDataInfo &source, const STextureDesc &desc, SLoadInfo &info)
{
    m_unk_4 = file;
    m_unk_8 = &source;
    m_unk_C = &desc;
    m_unk_10 = &info;

    const ITexture *texture = info.m_texture.get();
    m_unk_18 = reinterpret_cast<char *>(info.m_unk_4);
    if (info.m_unk_8) {
        m_unk_14 = info.m_unk_8.get();
        m_unk_1C = getFilePitch(0);
    } else {
        m_unk_14 = m_unk_18;
        m_unk_1C = pixel_format::computePitch(getFormat(texture), texture->m_unk_C.Width);
    }

    if (desc.m_unk_1C) {
        if (texture->m_unk_2A > 1)
            m_unk_21 = texture->m_unk_2B & 2 ? 1 : texture->m_unk_2A;
        else
            m_unk_21 = std::max(std::max(log2(texture->m_unk_C.Width), log2(texture->m_unk_C.Height)), log2(texture->m_unk_14)) + 1;
    }

    if (preprocess()) {
        const unsigned char faces = texture->getFaceCount();
        const unsigned char textureLevels = texture->m_unk_2A;
        unsigned char levels = std::min(m_unk_21, textureLevels);
        for (E_TEXTURE_CUBE_MAP_FACE face = ETCMF_0; face < faces; face = static_cast<E_TEXTURE_CUBE_MAP_FACE>(face + 1)) {
            for (unsigned char level = 0; level != levels; ++level) {
                if (process(face, level) && m_unk_10->m_unk_C) {
                    const int &height = atLeastOne(texture->m_unk_C.Height, level);
                    bool flip;
                    const int width = atLeastOne(texture->m_unk_C.Width, level);
                    const int rows = height * atLeastOne(texture->m_unk_14, level);
                    flip = m_unk_8->needsFlip();
                    if (!pixel_format::convert(m_unk_C->m_unk_4, m_unk_14, m_unk_1C, getFormat(texture), m_unk_18, texture->getPitch(level), width, rows, flip)) {
                        m_unk_20 = true;
                        return false;
                    }
                }
                if (m_unk_20)
                    return false;
            }
        }
    }
    return !m_unk_20;
}

namespace {

bool CPerLevelRemapLoading::process(E_TEXTURE_CUBE_MAP_FACE face, unsigned char level)
{
    if (face <= 0 && level == 0)
        return true;

    ITexture *texture = m_unk_10->m_texture.get();
    m_unk_10->reset(boost::intrusive_ptr<ITexture>(m_unk_10->m_texture), level, face, static_cast<E_BUFFER_MAP_ACCESS>(texture->m_unk_2E >> 5));
    m_unk_18 = reinterpret_cast<char *>(m_unk_10->m_unk_4);
    if (!m_unk_18) {
        m_unk_20 = true;
        return false;
    }

    int skipped = 0;
    if (texture->m_unk_2A <= 1 && m_unk_C->m_unk_1C) {
        for (unsigned char i = 1; i < m_unk_21; ++i) {
            getFilePitch(i);
            skipped += getSourceStep(i);
        }
    }

    if (m_unk_10->m_unk_8) {
        if (skipped > 0) {
            m_unk_14 += skipped;
        } else {
            m_unk_1C = getFilePitch(level);
            m_unk_14 += getSourceStep(level);
        }
    } else {
        if ((skipped > 0 && !m_unk_4->seek(skipped, true)) || !read(m_unk_18, texture->m_unk_1C[level + 1] - texture->m_unk_1C[level]))
            return false;
        m_unk_1C = texture->getPitch(level);
        m_unk_14 = m_unk_18;
    }
    return true;
}

bool CPerLevelRemapLoading::preprocess()
{
    const int size = m_unk_10->m_unk_8 ? m_unk_8->getFileDataSize() : m_unk_10->m_texture->m_unk_1C[1] - m_unk_10->m_texture->m_unk_1C[0];
    if (!read(m_unk_14, size))
        return false;

    if (m_unk_10->m_texture->m_unk_2A <= 1)
        m_unk_1C = m_unk_10->m_unk_8 ? getFilePitch(0) : m_unk_10->m_texture->getPitch(0);
    return true;
}

bool IMappedWholeLoading::process(E_TEXTURE_CUBE_MAP_FACE face, unsigned char level)
{
    if (face > 0 || level != 0) {
        const ITexture *texture = m_unk_10->m_texture.get();
        unsigned char previous;
        int size;
        if (m_unk_21 == 1) {
            size = texture->m_unk_2B & 2 ? texture->m_unk_1C[1] - texture->m_unk_1C[0] : texture->m_unk_1C[texture->m_unk_2A];
            previous = 0;
        } else {
            previous = level == 0 ? texture->m_unk_2A - 1 : level - 1;
            size = texture->m_unk_1C[previous + 1] - texture->m_unk_1C[previous];
        }

        if (level == 0) {
            char *const start = reinterpret_cast<char *>(m_unk_10->m_unk_4);
            m_unk_18 = start + ((m_unk_14 - start + size + 127) & 127);
        } else {
            m_unk_18 += size;
        }

        if (m_unk_10->m_unk_8) {
            const int step = getSourceStep(previous);
            m_unk_14 += step;
            m_unk_1C = getFilePitch(level);
        } else {
            m_unk_14 = m_unk_18;
            m_unk_1C = texture->getPitch(level);
        }
    }
    return true;
}

}

bool IImageLoader::ITextureDataLoading::read(void *target, unsigned int size)
{
    const unsigned int count = m_unk_4->read(target, size);
    if (count != size) {
        m_unk_20 = true;
        os::Printer::logf(ELOGL_3, "loading %s: read error", m_unk_4->getFileName());
        return false;
    }
    if (m_unk_10->m_unk_D)
        pixel_format::swapBytes(m_unk_C->m_unk_4, target, count, m_unk_8->isLittleEndian(), target);
    return true;
}

namespace {

bool IMappedWholeLoading::preprocess()
{
    if (m_unk_10->m_texture->m_unk_18)
        m_unk_10->m_texture->setDataDirty(false);
    return true;
}

}

}}
