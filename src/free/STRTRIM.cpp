#include <string.h>

// removes the leading spaces in place
char *STRTRIM(char *text)
{
    const int length = strlen(text);
    int isLeading = 1;
    int out = 0;
    for (int i = 0; i < length; ++i) {
        if (text[i] != ' ' || !isLeading) {
            text[out++] = text[i];
            isLeading = 0;
        }
    }
    text[out] = '\0';
    return text;
}
