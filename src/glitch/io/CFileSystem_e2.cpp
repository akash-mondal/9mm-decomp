#include "glitch/io/CFileSystem.h"
#include "glitch/io/CZipReader.h"
#include "functions.h"
#include "globals.h"

int glitch::io::CFileSystem::releaseUnusedPoolHandles()
{
    glitch::io::CZipReader **zipReader;
    glitch::io::CZipReader **zipReader2 = &*m_unk_8.end();
    int number = 0;
    for (zipReader = &*m_unk_8.begin(); zipReader != zipReader2; zipReader = &zipReader[1]) {
        glitch::io::CZipReader *zipReader3 = *zipReader;
        number += zipReader3->releaseUnusedPoolHandles();
    }
    return number;
}
