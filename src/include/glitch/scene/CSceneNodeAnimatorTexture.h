#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/scene/ISceneNodeAnimator.h"

namespace glitch { namespace scene {
// size 0x30
struct CSceneNodeAnimatorTexture : glitch::scene::ISceneNodeAnimator {
    virtual void serializeAttributes(glitch::io::IAttributes *, glitch::io::SAttributeReadWriteOptions * = 0) const; // slot +0x00 0x35a526
    virtual void deserializeAttributes(glitch::io::IAttributes *, glitch::io::SAttributeReadWriteOptions * = 0); // slot +0x04 0x35a75e
    virtual ~CSceneNodeAnimatorTexture(); // slot +0x08 0x35a710
    virtual void animateNode(glitch::scene::ISceneNode *, unsigned int); // slot +0x10 0x35a45a
    virtual void updateTime(unsigned int); // slot +0x14 0x35a454
    virtual glitch::scene::ISceneNodeAnimator *createClone(); // slot +0x18 0x35a914
    HEADER_INLINE virtual glitch::scene::E_SCENE_NODE_ANIMATOR_TYPE getType() const; // slot +0x24 0x35a960

    CSceneNodeAnimatorTexture(const std::vector<boost::intrusive_ptr<glitch::video::ITexture>, glitch::core::SAllocator<boost::intrusive_ptr<glitch::video::ITexture> > > &, int, bool, unsigned int); // 0x35a868
    void clearTextures(); // 0x35a644

    std::vector<boost::intrusive_ptr<glitch::video::ITexture>, glitch::core::SAllocator<boost::intrusive_ptr<glitch::video::ITexture> > > m_unk_C; // +0xC
    int m_timePerFrame; // +0x18
    unsigned int m_unk_1C; // +0x1C
    int m_unk_20; // +0x20
    bool m_loop; // +0x24
};
}}
SIZE_IS(glitch::scene::CSceneNodeAnimatorTexture, 0x30);
AT(glitch::scene::CSceneNodeAnimatorTexture, m_unk_C, 0xC);
AT(glitch::scene::CSceneNodeAnimatorTexture, m_unk_1C, 0x1C);
AT(glitch::scene::CSceneNodeAnimatorTexture, m_loop, 0x24);
