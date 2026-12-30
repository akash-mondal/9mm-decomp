#include "functions.h"
#include "globals.h"
#include "game/Application.h"

void FLASH_DBG(int value, char *text, ...)
{
}

void GXCharToChar(char *text, const char *text2, bool enabled)
{
    strcpy(text, text2);
    if (static_cast<unsigned int>(Application::GetInstance()->m_unk_88 - 5U) >= 3 && enabled) {
        ToUpperUTF8(text);
    }
    if (Application::GetInstance()->m_unk_88 == 1) {
        RemoveUppercaseAccentsUTF8(text);
    }
}
