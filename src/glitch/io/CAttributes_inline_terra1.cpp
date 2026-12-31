// Dungeon Hunter 2 reconstruction: github.com/AdamCelermajer/DH_sc
#include "glitch/core/CMatrix4.h"
#include "glitch/io/CLightAttribute.h"
#include "glitch/io/CVector2DAttribute.h"
#include "glitch/io/CVector2DIAttribute.h"
#include "glitch/io/CVector3DIAttribute.h"
#include "glitch/io/CVector4DIAttribute.h"
#include <cstring>

namespace glitch { namespace io {

void CLightAttribute::getString(char *out)
{
    if (m_light)
        std::strcpy(out, "light");
    else
        out[0] = '\0';
}

core::stringc CLightAttribute::getString()
{
    return core::stringc("light");
}

core::matrix4 CVector2DAttribute::getMatrix()
{
    core::matrix4 m;
    return m;
}

core::matrix4 CVector2DIAttribute::getMatrix()
{
    core::matrix4 m;
    return m;
}

core::matrix4 CVector3DIAttribute::getMatrix()
{
    core::matrix4 m;
    return m;
}

core::matrix4 CVector4DIAttribute::getMatrix()
{
    core::matrix4 m;
    return m;
}

}} // namespace glitch::io
