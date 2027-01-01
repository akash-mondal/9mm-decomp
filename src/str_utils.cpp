// Strings/str_utils.cpp
#include "game/Application.h"
#include "game/CStrings.h"
#include <cstdio>
#include <cstring>

enum ELanguage {
    LANGUAGE_ENGLISH = 0,
    LANGUAGE_FRENCH = 1,
    LANGUAGE_GERMAN = 2,
    LANGUAGE_ITALIAN = 3,
    LANGUAGE_SPANISH = 4,
    LANGUAGE_JAPANESE = 5,
    LANGUAGE_KOREAN = 6,
    LANGUAGE_CHINESE = 7
};

void RemoveUppercaseAccentsUTF8(char *text)
{
    char character;
    int read = 0;
    int write = 0;
    while ((character = text[read]) != 0) {
        unsigned short code;
        if (character >= 0) {
            code = character;
        } else if ((character & 0xc0) == 0xc0) {
            code = ((character & 0x1f) << 6) + (text[read + 1] & 0x3f);
            read += 1;
        } else if ((character & 0xe0) == 0xe0) {
            code = (text[read + 2] & 0x3f) + ((character << 12) + ((text[read + 1] & 0x3f) << 6));
            read += 2;
        } else {
            code = 0;
        }
        ++read;

        switch (code) {
        case 0xc0:
        case 0xc2:
            code = 'A';
            break;
        case 0xc8:
        case 0xc9:
        case 0xca:
        case 0xcb:
            code = 'E';
            break;
        case 0xce:
        case 0xcf:
            code = 'I';
            break;
        case 0xd4:
            code = 'O';
            break;
        case 0xd8:
        case 0xd9:
            code = 'U';
            break;
        case 0xc7:
            code = 'C';
            break;
        }

        if (code <= 0x7f) {
            text[write++] = code;
        } else if (code <= 0x7ff) {
            text[write++] = 0xc0 | ((code >> 6) & 0x1f);
            text[write++] = 0x80 | (code & 0x3f);
        } else {
            text[write++] = 0xe0 | (code >> 12);
            text[write++] = 0x80 | ((code >> 6) & 0x3f);
            text[write++] = 0x80 | (code & 0x3f);
        }
    }
    text[write] = 0;
}

void ToUpperUTF8(char *text)
{
    char character;
    int read = 0;
    int write = 0;
    while ((character = text[read]) != 0) {
        unsigned short code;
        if (character >= 0) {
            code = character;
        } else if ((character & 0xc0) == 0xc0) {
            code = ((character & 0x1f) << 6) + (text[read + 1] & 0x3f);
            read += 1;
        } else if ((character & 0xe0) == 0xe0) {
            code = static_cast<unsigned char>(character) << 12;
            code += (text[read + 1] & 0x3f) << 6;
            code += (text[read + 2] & 0x3f);
            read += 2;
        } else {
            code = 0;
        }
        ++read;

        if (code >= 'a' && code <= 'z')
            code -= 0x20;
        else if (code >= 0xe0 && code <= 0xfd)
            code -= 0x20;

        if (code <= 0x7f) {
            text[write++] = code;
        } else if (code <= 0x7ff) {
            text[write++] = 0xc0 | ((code >> 6) & 0x1f);
            text[write++] = 0x80 | (code & 0x3f);
        } else {
            text[write++] = 0xe0 | (code >> 12);
            text[write++] = 0x80 | ((code >> 6) & 0x3f);
            text[write++] = 0x80 | (code & 0x3f);
        }
    }
    text[write] = 0;
}

void GXCharRemoveUppercaseAccents(unsigned short *character)
{
    switch (*character) {
    case 0xc0:
    case 0xc2:
        *character = 'A';
        break;
    case 0xc8:
    case 0xc9:
    case 0xca:
    case 0xcb:
        *character = 'E';
        break;
    case 0xce:
    case 0xcf:
        *character = 'I';
        break;
    case 0xd4:
        *character = 'O';
        break;
    case 0xd8:
    case 0xd9:
        *character = 'U';
        break;
    case 0xc7:
        *character = 'C';
        break;
    }
}

void GXCharToChar(char *text, const char *source, bool toUpper)
{
    strcpy(text, source);
    if (static_cast<unsigned int>(Application::GetInstance()->m_unk_88 - LANGUAGE_JAPANESE) >= 3 && toUpper)
        ToUpperUTF8(text);
    if (Application::GetInstance()->m_unk_88 == LANGUAGE_FRENCH)
        RemoveUppercaseAccentsUTF8(text);
}

void GetStringForKeycode(char *text, int keycode)
{
    int stringId;
    if (keycode == 0x26)
        stringId = 0x565;
    else if (keycode == 0x28)
        stringId = 0x566;
    else if (keycode == 0x25)
        stringId = 0x567;
    else if (keycode == 0x27)
        stringId = 0x568;
    else if (keycode == 0x8b)
        stringId = 0x56e;
    else if (keycode == 0x8c)
        stringId = 0x570;
    else if (keycode == 0x8d)
        stringId = 0x56f;
    else if (keycode == 0x8e)
        stringId = 0x571;
    else if (keycode == 0x10)
        stringId = 0x56a;
    else if (keycode == 0x20)
        stringId = 0x56b;
    else if (keycode == 0x8f)
        stringId = 0x572;
    else if (keycode == 0x90)
        stringId = 0x573;
    else if (keycode == 3 || keycode == 0xd)
        stringId = 0x569;
    else if (keycode == 8)
        stringId = 0x56d;
    else if (keycode == 9)
        stringId = 0x574;
    else if (keycode == 0x11)
        stringId = 0x575;
    else if (keycode == 0x1b)
        stringId = 0x56c;
    else if (keycode == 0xa6)
        stringId = 0x576;
    else
        stringId = -1;
    if (stringId < 0) {
        if (keycode <= 0)
            strcpy(text, "???");
        else
            sprintf(text, "%c", keycode);
        return;
    }

    const CStrings *strings = Application::GetInstance()->m_unk_44;
    GXCharToChar(text, strings->m_unk_0 + strings->m_unk_4[stringId], false);
}

void FormatNumber(char *text, int number, int length, bool useSeparator)
{
    memset(text, 0, length);

    const bool separate = useSeparator
        && ((number > 9999 && Application::GetInstance()->m_unk_88 == LANGUAGE_SPANISH)
            || (number > 999
                && (Application::GetInstance()->m_unk_88 == LANGUAGE_GERMAN || Application::GetInstance()->m_unk_88 == LANGUAGE_ENGLISH
                    || (number > 9999
                        && (Application::GetInstance()->m_unk_88 == LANGUAGE_FRENCH || Application::GetInstance()->m_unk_88 == LANGUAGE_JAPANESE))
                    || Application::GetInstance()->m_unk_88 == LANGUAGE_ITALIAN)));

    char separator;
    if (Application::GetInstance()->m_unk_88 == LANGUAGE_GERMAN)
        separator = '.';
    else if (Application::GetInstance()->m_unk_88 == LANGUAGE_ENGLISH || Application::GetInstance()->m_unk_88 == LANGUAGE_JAPANESE)
        separator = ',';
    else
        separator = ' ';

    if (separate) {
        int first = 0;
        int digit = 1;
        for (int i = length; i >= 0; --i, ++digit) {
            if (number > 0) {
                if (digit % 4 == 0) {
                    text[i] = separator;
                } else {
                    text[i] = '0' + number % 10;
                    number /= 10;
                }
            } else {
                first = i + 1;
                break;
            }
        }
        int i;
        for (i = 0; i <= length - first; ++i)
            text[i] = text[i + first];
        text[i] = 0;
    } else {
        sprintf(text, "%d", number);
    }
}

int itoa(int value, char *text)
{
    int count = 0;
    bool negative = false;

    if (value < 0) {
        value = -value;
        negative = true;
    }
    char digits[10];
    while (value > 0) {
        if (count >= 10)
            printf("assert %s failed(%d) %s\n", "l < 10", 0x9a, "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/Strings/str_utils.cpp");
        digits[count++] = value % 10;
        value /= 10;
    }
    if (!count) {
        text[0] = '0';
        text[1] = 0;
        return 1;
    }

    if (negative)
        *text++ = '-';
    for (int i = count; i > 0; --i)
        *text++ = '0' + digits[i - 1];
    *text = 0;
    return count + negative;
}
