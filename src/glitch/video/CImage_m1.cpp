#include "glitch/core/position2d.h"
#include "glitch/core/rect.h"
#include "glitch/video/CImage.h"
#include <algorithm>
#include <cstring>

extern const unsigned char *g_00514238;

namespace glitch { namespace video {

namespace pixel_format {
extern unsigned int computePitch(E_PIXEL_FORMAT format, unsigned int width);
extern void convert(E_PIXEL_FORMAT srcFormat, const void *src, unsigned int srcPitch,
                    E_PIXEL_FORMAT dstFormat, void *dst, unsigned int dstPitch,
                    unsigned int width, unsigned int height, bool alpha);
}

void CImage::initData(bool allocMipmaps)
{
    unsigned int pitch = pixel_format::computePitch(m_unk_20, m_unk_10.Width);
    m_unk_18 = pitch;
    if (m_unk_1C == 0) {
        m_unk_1C = pitch * m_unk_10.Height;
    }
    if (m_unk_8 == 0) {
        m_unk_8 = reinterpret_cast<glitch::core::stringw *>(new unsigned char[m_unk_1C]);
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

            void **mips = new void *[m_unk_24 + 1];
            m_unk_C = reinterpret_cast<glitch::core::stringw *>(mips);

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
                unsigned int bpp = g_00514238[m_unk_20 * 0x28 + 0x15];
                unsigned int size = bpp * w * h;
                mips[level] = new unsigned char[size];
                std::memset(mips[level], level * 0xf, size);
                ++level;
            }
            mips[level] = 0;
        }
    }
}

void CImage::copyTo(const boost::intrusive_ptr<glitch::video::CImage> &target,
                    const glitch::core::position2d<int> &pos,
                    const glitch::core::recti &sourceRect,
                    const glitch::core::recti *clipRect,
                    unsigned int mipLevel)
{
    if (mipLevel > target->m_unk_24) {
        return;
    }

    int clipLeft;
    int clipTop;
    int clipRight;
    int clipBottom;
    if (clipRect != 0) {
        clipLeft = clipRect->m_unk_0;
        clipTop = clipRect->m_unk_4;
        clipRight = clipRect->m_unk_8;
        clipBottom = clipRect->m_unk_C;
    } else {
        int w = target->m_unk_10.Width;
        int h = target->m_unk_10.Height;
        if (w > 0) {
            unsigned int mw = static_cast<unsigned int>(w) >> mipLevel;
            w = static_cast<int>(std::max(mw, 1u));
        }
        if (h > 0) {
            unsigned int mh = static_cast<unsigned int>(h) >> mipLevel;
            h = static_cast<int>(std::max(mh, 1u));
        }
        clipLeft = 0;
        clipTop = 0;
        clipRight = w;
        clipBottom = h;
    }

    int dstX = pos.X;
    if (dstX > clipRight) {
        return;
    }
    int dstY = pos.Y;
    if (dstY > clipBottom) {
        return;
    }

    int srcLeft = sourceRect.m_unk_0;
    int srcTop = sourceRect.m_unk_4;
    int srcRight = sourceRect.m_unk_8;
    int srcBottom = sourceRect.m_unk_C;

    int adjSrcLeft = srcLeft;
    if (dstX < clipLeft) {
        int diff = clipLeft - dstX;
        dstX -= diff;
        adjSrcLeft += diff;
    }
    int adjSrcTop = srcTop;
    if (dstY < clipTop) {
        int diff = clipTop - dstY;
        dstY -= diff;
        adjSrcTop += diff;
    }

    int rightEdge = dstX + (srcRight - adjSrcLeft);
    if (rightEdge > clipRight) {
        srcRight -= (rightEdge - clipRight);
    }
    int bottomEdge = dstY + (srcBottom - adjSrcTop);
    if (bottomEdge > clipBottom) {
        srcBottom -= (bottomEdge - clipBottom);
    }

    int copyWidth = srcRight - adjSrcLeft;
    int copyHeight = srcBottom - adjSrcTop;
    if (copyWidth <= 0 || copyHeight <= 0) {
        return;
    }

    unsigned char *srcData = reinterpret_cast<unsigned char *>(m_unk_8);
    unsigned int srcPitch = m_unk_18;
    E_PIXEL_FORMAT srcFormat = m_unk_20;
    unsigned char srcBpp = g_00514238[srcFormat * 0x28 + 0x15];

    unsigned char *dstData;
    unsigned int dstPitch;
    if (mipLevel != 0) {
        void **mips = reinterpret_cast<void **>(target->m_unk_C);
        dstData = reinterpret_cast<unsigned char *>(mips[mipLevel - 1]);
        unsigned int w = static_cast<unsigned int>(target->m_unk_10.Width);
        if (static_cast<int>(w) > 0) {
            w = std::max(w >> mipLevel, 1u);
        }
        dstPitch = pixel_format::computePitch(target->m_unk_20, w);
    } else {
        dstData = reinterpret_cast<unsigned char *>(target->m_unk_8);
        dstPitch = target->m_unk_18;
    }

    E_PIXEL_FORMAT dstFormat = target->m_unk_20;
    unsigned char dstBpp = g_00514238[dstFormat * 0x28 + 0x15];

    pixel_format::convert(
        srcFormat,
        srcData + srcTop * srcPitch + srcLeft * srcBpp,
        srcPitch,
        dstFormat,
        dstData + dstY * dstPitch + dstX * dstBpp,
        dstPitch,
        copyWidth,
        copyHeight,
        false);
}

}}
