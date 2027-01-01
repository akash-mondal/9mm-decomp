#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/core/aabbox3d.h"
#include "glitch/scene/IMesh.h"
#include "glitch/scene/CMeshBuffer.h"
#include <boost/pool/object_pool.hpp>

namespace glitch { namespace memory {
typedef boost::object_pool<glitch::core::aabbox3df, glitch::core::SAllocator<glitch::core::aabbox3df> > Aabbox3dfPoolType;
}}
// the engine is built without exceptions, boost's own text needs them
namespace boost {
template<> inline glitch::core::aabbox3df *glitch::memory::Aabbox3dfPoolType::construct() // 0x338760
{
    glitch::core::aabbox3df *const box = malloc();
    if (box == 0)
        return box;
    new (box) glitch::core::aabbox3df();
    return box;
}
template<> template<> glitch::core::aabbox3df *glitch::memory::Aabbox3dfPoolType::construct(glitch::core::vector3df &, glitch::core::vector3df &); // 0x3383f4
}
namespace glitch { namespace memory {
extern boost::object_pool<glitch::core::aabbox3df, glitch::core::SAllocator<glitch::core::aabbox3df> > Aabbox3dfPool; // 0x599050 the boxes of segments
}}
namespace glitch { namespace scene {
// size 0x7C
struct CBatchMesh : glitch::scene::IMesh {
    struct SBatch;
    struct SSegment;
    struct SSegmentInfo;
    // size about 0x14 (never allocated alone)
    struct SBatch {
        SBatch() : m_unk_C(0), m_unk_E(0), m_unk_10(0) {} // only inlined in the original
        explicit SBatch(unsigned short firstSegment) : m_unk_C(firstSegment), m_unk_E(firstSegment), m_unk_10(0) {} // only inlined in the original
        unsigned short getSegmentCount() const { return m_unk_E - m_unk_C; } // only inlined in the original
        HEADER_IMPLICIT(~SBatch();) // 0x33576c
        HEADER_INLINE glitch::scene::CBatchMesh::SBatch &operator=(const glitch::scene::CBatchMesh::SBatch &); // 0x338be2

        boost::intrusive_ptr<glitch::scene::CMeshBuffer> m_referenceCounted; // +0x0
        boost::intrusive_ptr<glitch::video::CMaterial> m_unk_4; // +0x4
        boost::intrusive_ptr<glitch::video::CMaterialVertexAttributeMap> m_unk_8; // +0x8
        unsigned short m_unk_C; // +0xC
        unsigned short m_unk_E; // +0xE
        unsigned short m_unk_10; // +0x10
    };
    // size about 0x2C (never allocated alone)
    struct SSegment {
        SSegment() : m_unk_0(0), m_unk_4(0), m_meshBuffer(0), m_unk_C(0), m_unk_10(0), m_unk_14(0), m_unk_18(0), m_unk_1C(0), m_unk_20(true), m_unk_21(false), m_unk_22(0), m_unk_24(0), m_unk_26(0), m_unk_28(0) {} // only inlined in the original
        SSegment(const std::vector<glitch::scene::CBatchMesh::SSegmentInfo, glitch::core::SAllocator<glitch::scene::CBatchMesh::SSegmentInfo> > *infos, int index, unsigned short vertexBegin, unsigned short vertexEnd, unsigned int indexBegin, unsigned int indexEnd, short priority) // only inlined in the original
            : m_unk_0(infos), m_unk_4(index), m_meshBuffer(0), m_unk_C(0), m_unk_10(indexBegin), m_unk_14(indexEnd), m_unk_18(indexEnd), m_unk_1C(0), m_unk_20(true), m_unk_21(false), m_unk_24(vertexBegin), m_unk_26(vertexEnd), m_unk_28(vertexEnd) { m_unk_22 = priority; }
        ~SSegment() { releaseBoundingBox(); } // only inlined in the original
        unsigned int getBatch() const { return (*m_unk_0)[m_unk_4].m_unk_0; } // only inlined in the original
        void releaseBoundingBox() // only inlined in the original
        {
            if (m_unk_21)
                glitch::memory::Aabbox3dfPool.free(const_cast<glitch::core::aabbox3df *>(m_unk_C));
        }
        void setBoundingBox(const glitch::core::aabbox3df *box) // only inlined in the original
        {
            if (box != m_unk_C) {
                if (m_unk_21) {
                    glitch::memory::Aabbox3dfPool.free(const_cast<glitch::core::aabbox3df *>(m_unk_C));
                    m_unk_21 = false;
                }
                m_unk_C = box;
            }
        }
        void save(glitch::io::IWriteFile *, bool) const; // 0x334b0e
        void clone(const glitch::scene::CBatchMesh::SSegment &); // 0x335426
        void load(glitch::io::IReadFile *, bool); // 0x3354d2
        HEADER_INLINE void setSourceBuffer(const glitch::scene::CMeshBuffer *, const glitch::core::aabbox3df *); // 0x35460a

        const std::vector<glitch::scene::CBatchMesh::SSegmentInfo, glitch::core::SAllocator<glitch::scene::CBatchMesh::SSegmentInfo> > *m_unk_0; // +0x0, the list and the index in it
        unsigned int m_unk_4; // +0x4
        const glitch::scene::CMeshBuffer *m_meshBuffer; // +0x8
        const glitch::core::aabbox3df *m_unk_C; // +0xC
        unsigned int m_unk_10; // +0x10
        unsigned int m_unk_14; // +0x14
        unsigned int m_unk_18; // +0x18
        int m_unk_1C; // +0x1C
        bool m_unk_20; // +0x20
        bool m_unk_21; // +0x21
        unsigned short m_unk_22; // +0x22
        unsigned short m_unk_24; // +0x24
        unsigned short m_unk_26; // +0x26
        unsigned short m_unk_28; // +0x28
    };
    // size about 0x8 (never allocated alone)
    struct SSegmentInfo {

        unsigned int m_unk_0; // +0x0
        unsigned int m_unk_4; // +0x4
    };
    virtual ~CBatchMesh(); // slot +0x00 0x3357ae
    virtual boost::intrusive_ptr<glitch::scene::IMesh> clone() const; // slot +0x0C 0x334afe
    virtual unsigned int getMeshBufferCount() const; // slot +0x10 0x335120
    virtual boost::intrusive_ptr<glitch::scene::CMeshBuffer> getMeshBuffer(unsigned int) const; // slot +0x14 0x334ada
    virtual boost::intrusive_ptr<glitch::video::CMaterial> getMaterial(unsigned int) const; // slot +0x18 0x33515c
    virtual boost::intrusive_ptr<glitch::video::CMaterialVertexAttributeMap> getMaterialVertexAttributeMap(unsigned int) const; // slot +0x1C 0x335138
    virtual void setMaterial(unsigned int, const boost::intrusive_ptr<glitch::video::CMaterial> &, const boost::intrusive_ptr<glitch::video::CMaterialVertexAttributeMap> &); // slot +0x20 0x335860
    virtual const glitch::core::aabbox3df &getBoundingBox() const; // slot +0x24 0x3350ec
    virtual void setBoundingBox(const glitch::core::aabbox3df &); // slot +0x28 0x334aa2
    virtual void load(glitch::io::IReadFile *, glitch::video::IVideoDriver *, glitch::io::IFileSystem *, glitch::collada::CRootSceneNode *, glitch::collada::CColladaFactory *); // slot +0x30 0x336456
    virtual void save(glitch::io::IWriteFile *, glitch::video::IVideoDriver *, glitch::os::E_ENDIAN, bool, bool) const; // slot +0x34 0x337022
    HEADER_INLINE virtual void getIndexRange(unsigned int &, unsigned int &, const glitch::scene::CBatchMesh::SSegment *) const; // slot +0x38 0x3379d0
    HEADER_INLINE virtual void init(); // slot +0x3C 0x3379e8
    HEADER_INLINE virtual void saveSegmentExtraData(const void *, glitch::io::IWriteFile *, bool) const; // slot +0x40 0x3379ee
    HEADER_INLINE virtual void loadSegmentExtraData(void *, glitch::io::IReadFile *, bool); // slot +0x44 0x3379f4

    CBatchMesh(); // 0x3349e0
    SSegment &getSegment(unsigned int index) // only inlined in the original
    {
        const SSegmentInfo &info = m_unk_14[index];
        return reinterpret_cast<SSegment &>(m_unk_8[(m_unk_20[info.m_unk_0].m_unk_C + info.m_unk_4) * m_unk_70]);
    }
    SSegment &getSegment(unsigned int batch, unsigned int index) { return reinterpret_cast<SSegment &>(m_unk_8[(m_unk_20[batch].m_unk_C + index) * m_unk_70]); } // only inlined in the original
    const SSegment &getSegment(unsigned int batch, unsigned int index) const { return reinterpret_cast<const SSegment &>(m_unk_8[(m_unk_20[batch].m_unk_C + index) * m_unk_70]); } // only inlined in the original
    const SSegment &getSegment(unsigned int index) const // only inlined in the original
    {
        const SSegmentInfo &info = m_unk_14[index];
        return reinterpret_cast<const SSegment &>(m_unk_8[(m_unk_20[info.m_unk_0].m_unk_C + info.m_unk_4) * m_unk_70]);
    }
    const boost::intrusive_ptr<glitch::scene::CMeshBuffer> &getSegmentBuffer(unsigned int index) const // only inlined in the original
    {
        const SSegment &segment = getSegment(index);
        return m_unk_20[(*segment.m_unk_0)[segment.m_unk_4].m_unk_0].m_referenceCounted;
    }
    void updateBoundingBox() const; // 0x334e36
    int addSegment(unsigned short, unsigned int, short); // 0x335180
    void initStaticSegmentBoundingBoxes(); // 0x335314
    int sortBatches(const glitch::video::IVideoDriver *, unsigned int *); // 0x3358f0
    int sort(const glitch::video::IVideoDriver *); // 0x33598e
    int addBatch(); // 0x336ea2
    void setBuffer(unsigned int, const boost::intrusive_ptr<glitch::scene::CMeshBuffer> &, const boost::intrusive_ptr<glitch::video::CMaterial> &); // 0x336f0c
    HEADER_INLINE void getSegmentBoundingBox(unsigned int, unsigned int, glitch::core::aabbox3df &) const; // 0x337d98
    HEADER_INLINE void getSegmentBoundingBox(void *, glitch::core::aabbox3df &) const; // 0x33aa0e
    HEADER_INLINE glitch::core::vector3df getSegmentCenter(void *) const; // 0x33aaee

    std::vector<unsigned char, glitch::core::SAllocator<unsigned char> > m_unk_8; // +0x8
    std::vector<glitch::scene::CBatchMesh::SSegmentInfo, glitch::core::SAllocator<glitch::scene::CBatchMesh::SSegmentInfo> > m_unk_14; // +0x14
    std::vector<glitch::scene::CBatchMesh::SBatch, glitch::core::SAllocator<glitch::scene::CBatchMesh::SBatch> > m_unk_20; // +0x20
    std::vector<glitch::core::aabbox3df, glitch::core::SAllocator<glitch::core::aabbox3df> > m_unk_2C; // +0x2C
    glitch::core::aabbox3df m_unk_38; // +0x38
    glitch::core::aabbox3df m_unk_50; // +0x50
    int m_unk_68; // +0x68
    int m_unk_6C; // +0x6C
    int m_unk_70; // +0x70
    bool m_unk_74; // +0x74
    int m_unk_78; // +0x78
};
}}
SIZE_IS(glitch::scene::CBatchMesh, 0x7C);
AT(glitch::scene::CBatchMesh, m_unk_8, 0x8);
AT(glitch::scene::CBatchMesh, m_unk_50, 0x50);
AT(glitch::scene::CBatchMesh, m_unk_78, 0x78);
SIZE_IS(glitch::scene::CBatchMesh::SBatch, 0x14); // estimated
AT(glitch::scene::CBatchMesh::SBatch, m_referenceCounted, 0x0);
AT(glitch::scene::CBatchMesh::SBatch, m_unk_C, 0xC);
AT(glitch::scene::CBatchMesh::SBatch, m_unk_10, 0x10);
SIZE_IS(glitch::scene::CBatchMesh::SSegment, 0x2C); // estimated
AT(glitch::scene::CBatchMesh::SSegment, m_unk_0, 0x0);
AT(glitch::scene::CBatchMesh::SSegment, m_unk_1C, 0x1C);
AT(glitch::scene::CBatchMesh::SSegment, m_unk_28, 0x28);
SIZE_IS(glitch::scene::CBatchMesh::SSegmentInfo, 0x8); // estimated
AT(glitch::scene::CBatchMesh::SSegmentInfo, m_unk_0, 0x0);
AT(glitch::scene::CBatchMesh::SSegmentInfo, m_unk_4, 0x4);
