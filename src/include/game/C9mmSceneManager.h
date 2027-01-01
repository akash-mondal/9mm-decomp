#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/scene/SViewFrustum.h"
#include "glitch/scene/CSceneManager.h"

// size 0x1D4
struct C9mmSceneManager : glitch::scene::CSceneManager {
    virtual ~C9mmSceneManager(); // slot +0x08 0x1c7aee
    virtual unsigned int registerNodeForRendering(glitch::scene::ISceneNode *, const boost::intrusive_ptr<glitch::video::CMaterial> &, void *, glitch::scene::E_SCENE_NODE_RENDER_PASS, const glitch::core::vector3df *, int); // slot +0x24 0x1c81d8
    virtual void registerSceneNodes(glitch::scene::ISceneNode *); // slot +0x28 0x1c7a16
    virtual void drawAll(glitch::scene::ISceneNode *); // slot +0x3C 0x1c80aa
    virtual void setupCamera(); // slot +0x44 0x1c74e2
    virtual void renderLists(glitch::video::IVideoDriver *); // slot +0x48 0x1c7610
    virtual void clear(); // slot +0x68 0x1c75ce

    C9mmSceneManager(glitch::video::IVideoDriver *, boost::intrusive_ptr<glitch::io::IFileSystem>, glitch::gui::ICursorControl *, glitch::scene::IMeshCache *, glitch::gui::IGUIEnvironment *); // 0x1c7bd6
    bool hasRefractionObjects(); // 0x1c74aa
    void switchToCinematicCamera(glitch::collada::CCameraSceneNode *); // 0x1c75a8
    void switchToNormalCamera(); // 0x1c7798
    bool isCulled(const glitch::scene::ISceneNode *); // 0x1c77da
    void drawAllRefraction(bool); // 0x1c7e8e

    CGlobalRootSceneNode *m_globalRootSceneNode; // +0x1AC
    std::vector<glitch::scene::SViewFrustum> *m_zoneViewFrustums; // +0x1B0
    std::vector<glitch::scene::CSceneManager::SDefaultNodeEntry, glitch::core::SAllocator<glitch::scene::CSceneManager::SDefaultNodeEntry> > m_unk_1B4; // +0x1B4
    std::vector<glitch::scene::CSceneManager::SDefaultNodeEntry, glitch::core::SAllocator<glitch::scene::CSceneManager::SDefaultNodeEntry> > m_unk_1C0; // +0x1C0
};
SIZE_IS(C9mmSceneManager, 0x1D4);
AT(C9mmSceneManager, m_unk_1B4, 0x1B4);
AT(C9mmSceneManager, m_unk_1C0, 0x1C0);
