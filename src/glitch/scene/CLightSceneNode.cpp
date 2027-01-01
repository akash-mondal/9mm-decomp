// Light scene node, after Irrlicht 1.5 (zlib licence, Copyright (C) 2002-2008 Nikolaus Gebhardt), altered.
// Dungeon Hunter 2 reconstruction: github.com/AdamCelermajer/DH_sc
#include "glitch/scene/CLightSceneNode.h"
#include "glitch/core/CMatrix4.h"
#include "glitch/core/aabbox3d.h"
#include "glitch/io/IAttributes.h"
#include "glitch/scene/CSceneManager.h"
#include "glitch/scene/ISceneNode.h"
#include "glitch/video/CMaterial.h"
#include "glitch/video/IVideoDriver.h"
#include <cfloat>

namespace glitch { namespace core {
extern matrix4 IdentityMatrix;
}}

using namespace glitch;

enum E_LIGHT_TYPE { LIGHT_POINT, LIGHT_SPOT, LIGHT_DIRECTIONAL };

scene::CLightSceneNode::CLightSceneNode(int id, const core::vector3df &position, const video::SColorf &color, float radius)
    : ISceneNode(id, position)
    , m_unk_11C(video::CLight::allocate(&m_transformationSource))
    , m_unk_120(m_unk_11C->m_type)
{
    m_transformationSource->attach(&m_absoluteTransformation);
    m_unk_11C->setRadius(radius);
    m_unk_11C->setDiffuseColor(color);
    m_unk_11C->setSpecularColor(color.getInterpolated(video::SColorf(1.0f, 1.0f, 1.0f, 1.0f), 0.7f));
    doLightRecalc();
}

scene::CLightSceneNode::CLightSceneNode(bool)
    : ISceneNode(-1)
    , m_unk_11C(video::CLight::allocate(&m_transformationSource))
    , m_unk_120(m_unk_11C->m_type)
{
    m_transformationSource->attach(&m_absoluteTransformation);
    doLightRecalc();
}

scene::CLightSceneNode::CLightSceneNode(scene::CLightSceneNode &other)
    : ISceneNode(-1)
    , m_unk_11C(other.m_unk_11C->clone(&m_transformationSource))
    , m_unk_120(m_unk_11C->m_type)
    , m_boundingBox(other.m_boundingBox)
{
    m_transformationSource->attach(&m_absoluteTransformation);
    cloneMembers(&other);
}

scene::CLightSceneNode::~CLightSceneNode()
{
    // somebody else still uses the light: it gets a matrix of its own
    if (m_unk_11C->m_unk_0 > 1)
        m_transformationSource->detach();
}

bool scene::CLightSceneNode::onRegisterSceneNode()
{
    m_sceneManager->registerNodeForRendering(this, 0, 0, scene::ESNRP_1, 0, 0x7fffffff);
    return true;
}

void scene::CLightSceneNode::render(void *data)
{
    video::IVideoDriver *videoDriver = m_sceneManager->m_unk_14;
    if (videoDriver)
        videoDriver->addDynamicLight(m_unk_11C);
}

const core::aabbox3df &scene::CLightSceneNode::getBoundingBox() const
{
    if (m_unk_120 != m_unk_11C->m_type)
        const_cast<scene::CLightSceneNode *>(this)->doLightRecalc();
    return m_boundingBox;
}

void scene::CLightSceneNode::doLightRecalc()
{
    const E_LIGHT_TYPE type = static_cast<E_LIGHT_TYPE>(m_unk_11C->m_type);
    switch (type) {
    case LIGHT_POINT:
    case LIGHT_SPOT:
        if (m_unk_11C->m_radius != FLT_MAX) {
            const float r = m_unk_11C->m_radius * m_unk_11C->m_radius * 0.5f;
            m_boundingBox.MaxEdge.set(r, r, r);
            m_boundingBox.MinEdge.set(-r, -r, -r);
            setAutomaticCulling(static_cast<scene::E_CULLING_TYPE>(1));
        } else {
            setAutomaticCulling(static_cast<scene::E_CULLING_TYPE>(0));
        }
        break;
    case LIGHT_DIRECTIONAL:
        m_boundingBox.reset(0, 0, 0);
        setAutomaticCulling(static_cast<scene::E_CULLING_TYPE>(0));
        break;
    }
    m_unk_120 = m_unk_11C->m_type;
}

void scene::CLightSceneNode::serializeAttributes(io::IAttributes *out, io::SAttributeReadWriteOptions *options) const
{
    ISceneNode::serializeAttributes(out, options);
    out->push("Light");
    m_unk_11C->serializeAttributes(out, options);
    out->pop();
}

void scene::CLightSceneNode::deserializeAttributes(io::IAttributes *in, io::SAttributeReadWriteOptions *options)
{
    ISceneNode::deserializeAttributes(in, options);
    in->push("Light");
    m_unk_11C->deserializeAttributes(in, options);
    in->pop();
}

scene::E_SCENE_NODE_TYPE scene::CLightSceneNode::getType() const
{
    return static_cast<scene::E_SCENE_NODE_TYPE>(0x7468676c);
}

scene::ISceneNode *scene::CLightSceneNode::clone()
{
    return new scene::CLightSceneNode(*this);
}

DEFINED_IN_HEADER(void video::STransformationSource::detach()
{
    if (m_unk_4) {
        m_unk_4 = false;
        const core::matrix4 *shared = m_unk_0;
        m_unk_0 = ::new (memory::Matrix4Pool) core::matrix4(shared ? *shared : core::IdentityMatrix, core::matrix4::EM4CONST_COPY);
    }
})

struct SPlaceTag {};
inline void *operator new(size_t, void *p, SPlaceTag) { return p; }
void glitch::video::STransformationSource::detach() {
    if (!m_unk_4) return;
    m_unk_4 = false;
    glitch::core::CMatrix4<float> *old = m_unk_0;
    glitch::core::CMatrix4<float> *block = (glitch::core::CMatrix4<float> *)memory::Matrix4Pool.malloc();
    const glitch::core::CMatrix4<float> &src = old ? *old : glitch::core::IdentityMatrix;
    ::new (block, SPlaceTag()) glitch::core::CMatrix4<float>(src, glitch::core::CMatrix4<float>::EM4CONST_COPY);
    m_unk_0 = block;
}
