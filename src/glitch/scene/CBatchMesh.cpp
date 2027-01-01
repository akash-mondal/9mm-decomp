// Dungeon Hunter 2 reconstruction: github.com/AdamCelermajer/DH_sc
#include "compare.h"
#include "glitch/scene/CBatchMesh.h"
#include "glitch/collada/CColladaDatabase.h"
#include "glitch/core/SScopedProcessArray.h"
#include "glitch/io/CMemoryWriteFile.h"
#include "glitch/io/CZipReader.h"
#include "glitch/io/CZipWriter.h"
#include "glitch/io/IReadFile.h"
#include "glitch/io/IWriteFile.h"
#include "glitch/os/Timer.h"
#include "glitch/os/byteswap.h"
#include "glitch/scene/CMeshBuffer.h"
#include "glitch/video/CDriverBinding.h"
#include "glitch/video/CMaterial.h"
#include "glitch/video/CMaterialRenderer.h"
#include "glitch/video/CMaterialVertexAttributeMap.h"
#include "glitch/video/CVertexAttributeMap.h"
#include "glitch/video/CVertexStreams.h"
#include "glitch/video/detail/SMapBufferBase.h"
#include <cfloat>
#include <cstring>
#include <memory>

namespace glitch { namespace io {

inline CMemoryWriteFile::~CMemoryWriteFile()
{
}

}}

namespace glitch { namespace io {
int getVertexStreamsStride(const boost::intrusive_ptr<const glitch::video::CVertexStreams> &);
int save(const glitch::video::CPrimitiveStream &, glitch::io::IWriteFile *, bool);
int save(const boost::intrusive_ptr<const glitch::video::CVertexStreams> &, glitch::io::IWriteFile *, bool);
void save(const boost::intrusive_ptr<const glitch::scene::CMeshBuffer> &, glitch::io::IWriteFile *, bool, unsigned long *, unsigned long *);
boost::intrusive_ptr<glitch::scene::CMeshBuffer> loadMB(glitch::io::IReadFile *, bool, glitch::video::IVideoDriver *);
}}
namespace glitch { namespace core {
glitch::core::stringc randomString(int);
}}

namespace glitch {
namespace os {

template<typename T0>
core::aabbox3d<T0> byteswap(const core::aabbox3d<T0> &box)
{
    return core::aabbox3d<T0>(byteswap(box.MinEdge), byteswap(box.MaxEdge));
}

}
}

template<> template<>
glitch::core::aabbox3df *glitch::memory::Aabbox3dfPoolType::construct(glitch::core::vector3df &min, glitch::core::vector3df &max)
{
    glitch::core::aabbox3df *const box = malloc();
    if (box == 0)
        return box;
    new (box) glitch::core::aabbox3df(min, max);
    return box;
}

namespace glitch {
namespace scene {

namespace {

// the files of a batch mesh archive start with these blocks
struct SHeader {
    char magic[3];
    char endian;
    core::aabbox3df box;
    unsigned int dynamicBatchCount;
    unsigned int batchCount;
    unsigned int segmentCount;
    unsigned int segmentStride;
};

struct SBatchHeader {
    char magic[4];
    unsigned short segmentCount;
    unsigned short staticSegmentCount;
    unsigned short attributeMapSize;
    unsigned short material;
};

const unsigned int VERTEX_ATTRIBUTE_COUNT = 30;


inline unsigned short getPassCount(const video::CMaterialVertexAttributeMap &attributeMap)
{
    const video::CMaterialRenderer *renderer = attributeMap.m_materialRenderer.get();
    unsigned short count = 0;
    for (unsigned char technique = 0; technique != renderer->getTechniqueCount(); ++technique)
        count += renderer->getTechnique(technique).getPassCount();
    return count;
}

}

inline void CBatchMesh::loadSegmentExtraData(void *, io::IReadFile *, bool)
{
}

inline void CBatchMesh::saveSegmentExtraData(const void *, io::IWriteFile *, bool) const
{
}

inline void CBatchMesh::init()
{
}

inline void CBatchMesh::getIndexRange(unsigned int &begin, unsigned int &end, const SSegment *segment) const
{
    begin = segment->m_unk_10;
    end = segment->m_unk_14;
}

inline void CBatchMesh::getSegmentBoundingBox(unsigned int batch, unsigned int index, core::aabbox3df &box) const
{
    const SSegment &segment = getSegment(batch, index);
    m_unk_20[(*segment.m_unk_0)[segment.m_unk_4].m_unk_0].m_referenceCounted->m_unk_8->computeBoundingBox(segment.m_unk_24, segment.m_unk_26, box);
}

inline CBatchMesh::SBatch &CBatchMesh::SBatch::operator=(const SBatch &other)
{
    m_referenceCounted = other.m_referenceCounted;
    m_unk_4 = other.m_unk_4;
    m_unk_8 = other.m_unk_8;
    m_unk_C = other.m_unk_C;
    m_unk_E = other.m_unk_E;
    m_unk_10 = other.m_unk_10;
    return *this;
}

inline bool needsSwap(int endian)
{
    switch (endian) {
    case 0:
        return false;
    case 1:
        return true;
    }
    return false;
}

void CBatchMesh::save(io::IWriteFile *file, video::IVideoDriver *, os::E_ENDIAN endian, bool, bool withStreamingInfo) const
{
    io::CZipWriter zip(file);
    std::vector<unsigned short> unused;

    SHeader header;
    header.magic[0] = 'B';
    header.magic[1] = 'A';
    header.magic[2] = 'T';
    if (isEqualRef(endian, 2))
        endian = os::EE_0;
    header.endian = endian;
    header.dynamicBatchCount = m_unk_68;
    header.batchCount = m_unk_20.size();
    header.segmentCount = m_unk_14.size();
    header.segmentStride = m_unk_70;
    header.box = m_unk_38;
    const bool swap = needsSwap(endian);
    if (swap) {
        header.box = os::byteswap(header.box);
        header.dynamicBatchCount = os::byteswap(header.dynamicBatchCount);
        header.batchCount = os::byteswap(header.batchCount);
        header.segmentCount = os::byteswap(header.segmentCount);
        header.segmentStride = os::byteswap(header.segmentStride);
    }
    zip.addNewFile("header.bin", &header, sizeof(header));

    if (swap) {
        for (unsigned int i = 0; i < m_unk_14.size(); ++i) {
            SSegmentInfo info = m_unk_14[i];
            info.m_unk_0 = os::byteswap(info.m_unk_0);
            info.m_unk_4 = os::byteswap(info.m_unk_4);
            file->write(&info, sizeof(info));
        }
    } else {
        zip.addNewFile("segments_table.bin", &m_unk_14[0], m_unk_14.size() * sizeof(SSegmentInfo));
    }

    io::CMemoryWriteFile streamingInfo(m_unk_14.size() * 2 * sizeof(unsigned int));
    io::CMemoryWriteFile batchInfo(m_unk_20.size() * sizeof(SBatchHeader));
    io::CMemoryWriteFile segmentsInfo(m_unk_14.size() * m_unk_70);
    io::CMemoryWriteFile batchData(m_unk_20.size() * 1000);

    unsigned int position = 0;
    for (unsigned int i = 0; i < m_unk_20.size(); ++i) {
        const SBatch &batch = m_unk_20[i];
        unsigned long vertexStart = 0;
        unsigned long indexStart = 0;
        io::save(batch.m_referenceCounted, &batchData, swap, &vertexStart, &indexStart);
        const unsigned int vertexStride = io::getVertexStreamsStride(batch.m_referenceCounted->m_unk_8);
        unsigned int vertexOffset = position + vertexStart;
        position = vertexOffset + indexStart + batch.m_referenceCounted->m_unk_8->m_data * vertexStride;
        unsigned int indexOffset = position;
        const unsigned int indexDataSize = batch.m_referenceCounted->m_primitiveStream.m_unk_8 * video::getIndexTypeSize(batch.m_referenceCounted->m_primitiveStream.m_unk_14);
        unsigned int indexType = batch.m_referenceCounted->m_primitiveStream.m_unk_14;

        SBatchHeader batchHeader;
        batchHeader.magic[0] = 'A';
        batchHeader.magic[1] = 'B';
        batchHeader.magic[2] = 'A';
        batchHeader.magic[3] = 'T';
        batchHeader.staticSegmentCount = batch.m_unk_10;
        batchHeader.segmentCount = batch.m_unk_E - batch.m_unk_C;
        batchHeader.attributeMapSize = getPassCount(*batch.m_unk_8) * VERTEX_ATTRIBUTE_COUNT;
        if (swap) {
            batchHeader.staticSegmentCount = os::byteswap(batchHeader.staticSegmentCount);
            batchHeader.segmentCount = os::byteswap(batchHeader.segmentCount);
            batchHeader.attributeMapSize = os::byteswap(batchHeader.attributeMapSize);
            batchHeader.material = os::byteswap(batchHeader.material);
        }
        batchInfo.write(&batchHeader, sizeof(batchHeader));

        for (unsigned char technique = 0; batch.m_unk_8->m_materialRenderer->getTechniqueCount() > technique; ++technique) {
            for (unsigned char pass = 0; batch.m_unk_8->m_materialRenderer->getTechnique(technique).getPassCount() > pass; ++pass)
                batchInfo.write(batch.m_unk_8->get(technique, pass)->m_unk_4, VERTEX_ATTRIBUTE_COUNT);
        }

        for (unsigned short j = batch.m_unk_C; j < batch.m_unk_E; ++j) {
            const SSegment *segment = reinterpret_cast<const SSegment *>(&m_unk_8[j * m_unk_70]);
            segment->save(&segmentsInfo, swap);
            saveSegmentExtraData(segment + 1, &segmentsInfo, swap);
            streamingInfo.write(&vertexOffset, sizeof(vertexOffset));
            streamingInfo.write(&indexOffset, sizeof(indexOffset));
            vertexOffset += static_cast<unsigned short>(segment->m_unk_26 - segment->m_unk_24) * vertexStride;
            indexOffset += (segment->m_unk_14 - segment->m_unk_10) * video::getIndexTypeSize(indexType);
        }
        position += indexDataSize;
    }

    if (withStreamingInfo)
        zip.addNewFile("segment_streaming_info.bin", streamingInfo.getBuffer(), streamingInfo.getBufferSize());
    zip.addNewFile("batch_info.bin", batchInfo.getBuffer(), batchInfo.getBufferSize());
    zip.addNewFile("segments_info.bin", segmentsInfo.getBuffer(), segmentsInfo.getBufferSize());
    zip.addNewFile("batch_data.bin", batchData.getBuffer(), batchData.getBufferSize());
}

void CBatchMesh::setBuffer(unsigned int index, const boost::intrusive_ptr<CMeshBuffer> &meshBuffer, const boost::intrusive_ptr<video::CMaterial> &material)
{
    SBatch &batch = m_unk_20[index];
    batch.m_referenceCounted = meshBuffer;
    batch.m_unk_4 = material->clone(core::randomString(14).c_str());
    batch.m_unk_8 = video::CMaterialVertexAttributeMap::allocate(material->m_unk_4, meshBuffer->m_unk_8);
}

int CBatchMesh::addBatch()
{
    const int index = m_unk_20.size();
    m_unk_20.push_back(SBatch(m_unk_14.size()));
    return index;
}

void CBatchMesh::load(io::IReadFile *file, video::IVideoDriver *driver, io::IFileSystem *, collada::CRootSceneNode *rootSceneNode, collada::CColladaFactory *factory)
{
    io::CZipReader zip(file, false, false, 0);

    std::auto_ptr<collada::CColladaDatabase> database;
    bool hasMaterials = false;
    if (io::IReadFile *materials = zip.openFile("materials.bdae")) {
        if (factory)
            database.reset(new collada::CColladaDatabase(materials, factory));
        else
            database.reset(new collada::CColladaDatabase(materials, &collada::CColladaDatabase::DefaultFactory));
        materials->drop();
        hasMaterials = true;
    }

    io::IReadFile *headerFile = zip.openFile("header.bin");
    SHeader header;
    headerFile->read(&header, sizeof(header));
    headerFile->drop();
    const bool swap = header.endian == 1;
    if (swap) {
        header.box = os::byteswap(header.box);
        header.dynamicBatchCount = os::byteswap(header.dynamicBatchCount);
        header.batchCount = os::byteswap(header.batchCount);
        header.segmentCount = os::byteswap(header.segmentCount);
        header.segmentStride = os::byteswap(header.segmentStride);
    }
    m_unk_38 = header.box;
    m_unk_68 = header.dynamicBatchCount;
    m_unk_74 = false;

    io::IReadFile *segmentsTable = zip.openFile("segments_table.bin");
    if (swap) {
        for (unsigned int i = 0; i < header.segmentCount; ++i) {
            SSegmentInfo info;
            segmentsTable->read(&info, sizeof(info));
            info.m_unk_0 = os::byteswap(info.m_unk_0);
            info.m_unk_4 = os::byteswap(info.m_unk_4);
            m_unk_14.push_back(info);
        }
    } else {
        m_unk_14.resize(header.segmentCount);
        segmentsTable->read(&m_unk_14[0], header.segmentCount * sizeof(SSegmentInfo));
    }
    segmentsTable->drop();
    m_unk_8.resize(m_unk_70 * header.segmentCount);

    io::IReadFile *batchInfo = zip.openFile("batch_info.bin");
    io::IReadFile *segmentsInfo = zip.openFile("segments_info.bin");
    io::IReadFile *batchData = zip.openFile("batch_data.bin");
    for (unsigned int i = 0; i < header.batchCount; ++i) {
        SBatchHeader batchHeader;
        batchInfo->read(&batchHeader, sizeof(batchHeader));
        if (swap) {
            batchHeader.staticSegmentCount = os::byteswap(batchHeader.staticSegmentCount);
            batchHeader.segmentCount = os::byteswap(batchHeader.segmentCount);
            batchHeader.attributeMapSize = os::byteswap(batchHeader.attributeMapSize);
            batchHeader.material = os::byteswap(batchHeader.material);
        }
        SBatch batch;
        batch.m_unk_10 = batchHeader.staticSegmentCount;
        m_unk_74 = true;
        if (hasMaterials)
            batch.m_unk_4 = database->constructMaterial(driver, batchHeader.material, rootSceneNode);

        batch.m_unk_8 = video::CMaterialVertexAttributeMap::allocate(batch.m_unk_4->m_unk_4);
        for (unsigned char technique = 0; isGreaterRef(batch.m_unk_8->m_materialRenderer->getTechniqueCount(), technique); ++technique) {
            for (unsigned char pass = 0; batch.m_unk_8->m_materialRenderer->getTechnique(technique).getPassCount() > pass; ++pass) {
                batch.m_unk_8->set(technique, pass, new video::CVertexAttributeMap(0));
                for (unsigned int j = 0; j != VERTEX_ATTRIBUTE_COUNT; ++j) {
                    unsigned char stream;
                    batchInfo->read(&stream, 1);
                    batch.m_unk_8->get(technique, pass)->m_unk_4[j] = stream;
                }
            }
        }

        if (batchHeader.segmentCount) {
            SSegment first;
            first.load(segmentsInfo, swap);
            first.m_unk_0 = &m_unk_14;
            first.m_meshBuffer = 0;
            const unsigned int firstSegment = first.m_unk_4;
            batch.m_unk_C = firstSegment;
            unsigned char *data = &m_unk_8[firstSegment * m_unk_70];
            reinterpret_cast<SSegment *>(data)->clone(first);
            loadSegmentExtraData(data + sizeof(SSegment), segmentsInfo, swap);
            data += m_unk_70;
            for (unsigned int j = 1; j < batchHeader.segmentCount; ++j, data += m_unk_70) {
                SSegment *segment = reinterpret_cast<SSegment *>(data);
                segment->load(segmentsInfo, swap);
                segment->m_unk_0 = &m_unk_14;
                segment->m_meshBuffer = 0;
                loadSegmentExtraData(data + sizeof(SSegment), segmentsInfo, swap);
            }
        }
        batch.m_unk_E = batch.m_unk_C + batchHeader.segmentCount;
        batch.m_referenceCounted = io::loadMB(batchData, swap, driver);
        m_unk_20.push_back(batch);
    }
    batchInfo->drop();
    segmentsInfo->drop();
    batchData->drop();
}

// Puts the opaque batches first. In every batch the segments without a source buffer go to the front, together with their vertices
// and indices: only they are drawn from the common buffer.
int CBatchMesh::sort(const video::IVideoDriver *driver)
{
    typedef std::vector<unsigned int, core::SProcessBufferAllocator<unsigned int> > IndexList;
    const CBatchMesh *const self = this; // for reading only

    m_unk_68 = 0;
    m_unk_74 = true;
    IndexList order(m_unk_20.size());
    order.resize(m_unk_20.size());
    const int opaqueCount = sortBatches(driver, &order[0]);

    unsigned int staticCount = 0;
    const unsigned int batchCount = order.size();
    for (unsigned int i = 0; i != batchCount; ++i) {
        const unsigned int count = self->m_unk_20[i].getSegmentCount();
        m_unk_20[i].m_unk_10 = 0;

        IndexList oldIndices;
        std::vector<SSegment *, core::SAllocator<SSegment *> > segments;
        oldIndices.reserve(count);
        segments.reserve(count);
        for (unsigned int j = 0; j < count; ++j) {
            segments.push_back(&getSegment(i, j));
            oldIndices.push_back(j);
        }

        unsigned int front = count;
        for (unsigned int j = 0; j != count; ++j) {
            if (getSegment(i, j).m_meshBuffer)
                --front;
        }
        const unsigned int batchStaticCount = front;
        m_unk_20[i].m_unk_10 = batchStaticCount;

        if (batchStaticCount && batchStaticCount < count) {
            unsigned int movedVertexCount = 0;
            unsigned int movedIndexCount = 0;
            unsigned short vertexStart = 0;
            unsigned int indexStart = 0;
            unsigned int end = count;
            unsigned int position = 0;
            unsigned int movedVertexSize = 0;
            unsigned int movedIndex = 0;
            while (position < end) {
                const SSegment &segment = self->getSegment(i, position);
                if (segment.m_meshBuffer) {
                    --end;
                    movedVertexCount += segment.m_unk_26 - segment.m_unk_24;
                    movedIndexCount += segment.m_unk_14 - segment.m_unk_10;
                    const SSegment moved = segment;
                    const unsigned int movedIndex = oldIndices[position];
                    for (unsigned int j = position; j < count - 1; ++j) {
                        SSegment &dst = getSegment(i, j);
                        dst = getSegment(i, j + 1);
                        oldIndices[j] = oldIndices[j + 1];
                    }
                    getSegment(i, count - 1) = moved;
                    oldIndices[count - 1] = movedIndex;
                } else {
                    vertexStart += segment.m_unk_26 - segment.m_unk_24;
                    indexStart += segment.m_unk_14 - segment.m_unk_10;
                    ++position;
                }
            }

            ++m_unk_68;
            m_unk_20[i].m_referenceCounted->m_unk_28 = true;
            const unsigned short stride = m_unk_20[i].m_referenceCounted->m_unk_8->getStreams()->m_unk_E;
            core::SScopedProcessArray<char> movedVertices(movedVertexCount * stride);
            core::SScopedProcessArray<unsigned short> movedIndices(movedIndexCount);
            video::detail::SMapBufferBase<video::E_BUFFER_MAP_ACCESS, video::EBMA_4> vertexMap(m_unk_20[i].m_referenceCounted->m_unk_8->getStreams()->m_unk_0, video::EBMA_5);
            char *const vertices = reinterpret_cast<char *>(vertexMap.m_vertex);
            video::CPrimitiveStream::SMapBuffer<unsigned short> indexMap(m_unk_20[i].m_referenceCounted->m_primitiveStream, video::EBMA_5);
            unsigned short *const indices = indexMap.m_unk_4;

            for (unsigned int j = end; j < count; ++j) {
                SSegment &segment = getSegment(i, j);
                const unsigned short vertexCount = segment.m_unk_26 - segment.m_unk_24;
                const unsigned int size = vertexCount * stride;
                memcpy(movedVertices.get() + movedVertexSize, vertices + segment.m_unk_24 * stride, size);
                movedVertexSize += size;
                const unsigned short oldVertexStart = segment.m_unk_24;
                segment.m_unk_26 = segment.m_unk_26 - oldVertexStart + vertexStart;
                segment.m_unk_28 = segment.m_unk_28 - oldVertexStart + vertexStart;
                segment.m_unk_24 = vertexStart;
                const unsigned int indexCount = segment.m_unk_14 - segment.m_unk_10;
                const unsigned short *source = indices + segment.m_unk_10;
                unsigned short *target = movedIndices.get() + movedIndex;
                for (unsigned short *const targetEnd = target + indexCount; target != targetEnd; ++target, ++source)
                    *target = *source - oldVertexStart + vertexStart;
                movedIndex += indexCount;
                segment.m_unk_14 += indexStart - segment.m_unk_10;
                segment.m_unk_18 += indexStart - segment.m_unk_10;
                segment.m_unk_10 = indexStart;
                indexStart += indexCount;
                vertexStart += vertexCount;
            }

            unsigned short staticVertexStart = 0;
            unsigned int staticIndexStart = 0;
            for (unsigned int j = 0; j != end; ++j) {
                SSegment &segment = getSegment(i, j);
                const unsigned short vertexCount = segment.m_unk_26 - segment.m_unk_24;
                memmove(vertices + stride * staticVertexStart, vertices + segment.m_unk_24 * stride, vertexCount * stride);
                const unsigned short oldVertexStart = segment.m_unk_24;
                const int offset = static_cast<int>(staticVertexStart) - static_cast<int>(oldVertexStart);
                segment.m_unk_26 = segment.m_unk_26 - oldVertexStart + staticVertexStart;
                segment.m_unk_28 = segment.m_unk_28 - oldVertexStart + staticVertexStart;
                segment.m_unk_24 = staticVertexStart;
                const unsigned int indexCount = segment.m_unk_14 - segment.m_unk_10;
                const unsigned short *source = indices + segment.m_unk_10;
                unsigned short *target = indices + staticIndexStart;
                for (unsigned short *const targetEnd = target + indexCount; target != targetEnd; ++target, ++source)
                    *target = static_cast<unsigned short>(offset + *source);
                segment.m_unk_14 += staticIndexStart - segment.m_unk_10;
                segment.m_unk_18 += staticIndexStart - segment.m_unk_10;
                segment.m_unk_10 = staticIndexStart;
                staticIndexStart += indexCount;
                staticVertexStart += vertexCount;
            }

            memcpy(vertices + staticVertexStart * stride, movedVertices.get(), movedVertexCount * stride);
            memcpy(indices + staticIndexStart, movedIndices.get(), movedIndexCount * sizeof(unsigned short));
        } else if (!batchStaticCount) {
            ++m_unk_68;
            m_unk_20[i].m_referenceCounted->m_unk_28 = true;
        }

        for (unsigned int j = 0; j != count; ++j) {
            const SSegment *segment = segments[j];
            const_cast<SSegmentInfo &>((*segment->m_unk_0)[segment->m_unk_4]).m_unk_0 = i;
            const_cast<SSegmentInfo &>((*segment->m_unk_0)[segment->m_unk_4]).m_unk_4 = j;
            if (segment->m_meshBuffer) {
                video::CDriverBinding *binding = segment->m_meshBuffer->m_unk_24;
                binding->m_unk_18 = this;
                binding->m_unk_1C = segment->m_unk_4;
            }
        }
        staticCount += batchStaticCount;
    }

    m_unk_2C.resize(staticCount);
    core::aabbox3df *box = &m_unk_2C[0];
    const unsigned int stride = m_unk_70;
    unsigned char *const end = &*m_unk_8.end();
    for (unsigned char *data = &m_unk_8[0]; data != end; data += stride) {
        SSegment &segment = *reinterpret_cast<SSegment *>(data);
        if (!segment.m_meshBuffer) {
            segment.setBoundingBox(box);
            ++box;
        }
    }
    return opaqueCount;
}

int CBatchMesh::sortBatches(const video::IVideoDriver *, unsigned int *order)
{
    unsigned int i = 0;
    unsigned int count = m_unk_20.size();
    for (unsigned int i = 0; i < count; ++i)
        order[i] = i;
    i = 0;
    while (i < count) {
        if (m_unk_20[i].m_unk_4->getBlendEnable()) {
            --count;
            std::swap(m_unk_20[count], m_unk_20[i]);
            std::swap(order[count], order[i]);
        } else {
            ++i;
        }
    }
    return count;
}


void CBatchMesh::setMaterial(unsigned int index, const boost::intrusive_ptr<video::CMaterial> &material, const boost::intrusive_ptr<video::CMaterialVertexAttributeMap> &attributeMap)
{
    if (index < m_unk_20.size()) {
        m_unk_20[index].m_unk_4 = material;
        m_unk_20[index].m_unk_8 = attributeMap;
    }
}

CBatchMesh::~CBatchMesh()
{
}

void CBatchMesh::SSegment::load(io::IReadFile *file, bool swap)
{
    file->read(&m_unk_4, sizeof(m_unk_4));
    core::aabbox3df *box = memory::Aabbox3dfPool.construct();
    m_unk_21 = true;
    file->read(box, sizeof(*box));
    m_unk_C = box;
    file->read(&m_unk_10, sizeof(m_unk_10));
    file->read(&m_unk_14, sizeof(m_unk_14));
    file->read(&m_unk_18, sizeof(m_unk_18));
    file->read(&m_unk_20, sizeof(m_unk_20));
    file->read(&m_unk_22, sizeof(m_unk_22));
    file->read(&m_unk_24, sizeof(m_unk_24));
    file->read(&m_unk_26, sizeof(m_unk_26));
    file->read(&m_unk_28, sizeof(m_unk_28));
    if (swap) {
        m_unk_4 = os::byteswap(m_unk_4);
        *box = os::byteswap(*box);
        m_unk_10 = os::byteswap(m_unk_10);
        m_unk_14 = os::byteswap(m_unk_14);
        m_unk_18 = os::byteswap(m_unk_18);
        m_unk_22 = os::byteswap(m_unk_22);
        m_unk_24 = os::byteswap(m_unk_24);
        m_unk_26 = os::byteswap(m_unk_26);
        m_unk_28 = os::byteswap(m_unk_28);
    }
}

void CBatchMesh::SSegment::clone(const SSegment &other)
{
    m_unk_0 = other.m_unk_0;
    m_unk_4 = other.m_unk_4;
    m_meshBuffer = other.m_meshBuffer;
    if (other.m_unk_21) {
        core::aabbox3df *box = memory::Aabbox3dfPool.construct();
        *box = *other.m_unk_C;
        m_unk_C = box;
    } else {
        m_unk_C = other.m_unk_C;
    }
    m_unk_10 = other.m_unk_10;
    m_unk_14 = other.m_unk_14;
    m_unk_18 = other.m_unk_18;
    m_unk_1C = other.m_unk_1C;
    m_unk_20 = other.m_unk_20;
    m_unk_21 = other.m_unk_21;
    m_unk_22 = other.m_unk_22;
    m_unk_24 = other.m_unk_24;
    m_unk_26 = other.m_unk_26;
    m_unk_28 = other.m_unk_28;
}

void CBatchMesh::initStaticSegmentBoundingBoxes()
{
    const unsigned int batchCount = m_unk_20.size();
    for (unsigned int i = 0; i != batchCount; ++i) {
        const unsigned int staticCount = m_unk_20[i].m_unk_10;
        for (unsigned int j = 0; j != staticCount; ++j) {
            core::aabbox3df box;
            getSegmentBoundingBox(i, j, box);
            SSegment &segment = getSegment(i, j);
            if (!segment.m_unk_C) {
                segment.m_unk_C = memory::Aabbox3dfPool.construct(box.MinEdge, box.MaxEdge);
                segment.m_unk_21 = true;
            } else {
                *const_cast<core::aabbox3df *>(segment.m_unk_C) = box;
            }
        }
    }
}

typedef std::vector<unsigned char, glitch::core::SAllocator<unsigned char> > SegmentData;

static void appendSegment(SegmentData &data, const unsigned char *segment, const int &stride)
{
    const unsigned int offset = data.size();
    data.resize(offset + stride);
    memcpy(&data[offset], segment, stride);
}

int CBatchMesh::addSegment(unsigned short vertexCount, unsigned int indexCount, short priority)
{
    const int batchIndex = m_unk_20.size() - 1;
    SBatch &batch = m_unk_20[batchIndex];
    const int batchSegmentCount = batch.m_unk_E - batch.m_unk_C;
    unsigned short vertexStart;
    int indexStart;
    if (batchSegmentCount == 0) {
        vertexStart = 0;
        indexStart = 0;
    } else {
        const SSegment &previous = getSegment(batch.m_unk_E - 1);
        vertexStart = previous.m_unk_26;
        indexStart = previous.m_unk_14;
    }
    ++batch.m_unk_E;
    SSegmentInfo info;
    info.m_unk_0 = batchIndex;
    info.m_unk_4 = batchSegmentCount;
    const unsigned int index = m_unk_8.size() / static_cast<unsigned int>(m_unk_70);
    std::vector<SSegmentInfo, core::SAllocator<SSegmentInfo> > *const infos = &m_unk_14;
    infos->push_back(info);
    const SSegment segment(infos, index, vertexStart, vertexStart + vertexCount, indexStart, indexStart + indexCount, priority);
    appendSegment(m_unk_8, reinterpret_cast<const unsigned char *>(&segment), m_unk_70);
    return index;
}

boost::intrusive_ptr<video::CMaterial> CBatchMesh::getMaterial(unsigned int index) const
{
    return m_unk_20[index].m_unk_4;
}

boost::intrusive_ptr<video::CMaterialVertexAttributeMap> CBatchMesh::getMaterialVertexAttributeMap(unsigned int index) const
{
    return m_unk_20[index].m_unk_8;
}

unsigned int CBatchMesh::getMeshBufferCount() const
{
    return m_unk_20.size();
}

const core::aabbox3df &CBatchMesh::getBoundingBox() const
{
    if (m_unk_74 || (m_unk_68 && m_unk_6C != os::Timer::TickCount))
        updateBoundingBox();
    return m_unk_50;
}

void CBatchMesh::updateBoundingBox() const
{
    CBatchMesh *self = const_cast<CBatchMesh *>(this);
    const unsigned int batchCount = m_unk_20.size();
    if (m_unk_74) {
        bool firstBatch = true;
        for (unsigned int i = 0; i != batchCount; ++i) {
            const SBatch &batch = m_unk_20[i];
            core::aabbox3df batchBox;
            bool firstSegment = true;
            const unsigned int staticCount = batch.m_unk_10;
            for (unsigned int j = 0; j != staticCount; ++j) {
                core::aabbox3df box;
                getSegmentBoundingBox(i, j, box);
                if (firstSegment)
                    batchBox = box;
                else
                    batchBox.addInternalBox(box);
                firstSegment = false;
            }
            if (firstBatch)
                self->m_unk_38 = batchBox;
            else
                self->m_unk_38.addInternalBox(batchBox);
            firstBatch = false;
        }
        self->m_unk_50 = m_unk_38;
        self->m_unk_6C = os::Timer::TickCount;
        self->m_unk_74 = false;
    }

    if (m_unk_68) {
        bool first = true;
        if (static_cast<unsigned int>(m_unk_68) < batchCount) {
            self->m_unk_50 = m_unk_38;
            first = false;
        }
        core::aabbox3df box;
        box.MaxEdge.set(-FLT_MAX, -FLT_MAX, -FLT_MAX);
        box.MinEdge.set(FLT_MAX, FLT_MAX, FLT_MAX);
        unsigned int i = 0;
        for (int remaining = m_unk_68; remaining; --remaining, ++i) {
            const SBatch &batch = m_unk_20[i];
            unsigned int j = batch.m_unk_10;
            const unsigned int count = batch.m_unk_E - batch.m_unk_C;
            if (j < count) {
                for (; j < count; ++j)
                    box.addInternalBox(*getSegment(i, j).m_unk_C);
                if (first) {
                    self->m_unk_50 = box;
                    first = false;
                } else {
                    self->m_unk_50.addInternalBox(box);
                }
            }
        }
        self->m_unk_6C = os::Timer::TickCount;
    }
}

void CBatchMesh::SSegment::save(io::IWriteFile *file, bool swap) const
{
    if (swap) {
        unsigned int number = m_unk_4;
        number = os::byteswap(number);
        file->write(&number, sizeof(number));
        const core::aabbox3df box = os::byteswap(*m_unk_C);
        file->write(&box, sizeof(box));
        number = os::byteswap(m_unk_10);
        file->write(&number, sizeof(number));
        number = os::byteswap(m_unk_14);
        file->write(&number, sizeof(number));
        number = os::byteswap(m_unk_18);
        file->write(&number, sizeof(number));
        const bool visible = m_unk_20;
        file->write(&visible, sizeof(visible));
        const unsigned short priority = os::byteswap(m_unk_22);
        file->write(&priority, sizeof(priority));
        unsigned short vertex = os::byteswap(m_unk_24);
        file->write(&vertex, sizeof(vertex));
        vertex = os::byteswap(m_unk_26);
        file->write(&vertex, sizeof(vertex));
        vertex = os::byteswap(m_unk_28);
        file->write(&vertex, sizeof(vertex));
    } else {
        file->write(&m_unk_4, sizeof(m_unk_4));
        file->write(m_unk_C, sizeof(*m_unk_C));
        file->write(&m_unk_10, sizeof(m_unk_10));
        file->write(&m_unk_14, sizeof(m_unk_14));
        file->write(&m_unk_18, sizeof(m_unk_18));
        file->write(&m_unk_20, sizeof(m_unk_20));
        file->write(&m_unk_22, sizeof(m_unk_22));
        file->write(&m_unk_24, sizeof(m_unk_24));
        file->write(&m_unk_26, sizeof(m_unk_26));
        file->write(&m_unk_28, sizeof(m_unk_28));
    }
}

boost::intrusive_ptr<IMesh> CBatchMesh::clone() const
{
    return 0;
}

boost::intrusive_ptr<CMeshBuffer> CBatchMesh::getMeshBuffer(unsigned int index) const
{
    return m_unk_20[index].m_referenceCounted;
}

void CBatchMesh::setBoundingBox(const core::aabbox3df &box)
{
    m_unk_6C = os::Timer::TickCount;
    m_unk_50 = box;
}

CBatchMesh::CBatchMesh()
    : m_unk_68(0), m_unk_6C(-1), m_unk_70(sizeof(SSegment)), m_unk_74(true), m_unk_78(0)
{
}

}
}
