#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/collada/SAnimationClip.h"
#include "glitch/collada/SAnimationSegment.h"
#include "glitch/collada/SLibraryAnimationClips.h"
#include "glitch/collada/SNode.h"

namespace glitch { namespace collada {
// the root of a COLLADA file in memory: one library for each kind of object
struct SCollada {
    template<typename T> struct SLibrary {
        int m_count; // +0x0
        T *m_items; // +0x4
    };

    const char *m_version; // +0x0
    glitch::core::stringc *m_sourceName; // +0x4
    glitch::collada::SInstanceMaterial *m_instanceMaterials; // +0x8, head of a linked list
    enum E_UP_AXIS { UP_AXIS_X, UP_AXIS_Y, UP_AXIS_Z };
    E_UP_AXIS m_upAxis; // +0xC
    int m_isResolved; // +0x10, the references in the file are pointers already
    int m_isStreamed; // +0x14, the animations are loaded block by block
    glitch::collada::SAnimationClip m_animationRange; // +0x18
    SLibrary<glitch::collada::SAnimation> m_animations; // +0x24
    const glitch::collada::SEventsTrack *m_eventsTrack; // +0x2C
    const SLibrary<glitch::collada::SAnimationSegment> *m_animationSegments; // +0x30
    glitch::collada::SLibraryAnimationClips m_animationClips; // +0x34
    SLibrary<glitch::collada::SCamera> m_cameras; // +0x3C
    SLibrary<glitch::collada::SLight> m_lights; // +0x44
    SLibrary<glitch::collada::SImage> m_images; // +0x4C
    SLibrary<glitch::collada::SEffect> m_effects; // +0x54
    SLibrary<glitch::collada::SMaterial> m_materials; // +0x5C
    SLibrary<glitch::collada::SGeometry> m_geometries; // +0x64
    SLibrary<glitch::collada::SController> m_controllers; // +0x6C
    SLibrary<glitch::collada::SEmitter> m_emitters; // +0x74
    SLibrary<glitch::collada::SGNPSEmitter> m_gnpsEmitters; // +0x7C
    SLibrary<glitch::collada::SForce> m_forces; // +0x84
    SLibrary<glitch::collada::SCoronas> m_coronas; // +0x8C
    SLibrary<glitch::collada::SVisualScene> m_visualScenes; // +0x94
    char pad_9C[0x18]; // +0x9C
    SLibrary<glitch::collada::SNode::SInstance> m_scenes; // +0xB4
};
}}
AT(glitch::collada::SCollada, m_animations, 0x24);
AT(glitch::collada::SCollada, m_visualScenes, 0x94);
AT(glitch::collada::SCollada, m_scenes, 0xB4);
