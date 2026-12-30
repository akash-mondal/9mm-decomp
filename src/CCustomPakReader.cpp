#include "game/CCustomPakReader.h"
#include "functions.h"
#include "globals.h"

CCustomPakReader::~CCustomPakReader()
{
    if (m_readFile) {
        m_readFile->drop();
    }
    if (m_unk_1C) {
        delete[] m_unk_1C;
    }
}
