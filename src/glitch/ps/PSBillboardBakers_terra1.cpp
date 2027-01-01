// Dungeon Hunter 2 reconstruction: github.com/AdamCelermajer/DH_sc
#include "glitch/ps/PSHalf.h"
#include "glitch/ps/PSBillboardColorBaker.h"
#include "glitch/ps/PSBillboardNormalBaker.h"
#include "glitch/ps/PSBillboardPositionBaker.h"
#include "glitch/ps/PSBillboardShaderParametersBaker.h"
#include "glitch/ps/PSBillboardTexCoordsBaker.h"
#include "glitch/ps/GNPSParticle.h"
#include "glitch/ps/IParticleContext.h"
#include "glitch/ps/SParticle.h"
#include "glitch/core/quaternion.h"
#include "glitch/core/vector2d.h"
#include "glitch/core/vector3d.h"

namespace glitch { namespace ps {

// the corners of a billboard in its texture: a particle of the new system brings its own
template<typename T> struct SDefaultTexCoords { static const int Max = 1; };
template<> struct SDefaultTexCoords<GNPSParticle> { static const int Max = 0; };

template<typename T> video::SColor PSBillboardColorBaker<T>::Color(255, 255, 255, 255);
template<typename T> core::vector2df PSBillboardTexCoordsBaker<T>::TexCoords[4] = {
    core::vector2df(0.0f, 0.0f),
    core::vector2df(0.0f, static_cast<float>(SDefaultTexCoords<T>::Max)),
    core::vector2df(static_cast<float>(SDefaultTexCoords<T>::Max), static_cast<float>(SDefaultTexCoords<T>::Max)),
    core::vector2df(static_cast<float>(SDefaultTexCoords<T>::Max), 0.0f),
};
template<typename T> core::vector3df PSBillboardNormalBaker<T>::Normal(0.0f, 1.0f, 0.0f);
template<typename T> core::vector3df PSBillboardPositionBaker<T>::Position[9];
template<typename T> core::vector3df PSBillboardPositionBaker<T>::Pivot(0.0f, 0.0f, 0.0f);

template video::SColor PSBillboardColorBaker<SParticle>::Color;
template video::SColor PSBillboardColorBaker<GNPSParticle>::Color;
template core::vector2df PSBillboardTexCoordsBaker<GNPSParticle>::TexCoords[4];
template core::vector2df PSBillboardTexCoordsBaker<SParticle>::TexCoords[4];
template core::vector3df PSBillboardNormalBaker<SParticle>::Normal;
template core::vector3df PSBillboardNormalBaker<GNPSParticle>::Normal;
template core::vector3df PSBillboardPositionBaker<SParticle>::Position[9];
template core::vector3df PSBillboardPositionBaker<GNPSParticle>::Position[9];
template core::vector3df PSBillboardPositionBaker<SParticle>::Pivot;
template core::vector3df PSBillboardPositionBaker<GNPSParticle>::Pivot;

video::SColor PSBillboardShaderParametersBaker::DiffuseColor(255, 255, 255, 255);

template<>
void PSBillboardPositionBaker<GNPSParticle>::getPerParticlePosition(
    const IParticleContext<GNPSParticle> *context,
    __gnu_cxx::__normal_iterator<const GNPSParticle *, std::vector<GNPSParticle, core::SAllocator<GNPSParticle> > > particle)
{
    core::quaternion rotation(0.0f, 0.0f, 0.0f, 1.0f);
    core::vector3df right = Position[2];
    core::vector3df up = Position[3];

    if (context->m_unk_20) {
        up = particle->m_velocity;
        up = up.normalize() * 0.5f;
        right = -Position[1].crossProduct(up).normalize() * 0.5f;
    }

    if (particle->m_angle != 0.0f) {
        core::vector3df axis = up.crossProduct(right).normalize();
        core::vector3df spin = particle->m_spinAxis.X > 0.0f ? -axis : axis;
        rotation.fromAngleAxis(particle->m_angle, spin);

        Pivot = (right * particle->m_pivot.X + up * particle->m_pivot.Y) * 2.0f;

        right = rotation * right;
        up = rotation * up;
        Pivot = rotation * Pivot;
    }

    Position[4] = up - right;
    Position[5] = -right - up;
    Position[6] = right - up;
    Position[7] = up + right;
}

template<>
void PSBillboardPositionBaker<SParticle>::getPerParticlePosition(
    const IParticleContext<SParticle> *context,
    __gnu_cxx::__normal_iterator<const SParticle *, std::vector<SParticle, core::SAllocator<SParticle> > > particle)
{
    core::quaternion rotation(0.0f, 0.0f, 0.0f, 1.0f);
    core::vector3df right = Position[2];
    core::vector3df up = Position[3];

    if (context->m_unk_20) {
        up = particle->m_velocity;
        up = up.normalize() * 0.5f;
        
        right = -(Position[1].crossProduct(up)).normalize() * 0.5f;
    }

    if (particle->m_angle != 0.0f) {
        core::vector3df axis = up.crossProduct(right).normalize();
        core::vector3df spin = particle->m_spinAxis.X > 0.0f ? -axis : axis;
        rotation.fromAngleAxis(particle->m_angle, spin);

        right = rotation * right;
        up = rotation * up;
    }

    Position[4] = up - right;
    Position[5] = -right - up;
    Position[6] = right - up;
    Position[7] = up + right;
}

template<>
void PSBillboardTexCoordsBaker<GNPSParticle>::getPerParticleTexCoords(
    const IParticleContext<GNPSParticle> *,
    __gnu_cxx::__normal_iterator<const GNPSParticle *, std::vector<GNPSParticle, core::SAllocator<GNPSParticle> > > particle)
{
    const float minX = particle->m_uvMin.X;
    TexCoords[0].X = minX;
    const float minY = particle->m_uvMin.Y;
    TexCoords[0].Y = minY;
    const float maxY = particle->m_uvMax.Y;
    TexCoords[1].X = minX;
    TexCoords[1].Y = maxY;
    const float maxX = particle->m_uvMax.X;
    TexCoords[2].X = maxX;
    TexCoords[2].Y = maxY;
    TexCoords[3].X = maxX;
    TexCoords[3].Y = minY;
}

template<>
void PSBillboardTexCoordsBaker<SParticle>::getPerParticleTexCoords(
    const IParticleContext<SParticle> *,
    __gnu_cxx::__normal_iterator<const SParticle *, std::vector<SParticle, core::SAllocator<SParticle> > >)
{
}

}}
