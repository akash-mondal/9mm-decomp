#include "glitch/ps/PSConstants.h"
#include "glitch/video/SVertexStream.h"
#include "glitch/video/IBuffer.h"
#include "glitch/video/detail/SVertexAttributeTypeInspection.h"

namespace glitch {
namespace video {
namespace {
template<typename Stream, typename Byte>
struct StreamMapping {
    template<typename Access>
    StreamMapping(Stream &mappedStream, Access access)
        : stream(mappedStream)
        , data(reinterpret_cast<Byte *>(const_cast<Vertex *>(mappedStream.m_unk_0.get()->map(access))))
    {
        data += mappedStream.m_unk_4;
    }
    ~StreamMapping()
    {
        if (data)
            stream.m_unk_0.get()->unmap();
    }

    Stream &stream;
    Byte *data;
};
}
}
}



// place unknown
namespace glitch {
namespace video {
void SVertexStream::copyStream(const SVertexStream &other, unsigned int first, unsigned int last, int destFirst)
{
    StreamMapping<const SVertexStream, const char> source(other, EBRMA_1);
    StreamMapping<SVertexStream, char> dest(*this, EBMA_4);

    const char *from = source.data + first * other.m_unk_E;
    char *to = dest.data + destFirst * m_unk_E;
    const unsigned int size = detail::SVertexAttributeTypeInspection::ValueTypeSize[m_unk_A] * m_unk_C;
    const char *end = from + other.m_unk_E * (last - first);
    for (; from != end; from += other.m_unk_E, to += m_unk_E) {
        memcpy(to, from, size);
    }
}
}
}
