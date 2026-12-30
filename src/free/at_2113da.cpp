#include "functions.h"
#include "globals.h"

glitch::core::stringw *SSEncDec_String2Blob(char *text)
{
    unsigned int len = strlen(text);
    return SSEncDec_ByteArray2Blob(reinterpret_cast<unsigned char *>(text), len);
}
