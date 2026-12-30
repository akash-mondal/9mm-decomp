#include "game/CCustomPakReader.h"
#include "game/CMemoryStream.h"
#include "game/SCustomPakFileEntry.h"
#include "glitch/io/CReadFile.h"
#include "glitch/io/CLimitReadFile.h"
#include "glitch/io/CMemoryReadFile.h"

void DECODE_XOR32(char *, unsigned int, char *, unsigned int);

namespace glitch { namespace io {
CLimitReadFile *createLimitReadFile(const char *, IReadFile *, long);
CMemoryReadFile *createMemoryReadFile(void *, long, const char *, bool);
}}

glitch::io::IReadFile *CCustomPakReader::openFile(int index)
{
    m_readFile->seek(m_unk_20[index].m_unk_0, 0);

    const int flags = m_unk_20[index].m_unk_C;
    if ((flags & 2) != 0) {
        short fileNameLength;
        m_readFile->read(&fileNameLength, 2);

        char *fileName = new char[fileNameLength];
        m_readFile->read(fileName, fileNameLength);

        glitch::io::CReadFile *file = new glitch::io::CReadFile(fileName, false);
        const long size = file->getSize();
        glitch::io::CLimitReadFile *limited = glitch::io::createLimitReadFile(
            m_unk_20[index].m_unk_8, file, size);

        delete[] fileName;
        file->drop();
        return limited;
    }

    if ((flags & 1) != 0) {
        glitch::io::CLimitReadFile *limited = glitch::io::createLimitReadFile(
            m_unk_20[index].m_unk_8, m_readFile, m_unk_20[index].m_unk_4);
        if (!limited)
            return NULL;

        char *data = new char[m_unk_20[index].m_unk_4];
        limited->read(data, m_unk_20[index].m_unk_4);
        limited->drop();

        DECODE_XOR32(data, m_unk_20[index].m_unk_4, data, 0x3857aU);
        return glitch::io::createMemoryReadFile(
            data, m_unk_20[index].m_unk_4, m_unk_20[index].m_unk_8, true);
    }

    return glitch::io::createLimitReadFile(
        m_unk_20[index].m_unk_8, m_readFile, m_unk_20[index].m_unk_4);
}

