#include "all.h"
#include "functions.h"
#include "globals.h"

void gameswf::string_to_string(const gameswf::fn_call &a_fn_call)
{
    gameswf::tu_string *a_tu_string = a_fn_call.m_unk_8->to_tu_string();
    a_fn_call.m_unk_0->set_tu_string(*a_tu_string);
}

bool gameswf::string_to_number(int *values, const char *text)
{
    char *endptr = 0;
    *values = strtol(text, &endptr, 10);
    if (endptr != text) {
        return *endptr == '\0';
    }
    return 0;
}

template<> void gameswf::weak_ptr<gameswf::player>::check_proxy() const;
static inline int imax(int a, int b) { if (a < b) return b; else return a; }

void gameswf::string_split(const gameswf::fn_call &fn)
{
    const tu_string &text = *fn.m_unk_8->to_tu_string();
    smart_ptr<as_array> words = new (static_cast<swf::MemHint>(0)) as_array(fn.m_as_environment->get_player());

    tu_string delimiter;
    if (fn.m_unk_10 >= 1) {
        delimiter = fn.arg(0).to_string();
    }

    int maxCount = text.utf8_length();
    if (fn.m_unk_10 >= 2) {
        maxCount = fn.arg(1).to_int();
    }

    array<char> word;
    const char *p = text.c_str();
    if (delimiter.size() == 0) {
        for (int i = 0; i < maxCount; i++) {
            const char *next = p;
            decode_next_unicode_character(&next);
            if (next == p) {
                break;
            }
            tu_string character(p, next - p);
            words->m_unk_4C.push_back(character);
            p = next;
        }
    } else {
        const int delimiterSize = delimiter.size();
        const char *wordStart = p;
        for (int i = 0; i < maxCount;) {
            const bool match = strncmp(p, delimiter.c_str(), delimiterSize) == 0;
            if (*p == 0 || match) {
                // emit the previous word
                const int length = p - wordStart;
                word.resize(imax(length + 1, word.size()));
                memcpy(&word[0], wordStart, length);
                word[length] = 0;
                words->m_unk_4C.push_back(&word[0]);
                if (match) {
                    p += delimiterSize;
                    wordStart = p;
                }
                if (*p == 0) {
                    break;
                }
                i++;
            } else {
                decode_next_unicode_character(&p);
            }
        }
    }

    fn.m_unk_0->set_as_object(words.get_ptr());
}
