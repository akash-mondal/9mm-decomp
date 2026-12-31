#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/video/SColor.h"
#include "glitch/core/aabbox3d.h"
#include "glitch/core/quaternion.h"
#include "glitch/core/vector3d.h"
#include "glitch/scene/ISceneNode.h"
#include "glitch/scene/CMesh.h"

namespace glitch { namespace scene {
// size 0x1E8
struct CTerrainSceneNode : glitch::scene::ISceneNode {
    struct STerrainData;
    // size 0x38
    struct SPatch {
        SPatch() : m_currentLOD(-1), m_top(0), m_bottom(0), m_right(0), m_left(0) {}

        int m_currentLOD; // +0x0
        glitch::core::aabbox3df m_boundingBox; // +0x4
        glitch::core::vector3df m_center; // +0x1C
        SPatch *m_top; // +0x28
        SPatch *m_bottom; // +0x2C
        SPatch *m_right; // +0x30
        SPatch *m_left; // +0x34
    };
    // size about 0x7C (never allocated alone)
    struct STerrainData {
        HEADER_INLINE STerrainData(int patchSize, int maxLOD, const glitch::core::vector3df &position, const glitch::core::quaternion &rotation, const glitch::core::vector3df &scale) // 0x36256e
            : m_unk_0(0), m_unk_4(position), m_quaternion(rotation), m_unk_20(0.0f, 0.0f, 0.0f), m_unk_2C(scale), m_unk_38(0.0f, 0.0f, 0.0f), m_unk_44(patchSize), m_unk_48(patchSize - 1), m_unk_4C(0), m_unk_50(maxLOD), m_unk_54(99999.9f, 99999.9f, 99999.9f, -99999.9f, -99999.9f, -99999.9f), m_unk_78(0) {}

        int m_unk_0; // +0x0
        glitch::core::vector3df m_unk_4; // +0x4
        glitch::core::quaternion m_quaternion; // +0x10
        glitch::core::vector3df m_unk_20; // +0x20, the rotation pivot
        glitch::core::vector3df m_unk_2C; // +0x2C
        glitch::core::vector3df m_unk_38; // +0x38, the center
        int m_unk_44; // +0x44
        int m_unk_48; // +0x48
        int m_unk_4C; // +0x4C
        int m_unk_50; // +0x50
        glitch::core::aabbox3df m_unk_54; // +0x54
        std::vector<double, glitch::core::SAllocator<double> > m_unk_6C; // +0x6C
        glitch::scene::CTerrainSceneNode::SPatch *m_unk_78; // +0x78
    };
    virtual void serializeAttributes(glitch::io::IAttributes *, glitch::io::SAttributeReadWriteOptions * = 0) const; // slot +0x00 0x35f5ce
    virtual void deserializeAttributes(glitch::io::IAttributes *, glitch::io::SAttributeReadWriteOptions * = 0); // slot +0x04 0x36235c
    virtual ~CTerrainSceneNode(); // slot +0x08 0x3605b0
    virtual bool onRegisterSceneNode(); // slot +0x10 0x35fab0
    virtual void render(void *); // slot +0x1C 0x35faec
    virtual const glitch::core::aabbox3df &getBoundingBox() const; // slot +0x30 0x35f37a
    HEADER_INLINE virtual boost::intrusive_ptr<glitch::video::CMaterial> getMaterial(unsigned int) const; // slot +0x84 0x362db6
    HEADER_INLINE virtual unsigned int getMaterialCount() const; // slot +0x88 0x362646
    HEADER_INLINE virtual const glitch::core::vector3df &getScale() const; // slot +0x90 0x36253a
    virtual void setScale(const glitch::core::vector3df &); // slot +0x94 0x360490
    HEADER_INLINE virtual const glitch::core::quaternion &getRotation() const; // slot +0x98 0x362548
    virtual void setRotation(const glitch::core::quaternion &); // slot +0x9C 0x36044a
    HEADER_INLINE virtual const glitch::core::vector3df &getPosition() const; // slot +0xA0 0x362556
    virtual void setPosition(const glitch::core::vector3df &); // slot +0xA4 0x36040e
    HEADER_INLINE virtual glitch::scene::E_SCENE_NODE_TYPE getType() const; // slot +0xBC 0x362564
    virtual glitch::scene::CTerrainSceneNode *clone(glitch::scene::ISceneNode *); // slot +0xF4 0x3620d2
    HEADER_INLINE virtual boost::intrusive_ptr<glitch::scene::CMeshBuffer> getRenderBuffer() const; // slot +0xF8 0x362628

    CTerrainSceneNode(const boost::intrusive_ptr<glitch::io::IFileSystem> &, int, unsigned int, int, glitch::scene::E_TERRAIN_PATCH_SIZE, const glitch::core::vector3df &, const glitch::core::quaternion &, const glitch::core::vector3df &); // 0x360668
    unsigned int getIndex(int, int, int, unsigned int, unsigned int) const; // 0x35f388
    void createPatches(); // 0x35f474
    void preRenderIndicesCalculations(); // 0x35f538
    void calculateDistanceThresholds(bool = false); // 0x35f65c
    void preRenderLODCalculations(); // 0x35f718
    void calculatePatchData(); // 0x35fc38
    void scaleTexture(float = 1.0f, float = 0.0f); // 0x35ffc8
    void applyTransformation(); // 0x360184
    void calculateNormals(const boost::intrusive_ptr<glitch::scene::CMeshBuffer> &); // 0x36093c
    void smoothTerrain(const boost::intrusive_ptr<glitch::scene::CMeshBuffer> &, int); // 0x3612ba
    bool loadHeightMap(glitch::io::IReadFile *, glitch::video::SColor = video::SColor ( 255, 255, 255, 255 ), int = 0); // 0x3613c2
    template<typename M0> void preRenderIndicesCalculationsDirect(M0 *); // 0x36265e
    float getHeight(float x, float z) const; // not in the program: the linker removed it
    int getCurrentLODOfPatches(std::vector<int, glitch::core::SAllocator<int> > &) const; // not in the program: the linker removed it

    glitch::scene::CTerrainSceneNode::STerrainData m_terrainData; // +0x118
    boost::intrusive_ptr<glitch::scene::CMesh> m_mesh; // +0x194
    boost::intrusive_ptr<glitch::scene::CMeshBuffer> m_meshBuffer; // +0x198
    int m_unk_19C; // +0x19C
    int m_unk_1A0; // +0x1A0
    bool m_unk_1A4; // +0x1A4
    bool m_unk_1A5; // +0x1A5
    bool m_unk_1A6; // +0x1A6
    bool m_unk_1A7; // +0x1A7
    glitch::core::vector3df m_unk_1A8; // +0x1A8, the last camera position
    glitch::core::vector3df m_unk_1B4; // +0x1B4, the last camera rotation
    float m_unk_1C0; // +0x1C0
    float m_unk_1C4; // +0x1C4
    float m_unk_1C8; // +0x1C8
    float m_unk_1CC; // +0x1CC
    float m_textureScale1; // +0x1D0
    float m_textureScale2; // +0x1D4
    glitch::core::stringc m_heightmap; // +0x1D8
    boost::intrusive_ptr<glitch::io::IFileSystem> m_heightmap_1DC; // +0x1DC
};
}}
SIZE_IS(glitch::scene::CTerrainSceneNode, 0x1E8);
AT(glitch::scene::CTerrainSceneNode, m_terrainData, 0x118);
AT(glitch::scene::CTerrainSceneNode, m_heightmap_1DC, 0x1DC);
SIZE_IS(glitch::scene::CTerrainSceneNode::STerrainData, 0x7C); // estimated
AT(glitch::scene::CTerrainSceneNode::STerrainData, m_unk_0, 0x0);
AT(glitch::scene::CTerrainSceneNode::STerrainData, m_unk_78, 0x78);
