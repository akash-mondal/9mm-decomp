#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <ctime>

int GetMSTime();

static FILE *g_files[8];
static bool g_randInitialized;

extern "C" {

unsigned long XP_API_STRLEN(const char *s)
{
    if (!s)
        return 0;
    return strlen(s);
}

int XP_API_GET_TIME()
{
    return GetMSTime();
}

double XP_API_ATOF(const char *s)
{
    return atof(s);
}

int XP_API_ATOI(const char *s)
{
    return atoi(s);
}

char *XP_API_STRCHR(const char *s, char c, int fromStart)
{
    if (fromStart == 1)
        return const_cast<char *>(strchr(s, c));
    return const_cast<char *>(strrchr(s, c));
}

char *XP_API_STRCAT(char *dst, const char *src)
{
    return strcat(dst, src);
}

char *XP_API_STRNCPY(char *dst, const char *src, unsigned long n)
{
    return strncpy(dst, src, n);
}

char *XP_API_STRCPY(char *dst, const char *src)
{
    return strcpy(dst, src);
}

int XP_API_STRCMP(const char *a, const char *b)
{
    return strcmp(a, b);
}

void *XP_API_MEMCPY(void *dst, const void *src, unsigned long n)
{
    memcpy(dst, src, n);
    return dst;
}

void *XP_API_MEMSET(void *dst, int c, unsigned long n)
{
    return memset(dst, c, n);
}

unsigned long XP_API_FILE_WRITE(const void *ptr, unsigned long size, unsigned long count, int handle)
{
    return fwrite(ptr, size, count, g_files[handle - 1]);
}

unsigned long XP_API_FILE_READ(void *ptr, unsigned long size, unsigned long count, int handle)
{
    return fread(ptr, size, count, g_files[handle - 1]);
}

void XP_API_FILE_CLOSE(int handle)
{
    if (g_files[handle - 1]) {
        fclose(g_files[handle - 1]);
        g_files[handle - 1] = NULL;
    }
}

int XP_API_FILE_OPEN(const char *path, const char *mode)
{
    int i = 0;
    while (g_files[i]) {
        if (++i == 8)
            return 0;
    }
    FILE *fp = fopen(path, mode);
    if (!fp)
        return 0;
    g_files[i] = fp;
    return i + 1;
}

int XP_API_FILE_GET_LENGTH(int handle)
{
    fseek(g_files[handle - 1], 0, SEEK_SET);
    long start = ftell(g_files[handle - 1]);
    fseek(g_files[handle - 1], 0, SEEK_END);
    long end = ftell(g_files[handle - 1]);
    fseek(g_files[handle - 1], 0, SEEK_SET);
    return static_cast<int>(end - start);
}

int getValue(const char *data, char *out, int index, char sep)
{
    out[0] = '\0';
    int outLen = 0;
    for (int i = 1; data[i - 1]; i++) {
        if (data[i - 1] == sep) {
            --index;
        } else if (index == 0) {
            out[outLen] = data[i - 1];
            out[outLen + 1] = '\0';
            outLen++;
        } else if (index < 0) {
            break;
        }
    }
    return 0;
}

// Dungeon Hunter 2 reconstruction: github.com/AdamCelermajer/DH_sc
char *XP_API_ITOA(int value, char *out, int base)
{
    const char digits[] = "0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZ";
    if (value == 0) {
        out[0] = '0';
        out[1] = '\0';
        return out;
    }
    char *end = out;
    bool isNegative = false;
    if (value < 0) {
        *end++ = '-';
        value = -value;
        isNegative = true;
    }
    do {
        *end++ = digits[value % base];
        value /= base;
    } while (value != 0);
    *end = '\0';
    char *first = isNegative ? out + 1 : out;
    --end;
    while (end > first) {
        char c = *first;
        *first++ = *end;
        *end-- = c;
    }
    return out;
}

int XP_API_PARSE_DATA(const char *data, char *out, int index, char sep)
{
    out[0] = '\0';
    int outLen = 0;
    int start = -1;
    for (int i = 1; data[i - 1]; i++) {
        if (data[i - 1] == sep) {
            --index;
        } else if (index == 0) {
            if (start < 0)
                start = i - 1;
            out[outLen] = data[i - 1];
            out[outLen + 1] = '\0';
            outLen++;
        } else if (index < 0) {
            break;
        }
    }
    return start;
}

int XP_API_PARSE_DATA_NEW(const char *data, char **out, int index, char sep)
{
    int start = -1;
    int i;
    for (i = 1; data[i - 1]; i++) {
        if (data[i - 1] == sep) {
            --index;
        } else if (index == 0) {
            if (start < 0)
                start = i - 1;
        } else if (index < 0) {
            break;
        }
    }
    int len = i - 1 - start;
    *out = new char[len + 1];
    memset(*out, 0, len + 1);
    memcpy(*out, data + start, len);
    return start;
}

char *XP_API_STRNEW(const char *src)
{
    char *copy = 0;
    if (src) {
        unsigned long len = strlen(src);
        copy = new char[len + 1];
        memset(copy, 0, len + 1);
        memcpy(copy, src, len);
    }
    return copy;
}

int XP_API_GET_RANDOM(const char *seed)
{
    if (!g_randInitialized) {
        g_randInitialized = true;
        srand(static_cast<unsigned int>(time(0)));
    }
    int sum = 0;
    if (seed) {
        int len = static_cast<int>(strlen(seed));
        for (int i = 0; i < len; ++i)
            sum += seed[i];
    }
    return rand() + sum;
}

char *XP_API_STRTRIM(char *s)
{
    int len = 0;
    if (s)
        len = static_cast<int>(strlen(s));
    int leading = 1;
    int out = 0;
    for (int i = 0; i < len; ++i) {
        if (s[i] != ' ' || !leading) {
            s[out++] = s[i];
            leading = 0;
        }
    }
    s[out] = '\0';
    return s;
}

}

char *SSEncDec_ByteArray2Blob(unsigned char *data, int len)
{
	char *out;
	int n = (len * 8) / 6;
	int size = 1;
	if (n)
		size = n + 2;
	out = new char[size + 1];
	memset(out, 0, size + 1);
	if (out) {
		int o = 0;
		int i = 0;
		int s = 8;
		while (i < len) {
			int v = data[i] >> (8 - s);
			if (s <= 5) {
				++i;
				if (i < len) {
					v |= data[i] << s;
					s += 2;
				}
			} else {
				s -= 6;
				if (s == 0) {
					++i;
					s = 8;
				}
			}
			int c = v & 0x3f;
			int ch;
			if (c <= 25) {
				ch = (char)(c + 0x61);
			} else if (c <= 51) {
				ch = (char)(c + 0x27);
			} else if (c <= 61) {
				ch = (char)(c - 4);
			} else {
				ch = (c == 62) ? 0x5f : 0x2d;
			}
			out[o++] = ch;
		}
		if (s == 8 && size != 1)
			out[o] = 0x61;
	}
	return out;
}
