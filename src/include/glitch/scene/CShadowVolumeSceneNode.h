#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/core/aabbox3d.h"
#include "glitch/core/vector3d.h"
#include "glitch/scene/CMeshConnectivity.h"
#include "glitch/scene/IShadowVolumeSceneNode.h"
#include "glitch/video/CPrimitiveStream.h"

namespace glitch { namespace scene {
// size 0x17C
struct CShadowVolumeSceneNode : glitch::scene::IShadowVolumeSceneNode {
    struct SShadowVolume;
    struct SSilhouette;
    // size about 0x4C (never allocated alone)
    struct SShadowVolume {
        SShadowVolume(); // 0x35a9ee
        ~SShadowVolume(); // 0x35c836
        HEADER_INLINE SShadowVolume(const glitch::scene::CShadowVolumeSceneNode::SShadowVolume &); // 0x35dcb0
        HEADER_INLINE glitch::scene::CShadowVolumeSceneNode::SShadowVolume &operator=(const glitch::scene::CShadowVolumeSceneNode::SShadowVolume &); // 0x35df90

        glitch::scene::CShadowVolumeSceneNode::SSilhouette *m_meshConnectivity; // +0x0
        glitch::core::vector3df m_unk_4; // +0x4
        glitch::core::vector3df *m_unk_10; // +0x10, the vertices
        unsigned short *m_unk_14; // +0x14, the indices
        unsigned int m_unk_18; // +0x18, number of indices
        unsigned int m_unk_1C; // +0x1C, number of vertices
        boost::intrusive_ptr<glitch::video::CVertexStreams> m_unk_20; // +0x20
        boost::intrusive_ptr<glitch::video::IBuffer> m_unk_24; // +0x24
        boost::intrusive_ptr<glitch::video::IBuffer> m_referenceCounted; // +0x28
        glitch::video::CPrimitiveStream m_primitiveStream; // +0x2C
        unsigned short m_unk_44; // +0x44
        unsigned short m_unk_46; // +0x46
        unsigned short m_unk_48; // +0x48
    };
    // size about 0x28 (never allocated alone)
    struct SSilhouette {
        SSilhouette(const boost::intrusive_ptr<const glitch::scene::CMeshBuffer> &meshBuffer) : m_connectivity(meshBuffer), m_unk_24(0) {} // only inlined in the original
        ~SSilhouette(); // 0x35b606
        void createSilhouette(glitch::core::vector3df, glitch::video::E_LIGHT_TYPE, const boost::intrusive_ptr<const glitch::scene::CMeshBuffer> &); // 0x35c2d4

        glitch::scene::CMeshConnectivity m_connectivity; // +0x0
        std::vector<std::pair<unsigned short, unsigned short>, glitch::core::SAllocator<std::pair<unsigned short, unsigned short> > > m_unk_18; // +0x18, the edges of the silhouette
        bool *m_unk_24; // +0x24, for each triangle: turned away from the light
    };
    virtual ~CShadowVolumeSceneNode(); // slot +0x08 0x35c9b8
    virtual bool onRegisterSceneNode(); // slot +0x10 0x35c214
    virtual void render(void *); // slot +0x1C 0x35b638
    virtual const glitch::core::aabbox3df &getBoundingBox() const; // slot +0x30 0x35aa82
    HEADER_INLINE virtual glitch::scene::E_SCENE_NODE_TYPE getType() const; // slot +0xBC 0x35dca6
    virtual void setShadowMesh(const boost::intrusive_ptr<const glitch::scene::IMesh> &); // slot +0xF4 0x35c7fa
    virtual void updateShadowVolumes(); // slot +0xF8 0x35d836
    virtual bool load(glitch::io::IReadFile *); // slot +0xFC 0x35aa7a
    virtual int save(char *, bool, const glitch::core::matrix4 &); // slot +0x100 0x35b59e
    virtual int save(glitch::io::IWriteFile *, bool, const glitch::core::matrix4 &, glitch::os::E_ENDIAN); // slot +0x104 0x35b900

    CShadowVolumeSceneNode(glitch::video::IVideoDriver *, const boost::intrusive_ptr<const glitch::scene::IMesh> &, int, glitch::scene::E_SHADOW_VOLUME_TYPE, float); // 0x35b770
    glitch::core::vector3df getProjectedVertex(const glitch::core::vector3df &, const glitch::core::vector3df &, glitch::video::E_LIGHT_TYPE, bool); // 0x35aa90
    void createFacingTriangleVolume(const glitch::video::CPrimitiveStream::SMapBuffer<const unsigned short> &, unsigned int, const glitch::core::vector3df &, glitch::video::E_LIGHT_TYPE, glitch::scene::CShadowVolumeSceneNode::SShadowVolume *, bool); // 0x35abe6
    void createSilhouetteVolume(const boost::intrusive_ptr<const glitch::scene::CMeshBuffer> &, const glitch::video::CPrimitiveStream::SMapBuffer<const unsigned short> &, unsigned int, const glitch::core::vector3df &, glitch::video::E_LIGHT_TYPE, glitch::scene::CShadowVolumeSceneNode::SShadowVolume *, bool); // 0x35ca88
    void createShadowVolume(const boost::intrusive_ptr<const glitch::scene::CMeshBuffer> &, const glitch::core::vector3df &, glitch::video::E_LIGHT_TYPE); // 0x35d2be
    void calculateAdjacency(float epsilon); // only inlined in the original

    std::vector<glitch::scene::CShadowVolumeSceneNode::SShadowVolume, glitch::core::SAllocator<glitch::scene::CShadowVolumeSceneNode::SShadowVolume> > m_unk_11C; // +0x11C
    std::vector<boost::intrusive_ptr<glitch::video::CLight>, glitch::core::SAllocator<boost::intrusive_ptr<glitch::video::CLight> > > m_unk_128; // +0x128
    std::vector<glitch::core::plane3df, glitch::core::SAllocator<glitch::core::plane3df> > m_unk_134; // +0x134
    boost::intrusive_ptr<const glitch::scene::IMesh> m_mesh; // +0x140
    unsigned short *m_unk_144; // +0x144
    unsigned int m_unk_148; // +0x148
    unsigned int m_unk_14C; // +0x14C
    glitch::core::aabbox3df m_boundingBox; // +0x150
    float m_unk_168; // +0x168
    bool m_unk_16C; // +0x16C
    bool m_unk_16D; // +0x16D
    bool m_unk_16E; // +0x16E
    bool m_unk_16F; // +0x16F
    float m_unk_170; // +0x170
};
}}
SIZE_IS(glitch::scene::CShadowVolumeSceneNode, 0x17C);
AT(glitch::scene::CShadowVolumeSceneNode, m_unk_11C, 0x11C);
AT(glitch::scene::CShadowVolumeSceneNode, m_boundingBox, 0x150);
AT(glitch::scene::CShadowVolumeSceneNode, m_unk_170, 0x170);
SIZE_IS(glitch::scene::CShadowVolumeSceneNode::SShadowVolume, 0x4C); // estimated
AT(glitch::scene::CShadowVolumeSceneNode::SShadowVolume, m_meshConnectivity, 0x0);
AT(glitch::scene::CShadowVolumeSceneNode::SShadowVolume, m_unk_20, 0x20);
AT(glitch::scene::CShadowVolumeSceneNode::SShadowVolume, m_unk_48, 0x48);
SIZE_IS(glitch::scene::CShadowVolumeSceneNode::SSilhouette, 0x28); // estimated
