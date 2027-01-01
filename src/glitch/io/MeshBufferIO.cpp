// glitch/io/MeshBufferIO.cpp
// Saves and loads mesh buffers: vertex streams, primitive streams and both together.
#include <algorithm>
#include <vector>
#include "functions.h"
#include "glitch/core/vector3d.h"
#include "glitch/io/IReadFile.h"
#include "glitch/io/IWriteFile.h"
#include "glitch/io/SStreamItrLoader.h"
#include "glitch/io/SStreamItrWriter.h"
#include "glitch/io/SVertexStreamHeader.h"
#include "glitch/os/byteswap.h"
#include "glitch/scene/CMeshBuffer.h"
#include "glitch/video/CPrimitiveStream.h"
#include "glitch/video/CVertexStreams.h"
#include "glitch/video/IBuffer.h"
#include "glitch/video/IVideoDriver.h"
#include "glitch/video/SVertexStreamData.h"
#include "glitch/video/detail/SVertexAttributeTypeInspection.h"

template<typename T> inline T getValue(const T &value) { return value; }

namespace glitch {

namespace os {

template<typename T0> core::vector3d<T0> byteswap(const core::vector3d<T0> &value)
{
    unsigned int r;
    unsigned char *d = reinterpret_cast<unsigned char *>(&r);
    const unsigned char *s = reinterpret_cast<const unsigned char *>(&value.Z);
    r = 0;
    d[0] = s[3];
    d[1] = s[2];
    d[2] = s[1];
    d[3] = s[0];
    const T0 z = *reinterpret_cast<const T0 *>(&r);
    s = reinterpret_cast<const unsigned char *>(&value.Y);
    r = 0;
    d[0] = s[3];
    d[1] = s[2];
    d[2] = s[1];
    d[3] = s[0];
    const T0 y = *reinterpret_cast<const T0 *>(&r);
    s = reinterpret_cast<const unsigned char *>(&value.X);
    r = 0;
    d[0] = s[3];
    d[1] = s[2];
    d[2] = s[1];
    d[3] = s[0];
    const T0 x = *reinterpret_cast<const T0 *>(&r);
    return core::vector3d<T0>(x, y, z);
}

}

namespace io {

namespace {

enum { IndexTypeByte = 0, IndexTypeShort = 1, IndexTypeInt = 2, IndexTypeNone = 0xff };
enum { ValueTypeFloat = 6 };

const unsigned char PaddingBytes[16] = {};

struct SPrimitiveStreamHeader {
    unsigned int m_primitiveType;
    unsigned int m_indexType;
    unsigned int m_indexCount;
    unsigned int m_primitiveCount;
    unsigned int m_minVertex;
    unsigned int m_vertexCount;
};

inline unsigned int getValueSize(unsigned short valueType)
{
    return video::detail::SVertexAttributeTypeInspection::ValueTypeSize[valueType];
}

inline unsigned int getPadding(unsigned int offset, unsigned int alignment)
{
    return (alignment - offset % alignment) % alignment;
}

inline unsigned int getSavedIndexSize(video::E_INDEX_TYPE type)
{
    switch (static_cast<int>(type)) {
    case IndexTypeByte:
        return 0; // the original does not write indices of one byte
    case IndexTypeShort:
        return sizeof(unsigned short);
    case IndexTypeInt:
        return sizeof(unsigned int);
    default:
        return 0;
    }
}

// The offset and the scale that turn the stored values into the real ones, for the positions and then for each
// attribute; they stand behind the streams.
inline core::vector3df &getOffset(const video::CVertexStreams *streams)
{
    return streams->m_transformations[0];
}

inline core::vector3df &getScale(const video::CVertexStreams *streams)
{
    return streams->m_transformations[1];
}

inline core::vector3df &getAttributeOffset(const video::CVertexStreams *streams, unsigned int attribute)
{
    return streams->m_transformations[2 * attribute + 2];
}

inline core::vector3df &getAttributeScale(const video::CVertexStreams *streams, unsigned int attribute)
{
    return (streams->m_transformations + 3)[2 * attribute];
}

}

SStreamItrLoader::~SStreamItrLoader()
{
    m_buffer->unmap();
}

void SStreamItrLoader::loadAndAdvance(IReadFile *file, bool swapEndian)
{
    if (swapEndian && m_unk_16 > 1) {
        switch (m_unk_16) {
        case 2:
            for (unsigned short i = 0; i < m_unk_14; ++i) {
                file->read(&m_value.m_short, sizeof(m_value.m_short));
                m_value.m_short = os::byteswap(m_value.m_short);
                reinterpret_cast<unsigned short *>(m_unk_10)[i] = m_value.m_short;
            }
            break;
        case 4:
            for (unsigned short i = 0; i < m_unk_14; ++i) {
                file->read(&m_value.m_int, sizeof(m_value.m_int));
                m_value.m_int = os::byteswap(m_value.m_int);
                reinterpret_cast<unsigned int *>(m_unk_10)[i] = m_value.m_int;
            }
            break;
        case 8:
            for (unsigned short i = 0; i < m_unk_14; ++i) {
                file->read(&m_value.m_long, sizeof(m_value.m_long));
                m_value.m_long = os::byteswap(m_value.m_long);
                reinterpret_cast<unsigned long long *>(m_unk_10)[i] = m_value.m_long;
            }
            break;
        }
    }
    m_unk_10 += m_unk_18;
}

void SStreamItrWriter::writeAndAdvance(IWriteFile *file, bool swapEndian)
{
    if (swapEndian && m_unk_16 > 1) {
        switch (m_unk_16) {
        case 2:
            for (unsigned short i = 0; i < m_unk_14; ++i) {
                unsigned short &value = reinterpret_cast<unsigned short &>(m_unk_0);
                value = reinterpret_cast<const unsigned short *>(m_unk_10)[i];
                value = os::byteswap(value);
                file->write(&value, sizeof(value));
            }
            break;
        case 4:
            for (unsigned short i = 0; i < m_unk_14; ++i) {
                unsigned int &value = reinterpret_cast<unsigned int &>(m_unk_0);
                value = reinterpret_cast<const unsigned int *>(m_unk_10)[i];
                value = os::byteswap(value);
                file->write(&value, sizeof(value));
            }
            break;
        case 8:
            for (unsigned short i = 0; i < m_unk_14; ++i) {
                unsigned long long &value = reinterpret_cast<unsigned long long &>(m_unk_0);
                value = reinterpret_cast<const unsigned long long *>(m_unk_10)[i];
                value = os::byteswap(value);
                file->write(&value, sizeof(value));
            }
            break;
        }
    } else {
        file->write(m_unk_10, m_unk_16 * m_unk_14);
    }
    m_unk_10 += m_unk_18;
}

boost::intrusive_ptr<scene::CMeshBuffer> loadMB(IReadFile *file, bool swapEndian, video::IVideoDriver *driver)
{
    bool flag;
    file->read(&flag, sizeof(flag));
    boost::intrusive_ptr<video::CVertexStreams> vertexStreams = loadVS(file, swapEndian, driver);
    video::CPrimitiveStream primitiveStream = loadPS(file, swapEndian, driver);
    return new scene::CMeshBuffer(vertexStreams, primitiveStream, flag);
}

inline void setPacked(video::CVertexStreams *streams, unsigned int flag, bool packed)
{
    if (packed)
        streams->m_unk_E |= flag;
    else
        streams->m_unk_E &= ~flag;
}
boost::intrusive_ptr<video::CVertexStreams> loadVS(IReadFile *file, bool swapEndian, video::IVideoDriver *driver)
{
    std::vector<SVertexStreamHeader> headers;
    std::vector<SStreamItrLoader> loaders;

    unsigned int streamCount;
    file->read(&streamCount, sizeof(streamCount));
    if (swapEndian)
        streamCount = os::byteswap(streamCount);

    unsigned int attributeMask = 0;
    for (unsigned int i = 0; i < streamCount; ++i) {
        SVertexStreamHeader header;
        file->read(&header, sizeof(header));
        if (swapEndian) {
            header.m_unk_0 = os::byteswap(header.m_unk_0);
            header.m_unk_4 = os::byteswap(header.m_unk_4);
            header.m_unk_6 = os::byteswap(header.m_unk_6);
            header.m_unk_8 = os::byteswap(header.m_unk_8);
            header.m_unk_A = os::byteswap(header.m_unk_A);
        }
        headers.push_back(header);
        attributeMask |= 1 << header.m_unk_4;
    }

    boost::intrusive_ptr<video::CVertexStreams> streams = video::CVertexStreams::allocate(attributeMask);

    core::vector3df value(0.0f, 0.0f, 0.0f);
    file->read(&value, sizeof(value));
    if (swapEndian) {
        value = os::byteswap(value);
        getOffset(streams.get()) = value;
        file->read(&value, sizeof(value));
        value = os::byteswap(value);
    } else {
        getOffset(streams.get()) = value;
        file->read(&value, sizeof(value));
    }
    getScale(streams.get()) = value;

    for (unsigned char i = 0; i < streams->m_unk_C; ++i) {
        file->read(&value, sizeof(value));
        if (swapEndian)
            value = os::byteswap(value);
        getAttributeOffset(streams.get(), i) = value;
        file->read(&value, sizeof(value));
        if (swapEndian)
            value = os::byteswap(value);
        getAttributeScale(streams.get(), i) = value;
    }

    unsigned int vertexCount;
    file->read(&vertexCount, sizeof(vertexCount));

    const unsigned int size = headers[0].m_unk_A * vertexCount;
    boost::intrusive_ptr<video::IBuffer> buffer
        = driver->createBuffer(static_cast<video::E_BUFFER_TYPE>(0), static_cast<video::E_BUFFER_USAGE>(4), size, new unsigned char[size], true);
    if (swapEndian) {
        for (unsigned int i = 0; i < streamCount; ++i) {
            const SVertexStreamHeader &header = headers[i];
            SStreamItrLoader loader(buffer);
            loader.m_unk_18 = header.m_unk_A;
            loader.m_unk_14 = header.m_unk_8;
            loader.m_unk_16 = getValueSize(header.m_unk_6);
            loader.m_unk_10 = reinterpret_cast<unsigned char *>(const_cast<Vertex *>(buffer->map(video::EBMA_4))) + header.m_unk_0;
            loaders.push_back(loader);
        }

        unsigned int position = 0;
        for (unsigned int vertex = 0; vertex < vertexCount; ++vertex) {
            for (std::vector<SStreamItrLoader>::iterator loader = loaders.begin(); loader != loaders.end(); ++loader) {
                const unsigned int padding = getPadding(position, loader->m_unk_16);
                file->seek(padding, true);
                loader->loadAndAdvance(file, true);
                position += loader->m_unk_16 * loader->m_unk_14 + padding;
            }
        }
    } else {
        void *const vertices = const_cast<Vertex *>(buffer->map(video::EBMA_4));
        file->read(vertices, size);
        buffer->unmap();
    }

    unsigned int index = 0;
    for (std::vector<SVertexStreamHeader>::const_iterator header = headers.begin(); header != headers.end(); ++header, ++index) {
        const video::SVertexStreamData stream(buffer, header->m_unk_0, static_cast<video::E_VERTEX_ATTRIBUTE_VALUE_TYPE>(header->m_unk_6),
            header->m_unk_8, header->m_unk_A);
        streams->setStream(streams->getStreams() + index, stream, false);
    }

    setPacked(streams.get(), 4, streams->getStreams()[0].m_unk_A != ValueTypeFloat);
    for (unsigned char i = 0; i < streams->m_unk_C;) {
        const unsigned int bit = i;
        ++i;
        if (streams->getStreams()[i].m_unk_A != ValueTypeFloat)
            streams->m_unk_E |= 8 << bit;
        else
            streams->m_unk_E &= ~(8 << bit);
    }
    streams->m_data = vertexCount;
    return streams;
}

void save(const boost::intrusive_ptr<const scene::CMeshBuffer> &meshBuffer, IWriteFile *file, bool swapEndian, unsigned long *vertexStreamsSize,
    unsigned long *primitiveStreamSize)
{
    const bool flag = meshBuffer->m_unk_28;
    file->write(&flag, sizeof(flag));
    const unsigned long vertexSize = save(meshBuffer->getVertexStreams(), file, swapEndian) + sizeof(flag);
    const unsigned long primitiveSize = save(meshBuffer->m_primitiveStream, file, swapEndian);
    if (vertexStreamsSize)
        *vertexStreamsSize = vertexSize;
    if (primitiveStreamSize)
        *primitiveStreamSize = primitiveSize;
}

// The result is the size of everything in front of the vertices.
template<typename T, typename U> inline bool hIsLessRef(const T &a, const U &b) { return a < b; }

template<typename T> inline bool kIsSetRef(const T &a) { return a ? true : false; }
template<typename T, typename U> inline __typeof__(T() + U()) kPlusRef(const T &a, const U &b) { return a + b; }

int save(const boost::intrusive_ptr<const video::CVertexStreams> &streams, IWriteFile *file, bool swapEndian)
{
    std::vector<SVertexStreamHeader> headers;
    std::vector<SStreamItrWriter> writers;

    int offset = 0;
    for (const video::SVertexStream *stream = streams->getStreams(); stream != streams->m_unk_10; ++stream) {
        if (kIsSetRef(stream->m_unk_0)) {
            const unsigned int valueSize = getValueSize(stream->m_unk_A);
            SVertexStreamHeader header;
            offset += getPadding(offset, valueSize);
            header.m_unk_0 = offset;
            header.m_unk_4 = stream->m_unk_8;
            header.m_unk_6 = stream->m_unk_A;
            header.m_unk_8 = stream->m_unk_C;
            offset += valueSize * header.m_unk_8;
            headers.push_back(header);

            SStreamItrWriter writer;
            writer.m_unk_18 = stream->m_unk_E;
            writer.m_unk_14 = stream->m_unk_C;
            writer.m_unk_16 = getValueSize(stream->m_unk_A);
            writer.m_unk_10 = reinterpret_cast<const unsigned char *>(stream->m_unk_0->m_vertex) + stream->m_unk_4;
            writers.push_back(writer);
        }
    }
    for (const video::SVertexStream *stream = streams->getStreams(); stream != streams->m_unk_10; ++stream) {
        if (stream->m_unk_0) {
            offset += getPadding(offset, getValueSize(stream->m_unk_A));
            break;
        }
    }
    for (std::vector<SVertexStreamHeader>::iterator header = headers.begin(); header != headers.end(); ++header)
        header->m_unk_A = offset;

    unsigned int streamCount = headers.size();
    if (swapEndian)
        streamCount = os::byteswap(streamCount);
    file->write(&streamCount, sizeof(streamCount));
    if (swapEndian) {
        for (std::vector<SVertexStreamHeader>::const_iterator header = headers.begin(); header != headers.end(); ++header) {
            unsigned int headerOffset = header->m_unk_0;
            headerOffset = os::byteswap(headerOffset);
            file->write(&headerOffset, sizeof(headerOffset));
            unsigned short number = header->m_unk_4;
            number = os::byteswap(number);
            file->write(&number, sizeof(number));
            number = header->m_unk_6;
            number = os::byteswap(number);
            file->write(&number, sizeof(number));
            number = header->m_unk_8;
            number = os::byteswap(number);
            file->write(&number, sizeof(number));
            number = header->m_unk_A;
            number = os::byteswap(number);
            file->write(&number, sizeof(number));
        }
    } else {
        for (std::vector<SVertexStreamHeader>::const_iterator header = headers.begin(); header != headers.end(); ++header)
            file->write(&*header, sizeof(*header));
    }

    int size = kPlusRef(sizeof(streamCount), headers.size() * sizeof(SVertexStreamHeader));
    core::vector3df value(0.0f, 0.0f, 0.0f);
    value = getOffset(streams.get());
    if (swapEndian)
        value = os::byteswap(value);
    file->write(&value, sizeof(value));
    value = getScale(streams.get());
    if (swapEndian)
        value = os::byteswap(value);
    file->write(&value, sizeof(value));
    size += 2 * sizeof(value);

    for (unsigned char i = 0; hIsLessRef(i, streams->m_unk_C); ++i) {
        value = getAttributeOffset(streams.get(), i);
        if (swapEndian)
            value = os::byteswap(value);
        file->write(&value, sizeof(value));
        value = getAttributeScale(streams.get(), i);
        if (swapEndian)
            value = os::byteswap(value);
        file->write(&value, sizeof(value));
        size += 2 * sizeof(value);
    }

    const unsigned int vertexCount = streams->m_data;
    if (swapEndian) {
        unsigned int swapped = os::byteswap(vertexCount);
        file->write(&swapped, sizeof(swapped));
    } else {
        file->write(&vertexCount, sizeof(vertexCount));
    }

    int position = 0;
    for (unsigned int vertex = 0; hIsLessRef(vertex, vertexCount); ++vertex) {
        for (std::vector<SStreamItrWriter>::iterator writer = writers.begin(); writer != writers.end(); ++writer) {
            const unsigned int padding = (writer->m_unk_16 - position % writer->m_unk_16) % static_cast<unsigned int>(writer->m_unk_16);
            if (padding)
                file->write(PaddingBytes, padding);
            writer->writeAndAdvance(file, swapEndian);
            position += writer->m_unk_16 * writer->m_unk_14 + padding;
        }
    }
    const unsigned int padding = (headers[0].m_unk_A - position % headers[0].m_unk_A) % static_cast<unsigned int>(headers[0].m_unk_A);
    if (padding)
        file->write(PaddingBytes, padding);
    return size + sizeof(vertexCount);
}

video::CPrimitiveStream loadPS(IReadFile *file, bool swapEndian, video::IVideoDriver *driver)
{
    SPrimitiveStreamHeader header;
    file->read(&header, sizeof(header));
    if (swapEndian) {
        header.m_primitiveType = os::byteswap(header.m_primitiveType);
        header.m_indexType = os::byteswap(header.m_indexType);
        header.m_indexCount = os::byteswap(header.m_indexCount);
        header.m_primitiveCount = os::byteswap(header.m_primitiveCount);
        header.m_minVertex = os::byteswap(header.m_minVertex);
        header.m_vertexCount = os::byteswap(header.m_vertexCount);
    }

    const unsigned int primitiveType = header.m_primitiveType;
    const unsigned int indexType = header.m_indexType;
    if (indexType != IndexTypeNone) {
        const unsigned int size = video::getIndexTypeSize(indexType) * header.m_indexCount;
        boost::intrusive_ptr<video::IBuffer> buffer
            = driver->createBuffer(static_cast<video::E_BUFFER_TYPE>(1), static_cast<video::E_BUFFER_USAGE>(4), size, new unsigned char[size], true);
        void *const indices = const_cast<Vertex *>(buffer->map(video::EBMA_4));
        if (swapEndian && indexType != IndexTypeByte) {
            switch (indexType) {
            case IndexTypeShort:
                for (unsigned int i = 0; i < header.m_indexCount; ++i) {
                    unsigned short index;
                    file->read(&index, sizeof(index));
                    index = os::byteswap(index);
                    static_cast<unsigned short *>(indices)[i] = index;
                }
                break;
            case IndexTypeInt:
                for (unsigned int i = 0; i < header.m_indexCount; ++i) {
                    unsigned int index;
                    file->read(&index, sizeof(index));
                    index = os::byteswap(index);
                    static_cast<unsigned int *>(indices)[i] = index;
                }
                break;
            }
        } else {
            file->read(indices, size);
        }
        buffer->unmap();
        return video::CPrimitiveStream(buffer, 0, header.m_indexCount, header.m_minVertex, header.m_vertexCount, indexType, primitiveType);
    }
    return video::CPrimitiveStream(0, header.m_vertexCount - header.m_minVertex, header.m_minVertex, header.m_vertexCount, IndexTypeNone, primitiveType);
}

int getVertexStreamsStride(const boost::intrusive_ptr<const video::CVertexStreams> &streams)
{
    const video::SVertexStream *const begin = streams->getStreams();
    const video::SVertexStream *const end = streams->m_unk_10;
    unsigned int offset = 0;
    for (const video::SVertexStream *stream = begin; stream != end; ++stream) {
        if (stream->m_unk_0) {
            const unsigned int valueSize = getValueSize(stream->m_unk_A);
            offset += stream->m_unk_C * valueSize + getPadding(offset, valueSize);
        }
    }
    for (const video::SVertexStream *stream = begin; stream != end; ++stream) {
        if (stream->m_unk_0) {
            offset += getPadding(offset, getValueSize(stream->m_unk_A));
            break;
        }
    }
    return offset;
}

int save(const video::CPrimitiveStream &stream, IWriteFile *file, bool swapEndian)
{
    unsigned int number;
    if (swapEndian) {
        number = stream.m_unk_16;
        number = os::byteswap(number);
        file->write(&number, sizeof(number));
        number = stream.m_unk_14;
        number = os::byteswap(number);
        file->write(&number, sizeof(number));
        number = stream.m_unk_8;
        number = os::byteswap(number);
        file->write(&number, sizeof(number));
        number = stream.getPrimitiveCount();
        number = os::byteswap(number);
        file->write(&number, sizeof(number));
        number = stream.m_unk_C;
        number = os::byteswap(number);
        file->write(&number, sizeof(number));
        number = stream.m_unk_10;
        number = os::byteswap(number);
        file->write(&number, sizeof(number));
    } else {
        number = stream.m_unk_16;
        file->write(&number, sizeof(number));
        number = stream.m_unk_14;
        file->write(&number, sizeof(number));
        number = stream.m_unk_8;
        file->write(&number, sizeof(number));
        number = stream.getPrimitiveCount();
        file->write(&number, sizeof(number));
        number = stream.m_unk_C;
        file->write(&number, sizeof(number));
        number = stream.m_unk_10;
        file->write(&number, sizeof(number));
    }

    if (stream.m_buffer) {
        const unsigned char *const indices = reinterpret_cast<const unsigned char *>(stream.m_buffer->m_vertex) + stream.m_unk_4;
        if (swapEndian && getValue(stream.m_unk_14) != IndexTypeByte) {
            const video::E_INDEX_TYPE indexType = static_cast<video::E_INDEX_TYPE>(stream.m_unk_14);
            switch (static_cast<int>(indexType)) {
            case IndexTypeShort: {
                const unsigned short *const end = reinterpret_cast<const unsigned short *>(indices) + stream.m_unk_8;
                for (const unsigned short *index = reinterpret_cast<const unsigned short *>(indices); index != end; ++index) {
                    const unsigned short swapped = os::byteswap(*index);
                    file->write(&swapped, sizeof(swapped));
                }
                break;
            }
            case IndexTypeInt: {
                const unsigned int *const end = reinterpret_cast<const unsigned int *>(indices) + stream.m_unk_8;
                for (const unsigned int *index = reinterpret_cast<const unsigned int *>(indices); index != end; ++index) {
                    const unsigned int swapped = os::byteswap(*index);
                    file->write(&swapped, sizeof(swapped));
                }
                break;
            }
            }
        } else {
            const unsigned int size = getSavedIndexSize(static_cast<video::E_INDEX_TYPE>(stream.m_unk_14)) * stream.m_unk_8;
            file->write(indices, size);
        }
    }
    return sizeof(SPrimitiveStreamHeader);
}

}}
