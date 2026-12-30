#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/IReferenceCounted.h"
#include "glitch/scene/ISceneCollisionManager.h"
#include "glitch/core/triangle3d.h"
#include "glitch/core/vector3d.h"

namespace glitch { namespace scene {
// size 0x1C
struct CSceneCollisionManager : glitch::scene::ISceneCollisionManager {
    struct SCollisionData;
    // size about 0x8C (never allocated alone)
    struct SCollisionData {
        HEADER_INLINE SCollisionData(); // 0x34e36c

        float m_unk_0; // +0x0
        float m_unk_4; // +0x4
        float m_unk_8; // +0x8
        float m_unk_C; // +0xC
        float m_unk_10; // +0x10
        float m_unk_14; // +0x14
        float m_unk_18; // +0x18
        float m_unk_1C; // +0x1C
        float m_unk_20; // +0x20
        float m_unk_24; // +0x24
        float m_unk_28; // +0x28
        float m_unk_2C; // +0x2C
        glitch::core::vector3df m_unk_30; // +0x30
        float m_unk_3C; // +0x3C
        float m_unk_40; // +0x40
        float m_unk_44; // +0x44
        bool m_unk_48; // +0x48
        float m_unk_4C; // +0x4C
        float m_unk_50; // +0x50
        float m_unk_54; // +0x54
        float m_unk_58; // +0x58
        glitch::core::triangle3df m_unk_5C; // +0x5C
        int m_unk_80; // +0x80
        float m_unk_84; // +0x84
        int m_unk_88; // +0x88
    };
    virtual ~CSceneCollisionManager(); // slot +0x00 0x34b950
    virtual bool getCollisionPoint(const glitch::core::line3df &, glitch::scene::ITriangleSelector *, glitch::core::vector3df &, glitch::core::triangle3df &); // slot +0x0C 0x34b98a
    virtual glitch::core::vector3df getCollisionResultPosition(glitch::scene::ITriangleSelector *, const glitch::core::vector3df &, const glitch::core::vector3df &, const glitch::core::vector3df &, glitch::core::triangle3df &, bool &, float, const glitch::core::vector3df &); // slot +0x10 0x34e2d2
    virtual glitch::core::aabbox3df getRayFromScreenCoordinates(glitch::core::position2d<int>, glitch::scene::ICameraSceneNode *); // slot +0x14 0x34d36e
    virtual glitch::core::position2d<int> getScreenCoordinatesFrom3DPosition(glitch::core::vector3df, glitch::scene::ICameraSceneNode *); // slot +0x18 0x34d652
    virtual glitch::scene::ISceneNode *getSceneNodeFromScreenCoordinatesBB(glitch::core::position2d<int>, int, bool); // slot +0x1C 0x34b88c
    virtual int getSceneNodeFromRayBB(glitch::core::line3df, int, bool, glitch::scene::ISceneNode *); // slot +0x20 0x34c538
    virtual glitch::scene::ISceneNode *getSceneNodeFromCameraBB(glitch::scene::ICameraSceneNode *, int, bool); // slot +0x24 0x34bf86

    CSceneCollisionManager(glitch::scene::CSceneManager *, glitch::video::IVideoDriver *); // 0x34d824
    void getPickedNodeBB(glitch::scene::ISceneNode *, const glitch::core::line3df &, int, bool, float &, glitch::scene::ISceneNode *&); // 0x34c10c
    void testTriangleIntersection(glitch::scene::CSceneCollisionManager::SCollisionData *, const glitch::core::triangle3df &); // 0x34c59a
    glitch::core::vector3df collideWithWorld(int, glitch::scene::CSceneCollisionManager::SCollisionData &, glitch::core::vector3df, glitch::core::vector3df); // 0x34d862
    glitch::core::vector3df collideEllipsoidWithWorld(glitch::scene::ITriangleSelector *, const glitch::core::vector3df &, const glitch::core::vector3df &, const glitch::core::vector3df &, float, const glitch::core::vector3df &, glitch::core::triangle3df &, bool &); // 0x34de5c
    HEADER_INLINE bool getLowestRoot(float, float, float, float, float *); // 0x34e40a

    glitch::scene::CSceneManager *m_sceneManager; // +0x8
    glitch::video::IVideoDriver *m_videoDriver; // +0xC
    std::vector<glitch::core::triangle3df, glitch::core::SAllocator<glitch::core::triangle3df> > m_unk_10; // +0x10
};
}}
SIZE_IS(glitch::scene::CSceneCollisionManager, 0x1C);
AT(glitch::scene::CSceneCollisionManager, m_sceneManager, 0x8);
AT(glitch::scene::CSceneCollisionManager, m_unk_10, 0x10);
SIZE_IS(glitch::scene::CSceneCollisionManager::SCollisionData, 0x8C); // estimated
AT(glitch::scene::CSceneCollisionManager::SCollisionData, m_unk_0, 0x0);
AT(glitch::scene::CSceneCollisionManager::SCollisionData, m_unk_30, 0x30);
AT(glitch::scene::CSceneCollisionManager::SCollisionData, m_unk_88, 0x88);
