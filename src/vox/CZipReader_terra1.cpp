// Dungeon Hunter 2 reconstruction: github.com/AdamCelermajer/DH_sc
#include "vox/CZipReader.h"
#include "vox/FileInterface.h"
#include "vox/FileSystemInterface.h"
#include "vox/FileSystemStdio.h"
#include "vox/SZipFileEntry.h"
#include "functions.h"
#include <cstring>
#include <vector>

namespace vox {

static inline unsigned short read_le16(const unsigned char *p)
{
    return static_cast<unsigned short>(p[0] | (p[1] << 8));
}

static inline unsigned int read_le32(const unsigned char *p)
{
    return static_cast<unsigned int>(p[0])
        | (static_cast<unsigned int>(p[1]) << 8)
        | (static_cast<unsigned int>(p[2]) << 16)
        | (static_cast<unsigned int>(p[3]) << 24);
}

static inline char ascii_lower(char c)
{
    return (c >= 'A' && c <= 'Z') ? static_cast<char>(c + 32) : c;
}

typedef std::basic_string<char, std::char_traits<char>, SAllocator<char> > VoxString;

CZipReader::CZipReader(const char *path, bool lower, bool strip)
    : m_unk_C(lower), m_unk_D(strip)
{
    m_fileInterface = 0;
    FileSystemInterface *fs = FileSystemInterface::GetInstance();
    if (fs) {
        m_fileInterface = fs->OpenFile(const_cast<char *>(path), static_cast<VoxFileAccessMode>(6));
    }
    if (m_fileInterface) {
        m_unk_8 = m_fileInterface->GetFilePath();
        while (scanLocalHeader()) {}
    }
}

CZipReader::~CZipReader()
{
    if (m_fileInterface) {
        FileSystemInterface *fs = FileSystemInterface::GetInstance();
        if (fs) fs->CloseFile(m_fileInterface);
    }
}

void CZipReader::deletePathFromFilename(VoxString &name)
{
    const char *begin = name.c_str();
    const char *p = begin + name.size();
    while (true) {
        if (*p == '/' || *p == '\\')
            break;
        if (p == begin)
            return;
        --p;
    }
    if (p != begin)
        name.assign(p + 1);
}

void CZipReader::extractFilename(SZipFileEntry *entry)
{
    const unsigned char *hdr = reinterpret_cast<const unsigned char *>(&entry->m_unk_10);
    unsigned short name_len = read_le16(hdr + 26);
    if (!name_len) return;
    if (m_unk_C) {
        for (std::size_t i = 0; i < entry->m_unk_0.size(); ++i)
            entry->m_unk_0[i] = ascii_lower(entry->m_unk_0[i]);
    }
    const VoxString &path = entry->m_unk_0;
    std::size_t idx = name_len;
    std::size_t slash = VoxString::npos;
    if (idx < path.size() && path[idx] == '/') {
        slash = idx;
    } else {
        std::size_t top = idx < path.size() ? idx : path.size();
        for (std::size_t i = top; i-- > 0;) {
            if (path[i] == '/') { slash = i; break; }
        }
    }
    if (slash == VoxString::npos || slash == 0) {
        entry->m_unk_8.clear();
        entry->m_unk_4 = path;
    } else {
        std::size_t split = slash + 1;
        entry->m_unk_8 = path.substr(0, split < path.size() ? split : path.size());
        entry->m_unk_4 = split < path.size() ? path.substr(split) : VoxString();
    }
    if (!m_unk_D) entry->m_unk_4 = entry->m_unk_0;
}

bool CZipReader::getFileInfo(const char *name, int &offset, int &size)
{
    VoxString key(name);
    if (m_unk_D) deletePathFromFilename(key);
    if (m_unk_C) {
        for (std::size_t i = 0; i < key.size(); ++i)
            key[i] = ascii_lower(key[i]);
    }
    std::map<VoxString, SZipFileEntry, StringComp, SAllocator<std::pair<const VoxString, SZipFileEntry> > >::iterator it = m_unk_10.find(key);
    if (it == m_unk_10.end()) return false;
    const unsigned char *hdr = reinterpret_cast<const unsigned char *>(&it->second.m_unk_10);
    if (read_le16(hdr + 8) != 0) return false;
    offset = it->second.m_unk_C;
    size = static_cast<int>(read_le32(hdr + 22));
    return true;
}

bool CZipReader::scanLocalHeader()
{
    if (!m_fileInterface) return false;
    SZipFileEntry entry;
    unsigned char *hdr = reinterpret_cast<unsigned char *>(&entry.m_unk_10);
    m_fileInterface->Read(hdr, 30, 1);
    unsigned int sig = read_le32(hdr);
    if (sig != 0x04034b50u && sig != 0x08074b50u) return false;
    unsigned short name_len = read_le16(hdr + 26);
    unsigned short extra_len = read_le16(hdr + 28);
    bool has_dd = (read_le16(hdr + 6) & 8) != 0;
    std::vector<char> buf(name_len + 1, 0);
    m_fileInterface->Read(&buf[0], name_len, 1);
    entry.m_unk_0.assign(&buf[0]);
    extractFilename(&entry);
    if (extra_len) m_fileInterface->Seek(extra_len, static_cast<VoxFileSeekOrigin>(1));
    if (has_dd) m_fileInterface->Read(hdr + 14, 12, 1);
    entry.m_unk_C = m_fileInterface->Tell();
    m_fileInterface->Seek(static_cast<int>(read_le32(hdr + 18)), static_cast<VoxFileSeekOrigin>(1));
    m_unk_10[entry.m_unk_4] = entry;
    return true;
}

} // namespace vox

vox::SZipFileEntry::SZipFileEntry(const vox::SZipFileEntry &other)
    : m_unk_0(other.m_unk_0),
      m_unk_4(other.m_unk_4),
      m_unk_8(other.m_unk_8),
      m_unk_C(other.m_unk_C),
      m_unk_10(other.m_unk_10),
      m_unk_14(other.m_unk_14),
      m_unk_18(other.m_unk_18),
      m_unk_1C(other.m_unk_1C),
      m_unk_20(other.m_unk_20),
      m_unk_24(other.m_unk_24),
      m_unk_28(other.m_unk_28),
      m_unk_2C(other.m_unk_2C)
{
}

vox::SZipFileEntry &vox::SZipFileEntry::operator=(const vox::SZipFileEntry &other) {
    m_unk_0 = other.m_unk_0;
    m_unk_4 = other.m_unk_4;
    m_unk_8 = other.m_unk_8;
    m_unk_C = other.m_unk_C;
    m_unk_10 = other.m_unk_10;
    m_unk_14 = other.m_unk_14;
    m_unk_18 = other.m_unk_18;
    m_unk_1C = other.m_unk_1C;
    m_unk_20 = other.m_unk_20;
    m_unk_24 = other.m_unk_24;
    m_unk_28 = other.m_unk_28;
    m_unk_2C = other.m_unk_2C;
    return *this;
}
