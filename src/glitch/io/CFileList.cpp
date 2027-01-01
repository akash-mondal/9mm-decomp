#include "glitch/ps/PSConstants.h"
#include "glitch/io/CFileList.h"
#include "glitch/core/heapsort_templates.h"
#include <dirent.h>
#include <sys/stat.h>
#include <unistd.h>
#include <string.h>
#include "functions.h"
#include "globals.h"



glitch::io::CFileList::~CFileList()
{
}

namespace glitch {
namespace io {
CFileList::FileEntry::FileEntry(const FileEntry &other)
    : m_unk_0(other.m_unk_0)
    , m_unk_4(other.m_unk_4)
    , m_unk_8(other.m_unk_8)
    , m_unk_C(other.m_unk_C)
{
}
}
}

namespace glitch {
namespace io {
CFileList::FileEntry &CFileList::FileEntry::operator=(const FileEntry &other)
{
    m_unk_0 = other.m_unk_0;
    m_unk_4 = other.m_unk_4;
    m_unk_8 = other.m_unk_8;
    m_unk_C = other.m_unk_C;
    return *this;
}
}
}

namespace glitch {
namespace io {
CFileList::CFileList()
{
    FileEntry entry;

    // the parent directory is always there, even at /
    entry.m_unk_0 = "..";
    entry.m_unk_8 = 0;
    entry.m_unk_C = true;
    m_unk_C.push_back(entry);

    // the size of the path is not known: try until the call was successful
    unsigned int pathSize = 256;
    char *path = new char[pathSize];
    while (pathSize < (1 << 16) && !getcwd(path, pathSize)) {
        delete[] path;
        pathSize *= 2;
        path = new char[pathSize];
    }
    if (!path)
        return;
    m_unk_8 = path;
    delete[] path;

    DIR *directory = opendir(m_unk_8.c_str());
    if (!directory)
        return;

    struct dirent *directoryEntry;
    while ((directoryEntry = readdir(directory))) {
        if (strcmp(directoryEntry->d_name, ".") == 0 || strcmp(directoryEntry->d_name, "..") == 0)
            continue;

        entry.m_unk_0 = directoryEntry->d_name;
        entry.m_unk_8 = 0;
        entry.m_unk_C = false;
        struct stat status;
        if (stat(directoryEntry->d_name, &status) == 0) {
            entry.m_unk_8 = status.st_size;
            entry.m_unk_C = S_ISDIR(status.st_mode);
        } else {
            entry.m_unk_C = directoryEntry->d_type == DT_DIR;
        }
        m_unk_C.push_back(entry);
    }
    closedir(directory);

    if (m_unk_C.size() > 1)
        core::heapsort(&m_unk_C[0], m_unk_C.size());
}
}
}

namespace glitch {
namespace io {
const char *CFileList::getFullFileName(unsigned int index)
{
    if (index >= m_unk_C.size())
        return 0;

    if (m_unk_C[index].m_unk_4.size() < m_unk_C[index].m_unk_0.size()) {
        m_unk_C[index].m_unk_4 = m_unk_8;

        if (m_unk_8.size() > 3)
            m_unk_C[index].m_unk_4.append("/");

        m_unk_C[index].m_unk_4.append(m_unk_C[index].m_unk_0);
    }

    return m_unk_C[index].m_unk_4.c_str();
}
}
}

namespace glitch {
namespace io {
bool CFileList::isDirectory(unsigned int index) const
{
    bool result = false;
    if (index < m_unk_C.size())
        result = m_unk_C[index].m_unk_C;
    return result;
}
}
}

namespace glitch {
namespace io {
unsigned int CFileList::getFileCount() const
{
    return m_unk_C.size();
}
}
}

namespace glitch {
namespace io {
const char *CFileList::getFileName(unsigned int index) const
{
    if (index < m_unk_C.size())
        return m_unk_C[index].m_unk_0.c_str();
    return 0;
}
}
}
