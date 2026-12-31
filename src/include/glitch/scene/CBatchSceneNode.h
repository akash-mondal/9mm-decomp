#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/scene/CBatchMesh.h"
#include "glitch/scene/IMeshSceneNode.h"

namespace glitch { namespace scene {
// size 0x150
struct CBatchSceneNode : glitch::scene::IMeshSceneNode {
    // the visible segments of a batch in this frame
    struct SVisibleBatch {
        unsigned int m_count; // +0x0
        unsigned int m_lastCount; // +0x4, when it was drawn last
        int m_frame; // +0x8
        unsigned int m_isDirty; // +0xC, other segments than last time
        unsigned int m_firstSegment; // +0x10, index of the pointers to the segments behind the batches
    };
    // the indices of the visible segments of a batch
    struct SVisibleIndices {
        SVisibleIndices(unsigned int maxCount, unsigned int offset) : m_count(0), m_maxCount(maxCount), m_offset(offset) {}
        unsigned int m_count; // +0x0
        unsigned int m_maxCount; // +0x4
        unsigned int m_offset; // +0x8, in the block of all indices
    };

    virtual void serializeAttributes(glitch::io::IAttributes *, glitch::io::SAttributeReadWriteOptions *) const; // slot +0x00 0x339350
    virtual void deserializeAttributes(glitch::io::IAttributes *, glitch::io::SAttributeReadWriteOptions *); // slot +0x04 0x3392ba
    virtual ~CBatchSceneNode(); // slot +0x08 0x339b5c
    virtual bool onRegisterSceneNode(); // slot +0x10 0x33a3ee
    virtual void render(void *); // slot +0x1C 0x33a2d8
    virtual const glitch::core::aabbox3df &getBoundingBox() const; // slot +0x30 0x3391e0
    virtual const glitch::core::aabbox3df &getTransformedBoundingBox() const; // slot +0x34 0x33901a
    virtual boost::intrusive_ptr<glitch::video::CMaterial> getMaterial(unsigned int) const; // slot +0x84 0x339270
    virtual unsigned int getMaterialCount() const; // slot +0x88 0x3392a2
    HEADER_INLINE virtual glitch::scene::E_SCENE_NODE_TYPE getType() const; // slot +0xBC 0x33a64a
    virtual void setMesh(const boost::intrusive_ptr<glitch::scene::IMesh> &); // slot +0xF4 0x339028
    virtual boost::intrusive_ptr<glitch::scene::IMesh> getMesh() const; // slot +0xF8 0x33902e
    virtual void setup(bool, glitch::video::IVideoDriver *); // slot +0xFC 0x3391f8
    virtual void postCompile(); // slot +0x100 0x33974a
    HEADER_INLINE virtual void preRegisterSceneNode(); // slot +0x104 0x33a654
    HEADER_INLINE virtual bool isSegmentVisible(const glitch::scene::CBatchMesh::SSegment &); // slot +0x108 0x33a65a
    virtual unsigned int updateIndices(unsigned int, const boost::intrusive_ptr<glitch::video::IBuffer> &, const boost::intrusive_ptr<const glitch::video::IBuffer> &); // slot +0x10C 0x339460

    CBatchSceneNode(int); // 0x339534
    void invalidateVisibleIndexCache(unsigned int); // 0x33904c
    void setVisibleIndexCache(bool); // 0x339164
    void registerSolidBatches(); // 0x339674
    void registerTransparentBatches(); // 0x339948
    void renderSolidBatch(glitch::video::IVideoDriver *, unsigned int); // 0x339bec
    void flushTransparentBatch(glitch::video::IVideoDriver *); // 0x339f8c
    void renderTransparentSegment(glitch::video::IVideoDriver *, glitch::scene::CBatchMesh::SSegment &); // 0x33a23c
    HEADER_INLINE void addVisibleSegmentRaw(glitch::scene::CBatchMesh::SSegment &); // 0x33a666
    HEADER_INLINE glitch::scene::CBatchMesh *allocateDefaultBatchMesh() const; // 0x33aac8
    template<typename M0> void addVisibleSegments(unsigned int, M0); // 0x33a6e2

    // only inlined in the original
    SVisibleBatch &getVisibleBatch(unsigned int batch) const { return reinterpret_cast<SVisibleBatch *>(m_unk_140)[batch]; }
    glitch::scene::CBatchMesh::SSegment **getVisibleSegments(unsigned int batch) const { return m_unk_140 + getFirstSegment(batch); }
    unsigned int getFirstSegment(unsigned int batch) const { return reinterpret_cast<const unsigned int *>(m_unk_140)[batch * (sizeof(SVisibleBatch) / sizeof(unsigned int)) + 4]; }
    unsigned int clearVisibleSegments();
    unsigned int computeMaxIndices(unsigned int) const;
    unsigned int updateInfo(unsigned int, unsigned int);

    boost::intrusive_ptr<glitch::scene::CBatchMesh> m_batchMesh; // +0x118
    int m_unk_11C; // +0x11C
    glitch::scene::E_CULLING_TYPE m_segmentAutomaticCulling; // +0x120
    unsigned int m_unk_124; // +0x124, most indices of a solid batch
    unsigned int m_unk_128; // +0x128, of a transparent batch
    unsigned int m_unk_12C; // +0x12C, number of solid batches
    bool m_registerSolidBatchesOnce; // +0x130
    boost::intrusive_ptr<glitch::video::IBuffer> m_unk_134; // +0x134
    bool m_hasVisibleIndexCache; // +0x138
    unsigned short *m_unk_13C; // +0x13C, SVisibleIndices of every batch, then the indices
    glitch::scene::CBatchMesh::SSegment **m_unk_140; // +0x140, SVisibleBatch of every batch, then the visible segments
    unsigned int m_unk_144; // +0x144, the transparent batch that is being collected
};
}}
SIZE_IS(glitch::scene::CBatchSceneNode, 0x150);
AT(glitch::scene::CBatchSceneNode, m_batchMesh, 0x118);
AT(glitch::scene::CBatchSceneNode, m_registerSolidBatchesOnce, 0x130);
AT(glitch::scene::CBatchSceneNode, m_unk_144, 0x144);
