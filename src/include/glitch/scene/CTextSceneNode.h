#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/core/aabbox3d.h"
#include "glitch/scene/ITextSceneNode.h"
#include "glitch/video/SColor.h"

namespace glitch { namespace scene {
// size 0x14C
struct CTextSceneNode : glitch::scene::ITextSceneNode {
    virtual ~CTextSceneNode(); // slot +0x00 0x3634fe
    virtual void setText(const wchar_t *); // slot +0x08 0x36342c
    virtual void setTextColor(glitch::video::SColor); // slot +0x0C 0x3631b2
    virtual bool onRegisterSceneNode(); // slot +0x10 0x3632d2
    virtual void render(void *); // slot +0x14 0x3631d0
    virtual const glitch::core::aabbox3df &getBoundingBox() const; // slot +0x18 0x3631a4
    HEADER_INLINE virtual glitch::scene::E_SCENE_NODE_TYPE getType() const; // slot +0x1C 0x363588

    CTextSceneNode(int, glitch::gui::IGUIFont *, glitch::scene::ISceneCollisionManager *, const glitch::core::vector3df &, const wchar_t *, glitch::video::SColor); // 0x36333c

    glitch::core::stringw m_unk_11C; // +0x11C
    glitch::video::SColor m_textColor; // +0x120
    glitch::gui::IGUIFont *m_iguiFont; // +0x124
    glitch::scene::ISceneCollisionManager *m_sceneCollisionManager; // +0x128
    float m_boundingBox; // +0x12C
    float m_unk_130; // +0x130
    float m_unk_134; // +0x134
    float m_unk_138; // +0x138
    float m_unk_13C; // +0x13C
    float m_unk_140; // +0x140
};
}}
SIZE_IS(glitch::scene::CTextSceneNode, 0x14C);
AT(glitch::scene::CTextSceneNode, m_unk_11C, 0x11C);
AT(glitch::scene::CTextSceneNode, m_unk_130, 0x130);
AT(glitch::scene::CTextSceneNode, m_unk_140, 0x140);
