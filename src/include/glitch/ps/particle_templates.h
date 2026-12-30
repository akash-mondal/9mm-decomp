#pragma once
// The bodies of the particle system templates. Included by the two scene nodes that create particle systems.
#include <float.h>
#include <math.h>
#include <string.h>
#include <algorithm>
#include "boost/functional/hash.hpp"
#include "glitch/core/CMatrix4.h"
#include "glitch/core/vector2d.h"
#include "glitch/collada/SAnimationAccessor.h"
#include "glitch/ps/IParticleContext.h"
#include "glitch/ps/IParticleSystem.h"
#include "glitch/ps/PColorModel.h"
#include "glitch/ps/PDBox.h"
#include "glitch/ps/PDCylinder.h"
#include "glitch/ps/PDSphere.h"
#include "glitch/ps/PEmitterModel.h"
#include "glitch/ps/PForce.h"
#include "glitch/ps/PForcesModel.h"
#include "glitch/ps/PGenerationModel.h"
#include "glitch/ps/PLifeModel.h"
#include "glitch/ps/PMotionModel.h"
#include "glitch/ps/PRenderDataBillboardModel.h"
#include "glitch/ps/PSBillboardColorBaker.h"
#include "glitch/ps/PSBillboardNormalBaker.h"
#include "glitch/ps/PSBillboardPositionBaker.h"
#include "glitch/ps/PSBillboardTexCoordsBaker.h"
#include "glitch/ps/PSConstants.h"
#include "glitch/ps/PSGenericPositionBaker.h"
#include "glitch/ps/PSManager.h"
#include "glitch/ps/PSNullBakers.h"
#include "glitch/ps/PSRandom.h"
#include "glitch/ps/PSizeModel.h"
#include "glitch/ps/PSpinModel.h"
#include "glitch/ps/ParticleOrder.h"
#include "glitch/ps/SParticle.h"
#include "glitch/core/quaternion.h"
#include "glitch/scene/CMeshBuffer.h"
#include "glitch/video/CMaterial.h"
#include "glitch/video/CMaterialRenderer.h"
#include "glitch/video/CParticleSystemBaker.h"
#include "glitch/video/CVertexStreams.h"
#include "functions.h"

namespace glitch { namespace ps {

const float DEGREES_HALF_TURN = 180.0f;
const float FULL_TURN = 2.0f * 3.14159265f;

// the minimal standard generator of Park and Miller (Schrage's method)
inline double PSRandom::Rand()
{
    const int A = 48271;
    const int M = 2147483647;
    const int Q = M / A;
    const int R = M % A;

    m_unk_0 = A * (m_unk_0 % Q) - R * (m_unk_0 / Q);
    if (m_unk_0 < 0)
        m_unk_0 += M;
    return m_unk_0 / (double)M;
}

inline float randomFloat(PSRandom *random)
{
    return (float)random->Rand();
}

inline core::vector3df PSRandom::RandVec()
{
    return core::vector3df((float)Rand(), (float)Rand(), (float)Rand());
}

template<typename T0> unsigned int IParticleContext<T0>::hashString(const char *name)
{
    return boost::hash<std::string>()(name);
}

template<typename T0> template<typename M0> void IParticleContext<T0>::registerPParameter(M0 &parameter, const char *name)
{
    m_unk_30.insert(std::pair<const unsigned long, void *>(hashString(name), &parameter));
}

template<typename T0> void *IParticleContext<T0>::getParameter(const char *name)
{
    return m_unk_30[hashString(name)];
}

template<typename T0> template<typename M0> void IParticleContext<T0>::setParameter(const char *name, M0 value)
{
    M0 *parameter = static_cast<M0 *>(m_unk_30[hashString(name)]);
    if (parameter)
        *parameter = value;
}

template<typename T0> IParticleContext<T0>::IParticleContext()
    : m_unk_21(false), m_unk_48(0.0f), m_unk_4C(0.0f), m_unk_50(0.0f), m_unk_54(false)
{
    registerPParameter(m_animationData, "AnimationDatabase");
}

template<typename T0> IParticleContext<T0>::~IParticleContext()
{
}

template<typename T0> IParticleSystem<T0>::~IParticleSystem()
{
}

template<typename T0> PSRandom *IParticleSystem<T0>::getPRand()
{
    return &m_pRand;
}

template<typename T0> const core::matrix4 *IParticleSystem<T0>::getWorldMatrixPtr() const
{
    return m_worldMatrixPtr;
}

template<typename T0> void IParticleSystem<T0>::init()
{
    m_pRand.m_unk_0 = m_unk_8;
    this->m_unk_4C = 0.0f;
    this->m_unk_48 = 0.0f;
    this->initGenerationModel();
    this->initPSizeModel();
    this->initPColorModel();
    this->initPEmitterModel();
    this->initPMotionModel();
    this->initPForcesModel();
    this->initPSpinModel();
    this->initPLifeModel();
    this->initPRenderDataModel();
}

template<typename T0> inline bool isAlive(const T0 &particle)
{
    return particle.m_age < particle.m_life && particle.m_age >= 0.0f;
}

template<typename T0> inline bool isDead(const T0 &particle)
{
    return particle.m_age >= particle.m_life || particle.m_age < 0.0f;
}

template<typename T0> void IParticleSystem<T0>::update(float time)
{
    typedef typename IParticleContext<T0>::ParticleItt ParticleItt;

    if (time - this->m_unk_48 < 0.0f)
        init();
    this->m_unk_4C = this->m_unk_48;
    this->m_unk_48 = time;
    this->m_unk_50 = this->m_unk_48 - this->m_unk_4C;

    const ParticleItt born = this->generateParticles();
    const ParticleItt first = this->m_unk_24.begin();
    const ParticleItt last = this->m_unk_24.end();
    this->initPLife(born, last);
    this->initPColor(born, last);
    this->initPSize(born, last);
    this->initPPosition(born, last);
    this->initPForces(born, last);
    this->initPMotion(born, last);
    this->initPSpin(born, last);
    this->initPRenderData(born, last);
    this->applyPLife(first, last);

    // the dead ones are replaced by living ones from the end
    const ParticleItt start = this->m_unk_24.begin();
    const ParticleItt stop = this->m_unk_24.end();
    int count = this->m_unk_24.size();
    ParticleItt end = stop;
    ParticleItt it = start;
    for (; it != end; ++it) {
        if (isDead(*it)) {
            --count;
            --end;
            while (it < end) {
                if (isAlive(*end))
                    break;
                --count;
                --end;
            }
            if (it == end)
                break;
            std::swap(*it, *end);
        }
    }
    this->m_unk_24.resize(count);

    const ParticleItt begin = this->m_unk_24.begin();
    const ParticleItt living = this->m_unk_24.end();
    this->applyPColor(begin, living);
    this->applyPSize(begin, living);
    this->applyPForces(begin, living);
    this->applyPMotion(begin, living);
    this->applyPSpin(begin, living);
    this->applyPRenderData(begin, living);
}

// ---- how many particles are born

template<typename T0> PGenerationModel<T0>::PGenerationModel()
    : m_unk_4(1.0f), m_unk_8(1), m_unk_C(0.0f), m_unk_10(0.0f)
{
    this->registerPParameter(m_unk_4, "BirthRate");
    this->registerPParameter(m_unk_8, "MaxParticles");
}

template<typename T0> PGenerationModel<T0>::~PGenerationModel()
{
}

template<typename T0> void PGenerationModel<T0>::initGenerationModel()
{
    m_unk_10 = 0.0f;
    this->m_unk_24.clear();
    this->m_unk_24.reserve(m_unk_8);
}

template<typename T0> typename IParticleContext<T0>::ParticleItt PGenerationModel<T0>::generateParticles()
{
    const int oldSize = this->m_unk_24.size();
    m_unk_C = this->m_unk_48 - this->m_unk_4C;
    const float born = m_unk_C * m_unk_4 + m_unk_10;
    const int count = (int)born;
    m_unk_10 = born - count;
    if (count > 0) {
        int size = oldSize + count;
        if (size > m_unk_8 && m_unk_8 != 0)
            size = m_unk_8;
        this->m_unk_24.resize(size);
        return this->m_unk_24.begin() + oldSize;
    }
    return this->m_unk_24.end();
}

// ---- life

template<typename T0> PLifeModel<T0>::PLifeModel()
{
    this->registerPParameter(m_unk_4, "Life");
    this->registerPParameter(m_unk_8, "LifeVariation");
}

template<typename T0> PLifeModel<T0>::~PLifeModel()
{
}

template<typename T0> void PLifeModel<T0>::initPLifeModel()
{
}

template<typename T0> void PLifeModel<T0>::initPLife(typename IParticleContext<T0>::ParticleItt it, typename IParticleContext<T0>::ParticleItt end)
{
    PSRandom *random = this->getPRand();
    for (; it != end; ++it) {
        const float variation = randomFloat(random) * m_unk_8 + m_unk_8 * -0.5f;
        it->m_age = 0.0f;
        it->m_life = variation + m_unk_4;
    }
}

template<typename T0> void PLifeModel<T0>::applyPLife(typename IParticleContext<T0>::ParticleItt it, typename IParticleContext<T0>::ParticleItt end)
{
    for (; it != end; ++it)
        it->m_age += this->m_unk_50;
}

// ---- size

template<typename T0> PSizeModel<T0>::PSizeModel()
    : m_unk_4(1.0f), m_unk_8(0.0f), m_unk_C(0.0f), m_unk_10(0.0f)
{
    this->registerPParameter(m_unk_4, "TargetSize");
    this->registerPParameter(m_unk_8, "SizeVariation");
    this->registerPParameter(m_unk_C, "SizeGrowthTime");
    this->registerPParameter(m_unk_10, "SizeFadeTime");
}

template<typename T0> PSizeModel<T0>::~PSizeModel()
{
}

template<typename T0> void PSizeModel<T0>::initPSizeModel()
{
}

template<typename T0> void PSizeModel<T0>::initPSize(typename IParticleContext<T0>::ParticleItt it, typename IParticleContext<T0>::ParticleItt end)
{
    PSRandom *random = this->getPRand();
    const float spread = m_unk_4 * m_unk_8;
    for (; it != end; ++it) {
        const float variation = randomFloat(random) * spread + spread * -0.5f;
        if (m_unk_C > 0.0f) {
            it->m_size = 0.0f;
            it->m_targetSize = variation + m_unk_4;
        } else {
            it->m_size = it->m_targetSize = variation + m_unk_4;
        }
    }
}

template<typename T0> void PSizeModel<T0>::applyPSize(typename IParticleContext<T0>::ParticleItt it, typename IParticleContext<T0>::ParticleItt end)
{
    for (; it != end; ++it) {
        it->m_size = it->m_targetSize;
        if (m_unk_C > 0.0f && it->m_age < m_unk_C)
            it->m_size *= it->m_age / m_unk_C;
        if (m_unk_10 > 0.0f && it->m_life - it->m_age < m_unk_10)
            it->m_size = it->m_targetSize * ((it->m_life - it->m_age) / m_unk_10);
    }
}

// ---- colour and texture animation

template<typename T0> PColorModel<T0>::PColorModel()
    : m_unk_4(0), m_unk_8(0), m_unk_C(PANIM_KEY_MAPPING_TIME), m_unk_10(0.0f), m_unk_14(0.0f), m_unk_18(0.0f), m_unk_1C(0.0f)
{
    this->registerPParameter(m_unk_4, "TextureTransformTrack");
    this->registerPParameter(m_unk_8, "DiffuseColorTrack");
    this->registerPParameter(m_unk_C, "AnimKeyMappingType");
    this->registerPParameter(m_unk_10, "AnimOffset");
    this->registerPParameter(m_unk_14, "AnimOffsetVariation");
    this->registerPParameter(m_unk_18, "AnimLength");
    this->registerPParameter(m_unk_1C, "AnimLengthVariation");
    this->registerPParameter(m_unk_20, "AnimScaleMultiplier");
    this->registerPParameter(m_unk_24, "AnimScaleMultiplierVariation");
}

template<typename T0> PColorModel<T0>::~PColorModel()
{
}

template<typename T0> void PColorModel<T0>::initPColorModel()
{
}

template<typename T0> bool PColorModel<T0>::hasColorAnimationTrack()
{
    return m_unk_8 != 0;
}

template<typename T0> void PColorModel<T0>::initPColor(typename IParticleContext<T0>::ParticleItt it, typename IParticleContext<T0>::ParticleItt end)
{
    if (!m_unk_4 && !m_unk_8)
        return;

    PSRandom *random = this->getPRand();
    const float offsetSpread = m_unk_10 * m_unk_14;
    const float lengthSpread = m_unk_18 * m_unk_1C;
    for (; it != end; ++it) {
        const float offset = offsetSpread != 0.0f ? randomFloat(random) * offsetSpread + offsetSpread * -0.5f : 0.0f;
        const float length = lengthSpread != 0.0f ? randomFloat(random) * lengthSpread + lengthSpread * -0.5f : 0.0f;
        it->m_animOffset = offset + m_unk_10;
        it->m_animLength = length + m_unk_18;
    }
}

struct STextureTransform {
    STextureTransform() : m_offset(0.0f, 0.0f), m_rotation(0.0f), m_scale(1.0f, 1.0f) {}

    core::vector2df m_offset;
    float m_rotation;
    core::vector2df m_scale;
};

template<typename T0> void PColorModel<T0>::applyPColor(typename IParticleContext<T0>::ParticleItt it, typename IParticleContext<T0>::ParticleItt end)
{
    if (!m_unk_8 && !m_unk_4)
        return;

    int transformKey = 0;
    collada::SAnimationCache cache;
    for (; it != end; ++it) {
        const float time = (m_unk_C == PANIM_KEY_MAPPING_LIFE ? it->m_age * it->m_animLength / it->m_life * m_unk_20 + it->m_animOffset : it->m_animOffset + it->m_age) * 1000.0f;

        if (m_unk_4) {
            const collada::SAnimationAccessor accessor(m_unk_4, this->m_animationData, &cache);
            STextureTransform transform;
            accessor.getValue((int)time, &transform, transformKey, false);
            const float cosine = cosf(transform.m_rotation);
            const float sine = sinf(transform.m_rotation);
            it->m_textureUX = transform.m_scale.X * cosine;
            it->m_textureUY = -sine * transform.m_scale.X;
            it->m_textureU = transform.m_offset.X;
            it->m_textureVX = sine * transform.m_scale.Y;
            it->m_textureVY = cosine * transform.m_scale.Y;
            it->m_textureV = transform.m_offset.Y;
        }
        if (m_unk_8) {
            int colorKey = (int)(time / 33.333332);
            const collada::SAnimationAccessor accessor(m_unk_8, this->m_animationData, &cache);
            accessor.getValue((int)time, &it->m_color, colorKey, true);
        }
    }
}

// ---- the place of birth

template<typename T0> PEmitterModel<T0>::PEmitterModel()
    : m_pdSphere(new PDBox(core::vector3df(-1.0f, -1.0f, -1.0f), core::vector3df(1.0f, 1.0f, 1.0f))),
      m_unk_8(PSEMITTER_BOX), m_unk_C(2.0f), m_unk_10(2.0f), m_unk_14(2.0f)
{
    this->registerPParameter(m_unk_8, "EmitterType");
    this->registerPParameter(m_unk_C, "RadiusLength");
    this->registerPParameter(m_unk_10, "Width");
    this->registerPParameter(m_unk_14, "Height");
}

template<typename T0> PEmitterModel<T0>::~PEmitterModel()
{
    delete m_pdSphere;
}

template<typename T0> void PEmitterModel<T0>::initPEmitterModel()
{
    if (m_pdSphere) {
        delete m_pdSphere;
        m_pdSphere = 0;
    }
    switch (m_unk_8) {
    case PSEMITTER_BOX:
        m_pdSphere = new PDBox(m_unk_10, m_unk_14, m_unk_C);
        break;
    case PSEMITTER_SPHERE:
        m_pdSphere = new PDSphere(core::vector3df(0.0f, 0.0f, 0.0f), m_unk_C, 0.0f);
        break;
    case PSEMITTER_CYLINDER:
        m_pdSphere = new PDCylinder(m_unk_14, m_unk_C);
        break;
    }
}

template<typename T0> void PEmitterModel<T0>::initPPosition(typename IParticleContext<T0>::ParticleItt it, typename IParticleContext<T0>::ParticleItt end)
{
    PSRandom *random = this->getPRand();
    if (!this->m_unk_54 && this->getWorldMatrixPtr())
        m_pdSphere->transform(*this->getWorldMatrixPtr());
    for (; it != end; ++it)
        it->m_position = m_pdSphere->generate(*random);
}

// ---- motion

template<typename T0> PMotionModel<T0>::PMotionModel()
{
    this->registerPParameter(m_unk_4, "Direction");
    this->registerPParameter(m_unk_10, "DirectionVariation");
    this->registerPParameter(m_unk_14, "Speed");
    this->registerPParameter(m_unk_18, "SpeedVariation");
}

template<typename T0> PMotionModel<T0>::~PMotionModel()
{
}

template<typename T0> void PMotionModel<T0>::initPMotionModel()
{
}

inline bool isNull(const core::vector3df &v)
{
    return v.X == 0.0f && v.Y == 0.0f && v.Z == 0.0f;
}

template<typename T0> void PMotionModel<T0>::initPMotion(typename IParticleContext<T0>::ParticleItt it, typename IParticleContext<T0>::ParticleItt end)
{
    PSRandom *random = this->getPRand();
    const core::matrix4 world = this->getWorldMatrixPtr() ? core::matrix4(*this->getWorldMatrixPtr()) : core::matrix4();
    const float directionSpread = m_unk_10 * DEGREES_HALF_TURN;
    const float speedSpread = m_unk_14 * m_unk_18;
    core::vector3df direction(0.0f, 0.0f, 1.0f);
    for (; it != end; ++it) {
        const float speed = speedSpread != 0.0f ? randomFloat(random) * speedSpread + speedSpread * -0.5f : 0.0f;
        if (isNull(m_unk_4)) {
            it->m_velocity = (random->RandVec() - vHalf).normalize();
            it->m_velocity *= speed + m_unk_14;
        } else {
            if (m_unk_10 > 0.0f) {
                core::vector3df varied(m_unk_4);
                varied.rotateXYBy(randomFloat(random) * directionSpread + directionSpread * -0.5f);
                varied.rotateYZBy(randomFloat(random) * directionSpread + directionSpread * -0.5f);
                varied.rotateXZBy(randomFloat(random) * directionSpread + directionSpread * -0.5f);
                direction = varied;
            } else {
                direction = m_unk_4;
            }
            world.rotateVect(direction);
            it->m_velocity = direction.normalize() * (speed + m_unk_14);
        }
    }
}

template<typename T0> void PMotionModel<T0>::applyPMotion(typename IParticleContext<T0>::ParticleItt it, typename IParticleContext<T0>::ParticleItt end)
{
    for (; it != end; ++it)
        it->m_position += it->m_velocity * this->m_unk_50;
}

// ---- spin

template<typename T0> PSpinModel<T0>::PSpinModel()
{
    this->registerPParameter(m_unk_4, "SpinTime");
    this->registerPParameter(m_unk_8, "SpinVariation");
    this->registerPParameter(m_unk_C, "SpinPhase");
    this->registerPParameter(m_unk_10, "SpinPhaseVariation");
    this->registerPParameter(m_unk_14, "SpinAxis");
    this->registerPParameter(m_unk_20, "SpinAxisVariation");
    this->registerPParameter(m_unk_24, "SpinAxisType");
}

template<typename T0> PSpinModel<T0>::~PSpinModel()
{
}

template<typename T0> void PSpinModel<T0>::initPSpinModel()
{
}

template<typename T0> void PSpinModel<T0>::initPSpin(typename IParticleContext<T0>::ParticleItt it, typename IParticleContext<T0>::ParticleItt end)
{
    PSRandom *random = this->getPRand();
    const float timeSpread = m_unk_4 * m_unk_8;
    const float phaseSpread = m_unk_C * m_unk_10;
    const float axisSpread = m_unk_20 * DEGREES_HALF_TURN;
    for (; it != end; ++it) {
        it->m_spinTime = (timeSpread != 0.0f ? randomFloat(random) * timeSpread + timeSpread * -0.5f : 0.0f) + m_unk_4;
        it->m_angle = (phaseSpread != 0.0f ? randomFloat(random) * phaseSpread + phaseSpread * -0.5f : 0.0f) + m_unk_C;
        if (m_unk_24 == PSPIN_RANDOM) {
            it->m_spinAxis = (random->RandVec() - vHalf).normalize();
        } else {
            core::vector3df axis = m_unk_24 == PSPIN_DIRECTION ? it->m_velocity : m_unk_14;
            if (axisSpread > 0.0f) {
                axis.rotateXYBy(randomFloat(random) * axisSpread + axisSpread * -0.5f);
                axis.rotateYZBy(randomFloat(random) * axisSpread + axisSpread * -0.5f);
                axis.rotateXZBy(randomFloat(random) * axisSpread + axisSpread * -0.5f);
            }
            it->m_spinAxis = axis.normalize();
        }
    }
}

template<typename T0> void PSpinModel<T0>::applyPSpin(typename IParticleContext<T0>::ParticleItt it, typename IParticleContext<T0>::ParticleItt end)
{
    for (; it != end; ++it)
        it->m_angle += it->m_spinTime != 0.0f ? FULL_TURN / it->m_spinTime * this->m_unk_50 : 0.0f;
}

// ---- forces

template<typename T0> PForcesModel<T0>::~PForcesModel()
{
    PForce<T0> **end = &*m_unk_4.end();
    for (PForce<T0> **it = &*m_unk_4.begin(); it != end; ++it)
        delete *it;
}

template<typename T0> void PForcesModel<T0>::initPForcesModel()
{
    sortForces();
}

template<typename T0> void PForcesModel<T0>::initPForces(typename IParticleContext<T0>::ParticleItt, typename IParticleContext<T0>::ParticleItt)
{
}

template<typename T0> void PForcesModel<T0>::sortForces()
{
    if (m_unk_10) {
        std::sort(m_unk_4.begin(), m_unk_4.end(), SortPriorityForce<T0>());
        m_unk_10 = false;
    }
}

template<typename T0> int PForcesModel<T0>::addPForce(PForce<T0> *force)
{
    m_unk_4.push_back(force);
    m_unk_10 = true;
    return m_unk_4.size();
}

template<typename T0> void PForcesModel<T0>::removePForce(PForce<T0> *force)
{
    typename std::vector<PForce<T0> *, core::SAllocator<PForce<T0> *> >::iterator it = std::find_if(m_unk_4.begin(), m_unk_4.end(), CompareForce<T0>(force));
    if (it != m_unk_4.end()) {
        delete *it;
        m_unk_4.erase(it);
        m_unk_10 = true;
    }
}

template<typename T0> void PForcesModel<T0>::removePForce(int index)
{
    if (index > 0 && index < (int)m_unk_4.size()) {
        const typename std::vector<PForce<T0> *, core::SAllocator<PForce<T0> *> >::iterator it = m_unk_4.begin() + index;
        delete *it;
        m_unk_4.erase(it);
    }
}

template<typename T0> void PForcesModel<T0>::applyPForces(typename IParticleContext<T0>::ParticleItt it, typename IParticleContext<T0>::ParticleItt end)
{
    sortForces();
    typename std::vector<PForce<T0> *, core::SAllocator<PForce<T0> *> >::iterator force = m_unk_4.begin();
    const typename std::vector<PForce<T0> *, core::SAllocator<PForce<T0> *> >::iterator last = m_unk_4.end();
    for (; force != last; ++force)
        (*force)->apply(it, end, this);
}

// ---- the vertices of the particles

template<typename T0> void PSBillboardPositionBaker<T0>::getPerParticleSystemPosition(const IParticleContext<T0> *context, const core::matrix4 *view)
{
    Position[0] = core::vector3df((*view)[1], (*view)[5], (*view)[9]);
    Position[1] = core::vector3df(-(*view)[2], -(*view)[6], -(*view)[10]);

    const core::matrix4 *world = context->getWorldMatrixPtr();
    if (context->m_unk_21) {
        world->rotateVect(Position[2], context->m_unk_8[0]);
        world->rotateVect(Position[3], context->m_unk_8[1]);
    } else {
        Position[2] = context->m_unk_8[0];
        Position[3] = context->m_unk_8[1];
    }
    core::vector3df right = context->m_unk_8[0];
    core::vector3df up = context->m_unk_8[1];
    if (context->m_unk_4[0] && context->m_unk_4[1])
        return;

    Position[2] = Position[0].crossProduct(Position[1]).normalize() * 0.5f;
    Position[3] = Position[0].normalize() * 0.5f;
    const core::vector3df normal = Position[3].crossProduct(Position[2]);
    if (context->m_unk_4[0]) {
        Position[2] = right.normalize() * 0.5f;
        Position[3] = Position[2].crossProduct(normal).normalize() * 0.5f;
    }
    if (context->m_unk_4[1]) {
        Position[3] = up.normalize() * 0.5f;
        Position[2] = normal.crossProduct(Position[3]).normalize() * 0.5f;
    }
}

template<typename T0> void PSBillboardPositionBaker<T0>::convertVertexPosition(__gnu_cxx::__normal_iterator<const T0 *, std::vector<T0, core::SAllocator<T0> > > it, unsigned int vertex, unsigned int index, const video::SVertexStream::SMapBuffer<core::vector3df> &positions)
{
    Position[8] = (it->m_position + Pivot) + Position[index + 4] * it->m_size;
    positions[vertex] = Position[8];
}

template<typename T0> void PSGenericPositionBaker<T0>::getPerParticlePosition(const IParticleContext<T0> *, __gnu_cxx::__normal_iterator<const T0 *, std::vector<T0, core::SAllocator<T0> > > it)
{
    const core::vector3df forward(0.0f, 0.0f, 1.0f);
    core::vector3df axis = it->m_velocity.crossProduct(forward).normalize();
    core::vector3df direction = it->m_velocity;
    direction = direction.normalize();
    core::quaternion rotation;
    rotation.fromAngleAxis(acosf(direction.dotProduct(forward)), -axis);
    rotation.getMatrix(RotMat);

    core::quaternion spin;
    if (it->m_angle > 0.0f) {
        const core::vector3df spinAxis = it->m_spinAxis.X > 0.0f ? -it->m_spinAxis : it->m_spinAxis;
        spin.fromAngleAxis(it->m_angle, spinAxis);
        spin.getMatrix(SpinMat);
    }
}

template<typename T0> void PSGenericPositionBaker<T0>::convertVertexPosition(__gnu_cxx::__normal_iterator<const T0 *, std::vector<T0, core::SAllocator<T0> > > it, unsigned int vertex, unsigned int, const video::SVertexStream::SMapBuffer<core::vector3df> &positions)
{
    core::vector3df &position = positions[vertex];
    SceneNodeWorldMat->transformVect(position);
    position -= SceneNodeWorldMat->getTranslation();
    SpinMat.rotateVect(position);
    RotMat.rotateVect(position);
    position += it->m_position;
}

}
namespace video {

inline SVertexStream &getStream(CVertexStreams *streams, unsigned int index)
{
    return reinterpret_cast<SVertexStream (&)[1]>(streams->m_unk_14)[index];
}

template<typename T0> template<typename M0, typename M1, typename M2, typename M3, typename M4>
void CParticleSystemBaker<T0>::bake(const ps::IParticleContext<T0> *context, const CVertexStreams *mesh, CVertexStreams *target, const core::matrix4 *view, const boost::intrusive_ptr<CMaterial> &material)
{
    // every particle starts as a copy of the mesh
    const unsigned short stride = getStream(target, 0).m_unk_E;
    boost::intrusive_ptr<IBuffer> targetBuffer = target->m_unk_14.m_unk_0;
    boost::intrusive_ptr<const IBuffer> meshBuffer = mesh->m_unk_14.m_unk_0;
    char *to = (char *)targetBuffer->map(EBMA_2);
    const char *from = (const char *)meshBuffer->map(EBRMA_0);
    const unsigned int size = stride * mesh->m_data;
    for (int i = 0; i < (int)context->m_unk_24.size(); ++i, to += size) {
        memcpy(to, from, size);
    }
    targetBuffer->unmap();
    meshBuffer->unmap();

    SVertexStream::SMapBuffer<core::vector3df> positions;
    positions.reset(getStream(target, 0), EBMA_5);
    SVertexStream::SMapBuffer<core::vector3df> normals;
    normals.reset(getStream(target, (unsigned char)(target->m_unk_C + 1)), EBMA_5);
    SVertexStream::SMapBuffer<core::vector2df> texCoords;
    texCoords.reset(getStream(target, 1), EBMA_5);
    SVertexStream::SMapBuffer<SColor> colors;
    if (M0::HAS_COLORS) {
        colors.reset(*target->getStream(EVA_COLOR0, &getStream(target, 0), target->m_unk_10), EBMA_5);
    }
    M4::getPerParticleSystemParameters(material);
    M1::getPerParticleSystemNormal(context, view);
    M2::getPerParticleSystemPosition(context, view);

    typedef typename std::vector<T0, core::SAllocator<T0> >::const_iterator Iterator;
    const Iterator end = context->m_unk_24.end();
    unsigned int vertex = 0;
    for (Iterator it = context->m_unk_24.begin(); it != end; ++it) {
        M3::getPerParticleTexCoords(context, it);
        M0::getPerParticleColor(context, it);
        M2::getPerParticlePosition(context, it);
        const unsigned int count = mesh->m_data;
        for (int i = 0; i != (int)count; ++i, ++vertex) {
            M2::convertVertexPosition(it, vertex, i, positions);
            M1::convertVertexNormal(vertex, normals);
            M3::convertVertexTexCoords(vertex, i, texCoords);
            M0::convertVertexColor(vertex, colors);
        }
    }
}

}
namespace ps {

// ---- what the scene node draws

template<typename T0, typename T1, typename T2, typename T3, typename T4, typename T5> PRenderDataBillboardModel<T0, T1, T2, T3, T4, T5>::PRenderDataBillboardModel()
    : m_meshBuffer(0), m_unk_8C(true), m_unk_90(0), m_unk_94(0), m_unk_9C(0)
{
    this->registerPParameter(m_unk_8C, "AllocateBuffer");
    this->registerPParameter(m_meshBuffer, "RenderMesh");
    this->registerPParameter(m_unk_A0, "OutIndexBuffer");
    this->registerPParameter(m_unk_8, "RenderMaterial");
    this->registerPParameter(m_unk_90, "RenderBuffer");
    this->registerPParameter(m_renderBufferSizeNeeded, "RBufferSizeNeeded");
    this->registerPParameter(m_unk_30, "ViewMatrix");
    this->registerPParameter(m_unk_74, "BBox");
    this->m_unk_4[0] = false;
    this->m_unk_4[1] = false;
    this->IParticleContext<T0>::m_unk_8[0] = core::vector3df(0.5f, 0.0f, 0.0f);
    this->IParticleContext<T0>::m_unk_8[1] = core::vector3df(0.0f, 0.5f, 0.0f);
    this->m_unk_20 = false;
    m_unk_9C = new video::CParticleSystemBaker<T0>;
}

template<typename T0, typename T1, typename T2, typename T3, typename T4, typename T5> PRenderDataBillboardModel<T0, T1, T2, T3, T4, T5>::~PRenderDataBillboardModel()
{
    delete m_unk_9C;
    m_unk_9C = 0;
    deallocateBuffer();
}

template<typename T0, typename T1, typename T2, typename T3, typename T4, typename T5> void PRenderDataBillboardModel<T0, T1, T2, T3, T4, T5>::deallocateBuffer()
{
    if (m_unk_90 && m_unk_8C) {
        PS_FREE(m_unk_90);
        m_unk_90 = 0;
        m_pRenderData.m_vertexStreams->m_unk_14.m_unk_0->reset(0, 0, false);
    }
}

template<typename T0, typename T1, typename T2, typename T3, typename T4, typename T5> void PRenderDataBillboardModel<T0, T1, T2, T3, T4, T5>::initPRenderDataModel()
{
    const int maxParticles = *static_cast<int *>(this->getParameter("MaxParticles"));
    if (m_meshBuffer && m_unk_8) {
        m_pRenderData.setRenderDataInfo(m_meshBuffer, m_unk_8->m_unk_4->m_videoDriver);
        m_renderBufferSizeNeeded = maxParticles * m_pRenderData.m_unk_1C;
        m_pRenderData.m_primitiveStream.m_unk_14 = 1;
        m_pRenderData.m_primitiveStream.m_unk_8 = 0;
        m_pRenderData.m_primitiveStream.m_unk_C = 0;
        m_pRenderData.m_primitiveStream.m_unk_10 = 0;
        m_pRenderData.m_primitiveStream.m_buffer = m_unk_A0;
        m_unk_C = m_unk_8->m_unk_4->getParameterID(video::ESPT_DIFFUSE_COLOR, 0);
    }
}

template<typename T0, typename T1, typename T2, typename T3, typename T4, typename T5> int PRenderDataBillboardModel<T0, T1, T2, T3, T4, T5>::getRenderBufferSizeNeeded() const
{
    return m_renderBufferSizeNeeded;
}

template<typename T0, typename T1, typename T2, typename T3, typename T4, typename T5> void PRenderDataBillboardModel<T0, T1, T2, T3, T4, T5>::setRenderBuffer(void *buffer, unsigned long size)
{
    if (buffer) {
        deallocateBuffer();
        m_unk_8C = false;
        m_unk_90 = buffer;
        m_unk_94 = size;
        m_pRenderData.m_vertexStreams->m_unk_14.m_unk_0->reset(size, buffer, false);
    }
}

template<typename T0, typename T1, typename T2, typename T3, typename T4, typename T5> boost::intrusive_ptr<video::CVertexStreams> PRenderDataBillboardModel<T0, T1, T2, T3, T4, T5>::getRenderVertexStreams()
{
    return m_pRenderData.m_vertexStreams;
}

template<typename T0, typename T1, typename T2, typename T3, typename T4, typename T5> void PRenderDataBillboardModel<T0, T1, T2, T3, T4, T5>::initPRenderData(typename IParticleContext<T0>::ParticleItt, typename IParticleContext<T0>::ParticleItt)
{
}

template<typename T0, typename T1, typename T2, typename T3, typename T4, typename T5> void PRenderDataBillboardModel<T0, T1, T2, T3, T4, T5>::applyPRenderData(typename IParticleContext<T0>::ParticleItt it, typename IParticleContext<T0>::ParticleItt end)
{
    m_unk_74.MaxEdge.set(-FLT_MAX, -FLT_MAX, -FLT_MAX);
    m_unk_74.MinEdge.set(FLT_MAX, FLT_MAX, FLT_MAX);
    const core::vector3df eye = m_unk_30.getTranslation();
    typedef typename std::vector<T0, core::SAllocator<T0> >::const_iterator ConstIterator;
    for (typename IParticleContext<T0>::ParticleItt particle = it; particle != ConstIterator(end); ++particle) {
        particle->m_depth = (eye - particle->m_position).getLengthSQ();
        core::vector3df center;
        center.set(particle->m_position);
        const float extent = 0.5f * particle->m_size;
        m_unk_74.addInternalPoint(center + extent);
        m_unk_74.addInternalPoint(center - extent);
    }
    if (this->m_unk_54) {
        const core::vector3df offset = this->getWorldMatrixPtr()->getTranslation();
        m_unk_74.MinEdge += offset;
        m_unk_74.MaxEdge += offset;
    }
    std::sort(it, end, AlphaSort<T0>());
}

template<typename T0, typename T1, typename T2, typename T3, typename T4, typename T5> PRenderData *PRenderDataBillboardModel<T0, T1, T2, T3, T4, T5>::getRenderData(int)
{
    m_unk_9C->template bake<T2, T3, T4, T5, T1>(this, m_meshBuffer->m_unk_8.get(), m_pRenderData.m_vertexStreams.get(), &m_unk_30, m_unk_8);
    const unsigned int vertexCount = boost::intrusive_ptr<video::CVertexStreams>(m_meshBuffer->m_unk_8)->m_data;
    const unsigned int totalCount = this->m_unk_24.size() * vertexCount;
    m_pRenderData.m_vertexStreams->m_data = totalCount;
    m_pRenderData.m_primitiveStream.m_unk_8 = this->m_unk_24.size() * m_meshBuffer->m_primitiveStream.m_unk_8;
    m_pRenderData.m_primitiveStream.m_unk_C = 0;
    m_pRenderData.m_primitiveStream.m_unk_10 = totalCount;
    return &m_pRenderData;
}

// ---- a particle system is put together from its models

template<typename M0, typename M1, typename M2, typename M3, typename M4, typename M5, typename M6, typename M7, typename M8, typename M9>
IParticleSystem<M0> *PSManager::createParticleSystem()
{
    struct Mixin : IParticleSystem<M0>, M1, M2, M3, M4, M5, M6, M7, M8, M9 {
    };
    return new Mixin;
}

inline IParticleSystem<SParticle> *PSManager::createPCloudSystem(bool isBillboard)
{
    typedef SParticle P;
    if (isBillboard)
        return createParticleSystem<P, PGenerationModel<P>, PSizeModel<P>, PColorModel<P>, PEmitterModel<P>, PMotionModel<P>, PForcesModel<P>, PSpinModel<P>, PLifeModel<P>,
            PRenderDataBillboardModel<P, PSNullShaderParametersBaker, PSBillboardColorBaker<P>, PSBillboardNormalBaker<P>, PSBillboardPositionBaker<P>, PSBillboardTexCoordsBaker<P> > >();
    return createParticleSystem<P, PGenerationModel<P>, PSizeModel<P>, PColorModel<P>, PEmitterModel<P>, PMotionModel<P>, PForcesModel<P>, PSpinModel<P>, PLifeModel<P>,
        PRenderDataBillboardModel<P, PSNullShaderParametersBaker, PSNullColorBaker<P>, PSGenericNormalBaker<P>, PSGenericPositionBaker<P>, PSGenericTexCoordsBaker<P> > >();
}

}}
