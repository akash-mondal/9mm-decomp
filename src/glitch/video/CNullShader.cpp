#include "glitch/video/CNullShader.h"
#include "functions.h"
#include "globals.h"
#include "glitch/io/IAttributes.h"
#include "glitch/video/IShader.h"

void glitch::video::CNullShader::bindShader() const
{
}

void glitch::video::CNullShader::serializeAttributes(glitch::io::IAttributes *attributes) const
{
    glitch::video::IShader::serializeAttributes(attributes);
}
