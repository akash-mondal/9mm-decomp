// Dungeon Hunter 2 reconstruction: github.com/AdamCelermajer/DH_sc
#include "glitch/video/CVertexStreams.h"
#include "glitch/ISharedMemoryBlockHeader.h"
#include "glitch/core/aabbox3d.h"
#include "glitch/core/vector3d.h"
#include "glitch/video/IBuffer.h"
#include "glitch/video/SVertexStream.h"
#include "glitch/video/SVertexStreamData.h"
#include "glitch/video/detail/SVertexAttributeTypeInspection.h"
#include "functions.h"
#include <cstring>
#include <new>

namespace glitch { namespace video {

namespace {

// Bits of CVertexStreams::m_unk_E.
enum E_STREAMS_FLAG {
    ESF_ONE_BUFFER = 1, // all streams are in the same buffer
    ESF_NO_CLIENT_DATA = 2,
    ESF_TRANSFORMED_POSITIONS = 4 // the positions need the scale and offset
};

// the bytes of a stream for reading
struct StreamMapping {
    explicit StreamMapping(const SVertexStream &stream)
        : m_stream(stream), m_data(reinterpret_cast<const unsigned char *>(static_cast<const IBuffer *>(stream.m_unk_0.get())->map(EBRMA_0)))
    {
        m_data += stream.m_unk_4;
    }
    ~StreamMapping()
    {
        if (m_data)
            m_stream.unmap();
    }

    const SVertexStream &m_stream;
    const unsigned char *m_data;
};

inline unsigned char countBits(unsigned int mask)
{
    unsigned char count = 0;
    for (unsigned int bit = 1; mask; bit *= 2) {
        if (mask & bit) {
            ++count;
            mask &= ~bit;
        }
    }
    return count;
}

}

inline SVertexStream &SVertexStream::operator=(const SVertexStreamData &data)
{
    m_unk_0 = data.m_referenceCounted;
    m_unk_4 = data.m_buffer;
    m_unk_A = data.m_unk_8;
    m_unk_C = data.m_unk_C;
    m_unk_E = data.m_unk_E;
    return *this;
}

CVertexStreams::~CVertexStreams()
{
    for (SVertexStream *stream = getStreams(), *end = getStreamsEnd(); stream != end; ++stream)
        stream->~SVertexStream();
}

boost::intrusive_ptr<CVertexStreams> CVertexStreams::allocate(unsigned char textureCoordinates, unsigned int attributes)
{
    attributes = (attributes & 0x3ffffffe) | 1;
    for (unsigned int i = 0; i != textureCoordinates; ++i)
        attributes |= 2 << i;
    return allocate(0, attributes, textureCoordinates, countBits(attributes), 0, 0);
}

// every stream set has positions
static inline unsigned int withPosition(unsigned int attributes) { return attributes | 1; }

boost::intrusive_ptr<CVertexStreams> CVertexStreams::allocate(unsigned int attributes)
{
    attributes = withPosition(attributes);
    unsigned char bits;
    bits = countBits(attributes);
    const unsigned char streamCount = bits;
    unsigned char textureCoordinates = 0;
    unsigned int remaining = attributes;
    for (unsigned int bit = 2; remaining & 0x1fffe; bit *= 2) {
        if (remaining & bit) {
            ++textureCoordinates;
            remaining &= ~bit;
        }
    }
    return allocate(0, attributes, textureCoordinates, streamCount, 0, 0);
}

boost::intrusive_ptr<CVertexStreams> CVertexStreams::clone() const
{
    boost::intrusive_ptr<CVertexStreams> streams = allocate(m_data, m_unk_4, m_unk_C, m_unk_D, getStreams(), reinterpret_cast<const core::vector3df *>(m_unk_10));
    streams->m_unk_E = m_unk_E;
    return streams;
}

boost::intrusive_ptr<CVertexStreams> CVertexStreams::allocate(unsigned int vertexCount, unsigned int attributes, unsigned char textureCoordinates, unsigned char streamCount, const SVertexStream *source, const core::vector3df *transformations)
{
    boost::intrusive_ptr<CVertexStreams> streams;
    void *memory = new char[sizeof(CVertexStreams) + streamCount * sizeof(SVertexStream) + (textureCoordinates + 1) * 2 * sizeof(core::vector3df)];
    if (memory)
        streams = new (memory) CVertexStreams(vertexCount, attributes, textureCoordinates, streamCount, source, transformations);
    return streams;
}

void CVertexStreams::updateStates(bool isHomogeneous)
{
    if (isHomogeneous)
        m_unk_E &= ~ESF_ONE_BUFFER;
    else
        m_unk_E |= ESF_ONE_BUFFER;
    m_unk_E |= ESF_NO_CLIENT_DATA;

    const IBuffer *previous = 0;
    for (const SVertexStream *stream = getStreams(); stream != getStreamsEnd(); ++stream) {
        const IBuffer *buffer = stream->m_unk_0.get();
        if (buffer) {
            if (!buffer->m_vertex)
                m_unk_E &= ~ESF_NO_CLIENT_DATA;
            if (previous && previous != buffer)
                m_unk_E &= ~ESF_ONE_BUFFER;
        }
        previous = buffer;
    }
}

int CVertexStreams::setStreams(const boost::intrusive_ptr<CVertexStreams> &streams, unsigned int attributes, int offset, bool isHomogeneous)
{
    const unsigned int mask = streams->m_unk_4 & m_unk_4 & attributes;
    if (mask) {
        SVertexStream *destination = getStreams();
        const SVertexStream *source = streams->getStreams();
        unsigned int remaining = mask;
        for (int attribute = 0; remaining; ++attribute) {
            const int bit = 1 << attribute;
            if (mask & bit) {
                for (;;) {
                    if (destination == m_unk_10 || attribute <= destination->m_unk_8) break;
                    ++destination;
                }
                if (attribute != destination->m_unk_8) {
                    destination = m_unk_10;
                }
                while (source != streams->m_unk_10 && attribute > source->m_unk_8)
                    ++source;
                if (attribute != source->m_unk_8) {
                    source = streams->m_unk_10;
                }
                destination->m_unk_0 = source->m_unk_0;
                destination->m_unk_4 = source->m_unk_4;
                destination->m_unk_A = source->m_unk_A;
                destination->m_unk_C = source->m_unk_C;
                destination->m_unk_E = source->m_unk_E;
                destination->m_unk_4 += offset;
                remaining &= ~bit;
                ++destination;
                ++source;
            }
        }
        updateHomogeneityInternal(isHomogeneous);
    }
    return mask;
}

int CVertexStreams::setupStreams(const SVertexStreamData *data, unsigned int attributes, bool isHomogeneous)
{
    attributes &= m_unk_4;
    for (SVertexStream *stream = getStreams(), *end = getStreamsEnd(); stream != end; ++stream, ++data) {
        if (attributes & (1 << stream->m_unk_8))
            *stream = *data;
        else
            *stream = SVertexStreamData();
        updateHomogeneityInternal(isHomogeneous);
    }
    return attributes;
}

int CVertexStreams::setupStreams(const boost::intrusive_ptr<IBuffer> &buffer, unsigned int attributes)
{
    unsigned short offset = 0;
    for (SVertexStream *stream = getStreams(), *end = getStreamsEnd(); stream != end; ++stream) {
        if (attributes & (1 << stream->m_unk_8)) {
            SVertexStreamData data(buffer, offset, static_cast<E_VERTEX_ATTRIBUTE_VALUE_TYPE>(0), 0, 0);
            const detail::SVertexAttributeTypeInspection::SDefault format = detail::SVertexAttributeTypeInspection::Defaults[stream->m_unk_8];
            data.m_unk_8 = static_cast<E_VERTEX_ATTRIBUTE_VALUE_TYPE>(format.m_type);
            data.m_unk_C = format.m_count;
            const unsigned short size = detail::SVertexAttributeTypeInspection::ValueTypeSize[data.m_unk_8] * data.m_unk_C;
            *stream = data;
            offset += size;
        } else {
            *stream = SVertexStreamData();
        }
    }

    for (SVertexStream *stream = getStreams(), *last = getStreamsEnd(); stream != last; ++stream) {
        if (attributes & (1 << stream->m_unk_8))
            stream->m_unk_E = offset;
    }
    m_unk_E |= ESF_ONE_BUFFER;
    return offset;
}

void CVertexStreams::computeBoundingBox(unsigned int first, unsigned int last, core::aabbox3df &box) const
{
    {
        const SVertexStream &stream = getStreams()[0];
        unsigned char *data = static_cast<unsigned char *>(const_cast<void *>(stream.map(static_cast<E_BUFFER_READ_MAP_ACCESS>(0))));
        core::computeBoundingBox(data + first * stream.m_unk_E, static_cast<E_VERTEX_ATTRIBUTE_VALUE_TYPE>(stream.m_unk_A), stream.m_unk_C, stream.m_unk_E, last - first, box);
        if (data) {
            stream.unmap();
        }
    }

    if (m_unk_E & ESF_TRANSFORMED_POSITIONS) {
        const core::vector3df *transformation = reinterpret_cast<const core::vector3df *>(m_unk_10);
        box.MinEdge = box.MinEdge * transformation[0] + transformation[1];
        transformation = reinterpret_cast<const core::vector3df *>(m_unk_10);
        box.MaxEdge = box.MaxEdge * transformation[0] + transformation[1];
    }
}

int CVertexStreams::copyStreams(const boost::intrusive_ptr<const CVertexStreams> &streams, unsigned int first, unsigned int last, int destinationFirst, unsigned int attributes)
{
    unsigned int copied = streams->m_unk_4 & m_unk_4 & attributes;
    if (copied) {
        SVertexStream *destination = getStreams();
        const SVertexStream *source = streams->getStreams();
        for (int attribute = 0; copied & ~0u; ++attribute) {
            unsigned int remaining = copied;
            const unsigned int bit = 1 << attribute;
            if (remaining & bit) {
                SVertexStream *end = getStreamsEnd();
                while (true) {
                    if (destination == end)
                        break;
                    if (attribute <= destination->m_unk_8)
                        break;
                    ++destination;
                }
                if (attribute != destination->m_unk_8)
                    destination = m_unk_10;
                const SVertexStream *sourceEnd = streams->m_unk_10;
                while (true) {
                    if (source == sourceEnd)
                        break;
                    if (attribute <= source->m_unk_8)
                        break;
                    ++source;
                }
                if (attribute != source->m_unk_8)
                    source = streams->m_unk_10;
                if (destination->m_unk_0 && source->m_unk_0 && destination->m_unk_A == source->m_unk_A && source->m_unk_C == destination->m_unk_C)
                    destination->copyStream(*source, first, last, destinationFirst);
                else
                    copied &= ~bit;
                ++destination;
                ++source;
            }
        }
    }
    return copied;
}

void CVertexStreams::addOffset(int offset)
{
    for (SVertexStream *stream = getStreams(), *end = getStreamsEnd(); stream != end; ++stream)
        stream->m_unk_4 += offset;
}

int CVertexStreams::getActiveAttributeMask() const
{
    int mask = 0;
    for (const SVertexStream *stream = getStreams(), *end = getStreamsEnd(); stream != end; ++stream) {
        if (stream->m_unk_0)
            mask |= 1 << stream->m_unk_8;
    }
    return mask;
}

CVertexStreams::CVertexStreams(unsigned int vertexCount, unsigned int attributes, unsigned char textureCoordinates, unsigned char streamCount, const SVertexStream *source, const core::vector3df *transformations)
    : m_unk_0(0), m_unk_4(attributes), m_data(vertexCount), m_unk_C(textureCoordinates), m_unk_D(streamCount), m_unk_E(ESF_ONE_BUFFER | ESF_NO_CLIENT_DATA)
{
    SVertexStream *stream = getStreams();
    SVertexStream *const end = stream + streamCount;
    m_unk_10 = end;
    for (int attribute = 0; stream != end; ++stream, ++attribute) {
        while (!(attributes & (1 << attribute)))
            ++attribute;
        if (!source) {
            new (stream) SVertexStream(attribute);
        } else {
            new (stream) SVertexStream(*source);
            ++source;
        }
    }

    const unsigned int size = (textureCoordinates + 1) * 2 * sizeof(core::vector3df);
    if (!transformations)
        memset(m_unk_10, 0, size);
    else
        memcpy(m_unk_10, transformations, size);
}

void CVertexStreams::updateHomogeneityInternal(bool isHomogeneous)
{
    if (isHomogeneous) {
        m_unk_E &= ~ESF_ONE_BUFFER;
        return;
    }

    const IBuffer *previous = getStreams()[0].m_unk_0.get();
    for (const SVertexStream *stream = getStreams() + 1, *end = getStreamsEnd(); stream != end; ++stream) {
        const IBuffer *buffer = stream->m_unk_0.get();
        if (previous && buffer && previous != buffer) {
            m_unk_E &= ~ESF_ONE_BUFFER;
            return;
        }
        previous = buffer;
    }
    m_unk_E |= ESF_ONE_BUFFER;
}

SVertexStream *CVertexStreams::getStream(E_VERTEX_ATTRIBUTE attribute, SVertexStream *first, SVertexStream *end)
{
    while (true) {
        if (first == end || first->m_unk_8 >= attribute)
            break;
        ++first;
    }
    SVertexStream *result = m_unk_10;
    if (attribute == first->m_unk_8)
        result = first;
    return result;
}

SVertexStream *CVertexStreams::getStream(E_VERTEX_ATTRIBUTE attribute, const SVertexStream *first, const SVertexStream *end) const
{
    while (true) {
        if (first == end || first->m_unk_8 >= attribute)
            break;
        ++first;
    }
    if (attribute != first->m_unk_8)
        first = m_unk_10;
    return const_cast<SVertexStream *>(first);
}

}}
