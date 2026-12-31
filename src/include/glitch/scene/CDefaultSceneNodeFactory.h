#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/scene/ISceneNodeFactory.h"
#include "glitch/scene/CCameraSceneNode.h"

namespace glitch { namespace scene {
// size 0x20
struct CDefaultSceneNodeFactory : glitch::scene::ISceneNodeFactory {
    struct SSceneNodeTypePair;
    // size about 0x8 (never allocated alone)
    struct SSceneNodeTypePair {
        SSceneNodeTypePair(glitch::scene::E_SCENE_NODE_TYPE type, const char *name) : m_unk_0(type), m_unk_4(name) {}

        glitch::scene::E_SCENE_NODE_TYPE m_unk_0; // +0x0
        glitch::core::stringc m_unk_4; // +0x4
    };
    HEADER_INLINE virtual ~CDefaultSceneNodeFactory() HEADER_EMPTY_BODY // slot +0x00 0x3f330
    virtual glitch::scene::ISceneNode *addSceneNode(glitch::scene::E_SCENE_NODE_TYPE, glitch::scene::ISceneNode * = 0); // slot +0x0C 0x33dbb6
    virtual glitch::scene::ISceneNode *addSceneNode(const char *, glitch::scene::ISceneNode * = 0); // slot +0x10 0x33dae2
    virtual unsigned int getCreatableSceneNodeTypeCount() const; // slot +0x14 0x33db6c
    virtual glitch::scene::E_SCENE_NODE_TYPE getCreateableSceneNodeType(unsigned int) const; // slot +0x18 0x33db46
    virtual const char *getCreateableSceneNodeTypeName(unsigned int) const; // slot +0x1C 0x33db22
    virtual const char *getCreateableSceneNodeTypeName(glitch::scene::E_SCENE_NODE_TYPE) const; // slot +0x20 0x33db7e

    CDefaultSceneNodeFactory(glitch::scene::CSceneManager *, glitch::gui::ICursorControl *, const boost::intrusive_ptr<glitch::io::IFileSystem> &); // 0x33e470
    glitch::scene::E_SCENE_NODE_TYPE getTypeFromName(const char *) const; // 0x33da90

    std::vector<glitch::scene::CDefaultSceneNodeFactory::SSceneNodeTypePair, glitch::core::SAllocator<glitch::scene::CDefaultSceneNodeFactory::SSceneNodeTypePair> > m_unk_8; // +0x8
    glitch::scene::CSceneManager *m_sceneManager; // +0x14
    glitch::gui::ICursorControl *m_cursorControl; // +0x18
    boost::intrusive_ptr<glitch::io::IFileSystem> m_unk_1C; // +0x1C
};
}}
SIZE_IS(glitch::scene::CDefaultSceneNodeFactory, 0x20);
AT(glitch::scene::CDefaultSceneNodeFactory, m_unk_8, 0x8);
AT(glitch::scene::CDefaultSceneNodeFactory, m_unk_1C, 0x1C);
SIZE_IS(glitch::scene::CDefaultSceneNodeFactory::SSceneNodeTypePair, 0x8); // estimated
AT(glitch::scene::CDefaultSceneNodeFactory::SSceneNodeTypePair, m_unk_0, 0x0);
AT(glitch::scene::CDefaultSceneNodeFactory::SSceneNodeTypePair, m_unk_4, 0x4);
