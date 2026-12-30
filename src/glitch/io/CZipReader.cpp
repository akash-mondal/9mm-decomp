// glitch/io/CZipReader.cpp
// Zip archives, and folders that behave like one. After CZipReader.cpp of the Irrlicht Engine 1.5 (zlib licence).
#include "glitch/io/CZipReader.h"
#include "glitch/io/CUnZipReader.h"
#include "glitch/io/CUnzipReadFile.h"
#include "glitch/io/CZipPoolReadFile.h"
#include "glitch/io/SZipFileEntry.h"
#include "glitch/io/IReadFile.h"
#include "glitch/core/binary_search_templates.h"
#include "glitch/core/heapsort_templates.h"
#include "glitch/os/Printer.h"
#include "functions.h"
#include <algorithm>
#include <string.h>
#include "zlib/zlib.h"

namespace glitch {

namespace core {

void makeLower(stringc &text)
{
    for (stringc::iterator it = text.begin(), end = text.end(); it != end; ++it) {
        if (*it >= 'A' && *it <= 'Z')
            *it += 'a' - 'A';
    }
}

}

namespace io {

namespace {

enum EZipFlags {
    ZIP_FULL_PATH = 1, // the files know their path
    ZIP_IGNORE_CASE = 2,
    ZIP_IGNORE_PATHS = 4,
    ZIP_HANDLE_POOL = 8 // several files can be open at the same time
};

enum EZipCompression {
    ZIP_STORED = 0,
    ZIP_DEFLATED = 8
};

const unsigned int LOCAL_FILE_HEADER = 0x04034b50; // "PK" 3 4
const int ZIP_INFO_IN_DATA_DESCRIPTOR = 8;

const ELOG_LEVEL ELL_ERROR = static_cast<ELOG_LEVEL>(3);

}

inline CZipPoolReadFile::CZipPoolReadFile(CZipReader *zipReader, unsigned int handle, IReadFile *file, long size, const char *name, const char *fullPath)
    : CLimitReadFile(file, size, name, fullPath, false), m_zipReader(zipReader), m_unk_28(handle)
{
    m_zipReader->grab();
}

// The last file of the pool takes the place of the closed one
CZipPoolReadFile::~CZipPoolReadFile()
{
    if (m_unk_28)
        std::swap(m_zipReader->m_unk_1C[m_unk_28 - 1], m_zipReader->m_unk_1C.back());
    else if (!m_zipReader->m_unk_1C.empty())
        std::swap(m_zipReader->m_readFile, m_zipReader->m_unk_1C.back());

    --m_zipReader->m_unk_28;
    m_zipReader->drop();
}

CUnzipReadFile::CUnzipReadFile(const core::stringc &path, const char *name)
    : CReadFile(path.c_str(), false)
{
    m_fileName = name;
}

char *CUnzipReadFile::getFileName() const
{
    return const_cast<char *>(m_fileName.c_str());
}

CUnzipReadFile::~CUnzipReadFile()
{
}

IReadFile *CUnZipReader::openFile(const char *filename)
{
    core::stringc path;
    path = m_unk_30;
    path += filename;

    CUnzipReadFile *file = new CUnzipReadFile(path, filename);
    if (!file->isOpen()) {
        file->drop();
        return 0;
    }
    return file;
}

CUnZipReader::CUnZipReader(IFileSystem *fileSystem, const char *basename, bool ignoreCase, bool ignorePaths)
    : CZipReader(0, ignoreCase, ignorePaths, 0), m_fileSystem(fileSystem)
{
    m_unk_30 = basename;
    if (m_unk_30[m_unk_30.size() - 1] != '\\' && m_unk_30[m_unk_30.size() - 1] != '/')
        m_unk_30 += "/";
}

CUnZipReader::~CUnZipReader()
{
}

CZipReader::CZipReader(IReadFile *file, bool ignoreCase, bool ignorePaths, unsigned int poolSize)
    : m_readFile(file), m_unk_C(0), m_unk_28(0)
{
    if (m_readFile)
        m_readFile->grab();
    init(ignoreCase, ignorePaths, poolSize);
}

void CZipReader::init(bool ignoreCase, bool ignorePaths, unsigned int poolSize)
{
    if (ignoreCase)
        m_unk_C |= ZIP_IGNORE_CASE;
    if (ignorePaths)
        m_unk_C |= ZIP_IGNORE_PATHS;
    if (poolSize)
        m_unk_C |= ZIP_HANDLE_POOL;

    if (m_readFile) {
        while (scanLocalHeader()) {
        }

        if (m_unk_10.size() > 1)
            core::heapsort(&m_unk_10[0], m_unk_10.size());

        if (poolSize > 1)
            m_unk_1C.reserve(poolSize - 1);
    }
}

bool CZipReader::scanLocalHeader()
{
    char path[1024];

    SZipFileEntry entry;
    entry.m_unk_C = 0;
    memset(&entry.m_unk_10, 0, sizeof(SZIPFileHeader));

    m_readFile->read(&entry.m_unk_10, sizeof(SZIPFileHeader));
    if (entry.m_unk_10.Sig != LOCAL_FILE_HEADER)
        return false; // there are no more files

    entry.m_unk_0.reserve(entry.m_unk_10.FilenameLength + 2);
    m_readFile->read(path, entry.m_unk_10.FilenameLength);
    path[entry.m_unk_10.FilenameLength] = 0;
    entry.m_unk_0 = path;

    extractFilename(&entry);

    if (entry.m_unk_10.ExtraFieldLength)
        m_readFile->seek(entry.m_unk_10.ExtraFieldLength, true);

    if (entry.m_unk_10.GeneralBitFlag & ZIP_INFO_IN_DATA_DESCRIPTOR)
        m_readFile->read(&entry.m_unk_10.DataDescriptor, sizeof(SZIPFileDataDescriptor));

    entry.m_unk_C = m_readFile->getPos();
    m_readFile->seek(entry.m_unk_10.DataDescriptor.CompressedSize, true);

    m_unk_10.push_back(entry);
    return true;
}

void CZipReader::extractFilename(SZipFileEntry *entry)
{
    const short length = entry->m_unk_10.FilenameLength;
    if (!length)
        return;

    if (m_unk_C & ZIP_IGNORE_CASE)
        core::makeLower(entry->m_unk_0);

    const char *p = entry->m_unk_0.c_str() + length;
    while (*p != '/' && p != entry->m_unk_0.c_str())
        --p;

    if (p != entry->m_unk_0.c_str()) {
        ++p;
        entry->m_unk_4 = p;
        entry->m_unk_8 = "";
        entry->m_unk_8 = entry->m_unk_0.substr(0, p - entry->m_unk_0.c_str());
    } else {
        entry->m_unk_4 = p;
        entry->m_unk_8 = "";
    }

    if (!(m_unk_C & ZIP_IGNORE_PATHS))
        entry->m_unk_4 = entry->m_unk_0; // the path is a part of the name
}

IReadFile *CZipReader::openFile(const char *filename)
{
    const int index = findFile(filename);
    if (index != -1)
        return openFile(index);
    return 0;
}

int CZipReader::findFile(const char *simpleFilename) const
{
    SZipFileEntry entry;
    entry.m_unk_4 = simpleFilename;

    if (m_unk_C & ZIP_IGNORE_CASE)
        core::makeLower(entry.m_unk_4);

    if (m_unk_C & ZIP_IGNORE_PATHS) {
        const char *p = entry.m_unk_4.c_str() + entry.m_unk_4.size();
        while (*p != '/' && *p != '\\' && p != entry.m_unk_4.c_str())
            --p;

        if (p != entry.m_unk_4.c_str()) {
            ++p;
            entry.m_unk_4 = p;
        }
    }

    return core::binary_search(m_unk_10, entry);
}

CZipReader::~CZipReader()
{
    for (std::vector<IReadFile *, core::SAllocator<IReadFile *> >::iterator it = m_unk_1C.begin(), end = m_unk_1C.end(); it != end; ++it)
        (*it)->drop();

    if (m_readFile)
        m_readFile->drop();
}

IReadFile *CZipReader::openFile(int index)
{
    switch (m_unk_10[index].m_unk_10.CompressionMethod) {
    case ZIP_STORED: {
        if (m_unk_C & ZIP_HANDLE_POOL) {
            IReadFile *file = 0;
            if (m_unk_28 == 0) {
                file = m_readFile;
            } else if (m_unk_28 - 1 == m_unk_1C.size()) {
                file = m_readFile->clone(false);
                m_unk_1C.push_back(file);
            } else {
                file = m_unk_1C[m_unk_28 - 1];
            }

            file->seek(m_unk_10[index].m_unk_C, false);
            const unsigned int handle = m_unk_28++;
            const long size = m_unk_10[index].m_unk_10.DataDescriptor.UncompressedSize;
            const char *name = m_unk_10[index].m_unk_4.c_str();
            const char *fullPath = m_unk_C & ZIP_FULL_PATH ? name : 0;
            return new CZipPoolReadFile(this, handle, file, size, name, fullPath);
        }

        m_readFile->seek(m_unk_10[index].m_unk_C, false);
        const long size = m_unk_10[index].m_unk_10.DataDescriptor.UncompressedSize;
        const char *name = m_unk_10[index].m_unk_4.c_str();
        const char *fullPath = m_unk_C & ZIP_FULL_PATH ? name : 0;
        return new CLimitReadFile(m_readFile, size, name, fullPath, true);
    }

    case ZIP_DEFLATED: {
        const unsigned int uncompressedSize = m_unk_10[index].m_unk_10.DataDescriptor.UncompressedSize;
        const unsigned int compressedSize = m_unk_10[index].m_unk_10.DataDescriptor.CompressedSize;

        char *uncompressed = new char[uncompressedSize];
        if (!uncompressed) {
            os::Printer::log("Not enough memory for decompressing", m_unk_10[index].m_unk_4.c_str(), ELL_ERROR);
            return 0;
        }

        char *compressed = new char[compressedSize];
        if (!compressed) {
            os::Printer::log("Not enough memory for decompressing", m_unk_10[index].m_unk_4.c_str(), ELL_ERROR);
            return 0;
        }

        m_readFile->seek(m_unk_10[index].m_unk_C, false);
        m_readFile->read(compressed, compressedSize);

        z_stream stream;
        stream.next_in = reinterpret_cast<Bytef *>(compressed);
        stream.avail_in = compressedSize;
        stream.next_out = reinterpret_cast<Bytef *>(uncompressed);
        stream.avail_out = uncompressedSize;
        stream.zalloc = 0;
        stream.zfree = 0;

        int error = inflateInit2(&stream, -MAX_WBITS); // no header of zlib in the archive
        if (error == Z_OK) {
            error = inflate(&stream, Z_FINISH);
            inflateEnd(&stream);
            if (error == Z_STREAM_END)
                error = Z_OK;

            error = Z_OK;
            inflateEnd(&stream);
        }

        delete[] compressed;

        if (error != Z_OK) {
            os::Printer::log("Error decompressing", m_unk_10[index].m_unk_4.c_str(), ELL_ERROR);
            delete[] uncompressed;
            return 0;
        }
        return createMemoryReadFile(uncompressed, uncompressedSize, m_unk_10[index].m_unk_0.c_str(), true);
    }

    default:
        os::Printer::log("file has unsupported compression method.", m_unk_10[index].m_unk_4.c_str(), ELL_ERROR);
        return 0;
    }
}

int CZipReader::releaseUnusedPoolHandles()
{
    int count = 0;
    if (m_unk_28 > 1) {
        const std::vector<IReadFile *, core::SAllocator<IReadFile *> >::iterator first = m_unk_1C.begin() + (m_unk_28 - 1), end = m_unk_1C.end();
        count = end - first;
        if (count) {
            for (std::vector<IReadFile *, core::SAllocator<IReadFile *> >::iterator it = first; it != end; ++it)
                (*it)->drop();
            m_unk_1C.erase(first, end);
        }
    }
    return count;
}

int CUnZipReader::findFile(const char *filename)
{
    IReadFile *file = openFile(filename);
    if (!file)
        return -1;
    file->drop();
    return 1;
}

bool CZipReader::isValid(IReadFile *file)
{
    static const char zipTag[4] = { 'P', 'K', 3, 4 };

    const long position = file->getPos();
    char tag[4];
    file->seek(0, false);
    file->read(tag, sizeof(tag));
    file->seek(position, false);
    return *reinterpret_cast<const int *>(tag) == *reinterpret_cast<const int *>(zipTag);
}

} }
