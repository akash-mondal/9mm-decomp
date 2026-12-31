#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/core/dimension2d.h"
#include "glitch/core/aabbox3d.h"
#include "glitch/core/line3d.h"
#include "glitch/core/vector2d.h"
#include "glitch/core/vector3d.h"
#include "glitch/scene/ISceneNode.h"
#include "glitch/video/SColor.h"

namespace glitch { namespace collada {
// size 0x1F4
struct CCoronasSceneNode : glitch::scene::ISceneNode {
    // size 0x24
    struct SVertex {
        SVertex() : Pos(0.0f, 0.0f, 0.0f), TCoords(0.0f, 0.0f), Normal(0.0f, 0.0f, 0.0f) {} // only inlined in the original

        glitch::core::vector3df Pos; // +0x0
        glitch::core::vector2df TCoords; // +0xC
        glitch::core::vector3df Normal; // +0x14
        glitch::video::SColor Color; // +0x20
    };

    virtual void serializeAttributes(glitch::io::IAttributes *, glitch::io::SAttributeReadWriteOptions *) const; // slot +0x00 0x3c39be
    virtual void deserializeAttributes(glitch::io::IAttributes *, glitch::io::SAttributeReadWriteOptions *); // slot +0x04 0x3c3a3c
    virtual ~CCoronasSceneNode(); // slot +0x08 0x3c3c24
    virtual bool onRegisterSceneNode(); // slot +0x10 0x3c3b2a
    virtual void render(void *); // slot +0x1C 0x3c3fc6
    HEADER_INLINE virtual const glitch::core::aabbox3df &getBoundingBox() const; // slot +0x30 0x3c4f50
    HEADER_INLINE virtual glitch::scene::E_SCENE_NODE_TYPE getType() const; // slot +0xBC 0x3c4f46
    virtual void setSize(const glitch::core::dimension2df &); // slot +0xF4 0x3c3974

    CCoronasSceneNode(const glitch::collada::CColladaDatabase &, glitch::video::IVideoDriver *, glitch::collada::SCoronas &, glitch::collada::CRootSceneNode *); // 0x3c3c92
    HEADER_INLINE void setMaterial(glitch::collada::SMaterial &, glitch::video::IVideoDriver *); // 0x2c4ad2
    bool isBlocked(); // 0x3c3aac

    bool (*m_unk_118)(const glitch::core::line3df &); // +0x118, is something between the camera and the node
    float m_unk_11C; // +0x11C, turn of the quad for each 50 units of distance
    float m_unk_120; // +0x120, turn of the quad
    float m_unk_124; // +0x124
    float m_unk_128; // +0x128
    bool m_unk_12C; // +0x12C
    glitch::core::dimension2df m_width; // +0x130
    glitch::core::aabbox3df m_boundingBox; // +0x138
    boost::intrusive_ptr<glitch::video::CMaterial> m_unk_150; // +0x150
    SVertex m_vertices[4]; // +0x154
    boost::intrusive_ptr<glitch::video::CVertexStreams> m_unk_1E4; // +0x1E4
    glitch::collada::CRootSceneNode *m_rootSceneNode; // +0x1E8
};
}}
SIZE_IS(glitch::collada::CCoronasSceneNode, 0x1F4);
AT(glitch::collada::CCoronasSceneNode, m_unk_118, 0x118);
AT(glitch::collada::CCoronasSceneNode, m_vertices, 0x154);
AT(glitch::collada::CCoronasSceneNode, m_rootSceneNode, 0x1E8);
