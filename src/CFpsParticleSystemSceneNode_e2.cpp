#include "game/CFpsParticleSystemSceneNode.h"
#include "game/CFpsParticleAttractionAffector.h"
#include "game/CFpsParticleBoxEmitter.h"
#include "game/CFpsParticleFadeOutAffector.h"
#include "game/CFpsParticleGravityAffector.h"
#include "game/CFpsParticleRotationAffector.h"
#include "glitch/os/Randomizer.h"
#include "glitch/scene/CSceneManager.h"
#include "glitch/video/CMaterial.h"

CFpsParticleRotationAffector *CFpsParticleSystemSceneNode::createRotationAffector(
    const glitch::core::vector3df &pivotPoint,
    const glitch::core::vector3df &minSpeed,
    const glitch::core::vector3df &maxSpeed,
    float startTimePercent,
    float endTimePercent)
{
    return new CFpsParticleRotationAffector(
        this, pivotPoint, minSpeed, maxSpeed, startTimePercent, endTimePercent);
}

CFpsParticleGravityAffector *CFpsParticleSystemSceneNode::createGravityAffector(
    const glitch::core::vector3df &gravity,
    float startTimePercent,
    float endTimePercent)
{
    return new CFpsParticleGravityAffector(gravity, startTimePercent, endTimePercent);
}

CFpsParticleFadeOutAffector *CFpsParticleSystemSceneNode::createFadeOutParticleAffector(
    const glitch::video::SColor &targetColor,
    float startTimePercent,
    float endTimePercent)
{
    return new CFpsParticleFadeOutAffector(targetColor, startTimePercent, endTimePercent);
}

CFpsParticleAttractionAffector *CFpsParticleSystemSceneNode::createAttractionAffector(
    const glitch::core::vector3df &point,
    float speed,
    bool attract,
    bool affectX,
    bool affectY,
    bool affectZ)
{
    return new CFpsParticleAttractionAffector(point, speed, attract, affectX, affectY, affectZ);
}

CFpsParticleBoxEmitter *CFpsParticleSystemSceneNode::createBoxEmitter(
    const glitch::core::aabbox3df &box,
    const glitch::core::vector3df &direction,
    unsigned int speedVariation,
    unsigned int minParticlesPerSecond,
    unsigned int maxParticlesPerSecond,
    float minLifeTime,
    float maxLifeTime,
    int sizeVariation,
    const glitch::video::SColor &minStartColor,
    const glitch::video::SColor &maxStartColor,
    unsigned int particleWidth,
    unsigned int particleHeight,
    int maxAngleDegreesXY,
    int maxAngleDegreesYZ,
    int maxAngleDegreesXZ,
    int initialRotMin,
    int initialRotMax)
{
    return new CFpsParticleBoxEmitter(
        box, direction, speedVariation, minParticlesPerSecond, maxParticlesPerSecond,
        minLifeTime, maxLifeTime, sizeVariation, minStartColor, maxStartColor,
        particleWidth, particleHeight, maxAngleDegreesXY, maxAngleDegreesYZ,
        maxAngleDegreesXZ, initialRotMin, initialRotMax);
}

void CFpsParticleSystemSceneNode::addAffector(IFpsParticleAffector *affector)
{
    affector->grab();
    m_affectors.push_back(affector);
}

void CFpsParticleSystemSceneNode::SetRandomLifeTime()
{
    m_unk_160 = 0;
    m_unk_16C = 0;
    m_unk_170 = 0;

    if (m_sysMinLifeTime != m_sysMaxLifeTime)
    {
        m_unk_164 = glitch::os::Randomizer::rand() %
                        (m_sysMaxLifeTime - m_sysMinLifeTime) +
                    m_sysMinLifeTime;
    }
    else
    {
        m_unk_164 = m_sysMinLifeTime;
    }

    if (m_restartTimeMin != m_restartTimeMax)
    {
        m_unk_168 = glitch::os::Randomizer::rand() %
                        (m_restartTimeMax - m_restartTimeMin) +
                    m_restartTimeMin;
    }
    else
    {
        m_unk_168 = m_restartTimeMin;
    }
}

void CFpsParticleSystemSceneNode::Restart(bool clearParticles)
{
    if (clearParticles)
        m_particleArray.clear();

    m_emitter->Reset();
    m_unk_174 = false;
    m_unk_130 = 0;
    SetRandomLifeTime();
}

void CFpsParticleSystemSceneNode::removeAffector(IFpsParticleAffector *affector)
{
    for (std::list<IFpsParticleAffector *>::iterator it = m_affectors.begin();
         it != m_affectors.end(); ++it)
    {
        if (*it == affector)
        {
            affector->drop();
            m_affectors.erase(it);
            break;
        }
    }
}

bool CFpsParticleSystemSceneNode::onRegisterSceneNode()
{
    if ((m_unk_108 & 1) == 0 || m_particleArray.size() == 0)
        return false;

    m_sceneManager->registerNodeForRendering(
        this, m_material, reinterpret_cast<void *>(1),
        static_cast<glitch::scene::E_SCENE_NODE_RENDER_PASS>(3), 0, 0x7fffffff);

    return glitch::scene::ISceneNode::onRegisterSceneNode();
}

void CFpsParticleSystemSceneNode::removeAllSizeAffectors()
{
    std::list<IFpsParticleAffector *>::iterator it = m_affectors.begin();
    while (it != m_affectors.end())
    {
        IFpsParticleAffector *affector = *it;
        if (affector->getType() == 5)
        {
            affector->drop();
            it = m_affectors.erase(it);
        }
        else
        {
            ++it;
        }
    }
}

void CFpsParticleSystemSceneNode::removeAllAffectors()
{
    std::list<IFpsParticleAffector *>::iterator it = m_affectors.begin();
    while (it != m_affectors.end())
    {
        (*it)->drop();
        it = m_affectors.erase(it);
    }
}

void CFpsParticleSystemSceneNode::onAnimate(unsigned int timeMs)
{
    if ((m_unk_108 & 1) != 0)
    {
        glitch::scene::ISceneNode::onAnimate(timeMs);
        doParticleSystem(timeMs);
    }
}

void CFpsParticleSystemSceneNode::setMaterial(
    boost::intrusive_ptr<glitch::video::CMaterial> &material)
{
    m_material = material;
}
