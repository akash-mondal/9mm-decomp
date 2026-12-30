#include "glitch/io/CZipReader.h"
#include "glitch/io/IReadFile.h"
#include "functions.h"
#include "globals.h"

glitch::io::CZipReader::~CZipReader()
{
    glitch::io::IReadFile **readFile;
    glitch::io::IReadFile **readFile2 = &*m_unk_1C.end();
    for (readFile = &*m_unk_1C.begin(); readFile != readFile2; readFile = &readFile[1]) {
        (*readFile)->drop();
    }
    if (m_readFile) {
        m_readFile->drop();
    }
}
