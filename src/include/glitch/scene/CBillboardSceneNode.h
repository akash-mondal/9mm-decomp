#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/video/S3DVertex.h"
#include "glitch/video/SColor.h"
#include "glitch/core/aabbox3d.h"
#include "glitch/core/dimension2d.h"
#include "glitch/scene/IBillboardSceneNode.h"

namespace glitch { namespace scene {
// size 0x1DC
struct CBillboardSceneNode : glitch::scene::IBillboardSceneNode {
    HEADER_INLINE virtual ~CBillboardSceneNode(); // slot +0x00 0x33bdd4
    virtual void setSize(const glitch::core::dimension2df &); // slot +0x08 0x33ad8a
    virtual const glitch::core::dimension2df &getSize() const; // slot +0x0C 0x33ae44
    virtual void setColor(const glitch::video::SColor &); // slot +0x10 0x33ae52
    virtual void setColor(const glitch::video::SColor &, const glitch::video::SColor &); // slot +0x14 0x33ae7e
    virtual void getColor(glitch::video::SColor &, glitch::video::SColor &) const; // slot +0x18 0x33aeae
    virtual bool onRegisterSceneNode(); // slot +0x1C 0x33ad1e
    virtual void render(void *); // slot +0x20 0x33b06c
    virtual const glitch::core::aabbox3df &getBoundingBox() const; // slot +0x24 0x33ad7c
    virtual boost::intrusive_ptr<glitch::video::CMaterial> *getMaterial(unsigned int); // slot +0x28 0x33ae22
    virtual unsigned int getMaterialCount() const; // slot +0x2C 0x33ae3a
    virtual void serializeAttributes(glitch::io::IAttributes *, glitch::io::SAttributeReadWriteOptions * = 0) const; // slot +0x30 0x33aed6
    virtual void deserializeAttributes(glitch::io::IAttributes *, glitch::io::SAttributeReadWriteOptions * = 0); // slot +0x34 0x33af9a
    HEADER_INLINE virtual glitch::scene::E_SCENE_NODE_TYPE getType() const; // slot +0x38 0x33bb38
    virtual glitch::scene::ISceneNode *clone(); // slot +0x3C 0x33ba86

    CBillboardSceneNode(glitch::video::IVideoDriver *, int, const glitch::core::vector3df &, const glitch::core::dimension2df &, glitch::video::SColor, glitch::video::SColor); // 0x33b832
    void setMaterial(const boost::intrusive_ptr<glitch::video::CMaterial> &); // 0x33b036

    glitch::core::dimension2df m_size; // +0x11C
    glitch::core::aabbox3df m_boundingBox; // +0x124
    boost::intrusive_ptr<glitch::video::CMaterial> m_material; // +0x13C
    glitch::video::S3DVertex m_vertices[4]; // +0x140
    boost::intrusive_ptr<glitch::video::CVertexStreams> m_unk_1D0; // +0x1D0
};
}}
SIZE_IS(glitch::scene::CBillboardSceneNode, 0x1DC);
AT(glitch::scene::CBillboardSceneNode, m_size, 0x11C);
AT(glitch::scene::CBillboardSceneNode, m_vertices, 0x140);
AT(glitch::scene::CBillboardSceneNode, m_unk_1D0, 0x1D0);
