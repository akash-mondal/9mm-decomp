#include "glitch/collada/CColladaDatabase.h"
#include "functions.h"
#include "globals.h"

int glitch::collada::CColladaDatabase::getEmitter(int value) const
{
    return value * 0x90 + *reinterpret_cast<int *>(static_cast<int *>(m_resFile->m_file.m_unk_0)[8] + 0x78);
}

int glitch::collada::CColladaDatabase::getController(int value) const
{
    return value * 0xc + *reinterpret_cast<int *>(static_cast<int *>(m_resFile->m_file.m_unk_0)[8] + 0x70);
}
