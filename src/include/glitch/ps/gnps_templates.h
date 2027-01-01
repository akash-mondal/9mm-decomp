#include "compare.h"
#pragma once
// The bodies of the models that only the newer particle systems use. The other models are in particle_templates.h.
#include "glitch/ps/GNPSColorModel.h"
#include "glitch/ps/GNPSGenerationModel.h"
#include "glitch/ps/GNPSLifeModel.h"
#include "glitch/ps/GNPSMotionModel.h"
#include "glitch/ps/GNPSParticle.h"
#include "glitch/ps/GNPSSizeModel.h"
#include "glitch/ps/GNPSSpinModel.h"
#include "glitch/ps/particle_templates.h"

namespace glitch { namespace ps {


inline float toRadians(float degrees)
{
    return degrees / DEGREES_HALF_TURN * core::PI;
}

// from -1 to 1
inline float randomSigned(PSRandom *random)
{
    return 2.0f * randomFloat(random) - 1.0f;
}

// ---- how many particles are born

template<typename T0> GNPSGenerationModel<T0>::GNPSGenerationModel()
    : m_unk_4(1.0f), m_unk_8(0.0f), m_unk_C(0), m_unk_10(1), m_unk_14(0.0f), m_unk_18(0.0f)
{
    this->registerPParameter(m_unk_4, "BirthRate");
    this->registerPParameter(m_unk_8, "BirthRateVariation");
    this->registerPParameter(m_unk_C, "MaxParticlesVariation");
    this->registerPParameter(m_unk_10, "MaxParticles");
}

template<typename T0> GNPSGenerationModel<T0>::~GNPSGenerationModel()
{
}

template<typename T0> void GNPSGenerationModel<T0>::initGenerationModel()
{
    m_unk_18 = 0.0f;
    this->m_unk_24.clear();
    PSRandom *random = this->getPRand();
    m_unk_10 += (int)(randomSigned(random) * m_unk_C);
    this->m_unk_24.reserve(m_unk_10);
}

template<typename T0> typename IParticleContext<T0>::ParticleItt GNPSGenerationModel<T0>::generateParticles()
{
    PSRandom *random = this->getPRand();
    const int oldSize = this->m_unk_24.size();
    m_unk_14 = this->m_unk_48 - this->m_unk_4C;
    const float born = m_unk_14 * m_unk_4 + m_unk_18;
    int count = (int)born;
    const float variation = randomSigned(random) * m_unk_14 * m_unk_8;
    count += (int)variation;
    m_unk_18 = born + variation - count;
    if (count > 0) {
        int size = oldSize + count;
        if (size > m_unk_10 && m_unk_10 != 0)
            size = m_unk_10;
        this->m_unk_24.resize(size);
        return this->m_unk_24.begin() + oldSize;
    }
    return this->m_unk_24.end();
}

// ---- life

template<typename T0> GNPSLifeModel<T0>::GNPSLifeModel()
    : m_unk_4(0.0f), m_unk_8(0.0f)
{
    this->registerPParameter(m_unk_4, "Life");
    this->registerPParameter(m_unk_8, "LifeVariation");
}

template<typename T0> GNPSLifeModel<T0>::~GNPSLifeModel()
{
}

template<typename T0> void GNPSLifeModel<T0>::initPLifeModel()
{
}

template<typename T0> void GNPSLifeModel<T0>::initPLife(typename IParticleContext<T0>::ParticleItt it, typename IParticleContext<T0>::ParticleItt end)
{
    PSRandom *random = this->getPRand();
    for (; it != end; ++it) {
        const float variation = randomFloat(random) * m_unk_8 + m_unk_8 * -0.5f;
        it->m_age = 0.0f;
        it->m_life = variation + m_unk_4;
    }
}

template<typename T0> void GNPSLifeModel<T0>::applyPLife(typename IParticleContext<T0>::ParticleItt it, typename IParticleContext<T0>::ParticleItt end)
{
    this->m_unk_24.erase(std::remove_if(it, end, AgeNKillCheck<T0>(this->m_unk_50)), end);
}

// ---- size

template<typename T0> GNPSSizeModel<T0>::GNPSSizeModel()
    : m_unk_4(1.0f), m_unk_8(0.0f), m_unk_C(0), m_scaleTrack(0)
{
    this->registerPParameter(m_unk_4, "TargetSize");
    this->registerPParameter(m_unk_8, "SizeVariation");
    this->registerPParameter(m_scale, "SizeScale");
    this->registerPParameter(m_unk_C, "SizeScaleOverLife");
}

template<typename T0> GNPSSizeModel<T0>::~GNPSSizeModel()
{
}

template<typename T0> void GNPSSizeModel<T0>::initPSizeModel()
{
}

template<typename T0> void GNPSSizeModel<T0>::initPSize(typename IParticleContext<T0>::ParticleItt it, typename IParticleContext<T0>::ParticleItt end)
{
    PSRandom *random = this->getPRand();
    for (; it != end; ++it) {
        const float variation = randomFloat(random) * m_unk_8;
        it->m_targetSize = 2.0f * variation - m_unk_8 + m_unk_4;
        it->m_size = it->m_targetSize * m_scale;
    }
}

template<typename T0> void GNPSSizeModel<T0>::applyPSize(typename IParticleContext<T0>::ParticleItt it, typename IParticleContext<T0>::ParticleItt end)
{
    collada::SAnimationCache cache;
    for (; it != end; ++it) {
        if (m_unk_C > 0 && m_scaleTrack) {
            const float part = it->m_age / it->m_life;
            float value = 0.0f;
            int key = (int)(1000.0f * part / 33.333332);
            const collada::SAnimationAccessor accessor(m_scaleTrack, this->m_animationData, &cache);
            accessor.getValue((int)(accessor.getLength(0) * part), &value, key, true);
            it->m_size = it->m_targetSize * value;
        } else {
            it->m_size = it->m_targetSize * m_scale;
        }
    }
}

// ---- colour and texture animation

template<typename T0> GNPSColorModel<T0>::GNPSColorModel()
    : m_unk_4(0), m_unk_8(0), m_unk_C(PANIM_KEY_MAPPING_LIFE), m_unk_10(0.0f), m_unk_14(0.0f), m_unk_18(0.0f), m_unk_1C(0.0f), m_unk_20(1.0f),
      m_unk_34(0), m_unk_38(1), m_unk_3C(1), m_unk_40(0), m_unk_44(0), m_unk_48(0), m_unk_4C(0)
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
    this->registerPParameter(m_unk_28, "TintStrength");
    this->registerPParameter(m_color, "TintColor");
    this->registerPParameter(m_unk_30, "Visibility");
    this->registerPParameter(m_unk_34, "RandomColor");
    this->registerPParameter(m_unk_38, "TextureSubDiviseH");
    this->registerPParameter(m_unk_3C, "TextureSubDiviseV");
    this->registerPParameter(m_unk_40, "TextureSubDiviseRandomPick");
    this->registerPParameter(m_unk_48, "FlipU");
    this->registerPParameter(m_unk_4C, "FlipV");
}

template<typename T0> GNPSColorModel<T0>::~GNPSColorModel()
{
}

template<typename T0> void GNPSColorModel<T0>::initPColorModel()
{
}

template<typename T0> bool GNPSColorModel<T0>::hasColorAnimationTrack()
{
    return m_unk_8 != 0;
}

template<typename T0> void GNPSColorModel<T0>::initPColor(typename IParticleContext<T0>::ParticleItt begin, typename IParticleContext<T0>::ParticleItt end)
{
    for (typename IParticleContext<T0>::ParticleItt it = begin; isDifferentRef(it, end); ++it) {
        if (m_unk_38 > 1 || m_unk_3C > 1) {
            // one cell of the texture
            int cell;
            if (m_unk_40 > 0) {
                cell = (int)(randomFloat(this->getPRand()) * (m_unk_38 * m_unk_3C));
            } else {
                cell = m_unk_44 % (m_unk_38 * m_unk_3C);
                ++m_unk_44;
            }
            const int column = cell % m_unk_38;
            const int row = cell / m_unk_38;
            it->m_uvMin = core::vector2df(1.0f / m_unk_38 * column, 1.0f / m_unk_3C * row);
            it->m_uvMax = core::vector2df(1.0f / m_unk_38 * (column + 1), 1.0f / m_unk_3C * (row + 1));
        }
        if (m_unk_48)
            std::swap(it->m_uvMax.X, it->m_uvMin.X);
        if (m_unk_4C)
            std::swap(it->m_uvMax.Y, it->m_uvMin.Y);

        if (m_unk_4 || m_unk_8) {
            PSRandom *random = this->getPRand();
            const float offsetSpread = m_unk_10 * m_unk_14;
            const float lengthSpread = m_unk_18 * m_unk_1C;
            const float offset = offsetSpread != 0.0f ? randomFloat(random) * offsetSpread + offsetSpread * -0.5f : 0.0f;
            const float length = lengthSpread != 0.0f ? randomFloat(random) * lengthSpread + lengthSpread * -0.5f : 0.0f;
            it->m_animOffset = offset + m_unk_10;
            it->m_animLength = length + m_unk_18;
        }
    }

    if (m_unk_34) {
        PSRandom *random = this->getPRand();
        for (typename IParticleContext<T0>::ParticleItt it = begin; end != it; ++it) {
            const float red = randomFloat(random);
            const float green = randomFloat(random);
            const float blue = randomFloat(random);
            it->m_color.set(255, (int)(red * 255.0f), (int)(green * 255.0f), (int)(blue * 255.0f));
        }
    }
}

template<typename T0> void GNPSColorModel<T0>::applyPColor(typename IParticleContext<T0>::ParticleItt it, typename IParticleContext<T0>::ParticleItt end)
{
    if (!m_unk_8 && !m_unk_4)
        return;

    int transformKey = 0;
    collada::SAnimationCache cache;
    for (; it != end; ++it) {
        const float part = m_unk_C == PANIM_KEY_MAPPING_LIFE ? it->m_age / it->m_life + it->m_animOffset : it->m_animOffset + it->m_age;

        if (m_unk_4) {
            const collada::SAnimationAccessor accessor(m_unk_4, this->m_animationData, &cache);
            const int length = accessor.getLength(0);
            STextureTransform transform;
            accessor.getValue((int)(length * part), &transform, transformKey, false);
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
            int colorKey = (int)(1000.0f * part / 33.333332);
            const collada::SAnimationAccessor accessor(m_unk_8, this->m_animationData, &cache);
            accessor.getValue((int)(accessor.getLength(0) * part), &it->m_color, colorKey, true);
        }
    }
}

// ---- motion

template<typename T0> GNPSMotionModel<T0>::GNPSMotionModel()
    : m_unk_24(0), m_unk_28(0), m_speedScale(0.0f), m_unk_34(0.0f), m_unk_38(0.0f)
{
    this->registerPParameter(m_unk_4, "Direction");
    this->registerPParameter(m_unk_10, "DirectionVariation");
    this->registerPParameter(m_speedScale, "SpeedScale");
    this->registerPParameter(m_unk_1C, "MotionRandom");
    this->registerPParameter(m_unk_20, "MotionRandomVariation");
    this->registerPParameter(m_motionRandomScale, "MotionRandomScale");
    this->registerPParameter(m_unk_24, "SpeedScaleOverLife");
    this->registerPParameter(m_unk_28, "MotionRandomScaleOverLife");
    this->registerPParameter(m_unk_34, "Speed");
    this->registerPParameter(m_unk_38, "SpeedVariation");
}

template<typename T0> GNPSMotionModel<T0>::~GNPSMotionModel()
{
}

template<typename T0> void GNPSMotionModel<T0>::initPMotionModel()
{
}

template<typename T0> void GNPSMotionModel<T0>::initPMotion(typename IParticleContext<T0>::ParticleItt it, typename IParticleContext<T0>::ParticleItt end)
{
    PSRandom *random = this->getPRand();
    const core::matrix4 world = this->getWorldMatrixPtr() ? core::matrix4(*this->getWorldMatrixPtr()) : core::matrix4();
    const float speedSpread = 2.0f * m_unk_38;
    const float randomSpread = 2.0f * m_unk_20;
    const float motionRandom = randomFloat(random) * randomSpread + randomSpread * -0.5f;
    core::vector3df direction(0.0f, 0.0f, 1.0f);
    for (; it != end; ++it) {
        const float speed = speedSpread != 0.0f ? randomFloat(random) * speedSpread + speedSpread * -0.5f : 0.0f;
        if (isNull(m_unk_4) && isNull(m_unk_10)) {
            it->m_velocity = (random->RandVec() - vHalf).normalize();
            it->m_velocity *= speed + m_unk_34;
        } else {
            const float x = randomSigned(random) * m_unk_10.X;
            const float y = randomSigned(random) * m_unk_10.Y;
            const float z = randomSigned(random) * m_unk_10.Z;
            direction.X = m_unk_4.X + x;
            direction.Y = m_unk_4.Y + y;
            direction.Z = m_unk_4.Z + z;
            world.rotateVect(direction);
            it->m_direction = direction.normalize();
            it->m_velocity = direction.normalize() * (speed + m_unk_34);
            it->m_motionRandom = motionRandom + m_unk_1C;
        }
    }
}

template<typename T0> void GNPSMotionModel<T0>::applyPMotion(typename IParticleContext<T0>::ParticleItt it, typename IParticleContext<T0>::ParticleItt end)
{
    collada::SAnimationCache cache;
    for (; it != end; ++it) {
        PSRandom *random = this->getPRand();
        if (m_unk_24 > 0 && m_speedScaleTrack) {
            const float part = it->m_age / it->m_life;
            float value = 0.0f;
            int key = (int)(1000.0f * part / 33.333332);
            const collada::SAnimationAccessor accessor(m_speedScaleTrack, this->m_animationData, &cache);
            accessor.getValue((int)(accessor.getLength(0) * part), &value, key, true);
            it->m_position += it->m_velocity * this->m_unk_50 * value;
        } else {
            it->m_position += it->m_velocity * this->m_unk_50 * m_speedScale;
        }

        if (m_unk_28 > 0 && m_motionRandomScaleTrack) {
            const float part = it->m_age / it->m_life;
            float value = 0.0f;
            int key = (int)(1000.0f * part / 33.333332);
            const collada::SAnimationAccessor accessor(m_motionRandomScaleTrack, this->m_animationData, &cache);
            accessor.getValue((int)(accessor.getLength(0) * part), &value, key, true);
            it->m_position += it->m_motionRandom * (random->RandVec() - vHalf) * value * this->m_unk_50;
        } else {
            it->m_position += it->m_motionRandom * (random->RandVec() - vHalf) * m_motionRandomScale * this->m_unk_50;
        }
    }
}

// ---- spin

template<typename T0> GNPSSpinModel<T0>::GNPSSpinModel()
    : m_unk_84(0), m_scale(0.0f)
{
    m_unk_30 = 0;
    this->registerPParameter(m_unk_4, "SpinTime");
    this->registerPParameter(m_unk_8, "SpinVariation");
    this->registerPParameter(m_unk_C, "SpinPhase");
    this->registerPParameter(m_unk_10, "SpinPhaseVariation");
    this->registerPParameter(m_unk_14, "SpinAxis");
    this->registerPParameter(m_unk_20, "SpinAxisVariation");
    this->registerPParameter(m_unk_8C, "SpinAxisType");
    this->registerPParameter(m_unk_2C, "StartAngleType");
    this->registerPParameter(m_unk_30, "SpinKeepAlignedToMotion");
    this->registerPParameter(m_unk_34, "ViewRotMatrix");
    this->registerPParameter(m_unk_78, "SpinPivotPoint");
    this->registerPParameter(m_scale, "SpinScale");
    this->registerPParameter(m_unk_84, "SpinScaleOverLife");
}

template<typename T0> GNPSSpinModel<T0>::~GNPSSpinModel()
{
}

template<typename T0> void GNPSSpinModel<T0>::initPSpinModel()
{
}

// negative for a motion to the right
inline float signedAngle(const core::vector3df &motion, float angle)
{
    return motion.X > 0.0f ? angle : -angle;
}

template<typename T0> void GNPSSpinModel<T0>::initPSpin(typename IParticleContext<T0>::ParticleItt it, typename IParticleContext<T0>::ParticleItt end)
{
    const core::vector3df up(0.0f, 1.0f, 0.0f); // the upright direction of the screen
    PSRandom *random = this->getPRand();
    const float timeSpread = 2.0f * m_unk_8;
    const float phaseSpread = 2.0f * m_unk_10;
    const core::vector3df axisSpread = m_unk_20 * 2.0f;
    m_unk_34.setDefinitelyIdentityMatrix(false);
    core::matrix4 view(m_unk_34);
    view.setTranslation(core::vector3df(0.0f, 0.0f, 0.0f));
    for (; it != end; ++it) {
        it->m_targetSpinTime = (timeSpread != 0.0f ? randomFloat(random) * timeSpread + timeSpread * -0.5f : 0.0f) + m_unk_4;
        it->m_spinTime = it->m_targetSpinTime * m_scale;
        it->m_pivot = m_unk_78 * (it->m_size / it->m_targetSize);

        const float phase = phaseSpread != 0.0f ? randomFloat(random) * phaseSpread + phaseSpread * -0.5f : 0.0f;
        if (m_unk_2C == PSPIN_DIRECTION) {
            core::vector3df motion;
            view.transformVect(motion, it->m_velocity);
            motion.Z = 0.0f;
            const float motionAngle = acosf(motion.normalize().dotProduct(up));
            const float turn = signedAngle(motion, motionAngle);
            const float start = phase + m_unk_C;
            it->m_angle = toRadians(start) + turn;
            it->m_startAngle = toRadians(phase + m_unk_C);
        } else {
            if (m_unk_2C == PSPIN_RANDOM)
                it->m_angle = 2.0f * randomFloat(random) * core::PI;
            else if (m_unk_2C == PSPIN_AXIS)
                it->m_angle = toRadians(phase + m_unk_C);
            if (m_unk_30 > 0) {
                core::vector3df motion;
                view.transformVect(motion, it->m_velocity);
                motion.Z = 0.0f;
                const float motionAngle = acosf(motion.normalize().dotProduct(up));
                const float turn = signedAngle(motion, motionAngle);
                it->m_startAngle = it->m_angle - turn;
            }
        }

        if (m_unk_8C == PSPIN_RANDOM) {
            it->m_spinAxis = (random->RandVec() - vHalf).normalize();
        } else if (m_unk_8C == PSPIN_DIRECTION) {
            core::vector3df axis = it->m_velocity;
            it->m_spinAxis = axis.normalize();
        } else {
            core::vector3df axis = m_unk_14;
            const float x = randomFloat(random);
            const float y = randomFloat(random);
            const float z = randomFloat(random);
            axis.X += x * axisSpread.X + axisSpread.X * -0.5f;
            axis.Y += y * axisSpread.Y + axisSpread.Y * -0.5f;
            axis.Z += z * axisSpread.Z + axisSpread.Z * -0.5f;
            it->m_spinAxis = axis.normalize();
        }
    }
}

template<typename T0> void GNPSSpinModel<T0>::applyPSpin(typename IParticleContext<T0>::ParticleItt it, typename IParticleContext<T0>::ParticleItt end)
{
    collada::SAnimationCache cache;
    m_unk_34.setDefinitelyIdentityMatrix(false);
    core::matrix4 view(m_unk_34);
    view.setTranslation(core::vector3df(0.0f, 0.0f, 0.0f));
    for (; it != end; ++it) {
        it->m_pivot = m_unk_78 * (it->m_size / it->m_targetSize);
        if (m_unk_30 > 0) {
            core::vector3df motion = it->m_velocity;
            view.rotateVect(motion);
            motion.Z = 0.0f;
            const float motionAngle = acosf(motion.normalize().dotProduct(core::vector3df(0.0f, 1.0f, 0.0f)));
            it->m_angle = (motion.X > 0.0f ? -motionAngle : motionAngle) + it->m_startAngle;
        } else {
            if (m_unk_84 > 0 && m_scaleTrack) {
                const float part = it->m_age / it->m_life;
                float value = 0.0f;
                int key = (int)(1000.0f * part / 33.333332);
                const collada::SAnimationAccessor accessor(m_scaleTrack, this->m_animationData, &cache);
                accessor.getValue((int)(accessor.getLength(0) * part), &value, key, true);
                it->m_spinTime = it->m_targetSpinTime * value;
            } else {
                it->m_spinTime = it->m_targetSpinTime * m_scale;
            }
            it->m_angle += it->m_spinTime != 0.0f ? toRadians(it->m_spinTime) * this->m_unk_50 : 0.0f;
        }
    }
}

// ---- a particle system is put together from its models

inline IParticleSystem<GNPSParticle> *PSManager::createGNPSSystem(bool isBillboard)
{
    typedef GNPSParticle P;
    if (isBillboard)
        return createParticleSystem<P, GNPSGenerationModel<P>, GNPSSizeModel<P>, GNPSColorModel<P>, PEmitterModel<P>, GNPSMotionModel<P>, PForcesModel<P>, GNPSSpinModel<P>, GNPSLifeModel<P>,
            PRenderDataBillboardModel<P, PSNullShaderParametersBaker, PSBillboardColorBaker<P>, PSBillboardNormalBaker<P>, PSBillboardPositionBaker<P>, PSBillboardTexCoordsBaker<P> > >();
    return createParticleSystem<P, GNPSGenerationModel<P>, GNPSSizeModel<P>, GNPSColorModel<P>, PEmitterModel<P>, GNPSMotionModel<P>, PForcesModel<P>, GNPSSpinModel<P>, GNPSLifeModel<P>,
        PRenderDataBillboardModel<P, PSNullShaderParametersBaker, PSNullColorBaker<P>, PSGenericNormalBaker<P>, PSGenericPositionBaker<P>, PSGenericTexCoordsBaker<P> > >();
}

}}
