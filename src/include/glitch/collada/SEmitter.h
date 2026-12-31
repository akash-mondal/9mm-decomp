#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/res/SFixedVec.h"
#include "glitch/collada/SParticleAnimationScaling.h"

namespace glitch { namespace collada {
// size about 0x90 (never allocated alone)
struct SEmitter {
    // the thing that is drawn for each particle
    struct SShape {
        union {
            int m_type; // +0x0
            const char *m_nodeUrl; // starts with #
        };
        union {
            unsigned int m_axisFlags; // +0x4
            const glitch::collada::SInstanceGeometry *m_instanceGeometry;
            const char *const *m_geometryNode; // the second word is the address of the geometry
        };
        int m_axisMode; // +0x8
        glitch::core::vector3df m_side; // +0xC
        glitch::core::vector3df m_up; // +0x18
    };
    // a direction and how far it may differ
    struct SAxis {
        glitch::res::SFixedVec<float, 3> m_direction; // +0x0
        float m_variation; // +0xC
    };

    const char *m_unk_0; // +0x0
    char pad_4[4]; // +0x4
    int m_unk_8; // +0x8
    const float *m_unk_C; // +0xC
    char pad_10[8]; // +0x10
    int m_unk_18; // +0x18
    char pad_1C[4]; // +0x1C
    float m_unk_20; // +0x20
    char pad_24[4]; // +0x24
    float m_unk_28; // +0x28
    float m_unk_2C; // +0x2C
    float m_unk_30; // +0x30
    float m_unk_34; // +0x34
    float m_unk_38; // +0x38
    float m_unk_3C; // +0x3C
    float m_unk_40; // +0x40
    float m_unk_44; // +0x44
    int m_unk_48; // +0x48
    const SAxis *m_unk_4C; // +0x4C
    int m_unk_50; // +0x50
    SShape *m_shape; // +0x54
    char pad_58[4]; // +0x58
    float m_unk_5C; // +0x5C
    float m_unk_60; // +0x60
    glitch::collada::SParticleAnimationScaling::E_METHOD m_unk_64; // +0x64
    float m_unk_68; // +0x68
    float m_unk_6C; // +0x6C
    float m_unk_70; // +0x70
    float m_unk_74; // +0x74
    float m_unk_78; // +0x78
    float m_unk_7C; // +0x7C
    float m_unk_80; // +0x80
    float m_unk_84; // +0x84
    int m_unk_88; // +0x88
    const SAxis *m_unk_8C; // +0x8C
};
}}
SIZE_IS(glitch::collada::SEmitter, 0x90); // estimated
AT(glitch::collada::SEmitter, m_unk_0, 0x0);
AT(glitch::collada::SEmitter, m_unk_50, 0x50);
AT(glitch::collada::SEmitter, m_unk_8C, 0x8C);
