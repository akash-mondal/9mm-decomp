// glitch/io/CFileSystem.cpp
// Files on the disk, in archives and in folders. After CFileSystem.cpp of the Irrlicht Engine 1.5 (zlib licence).
#define NO_DYNAMIC_LIGHT_BODY
#include "glitch/ps/PSConstants.h"
#include "glitch/io/CFileSystem.h"
#include "glitch/io/CAttributes.h"
#include "glitch/io/CFile.h"
#include "glitch/io/CFileList.h"
#include "glitch/io/CMemoryReadFile.h"
#include "glitch/io/CPakReader.h"
#include "glitch/io/CUnZipReader.h"
#include "glitch/io/CXMLReaderImpl.h"
#include "glitch/io/CXMLWriter.h"
#include "glitch/io/CZipReader.h"
#include "glitch/io/IReadFile.h"
#include "glitch/io/IWriteFile.h"
#include "glitch/video/IVideoDriver.h"
#include "functions.h"
#include <algorithm>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

namespace glitch {

template<typename T> void ISharedObject<T>::drop() const
{
    if (--m_unk_0 == 0)
        delete static_cast<const T *>(this);
}

namespace io {

typedef std::vector<CZipReader *, core::SAllocator<CZipReader *> > ZipReaders;
typedef std::vector<CPakReader *, core::SAllocator<CPakReader *> > PakReaders;
typedef std::vector<CUnZipReader *, core::SAllocator<CUnZipReader *> > FolderReaders;

char CFileSystem::WorkingDirectory[1024];
CFileSystem::NameMap CFileSystem::ObfuscationMap;

IReadFile *CFileSystem::createAndOpenFile(const char *filename)
{
    IReadFile *file = createAndOpenFileFromArchives(filename);
    if (file)
        return file;

    file = createReadFile(filename);
    if (file)
        return file;

    // a part of the path can be an archive: shorten the path until something can be opened
    core::stringc path(filename);
    unsigned int slash = core::stringc::npos;
    do {
        slash = path.rfind("/", slash);
        path = path.substr(0, slash);

        file = createAndOpenFileFromArchives(path.c_str());
        if (file)
            break;
        file = createReadFile(path.c_str());
    } while (!file && slash != core::stringc::npos);

    if (slash != core::stringc::npos && file) {
        if (!CZipReader::isValid(file)) {
            file->drop();
            file = 0;
        } else {
            unsigned int start = slash + 1;
            while (file && start != core::stringc::npos) {
                CZipReader archive(file, true, true, 0);

                core::stringc entry(filename);
                const unsigned int end = entry.find("/", start);
                entry = entry.substr(start, end - start);

                file->drop();
                file = archive.openFile(entry.c_str());
                if (end == core::stringc::npos)
                    break;
                start = end + 1;
            }
        }
    }
    return file;
}

IWriteFile *CFileSystem::createAndWriteFile(const char *filename, bool append)
{
    core::stringc name(filename);
    if (name.find(".dat", 0) != core::stringc::npos) {
        char path[512];
        GetSaveFilePath(path, name.c_str());
        return createWriteFile(path, append);
    }
    return createWriteFile(filename, append);
}

bool CFileSystem::addObfuscationFileMap(const char *filename, unsigned char key, const core::stringc &prefix)
{
    IReadFile *file = createAndOpenFile(filename);
    const unsigned int size = file->getSize();
    char *data = new char[size + 1];
    file->read(data, size);
    file->drop();
    data[size] = 0;

    // each key depends on the last three decoded characters
    int currentKey = key;
    const int step = key;
    unsigned char history[3] = { 0, 0, 0 };
    for (unsigned int i = 0; i != size; ++i) {
        const int difference = static_cast<unsigned char>(data[i]) - currentKey;
        const int value = difference < 0 ? difference + 256 : difference;

        const unsigned int phase = i % 3;
        history[phase] = value;

        const int nextKey = ((static_cast<int>(phase) - 1) * ((value / 2) * (value % 2) % step) + (history[0] + history[1] + history[2]) / 3 + currentKey) % 256;
        currentKey = nextKey + (nextKey < 0 ? 256 : 0);

        data[i] = value;
    }

    const bool valid = strcmp(data + size - 6, "c|-|3k") == 0;
    char *const end = data + size - 6;
    if (valid) {
        char *line = data;
        while (line < end) {
            char *separator = std::find(line, end, ':');
            if (separator == end)
                break;
            *separator = 0;

            char *name = separator + 1;
            char *lineEnd = std::find(name, end, '\n');
            *lineEnd = 0;

            ObfuscationMap[name] = prefix + line;
            line = lineEnd + 1;
        }
    }

    delete[] data;
    return valid;
}

bool CFileSystem::existFile(const char *filename) const
{
    for (ZipReaders::const_iterator it = m_unk_8.begin(), end = m_unk_8.end(); it != end; ++it)
        if ((*it)->findFile(filename) >= 0)
            return true;

    for (PakReaders::const_iterator it = m_unk_14.begin(), end = m_unk_14.end(); it != end; ++it)
        if ((*it)->findFile(filename) >= 0)
            return true;

    for (FolderReaders::const_iterator it = m_unk_20.begin(), end = m_unk_20.end(); it != end; ++it)
        if ((*it)->findFile(filename) >= 0)
            return true;

    return open(filename, "rb") ? true : false;
}

boost::intrusive_ptr<CFile> CFileSystem::open(const char *filename, const char *mode)
{
    bool obfuscated = false;
    if (!ObfuscationMap.empty()) {
        const char *relativeName = filename;
        if (filename[0] == '.' && (filename[1] == '/' || filename[1] == '\\'))
            relativeName = filename + 2;

        const int directorySize = strlen(WorkingDirectory);
        if (directorySize && strstr(relativeName, WorkingDirectory)) {
            const char last = WorkingDirectory[directorySize - 1];
            relativeName += directorySize + (last != '/' && last != '\\');
        }

        core::stringc key(relativeName);
        std::replace(key.begin(), key.end(), '\\', '/');

        NameMap::iterator found = ObfuscationMap.find(key);
        if (found != ObfuscationMap.end()) {
            filename = found->second.c_str();
            obfuscated = true;
        }
    }

    core::stringc path(filename);
    if (path.find(':') == core::stringc::npos && path.at(0) != '/' && WorkingDirectory[0]) {
        core::stringc directory(WorkingDirectory);
        const char last = directory[directory.size() - 1];
        if (last != '/' && last != '\\')
            directory.push_back('/');
        path = directory + path;
    }

    if (__sFILE *file = fopen(path.c_str(), mode))
        return new CFile(file, path.c_str(), obfuscated);
    return 0;
}

CFile::~CFile()
{
    if (m___sFILE)
        fclose(m___sFILE);
}

core::stringc CFileSystem::getFileBasename(const core::stringc &filename, bool keepExtension) const
{
    int lastSlash = filename.rfind('/');
    const int lastBackslash = filename.rfind('\\');
    lastSlash = std::max(lastSlash, lastBackslash);

    int extensionSize = 0;
    if (!keepExtension) {
        extensionSize = filename.rfind('.');
        if (extensionSize == -1)
            extensionSize = 0;
        else
            extensionSize = filename.size() - extensionSize;
    }

    if (static_cast<unsigned int>(lastSlash) < filename.size())
        return filename.substr(lastSlash + 1, filename.size() - lastSlash - extensionSize - 1);
    if (extensionSize != 0)
        return filename.substr(0, filename.size() - extensionSize);
    return filename;
}

CFile::CFile(__sFILE *file, const char *filename, bool obfuscated)
    : m___sFILE(file), m_unk_8(filename), m_unk_10(obfuscated)
{
    const int lastSlash = m_unk_8.find_last_of("\\/");
    if (lastSlash != -1)
        m_unk_C = &m_unk_8.at(lastSlash + 1);
}

core::stringc CFileSystem::getAbsolutePath(const core::stringc &filename) const
{
    char buffer[4096];
    const char *path = realpath(filename.c_str(), buffer);
    return path ? path : filename.c_str();
}

core::stringc CFileSystem::getFileDir(const core::stringc &filename) const
{
    const int lastSlash = filename.rfind('/');
    const int lastBackslash = filename.rfind('\\');
    const int directorySize = lastBackslash < lastSlash ? lastSlash : lastBackslash;

    if (static_cast<unsigned int>(directorySize) < filename.size())
        return filename.substr(0, directorySize);
    return ".";
}

CFileSystem::~CFileSystem()
{
    CFileSystem::clear();
}

int CFileSystem::releaseUnusedPoolHandles(const char *filename)
{
    for (ZipReaders::iterator it = m_unk_8.begin(), end = m_unk_8.end(); it != end; ++it)
        if (strcmp((*it)->getFileName(), filename) == 0)
            return (*it)->releaseUnusedPoolHandles();
    return 0;
}

bool CFileSystem::removeFileArchive(const char *filename)
{
    for (ZipReaders::iterator it = m_unk_8.begin(), end = m_unk_8.end(); it != end; ++it) {
        if (strcmp(filename, (*it)->getFileName()) == 0) {
            (*it)->drop();
            m_unk_8.erase(it);
            return true;
        }
    }

    for (PakReaders::iterator it = m_unk_14.begin(), end = m_unk_14.end(); it != end; ++it) {
        if (strcmp(filename, (*it)->getFileName()) == 0) {
            (*it)->drop();
            m_unk_14.erase(it);
            return true;
        }
    }

    for (FolderReaders::iterator it = m_unk_20.begin(), end = m_unk_20.end(); end != it; it++) {
        if (strcmp(filename, (*it)->m_unk_30.c_str()) == 0) {
            (*it)->drop();
            m_unk_20.erase(it);
            return true;
        }
    }
    return false;
}

int CFileSystem::releaseUnusedPoolHandles()
{
    int count = 0;
    for (ZipReaders::iterator it = m_unk_8.begin(), end = m_unk_8.end(); it != end; ++it)
        count += (*it)->releaseUnusedPoolHandles();
    return count;
}

bool CFileSystem::existFile(const core::stringc &filename) const
{
    return existFile(filename.c_str());
}

CFileSystem::CFileSystem()
{
    memset(WorkingDirectory, 0, sizeof(WorkingDirectory));
}

IReadFile *CFileSystem::createMemoryReadFile(void *memory, int size, const char *filename, bool deleteMemoryWhenDropped)
{
    if (!memory)
        return 0;
    return new CMemoryReadFile(memory, size, filename, deleteMemoryWhenDropped);
}

bool CFileSystem::addFolderFileArchive(const char *filename, bool ignoreCase, bool ignorePaths)
{
    for (int i = m_unk_20.size() - 1; i >= 0; --i)
        if (strcmp(filename, m_unk_20[i]->m_unk_30.c_str()) == 0)
            return false;

    CUnZipReader *reader = new CUnZipReader(this, filename, ignoreCase, ignorePaths);
    if (reader)
        m_unk_20.push_back(reader);
    return reader != 0;
}

bool CFileSystem::addZipFileArchive(const char *filename, bool ignoreCase, bool ignorePaths, unsigned int poolSize)
{
    CZipReader *reader = 0;
    IReadFile *file = createAndOpenFile(filename);
    if (file) {
        reader = new CZipReader(file, ignoreCase, ignorePaths, poolSize);
        if (reader) {
            reader->m_unk_C |= 1;
            m_unk_8.push_back(reader);
        }
        file->drop();
    }
    return reader != 0;
}

bool CFileSystem::addPakFileArchive(const char *filename, bool ignoreCase, bool ignorePaths)
{
    CPakReader *reader = 0;
    IReadFile *file = createAndOpenFile(filename);
    if (file) {
        reader = new CPakReader(file, ignoreCase, ignorePaths);
        if (reader)
            m_unk_14.push_back(reader);
        file->drop();
    }
    return reader != 0;
}

const char *CFileSystem::getWorkingDirectory()
{
    getcwd(WorkingDirectory, sizeof(WorkingDirectory));
    return WorkingDirectory;
}

bool CFileSystem::changeWorkingDirectoryTo(const char *newDirectory)
{
    const bool success = chdir(newDirectory) == 0;
    if (success)
        strcpy(WorkingDirectory, newDirectory);
    return success;
}

CFileList *CFileSystem::createFileList() const
{
    return new CFileList;
}

IIrrXMLReader<wchar_t, IReferenceCounted> *CFileSystem::createXMLReader(IReadFile *file)
{
    if (!file)
        return 0;
    return createIXMLReader(file);
}

IIrrXMLReader<char, IReferenceCounted> *CFileSystem::createXMLReaderUTF8(const char *filename)
{
    IReadFile *file = createAndOpenFile(filename);
    if (!file)
        return 0;

    IIrrXMLReader<char, IReferenceCounted> *reader = createIXMLReaderUTF8(file);
    file->drop();
    return reader;
}

IIrrXMLReader<char, IReferenceCounted> *CFileSystem::createXMLReaderUTF8(IReadFile *file)
{
    if (!file)
        return 0;
    return createIXMLReaderUTF8(file);
}

CXMLWriter *CFileSystem::createXMLWriter(IWriteFile *file)
{
    return new CXMLWriter(file);
}

CAttributes *CFileSystem::createEmptyAttributes(video::IVideoDriver *driver)
{
    return new CAttributes(driver);
}

void CFileSystem::clear()
{
    for (ZipReaders::iterator it = m_unk_8.begin(), end = m_unk_8.end(); it != end; ++it)
        (*it)->drop();
    m_unk_8.clear();
    for (PakReaders::iterator it = m_unk_14.begin(), end = m_unk_14.end(); it != end; ++it)
        (*it)->drop();
    m_unk_14.clear();
    for (FolderReaders::iterator it = m_unk_20.begin(), end = m_unk_20.end(); it != end; ++it)
        (*it)->drop();
    m_unk_20.clear();

}

CXMLWriter *CFileSystem::createXMLWriter(const char *filename)
{
    IWriteFile *file = createAndWriteFile(filename, false);
    CXMLWriter *writer = createXMLWriter(file);
    file->drop();
    return writer;
}

IIrrXMLReader<wchar_t, IReferenceCounted> *CFileSystem::createXMLReader(const char *filename)
{
    IReadFile *file = createAndOpenFile(filename);
    if (!file)
        return 0;

    IIrrXMLReader<wchar_t, IReferenceCounted> *reader = createXMLReader(file);
    file->drop();
    return reader;
}

IReadFile *CFileSystem::createAndOpenFileFromArchives(const char *filename)
{
    for (ZipReaders::iterator it = m_unk_8.begin(), end = m_unk_8.end(); it != end; ++it)
        if (IReadFile *file = (*it)->openFile(filename))
            return file;

    for (PakReaders::iterator it = m_unk_14.begin(), end = m_unk_14.end(); it != end; ++it)
        if (IReadFile *file = (*it)->openFile(filename))
            return file;

    for (FolderReaders::iterator it = m_unk_20.begin(), end = m_unk_20.end(); it != end; ++it)
        if (IReadFile *file = (*it)->openFile(filename))
            return file;

    return 0;
}

}

template struct ISharedObject<io::CFile>;

}
