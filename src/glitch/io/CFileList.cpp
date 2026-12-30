#include "glitch/io/CFileList.h"
#include "functions.h"
#include "globals.h"

unsigned int glitch::io::CFileList::getFileCount() const
{
    return (reinterpret_cast<int>(&*m_unk_C.end()) - reinterpret_cast<int>(&*m_unk_C.begin())) >> 4;
}

const char *glitch::io::CFileList::getFileName(unsigned int value) const
{
    char *text;
    glitch::io::CFileList::FileEntry *fileEntry = &*m_unk_C.begin();
    if (static_cast<unsigned int>((reinterpret_cast<int>(&*m_unk_C.end()) - reinterpret_cast<int>(fileEntry)) >> 4) > value) {
        text = *reinterpret_cast<char **>(value * 0x10 + reinterpret_cast<int>(fileEntry));
    } else {
        text = 0;
    }
    return text;
}
