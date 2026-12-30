#include "glitch/collada/CColladaDatabase.h"
#include "functions.h"
#include "globals.h"
#include "glitch/collada/SAnimation.h"
#include "glitch/video/CMaterial.h"
#include "glitch/video/CMaterialRenderer.h"

int glitch::collada::CColladaDatabase::getEmitter(int value) const
{
    return value * 0x90 + *reinterpret_cast<int *>(static_cast<int *>(m_resFile->m_file.m_unk_0)[8] + 0x78);
}

int glitch::collada::CColladaDatabase::getController(int value) const
{
    return value * 0xc + *reinterpret_cast<int *>(static_cast<int *>(m_resFile->m_file.m_unk_0)[8] + 0x70);
}

int glitch::collada::CColladaDatabase::getGeometry(int value) const
{
    return value * 0x10 + *reinterpret_cast<int *>(static_cast<int *>(m_resFile->m_file.m_unk_0)[8] + 0x68);
}

const glitch::collada::SAnimation *glitch::collada::CColladaDatabase::getAnimation(int value) const
{
    return reinterpret_cast<glitch::collada::SAnimation *>(value * 0x20 + *reinterpret_cast<int *>(static_cast<int *>(m_resFile->m_file.m_unk_0)[8] + 0x28));
}

void glitch::collada::CColladaDatabase::getExternalLightSceneNode(const boost::intrusive_ptr<const glitch::video::CMaterialRenderer> &intrusive_ptr2, unsigned short value, unsigned int value2, const char *text) const
{
    m_colladaFactory->getExternalLightSceneNode(*this, intrusive_ptr2, value, value2, text);
}

void glitch::collada::CColladaDatabase::getExternalLightSceneNode(const boost::intrusive_ptr<const glitch::video::CMaterial> &intrusive_ptr2, unsigned short value, unsigned int value2, const char *text) const
{
    m_colladaFactory->getExternalLightSceneNode(*this, intrusive_ptr2, value, value2, text);
}
