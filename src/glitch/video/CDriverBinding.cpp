// glitch/video/CDriverBinding.cpp
// Dungeon Hunter 2 reconstruction: github.com/AdamCelermajer/DH_sc
// Gangstar Vegas decompilation: github.com/Jaiden051/gangstar-vegas-decomp
#include "glitch/ps/PSHalf.h"
#include "glitch/video/CDriverBinding.h"
#include "glitch/video/CVertexStreams.h"
#include "glitch/video/IBuffer.h"
#include "glitch/video/IVideoDriver.h"
#include "glitch/video/detail/SVertexAttributeTypeInspection.h"
#include "functions.h"
#include "globals.h"

namespace glitch { namespace video {

namespace detail {

// Lays the attributes of the mask out one behind the other and returns the size of one vertex.
unsigned short getStrides(unsigned int attributes, const boost::intrusive_ptr<CVertexStreams> &streams)
{
    unsigned short stride = 0;
    for (SVertexStream *stream = streams->getStreams(); attributes; ++stream) {
        const unsigned int attribute = 1 << stream->m_unk_8;
        if (attributes & attribute) {
            stream->m_unk_4 = stride;
            stride += SVertexAttributeTypeInspection::ValueTypeSize[stream->m_unk_A] * stream->m_unk_C;
            attributes &= ~attribute;
        }
    }
    return stride;
}

void assignBuffer(const boost::intrusive_ptr<IBuffer> &buffer, unsigned int stride, int offset, unsigned int attributes, const boost::intrusive_ptr<CVertexStreams> &streams)
{
    for (SVertexStream *stream = streams->getStreams(); attributes; ++stream) {
        const unsigned int attribute = 1 << stream->m_unk_8;
        if (attributes & attribute) {
            streams->setStreamBuffer(stream, buffer, true);
            stream->m_unk_E = stride;
            stream->m_unk_4 += offset;
            attributes &= ~attribute;
        }
    }
}

}

CDriverBinding::~CDriverBinding()
{
    if (m_buffer)
        m_videoDriver->releaseProcessBuffer(EPBT_1, 0, 0, 0, this);
}

namespace detail {

boost::intrusive_ptr<IBuffer> clearBuffer(unsigned int first, unsigned int attributes, const boost::intrusive_ptr<CVertexStreams> &streams)
{
    SVertexStream *stream = streams->getStreams();
    for (;; ++stream) {
        const unsigned int firstAttribute = 1 << stream->m_unk_8;
        if (attributes & firstAttribute) {
            boost::intrusive_ptr<IBuffer> buffer = stream->m_unk_0;
            const int offset = stream->m_unk_E * first;
            streams->setStreamBuffer(stream, 0, true);
            attributes &= ~firstAttribute;
            stream->m_unk_E = 0;
            stream->m_unk_4 -= offset;
            for (; attributes; ++stream) {
                const unsigned int attribute = 1 << stream->m_unk_8;
                if (attributes & attribute) {
                    streams->setStreamBuffer(stream, 0, true);
                    stream->m_unk_E = 0;
                    stream->m_unk_4 -= offset;
                    attributes &= ~attribute;
                }
            }
            return buffer;
        }
    }
}

}

void CDriverBinding::onDelete()
{
}

}}
