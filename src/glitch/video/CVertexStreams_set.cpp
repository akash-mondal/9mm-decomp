// glitch/video/CVertexStreams_set.cpp
#include "glitch/video/CVertexStreams.h"
#include "glitch/video/SVertexStream.h"
#include "glitch/video/SVertexStreamData.h"
#include "glitch/video/IBuffer.h"

namespace glitch {
namespace video {

void CVertexStreams::setStream(SVertexStream *stream, const SVertexStreamData &data, bool updateHomogeneity)
{
    stream->m_unk_0 = data.m_referenceCounted;
    stream->m_unk_4 = data.m_buffer;
    stream->m_unk_A = data.m_unk_8;
    stream->m_unk_C = data.m_unk_C;
    stream->m_unk_E = data.m_unk_E;
    updateHomogeneityInternal(updateHomogeneity);
}

}
}
