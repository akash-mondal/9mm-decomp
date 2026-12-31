#include "game/CCustomPakReader.h"
#include "game/CMemoryStream.h"
#include "game/SCustomPakFileEntry.h"
#include "glitch/io/CReadFile.h"
#include "glitch/io/CLimitReadFile.h"
#include "glitch/io/CMemoryReadFile.h"
#include "glitch/core/binary_search_templates.h"
#include "glitch/core/heapsort_templates.h"
#include <string.h>

void DECODE_XOR32(char *, unsigned int, char *, unsigned int);

static const unsigned int XOR_KEY = 0x3857A;

namespace glitch { namespace io {
IReadFile *createLimitReadFile(const char *, IReadFile *, long);
IReadFile *createMemoryReadFile(void *, long, const char *, bool);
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
        glitch::io::IReadFile *limited = glitch::io::createLimitReadFile(
            m_unk_20[index].m_unk_8, file, size);

        delete[] fileName;
        file->drop();
        return limited;
    }

    if ((flags & 1) != 0) {
        glitch::io::IReadFile *limited = glitch::io::createLimitReadFile(
            m_unk_20[index].m_unk_8, m_readFile, m_unk_20[index].m_unk_4);
        if (!limited)
            return NULL;

        char *data = new char[m_unk_20[index].m_unk_4];
        limited->read(data, m_unk_20[index].m_unk_4);
        limited->drop();

        DECODE_XOR32(data, m_unk_20[index].m_unk_4, data, XOR_KEY);
        return glitch::io::createMemoryReadFile(
            data, m_unk_20[index].m_unk_4, m_unk_20[index].m_unk_8, true);
    }

    return glitch::io::createLimitReadFile(
        m_unk_20[index].m_unk_8, m_readFile, m_unk_20[index].m_unk_4);
}

bool CCustomPakReader::scanLocalHeader()
{
    static const int HEADER_SIZE = 16;
    static const int ENTRY_SIZE = 16;

    char *header = new char[HEADER_SIZE];
    m_readFile->read(header, HEADER_SIZE);
    CMemoryStream headerStream(header, HEADER_SIZE, true);
    m_unk_C = headerStream.ReadInt();
    m_unk_10 = headerStream.ReadInt();
    m_unk_14 = headerStream.ReadInt();
    m_unk_18 = headerStream.ReadInt();
    if (m_unk_18 <= 0)
        return false;

    const int tableSize = m_unk_18 * ENTRY_SIZE;
    char *table = new char[tableSize];
    m_readFile->read(table, tableSize);
    CMemoryStream tableStream(table, tableSize, true);

    const int namesSize = m_unk_10 - m_unk_14;
    if (namesSize > 0) {
        m_unk_1C = new char[namesSize];
        m_readFile->read(m_unk_1C, namesSize);
    }

    // every name is encoded for itself: one can be decoded as soon as the start of the next one is known
    int previousOffset = -1;
    for (int i = 0; i < m_unk_18; ++i) {
        SCustomPakFileEntry entry;
        entry.m_unk_0 = tableStream.ReadInt();
        entry.m_unk_4 = tableStream.ReadInt();
        const int nameOffset = tableStream.ReadInt();
        entry.m_unk_C = tableStream.ReadInt();
        entry.m_unk_8 = m_unk_1C + nameOffset;
        m_unk_20.push_back(entry);

        if (previousOffset >= 0)
            DECODE_XOR32(m_unk_1C + previousOffset, nameOffset - previousOffset - 1, m_unk_1C + previousOffset, XOR_KEY);
        previousOffset = nameOffset;
    }
    DECODE_XOR32(m_unk_1C + previousOffset, namesSize - previousOffset - 1, m_unk_1C + previousOffset, XOR_KEY);

    if (m_unk_2C) {
        for (int i = 0; i < namesSize; ++i) {
            if (m_unk_1C[i] >= 'A' && m_unk_1C[i] <= 'Z')
                m_unk_1C[i] += 'a' - 'A';
        }
    }
    return true;
}

CCustomPakReader::~CCustomPakReader()
{
    if (m_readFile) {
        m_readFile->drop();
    }
    if (m_unk_1C) {
        delete[] m_unk_1C;
    }
}

CCustomPakReader::CCustomPakReader(glitch::io::IReadFile *file, bool ignoreCase, bool ignorePaths)
    : m_readFile(file), m_unk_1C(NULL), m_unk_2C(ignoreCase), m_unk_2D(ignorePaths)
{
    if (m_readFile) {
        m_readFile->grab();
        scanLocalHeader();
        if (m_unk_20.size() > 1)
            glitch::core::heapsort(&m_unk_20[0], m_unk_20.size());
    }
}

int CCustomPakReader::findFile(const char *fileName)
{
    int index = -1;
    if (fileName) {
        SCustomPakFileEntry entry;
        const char *start = fileName;
        entry.m_unk_8 = const_cast<char *>(start);
        const unsigned int length = strlen(start);

        char *lowerName = NULL;
        if (m_unk_2C) {
            lowerName = new char[length + 1];
            for (unsigned int i = 0; i <= length; ++i) {
                if (fileName[i] >= 'A' && fileName[i] <= 'Z')
                    lowerName[i] = fileName[i] + ('a' - 'A');
                else
                    lowerName[i] = fileName[i];
            }
            entry.m_unk_8 = lowerName;
        }

        if (m_unk_2D) {
            if (lowerName)
                start = lowerName;
            entry.m_unk_8 = const_cast<char *>(start) + length;
            while (*entry.m_unk_8 != '/' && *entry.m_unk_8 != '\\') {
                if (entry.m_unk_8 == start)
                    break;
                --entry.m_unk_8;
            }
            if (entry.m_unk_8 != start)
                ++entry.m_unk_8;
        }

        index = glitch::core::binary_search(m_unk_20, entry);
        if (lowerName)
            delete[] lowerName;
    }
    return index;
}

glitch::io::IReadFile *CCustomPakReader::openFile(const char *fileName)
{
    const int index = findFile(fileName);
    if (index == -1)
        return NULL;
    return openFile(index);
}
