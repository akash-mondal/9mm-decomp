#include "glitch/io/CColorAttribute.h"
#include "functions.h"
#include "globals.h"

void glitch::io::CColorAttribute::setFloat(float value)
{
    setInt(static_cast<int>(value));
}
