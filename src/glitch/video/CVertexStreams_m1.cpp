#include "glitch/video/CVertexStreams.h"
#include "glitch/video/IBuffer.h"

namespace glitch { namespace video {

int CVertexStreams::setStreams(const boost::intrusive_ptr<CVertexStreams> &streams, unsigned int attributes, int offset, bool isHomogeneous)
{
    unsigned int bit;
    unsigned int remaining;
    SVertexStream *first;
    SVertexStream *dst;
    SVertexStream *src;
    int id;
    unsigned int mask = streams.get()->m_unk_4 & this->m_unk_4 & attributes;
    if (mask)
    {
        first = &this->m_unk_14;
        src = &streams.get()->m_unk_14;
        remaining = mask;
        dst = &this->m_unk_14;
        for (id = 0; remaining; ++id)
        {
            bit = 1 << id;
            if (mask & bit)
            {
                for (; dst != this->m_unk_10; ++dst)
                {
                    if (id <= dst->m_unk_8)
                        break;
                }
                if (id != dst->m_unk_8)
                    dst = this->m_unk_10;

                SVertexStream *srcEnd = streams.get()->m_unk_10;
                for (; src != srcEnd; ++src)
                {
                    if (id <= src->m_unk_8)
                        break;
                }
                if (id != src->m_unk_8)
                    src = srcEnd;

                dst->m_unk_0 = src->m_unk_0;
                dst->m_unk_4 = src->m_unk_4;
                dst->m_unk_A = src->m_unk_A;
                dst->m_unk_C = src->m_unk_C;
                dst->m_unk_E = src->m_unk_E;
                dst->m_unk_4 += offset;

                remaining &= ~bit;
                ++dst;
                ++src;
            }
        }

        if (isHomogeneous)
        {
            this->m_unk_E &= ~1;
        }
        else
        {
            IBuffer *prev = first->m_unk_0.get();
            while (++first != this->m_unk_10)
            {
                IBuffer *curr = first->m_unk_0.get();
                if (prev != 0 && curr != 0 && prev != curr)
                {
                    this->m_unk_E &= ~1;
                    return mask;
                }
                prev = curr;
            }
            this->m_unk_E |= 1;
        }
    }

    return mask;
}

}}
