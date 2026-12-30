#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/scene/ISceneNode.h"

namespace glitch { namespace scene {
// size about 0x124 (never allocated alone)
struct IShadowVolumeSceneNode : glitch::scene::ISceneNode {
    virtual ~IShadowVolumeSceneNode(); // slot +0x08 0x3a5776
    virtual void setShadowMesh(const boost::intrusive_ptr<const glitch::scene::IMesh> &) = 0; // slot +0xF4
    virtual void updateShadowVolumes() = 0; // slot +0xF8
    virtual bool load(glitch::io::IReadFile *) = 0; // slot +0xFC
    virtual bool save(char *, bool, const glitch::core::matrix4 &) = 0; // slot +0x100

    IShadowVolumeSceneNode(int); // 0x3a54fc
    void unSetupMaterials(); // 0x3a5580
    void setupMaterials(glitch::video::IVideoDriver *); // 0x3a55b0

    static int MaterialCount; // 0x51ce80
    static unsigned char TechniqueDraw; // 0x51ce88
    static unsigned char TechniqueZFail[2]; // 0x51ce86
    static unsigned char TechniqueZPass[2]; // 0x51ce84
    static glitch::ISharedMemoryBlockHeader<glitch::video::CMaterial> *Material; // 0x598c5c

    bool m_unk_118; // +0x118
    char pad_119[3]; // +0x119
};
}}
SIZE_IS(glitch::scene::IShadowVolumeSceneNode, 0x124); // estimated
AT(glitch::scene::IShadowVolumeSceneNode, m_unk_118, 0x118);
