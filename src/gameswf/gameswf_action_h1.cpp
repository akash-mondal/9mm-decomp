// Based on public-domain gameswf (r1714): gameswf_action.cpp

#include "gameswf/action_buffer.h"
#include "gameswf/as_environment.h"
#include "gameswf/as_object.h"
#include "gameswf/as_value.h"
#include "gameswf/tu_string.h"
#include "gameswf/with_stack_entry.h"
#include "functions.h"
#include <cstdarg>
#include <algorithm>

namespace gameswf {

extern void log_error(const char *fmt, ...);
extern as_value call_method(const as_value &, as_environment *, const as_value &, int, int, const char *);

static inline as_value &env_bottom(as_environment *env, int index)
{
    return env->m_as_value[index];
}

static inline int env_get_top_index(as_environment *env)
{
    return env->m_as_value.size() - 1;
}

static inline void env_drop(as_environment *env, int count)
{
    env->m_as_value.resize(env->m_as_value.size() - count);
}

static inline as_value get_method_value(as_environment *env, const char *method_name, array<with_stack_entry> &dummy_with_stack)
{
    tu_string name(method_name);
    return env->get_variable(name, dummy_with_stack, NULL);
}

tu_string call_method(
    as_environment *env,
    as_object *this_ptr,
    const char *method_name,
    const as_value *arguments,
    int argument_count)
{
    int starting_index = env->m_as_value.size();
    for (int i = argument_count - 1; i >= 0; --i) {
        env->push(arguments[i]);
    }

    array<with_stack_entry> dummy_with_stack;
    as_value method = get_method_value(env, method_name, dummy_with_stack);

    int nargs = env->m_as_value.size() - starting_index;
    const as_value this_value(this_ptr);
    as_value result = ::gameswf::call_method(method, env, this_value, nargs, env->m_as_value.size() - 1, method_name);
    env_drop(env, nargs);

    if (result.m_unk_1 != 0) {
        return *result.to_tu_string();
    }
    return tu_string();
}

int call_method_parsed(
    as_environment *env,
    as_object *this_ptr,
    const char *method_name,
    const char *method_arg_fmt,
    va_list args)
{
    int starting_index = env_get_top_index(env);
    const char *p = method_arg_fmt;
    for (;; ++p) {
        char c = *p;
        if (c == 0) {
            break;
        } else if (c == '%') {
            ++p;
            c = *p;
            if (c == 'd') {
                env->m_as_value.push_back(va_arg(args, int));
            } else if (c == 'f') {
                env->m_as_value.push_back(va_arg(args, double));
            } else if (c == 's') {
                env->m_as_value.push_back(va_arg(args, const char *));
            } else if (c == 'l') {
                ++p;
                c = *p;
                if (c == 's') {
                    env->m_as_value.push_back(va_arg(args, const wchar_t *));
                } else {
                    log_error("call_method_parsed('%s','%s') -- invalid fmt '%%l%c'\n",
                              method_name, method_arg_fmt, c);
                }
            } else {
                log_error("call_method_parsed('%s','%s') -- invalid fmt '%%%c'\n",
                          method_name, method_arg_fmt, c);
            }
        } else if (c == ' ' || c == '\t' || c == ',') {
            // OK
        } else {
            log_error("call_method_parsed('%s','%s') -- invalid char '%c'\n",
                      method_name, method_arg_fmt, c);
        }
    }

    array<with_stack_entry> dummy_with_stack;
    tu_string name(method_name);
    as_value method = env->get_variable(name, dummy_with_stack, NULL);

    int nargs = env_get_top_index(env) - starting_index;
    for (int i = 0; i < (nargs >> 1); ++i) {
        int i0 = starting_index + 1 + i;
        int i1 = starting_index + nargs - i;
        std::swap(env_bottom(env, i0), env_bottom(env, i1));
    }

    as_value result = ::gameswf::call_method(method, env, as_value(this_ptr), nargs, env_get_top_index(env), "???");
    env_drop(env, nargs);

    static tu_string s_retval;
    s_retval = *result.to_tu_string();
    return reinterpret_cast<int>((s_retval.m_unk_0 != 0xff) ? s_retval.m_unk_1 : s_retval.m_unk_C);
}

} // namespace gameswf
