#include "glitch/scene/CParticleSystemSceneNode.h"
#include "glitch/scene/CParticleFadeOutAffector.h"
#include "glitch/video/SColor.h"
#include "glitch/os/Timer.h"
#include "glitch/scene/ISceneNode.h"
#include "functions.h"
#include "globals.h"
#include "glitch/scene/CParticleAttractionAffector.h"
#include "glitch/scene/CParticlePointEmitter.h"
#include "glitch/scene/CParticleBoxEmitter.h"
#include "glitch/scene/CParticleSphereEmitter.h"
#include "glitch/scene/CParticleRingEmitter.h"
#include "glitch/scene/CParticleMeshEmitter.h"
#include "glitch/scene/IMesh.h"
#include "glitch/scene/CParticleAnimatedMeshSceneNodeEmitter.h"
#include "glitch/scene/IAnimatedMeshSceneNode.h"
#include "glitch/scene/CParticleCylinderEmitter.h"

void glitch::scene::CParticleSystemSceneNode::onAnimate(unsigned int value)
{
    glitch::scene::ISceneNode::onAnimate(value);
    if (!glitch::os::Timer::isStopped()) {
        doParticleSystem(glitch::os::Timer::getTime());
    }
}

glitch::scene::CParticleFadeOutAffector *glitch::scene::CParticleSystemSceneNode::createFadeOutParticleAffector(const glitch::video::SColor &color, unsigned int value)
{
    glitch::scene::CParticleFadeOutAffector *particleFadeOutAffector = new glitch::scene::CParticleFadeOutAffector(color, value);
    return particleFadeOutAffector;
}

bool glitch::scene::CParticleSystemSceneNode::onRegisterSceneNode()
{
    if (((reinterpret_cast<int>(&*m_unk_124.end()) - reinterpret_cast<int>(&*m_unk_124.begin())) >> 2) * -0xf0f0f0f) {
        m_sceneManager->registerNodeForRendering(this, m_unk_15C, reinterpret_cast<void *>(1), static_cast<glitch::scene::E_SCENE_NODE_RENDER_PASS>(3), 0, 0x7fffffff);
    }
    return 1;
}

glitch::scene::CParticleBoxEmitter *glitch::scene::CParticleSystemSceneNode::createBoxEmitter(const glitch::core::aabbox3df &aabbox3df2, const glitch::core::vector3df &vector3df2, unsigned int value, unsigned int value2, const glitch::video::SColor &color, const glitch::video::SColor &color2, unsigned int value3, unsigned int value4, int value5)
{
    glitch::scene::CParticleBoxEmitter *particleBoxEmitter = new glitch::scene::CParticleBoxEmitter(aabbox3df2, vector3df2, value, value2, *reinterpret_cast<const glitch::video::SColor *>(color.c), *reinterpret_cast<const glitch::video::SColor *>(color2.c), value3, value4, value5);
    return particleBoxEmitter;
}

glitch::scene::CParticlePointEmitter *glitch::scene::CParticleSystemSceneNode::createPointEmitter(const glitch::core::vector3df &vector3df2, unsigned int value, unsigned int value2, const glitch::video::SColor &color, const glitch::video::SColor &color2, unsigned int value3, unsigned int value4, int value5)
{
    glitch::scene::CParticlePointEmitter *particlePointEmitter = new glitch::scene::CParticlePointEmitter(vector3df2, value, value2, *reinterpret_cast<const glitch::video::SColor *>(color.c), *reinterpret_cast<const glitch::video::SColor *>(color2.c), value3, value4, value5);
    return particlePointEmitter;
}

glitch::scene::CParticleRingEmitter *glitch::scene::CParticleSystemSceneNode::createRingEmitter(const glitch::core::vector3df &vector3df2, float value, float value2, const glitch::core::vector3df &vector3df3, unsigned int value3, unsigned int value4, const glitch::video::SColor &color, const glitch::video::SColor &color2, unsigned int value5, unsigned int value6, int value7)
{
    glitch::scene::CParticleRingEmitter *particleRingEmitter = new glitch::scene::CParticleRingEmitter(vector3df2, value, value2, vector3df3, value3, value4, color, color2, value5, value6, value7);
    return particleRingEmitter;
}

glitch::scene::CParticleSphereEmitter *glitch::scene::CParticleSystemSceneNode::createSphereEmitter(const glitch::core::vector3df &vector3df2, float value, const glitch::core::vector3df &vector3df3, unsigned int value2, unsigned int value3, const glitch::video::SColor &color, const glitch::video::SColor &color2, unsigned int value4, unsigned int value5, int value6)
{
    glitch::scene::CParticleSphereEmitter *particleSphereEmitter = new glitch::scene::CParticleSphereEmitter(vector3df2, value, vector3df3, value2, value3, color, color2, value4, value5, value6);
    return particleSphereEmitter;
}

glitch::scene::CParticleAttractionAffector *glitch::scene::CParticleSystemSceneNode::createAttractionAffector(const glitch::core::vector3df &vector3df2, float value, bool enabled, bool enabled2, bool enabled3, bool enabled4)
{
    glitch::scene::CParticleAttractionAffector *particleAttractionAffector = new glitch::scene::CParticleAttractionAffector(vector3df2, value, enabled, enabled2, enabled3, enabled4);
    return particleAttractionAffector;
}

glitch::scene::CParticleAnimatedMeshSceneNodeEmitter *glitch::scene::CParticleSystemSceneNode::createAnimatedMeshSceneNodeEmitter(glitch::scene::IAnimatedMeshSceneNode *animatedMeshSceneNode, bool enabled, const glitch::core::vector3df &vector3df2, float value, int value2, bool enabled2, unsigned int value3, unsigned int value4, const glitch::video::SColor &color, const glitch::video::SColor &color2, unsigned int value5, unsigned int value6, int value7)
{
    glitch::scene::CParticleAnimatedMeshSceneNodeEmitter *particleAnimatedMeshSceneNodeEmitter = new glitch::scene::CParticleAnimatedMeshSceneNodeEmitter(animatedMeshSceneNode, enabled, vector3df2, value, value2, enabled2, value3, value4, color, color2, value5, value6, value7);
    return particleAnimatedMeshSceneNodeEmitter;
}

glitch::scene::CParticleCylinderEmitter *glitch::scene::CParticleSystemSceneNode::createCylinderEmitter(const glitch::core::vector3df &vector3df2, float value, const glitch::core::vector3df &vector3df3, float value2, bool enabled, const glitch::core::vector3df &vector3df4, unsigned int value3, unsigned int value4, const glitch::video::SColor &color, const glitch::video::SColor &color2, unsigned int value5, unsigned int value6, int value7)
{
    glitch::scene::CParticleCylinderEmitter *particleCylinderEmitter = new glitch::scene::CParticleCylinderEmitter(vector3df2, value, vector3df3, value2, enabled, vector3df4, value3, value4, color, color2, value5, value6, value7);
    return particleCylinderEmitter;
}

glitch::scene::CParticleMeshEmitter *glitch::scene::CParticleSystemSceneNode::createMeshEmitter(const boost::intrusive_ptr<const glitch::scene::IMesh> &intrusive_ptr2, bool enabled, const glitch::core::vector3df &vector3df2, float value, int value2, bool enabled2, unsigned int value3, unsigned int value4, const glitch::video::SColor &color, const glitch::video::SColor &color2, unsigned int value5, unsigned int value6, int value7)
{
    glitch::scene::CParticleMeshEmitter *particleMeshEmitter = new glitch::scene::CParticleMeshEmitter(intrusive_ptr2, enabled, vector3df2, value, value2, enabled2, value3, value4, color, color2, value5, value6, value7);
    return particleMeshEmitter;
}
