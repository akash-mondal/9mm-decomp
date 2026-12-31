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
        setTranslation(translation);
        postScale(*m_scale);
    }
}

void STransformTexCoordComponent::setConvertType(void *)
{
    if (!definitelyIdentityMatrix) {
        setTranslation(transform(*m_offset));
        postScale(*m_scale);
    }
}

}

}
