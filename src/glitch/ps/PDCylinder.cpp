#include "glitch/ps/PDCylinder.h"
#include "functions.h"
#include "globals.h"

int glitch::ps::PDCylinder::getType() const
{
    return 2;
}

float glitch::ps::PDCylinder::size() const
{
    return m_unk_4C;
}
