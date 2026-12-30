#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/scene/IAnimatedMeshSceneNode.h"

namespace glitch { namespace scene {
// size 0x164
struct CAnimatedMeshSceneNode : glitch::scene::IAnimatedMeshSceneNode {
    virtual void serializeAttributes(glitch::io::IAttributes *, glitch::io::SAttributeReadWriteOptions * = 0) const; // slot +0x00 0x333a30
    virtual void deserializeAttributes(glitch::io::IAttributes *, glitch::io::SAttributeReadWriteOptions * = 0); // slot +0x04 0x333db2
    virtual ~CAnimatedMeshSceneNode(); // slot +0x08 0x3345a2
    virtual bool onRegisterSceneNode(); // slot +0x10 0x333f10
    virtual void onAnimate(unsigned int); // slot +0x14 0x3337e2
    virtual void render(void *); // slot +0x1C 0x33421a
    virtual const glitch::core::aabbox3df &getBoundingBox() const; // slot +0x30 0x333932
    virtual bool removeChild(glitch::scene::ISceneNode *); // slot +0x60 0x333818
    virtual boost::intrusive_ptr<glitch::video::CMaterial> getMaterial(unsigned int) const; // slot +0x84 0x3338da
    virtual unsigned int getMaterialCount() const; // slot +0x88 0x33394a
    HEADER_INLINE virtual glitch::scene::E_SCENE_NODE_TYPE getType() const; // slot +0xBC 0x334636
    virtual glitch::scene::ISceneNode *clone(); // slot +0xC0 0x3340d6
    virtual void setCurrentFrame(float); // slot +0xF4 0x333864
    virtual bool setFrameLoop(int, int); // slot +0xF8 0x33396a
    virtual void setAnimationSpeed(float); // slot +0xFC 0x333766
    virtual glitch::scene::CShadowVolumeSceneNode *addShadowVolumeSceneNode(const boost::intrusive_ptr<const glitch::scene::IMesh> &, int, bool = true, float = 10000.0f); // slot +0x100 0x333afc
    virtual float getFrameNr() const; // slot +0x104 0x333590
    virtual int getStartFrame() const; // slot +0x108 0x33374a
    virtual int getEndFrame() const; // slot +0x10C 0x333758
    virtual void setLoopMode(bool); // slot +0x110 0x333784
    virtual void setAnimationEndCallback(glitch::scene::IAnimationEndCallBack * = 0); // slot +0x114 0x333796
    virtual void setMesh(const boost::intrusive_ptr<glitch::scene::IAnimatedMesh> &); // slot +0x118 0x333c28
    HEADER_INLINE virtual boost::intrusive_ptr<glitch::scene::IAnimatedMesh> getMesh() const; // slot +0x11C 0x334640
    virtual void setRenderFromIdentity(bool); // slot +0x120 0x3337d0

    CAnimatedMeshSceneNode(const boost::intrusive_ptr<glitch::scene::IAnimatedMesh> &, int, const glitch::core::vector3df &, const glitch::core::quaternion &, const glitch::core::vector3df &); // 0x333c8c
    float buildFrameNr(unsigned int); // 0x33359e
    void beginTransition(); // only inlined in the original

    boost::intrusive_ptr<glitch::scene::IAnimatedMesh> m_unk_118; // +0x118
    unsigned int m_unk_11C; // +0x11C
    int m_startFrame; // +0x120
    int m_endFrame; // +0x124
    float m_framesPerSecond; // +0x128
    float m_frameNr; // +0x12C
    int m_unk_130; // +0x130
    float m_unk_134; // +0x134
    float m_unk_138; // +0x138
    bool m_looping; // +0x13C
    glitch::scene::IAnimationEndCallBack *m_animationEndCallBack; // +0x140
    int m_unk_144; // +0x144
    glitch::scene::CShadowVolumeSceneNode *m_shadowVolumeSceneNode; // +0x148
    std::vector<glitch::core::matrix4, glitch::core::SAlignedAllocator<glitch::core::matrix4, 4> > m_unk_14C; // +0x14C
    bool m_renderFromIdentity; // +0x158
};
}}
SIZE_IS(glitch::scene::CAnimatedMeshSceneNode, 0x164);
AT(glitch::scene::CAnimatedMeshSceneNode, m_unk_118, 0x118);
AT(glitch::scene::CAnimatedMeshSceneNode, m_unk_134, 0x134);
AT(glitch::scene::CAnimatedMeshSceneNode, m_renderFromIdentity, 0x158);
