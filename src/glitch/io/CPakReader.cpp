// glitch/io/CPakReader.cpp
// Archives of Quake. After CPakReader.cpp of the Irrlicht Engine 1.5 (zlib licence).
#include "glitch/io/CPakReader.h"
#include "glitch/io/SPakFileEntry.h"
#include "glitch/io/IReadFile.h"
#include "glitch/core/binary_search_templates.h"
#include "glitch/core/heapsort_templates.h"
#include "functions.h"
#include <string.h>

namespace glitch { namespace io {

namespace {

const int PATH_SIZE = 56; // of a name in the directory of the archive

inline char toLower(char letter)
{
    return letter >= 'A' && letter <= 'Z' ? letter + ('a' - 'A') : letter;
}

}

CPakReader::CPakReader(IReadFile *file, bool ignoreCase, bool ignorePaths)
    : m_readFile(file), m_unk_24(ignoreCase), m_unk_25(ignorePaths)
{
    if (m_readFile) {
        m_readFile->grab();
        scanLocalHeader();
        if (m_unk_18.size() > 1)
            core::heapsort(&m_unk_18[0], m_unk_18.size());
    }
}

bool CPakReader::scanLocalHeader()
{
    char path[1024];

    SPakFileEntry entry;
    entry.m_unk_C = 0;

    memset(&m_unk_C, 0, sizeof(SPAKFileHeader));
    m_readFile->read(&m_unk_C, sizeof(SPAKFileHeader));

    if (m_unk_C.tag[0] != 'P' && m_unk_C.tag[1] != 'A')
        return false;

    m_readFile->seek(m_unk_C.offset, false);

    const int count = m_unk_C.length / (sizeof(unsigned int) * 2 + PATH_SIZE);
    for (int i = 0; i < count; ++i) {
        entry.m_unk_0.reserve(PATH_SIZE + 2);
        m_readFile->read(path, PATH_SIZE);
        path[PATH_SIZE] = 0;
        entry.m_unk_0 = path;

        extractFilename(&entry);

        m_readFile->read(&entry.m_unk_C, sizeof(unsigned int));
        m_readFile->read(&entry.m_unk_10, sizeof(unsigned int));
        m_unk_18.push_back(entry);
    }
    return true;
}

IReadFile *CPakReader::openFile(const char *filename)
{
    const int index = findFile(filename);
    if (index != -1)
        return openFile(index);
    return 0;
}

int CPakReader::findFile(const char *simpleFilename)
{
    SPakFileEntry entry;
    entry.m_unk_4 = simpleFilename;

    if (m_unk_24)
        for (unsigned int i = 0; i < entry.m_unk_4.size(); ++i) {
            const unsigned char c = entry.m_unk_4.begin()[i];
            entry.m_unk_4.begin()[i] = c >= 'A' && c <= 'Z' ? c + 0x20 : c;
        }

    if (m_unk_25)
        deletePathFromFilename(entry.m_unk_4);

    return core::binary_search(m_unk_18, entry);
}

CPakReader::~CPakReader()
{
    if (m_readFile)
        m_readFile->drop();
}

static inline int lowerChar(int c) { return ((unsigned)(c - 'A') < 26u) ? c + 32 : c; }
static inline int lowerCharB(int c) { return ((unsigned char)(c - 'A') < 26) ? c + 32 : c; }
void CPakReader::extractFilename(SPakFileEntry *entry)
{
    if (m_unk_24)
        for (unsigned int i = 0; i < entry->m_unk_0.size(); ++i) {
            unsigned int c = (unsigned char)entry->m_unk_0[i];
            entry->m_unk_0[i] = (char)lowerCharB(c);
        }

    const char *p = entry->m_unk_0.c_str() + PATH_SIZE;
    while (*p != '/' && p != entry->m_unk_0.c_str())
        --p;

    if (p != entry->m_unk_0.c_str()) {
        ++p;
        entry->m_unk_4 = p;
        entry->m_unk_8 = "";
        entry->m_unk_8.append(entry->m_unk_0.c_str(), p - entry->m_unk_0.c_str());
    } else {
        entry->m_unk_4 = p;
        entry->m_unk_8 = "";
    }

    if (!m_unk_25)
        entry->m_unk_4 = entry->m_unk_0; // the path is a part of the name
}

void CPakReader::deletePathFromFilename(core::stringc &filename)
{
    const char *p = filename.c_str() + filename.size();
    while (*p != '/' && *p != '\\' && p != filename.c_str())
        --p;

    if (p != filename.c_str()) {
        ++p;
        filename = p;
    }
}

IReadFile *CPakReader::openFile(int index)
{
    m_readFile->seek(m_unk_18[index].m_unk_C, false);
    return createLimitReadFile(m_unk_18[index].m_unk_4.c_str(), m_readFile, m_unk_18[index].m_unk_10);
}

} }
