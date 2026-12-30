#include "glitch/ps/PSConstants.h"
#include "glitch/video/CPrimitiveStream.h"
#include <algorithm>





// place unknown
namespace glitch {
namespace video {
unsigned long CPrimitiveStream::getPrimitiveCount() const
{
    E_PRIMITIVE_TYPE type = static_cast<E_PRIMITIVE_TYPE>(m_unk_16);
        switch (type) {
    case EPT_POINTS:
        return m_unk_8;
    case EPT_LINE_STRIP:
        return std::max(static_cast<int>(m_unk_8) - 1, 0);
    case EPT_LINE_LOOP:
        return m_unk_8;
    case EPT_LINES:
        return m_unk_8 / 2;
    case EPT_TRIANGLE_STRIP:
        return std::max(static_cast<int>(m_unk_8) - 2, 0);
    case EPT_TRIANGLE_FAN:
        return std::max(static_cast<int>(m_unk_8) - 2, 0);
    case EPT_TRIANGLES:
        return m_unk_8 / 3;
    case EPT_QUAD_STRIP:
        return std::max((static_cast<int>(m_unk_8) - 2) / 2, 0);
    case EPT_QUADS:
        return m_unk_8 / 4;
    }
    return 0;
}
}
}
