// Dungeon Hunter 2 reconstruction: github.com/AdamCelermajer/DH_sc
#include "glitch/video/CVertexAttributeMap.h"
#include "glitch/video/CVertexStreams.h"
#include "glitch/video/SVertexStream.h"
#include "glitch/ps/PSHalf.h"
#include "functions.h"
#include "globals.h"
#include <cstring>

namespace glitch { namespace video {

CVertexAttributeMap::CVertexAttributeMap(const boost::intrusive_ptr<const CVertexStreams> &streams) : m_unk_0(0)
{
    if (streams)
        makeDefaultAttributeMap(streams.get(), m_unk_4);
    else
        memset(m_unk_4, 0xff, sizeof(m_unk_4));
}

CVertexAttributeMap::CVertexAttributeMap(const boost::intrusive_ptr<const CVertexStreams> &streams, unsigned int count, const unsigned char *attributes, bool sorted) : m_unk_0(0)
{
    memset(m_unk_4, 0xff, sizeof(m_unk_4));
    if (streams)
        set(streams, count, attributes, sorted);
}

// attributes: pairs of the attribute of the shader and the attribute of the streams
void CVertexAttributeMap::set(const boost::intrusive_ptr<const CVertexStreams> &streams, unsigned int count, const unsigned char *attributes, bool sorted)
{
    const SVertexStream *first = streams->getStreams();
    for (const unsigned char *end = attributes + count * 2; attributes != end; attributes += 2) {
        const SVertexStream *stream = streams->getStream(static_cast<E_VERTEX_ATTRIBUTE>(attributes[1]), first, streams->m_unk_10);
        const SVertexStream *tail = streams->m_unk_10;
        if (stream != tail) {
            m_unk_4[attributes[0]] = stream - streams->getStreams();
            if (sorted)
                first = stream;
        }
    }
}


}}
