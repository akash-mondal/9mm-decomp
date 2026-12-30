#include "glitch/collada/CParticleSystemSceneNode.h"
#include "functions.h"
#include "globals.h"
#include "glitch/core/aabbox3d.h"
#include "glitch/ps/PLifeModel.h"
#include "glitch/ps/SParticle.h"
#include "glitch/ps/PSpinModel.h"
#include "glitch/ps/PMotionModel.h"
#include "glitch/ps/PColorModel.h"
#include "glitch/ps/PSizeModel.h"
#include "glitch/ps/PGenerationModel.h"
#include "glitch/ps/IParticleSystem.h"

glitch::scene::E_SCENE_NODE_TYPE glitch::collada::CParticleSystemSceneNode::getType() const
{
    return static_cast<glitch::scene::E_SCENE_NODE_TYPE>(0x70656164);
}

char *glitch::collada::CParticleSystemSceneNode::getUID() const
{
    return reinterpret_cast<char *>(m_emitter->m_unk_0);
}

const glitch::core::aabbox3df &glitch::collada::CParticleSystemSceneNode::getTransformedBoundingBox() const
{
    return *static_cast<glitch::core::aabbox3d<float> *>(reinterpret_cast<void *>(m_transformedBoundingBox));
}

template<> glitch::ps::IParticleSystem<glitch::ps::SParticle>::~IParticleSystem()
{
}

template<> glitch::ps::PGenerationModel<glitch::ps::SParticle>::~PGenerationModel()
{
}

template<> glitch::ps::PSizeModel<glitch::ps::SParticle>::~PSizeModel()
{
}

template<> glitch::ps::PColorModel<glitch::ps::SParticle>::~PColorModel()
{
}

template<> glitch::ps::PMotionModel<glitch::ps::SParticle>::~PMotionModel()
{
}

template<> glitch::ps::PSpinModel<glitch::ps::SParticle>::~PSpinModel()
{
}

template<> glitch::ps::PLifeModel<glitch::ps::SParticle>::~PLifeModel()
{
}
