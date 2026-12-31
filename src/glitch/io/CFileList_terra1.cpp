// Dungeon Hunter 2 reconstruction: github.com/AdamCelermajer/DH_sc
#include "glitch/io/CFileList.h"

namespace glitch { namespace io {

CFileList::FileEntry::FileEntry(const FileEntry &other)
    : m_unk_0(other.m_unk_0)
    , m_unk_4(other.m_unk_4)
    , m_unk_8(other.m_unk_8)
    , m_unk_C(other.m_unk_C)
{
}

CFileList::FileEntry &CFileList::FileEntry::operator=(const FileEntry &other)
{
    if (this != &other) {
        m_unk_0 = other.m_unk_0;
        m_unk_4 = other.m_unk_4;
    }
    m_unk_8 = other.m_unk_8;
    m_unk_C = other.m_unk_C;
    return *this;
}

}} // namespace glitch::io
