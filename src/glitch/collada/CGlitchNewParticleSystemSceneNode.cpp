#include "glitch/collada/CGlitchNewParticleSystemSceneNode.h"
#include "functions.h"
#include "globals.h"
#include "glitch/core/aabbox3d.h"
#include "glitch/ps/GNPSLifeModel.h"
#include "glitch/ps/GNPSParticle.h"
#include "glitch/ps/GNPSSpinModel.h"
#include "glitch/ps/GNPSMotionModel.h"
#include "glitch/ps/GNPSColorModel.h"
#include "glitch/ps/GNPSSizeModel.h"
#include "glitch/ps/GNPSGenerationModel.h"
#include "glitch/ps/IParticleSystem.h"

glitch::scene::E_SCENE_NODE_TYPE glitch::collada::CGlitchNewParticleSystemSceneNode::getType() const
{
    return static_cast<glitch::scene::E_SCENE_NODE_TYPE>(0x67656164);
}

char *glitch::collada::CGlitchNewParticleSystemSceneNode::getUID() const
{
    return m_sgnpsEmitter->m_unk_0;
}

const glitch::core::aabbox3df &glitch::collada::CGlitchNewParticleSystemSceneNode::getTransformedBoundingBox() const
{
    return *static_cast<glitch::core::aabbox3d<float> *>(reinterpret_cast<void *>(m_transformedBoundingBox));
}

template<> glitch::ps::IParticleSystem<glitch::ps::GNPSParticle>::~IParticleSystem()
{
}

template<> glitch::ps::GNPSGenerationModel<glitch::ps::GNPSParticle>::~GNPSGenerationModel()
{
}

template<> glitch::ps::GNPSSizeModel<glitch::ps::GNPSParticle>::~GNPSSizeModel()
{
}

template<> glitch::ps::GNPSColorModel<glitch::ps::GNPSParticle>::~GNPSColorModel()
{
}

template<> glitch::ps::GNPSMotionModel<glitch::ps::GNPSParticle>::~GNPSMotionModel()
{
}

template<> glitch::ps::GNPSSpinModel<glitch::ps::GNPSParticle>::~GNPSSpinModel()
{
}

template<> glitch::ps::GNPSLifeModel<glitch::ps::GNPSParticle>::~GNPSLifeModel()
{
}
