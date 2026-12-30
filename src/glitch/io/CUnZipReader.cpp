#include "glitch/io/CUnZipReader.h"
#include "glitch/IReferenceCounted.h"
#include "functions.h"
#include "globals.h"

int glitch::io::CUnZipReader::findFile(const char *text)
{
    glitch::IReferenceCounted *referenceCounted = openFile(text);
    if (!referenceCounted) {
        return -1;
    }
    referenceCounted->drop();
    return 1;
}
