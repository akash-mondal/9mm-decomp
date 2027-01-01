// Dungeon Hunter 2 reconstruction: github.com/AdamCelermajer/DH_sc
#include "glitch/video/CBatchDriver.h"
#include "glitch/core/CKdTree.h"
#include "glitch/scene/CAppendMeshBuffer.h"
#include "glitch/scene/CMeshBuffer.h"
#include "glitch/scene/ISegmentCompileCallback.h"
#include "glitch/scene/ISplitSegmentChoiceCallback.h"
#include "glitch/video/CDriverBinding.h"
#include "glitch/video/CPrimitiveStream.h"
#include "glitch/video/CVertexAttributeMap.h"
#include "glitch/video/CVertexStreams.h"
#include "glitch/video/IBatchBaker.h"
#include "functions.h"
#include "globals.h"
#include <boost/functional/hash.hpp>
#include <cfloat>
#include <climits>
#include <map>
#include <sstream>

namespace glitch {

typedef std::pair<unsigned int, core::aabbox3df> TriangleBox;
typedef std::vector<TriangleBox, core::SAllocator<TriangleBox> > TriangleBoxVector;

bool operator==(const TriangleBox &a, const TriangleBox &b)
{
    return a.first == b.first && a.second == b.second;
}

namespace video {

enum { TRIANGLE_CORNERS = 3, DRIVER_FEATURE_COUNT = 25, OPTION_BATCHING = 0x100 };

typedef std::map<unsigned long, std::vector<unsigned int> > ClusterMap;

void CBatchDriver::draw(const boost::intrusive_ptr<const CVertexStreams> &streams, const CPrimitiveStream &primitives, CDriverBinding **, const boost::intrusive_ptr<const scene::CMeshBuffer> &meshBuffer)
{
    thisAppendBatch(streams, primitives, meshBuffer);
}

CBatchDriver::~CBatchDriver()
{
}

// True when all attributes of a vertex lie together in one buffer
static inline bool isInterleaved(const boost::intrusive_ptr<const CVertexStreams> &streams, int &firstOffset)
{
    int minOffset = INT_MAX;
    int lastOffset = -INT_MAX;
    const SVertexStream *last = 0;
    const SVertexStream *stream = streams->getStreams();
    const unsigned short stride = stream->m_unk_E;
    for (; stream != streams->getStreamsEnd(); ++stream) {
        if (stride != stream->m_unk_E) {
            firstOffset = 0;
            return false;
        }
        const int offset = stream->m_unk_4;
        minOffset = std::min(minOffset, offset);
        if (lastOffset < stream->m_unk_4) {
            lastOffset = stream->m_unk_4;
            last = stream;
        }
    }
    firstOffset = minOffset;
    return stride >= detail::SVertexAttributeTypeInspection::ValueTypeSize[last->m_unk_A] * last->m_unk_C - firstOffset + lastOffset;
}

bool CBatchDriver::thisAppendBatch(const boost::intrusive_ptr<const CVertexStreams> &streams, const CPrimitiveStream &primitives, const boost::intrusive_ptr<const scene::CMeshBuffer> &meshBuffer)
{
    ClusterMap clusters;

    bool split = true;
    if (m_splitSegmentChoiceCallback) {
        m_compileInfo.m_vertexStreams = streams;
        m_compileInfo.m_primitiveStream = &primitives;
        m_compileInfo.m_meshBuffer = meshBuffer;
        split = (*m_splitSegmentChoiceCallback)(0, 0, m_compileInfo);
    }

    if (split && (((m_unk_228.X != 0.0f || m_unk_228.Y != 0.0f || m_unk_228.Z != 0.0f) && !m_unk_238) || (m_unk_234 != 0 && m_unk_238))) {
        core::aabbox3df boundingBox;
        boundingBox.MaxEdge.set(-FLT_MAX, -FLT_MAX, -FLT_MAX);
        boundingBox.MinEdge.set(FLT_MAX, FLT_MAX, FLT_MAX);
        const int stride = streams->getStreams()[0].m_unk_E;
        const unsigned short *index = reinterpret_cast<const unsigned short *>(reinterpret_cast<const unsigned char *>(static_cast<const IBuffer *>(primitives.m_buffer.get())->map(static_cast<E_BUFFER_READ_MAP_ACCESS>(1))) + primitives.m_unk_4);
        const unsigned char *positions = reinterpret_cast<const unsigned char *>(static_cast<const IBuffer *>(streams->getStreams()[0].m_unk_0.get())->map(static_cast<E_BUFFER_READ_MAP_ACCESS>(1))) + streams->getStreams()[0].m_unk_4;

        TriangleBoxVector boxes(primitives.getPrimitiveCount());
        for (unsigned int i = 0; i < primitives.getPrimitiveCount(); ++i) {
            core::aabbox3df box;
            box.MaxEdge.set(-FLT_MAX, -FLT_MAX, -FLT_MAX);
            box.MinEdge.set(FLT_MAX, FLT_MAX, FLT_MAX);
            box.addInternalPoint(*reinterpret_cast<const core::vector3df *>(positions + *index++ * stride));
            box.addInternalPoint(*reinterpret_cast<const core::vector3df *>(positions + *index++ * stride));
            box.addInternalPoint(*reinterpret_cast<const core::vector3df *>(positions + *index++ * stride));
            boundingBox.addInternalBox(box);
            boxes[i].first = i;
            boxes[i].second = box;
        }
        primitives.m_buffer->unmap();
        streams->getStreams()[0].unmap();

        if (m_unk_238) {
            const unsigned int vertexCount = primitives.m_unk_10 - primitives.m_unk_C;
            const unsigned int clusterCount = stride * vertexCount / m_unk_234;
            if (clusterCount > 1)
                kdTreeClustering(clusters, boxes, vertexCount / clusterCount, boundingBox);
        } else {
            spatialGridClustering(clusters, boxes, m_unk_228);
        }
    }

    typedef std::pair<boost::intrusive_ptr<const CVertexStreams>, CPrimitiveStream> Part;
    std::vector<Part> parts;
    if (clusters.size() > 1) {
        int firstOffset;
        const bool interleaved = isInterleaved(streams, firstOffset);
        for (ClusterMap::const_iterator it = clusters.begin(); it != clusters.end(); ++it) {
            boost::intrusive_ptr<IBuffer> vertexBuffer;
            boost::intrusive_ptr<CVertexStreams> partStreams;
            const std::vector<unsigned int> &triangles = it->second;
            if (!interleaved) {
                int vertexSize = 0;
                const SVertexStream *firstStream = streams->getStreams();
                for (const SVertexStream *source = firstStream; source != streams->getStreamsEnd(); ++source) {
                    SVertexStream stream = *source;
                    stream.m_unk_4 = vertexSize;
                    const unsigned char valueSize = detail::SVertexAttributeTypeInspection::ValueTypeSize[stream.m_unk_A];
                    const unsigned short valueCount = stream.m_unk_C;
                    partStreams->setStream(partStreams->getStreams() + (source - firstStream), stream, 0, false);
                    vertexSize += valueSize * valueCount;
                }
                const unsigned int size = triangles.size() * TRIANGLE_CORNERS * vertexSize;
                vertexBuffer = createBuffer(static_cast<E_BUFFER_TYPE>(0), EBU_4, size, new char[size], true);
                unsigned int index = 0;
                for (SVertexStream *stream = partStreams->getStreams(); stream != partStreams->getStreamsEnd(); ++stream) {
                    stream->m_unk_E = vertexSize;
                    partStreams->setStreamBuffer(partStreams->getStreams() + index++, vertexBuffer, false);
                }
            } else {
                const unsigned int size = streams->getStreams()[0].m_unk_E * TRIANGLE_CORNERS * triangles.size();
                vertexBuffer = createBuffer(static_cast<E_BUFFER_TYPE>(0), EBU_4, size, new char[size], true);
                partStreams = streams->clone();
                for (SVertexStream *stream = partStreams->getStreams(); stream != partStreams->getStreamsEnd(); ++stream) {
                    partStreams->setStreamBuffer(stream, vertexBuffer, false);
                    if (firstOffset != 0)
                        stream->m_unk_4 -= firstOffset;
                }
            }

            const unsigned int indexSize = triangles.size() * TRIANGLE_CORNERS * sizeof(unsigned short);
            boost::intrusive_ptr<IBuffer> indexBuffer;
            std::map<unsigned short, unsigned short> newIndices;
            boost::intrusive_ptr<IBuffer> created = createBuffer(static_cast<E_BUFFER_TYPE>(1), EBU_4, indexSize, new char[indexSize], true);
            indexBuffer.swap(created);
            unsigned short *targetIndex = reinterpret_cast<unsigned short *>(const_cast<Vertex *>(indexBuffer->map(EBMA_4)));
            unsigned char *targetVertex = reinterpret_cast<unsigned char *>(const_cast<Vertex *>(vertexBuffer->map(EBMA_4)));
            const unsigned char *sourceVertices = 0;
            if (interleaved)
                sourceVertices = reinterpret_cast<const unsigned char *>(static_cast<const IBuffer *>(streams->getStreams()[0].m_unk_0.get())->map(static_cast<E_BUFFER_READ_MAP_ACCESS>(1))) + firstOffset;
            const unsigned short *sourceIndices = reinterpret_cast<const unsigned short *>(reinterpret_cast<const unsigned char *>(static_cast<const IBuffer *>(primitives.m_buffer.get())->map(static_cast<E_BUFFER_READ_MAP_ACCESS>(1))) + primitives.m_unk_4);

            unsigned short nextIndex = 0;
            unsigned int vertexCount = 0;
            for (std::vector<unsigned int>::const_iterator triangle = triangles.begin(); triangle != triangles.end(); ++triangle) {
                for (int corner = 0; corner < TRIANGLE_CORNERS; ++corner) {
                    const unsigned short sourceIndex = sourceIndices[*triangle * TRIANGLE_CORNERS + corner];
                    std::map<unsigned short, unsigned short>::iterator known = newIndices.find(sourceIndex);
                    if (known == newIndices.end()) {
                        newIndices[sourceIndex] = nextIndex;
                        copyVertex(sourceIndex, streams, partStreams, sourceVertices, targetVertex, interleaved);
                        ++vertexCount;
                        *targetIndex++ = nextIndex++;
                    } else {
                        *targetIndex++ = known->second;
                    }
                }
            }
            indexBuffer->unmap();
            vertexBuffer->unmap();
            primitives.m_buffer->unmap();
            if (interleaved)
                streams->getStreams()[0].unmap();
            partStreams->m_data = vertexCount;

            boost::intrusive_ptr<IBuffer> partIndices = indexBuffer;
            const unsigned int partIndexCount = triangles.size() * TRIANGLE_CORNERS;
            Part part;
            part.first = partStreams;
            part.second.m_buffer = partIndices;
            part.second.m_unk_4 = 0;
            part.second.m_unk_8 = partIndexCount;
            part.second.m_unk_C = 0;
            part.second.m_unk_10 = vertexCount;
            part.second.m_unk_14 = 1;
            part.second.m_unk_16 = 6;
            parts.push_back(part);
        }
    } else {
        Part part;
        part.first = streams;
        part.second = primitives;
        parts.push_back(part);
    }

    m_appendMeshBuffer->beginAppend();
    for (std::vector<Part>::iterator part = parts.begin(); part != parts.end(); ++part) {
        const int primitiveType = part->second.m_unk_16;
        if (primitiveType > 3 && part->second.m_unk_14 == 1) {
            const CPrimitiveStream &partPrimitives = part->second;
            if (!m_appendMeshBuffer->hasEnoughSpace(partPrimitives.getVertexCount(), partPrimitives.getPrimitiveCount() * TRIANGLE_CORNERS))
                flush();

            const CVertexStreams *partStreams = part->first.get();
            const unsigned char *attributeMap;
            if (!m_unk_C0)
                attributeMap = makeDefaultAttributeMap(partStreams, DefaultAttribMap);
            else
                attributeMap = (*m_unk_C0)->m_unk_4;
            m_referenceCounted->bake(part->first, partPrimitives, m_unk_104, m_unk_10C, attributeMap, m_appendMeshBuffer->m_unk_8, m_appendMeshBuffer->m_primitiveStream,
                m_unk_FC.get(), m_referenceCounted->getVertexAttributeMap()->m_unk_4, this, partPrimitives.m_unk_C, partPrimitives.m_unk_10, 0, partPrimitives.getPrimitiveCount(),
                m_appendMeshBuffer->m_unk_30 / m_appendMeshBuffer->m_unk_3C, m_appendMeshBuffer->m_unk_38 / m_appendMeshBuffer->m_unk_40 / 3, 0xffffffff);

            m_appendMeshBuffer->setVertexCount(static_cast<unsigned short>(partPrimitives.m_unk_10 - partPrimitives.m_unk_C) + static_cast<unsigned short>(m_appendMeshBuffer->m_unk_30 / m_appendMeshBuffer->m_unk_3C));
            const unsigned int partIndexCount = partPrimitives.getPrimitiveCount() * TRIANGLE_CORNERS;
            m_appendMeshBuffer->setIndexCount(partIndexCount + m_appendMeshBuffer->m_unk_38 / m_appendMeshBuffer->m_unk_40 / TRIANGLE_CORNERS * TRIANGLE_CORNERS);

            if (m_unk_210) {
                m_compileInfo.m_vertexStreams = part->first;
                m_compileInfo.m_primitiveStream = &partPrimitives;
                m_compileInfo.m_meshBuffer = meshBuffer;
                (*m_unk_210)(0, 0, m_compileInfo);
            }
        }
    }
    return false;
}

// Groups triangles that lie near each other, starting from the outside
void kdTreeClustering(ClusterMap &clusters, const TriangleBoxVector &boxes, unsigned int clusterVertexCount, const core::aabbox3df &boundingBox)
{
    unsigned int clusterCount = boxes.size() * TRIANGLE_CORNERS / clusterVertexCount;
    int depth = -1;
    while (clusterCount != 0) {
        clusterCount >>= 1;
        ++depth;
    }

    core::CKdTree<TriangleBox> tree(boundingBox, depth + 1);
    for (unsigned int i = 0; i < boxes.size(); ++i)
        tree.addElem(boxes[i]);

    TriangleBoxVector neighbours;
    const unsigned int clusterSize = clusterVertexCount / TRIANGLE_CORNERS;
    unsigned int cluster = 0;
    while (tree.m_count != 0) {
        neighbours.clear();
        const TriangleBox start = tree.findFarthestElem();
        tree.removeElem(start);
        tree.findKNearest(clusterSize, start, neighbours);

        std::vector<unsigned int> &triangles = clusters[cluster++];
        triangles.push_back(start.first);
        for (unsigned int i = 0; i < neighbours.size(); ++i) {
            tree.removeElem(neighbours[i]);
            triangles.push_back(neighbours[i].first);
        }
    }
}

}

float distanceKdTree(const TriangleBox &element, const core::aabbox3df &box)
{
    return element.second.getCenter().getDistanceFromSQ(box.getCenter());
}

float distanceKdTree(const TriangleBox &a, const TriangleBox &b)
{
    return a.second.getCenter().getDistanceFromSQ(b.second.getCenter());
}

namespace video {

void spatialGridClustering(ClusterMap &clusters, const TriangleBoxVector &boxes, const core::vector3df &cellSize)
{
    std::ostringstream text;
    for (unsigned int i = 0; i < boxes.size(); ++i) {
        core::vector3df cell = boxes[i].second.getCenter();
        cell /= cellSize;
        const int x = static_cast<int>(cell.X);
        const int y = static_cast<int>(cell.Y);
        const int z = static_cast<int>(cell.Z);
        text.str("");
        text << x << y << z;
        const unsigned long key = boost::hash<std::string>()(text.str());
        clusters[key].push_back(i);
    }
}

void copyVertex(unsigned short index, const boost::intrusive_ptr<const CVertexStreams> &source, const boost::intrusive_ptr<CVertexStreams> &, const unsigned char *sourceVertices, unsigned char *&target, bool interleaved)
{
    if (!interleaved) {
        for (const SVertexStream *it = source->getStreams(); it != source->getStreamsEnd(); ++it) {
            boost::intrusive_ptr<IBuffer> buffer = it->m_unk_0;
            unsigned short valueType = it->m_unk_A;
            unsigned short valueCount = it->m_unk_C;
            unsigned short stride = it->m_unk_E;
            int offset = it->m_unk_4;
            const unsigned char *vertices = reinterpret_cast<const unsigned char *>(static_cast<const IBuffer *>(buffer.get())->map(static_cast<E_BUFFER_READ_MAP_ACCESS>(1)));
            const unsigned int size = detail::SVertexAttributeTypeInspection::ValueTypeSize[valueType] * valueCount;
            memcpy(target, vertices + offset + stride * index, size);
            target += size;
        }
    } else {
        const unsigned int stride = source->getStreams()[0].m_unk_E;
        memcpy(target, sourceVertices + index * stride, stride);
        target += stride;
    }
}

CBatchDriver::CBatchDriver(unsigned int vertexBufferSize, unsigned int indexBufferSize, IVideoDriver *driver)
    : CNullDriver(driver), m_unk_204(vertexBufferSize), m_unk_208(indexBufferSize), m_unk_20C(0), m_unk_210(0), m_splitSegmentChoiceCallback(0), m_unk_228(0.0f, 0.0f, 0.0f), m_unk_234(0)
{
    IVideoDriver::setOption(OPTION_BATCHING, true);
    for (int feature = 0; feature != DRIVER_FEATURE_COUNT; ++feature) {
        const int mask = 1 << (feature & 0x1f);
        if (driver->m_unk_74 & mask)
            m_unk_74 |= mask;
        else
            m_unk_74 &= ~mask;
    }
}

void CBatchDriver::flush()
{
    m_appendMeshBuffer->endAppend();
    if (m_unk_20C && m_appendMeshBuffer->m_unk_30 != 0)
        (*m_unk_20C)(*m_appendMeshBuffer, m_unk_FC);
    m_appendMeshBuffer->clear();
}

}
}
