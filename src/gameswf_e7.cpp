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
