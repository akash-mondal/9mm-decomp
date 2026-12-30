#include "glitch/ps/PSConstants.h"
#include "glitch/io/CLimitReadFile.h"
#include "functions.h"



namespace glitch {
namespace io {
IReadFile *createLimitReadFile(const char *fileName, IReadFile *alreadyOpenedFile, long areaSize)
{
    return new CLimitReadFile(alreadyOpenedFile, areaSize, fileName);
}
}
}

namespace glitch {
namespace io {
CLimitReadFile::CLimitReadFile(IReadFile *alreadyOpenedFile, long areaSize, const char *name)
    : m_fileName(name), m_unk_14(0), m_unk_18(0), m_readFile(0), m_unk_20(0)
{
    init(alreadyOpenedFile, areaSize, 0, true);
}
}
}

namespace glitch {
namespace io {
IReadFile *CLimitReadFile::clone(bool keepPosition) const
{
    CLimitReadFile *file = new CLimitReadFile(m_readFile, getSize(), m_fileName.c_str(), m_fullPath.c_str(), true);
    file->m_unk_18 = m_unk_18;
    file->m_unk_14 = m_unk_14;
    if (keepPosition)
        file->m_unk_20 = m_unk_20;
    return file;
}
}
}

namespace glitch {
namespace io {
CLimitReadFile::CLimitReadFile(IReadFile *alreadyOpenedFile, long areaSize, const char *name, const char *fullPath, bool cloneFile)
    : m_fileName(name), m_unk_14(0), m_unk_18(0), m_readFile(0), m_unk_20(0)
{
    init(alreadyOpenedFile, areaSize, fullPath, cloneFile);
}
}
}

namespace glitch {
namespace io {
void CLimitReadFile::init(IReadFile *alreadyOpenedFile, long areaSize, const char *fullPath, bool cloneFile)
{
    if (!alreadyOpenedFile)
        return;

    m_unk_14 = alreadyOpenedFile->getPos();
    m_unk_18 = m_unk_14 + areaSize;
    m_unk_20 = m_unk_14;

    if (!fullPath) {
        m_fullPath += alreadyOpenedFile->getFullPath();
        m_fullPath += "/";
        m_fullPath += m_fileName;
    } else {
        m_fullPath = fullPath;
    }

    if (cloneFile) {
        m_readFile = alreadyOpenedFile->clone(true);
    } else {
        alreadyOpenedFile->grab();
        m_readFile = alreadyOpenedFile;
    }
}
}
}

namespace glitch {
namespace io {
CLimitReadFile::~CLimitReadFile()
{
    if (m_readFile)
        m_readFile->drop();
}
}
}

namespace glitch {
namespace io {
const char *CLimitReadFile::getFileName() const
{
    return m_fileName.c_str();
}
}
}

namespace glitch {
namespace io {
char *CLimitReadFile::getFullPath() const
{
    return const_cast<char *>(m_fullPath.c_str());
}
}
}

namespace glitch {
namespace io {
long CLimitReadFile::getPos() const
{
    return m_unk_20 - m_unk_14;
}
}
}

namespace glitch {
namespace io {
long CLimitReadFile::getSize() const
{
    return m_unk_18 - m_unk_14;
}
}
}

namespace glitch {
namespace io {
bool CLimitReadFile::seek(long finalPos, bool relativeMovement)
{
    const long pos = m_readFile->getPos();
    finalPos += pos - m_unk_20;
    if (relativeMovement) {
        if (finalPos + m_unk_20 > m_unk_18)
            finalPos = m_unk_18 - pos;
        m_unk_20 = finalPos + pos;
    } else {
        finalPos += m_unk_14;
        if (finalPos > m_unk_18)
            return false;
        m_unk_20 = finalPos;
    }
    return m_readFile->seek(finalPos, relativeMovement);
}
}
}

namespace glitch {
namespace io {
bool CLimitReadFile::readAsync(void *buffer, unsigned int sizeToRead, void (*callback)(int, int, IReadFile *, void *), void *userData)
{
    return readAsync(buffer, sizeToRead, getPos(), callback, userData);
}
}
}

namespace glitch {
namespace io {
bool CLimitReadFile::readAsync(void *buffer, unsigned int sizeToRead, long position, void (*callback)(int, int, IReadFile *, void *), void *userData)
{
    m_unk_20 = position + m_unk_14;
    if (m_unk_20 >= m_unk_18)
        return false;

    if (m_unk_20 + static_cast<long>(sizeToRead) >= m_unk_18)
        sizeToRead = m_unk_18 - m_unk_20;

    const bool started = m_readFile->readAsync(buffer, sizeToRead, m_unk_20, callback, userData);
    m_unk_20 += sizeToRead;
    return started;
}
}
}

namespace glitch {
namespace io {
int CLimitReadFile::read(void *buffer, unsigned int sizeToRead)
{
    long pos = m_readFile->getPos();
    if (pos != m_unk_20) {
        m_readFile->seek(m_unk_20, false);
        pos = m_unk_20;
    }

    int bytesRead = 0;
    if (pos < m_unk_18) {
        if (m_unk_18 <= pos + static_cast<long>(sizeToRead))
            sizeToRead = m_unk_18 - pos;
        bytesRead = m_readFile->read(buffer, sizeToRead);
        m_unk_20 += bytesRead;
    }
    return bytesRead;
}
}
}
