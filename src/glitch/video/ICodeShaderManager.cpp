#include "glitch/video/ICodeShaderManager.h"
#include "glitch/collada/SMesh.h"
#include "functions.h"
#include "globals.h"

glitch::collada::SMesh *glitch::video::ICodeShaderManager::makeShaderCodeName(const char *text, const char *text2, const char *text3, unsigned int *values)
{
    if (!text2) {
        text2 = "";
    }
    if (!text3) {
        text3 = "";
    }
    unsigned int len = strlen(text3);
    unsigned int len_2 = strlen(text2);
    unsigned int len_3 = strlen(text);
    return makeShaderCodeName(text, len_3, text2, len_2, text3, len, values);
}
