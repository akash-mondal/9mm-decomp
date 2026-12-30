#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/IObject.h"
#include "glitch/core/CMatrix4.h"
#include "glitch/core/aabbox3d.h"
#include "glitch/core/quaternion.h"
#include "glitch/core/vector3d.h"
#include "glitch/io/IAttributeExchangingObject.h"

namespace glitch { namespace scene {
// size about 0x120 (never allocated alone)
// base classes checked against the original vtables: do not change them
struct ISceneNode : glitch::IObject, virtual glitch::io::IAttributeExchangingObject, boost::intrusive::list_base_hook<boost::intrusive::tag<glitch::scene::ISceneNode> > {
    struct SSceneNodeDisposer;
    virtual void serializeAttributes(glitch::io::IAttributes *, glitch::io::SAttributeReadWriteOptions * = 0) const; // slot +0x00 0x364704
    virtual void deserializeAttributes(glitch::io::IAttributes *, glitch::io::SAttributeReadWriteOptions * = 0); // slot +0x04 0x3648e4
    virtual ~ISceneNode(); // slot +0x08 0x365026
    virtual bool onRegisterSceneNode(); // slot +0x10 0x3638de
    virtual void onAnimate(unsigned int); // slot +0x14 0x3640e6
    virtual void onUpdateTime(unsigned int); // slot +0x18 0x364070
    virtual void render(void *) = 0; // slot +0x1C
    virtual int getRenderVertexCount(void *) const; // slot +0x20 0x3638e8
    virtual const char *getName() const; // slot +0x24 0x363b50
    virtual void setName(const char *); // slot +0x28 0x364c2a
    virtual void setName(const glitch::core::stringc &); // slot +0x2C 0x363cbe
    virtual const glitch::core::aabbox3df &getBoundingBox() const = 0; // slot +0x30
    virtual const glitch::core::aabbox3df &getTransformedBoundingBox() const; // slot +0x34 0x363b6c
    HEADER_INLINE virtual const glitch::core::matrix4 &getAbsoluteTransformation() const; // slot +0x38 0x2bb44
    virtual void setAbsoluteTransformation(glitch::core::matrix4 &); // slot +0x3C 0x364dec
    virtual const glitch::core::matrix4 &getRelativeTransformation() const; // slot +0x40 0x364180
    virtual void setRelativeTransformation(const glitch::core::matrix4 &); // slot +0x44 0x364d3a
    virtual void setVisible(bool); // slot +0x48 0x3638fe
    virtual int getID() const; // slot +0x4C 0x36391c
    virtual void setID(int); // slot +0x50 0x36392a
    virtual char *getUID() const; // slot +0x54 0x36393c
    virtual int getScopeID() const; // slot +0x58 0x363946
    virtual void addChild(glitch::scene::ISceneNode *); // slot +0x5C 0x363e54
    virtual bool removeChild(glitch::scene::ISceneNode *); // slot +0x60 0x3645fc
    virtual void removeAll(); // slot +0x64 0x363e1a
    virtual void remove(); // slot +0x68 0x363950
    virtual void addAnimator(glitch::scene::ISceneNodeAnimator *); // slot +0x6C 0x363fc0
    virtual void removeAnimator(glitch::scene::ISceneNodeAnimator *); // slot +0x70 0x363ed2
    virtual void removeAnimators(); // slot +0x74 0x364bbe
    virtual void addBindedAnimator(glitch::scene::ISceneNodeAnimator *); // slot +0x78 0x364b78
    virtual void removeBindedAnimator(glitch::scene::ISceneNodeAnimator *); // slot +0x7C 0x36463c
    virtual void removeBindedAnimators(); // slot +0x80 0x364698
    virtual boost::intrusive_ptr<glitch::video::CMaterial> getMaterial(unsigned int) const; // slot +0x84 0x363b5c
    virtual unsigned int getMaterialCount() const; // slot +0x88 0x363980
    virtual void notifyMaterialChanged(); // slot +0x8C 0x363988
    virtual const glitch::core::vector3df &getScale() const; // slot +0x90 0x36398e
    virtual void setScale(const glitch::core::vector3df &); // slot +0x94 0x363f5a
    virtual const glitch::core::quaternion &getRotation() const; // slot +0x98 0x36399c
    virtual void setRotation(const glitch::core::quaternion &); // slot +0x9C 0x3639aa
    virtual const glitch::core::vector3df &getPosition() const; // slot +0xA0 0x3639e0
    virtual void setPosition(const glitch::core::vector3df &); // slot +0xA4 0x363f2e
    virtual int getUserProperty() const; // slot +0xA8 0x363a46
    virtual bool getUserPropertyStr() const; // slot +0xAC 0x363a4e
    virtual glitch::scene::ITriangleSelector *getTriangleSelector() const; // slot +0xB0 0x363ab6
    virtual void setTriangleSelector(glitch::scene::ITriangleSelector *); // slot +0xB4 0x363f86
    virtual void updateAbsolutePosition(bool); // slot +0xB8 0x363bea
    virtual glitch::scene::E_SCENE_NODE_TYPE getType() const; // slot +0xBC 0x363ad2
    virtual glitch::scene::ISceneNode *clone(); // slot +0xC0 0x363adc
    virtual void setGameData(void *); // slot +0xC4 0x363ae4
    virtual void *getGameData() const; // slot +0xC8 0x363af6
    virtual void setCameraOffset(float); // slot +0xCC 0x363b04
    virtual float getCameraOffset() const; // slot +0xD0 0x363b16
    virtual void setRenderingLayer(int); // slot +0xD4 0x363b24
    virtual int getRenderingLayer() const; // slot +0xD8 0x363b36
    virtual void onMaterialChanged(); // slot +0xDC 0x363b44
    virtual void resetTransform(bool); // slot +0xE0 0x363b4a
    virtual void setNodeHierarchyAsShadowCaster(bool); // slot +0xE4 0x36400a
    virtual void onDelete(); // slot +0xE8 0x3638ba
    virtual void notifyVisibilityChanged(bool); // slot +0xEC 0x3638f2
    virtual void onChangedSceneManager(); // slot +0xF0 0x3638f8

    ISceneNode(int, const glitch::core::vector3df &, const glitch::core::quaternion &, const glitch::core::vector3df &); // 0x364442
    void setSceneManager(glitch::scene::CSceneManager *sceneManager) // 0x127eb8
    {
        m_sceneManager = sceneManager;
        for (ChildList::iterator it = m_children.begin(); it != m_children.end(); ++it)
            it->setSceneManager(sceneManager);
        onChangedSceneManager();
    }
    const std::list<glitch::scene::ISceneNodeAnimator *, glitch::core::SAllocator<glitch::scene::ISceneNodeAnimator *> > &getAnimators() const; // 0x363972
    void setAutomaticCulling(glitch::scene::E_CULLING_TYPE); // 0x3639ee
    void setIsDebugObject(bool); // 0x363a00
    bool isDebugObject() const; // 0x363a24
    const boost::intrusive::list_impl<boost::intrusive::listopt<boost::intrusive::detail::base_hook_traits<glitch::scene::ISceneNode, boost::intrusive::list_node_traits<void *>, (boost::intrusive::link_mode_type)1, glitch::scene::ISceneNode, 1>, unsigned long, true> > &getChildren() const; // 0x363a38
    void setParent(glitch::scene::ISceneNode *); // 0x363a56
    glitch::scene::ISceneNode *getParent() const; // 0x363ac4
    glitch::scene::ISceneNode *getSceneNodeFromScopeID(const char *); // 0x363cd0
    glitch::scene::ISceneNode *getSceneNodeFromName(const char *); // 0x363d3e
    glitch::scene::ISceneNode *getSceneNodeFromUID(const char *); // 0x363dac
    glitch::core::vector3df getAbsolutePosition() const; // 0x364050
    void cloneMembers(glitch::scene::ISceneNode *); // 0x36428e

    // inlined everywhere in the original (from Irrlicht 1.5)
    FORCE_INLINE glitch::scene::E_CULLING_TYPE getAutomaticCulling() const { return m_automaticCulling; }
    FORCE_INLINE int isDebugDataVisible() const { return m_renderingLayer; }

    glitch::core::stringc m_name; // +0xC
    glitch::core::matrix4 m_absoluteTransformation; // +0x10
    glitch::core::matrix4 m_unk_54; // +0x54
    glitch::core::vector3df m_position; // +0x98
    glitch::core::quaternion m_rotation; // +0xA4
    glitch::core::vector3df m_scale; // +0xB4
    glitch::core::aabbox3df m_unk_C0; // +0xC0
    glitch::scene::ISceneNode *m_parent; // +0xD8
    typedef boost::intrusive::list_impl<boost::intrusive::listopt<boost::intrusive::detail::base_hook_traits<glitch::scene::ISceneNode, boost::intrusive::list_node_traits<void *>, (boost::intrusive::link_mode_type)1, glitch::scene::ISceneNode, 1>, unsigned long, true> > ChildList;
    ChildList m_children; // +0xDC
    std::list<glitch::scene::ISceneNodeAnimator *, glitch::core::SAllocator<glitch::scene::ISceneNodeAnimator *> > m_animators; // +0xE8
    std::list<glitch::scene::ISceneNodeAnimator *, glitch::core::SAllocator<glitch::scene::ISceneNodeAnimator *> > m_unk_F0; // +0xF0
    int m_id; // +0xF8
    glitch::scene::CSceneManager *m_sceneManager; // +0xFC
    glitch::scene::ITriangleSelector *m_triangleSelector; // +0x100
    glitch::scene::E_CULLING_TYPE m_automaticCulling; // +0x104
    unsigned int m_unk_108; // +0x108
    void *m_gameData; // +0x10C
    float m_cameraOffset; // +0x110
    int m_renderingLayer; // +0x114
};
}}
SIZE_IS(glitch::scene::ISceneNode, 0x120); // estimated
AT(glitch::scene::ISceneNode, m_name, 0xC);
AT(glitch::scene::ISceneNode, m_animators, 0xE8);
AT(glitch::scene::ISceneNode, m_renderingLayer, 0x114);
