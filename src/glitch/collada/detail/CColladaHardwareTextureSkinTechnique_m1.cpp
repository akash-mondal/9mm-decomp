#include "glitch/collada/detail/CColladaHardwareTextureSkinTechnique.h"
#include "glitch/collada/SSkin.h"
#include "glitch/collada/SSkinBuffer.h"
#include "glitch/collada/SSkinCache.h"
#include "glitch/core/CMatrix4.h"
#include "glitch/core/dimension2d.h"
#include "glitch/core/dual_quaternion.h"
#include "glitch/core/vector4d.h"
#include "glitch/scene/CMeshBuffer.h"
#include "glitch/video/CMaterial.h"
#include "glitch/video/CMaterialRenderer.h"
#include "glitch/video/CTextureManager.h"
#include "glitch/video/ITexture.h"
#include "glitch/video/IVideoDriver.h"
#include "glitch/video/SMapTextureWrite.h"
#include "glitch/video/detail/IMaterialParameters.h"

namespace glitch {
namespace core {
template <class T, class U>
CMatrix4<T> operator*(const CMatrix4<T> &lhs, const U &rhs);
}
}

namespace glitch {
namespace collada {
namespace detail {

void CColladaHardwareTextureSkinTechnique::prepareCache()
{
    if (!(m_skinCache->m_unk_0 & 4)) {
        return;
    }

    preparePtrCache();

    glitch::video::ITexture *tex = m_skinCache->m_unk_28.get();
    if (!tex || tex->m_unk_C.Width < static_cast<int>(m_skin->m_unk_74 * 4)) {
        if (tex) {
            m_videoDriver->m_textureManager->removeTexture(m_skinCache->m_unk_28);
        }

        bool mipmapEnabled = (m_videoDriver->m_unk_60 >> 4) & 1;
        if (mipmapEnabled) {
            m_videoDriver->setOption(0x10, false);
        }

        int width = static_cast<int>(m_skin->m_unk_74 * 4);
        if (!(m_videoDriver->m_unk_74 & 0x20)) {
            int pot = 1;
            while (pot < width) {
                pot *= 2;
            }
            width = pot;
        }

        glitch::core::dimension2di size;
        size.Width = width;
        size.Height = 1;
        m_skinCache->m_unk_28 = m_videoDriver->m_textureManager->addTexture(
            size, "TextureSkin", static_cast<glitch::video::E_PIXEL_FORMAT>(0x1c), false);

        glitch::video::ITexture *newTex = m_skinCache->m_unk_28.get();
        if (newTex->m_unk_24 & 0x7000) {
            newTex->m_unk_24 &= ~0x7000u;
            newTex->m_unk_2C |= 4;
            newTex = m_skinCache->m_unk_28.get();
        }
        if (newTex->m_unk_24 & 0x38000) {
            newTex->m_unk_24 &= ~0x38000u;
            newTex->m_unk_2C |= 8;
        }

        if (mipmapEnabled) {
            m_videoDriver->setOption(0x10, true);
        }

        m_unk_14 = 1.0f / static_cast<float>(m_skinCache->m_unk_28.get()->m_unk_C.Width);
    }

    glitch::video::SMapTextureWrite mapWrite(
        m_skinCache->m_unk_28,
        0,
        static_cast<glitch::video::E_TEXTURE_CUBE_MAP_FACE>(0),
        static_cast<glitch::video::E_BUFFER_MAP_ACCESS>(4));

    unsigned char *dst = reinterpret_cast<unsigned char *>(mapWrite.m_unk_4);
    glitch::core::CMatrix4<float> mat(glitch::core::CMatrix4<float>::E_CONSTRUCTOR_2);
    glitch::core::CMatrix4<float> transposed(glitch::core::CMatrix4<float>::E_CONSTRUCTOR_2);

    int boneCount = static_cast<int>(m_skinCache->m_unk_10.size());
    for (int i = 0; i < boneCount; ++i) {
        const glitch::collada::SMatrix *invBind =
            reinterpret_cast<const glitch::collada::SMatrix *>(m_skin->m_unk_4 + i * 0x40);
        glitch::core::CMatrix4<float> temp = (*m_skinCache->m_unk_10[i]) * (*invBind);
        glitch::core::CMatrix4<float> combined = temp * m_skin->m_matrix;
        std::memcpy(&mat, &combined, 0x41);
        mat.getTransposed(transposed);
        transposed.definitelyIdentityMatrix = false;
        std::memcpy(dst, &transposed, 0x40);
        dst += 0x40;
    }

    m_skinCache->m_unk_0 &= ~4;
}

}
}
}
