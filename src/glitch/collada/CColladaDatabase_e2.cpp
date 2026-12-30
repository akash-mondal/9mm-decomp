#include "glitch/collada/CColladaDatabase.h"
#include "functions.h"
#include "globals.h"

const char *glitch::collada::CColladaDatabase::getVersion() const
{
    return *static_cast<char ***>(m_resFile->m_file.m_unk_0)[8];
}
