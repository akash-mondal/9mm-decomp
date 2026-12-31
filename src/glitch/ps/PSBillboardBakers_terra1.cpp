// Dungeon Hunter 2 reconstruction: github.com/AdamCelermajer/DH_sc
#include "glitch/ps/PSBillboardPositionBaker.h"
#include "glitch/ps/PSBillboardTexCoordsBaker.h"
#include "glitch/ps/GNPSParticle.h"
#include "glitch/ps/IParticleContext.h"
#include "glitch/ps/SParticle.h"
#include "glitch/core/quaternion.h"
#include "glitch/core/vector2d.h"
#include "glitch/core/vector3d.h"

namespace glitch { namespace ps {

template<> core::vector2df PSBillboardTexCoordsBaker<GNPSParticle>::TexCoords[4] = {};
template<> core::vector2df PSBillboardTexCoordsBaker<SParticle>::TexCoords[4] = {};
template<> core::vector3df PSBillboardPositionBaker<GNPSParticle>::Position[9] = {};
template<> core::vector3df PSBillboardPositionBaker<GNPSParticle>::Pivot = core::vector3df();
template<> core::vector3df PSBillboardPositionBaker<SParticle>::Position[9] = {};
template<> core::vector3df PSBillboardPositionBaker<SParticle>::Pivot = core::vector3df();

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
        up.normalize();
        up *= 0.5f;
        right = (-up).crossProduct(Position[1]);
        right.normalize();
        right *= -0.5f;
    }

    if (particle->m_angle != 0.0f) {
        core::vector3df axis = up.crossProduct(right);
        axis.normalize();
        if (particle->m_spinAxis.X > 0.0f)
            axis = -axis;
        rotation.fromAngleAxis(particle->m_angle, axis);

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
        up.normalize();
        up *= 0.5f;
        right = (-up).crossProduct(Position[1]);
        right.normalize();
        right *= -0.5f;
    }

    if (particle->m_angle != 0.0f) {
        core::vector3df axis = up.crossProduct(right);
        axis.normalize();
        if (particle->m_spinAxis.X > 0.0f)
            axis = -axis;
        rotation.fromAngleAxis(particle->m_angle, axis);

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
