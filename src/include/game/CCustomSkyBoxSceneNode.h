#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/scene/ISceneNode.h"

// size 0x150
struct CCustomSkyBoxSceneNode : glitch::scene::ISceneNode {
    virtual ~CCustomSkyBoxSceneNode(); // slot +0x08 0x2ba50
    virtual bool onRegisterSceneNode(); // slot +0x10 0x2b2e4
    virtual void onAnimate(unsigned int); // slot +0x14 0x2b24c
    virtual void render(void *); // slot +0x1C 0x2b374
    virtual const glitch::core::aabbox3df &getBoundingBox() const; // slot +0x30 0x2b234
    HEADER_INLINE virtual glitch::scene::E_SCENE_NODE_TYPE getType() const; // slot +0xBC 0x2bb88
    virtual bool clone(glitch::scene::ISceneNode *, glitch::scene::CSceneManager *); // slot +0xF4 0x2b26a
    virtual void setIgnoreCamZ(bool); // slot +0xF8 0x2b222

    CCustomSkyBoxSceneNode(const char *, int); // 0x2b836
    void collectSkyboxNodes(glitch::scene::ISceneNode *); // 0x2b272

    glitch::scene::ISceneNode *m_sceneNode; // +0x118
    char pad_11C[4]; // +0x11C
    float m_unk_120; // +0x120
    float m_unk_124; // +0x124
    float m_unk_128; // +0x128
    float m_unk_12C; // +0x12C
    float m_unk_130; // +0x130
    float m_unk_134; // +0x134
    bool m_ignoreCamZ; // +0x138
    std::vector<SkyboxNodeEntry> m_unk_13C; // +0x13C
};
SIZE_IS(CCustomSkyBoxSceneNode, 0x150);
AT(CCustomSkyBoxSceneNode, m_sceneNode, 0x118);
AT(CCustomSkyBoxSceneNode, m_unk_12C, 0x12C);
AT(CCustomSkyBoxSceneNode, m_unk_13C, 0x13C);
