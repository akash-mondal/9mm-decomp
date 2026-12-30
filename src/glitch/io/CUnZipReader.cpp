#include "glitch/io/CUnZipReader.h"
#include "glitch/io/IReadFile.h"
#include "functions.h"
#include "globals.h"

int glitch::io::CUnZipReader::findFile(const char *text)
{
    glitch::io::IReadFile *readFile = openFile(text);
    if (!readFile) {
        return -1;
    }
    readFile->drop();
    return 1;
}
