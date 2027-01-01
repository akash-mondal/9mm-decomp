// Dungeon Hunter 2 reconstruction: github.com/AdamCelermajer/DH_sc
#include "glitch/core/STransformPositionComponent.h"
#include "glitch/core/STransformTexCoordComponent.h"

namespace glitch {

namespace core {

void STransformPositionComponent::setConvertType(void *)
{
    if (!definitelyIdentityMatrix) {
        vector3df translation(*m_offset);
        transformVect(translation);
        float *elements = pointer();
        elements[12] = translation.X;
        elements[13] = translation.Y;
        elements[14] = translation.Z;
        definitelyIdentityMatrix = false;
        postScale(*m_scale);
    }
}

void STransformTexCoordComponent::setConvertType(void *)
{
    if (!definitelyIdentityMatrix) {
        const glitch::core::vector3df *shift = m_offset;
        const float y = shift->Y;
        const float x = shift->X;
        const float tx = x * M[0] + y * M[4] + M[8];
        const float ty = x * M[1] + y * M[5] + M[9];
        definitelyIdentityMatrix = false;
        M[8] = tx;
        M[9] = ty;
        definitelyIdentityMatrix = false;
        postScale(*m_scale);
    }
}

}

}
