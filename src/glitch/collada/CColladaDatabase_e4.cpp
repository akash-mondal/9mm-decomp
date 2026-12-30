#include "glitch/collada/CColladaDatabase.h"
#include "glitch/collada/CColladaFactory.h"
#include "glitch/collada/CResFile.h"
#include "glitch/collada/CResFileManager.h"
#include "glitch/collada/SChannel.h"
#include "glitch/io/IReadFile.h"
#include "glitch/collada/CRootSceneNode.h"
#include "glitch/collada/SMaterial.h"
#include "glitch/video/CMaterial.h"
#include "glitch/video/IVideoDriver.h"
#include "functions.h"
#include "globals.h"

int glitch::collada::CColladaDatabase::getDefaultValue(const glitch::collada::SChannel *a_channel, void **data) const
{
    unsigned int number = a_channel->m_unk_8;
    char *text = a_channel->m_unk_4;
    return getDefaultValue(text, static_cast<glitch::collada::SChannel::Type>(number), data, &a_channel->m_unk_C) & 0xff;
}

boost::intrusive_ptr<glitch::video::CMaterial> glitch::collada::CColladaDatabase::constructMaterial(glitch::video::IVideoDriver *videoDriver, int value, glitch::collada::CRootSceneNode *rootSceneNode) const
{
    return constructMaterial(videoDriver, reinterpret_cast<glitch::collada::SMaterial *>(value * 0x24 + *reinterpret_cast<int *>(static_cast<int *>(m_resFile->m_file.m_unk_0)[8] + 0x60)), rootSceneNode);
}

glitch::collada::CColladaDatabase::CColladaDatabase(glitch::io::IReadFile *readFile, glitch::collada::CColladaFactory *colladaFactory)
{
    glitch::collada::CResFile *resFile = glitch::collada::CResFileManager::Inst->load(readFile, 0, 0, 0);
    m_resFile = resFile;
    m_colladaFactory = colladaFactory;
    if (resFile) {
        resFile->m_refCounter = resFile->m_refCounter + 1;
    }
}

glitch::collada::CColladaDatabase::CColladaDatabase(const char *text, glitch::collada::CColladaFactory *colladaFactory)
{
    glitch::collada::CResFile *resFile = glitch::collada::CResFileManager::Inst->load(text, 0, 0);
    m_resFile = resFile;
    m_colladaFactory = colladaFactory;
    if (resFile) {
        resFile->m_refCounter = resFile->m_refCounter + 1;
    }
}
