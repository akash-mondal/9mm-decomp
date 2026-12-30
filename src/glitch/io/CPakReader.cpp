#include "glitch/io/CPakReader.h"
#include "glitch/io/IReadFile.h"
#include "functions.h"
#include "globals.h"

glitch::io::IReadFile *glitch::io::CPakReader::openFile(const char *text)
{
    int number = findFile(text);
    if (number != -1) {
        return openFile(number);
    }
    return 0;
}

glitch::io::CPakReader::~CPakReader()
{
    if (m_readFile) {
        m_readFile->drop();
    }
}
