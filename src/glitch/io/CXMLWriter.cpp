#include "glitch/io/CXMLWriter.h"
#include "functions.h"
#include "globals.h"
#include "glitch/io/CMemoryWriteFile.h"

glitch::io::CXMLWriter::~CXMLWriter()
{
    if (m_memoryWriteFile) {
        m_memoryWriteFile->drop();
    }
}

void glitch::io::CXMLWriter::writeComment(const wchar_t *text)
{
    glitch::io::CMemoryWriteFile *memoryWriteFile = m_memoryWriteFile;
    if (memoryWriteFile != 0 && text != 0) {
        memoryWriteFile->write(L"<!--", 0x10);
        writeText(text);
        m_memoryWriteFile->write(L"-->", 0xc);
    }
}
