#include "glitch/io/CZipWriter.h"
#include "functions.h"
#include "globals.h"

glitch::io::CZipWriter::~CZipWriter()
{
    close();
}
