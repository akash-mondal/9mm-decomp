#include "glitch/io/CFileSystem.h"
#include "glitch/IReferenceCounted.h"
#include "glitch/io/CXMLReaderImpl.h"
#include "glitch/io/IReadFile.h"
#include "glitch/io/CFileList.h"
#include "functions.h"
#include "globals.h"
#include "glitch/io/CAttributes.h"
#include "glitch/video/IVideoDriver.h"
#include "glitch/io/CXMLWriter.h"
#include "glitch/io/IWriteFile.h"
#include "glitch/io/CWriteFile.h"
#include "glitch/io/CZipReader.h"
#include "glitch/io/CPakReader.h"

glitch::io::CFileList *glitch::io::CFileSystem::createFileList() const
{
    glitch::io::CFileList *fileList = new glitch::io::CFileList;
    return fileList;
}

glitch::io::CXMLReaderImpl<wchar_t, glitch::IReferenceCounted> *glitch::io::CFileSystem::createXMLReader(glitch::io::IReadFile *readFile)
{
    if (readFile) {
        return glitch::io::createIXMLReader(readFile);
    }
    return 0;
}

glitch::io::CXMLReaderImpl<char, glitch::IReferenceCounted> *glitch::io::CFileSystem::createXMLReaderUTF8(const char *text)
{
    glitch::io::IReadFile *readFile = createAndOpenFile(text);
    void *data = 0;
    if (readFile) {
        data = glitch::io::createIXMLReaderUTF8(readFile);
        readFile->drop();
    }
    return data;
}

glitch::io::CXMLWriter *glitch::io::CFileSystem::createXMLWriter(glitch::io::IWriteFile *writeFile)
{
    glitch::io::CXMLWriter *xmlWriter = new glitch::io::CXMLWriter(writeFile);
    return xmlWriter;
}

glitch::io::CAttributes *glitch::io::CFileSystem::createEmptyAttributes(glitch::video::IVideoDriver *videoDriver)
{
    glitch::io::CAttributes *attributes = new glitch::io::CAttributes(videoDriver);
    return attributes;
}

glitch::io::CXMLWriter *glitch::io::CFileSystem::createXMLWriter(const char *text)
{
    glitch::io::CWriteFile *writeFile = createAndWriteFile(text, 0);
    glitch::io::CXMLWriter *xmlWriter = createXMLWriter(writeFile);
    writeFile->drop();
    return xmlWriter;
}

glitch::io::CXMLReaderImpl<wchar_t, glitch::IReferenceCounted> *glitch::io::CFileSystem::createXMLReader(const char *text)
{
    glitch::io::IReadFile *readFile = createAndOpenFile(text);
    void *data = 0;
    if (readFile) {
        data = createXMLReader(readFile);
        readFile->drop();
    }
    return data;
}

bool glitch::io::CFileSystem::addZipFileArchive(const char *text, bool enabled, bool enabled2, unsigned int value)
{
    glitch::io::CZipReader *zipReader = 0;
    glitch::io::IReadFile *readFile = createAndOpenFile(text);
    if (readFile) {
        glitch::io::CZipReader *zipReader2 = new glitch::io::CZipReader(readFile, enabled, enabled2, value);
        zipReader = zipReader2;
        if (zipReader2) {
            zipReader2->m_unk_C = zipReader2->m_unk_C | 1;
            m_unk_8.push_back(*&zipReader);
        }
        readFile->drop();
    }
    return zipReader != 0;
}

bool glitch::io::CFileSystem::addPakFileArchive(const char *text, bool enabled, bool enabled2)
{
    glitch::io::CPakReader *pakReader = 0;
    glitch::io::IReadFile *readFile = createAndOpenFile(text);
    if (readFile) {
        glitch::io::CPakReader *pakReader2 = new glitch::io::CPakReader(readFile, enabled, enabled2);
        pakReader = pakReader2;
        if (pakReader2) {
            m_unk_14.push_back(*&pakReader);
        }
        readFile->drop();
    }
    return pakReader != 0;
}
