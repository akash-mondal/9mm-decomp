#include <cstdarg>
#include <cstdio>
#include <cstring>
#include <ctime>

extern "C" {
void XP_API_ITOA(int val, char *buf, int radix);

int XP_DEBUG_OUT(const char *fmt, ...)
{
    std::time_t now;
    std::time(&now);
    struct std::tm *t = std::localtime(&now);
    std::printf("[%d:%d:%d]\t", t->tm_hour, t->tm_min, t->tm_sec);

    char outBuf[0x14000];
    std::memset(outBuf, 0, sizeof(outBuf));

    va_list args;
    va_start(args, fmt);

    int len = 0;
    if (fmt != 0) {
        len = static_cast<int>(std::strlen(fmt));
    }

    int outPos = 0;
    for (int i = 0; i < len; ++i) {
        if (fmt[i] == '%') {
            if (fmt[i + 1] == 'd') {
                int val = va_arg(args, int);
                char numBuf[12];
                std::memset(numBuf, 0, sizeof(numBuf));
                XP_API_ITOA(val, numBuf, 10);
                int nlen = static_cast<int>(std::strlen(numBuf));
                std::memcpy(outBuf + outPos, numBuf, nlen);
                outPos += nlen;
                ++i;
            } else if (fmt[i + 1] == 's') {
                const char *str = va_arg(args, const char *);
                if (str != 0) {
                    int slen = static_cast<int>(std::strlen(str));
                    std::memcpy(outBuf + outPos, str, slen);
                    outPos += slen;
                }
                ++i;
            }
        } else {
            outBuf[outPos++] = fmt[i];
        }
    }

    va_end(args);
    return std::printf("%s", outBuf);
}
}
