#include "glitch/video/CImageLoaderBMP.h"
#include "glitch/io/IReadFile.h"
#include "functions.h"
#include "globals.h"

bool glitch::video::CImageLoaderBMP::isALoadableFileFormat(glitch::io::IReadFile *readFile) const
{
    short number;
    readFile->read(&number, 2);
    return number == 0x4d42;
}
