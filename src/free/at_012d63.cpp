#include "game/Application.h"
#include <cstdio>
#include <cstring>

void FormatNumber(char *out, int number, int maxLen, bool useSeparator)
{
    std::memset(out, 0, maxLen);

    if (useSeparator) {
        if ((number >= 10000 && Application::GetInstance()->m_unk_88 == 4) ||
            (number >= 1000 &&
             (Application::GetInstance()->m_unk_88 == 2 ||
              Application::GetInstance()->m_unk_88 == 0 ||
              (number >= 10000 &&
               (Application::GetInstance()->m_unk_88 == 1 ||
                Application::GetInstance()->m_unk_88 == 5)) ||
              Application::GetInstance()->m_unk_88 == 3))) {
            useSeparator = true;
        } else {
            useSeparator = false;
        }
    } else {
        useSeparator = false;
    }

    char sep = '.';
    if (Application::GetInstance()->m_unk_88 != 2) {
        if (Application::GetInstance()->m_unk_88 == 0 ||
            Application::GetInstance()->m_unk_88 == 5) {
            sep = ',';
        } else {
            sep = ' ';
        }
    }

    if (useSeparator) {
        int pos = maxLen;
        int groupCount = 1;
        while (pos >= 0 && number > 0) {
            if (groupCount % 4 == 0) {
                out[pos] = sep;
            } else {
                out[pos] = static_cast<char>((number % 10) + '0');
                number /= 10;
            }
            --pos;
            ++groupCount;
        }

        int start = pos + 1;
        int dst = 0;
        for (; dst <= maxLen - start; ++dst) {
            out[dst] = out[dst + start];
        }
        out[dst] = '\0';
    } else {
        std::sprintf(out, "%d", number);
    }
}
