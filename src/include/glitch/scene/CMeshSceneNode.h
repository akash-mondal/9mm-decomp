#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/scene/IMeshSceneNode.h"

namespace glitch { namespace scene {
// size 0x128
struct CMeshSceneNode : glitch::scene::IMeshSceneNode {
    virtual void serializeAttributes(glitch::io::IAttributes *, glitch::io::SAttributeReadWriteOptions * = 0) const; // slot +0x00 0x342384
    virtual void deserializeAttributes(glitch::io::IAttributes *, glitch::io::SAttributeReadWriteOptions * = 0); // slot +0x04 0x342916
    virtual ~CMeshSceneNode(); // slot +0x08 0x3428ba
    virtual bool onRegisterSceneNode(); // slot +0x10 0x34263a
    virtual void render(void *); // slot +0x1C 0x3424a8
    virtual const glitch::core::aabbox3df &getBoundingBox() const; // slot +0x30 0x342416
    virtual boost::intrusive_ptr<glitch::video::CMaterial> getMaterial(unsigned int) const; // slot +0x84 0x34244e
    virtual unsigned int getMaterialCount() const; // slot +0x88 0x34242e
    HEADER_INLINE virtual glitch::scene::E_SCENE_NODE_TYPE getType() const; // slot +0xBC 0x342c12
    virtual glitch::scene::ISceneNode *clone(); // slot +0xC0 0x342b7e
    virtual void setMesh(const boost::intrusive_ptr<glitch::scene::IMesh> &); // slot +0xF4 0x342804
    HEADER_INLINE virtual boost::intrusive_ptr<glitch::scene::IMesh> getMesh() const; // slot +0xF8 0x342c1c

    CMeshSceneNode(const boost::intrusive_ptr<glitch::scene::IMesh> &, int, const glitch::core::vector3df &, const glitch::core::quaternion &, const glitch::core::vector3df &); // 0x342ac4
    void copyMaterials(); // only inlined in the original

    boost::intrusive_ptr<glitch::scene::IMesh> m_mesh; // +0x118
    int m_unk_11C; // +0x11C
};
}}
SIZE_IS(glitch::scene::CMeshSceneNode, 0x128);
AT(glitch::scene::CMeshSceneNode, m_mesh, 0x118);
AT(glitch::scene::CMeshSceneNode, m_unk_11C, 0x11C);
