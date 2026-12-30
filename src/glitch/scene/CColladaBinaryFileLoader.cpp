#include "glitch/scene/CColladaBinaryFileLoader.h"
#include "glitch/io/IReadFile.h"
#include "functions.h"
#include "globals.h"

bool glitch::scene::CColladaBinaryFileLoader::createScene(glitch::io::IReadFile *readFile)
{
    return 0;
}

glitch::scene::CColladaBinaryFileLoader::~CColladaBinaryFileLoader()
{
}

bool glitch::scene::CColladaBinaryFileLoader::isALoadableFileExtension(const char *text) const
{
    return strstr(text, ".bdae") != 0;
}
