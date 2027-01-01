// Dungeon Hunter 2 reconstruction: github.com/AdamCelermajer/DH_sc
#include "glitch/scene/CMeshBuffer.h"
#include "glitch/collada/SBufferConfig.h"
#include "glitch/collada/SMesh.h"
#include "glitch/core/SScopedProcessArray.h"
#include "glitch/video/CDriverBinding.h"
#include "glitch/video/IVideoDriver.h"
#include "glitch/video/SVertexStreamData.h"
#include "glitch/video/detail/SVertexAttributeTypeInspection.h"
#include "glitch/ps/PSHalf.h"

namespace glitch {
namespace scene {

namespace {

// the primitive type of a Collada record as E_PRIMITIVE_TYPE
const int ColladaPrimitiveMap[] = { 6, 4, 3, 1, 2, 0 };

enum { MAX_STREAM_COUNT = 30 };

// The buffer of a separate stream is created when it does not exist yet.
inline boost::intrusive_ptr<video::IBuffer> getVertexBuffer(video::IVideoDriver *driver, collada::SMesh &mesh, collada::SMeshBuffer &meshBuffer, int index, const collada::SBufferConfig &config)
{
    if (mesh.m_isInterleaved) {
        return mesh.m_interleaved->m_buffer;
    } else {
        collada::SMesh::SVertexStream &separate = mesh.m_streams[index];
        if (!separate.m_buffer) {
            const int vertexCount = mesh.m_streams[meshBuffer.m_positionStream].m_valueCount / 3;
            mesh.m_streams[index].m_buffer = driver->createBuffer(static_cast<video::E_BUFFER_TYPE>(0), config.m_unk_0,
                vertexCount * separate.m_componentCount * video::detail::SVertexAttributeTypeInspection::ValueTypeSize[separate.m_type], separate.m_data, false);
        } else {
            separate.m_buffer->setUsage(config.m_unk_0);
        }
        if (config.m_unk_4)
            mesh.m_streams[index].m_buffer->bind(config.m_unk_5);
        return mesh.m_streams[index].m_buffer;
    }
}

// Describes one stream of the mesh in streams[count]; the buffer of a separate stream is created when it does not exist yet.
unsigned char addStream(video::IVideoDriver *driver, collada::SMesh &mesh, collada::SMeshBuffer &meshBuffer, char stream,
    video::SVertexStreamData *streams, unsigned char count, const collada::SBufferConfig &config)
{
    const int index = stream;
    const boost::intrusive_ptr<video::IBuffer> buffer = getVertexBuffer(driver, mesh, meshBuffer, index, config);
    unsigned int offset;
    video::E_VERTEX_ATTRIBUTE_VALUE_TYPE type;
    unsigned int componentCount;
    unsigned int stride;
    if (mesh.m_isInterleaved) {
        offset = mesh.m_interleaved->m_offsets[index];
        type = mesh.m_interleaved->m_types[index];
        componentCount = mesh.m_interleaved->m_componentCounts[index];
        stride = mesh.m_interleaved->m_stride;
    } else {
        offset = 0;
        type = mesh.m_streams[index].m_type;
        componentCount = mesh.m_streams[index].m_componentCount;
        stride = static_cast<unsigned short>(video::detail::SVertexAttributeTypeInspection::ValueTypeSize[mesh.m_streams[index].m_type] * mesh.m_streams[index].m_componentCount);
    }
    new (streams + count) video::SVertexStreamData(buffer, offset, type, componentCount, stride);
    return count + 1;
}

inline const float *getRange(const collada::SMesh &mesh, signed char stream)
{
    return mesh.m_isInterleaved ? mesh.m_interleaved->m_ranges[stream] : 0;
}

}

CMeshBuffer::CMeshBuffer(video::IVideoDriver *driver, collada::SMesh &mesh, unsigned int index, const collada::SBufferConfig &vertexConfig, const collada::SBufferConfig &indexConfig)
    : IReferenceCounted(0),
      m_primitiveStream(mesh.m_primitives[index].m_indexBuffer, 0, mesh.m_primitives[index].m_indexCount, mesh.m_primitives[index].m_firstVertex,
          mesh.m_primitives[index].m_lastVertex + 1, mesh.m_primitives[index].m_lastVertex > 0xffff ? 2 : 1, ColladaPrimitiveMap[mesh.m_primitives[index].m_primitiveType]),
      m_unk_24(0), m_unk_28(false)
{
    collada::SMeshBuffer &meshBuffer = mesh.m_primitives[index];
    if (!meshBuffer.m_indexBuffer) {
        meshBuffer.m_indexBuffer = driver->createBuffer(static_cast<video::E_BUFFER_TYPE>(1), indexConfig.m_unk_0,
            (meshBuffer.m_lastVertex > 0xffff ? meshBuffer.m_indexCount * sizeof(unsigned int) : meshBuffer.m_indexCount * sizeof(unsigned short)), meshBuffer.m_indices, false);
        m_primitiveStream.m_buffer = meshBuffer.m_indexBuffer;
    } else {
        meshBuffer.m_indexBuffer->setUsage(indexConfig.m_unk_0);
    }
    if (indexConfig.m_unk_4)
        meshBuffer.m_indexBuffer->bind(indexConfig.m_unk_5);

    if (mesh.m_isInterleaved) {
        if (!mesh.m_interleaved->m_buffer)
            mesh.m_interleaved->m_buffer = driver->createBuffer(static_cast<video::E_BUFFER_TYPE>(0), vertexConfig.m_unk_0,
                mesh.m_streamCount * mesh.m_interleaved->m_stride, mesh.m_interleaved->m_data, false);
        else
            mesh.m_interleaved->m_buffer->setUsage(vertexConfig.m_unk_0);
        if (vertexConfig.m_unk_4)
            mesh.m_interleaved->m_buffer->bind(vertexConfig.m_unk_5);
    }

    core::SScopedProcessArray<video::SVertexStreamData> streams(MAX_STREAM_COUNT);
    unsigned char count = addStream(driver, mesh, meshBuffer, meshBuffer.m_positionStream, streams.get(), 0, vertexConfig);
    unsigned int attributes = 1;
    for (int i = 0; i < 4 && meshBuffer.m_texCoordStreams[i] >= 0; ++i) {
        attributes |= 2 << i;
        count = addStream(driver, mesh, meshBuffer, meshBuffer.m_texCoordStreams[i], streams.get(), count, vertexConfig);
    }
    if (meshBuffer.m_normalStream >= 0) {
        attributes |= 0x20000;
        count = addStream(driver, mesh, meshBuffer, meshBuffer.m_normalStream, streams.get(), count, vertexConfig);
    }
    if (meshBuffer.m_colorStreams[0] >= 0) {
        attributes |= 0x40000;
        count = addStream(driver, mesh, meshBuffer, meshBuffer.m_colorStreams[0], streams.get(), count, vertexConfig);
    }
    if (meshBuffer.m_colorStreams[1] >= 0) {
        attributes |= 0x80000;
        count = addStream(driver, mesh, meshBuffer, meshBuffer.m_colorStreams[1], streams.get(), count, vertexConfig);
    }
    for (int i = 0; i < 4 && meshBuffer.m_tangentStreams[i] >= 0; ++i) {
        attributes |= 0x100000 << i;
        count = addStream(driver, mesh, meshBuffer, meshBuffer.m_tangentStreams[i], streams.get(), count, vertexConfig);
    }
    for (int i = 0; i < 4 && meshBuffer.m_binormalStreams[i] >= 0; ++i) {
        attributes |= 0x1000000 << i;
        count = addStream(driver, mesh, meshBuffer, meshBuffer.m_binormalStreams[i], streams.get(), count, vertexConfig);
    }
    if (meshBuffer.m_extraStreams[0] >= 0) {
        attributes |= 0x10000000;
        count = addStream(driver, mesh, meshBuffer, meshBuffer.m_extraStreams[0], streams.get(), count, vertexConfig);
    }
    if (meshBuffer.m_extraStreams[1] >= 0) {
        attributes |= 0x20000000;
        count = addStream(driver, mesh, meshBuffer, meshBuffer.m_extraStreams[1], streams.get(), count, vertexConfig);
    }

    m_unk_8 = video::CVertexStreams::allocate(attributes);
    m_unk_8->setupStreams(streams.get(), 0xffffffff, false);
    m_unk_8->setVertexCount(mesh.m_isInterleaved ? mesh.m_streamCount : 0);

    if (const float *range = getRange(mesh, meshBuffer.m_positionStream)) {
        const core::vector3df offset = *reinterpret_cast<const core::vector3df *>(range);
        m_unk_8->setStreamOffset(0, offset);
        m_unk_8->setStreamScale(0, core::vector3df(range[3], range[4], range[5]));
        m_unk_8->m_unk_E |= 4;
    }
    for (int i = 0; i < 4; ++i) {
        if (meshBuffer.m_texCoordStreams[i] < 0)
            break;
        if (const float *range = getRange(mesh, meshBuffer.m_texCoordStreams[i])) {
            const core::vector3df offset = *reinterpret_cast<const core::vector3df *>(range);
            m_unk_8->setStreamOffset(1 + i, offset);
            m_unk_8->setStreamScale(1 + i, core::vector3df(range[3], range[4], range[5]));
            m_unk_8->m_unk_E |= 8 << i;
        }
    }

    for (video::SVertexStreamData *stream = streams.get(), *end = streams.get() + count; stream != end; ++stream)
        stream->~SVertexStreamData();
}

CMeshBuffer::~CMeshBuffer()
{
    if (m_unk_24) {
        delete m_unk_24;
        m_unk_24 = 0;
    }
}

void CMeshBuffer::onDelete()
{
    if (m_unk_24)
        m_unk_24->onDelete();
}

}

HEADER_INLINE void video::IBuffer::setUsage(E_BUFFER_USAGE usage)
{
    if (m_unk_11 != usage) {
        if (m_unk_12 & 8)
            unbindImpl();
        m_unk_11 = usage;
        if (m_vertex && usage != 4)
            m_unk_12 |= 2;
    }
}

}
