#include "gameswf/tu_string.h"
#include "functions.h"
#include "globals.h"

void gameswf::tu_string::encode_utf8_from_wchar(gameswf::tu_string *a_tu_string, const unsigned short *values)
{
    gameswf::encode_utf8_from_wchar_generic(a_tu_string, values);
}

int gameswf::tu_string::stricmp(const char *text, const char *text2)
{
    return strcasecmp(text, text2);
}
