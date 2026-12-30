#include "functions.h"
#include "globals.h"

void XP_API_TOLOWER(const char *text, char *text2)
{
    int i;
    char a_character;
    if (text != 0 && (i = 0, text2)) {
        for (; a_character = text[i], a_character; i = i + 1) {
            if (!(a_character > 0x5a || 0x41 > a_character)) text2[i] = a_character + ' '; else text2[i] = a_character;
        }
        text2[i] = '\0';
    } else {
    }
}
