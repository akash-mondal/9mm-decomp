// glitch/scene/CParticleSystemSceneNode.cpp
// Copyright (C) 2002-2009 Nikolaus Gebhardt
// This file is part of the "Irrlicht Engine".
// For conditions of distribution and use, see copyright notice in irrlicht.h
// ALTERED FILE: changed for the engine of this game, this is not the original Irrlicht text.
#include "glitch/scene/CParticleSystemSceneNode.h"
#include "glitch/core/CMatrix4.h"
#include "glitch/io/IAttributes.h"
#include "glitch/io/SAttributeReadWriteOptions.h"
#include "glitch/irrNames.h"
#include "glitch/os/Timer.h"
#include "glitch/scene/CMeshBuffer.h"
#include "glitch/scene/CParticleAnimatedMeshSceneNodeEmitter.h"
#include "glitch/scene/CParticleAttractionAffector.h"
#include "glitch/scene/CParticleBoxEmitter.h"
#include "glitch/scene/CParticleCylinderEmitter.h"
#include "glitch/scene/CParticleFadeOutAffector.h"
#include "glitch/scene/CParticleGravityAffector.h"
#include "glitch/scene/CParticleMeshEmitter.h"
#include "glitch/scene/CParticlePointEmitter.h"
#include "glitch/scene/CParticleRingEmitter.h"
#include "glitch/scene/CParticleRotationAffector.h"
#include "glitch/scene/CParticleSizeAffector.h"
#include "glitch/scene/CParticleSphereEmitter.h"
#include "glitch/scene/CParticleSpinAffector.h"
#include "glitch/scene/CSceneManager.h"
#include "glitch/scene/IAnimatedMeshSceneNode.h"
#include "glitch/scene/IMesh.h"
#include "glitch/scene/IParticleAffector.h"
#include "glitch/scene/ISceneNode.h"
#include "glitch/scene/SParticle.h"
#include "glitch/video/CMaterial.h"
#include "glitch/video/SColor.h"
#include <cstring>

namespace glitch {
namespace scene {

namespace {
enum E_PARTICLE_EMITTER_TYPE { EPET_POINT = 0, EPET_ANIMATED_MESH, EPET_BOX, EPET_CYLINDER, EPET_MESH, EPET_RING, EPET_SPHERE, EPET_COUNT };
enum E_PARTICLE_AFFECTOR_TYPE { EPAT_NONE = 0, EPAT_ATTRACT, EPAT_FADE_OUT, EPAT_GRAVITY, EPAT_ROTATE, EPAT_SIZE, EPAT_SPIN };
}

HEADER_INLINE IParticleSystemSceneNode::IParticleSystemSceneNode(int id, const core::vector3df &position, const core::vector3df &rotation, const core::vector3df &scale)
    : ISceneNode(id, position, core::quaternion(rotation.X, rotation.Y, rotation.Z), scale)
{
}

HEADER_INLINE IParticleSystemSceneNode::~IParticleSystemSceneNode()
{
}

HEADER_INLINE int CParticleSystemSceneNode::getNumberOfParticles() const
{
    return m_unk_124.size();
}

HEADER_INLINE E_SCENE_NODE_TYPE CParticleSystemSceneNode::getType() const
{
    return ESNT_PARTICLE_SYSTEM;
}

CParticleSystemSceneNode::~CParticleSystemSceneNode()
{
    if (m_emitter)
        m_emitter->drop();
    removeAllAffectors();
}

ISceneNode *CParticleSystemSceneNode::clone()
{
    core::vector3df rotation = m_rotation.getMatrix().getRotationDegrees();
    rotation *= core::DEGTORAD;
    CParticleSystemSceneNode *node = new CParticleSystemSceneNode(false, m_id, m_position, rotation, m_scale);
    node->cloneMembers(this);
    node->m_unk_15C = m_unk_15C->clone(0);
    for (std::list<IParticleAffector *, core::SAllocator<IParticleAffector *> >::iterator it = m_unk_118.begin(); it != m_unk_118.end(); ++it)
        node->addAffector(*it);
    node->m_particleWidth = m_particleWidth;
    node->m_unk_138 = m_unk_138;
    node->m_unk_13C = m_unk_13C;
    node->m_unk_160 = m_unk_160;
    node->m_particlesAreGlobal = m_particlesAreGlobal;

    switch (m_emitter->getType()) {
    case EPET_BOX: {
        CParticleBoxEmitter *emitter = static_cast<CParticleBoxEmitter *>(m_emitter);
        IParticleEmitter *copy = createBoxEmitter(emitter->getBox(), emitter->getDirection(), emitter->getMinParticlesPerSecond(), emitter->getMaxParticlesPerSecond(), emitter->getMinStartColor(), emitter->getMaxStartColor(), emitter->getMinLifeTime(), emitter->getMaxLifeTime(), emitter->getMaxAngleDegrees());
        node->setEmitter(copy);
        node->m_emitter->drop();
        break;
    }
    case EPET_ANIMATED_MESH: {
        CParticleAnimatedMeshSceneNodeEmitter *emitter = static_cast<CParticleAnimatedMeshSceneNodeEmitter *>(m_emitter);
        IAnimatedMeshSceneNode *mesh = emitter->getAnimatedMeshSceneNode();
        IParticleEmitter *copy = createAnimatedMeshSceneNodeEmitter(static_cast<IAnimatedMeshSceneNode *>(mesh->clone()), emitter->getUseNormalDirection(), emitter->getDirection(), emitter->getNormalDirectionModifier(), emitter->getMBNumber(), emitter->getEveryMeshVertex(), emitter->getMinParticlesPerSecond(), emitter->getMaxParticlesPerSecond(), emitter->getMinStartColor(), emitter->getMaxStartColor(), emitter->getMinLifeTime(), emitter->getMaxLifeTime(), emitter->getMaxAngleDegrees());
        node->setEmitter(copy);
        node->m_emitter->drop();
        break;
    }
    case EPET_POINT: {
        CParticlePointEmitter *emitter = static_cast<CParticlePointEmitter *>(m_emitter);
        IParticleEmitter *copy = createPointEmitter(emitter->getDirection(), emitter->getMinParticlesPerSecond(), emitter->getMaxParticlesPerSecond(), emitter->getMinStartColor(), emitter->getMaxStartColor(), emitter->getMinLifeTime(), emitter->getMaxLifeTime(), emitter->getMaxAngleDegrees());
        node->setEmitter(copy);
        node->m_emitter->drop();
        break;
    }
    case EPET_CYLINDER: {
        CParticleCylinderEmitter *emitter = static_cast<CParticleCylinderEmitter *>(m_emitter);
        IParticleEmitter *copy = createCylinderEmitter(emitter->getCenter(), emitter->getRadius(), emitter->getNormal(), emitter->getLength(), emitter->getOutlineOnly(), emitter->getDirection(), emitter->getMinParticlesPerSecond(), emitter->getMaxParticlesPerSecond(), emitter->getMinStartColor(), emitter->getMaxStartColor(), emitter->getMinLifeTime(), emitter->getMaxLifeTime(), emitter->getMaxAngleDegrees());
        node->setEmitter(copy);
        node->m_emitter->drop();
        break;
    }
    case EPET_MESH: {
        CParticleMeshEmitter *emitter = static_cast<CParticleMeshEmitter *>(m_emitter);
        const boost::intrusive_ptr<const IMesh> mesh(*emitter->getMesh());
        IParticleEmitter *copy = createMeshEmitter(mesh, emitter->getUseNormalDirection(), emitter->getDirection(), emitter->getNormalDirectionModifier(), emitter->getMBNumber(), emitter->getEveryMeshVertex(), emitter->getMinParticlesPerSecond(), emitter->getMaxParticlesPerSecond(), emitter->getMinStartColor(), emitter->getMaxStartColor(), emitter->getMinLifeTime(), emitter->getMaxLifeTime(), emitter->getMaxAngleDegrees());
        node->setEmitter(copy);
        node->m_emitter->drop();
        break;
    }
    case EPET_RING: {
        CParticleRingEmitter *emitter = static_cast<CParticleRingEmitter *>(m_emitter);
        IParticleEmitter *copy = createRingEmitter(emitter->getCenter(), emitter->getRadius(), emitter->getRingThickness(), emitter->getDirection(), emitter->getMinParticlesPerSecond(), emitter->getMaxParticlesPerSecond(), emitter->getMinStartColor(), emitter->getMaxStartColor(), emitter->getMinLifeTime(), emitter->getMaxLifeTime(), emitter->getMaxAngleDegrees());
        node->setEmitter(copy);
        node->m_emitter->drop();
        break;
    }
    case EPET_SPHERE: {
        CParticleSphereEmitter *emitter = static_cast<CParticleSphereEmitter *>(m_emitter);
        IParticleEmitter *copy = createSphereEmitter(emitter->getCenter(), emitter->getRadius(), emitter->getDirection(), emitter->getMinParticlesPerSecond(), emitter->getMaxParticlesPerSecond(), emitter->getMinStartColor(), emitter->getMaxStartColor(), emitter->getMinLifeTime(), emitter->getMaxLifeTime(), emitter->getMaxAngleDegrees());
        node->setEmitter(copy);
        node->m_emitter->drop();
    }
    // no break in the original: the emitter is lost
    default:
        node->m_emitter = 0;
        break;
    }
    return node;
}

void CParticleSystemSceneNode::onAnimate(unsigned int value)
{
    ISceneNode::onAnimate(value);
    if (!os::Timer::isStopped()) {
        doParticleSystem(os::Timer::getTime());
    }
}

void CParticleSystemSceneNode::doParticleSystem(unsigned int time)
{
    if (m_unk_138 == 0) {
        m_unk_138 = time;
        return;
    }

    const unsigned int now = time;
    const unsigned int timediff = time - m_unk_138;
    m_unk_138 = time;

    // run emitter

    if (m_emitter && (m_unk_108 & 1) && m_emitter->getMaxParticlesPerSecond() != 0) {
        SParticle *array = 0;
        int newParticles = m_emitter->emitt(now, timediff, array);

        if (newParticles && array) {
            const int j = m_unk_124.size();
            if (newParticles > 16250 - j)
                newParticles = 16250 - j;
            m_unk_124.resize(j + newParticles);
            for (int i = j; i < j + newParticles; ++i) {
                m_unk_124[i] = array[i - j];
                m_absoluteTransformation.rotateVect(m_unk_124[i].m_unk_28);
                if (m_particlesAreGlobal)
                    m_absoluteTransformation.transformVect(m_unk_124[i].m_unk_0);
            }
        }
    }

    if (m_unk_124.size() == 0)
        return;

    // run affectors
    for (std::list<IParticleAffector *, core::SAllocator<IParticleAffector *> >::iterator ait = m_unk_118.begin(); ait != m_unk_118.end(); ++ait)
        (*ait)->affect(now, &m_unk_124[0], m_unk_124.size());

    if (m_particlesAreGlobal)
        m_boundingBox.reset(m_absoluteTransformation.getTranslation());
    else
        m_boundingBox.reset(core::vector3df(0, 0, 0));

    // animate all particles
    const float scale = static_cast<float>(timediff);

    for (unsigned int i = 0; i < m_unk_124.size();) {
        if (now > m_unk_124[i].m_unk_1C) {
            m_unk_124.erase(m_unk_124.begin() + i);
        } else {
            m_unk_124[i].m_unk_0 += (m_unk_124[i].m_unk_C * scale);
            m_boundingBox.addInternalPoint(m_unk_124[i].m_unk_0);
            ++i;
        }
    }

    const float m = (m_particleWidth.Width > m_particleWidth.Height ? m_particleWidth.Width : m_particleWidth.Height) * 0.5f;
    m_boundingBox.MaxEdge.X += m;
    m_boundingBox.MaxEdge.Y += m;
    m_boundingBox.MaxEdge.Z += m;

    m_boundingBox.MinEdge.X -= m;
    m_boundingBox.MinEdge.Y -= m;
    m_boundingBox.MinEdge.Z -= m;

    if (m_particlesAreGlobal) {
        core::matrix4 absinv(m_absoluteTransformation, core::matrix4::EM4CONST_INVERSE);
        absinv.transformBoxEx(m_boundingBox);
    }
}

bool CParticleSystemSceneNode::onRegisterSceneNode()
{
    if (m_unk_124.size() != 0)
        m_sceneManager->registerNodeForRendering(this, m_unk_15C, reinterpret_cast<void *>(1), static_cast<E_SCENE_NODE_RENDER_PASS>(3), 0, 0x7fffffff);
    return true;
}

void CParticleSystemSceneNode::addAffector(IParticleAffector *affector)
{
    affector->grab();
    m_unk_118.push_back(affector);
}

void CParticleSystemSceneNode::serializeAttributes(io::IAttributes *out, io::SAttributeReadWriteOptions *options) const
{
    ISceneNode::serializeAttributes(out, options);

    out->addBool("GlobalParticles", m_particlesAreGlobal);
    out->addFloat("ParticleWidth", m_particleWidth.Width);
    out->addFloat("ParticleHeight", m_particleWidth.Height);

    // write emitter

    int type = EPET_COUNT;
    if (m_emitter)
        type = m_emitter->getType();

    out->addEnum("Emitter", type, ParticleEmitterTypeNames);

    if (m_emitter)
        m_emitter->serializeAttributes(out, options);

    // write affectors

    int atype = EPAT_NONE;

    for (std::list<IParticleAffector *, core::SAllocator<IParticleAffector *> >::const_iterator it = m_unk_118.begin(); it != m_unk_118.end(); ++it) {
        atype = (*it)->getType();

        out->addEnum("Affector", atype, ParticleAffectorTypeNames);

        (*it)->serializeAttributes(out);
    }

    // add empty affector to make it possible to add further affectors

    if (options && options->m_unk_0 & 2)
        out->addEnum("Affector", static_cast<int>(EPAT_NONE), ParticleAffectorTypeNames);
}

void CParticleSystemSceneNode::deserializeAttributes(io::IAttributes *in, io::SAttributeReadWriteOptions *options)
{
    ISceneNode::deserializeAttributes(in, options);

    m_particlesAreGlobal = in->getBool("GlobalParticles");
    m_particleWidth.Width = in->getFloat("ParticleWidth");
    m_particleWidth.Height = in->getFloat("ParticleHeight");

    // read emitter

    const int emitterIdx = in->findAttribute("Emitter");
    if (emitterIdx == -1)
        return;

    if (m_emitter)
        m_emitter->drop();
    m_emitter = 0;

    const int type = in->getEnum("Emitter", ParticleEmitterTypeNames);

    switch (type) {
    case EPET_POINT:
        m_emitter = createPointEmitter(core::vector3df(0.0f, 0.03f, 0.0f), 5, 10, video::SColor(255, 0, 0, 0), video::SColor(255, 255, 255, 255), 2000, 4000, 0);
        break;
    case EPET_BOX:
        m_emitter = createBoxEmitter(core::aabbox3df(-10, 0, -10, 5, 30, 10), core::vector3df(0.0f, 0.03f, 0.0f), 5, 10, video::SColor(255, 0, 0, 0), video::SColor(255, 255, 255, 255), 2000, 4000, 0);
        break;
    default:
        break;
    }

    unsigned int idx = 0;

    if (m_emitter)
        idx = m_emitter->deserializeAttributes(idx, in);

    ++idx;

    // read affectors

    removeAllAffectors();
    const unsigned int cnt = in->getAttributeCount();

    while (idx < cnt) {
        const char *name = in->getAttributeName(idx);

        if (!name || std::strcmp("Affector", name))
            return;

        const int atype = in->getEnum(static_cast<int>(idx), ParticleAffectorTypeNames);

        IParticleAffector *aff = 0;

        switch (atype) {
        case EPAT_FADE_OUT:
            aff = createFadeOutParticleAffector();
            break;
        case EPAT_GRAVITY:
            aff = createGravityAffector();
            break;
        case EPAT_SIZE:
            aff = createSizeAffector(1.0f, 0.0f, 1000, 0);
            break;
        case EPAT_SPIN:
            aff = createSpinAffector(1000, 0.0f);
            break;
        case EPAT_NONE:
        default:
            break;
        }

        ++idx;

        if (aff) {
            idx = aff->deserializeAttributes(idx, in, options);
            addAffector(aff);
            aff->drop();
        }
    }
}

//! constructor
CParticleSystemSceneNode::CParticleSystemSceneNode(bool, int id, const core::vector3df &position, const core::vector3df &rotation, const core::vector3df &scale)
    : IParticleSystemSceneNode(id, position, rotation, scale), m_emitter(0), m_unk_138(0), m_unk_13C(0xffff), m_billboardType(static_cast<E_PARTICLE_BILLBOARD_TYPE>(0)), m_particlesAreGlobal(true), m_transparency(1.0f)
{
    setParticleSize();
}

void CParticleSystemSceneNode::removeAllAffectors()
{
    std::list<IParticleAffector *, core::SAllocator<IParticleAffector *> >::iterator it = m_unk_118.begin();
    while (it != m_unk_118.end()) {
        (*it)->drop();
        it = m_unk_118.erase(it);
    }
}

CParticleAnimatedMeshSceneNodeEmitter *CParticleSystemSceneNode::createAnimatedMeshSceneNodeEmitter(IAnimatedMeshSceneNode *animatedMeshSceneNode, bool enabled, const core::vector3df &vector3df2, float value, int value2, bool enabled2, unsigned int value3, unsigned int value4, const video::SColor &color, const video::SColor &color2, unsigned int value5, unsigned int value6, int value7)
{
    CParticleAnimatedMeshSceneNodeEmitter *particleAnimatedMeshSceneNodeEmitter = new CParticleAnimatedMeshSceneNodeEmitter(animatedMeshSceneNode, enabled, vector3df2, value, value2, enabled2, value3, value4, color, color2, value5, value6, value7);
    return particleAnimatedMeshSceneNodeEmitter;
}

CParticleBoxEmitter *CParticleSystemSceneNode::createBoxEmitter(const core::aabbox3df &aabbox3df2, const core::vector3df &vector3df2, unsigned int value, unsigned int value2, const video::SColor &color, const video::SColor &color2, unsigned int value3, unsigned int value4, int value5)
{
    CParticleBoxEmitter *particleBoxEmitter = new CParticleBoxEmitter(aabbox3df2, vector3df2, value, value2, color, color2, value3, value4, value5);
    return particleBoxEmitter;
}

CParticleCylinderEmitter *CParticleSystemSceneNode::createCylinderEmitter(const core::vector3df &vector3df2, float value, const core::vector3df &vector3df3, float value2, bool enabled, const core::vector3df &vector3df4, unsigned int value3, unsigned int value4, const video::SColor &color, const video::SColor &color2, unsigned int value5, unsigned int value6, int value7)
{
    CParticleCylinderEmitter *particleCylinderEmitter = new CParticleCylinderEmitter(vector3df2, value, vector3df3, value2, enabled, vector3df4, value3, value4, color, color2, value5, value6, value7);
    return particleCylinderEmitter;
}

CParticleMeshEmitter *CParticleSystemSceneNode::createMeshEmitter(const boost::intrusive_ptr<const IMesh> &intrusive_ptr2, bool enabled, const core::vector3df &vector3df2, float value, int value2, bool enabled2, unsigned int value3, unsigned int value4, const video::SColor &color, const video::SColor &color2, unsigned int value5, unsigned int value6, int value7)
{
    CParticleMeshEmitter *particleMeshEmitter = new CParticleMeshEmitter(intrusive_ptr2, enabled, vector3df2, value, value2, enabled2, value3, value4, color, color2, value5, value6, value7);
    return particleMeshEmitter;
}

CParticlePointEmitter *CParticleSystemSceneNode::createPointEmitter(const core::vector3df &vector3df2, unsigned int value, unsigned int value2, const video::SColor &color, const video::SColor &color2, unsigned int value3, unsigned int value4, int value5)
{
    CParticlePointEmitter *particlePointEmitter = new CParticlePointEmitter(vector3df2, value, value2, color, color2, value3, value4, value5);
    return particlePointEmitter;
}

CParticleRingEmitter *CParticleSystemSceneNode::createRingEmitter(const core::vector3df &vector3df2, float value, float value2, const core::vector3df &vector3df3, unsigned int value3, unsigned int value4, const video::SColor &color, const video::SColor &color2, unsigned int value5, unsigned int value6, int value7)
{
    CParticleRingEmitter *particleRingEmitter = new CParticleRingEmitter(vector3df2, value, value2, vector3df3, value3, value4, color, color2, value5, value6, value7);
    return particleRingEmitter;
}

CParticleSphereEmitter *CParticleSystemSceneNode::createSphereEmitter(const core::vector3df &vector3df2, float value, const core::vector3df &vector3df3, unsigned int value2, unsigned int value3, const video::SColor &color, const video::SColor &color2, unsigned int value4, unsigned int value5, int value6)
{
    CParticleSphereEmitter *particleSphereEmitter = new CParticleSphereEmitter(vector3df2, value, vector3df3, value2, value3, color, color2, value4, value5, value6);
    return particleSphereEmitter;
}

CParticleAttractionAffector *CParticleSystemSceneNode::createAttractionAffector(const core::vector3df &vector3df2, float value, bool enabled, bool enabled2, bool enabled3, bool enabled4)
{
    CParticleAttractionAffector *particleAttractionAffector = new CParticleAttractionAffector(vector3df2, value, enabled, enabled2, enabled3, enabled4);
    return particleAttractionAffector;
}

CParticleFadeOutAffector *CParticleSystemSceneNode::createFadeOutParticleAffector(const video::SColor &color, unsigned int value)
{
    CParticleFadeOutAffector *particleFadeOutAffector = new CParticleFadeOutAffector(color, value);
    return particleFadeOutAffector;
}

CParticleGravityAffector *CParticleSystemSceneNode::createGravityAffector(const core::vector3df &vector3df2, unsigned int value)
{
    CParticleGravityAffector *particleGravityAffector = new CParticleGravityAffector(vector3df2, value);
    return particleGravityAffector;
}

CParticleRotationAffector *CParticleSystemSceneNode::createRotationAffector(const core::vector3df &vector3df2, const core::vector3df &vector3df3)
{
    CParticleRotationAffector *particleRotationAffector = new CParticleRotationAffector(vector3df2, vector3df3);
    return particleRotationAffector;
}

CParticleSizeAffector *CParticleSystemSceneNode::createSizeAffector(float value, float value2, unsigned int value3, unsigned int value4)
{
    CParticleSizeAffector *particleSizeAffector = new CParticleSizeAffector(value, value2, value3, value4);
    return particleSizeAffector;
}

CParticleSpinAffector *CParticleSystemSceneNode::createSpinAffector(unsigned int value, float value2)
{
    CParticleSpinAffector *particleSpinAffector = new CParticleSpinAffector(value, value2);
    return particleSpinAffector;
}

void CParticleSystemSceneNode::setBillboardType(E_PARTICLE_BILLBOARD_TYPE value)
{
    m_billboardType = value;
}

void CParticleSystemSceneNode::setParticleSize(const core::dimension2df &value)
{
    float amount = value.Width;
    m_particleWidth.Height = value.Height;
    m_particleWidth.Width = amount;
}

void CParticleSystemSceneNode::setParticlesAreGlobal(bool value)
{
    m_particlesAreGlobal = value;
}

const core::aabbox3df &CParticleSystemSceneNode::getBoundingBox() const
{
    return m_boundingBox;
}

void CParticleSystemSceneNode::render(void *data)
{
}

void CParticleSystemSceneNode::setTransparency(float value)
{
    m_transparency = value;
}

unsigned int CParticleSystemSceneNode::getMaterialCount() const
{
    return 1;
}

boost::intrusive_ptr<video::CMaterial> *CParticleSystemSceneNode::getMaterial(unsigned int value)
{
    return &m_unk_15C;
}

void CParticleSystemSceneNode::setEmitter(IParticleEmitter *emitter)
{
    if (m_emitter)
        m_emitter->drop();

    m_emitter = emitter;

    if (m_emitter)
        m_emitter->grab();
}

IParticleEmitter *CParticleSystemSceneNode::getEmitter()
{
    return m_emitter;
}

}
}
