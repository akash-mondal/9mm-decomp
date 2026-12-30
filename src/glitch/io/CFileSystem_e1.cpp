#include "glitch/io/CFileSystem.h"
#include "glitch/IReferenceCounted.h"
#include "glitch/io/CXMLReaderImpl.h"
#include "glitch/io/IReadFile.h"
#include "glitch/io/CFileList.h"
#include "functions.h"
#include "globals.h"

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
