#include "glitch/video/CMaterial.h"
#include "functions.h"
#include "globals.h"

bool glitch::video::CMaterial::operator==(const glitch::video::CMaterial &material) const
{
    bool ok = material.getTechnique();
    bool ok2 = getTechnique();
    return equals(ok2, material, ok);
}
