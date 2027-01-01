// inline functions of glitch/video/ITexture.h
#include "glitch/video/ITexture.h"
#include "functions.h"
#include <algorithm>

namespace glitch { namespace video {

int ITexture::getPitch(unsigned char level) const
{
    return pixel_format::computePitch(static_cast<E_PIXEL_FORMAT>((m_unk_24 >> 4) & 0x3f),
        ((m_unk_24 >> 2) & 3) == ETL_LINEAR_UNIFORM_PITCH ? m_unk_C.Width : std::max(m_unk_C.Width >> level, 1));
}

int ITexture::getSizeInBytes() const
{
    const unsigned int flags = m_unk_24;
    const unsigned char faceCount = (flags & 3) == ETT_CUBE_MAP ? 6 : 1;
    const int size = (m_unk_2B & 2) ? m_unk_1C[1] - m_unk_1C[0] : m_unk_1C[m_unk_2A];
    return (faceCount - 1) * ((size + 127) & ~127) + size;
}

}}
