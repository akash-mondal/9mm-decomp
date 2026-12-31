#include <string.h>
#include "functions.h"

// removes the leading spaces in place
char *STRTRIM(char *text)
{
    const int length = strlen(text);
    int out = 0;
    int isLeading = 1;
    for (int i = 0; i < length; ++i) {
        if (text[i] != ' ' || !isLeading) {
            text[out++] = text[i];
            isLeading = 0;
        }
    }
    text[out] = '\0';
    return text;
}
