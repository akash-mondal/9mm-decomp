#include "glitch/io/IReadFile.h"
#include "functions.h"
#include "globals.h"

int glitch::io::IReadFile::getExternalBuffer(const char *text, long *values)
{
    return 0;
}

bool glitch::io::IReadFile::isAllInMemory() const
{
    return 0;
}

void *glitch::io::IReadFile::getBuffer(long *values)
{
    return 0;
}
