#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/vector3d.h"
#include "glitch/core/quaternion.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace glitch { namespace collada {
// how a node turns towards the camera, read by CBillboardSceneNode
struct SBillboard {
    enum { TYPE_AXIAL = 2, FACING_VIEW_PLANE = 2 };
    int m_type; // +0x0
    int m_facing; // +0x4
    glitch::core::vector3df m_front; // +0x8
    glitch::core::vector3df m_axis; // +0x14
};
// size about 0x50 (never allocated alone)
struct SNode {
    // what stands at a node: a type and the description that belongs to it
    struct SInstance {
        enum { CAMERA = 1, CONTROLLER = 2, GEOMETRY = 3, LIGHT = 4, VISUAL_SCENE = 6, EMITTER = 9, GNPS_EMITTER = 10, CORONAS = 11, FORCE = 12, MODULAR_SKIN = 13 };
        struct SUrl {
            const char *m_unk_0; // +0x0
            const char *m_url; // +0x4, starts with #
            char pad_8[0xC]; // +0x8
            int m_renderingLayer; // +0x14
        };
        int m_type; // +0x0
        union {
            SUrl *m_url; // +0x4
            glitch::collada::SInstanceController *m_controller;
            glitch::collada::SInstanceGeometry *m_geometry;
            glitch::collada::SInstanceEmitter *m_emitter;
            glitch::collada::SInstanceGNPSEmitter *m_gnpsEmitter;
            glitch::collada::SInstanceCoronas *m_coronas;
            glitch::collada::SInstanceModularSkin *m_modularSkin;
        };
    };

    glitch::core::vector3df getPosition() const { return m_unk_C; }
    glitch::core::quaternion getRotation() const { return m_unk_18; }
    glitch::core::vector3df getScale() const { return m_unk_28; }

    const char *m_unk_0; // +0x0
    const char *m_unk_4; // +0x4
    int m_unk_8; // +0x8
    glitch::core::vector3df m_unk_C; // +0xC
    glitch::core::quaternion m_unk_18; // +0x18
    glitch::core::vector3df m_unk_28; // +0x28
    int m_unk_34; // +0x34
    int m_unk_38; // +0x38
    SNode *m_unk_3C; // +0x3C
    int m_unk_40; // +0x40
    SInstance *m_unk_44; // +0x44
    void *m_unk_48; // +0x48
    SBillboard *m_unk_4C; // +0x4C, only of billboards
};
}}
SIZE_IS(glitch::collada::SNode, 0x50); // estimated
AT(glitch::collada::SNode, m_unk_0, 0x0);
AT(glitch::collada::SNode, m_unk_28, 0x28);
AT(glitch::collada::SNode, m_unk_4C, 0x4C);
