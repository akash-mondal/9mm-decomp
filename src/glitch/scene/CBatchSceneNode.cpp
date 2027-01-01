// glitch/scene/CBatchSceneNode.cpp
// Dungeon Hunter 2 reconstruction: github.com/AdamCelermajer/DH_sc
#include "glitch/scene/CBatchSceneNode.h"
#include "glitch/core/SScopedProcessArray.h"
#include "glitch/io/IAttributes.h"
#include "glitch/irrNames.h"
#include "glitch/os/Timer.h"
#include "glitch/scene/CBatchMesh.h"
#include "glitch/scene/CCameraSceneNode.h"
#include "glitch/scene/CMeshBuffer.h"
#include "glitch/scene/CSceneManager.h"
#include "glitch/scene/SViewFrustum.h"
#include "glitch/video/CMaterial.h"
#include "glitch/video/CMaterialVertexAttributeMap.h"
#include "glitch/video/CPrimitiveStream.h"
#include "glitch/video/CVertexStreams.h"
#include "glitch/video/IBuffer.h"
#include "glitch/video/IVideoDriver.h"
#include <cstring>
#include <new>

namespace glitch {
namespace scene {

namespace {
const unsigned int ALL_BATCHES = 0xffffffff;
const unsigned int UNKNOWN_COUNT = 0xffffffff;
const int LAST_IN_ORDER = 0x7fffffff;
const unsigned int OPTION_CACHED_STATE = 0x100;
enum { PASS_AUTOMATIC = 3, PASS_SOLID = 4, PASS_TRANSPARENT = 8 };
enum { INDEX_BUFFER = 1, USAGE_STREAM = 4 };
enum { FRUSTUM_PLANES = 6 };
}

// Tests of a segment against the view

struct SUniverseIntersector {
    bool intersects(const core::aabbox3df &) const { return true; }
};

struct SBoxIntersector {
    explicit SBoxIntersector(const core::aabbox3df &box) : m_box(&box) {}
    bool intersects(const core::aabbox3df &box) const { return m_box->intersectsWithBox(box); }

    const core::aabbox3df *m_box;
};

struct SFrustumBoxIntersector {
    explicit SFrustumBoxIntersector(const SViewFrustum *frustum) : m_frustum(frustum) {}
    bool intersects(const core::aabbox3df &box) const
    {
        for (int i = 0; i != FRUSTUM_PLANES; ++i) {
            const SViewFrustum::Planes &planes = m_frustum->getPlanes();
            // the corner that is farthest behind the plane
            const float z = planes[i].Normal.Z >= 0.0f ? box.MinEdge.Z : box.MaxEdge.Z;
            const float y = planes[i].Normal.Y >= 0.0f ? box.MinEdge.Y : box.MaxEdge.Y;
            const float x = planes[i].Normal.X >= 0.0f ? box.MinEdge.X : box.MaxEdge.X;
            if (x * planes[i].Normal.X + y * planes[i].Normal.Y + z * planes[i].Normal.Z + planes[i].D > 0.0f)
                return false;
        }
        return true;
    }

    const SViewFrustum *m_frustum;
};

struct SFrustumBoxIntersector3 {
    explicit SFrustumBoxIntersector3(const SViewFrustum *frustum) : m_frustum(frustum) {}
    bool intersects(const core::aabbox3df &box) const { return m_frustum->intersectsWithoutBoxTest3(box); }

    const SViewFrustum *m_frustum;
};

HEADER_INLINE IMeshSceneNode::IMeshSceneNode(int id, const core::vector3df &position, const core::quaternion &rotation, const core::vector3df &scale)
    : ISceneNode(id, position, rotation, scale)
{
}

HEADER_INLINE IMeshSceneNode::~IMeshSceneNode()
{
}

HEADER_INLINE void CBatchMesh::getSegmentBoundingBox(void *userData, core::aabbox3df &box) const
{
    const SSegment &segment = getSegment(reinterpret_cast<unsigned int>(userData));
    m_unk_20[(*segment.m_unk_0)[segment.m_unk_4].m_unk_0].m_referenceCounted->m_unk_8->computeBoundingBox(segment.m_unk_24, segment.m_unk_26, box);
}

HEADER_INLINE core::vector3df CBatchMesh::getSegmentCenter(void *userData) const
{
    const SSegment &segment = getSegment(reinterpret_cast<unsigned int>(userData));
    if (segment.m_unk_C)
        return segment.m_unk_C->getCenter();
    core::aabbox3df box;
    getSegmentBoundingBox(userData, box);
    return box.getCenter();
}

HEADER_INLINE void CBatchSceneNode::addVisibleSegmentRaw(CBatchMesh::SSegment &segment)
{
    {
        SVisibleBatch &visible = getVisibleBatch(segment.getBatch());
        visible.m_isDirty |= visible.m_frame != segment.m_unk_1C;
    }
    segment.m_unk_1C = os::Timer::TickCount;
    SVisibleBatch &visible = getVisibleBatch(segment.getBatch());
    m_unk_140[visible.m_count + getFirstSegment(segment.getBatch())] = &segment;
    ++visible.m_count;
}

template<typename T> HEADER_INLINE void CBatchSceneNode::addVisibleSegments(unsigned int batch, T intersector)
{
    const unsigned int count = m_batchMesh->m_unk_20[batch].getSegmentCount();
    for (unsigned int i = 0; i != count; ++i) {
        CBatchMesh::SSegment &segment = m_batchMesh->getSegment(batch, i);
        if (segment.m_unk_1C != os::Timer::TickCount) {
            if (isSegmentVisible(segment)) {
                if (intersector.intersects(*segment.m_unk_C))
                    addVisibleSegmentRaw(segment);
            }
        }
    }
}

HEADER_INLINE CBatchMesh *CBatchSceneNode::allocateDefaultBatchMesh() const
{
    return new CBatchMesh;
}

HEADER_INLINE bool CBatchSceneNode::isSegmentVisible(const CBatchMesh::SSegment &segment)
{
    return segment.m_unk_20;
}

HEADER_INLINE void CBatchSceneNode::preRegisterSceneNode()
{
}

HEADER_INLINE E_SCENE_NODE_TYPE CBatchSceneNode::getType() const
{
    return static_cast<E_SCENE_NODE_TYPE>(0x6e736162); // "basn"
}

inline unsigned int CBatchSceneNode::clearVisibleSegments()
{
    const unsigned int count = m_batchMesh->getMeshBufferCount();
    for (unsigned int i = 0; i != count; ++i)
        getVisibleBatch(i).m_count = 0;
    return count;
}

inline unsigned int CBatchSceneNode::computeMaxIndices(unsigned int batch) const
{
    unsigned int count = 0;
    CBatchMesh::SSegment **segment = getVisibleSegments(batch);
    CBatchMesh::SSegment **const end = segment + getVisibleBatch(batch).m_count;
    for (; segment != end; ++segment)
        count += (*segment)->m_unk_14 - (*segment)->m_unk_10;
    return count;
}

// returns the number of visible segments of the batches
inline unsigned int CBatchSceneNode::updateInfo(unsigned int first, unsigned int last)
{
    unsigned int count = 0;
    for (unsigned int i = first; i != last; ++i) {
        SVisibleBatch &visible = getVisibleBatch(i);
        const unsigned int visibleCount = visible.m_count;
        if (visibleCount) {
            visible.m_frame = os::Timer::TickCount;
            visible.m_isDirty |= visible.m_lastCount != visibleCount;
        }
        count += visibleCount;
    }
    return count;
}

bool CBatchSceneNode::onRegisterSceneNode()
{
    if (m_unk_108 & 1) {
        preRegisterSceneNode();
        const unsigned int batchCount = clearVisibleSegments();
        if (!m_sceneManager->isCulled(this)) {
            // the segments are tested here, not the node
            const unsigned char isCullingEnabled = m_sceneManager->m_unk_170;
            E_CULLING_TYPE culling = ECT_FALSE;
            CCameraSceneNode *camera = 0;
            if (isCullingEnabled) {
                culling = m_segmentAutomaticCulling;
                m_sceneManager->m_unk_170 = false;
                camera = m_sceneManager->m_cameraSceneNode;
            }

            for (unsigned int i = 0; i != batchCount; ++i) {
                switch (static_cast<int>(culling)) {
                case ECT_FALSE:
                case ECT_FRUSTUM_SPHERE:
                    if (m_hasVisibleIndexCache)
                        addVisibleSegments(i, SUniverseIntersector());
                    else
                        getVisibleBatch(i).m_count = m_batchMesh->m_unk_20[i].getSegmentCount();
                    break;
                case ECT_BOX:
                    addVisibleSegments(i, SBoxIntersector(camera->getViewFrustum().m_unk_6C));
                    break;
                case ECT_FRUSTUM_BOX:
                    addVisibleSegments(i, SFrustumBoxIntersector(&camera->getViewFrustum()));
                    break;
                case ECT_FRUSTUM_BOX_3:
                    addVisibleSegments(i, SFrustumBoxIntersector3(&camera->getViewFrustum()));
                    break;
                }
            }

            if (m_registerSolidBatchesOnce) {
                const unsigned int solidCount = m_unk_12C;
                if (solidCount && updateInfo(0, solidCount))
                    m_sceneManager->registerNodeForRendering(this, boost::intrusive_ptr<video::CMaterial>(), 0, static_cast<E_SCENE_NODE_RENDER_PASS>(PASS_AUTOMATIC), 0, LAST_IN_ORDER);
            } else {
                registerSolidBatches();
            }
            registerTransparentBatches();

            if (isCullingEnabled)
                m_sceneManager->m_unk_170 = true;
        }
    }
    return true;
}

// data: 0 for all solid batches, the batch + 1 for a solid one, (segment + 1) << 16 | batch for a transparent segment
void CBatchSceneNode::render(void *data)
{
    video::IVideoDriver *driver = m_sceneManager->m_unk_14;
    if (!driver)
        return;

    unsigned int what = reinterpret_cast<unsigned int>(data);
    driver->setTransform(static_cast<video::E_TRANSFORMATION_STATE>(1), m_absoluteTransformation);
    const bool hasOption = driver->getOption(OPTION_CACHED_STATE);
    if (hasOption)
        driver->setOption(OPTION_CACHED_STATE, false);

    if (what != 0) {
        if (what >= 0x10000u)
            renderTransparentSegment(driver, m_batchMesh->getSegment(static_cast<unsigned short>(what), (what >> 16) - 1));
        else
            renderSolidBatch(driver, what - 1);
    } else if (m_unk_12C != 0) {
        do {
            renderSolidBatch(driver, what++);
        } while (what < m_unk_12C);
    }

    if (hasOption)
        driver->setOption(OPTION_CACHED_STATE, true);
}

void CBatchSceneNode::renderTransparentSegment(video::IVideoDriver *driver, CBatchMesh::SSegment &segment)
{
    if (getVisibleBatch(segment.getBatch()).m_count == 0) {
        flushTransparentBatch(driver);
        m_unk_144 = segment.getBatch();
    }
    addVisibleSegmentRaw(segment);
    if (m_sceneManager->getNextRenderedNode(0, 0) != this)
        flushTransparentBatch(driver);
}

void CBatchSceneNode::flushTransparentBatch(video::IVideoDriver *driver)
{
    if (getVisibleBatch(m_unk_144).m_count) {
        SVisibleBatch &visible = getVisibleBatch(m_unk_144);
        const CMeshBuffer *meshBuffer = m_batchMesh->m_unk_20[m_unk_144].m_referenceCounted.get();
        unsigned int count = m_unk_128;
        const boost::intrusive_ptr<const video::CMaterialVertexAttributeMap> attributeMap = m_batchMesh->getMaterialVertexAttributeMap(m_unk_144);
        core::SScopedProcessArray<unsigned short> indices;
        if (count == 0)
            count = computeMaxIndices(m_unk_144);
        if (count) {
            indices.reset(static_cast<int>(count));
            if (!m_unk_134)
                m_unk_134 = driver->createBuffer(static_cast<video::E_BUFFER_TYPE>(INDEX_BUFFER), static_cast<video::E_BUFFER_USAGE>(USAGE_STREAM), count * sizeof(unsigned short), indices.get(), false);
            else
                m_unk_134->reset(count * sizeof(unsigned short), indices.get(), false);
            const boost::intrusive_ptr<const video::IBuffer> sourceIndices = meshBuffer->m_primitiveStream.m_buffer;
            count = updateIndices(m_unk_144, m_unk_134, sourceIndices);

            const unsigned long vertexCount = meshBuffer->m_primitiveStream.m_unk_10;
            const int minVertex = meshBuffer->m_primitiveStream.m_unk_C;
            const unsigned short indexType = meshBuffer->m_primitiveStream.m_unk_14;
            const unsigned short primitiveType = meshBuffer->m_primitiveStream.m_unk_16;
            const video::CPrimitiveStream primitives(m_unk_134, 0, count, minVertex, vertexCount, indexType, primitiveType);
            driver->setMaterial(m_batchMesh->getMaterial(m_unk_144), attributeMap);
            driver->draw(meshBuffer->m_unk_8, primitives, 0);
        }
        visible.m_count = 0;
    }
}

void CBatchSceneNode::renderSolidBatch(video::IVideoDriver *driver, unsigned int batch)
{
    SVisibleBatch &visible = getVisibleBatch(batch);
    if (visible.m_count) {
        const CMeshBuffer *meshBuffer = m_batchMesh->m_unk_20[batch].m_referenceCounted.get();
        const boost::intrusive_ptr<const video::CMaterialVertexAttributeMap> attributeMap = m_batchMesh->getMaterialVertexAttributeMap(batch);
        core::SScopedProcessArray<unsigned short> indices;
        boost::intrusive_ptr<video::IBuffer> indexBuffer;
        unsigned int count;
        if (m_hasVisibleIndexCache) {
            SVisibleIndices &cached = reinterpret_cast<SVisibleIndices *>(m_unk_13C)[batch];
            if (cached.m_maxCount) {
                indexBuffer = driver->createBuffer(static_cast<video::E_BUFFER_TYPE>(INDEX_BUFFER), static_cast<video::E_BUFFER_USAGE>(USAGE_STREAM), cached.m_maxCount * sizeof(unsigned short), m_unk_13C + cached.m_offset, false);
                if (visible.m_isDirty)
                    cached.m_count = updateIndices(batch, indexBuffer, meshBuffer->m_primitiveStream.m_buffer);
            }
            count = cached.m_count;
        } else {
            count = m_unk_124;
            if (count == 0)
                count = computeMaxIndices(batch);
            if (count) {
                indices.reset(static_cast<int>(count));
                indexBuffer = driver->createBuffer(static_cast<video::E_BUFFER_TYPE>(INDEX_BUFFER), static_cast<video::E_BUFFER_USAGE>(USAGE_STREAM), count * sizeof(unsigned short), indices.get(), false);
                count = updateIndices(batch, indexBuffer, meshBuffer->m_primitiveStream.m_buffer);
            }
        }

        const video::CPrimitiveStream primitives(indexBuffer, 0, count, meshBuffer->m_primitiveStream.m_unk_C, meshBuffer->m_primitiveStream.m_unk_10, meshBuffer->m_primitiveStream.m_unk_14, meshBuffer->m_primitiveStream.m_unk_16);
        driver->setMaterial(m_batchMesh->getMaterial(batch), attributeMap);
        driver->draw(meshBuffer->m_unk_8, primitives, 0);
    }
    visible.m_lastCount = visible.m_count;
}

CBatchSceneNode::~CBatchSceneNode()
{
    delete[] m_unk_140;
    setVisibleIndexCache(false);
}

void CBatchSceneNode::registerTransparentBatches()
{
    unsigned int i = m_unk_12C;
    const unsigned int batchCount = m_batchMesh->m_unk_20.size();
    for (; i < batchCount; ++i) {
        SVisibleBatch &visible = getVisibleBatch(i);
        CBatchMesh::SSegment **const end = getVisibleSegments(i) + visible.m_count;
        for (CBatchMesh::SSegment **it = getVisibleSegments(i); it != end; ++it) {
            const CBatchMesh::SSegment *segment = *it;
            const core::vector3df center = m_batchMesh->getSegmentCenter(reinterpret_cast<void *>(segment->m_unk_4));
            m_sceneManager->registerNodeForRendering(this, m_batchMesh->getMaterial(i), reinterpret_cast<void *>(((*segment->m_unk_0)[segment->m_unk_4].m_unk_4 + 1) << 16 | i), static_cast<E_SCENE_NODE_RENDER_PASS>(PASS_TRANSPARENT), &center, static_cast<short>(segment->m_unk_22));
        }
        visible.m_frame = os::Timer::TickCount;
        visible.m_count = 0; // the segments come back one by one in renderTransparentSegment
    }
}

void CBatchSceneNode::postCompile()
{
    const unsigned int batchCount = m_batchMesh->getMeshBufferCount();
    unsigned int i = 0;
    if (m_unk_12C == UNKNOWN_COUNT) {
        // the transparent batches are the last ones
        m_unk_12C = m_batchMesh->m_unk_20.size();
        for (i = 0; i < m_unk_12C;) {
            if (m_batchMesh->getMaterial(i)->getBlendEnable())
                --m_unk_12C;
            else
                ++i;
        }
        m_unk_144 = m_unk_12C;
    }

    unsigned int segmentCount = 0;
    for (unsigned int i = 0; i != batchCount; ++i)
        segmentCount += m_batchMesh->m_unk_20[i].getSegmentCount();

    if (m_unk_140) {
        delete[] m_unk_140;
        m_unk_140 = 0;
    }
    const unsigned int batchesSize = batchCount * sizeof(SVisibleBatch);
    m_unk_140 = new CBatchMesh::SSegment *[segmentCount + batchesSize]; // bytes, more than needed
    m_unk_124 = 0;
    m_unk_128 = 0;
    unsigned int firstSegment = batchesSize / sizeof(CBatchMesh::SSegment *);
    for (i = 0; i != batchCount; ++i) {
        const unsigned short count = m_batchMesh->m_unk_20[i].getSegmentCount();
        SVisibleBatch &visible = getVisibleBatch(i);
        visible.m_firstSegment = firstSegment;
        visible.m_lastCount = 0;
        visible.m_count = 0;
        visible.m_isDirty = 1;
        unsigned int indexCount;
        {
            const boost::intrusive_ptr<glitch::scene::CMeshBuffer> buffer = m_batchMesh->getMeshBuffer(i);
            indexCount = buffer->m_primitiveStream.m_unk_8;
        }
        if (i < m_unk_12C) {
            if (indexCount > m_unk_124)
                m_unk_124 = indexCount;
        } else if (indexCount > m_unk_128) {
            m_unk_128 = indexCount;
        }
        firstSegment += count;
    }
    invalidateVisibleIndexCache(ALL_BATCHES);
}

void CBatchSceneNode::registerSolidBatches()
{
    for (unsigned int i = 0; i < m_unk_12C; ++i) {
        SVisibleBatch &visible = getVisibleBatch(i);
        if (visible.m_count)
            m_sceneManager->registerNodeForRendering(this, m_batchMesh->getMaterial(i), reinterpret_cast<void *>(i + 1), static_cast<E_SCENE_NODE_RENDER_PASS>(PASS_SOLID), 0, LAST_IN_ORDER);
        visible.m_frame = os::Timer::TickCount;
        visible.m_isDirty |= visible.m_lastCount != visible.m_count;
    }
}

CBatchSceneNode::CBatchSceneNode(int id)
    : IMeshSceneNode(id, core::vector3df(0.0f, 0.0f, 0.0f), core::quaternion(0.0f, 0.0f, 0.0f, 1.0f), core::vector3df(1.0f, 1.0f, 1.0f)), m_unk_11C(0), m_segmentAutomaticCulling(ECT_FRUSTUM_BOX), m_unk_124(0), m_unk_128(0), m_unk_12C(UNKNOWN_COUNT), m_registerSolidBatchesOnce(true), m_hasVisibleIndexCache(true), m_unk_13C(0), m_unk_140(0), m_unk_144(UNKNOWN_COUNT)
{
    m_batchMesh = allocateDefaultBatchMesh();
    setAutomaticCulling(ECT_FRUSTUM_BOX);
}

// Collects the indices of the visible segments; returns their number
unsigned int CBatchSceneNode::updateIndices(unsigned int batch, const boost::intrusive_ptr<video::IBuffer> &target, const boost::intrusive_ptr<const video::IBuffer> &source)
{
    unsigned int count = 0;
    SVisibleBatch &visible = getVisibleBatch(batch);
    unsigned short *targetIndices = reinterpret_cast<unsigned short *>(const_cast<Vertex *>(target->map(static_cast<video::E_BUFFER_MAP_ACCESS>(2))));
    const unsigned short *sourceIndices = reinterpret_cast<const unsigned short *>(source->map(static_cast<video::E_BUFFER_READ_MAP_ACCESS>(1)));
    CBatchMesh::SSegment **const end = getVisibleSegments(batch) + visible.m_count;
    for (CBatchMesh::SSegment **it = getVisibleSegments(batch); it != end; ++it) {
        const unsigned int segmentCount = (*it)->m_unk_14 - (*it)->m_unk_10;
        std::memcpy(targetIndices, sourceIndices + (*it)->m_unk_10, segmentCount * sizeof(unsigned short));
        targetIndices += segmentCount;
        count += segmentCount;
    }
    target->unmap();
    source->unmap();
    visible.m_isDirty = 0;
    return count;
}

void CBatchSceneNode::serializeAttributes(io::IAttributes *attributes, io::SAttributeReadWriteOptions *options) const
{
    if (!attributes)
        return;
    ISceneNode::serializeAttributes(attributes, options);
    attributes->addEnum("SegmentAutomaticCulling", static_cast<int>(m_segmentAutomaticCulling), AutomaticCullingNames);
    attributes->addBool("RegisterSolidBatchesOnce", m_registerSolidBatchesOnce);
    attributes->addBool("HasVisibleIndexCache", m_hasVisibleIndexCache);
    attributes->addInt("Max index count (solid)", m_unk_124, true);
    attributes->addInt("Max index count (transparent)", m_unk_128, true);
    attributes->addInt("Solid batch count", m_unk_12C, true);
}

void CBatchSceneNode::deserializeAttributes(io::IAttributes *attributes, io::SAttributeReadWriteOptions *options)
{
    if (!attributes)
        return;
    ISceneNode::deserializeAttributes(attributes, options);
    m_segmentAutomaticCulling = static_cast<E_CULLING_TYPE>(attributes->getEnum("SegmentAutomaticCulling", AutomaticCullingNames));
    m_registerSolidBatchesOnce = attributes->getBool("RegisterSolidBatchesOnce");
    bool hasVisibleIndexCache = attributes->getBool("HasVisibleIndexCache");
    if (m_hasVisibleIndexCache != hasVisibleIndexCache)
        setVisibleIndexCache(hasVisibleIndexCache);
}

unsigned int CBatchSceneNode::getMaterialCount() const
{
    return m_batchMesh->getMeshBufferCount();
}

boost::intrusive_ptr<video::CMaterial> CBatchSceneNode::getMaterial(unsigned int index) const
{
    return m_batchMesh->getMaterial(index);
}

void CBatchSceneNode::setup(bool isIncomplete, video::IVideoDriver *driver)
{
    m_unk_144 = m_unk_12C = m_batchMesh->sort(driver);
    m_batchMesh->updateBoundingBox();
    m_batchMesh->initStaticSegmentBoundingBoxes();
    m_batchMesh->init();
    if (!isIncomplete)
        postCompile();
}

const core::aabbox3df &CBatchSceneNode::getBoundingBox() const
{
    return m_batchMesh->getBoundingBox();
}

void CBatchSceneNode::setVisibleIndexCache(bool enabled)
{
    const bool wasEnabled = m_hasVisibleIndexCache;
    m_hasVisibleIndexCache = enabled;
    if (!enabled) {
        if (wasEnabled) {
            delete[] m_unk_13C;
            m_unk_13C = 0;
        }
    } else if (!wasEnabled && m_batchMesh && m_batchMesh->m_unk_20.size() != 0) {
        invalidateVisibleIndexCache(ALL_BATCHES);
    }
}

void CBatchSceneNode::invalidateVisibleIndexCache(unsigned int batch)
{
    if (!m_hasVisibleIndexCache)
        return;
    if (batch != ALL_BATCHES) {
        getVisibleBatch(batch).m_isDirty |= 1;
        return;
    }

    const unsigned int batchCount = m_unk_12C;
    if (batchCount) {
        unsigned int i = 0;
        unsigned int indexCount = 0;
        for (; i < batchCount; ++i)
            indexCount += m_batchMesh->m_unk_20[i].m_referenceCounted->m_primitiveStream.m_unk_8;

        const unsigned int firstIndex = batchCount * sizeof(SVisibleIndices) / sizeof(unsigned short);
        if (m_unk_13C)
            delete[] m_unk_13C;
        m_unk_13C = new unsigned short[indexCount + firstIndex];
        unsigned int offset = firstIndex;
        for (unsigned int i = 0; i < batchCount; ++i) {
            new (reinterpret_cast<SVisibleIndices *>(m_unk_13C) + i) SVisibleIndices(
                m_batchMesh->m_unk_20[i].m_referenceCounted->m_primitiveStream.m_unk_8, offset);
            offset += m_batchMesh->m_unk_20[i].m_referenceCounted->m_primitiveStream.m_unk_8;
            getVisibleBatch(i).m_isDirty |= 1;
        }
    }
}

boost::intrusive_ptr<IMesh> CBatchSceneNode::getMesh() const
{
    return m_batchMesh;
}

void CBatchSceneNode::setMesh(const boost::intrusive_ptr<IMesh> &)
{
}

const core::aabbox3df &CBatchSceneNode::getTransformedBoundingBox() const
{
    return getBoundingBox();
}

}
}
