#include "gameswf/tu_string.h"
#include "functions.h"
#include "globals.h"

void gameswf::tu_string::encode_utf8_from_wchar(gameswf::tu_string *a_tu_string, const unsigned short *values)
{
    gameswf::encode_utf8_from_wchar_generic(a_tu_string, values);
}
