#include "glitch/collada/CResFileManager.h"
#include "glitch/collada/CResFile.h"
#include "glitch/io/IReadFile.h"
#include "functions.h"
#include "globals.h"

glitch::collada::CResFile *glitch::collada::CResFileManager::load(const char *text, bool enabled, void (*a3)(const char *, const glitch::collada::SCollada *))
{
    if (!enabled) {
        return get(text, 1);
    }
    return 0;
}

glitch::collada::CResFile *glitch::collada::CResFileManager::load(glitch::io::IReadFile *readFile, bool enabled, void (*a3)(const char *, const glitch::collada::SCollada *), bool enabled2)
{
    if (!enabled) {
        return get(readFile, 1, enabled2);
    }
    return 0;
}
