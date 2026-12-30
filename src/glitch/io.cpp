#include "glitch/io/CLimitReadFile.h"
#include "glitch/io/IReadFile.h"
#include "functions.h"
#include "globals.h"

glitch::io::CLimitReadFile *glitch::io::createLimitReadFile(const char *text, glitch::io::IReadFile *readFile, long value)
{
    glitch::io::CLimitReadFile *object = new glitch::io::CLimitReadFile(readFile, static_cast<long>(value), text);
    return object;
}
