#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/scene/IMeshSceneNode.h"

namespace glitch { namespace collada {
// size 0x128
struct CMeshSceneNode : glitch::scene::IMeshSceneNode {
    virtual ~CMeshSceneNode(); // slot +0x08 0x2d9b7a
    virtual bool onRegisterSceneNode(); // slot +0x10 0x2d9708
    virtual void onAnimate(unsigned int); // slot +0x14 0x2d960c
    virtual void render(void *); // slot +0x1C 0x2d98ac
    virtual int getRenderVertexCount(void *) const; // slot +0x20 0x2d9a42
    virtual const glitch::core::aabbox3df &getBoundingBox() const; // slot +0x30 0x2d94e4
    virtual char *getUID() const; // slot +0x54 0x2d9656
    virtual boost::intrusive_ptr<glitch::video::CMaterial> getMaterial(unsigned int) const; // slot +0x84 0x2d95da
    virtual unsigned int getMaterialCount() const; // slot +0x88 0x2d95c2
    virtual glitch::scene::E_SCENE_NODE_TYPE getType() const; // slot +0xBC 0x2d94d4
    virtual void setMesh(const boost::intrusive_ptr<glitch::scene::IMesh> &); // slot +0xF4 0x2d94de
    virtual boost::intrusive_ptr<glitch::scene::IMesh> getMesh() const; // slot +0xF8 0x2d94fc

    CMeshSceneNode(const boost::intrusive_ptr<glitch::collada::IMesh> &, glitch::collada::SNode *, int, const glitch::core::vector3df &, const glitch::core::quaternion &, const glitch::core::vector3df &); // 0x2d951a

    glitch::collada::SNode *m_node; // +0x118
    boost::intrusive_ptr<glitch::collada::IMesh> m_mesh; // +0x11C
};
}}
SIZE_IS(glitch::collada::CMeshSceneNode, 0x128);
AT(glitch::collada::CMeshSceneNode, m_node, 0x118);
AT(glitch::collada::CMeshSceneNode, m_mesh, 0x11C);
