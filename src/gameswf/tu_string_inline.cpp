// gameswf/tu_string_inline.cpp
// The string class of gameswf, after container.h and utility.h of the public domain library (tu-testbed, revision 1714).
#include "gameswf/tu_string.h"
#include <cstring>

namespace gameswf {

enum { HASH_NOT_COMPUTED = 0xffffff };

tu_string::tu_string(const char *text) : m_unk_0(1)
{
    m_unk_1[0] = 0;
    if (text) {
        resize(strlen(text));
        strcpy(get_buffer(), text);
    }
    m_hash = HASH_NOT_COMPUTED;
    m_flag = 0;
}

tu_string::tu_string(const char *text, int length) : m_unk_0(1)
{
    m_unk_1[0] = 0;
    if (text) {
        resize(length);
        memcpy(get_buffer(), text, length);
        get_buffer()[length] = 0;
    }
    m_hash = HASH_NOT_COMPUTED;
    m_flag = 0;
}

tu_string::tu_string(const tu_string &other) : m_unk_0(1)
{
    m_unk_1[0] = 0;
    resize(other.size());
    strcpy(get_buffer(), other.get_buffer());
    m_hash = other.get_hashi();
    m_flag = 0;
}

void tu_string::operator=(const tu_string &other)
{
    if (this != &other) {
        resize(other.size());
        strcpy(get_buffer(), other.get_buffer());
        m_hash = other.get_hashi();
    }
}

void tu_string::operator=(const char *text)
{
    if (text) {
        resize(strlen(text));
        strcpy(get_buffer(), text);
        m_hash = HASH_NOT_COMPUTED;
    }
}

void tu_string::operator+=(char c)
{
    if (c) {
        const int length = size();
        resize(length + 1);
        strncpy(get_buffer() + length, &c, 1);
        m_hash = HASH_NOT_COMPUTED;
    }
}

void tu_string::operator+=(const char *text)
{
    const int added = strlen(text);
    const int length = size();
    resize(length + added);
    strcpy(get_buffer() + length, text);
    m_hash = HASH_NOT_COMPUTED;
}

void tu_string::operator+=(const tu_string &other)
{
    const int added = other.size();
    const int length = size();
    resize(length + added);
    strcpy(get_buffer() + length, other.get_buffer());
    m_hash = HASH_NOT_COMPUTED;
}

void tu_string::erase(int index, int count)
{
    char *position = &(*this)[index];
    strcpy(position, position + count);
    resize(size() - count);
    m_hash = HASH_NOT_COMPUTED;
}

void tu_string::insert(int index, char c)
{
    const int length = size() + 1;
    resize(length);
    char *position = get_buffer() + index;
    memmove(position + 1, position, length - index);
    *position = c;
    m_hash = HASH_NOT_COMPUTED;
}

}
