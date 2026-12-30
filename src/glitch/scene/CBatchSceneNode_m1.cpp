// glitch/scene/CBatchSceneNode_m1.cpp
#include "glitch/scene/CBatchSceneNode.h"
#include "glitch/scene/CBatchMesh.h"
#include "glitch/scene/CMeshBuffer.h"
#include "glitch/video/CMaterial.h"
#include "glitch/video/CMaterialVertexAttributeMap.h"
#include "glitch/video/CPrimitiveStream.h"
#include "glitch/video/CVertexStreams.h"
#include "glitch/video/IBuffer.h"
#include "glitch/video/IVideoDriver.h"
#include "glitch/core/SScopedProcessArray.h"

namespace glitch { namespace core {
extern void releaseProcessBuffer(void *);
}}

namespace glitch { namespace scene {

struct SBatchVisibility {
    unsigned int visibleCount; // +0x0
    unsigned int prevVisibleCount; // +0x4
    unsigned int frameNumber; // +0x8
    unsigned int dirty; // +0xC
    unsigned int segmentOffset; // +0x10
};

struct SVisibleCacheEntry {
    unsigned int indexCount; // +0x0
    unsigned int dirty; // +0x4
    unsigned int reserved; // +0x8
};

struct SScopedU16Array {
    core::SScopedProcessArray<unsigned short> arr;
    void reset(int count) { arr.reset(count); }
    void *data() const { return arr.m_data; }
};

void CBatchSceneNode::postCompile()
{
    unsigned int batchCount = m_batchMesh->getMeshBufferCount();

    if (m_unk_12C == -1) {
        m_unk_12C = static_cast<int>(m_batchMesh->m_unk_20.size());
        unsigned int i = 0;
        while (i < static_cast<unsigned int>(m_unk_12C)) {
            boost::intrusive_ptr<video::CMaterial> mat = m_batchMesh->getMaterial(i);
            if (mat->getBlendEnable())
                --m_unk_12C;
            else
                ++i;
        }
        m_unk_144 = m_unk_12C;
    }

    unsigned int totalSegments = 0;
    for (unsigned int i = 0; i != batchCount; ++i) {
        const CBatchMesh::SBatch &batch = m_batchMesh->m_unk_20[i];
        totalSegments += static_cast<unsigned short>(batch.m_unk_E - batch.m_unk_C);
    }

    if (m_unk_140) {
        delete[] reinterpret_cast<unsigned int *>(m_unk_140);
        m_unk_140 = 0;
    }

    unsigned int headerWords = batchCount * 5;
    m_unk_140 = reinterpret_cast<core::stringw *>(new unsigned int[totalSegments + headerWords]);
    m_unk_124 = 0;
    m_unk_128 = 0;

    SBatchVisibility *entries = reinterpret_cast<SBatchVisibility *>(m_unk_140);
    unsigned int segmentOffset = headerWords;
    for (unsigned int i = 0; i != batchCount; ++i) {
        const CBatchMesh::SBatch &batch = m_batchMesh->m_unk_20[i];
        unsigned short segStart = batch.m_unk_C;
        unsigned short segEnd = batch.m_unk_E;
        entries[i].visibleCount = 0;
        entries[i].prevVisibleCount = 0;
        entries[i].dirty = 1;
        entries[i].segmentOffset = segmentOffset;

        boost::intrusive_ptr<IReferenceCounted> buf = m_batchMesh->getMeshBuffer(i);
        unsigned int maxIndices = reinterpret_cast<const unsigned int *>(buf.get())[5];
        if (i < static_cast<unsigned int>(m_unk_12C)) {
            if (maxIndices > static_cast<unsigned int>(m_unk_124))
                m_unk_124 = static_cast<int>(maxIndices);
        } else {
            if (maxIndices > static_cast<unsigned int>(m_unk_128))
                m_unk_128 = static_cast<int>(maxIndices);
        }
        segmentOffset += static_cast<unsigned short>(segEnd - segStart);
    }

    invalidateVisibleIndexCache(0xffffffffu);
}

void CBatchSceneNode::renderSolidBatch(video::IVideoDriver *driver, unsigned int batchIndex)
{
    SBatchVisibility *entry = reinterpret_cast<SBatchVisibility *>(m_unk_140) + batchIndex;
    if (entry->visibleCount != 0) {
        CMeshBuffer *meshBuf = m_batchMesh->m_unk_20[batchIndex].m_referenceCounted.get();
        boost::intrusive_ptr<video::CMaterialVertexAttributeMap> attribMap =
            m_batchMesh->getMaterialVertexAttributeMap(batchIndex);

        SScopedU16Array indices;
        boost::intrusive_ptr<video::IBuffer> indexBuffer;
        video::CPrimitiveStream stream;
        unsigned int indexCount = 0;

        if (m_hasVisibleIndexCache) {
            SVisibleCacheEntry *cache = reinterpret_cast<SVisibleCacheEntry *>(m_unk_13C) + batchIndex;
            if (cache->dirty) {
                indexBuffer = driver->createBuffer(
                    static_cast<video::E_BUFFER_TYPE>(1),
                    static_cast<video::E_BUFFER_USAGE>(4),
                    0, 0, false);
                if (entry->dirty) {
                    boost::intrusive_ptr<const video::IBuffer> srcIndex(meshBuf->m_primitiveStream.m_buffer);
                    cache->indexCount = updateIndices(batchIndex, indexBuffer, srcIndex) ? 1 : 0;
                }
            }
            indexCount = cache->indexCount;
            stream.m_buffer = indexBuffer.get();
            if (stream.m_buffer)
                stream.m_buffer->grab();
            stream.m_unk_C = meshBuf->m_primitiveStream.m_unk_C;
            stream.m_unk_10 = meshBuf->m_primitiveStream.m_unk_10;
            stream.m_unk_14 = meshBuf->m_primitiveStream.m_unk_14;
            stream.m_unk_16 = meshBuf->m_primitiveStream.m_unk_16;
        } else {
            int maxIndices = m_unk_124;
            if (!maxIndices) {
                SBatchVisibility *cur = reinterpret_cast<SBatchVisibility *>(m_unk_140) + m_unk_144;
                CBatchMesh::SSegment **seg = reinterpret_cast<CBatchMesh::SSegment **>(m_unk_140) + cur->segmentOffset;
                CBatchMesh::SSegment **end = seg + cur->visibleCount;
                for (; seg != end; ++seg)
                    maxIndices += (*seg)->m_unk_14 - (*seg)->m_unk_10;
            }
            if (maxIndices) {
                indices.reset(maxIndices);
                indexBuffer = driver->createBuffer(
                    static_cast<video::E_BUFFER_TYPE>(1),
                    static_cast<video::E_BUFFER_USAGE>(4),
                    static_cast<unsigned int>(maxIndices * 2),
                    indices.data(), false);
                boost::intrusive_ptr<const video::IBuffer> srcIndex(meshBuf->m_primitiveStream.m_buffer);
                indexCount = updateIndices(batchIndex, indexBuffer, srcIndex) ? 1 : 0;
                stream.m_buffer = indexBuffer.get();
                if (stream.m_buffer)
                    stream.m_buffer->grab();
            } else {
                stream.m_buffer = 0;
            }
            stream.m_unk_C = meshBuf->m_primitiveStream.m_unk_C;
            stream.m_unk_10 = meshBuf->m_primitiveStream.m_unk_10;
            stream.m_unk_14 = meshBuf->m_primitiveStream.m_unk_14;
            stream.m_unk_16 = meshBuf->m_primitiveStream.m_unk_16;
        }

        stream.m_unk_4 = 0;
        stream.m_unk_8 = indexCount;

        boost::intrusive_ptr<video::CMaterial> mat = m_batchMesh->getMaterial(batchIndex);
        driver->setMaterial(mat, attribMap);
        boost::intrusive_ptr<const video::CVertexStreams> vstreams(meshBuf->m_unk_8);
        driver->draw(vstreams, stream, 0);
        if (stream.m_buffer)
            stream.m_buffer->drop();
    }
    entry->prevVisibleCount = entry->visibleCount;
}

void CBatchSceneNode::flushTransparentBatch(video::IVideoDriver *driver)
{
    unsigned int batchIndex = static_cast<unsigned int>(m_unk_144);
    SBatchVisibility *entry = reinterpret_cast<SBatchVisibility *>(m_unk_140) + batchIndex;
    if (!entry->visibleCount)
        return;

    CMeshBuffer *meshBuf = m_batchMesh->m_unk_20[batchIndex].m_referenceCounted.get();
    boost::intrusive_ptr<video::CMaterialVertexAttributeMap> attribMap =
        m_batchMesh->getMaterialVertexAttributeMap(batchIndex);

    SScopedU16Array indices;
    int maxIndices = m_unk_128;
    if (!maxIndices) {
        SBatchVisibility *cur = reinterpret_cast<SBatchVisibility *>(m_unk_140) + m_unk_144;
        CBatchMesh::SSegment **seg = reinterpret_cast<CBatchMesh::SSegment **>(m_unk_140) + cur->segmentOffset;
        CBatchMesh::SSegment **end = seg + cur->visibleCount;
        for (; seg != end; ++seg)
            maxIndices += (*seg)->m_unk_14 - (*seg)->m_unk_10;
    }

    if (maxIndices) {
        indices.reset(maxIndices);
        if (m_unk_134) {
            m_unk_134->reset(static_cast<unsigned int>(maxIndices * 2), indices.data(), false);
        } else {
            m_unk_134 = driver->createBuffer(
                static_cast<video::E_BUFFER_TYPE>(1),
                static_cast<video::E_BUFFER_USAGE>(4),
                static_cast<unsigned int>(maxIndices * 2),
                indices.data(), false);
        }

        boost::intrusive_ptr<const video::IBuffer> srcIndex(meshBuf->m_primitiveStream.m_buffer);
        unsigned int indexCount = updateIndices(batchIndex, m_unk_134, srcIndex) ? 1 : 0;

        video::CPrimitiveStream stream;
        stream.m_unk_C = meshBuf->m_primitiveStream.m_unk_C;
        stream.m_unk_10 = meshBuf->m_primitiveStream.m_unk_10;
        stream.m_unk_14 = meshBuf->m_primitiveStream.m_unk_14;
        stream.m_unk_16 = meshBuf->m_primitiveStream.m_unk_16;
        stream.m_buffer = m_unk_134.get();
        if (stream.m_buffer)
            stream.m_buffer->grab();
        stream.m_unk_4 = 0;
        stream.m_unk_8 = indexCount;

        boost::intrusive_ptr<video::CMaterial> mat = m_batchMesh->getMaterial(batchIndex);
        driver->setMaterial(mat, attribMap);
        boost::intrusive_ptr<const video::CVertexStreams> vstreams(meshBuf->m_unk_8);
        driver->draw(vstreams, stream, 0);
        if (stream.m_buffer)
            stream.m_buffer->drop();
    }

    entry->visibleCount = 0;
}

}}
