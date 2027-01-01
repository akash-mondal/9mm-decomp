#include "glitch/ps/PSHalf.h"
#include "glitch/ps/GNPSParticle.h"
#include "glitch/ps/PSGenericPositionBaker.h"
#include "glitch/ps/SParticle.h"

namespace glitch { namespace core {

template<typename T> inline CMatrix4<T>::CMatrix4(typename CMatrix4<T>::eConstructor constructor) : definitelyIdentityMatrix(false)
{
    switch (constructor) {
    case EM4CONST_NOTHING:
    case EM4CONST_COPY:
        break;
    default:
        makeIdentity();
        break;
    }
}

}}

namespace glitch { namespace ps {

template<typename T> core::vector3df PSGenericPositionBaker<T>::Position(0.0f, 0.0f, 0.0f);
template<typename T> core::matrix4 PSGenericPositionBaker<T>::SpinMat(core::matrix4::EM4CONST_IDENTITY);
template<typename T> core::matrix4 PSGenericPositionBaker<T>::RotMat(core::matrix4::EM4CONST_IDENTITY);

template core::vector3df PSGenericPositionBaker<SParticle>::Position;
template core::vector3df PSGenericPositionBaker<GNPSParticle>::Position;
template core::matrix4 PSGenericPositionBaker<SParticle>::SpinMat;
template core::matrix4 PSGenericPositionBaker<GNPSParticle>::SpinMat;
template core::matrix4 PSGenericPositionBaker<SParticle>::RotMat;
template core::matrix4 PSGenericPositionBaker<GNPSParticle>::RotMat;

}}
