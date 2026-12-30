#include "glitch/video/IShaderManager.h"
#include "glitch/video/IShader.h"
#include "functions.h"
#include "globals.h"

glitch::video::IShaderManager::~IShaderManager()
{
}

bool glitch::video::IShaderManager::addShader(const boost::intrusive_ptr<glitch::video::IShader> &intrusive_ptr2)
{
    m_unk_4.insert(*reinterpret_cast<char **>(*reinterpret_cast<const int *>(&intrusive_ptr2) + 0xc), intrusive_ptr2, 0);
    return 1;
}
