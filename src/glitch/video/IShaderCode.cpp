#include "glitch/ps/PSConstants.h"
#include "glitch/video/IShaderCode.h"
#include "functions.h"
#include "globals.h"



glitch::video::IShaderCode::~IShaderCode()
{
}

// place unknown
glitch::video::IShaderCode::IShaderCode(const char *name)
    : glitch::IReferenceCounted(0), m_unk_8(name)
{
}
