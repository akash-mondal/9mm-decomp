// glitch/video/CTextureManager_remove.cpp
#include "glitch/video/CTextureManager.h"
#include "glitch/video/ITexture.h"
#include <algorithm>

template<typename T, typename U> inline bool isDifferentRef(const T &a, const U &b) { return a != b; }

namespace glitch {
namespace video {

bool CTextureManager::removeTexture(ITexture *texture)
{
    bool removed = false;
    if (texture) {
        std::vector<ITexture *>::iterator it = std::find(m_unk_68.begin(), m_unk_68.end(), texture);
        if (isDifferentRef(it, m_unk_68.end()))
            m_unk_68.erase(it);

        const unsigned int flags = texture->m_unk_24;
        if (remove(getId(texture->m_unk_8.c_str()), false)) {
            clearPlaceHolder(static_cast<E_TEXTURE_TYPE>(flags & 3), texture);
            removed = true;
        }
    }
    return removed;
}

}
}
