// Based on public-domain gameswf (r1714): gameswf_action.cpp

#include "gameswf/action_buffer.h"
#include "gameswf/as_environment.h"
#include "gameswf/as_function.h"
#include "gameswf/as_object.h"
#include "gameswf/as_s_function.h"
#include "gameswf/as_value.h"
#include "gameswf/character.h"
#include "gameswf/counted_buffer.h"
#include "gameswf/fn_call.h"
#include "gameswf/permanent_string_cache.h"
#include "gameswf/player.h"
#include "gameswf/root.h"
#include "gameswf/smart_ptr.h"
#include "gameswf/sound_handler.h"
#include "gameswf/tu_string.h"
#include "gameswf/tu_stringi.h"
#include "gameswf/with_stack_entry.h"
#include "functions.h"
#include <cmath>
#include <cstring>

namespace gameswf {

extern void log_error(const char *fmt, ...);
extern as_value call_method(const as_value &, as_environment *, const as_value &, int, int, const char *);
extern void as_global_array_ctor(const fn_call &);
extern int as_global_trace(const fn_call &);
extern void (*get_fscommand_callback())(character *, const char *, const char *);
extern sound_handler *get_sound_handler();
namespace tu_random { unsigned int next_random(); }
namespace tu_timer { int get_ticks(); }
extern void set_property(as_object *, int, const as_value &);
extern as_value get_property(as_object *, int);

namespace {

inline player *env_player(const as_environment *env)
{
    return reinterpret_cast<const weak_ptr<player> *>(&env->m_smart_ptr_proxy)->get_ptr();
}

inline int env_size(const as_environment *env)
{
    return env->m_as_value.size();
}

inline int env_top_index(const as_environment *env)
{
    return env->m_as_value.size() - 1;
}

inline as_value &env_top(as_environment *env, int dist)
{
    return env->m_as_value[env->m_as_value.size() - 1 - dist];
}

inline void env_drop(as_environment *env, int count)
{
    env->m_as_value.resize(env->m_as_value.size() - count);
}

inline int tu_len(const tu_string &s)
{
    return (s.m_unk_0 != 0xff) ? static_cast<signed char>(s.m_unk_0) : s.m_unk_4;
}

inline const char *tu_cstr(const tu_string &s)
{
    return (s.m_unk_0 != 0xff) ? s.m_unk_1 : s.m_unk_C;
}

inline int to_int(const as_value &v)
{
    return static_cast<int>(v.to_number());
}

inline float to_float(const as_value &v)
{
    return static_cast<float>(v.to_number());
}

inline fn_call make_fn_call(as_value *res, as_object *this_ptr, as_environment *env, int nargs, int first_arg_bottom_index)
{
    fn_call c;
    c.m_unk_0 = res;
    c.m_as_object = this_ptr;
    c.m_unk_8 = env ? env->m_as_value.m_unk_0 : NULL;
    c.m_as_environment = env;
    c.m_unk_10 = nargs;
    c.m_unk_14 = first_arg_bottom_index;
    return c;
}

inline as_value &env_local_reg(as_environment *env, int reg)
{
    return env->m_unk_40[env->m_unk_40.size() - 1 - reg];
}

} // namespace

void action_buffer::execute(
    as_environment *env,
    int start_pc,
    int exec_bytes,
    as_value *retval,
    const array<with_stack_entry> &initial_with_stack,
    bool is_function2) const throw()
{
    array<with_stack_entry> with_stack;
    with_stack = initial_with_stack;

    character *original_target = env->get_target();
    counted_buffer &buffer = *m_membuf;
    as_value undefined_value;
    as_value null_value(static_cast<as_object *>(NULL));
    tu_string last_varname;

    int stop_pc = start_pc + exec_bytes;

    for (int pc = start_pc; pc < stop_pc; ) {
        while (with_stack.size() > 0 && pc >= with_stack.back().m_unk_4) {
            with_stack.resize(with_stack.size() - 1);
        }

        const unsigned char *code = static_cast<const unsigned char *>(buffer.m_unk_8);
        int action_id = code[pc];
        if ((action_id & 0x80) == 0) {
            switch (action_id) {
            default:
                break;

            case 0x00:
                return;

            case 0x04: {
                character *t = env->get_target();
                if (t) t->goto_frame(t->get_current_frame() + 1);
                break;
            }
            case 0x05: {
                character *t = env->get_target();
                if (t) t->goto_frame(t->get_current_frame() - 1);
                break;
            }
            case 0x06: {
                character *t = env->get_target();
                if (t) t->set_play_state(static_cast<character::play_state>(0));
                break;
            }
            case 0x07: {
                character *t = env->get_target();
                if (t) t->set_play_state(static_cast<character::play_state>(1));
                break;
            }
            case 0x08:
                log_error("todo opcode: %02X\n", action_id);
                break;

            case 0x09: {
                sound_handler *s = get_sound_handler();
                if (s) s->stop_sound(-1);
                break;
            }
            case 0x0A:
                env_top(env, 1) += env_top(env, 0).to_number();
                env_drop(env, 1);
                break;
            case 0x0B:
                env_top(env, 1) -= env_top(env, 0).to_number();
                env_drop(env, 1);
                break;
            case 0x0C:
                env_top(env, 1) *= env_top(env, 0).to_number();
                env_drop(env, 1);
                break;
            case 0x0D:
                env_top(env, 1) /= env_top(env, 0).to_number();
                env_drop(env, 1);
                break;
            case 0x0E: {
                bool eq = (env_top(env, 1) == env_top(env, 0));
                env_top(env, 1).set_bool(eq);
                env_drop(env, 1);
                break;
            }
            case 0x0F: {
                bool lt = (env_top(env, 1).to_number() < env_top(env, 0).to_number());
                env_top(env, 1).set_bool(lt);
                env_drop(env, 1);
                break;
            }
            case 0x10: {
                bool b = env_top(env, 1).to_bool() && env_top(env, 0).to_bool();
                env_top(env, 1).set_bool(b);
                env_drop(env, 1);
                break;
            }
            case 0x11: {
                bool b = env_top(env, 1).to_bool() || env_top(env, 0).to_bool();
                env_top(env, 1).set_bool(b);
                env_drop(env, 1);
                break;
            }
            case 0x12:
                env_top(env, 0).set_bool(!env_top(env, 0).to_bool());
                break;
            case 0x13: {
                const tu_string &s1 = *env_top(env, 1).to_tu_string();
                const tu_string &s0 = *env_top(env, 0).to_tu_string();
                env_top(env, 1).set_bool(std::strcmp(tu_cstr(s1), tu_cstr(s0)) == 0);
                env_drop(env, 1);
                break;
            }
            case 0x14: {
                const tu_string &s = *env_top(env, 0).to_tu_string();
                env_top(env, 0).set_double(static_cast<double>(tu_string::utf8_char_count(tu_cstr(s), tu_len(s))));
                break;
            }
            case 0x15: {
                int size = to_int(env_top(env, 0));
                int base = to_int(env_top(env, 1)) - 1;
                const tu_string &str = *env_top(env, 2).to_tu_string();
                int len = tu_len(str);
                if (base < 0) base = 0;
                if (base > len) base = len;
                if (size > len - base) size = len - base;
                last_varname = tu_cstr(str) + base;
                last_varname.resize(size);
                env_drop(env, 2);
                env_top(env, 0).set_tu_string(last_varname);
                break;
            }
            case 0x17:
                if (env_size(env) > 0) env_drop(env, 1);
                break;
            case 0x18:
                env_top(env, 0).set_double(static_cast<double>(static_cast<int>(std::floor(env_top(env, 0).to_number()))));
                break;
            case 0x1C: {
                const tu_string &var_string = *env_top(env, 0).to_tu_string();
                as_value variable = env->get_variable(var_string, with_stack, NULL);
                env_top(env, 0) = variable;
                break;
            }
            case 0x1D:
                env->set_variable(*env_top(env, 1).to_tu_string(), env_top(env, 0), with_stack);
                env_drop(env, 2);
                break;
            case 0x20:
                env->set_target(env_top(env, 0), original_target);
                env_drop(env, 1);
                break;
            case 0x21:
                last_varname = *env_top(env, 1).to_tu_string();
                last_varname += *env_top(env, 0).to_tu_string();
                env_drop(env, 1);
                env_top(env, 0).set_tu_string(last_varname);
                break;
            case 0x22: {
                as_object *target = env->find_target(env_top(env, 1));
                if (target && target->is(1)) {
                    env_top(env, 1) = get_property(target, to_int(env_top(env, 0)));
                } else {
                    env_top(env, 1) = as_value();
                }
                env_drop(env, 1);
                break;
            }
            case 0x23: {
                as_object *target = env->find_target(env_top(env, 2));
                if (target && target->is(1)) {
                    set_property(target, to_int(env_top(env, 1)), env_top(env, 0));
                }
                env_drop(env, 3);
                break;
            }
            case 0x24: {
                as_object *obj = env_top(env, 2).to_object();
                character *target = (obj && obj->is(1)) ? static_cast<character *>(obj) : NULL;
                if (!target) {
                    const tu_string &name = env_top(env, 2).to_string(last_varname);
                    as_value val = env->get_variable(name, with_stack, NULL);
                    as_object *vobj = val.to_object();
                    target = (vobj && vobj->is(1)) ? static_cast<character *>(vobj) : NULL;
                }
                if (target) {
                    target->clone_display_object(env_top(env, 1).to_string(last_varname), to_int(env_top(env, 0)));
                }
                env_drop(env, 3);
                break;
            }
            case 0x25: {
                as_object *target = env->find_target(env_top(env, 0));
                if (target && target->is(1)) {
                    character *ch = static_cast<character *>(target);
                    character *parent = ch->m_smart_ptr_proxy.get_ptr();
                    if (parent && parent->is(2)) {
                        parent->remove_display_object(ch);
                    }
                }
                env_drop(env, 1);
                break;
            }
            case 0x26: {
                fn_call call = make_fn_call(&env_top(env, 0), NULL, env, 1, env_top_index(env));
                as_global_trace(call);
                env_drop(env, 1);
                break;
            }
            case 0x27: {
                character::drag_state st;
                memset(&st, 0, sizeof(st));
                as_object *found = env->find_target(env_top(env, 0));
                character *targetChar = (found && found->is(1)) ? static_cast<character *>(found) : NULL;
                if (!targetChar) {
                    log_error("error: start_drag of invalid target '%s'.\n", env_top(env, 0).to_string());
                }
                st.m_character = targetChar;
                st.m_unk_5 = env_top(env, 1).to_bool();
                bool hasBounds = env_top(env, 2).to_bool();
                if (hasBounds) {
                    float bx0 = to_float(env_top(env, 6)) * 20.0f;
                    float by0 = to_float(env_top(env, 5)) * 20.0f;
                    float bx1 = to_float(env_top(env, 4)) * 20.0f;
                    float by1 = to_float(env_top(env, 3)) * 20.0f;
                    if (bx1 < bx0) { float tmp = bx0; bx0 = bx1; bx1 = tmp; }
                    if (by1 < by0) { float tmp = by0; by0 = by1; by1 = tmp; }
                    st.m_unk_6 = true;
                    st.m_unk_8 = bx0;
                    st.m_unk_C = by0;
                    st.m_unk_10 = bx1;
                    st.m_unk_14 = by1;
                    env_drop(env, 4);
                }
                env_drop(env, 3);
                character *root_movie = env->get_target()->get_root_movie();
                if (root_movie && st.m_character) {
                    root_movie->set_drag_state(st);
                }
                break;
            }
            case 0x28: {
                character *targetChar = env->get_target();
                if (targetChar) {
                    targetChar->get_root_movie()->stop_drag();
                }
                break;
            }
            case 0x29: {
                const tu_string &s1 = *env_top(env, 1).to_tu_string();
                const tu_string &s0 = *env_top(env, 0).to_tu_string();
                env_top(env, 1).set_bool(std::strcmp(tu_cstr(s1), tu_cstr(s0)) < 0);
                env_drop(env, 1);
                break;
            }
            case 0x2A:
            case 0x2C:
            case 0x31:
            case 0x35:
            case 0x37:
            case 0x45:
                log_error("todo opcode: %02X\n", action_id);
                break;
            case 0x2B: {
                as_object *obj = env_top(env, 0).to_object();
                as_function *constructor = reinterpret_cast<as_function *>(env_top(env, 1).to_function());
                if (!obj || !obj->is_instance_of(constructor)) {
                    obj = NULL;
                }
                env_drop(env, 1);
                env_top(env, 0).set_as_object(obj);
                break;
            }
            case 0x30: {
                int max = to_int(env_top(env, 0));
                if (max < 1) max = 1;
                env_top(env, 0).set_double(static_cast<double>(tu_random::next_random() % max));
                break;
            }
            case 0x32:
                env_top(env, 0).set_double(static_cast<double>(static_cast<signed char>(tu_cstr(env_top(env, 0).to_string(last_varname))[0])));
                break;
            case 0x33: {
                char buf[2];
                buf[0] = static_cast<char>(to_int(env_top(env, 0)));
                buf[1] = 0;
                env_top(env, 0).set_string(buf);
                break;
            }
            case 0x34: {
                double t = static_cast<double>(tu_timer::get_ticks());
                env->m_as_value.push_back(t);
                break;
            }
            case 0x3A: {
                tu_string varname(*env_top(env, 0).to_tu_string());
                as_object *obj = env_top(env, 1).to_object();
                env_drop(env, 1);
                bool ret = false;
                if (obj) {
                    as_value val;
                    if (obj->get_member(*reinterpret_cast<const tu_stringi *>(&varname), &val)) {
                        obj->set_member(*reinterpret_cast<const tu_stringi *>(&varname), as_value());
                        ret = true;
                    }
                }
                env_top(env, 0).set_bool(ret);
                break;
            }
            case 0x3B: {
                tu_string varname(*env_top(env, 0).to_tu_string());
                as_value obj = env->get_variable_raw(varname, with_stack, NULL);
                if (obj.m_unk_1 != 0) {
                    obj.drop_refs();
                    obj.m_unk_1 = 0;
                    int local_index = env->find_local(varname, true);
                    if (local_index >= 0) {
                        env->m_unk_54[local_index].m_as_value.drop_refs();
                        env->m_unk_54[local_index].m_as_value.m_unk_1 = 0;
                        env_top(env, 0).set_bool(true);
                        break;
                    }
                    as_value val;
                    if (env->get_member(*reinterpret_cast<const tu_stringi *>(&varname), &val)) {
                        env->set_member(*reinterpret_cast<const tu_stringi *>(&varname), obj);
                        env_top(env, 0).set_bool(true);
                        break;
                    }
                }
                env_top(env, 0).set_bool(false);
                break;
            }
            case 0x3C:
                env->set_local(*env_top(env, 1).to_tu_string(), env_top(env, 0));
                env_drop(env, 2);
                break;
            case 0x3D: {
                as_value function;
                smart_ptr<character> save_target;
                int save_with_index = -1;
                if (env_top(env, 0).is_string()) {
                    const tu_string &fn_name = *env_top(env, 0).to_tu_string();
                    function = env->get_variable(fn_name, with_stack, &save_with_index);
                    if (save_with_index != -1) {
                        save_target = env->get_target();
                        as_object *wobj = static_cast<as_object *>(with_stack[save_with_index].m_ref_counted);
                        if (wobj && wobj->is(1)) {
                            env->set_target(static_cast<character *>(wobj));
                        }
                    }
                    if (function.is_object()) {
                        as_object *obj = function.to_object();
                        if (obj) {
                            if (obj->get_ctor(&function) && std::strcmp(tu_cstr(fn_name), "super") == 0) {
                                as_value super_this(obj);
                                obj->create_proto(function);
                            }
                        }
                    }
                    if (!function.is_function()) {
                        log_error("error in call_function: '%s' is not a function\n", tu_cstr(fn_name));
                    }
                } else {
                    function = env_top(env, 0);
                }
                int nargs = to_int(env_top(env, 1));
                as_value result = ::gameswf::call_method(function, env, as_value(), nargs, env_top_index(env) - 2, "???");
                env_drop(env, nargs + 1);
                env_top(env, 0) = result;
                if (save_target.get_ptr()) {
                    env->set_target(save_target.get_ptr());
                }
                break;
            }
            case 0x3E:
                if (retval) *retval = env_top(env, 0);
                env_drop(env, 1);
                pc = stop_pc;
                break;
            case 0x3F: {
                as_value result;
                double y = env->pop().to_number();
                double x = env->pop().to_number();
                if (y != 0.0) result.set_double(std::fmod(x, y));
                env->push(result);
                break;
            }
            case 0x40: {
                as_value classname = env->pop();
                int nargs = to_int(env->pop());
                const tu_string &cname = classname.to_string(last_varname);
                as_value constructor = env->get_variable(cname, with_stack, NULL);
                as_value new_obj;
                as_object *ctor_obj = constructor.to_object();
                if (ctor_obj && ctor_obj->is(5)) {
                    fn_call call = make_fn_call(&new_obj, NULL, env, nargs, env_top_index(env));
                    (*static_cast<as_function *>(ctor_obj))(call);
                } else if (ctor_obj && ctor_obj->is(6)) {
                    smart_ptr<as_object> new_obj_ptr(new (static_cast<swf::MemHint>(0)) as_object(env_player(env)));
                    as_object *proto = new_obj_ptr->create_proto(constructor);
                    proto->m_unk_20 = new_obj_ptr.get_ptr();
                    ::gameswf::call_method(constructor, env, as_value(new_obj_ptr.get_ptr()), nargs, env_top_index(env), "???");
                    new_obj_ptr->set_ctor(constructor);
                    new_obj.set_as_object(new_obj_ptr.get_ptr());
                } else {
                    array<as_value> params;
                    int first_arg = env_top_index(env);
                    for (int i = 0; i < nargs; ++i) {
                        params.push_back(env->m_as_value[first_arg - i]);
                    }
                    as_object *plugin = load_as_plugin(env_player(env), cname, params);
                    if (plugin) {
                        new_obj.set_as_object(plugin);
                    } else {
                        log_error("can't create object with unknown class '%s'\n", tu_cstr(cname));
                    }
                }
                env_drop(env, nargs);
                env->push(new_obj);
                break;
            }
            case 0x41:
                env->declare_local(*env_top(env, 0).to_tu_string());
                env_drop(env, 1);
                break;
            case 0x42: {
                as_value result;
                fn_call call = make_fn_call(&result, NULL, env, -1, -1);
                as_global_array_ctor(call);
                env->push(result);
                break;
            }
            case 0x43: {
                int n = to_int(env->pop());
                as_object *obj = new (static_cast<swf::MemHint>(0)) as_object(env_player(env));
                for (int i = 0; i < n; ++i) {
                    obj->set_member(*reinterpret_cast<const tu_stringi *>(env_top(env, 1).to_tu_string()), env_top(env, 0));
                    env_drop(env, 2);
                }
                env->m_as_value.push_back(obj);
                break;
            }
            case 0x44:
                env_top(env, 0).set_string(env_top(env, 0)._typeof());
                break;
            case 0x46: {
                as_value variable = env->get_variable(*env_top(env, 0).to_tu_string(), with_stack, NULL);
                enumerate(env, variable.to_object());
                env_drop(env, 1);
                break;
            }
            case 0x47:
                if (env_top(env, 0).is_string() || env_top(env, 1).is_string()) {
                    tu_string str;
                    str = env_top(env, 1).to_string(last_varname);
                    str += env_top(env, 0).to_string(last_varname);
                    env_top(env, 1).set_tu_string(str);
                } else {
                    env_top(env, 1) += env_top(env, 0).to_number();
                }
                env_drop(env, 1);
                break;
            case 0x48:
                if (env_top(env, 1).is_string()) {
                    const tu_string &s1 = *env_top(env, 1).to_tu_string();
                    const tu_string &s0 = *env_top(env, 0).to_tu_string();
                    env_top(env, 1).set_bool(std::strcmp(tu_cstr(s1), tu_cstr(s0)) < 0);
                } else {
                    env_top(env, 1).set_bool(env_top(env, 1).to_number() < env_top(env, 0).to_number());
                }
                env_drop(env, 1);
                break;
            case 0x49: {
                bool eq = (env_top(env, 1) == env_top(env, 0));
                env_top(env, 1).set_bool(eq);
                env_drop(env, 1);
                break;
            }
            case 0x4A:
                env_top(env, 0).set_double(env_top(env, 0).to_number());
                break;
            case 0x4B:
                env_top(env, 0).set_tu_string(env_top(env, 0).to_string(last_varname));
                break;
            case 0x4C:
                env->push(env_top(env, 0));
                break;
            case 0x4D: {
                as_value temp = env_top(env, 1);
                env_top(env, 1) = env_top(env, 0);
                env_top(env, 0) = temp;
                break;
            }
            case 0x4E: {
                smart_ptr<as_object> obj(env_top(env, 1).to_object());
                if (!obj.get_ptr()) {
                    as_value val;
                    env_top(env, 1).get_member(*env_top(env, 0).to_tu_string(), &val);
                    if (val.m_unk_1 == 6) {
                        val.get_property(env_top(env, 1), &val);
                    }
                    env_top(env, 1) = val;
                } else {
                    last_varname = *env_top(env, 0).to_tu_string();
                    env_top(env, 1).drop_refs();
                    env_top(env, 1).m_unk_1 = 0;
                    bool found = false;
                    double key_num = env_top(env, 0).get_number();
                    if (env_top(env, 0).m_unk_1 == 2 && key_num == key_num) {
                        found = obj->get_member(to_int(env_top(env, 0)), &env_top(env, 1));
                    } else {
                        found = obj->get_member(*reinterpret_cast<const tu_stringi *>(env_top(env, 0).to_tu_string()), &env_top(env, 1));
                    }
                    if (!found) {
                        as_value val;
                        tu_string resolveKey("__resolve");
                        if (obj->get_member(*reinterpret_cast<const tu_stringi *>(&resolveKey), &val)) {
                            as_object *resObj = val.to_object();
                            if (resObj && resObj->is(6)) {
                                as_function *resolve = static_cast<as_function *>(resObj);
                                fn_call call = make_fn_call(&val, obj.get_ptr(), env, 1, env_top_index(env));
                                (*resolve)(call);
                                env_top(env, 1) = val;
                            }
                        }
                    }
                }
                env_drop(env, 1);
                break;
            }
            case 0x4F: {
                as_object *obj = env_top(env, 2).to_object();
                if (obj) {
                    double key_num = env_top(env, 1).get_number();
                    if (env_top(env, 1).m_unk_1 == 2 && key_num == key_num) {
                        obj->set_member(to_int(env_top(env, 1)), env_top(env, 0));
                    } else {
                        obj->set_member(*reinterpret_cast<const tu_stringi *>(env_top(env, 1).to_tu_string()), env_top(env, 0));
                    }
                }
                env_drop(env, 3);
                break;
            }
            case 0x50:
                env_top(env, 0) += 1.0;
                break;
            case 0x51:
                env_top(env, 0) -= 1.0;
                break;
            case 0x52: {
                int nargs = to_int(env_top(env, 2));
                as_value result;
                tu_string method_name;
                if (env_top(env, 0).is_string()) {
                    method_name = env_top(env, 0).to_string(last_varname);
                }
                as_value func;
                if (env_top(env, 1).get_member(method_name, &func)) {
                    result = ::gameswf::call_method(func, env, env_top(env, 1), nargs, env_top_index(env) - 3, tu_cstr(method_name));
                } else if (std::strcmp(tu_cstr(method_name), "undefined") == 0 || tu_len(method_name) == 0) {
                    as_object *obj = env_top(env, 1).to_object();
                    if (obj && obj->m_unk_20.get_ptr()) {
                        as_value ctor;
                        if (obj->get_ctor(&ctor)) {
                            obj->create_proto(ctor);
                            result = ::gameswf::call_method(ctor, env, as_value(obj), nargs, env_top_index(env) - 3, tu_cstr(method_name));
                        }
                    } else {
                        log_error("error: call_method can't call constructor 0x%p.%s\n", env_top(env, 1).to_object(), tu_cstr(method_name));
                    }
                } else {
                    log_error("error: can't find method %s\n", tu_cstr(method_name));
                }
                env_drop(env, nargs + 2);
                env_top(env, 0) = result;
                break;
            }
            case 0x53: {
                as_value constructor = env->pop();
                as_object *obj = env->pop().to_object();
                int nargs = to_int(env->pop());
                smart_ptr<as_object> new_obj;
                as_object *ctor_obj = constructor.to_object();
                if (ctor_obj && ctor_obj->is(5)) {
                    new_obj = ::gameswf::call_method(constructor, env, as_value(), nargs, env_top_index(env), "???").to_object();
                } else if (ctor_obj && ctor_obj->is(6)) {
                    new_obj = new (static_cast<swf::MemHint>(0)) as_object(env_player(env));
                    as_object *proto = new_obj->create_proto(constructor);
                    proto->m_unk_20 = new_obj.get_ptr();
                    ::gameswf::call_method(constructor, env, as_value(new_obj.get_ptr()), nargs, env_top_index(env), "???");
                } else if (obj) {
                    as_value val;
                    if (obj->get_member(*reinterpret_cast<const tu_stringi *>(constructor.to_tu_string()), &val)) {
                        as_object *vobj = val.to_object();
                        if (vobj && vobj->is(6)) {
                            new_obj = new (static_cast<swf::MemHint>(0)) as_object(env_player(env));
                            as_object *proto = new_obj->create_proto(val);
                            proto->m_unk_20 = new_obj.get_ptr();
                            ::gameswf::call_method(val, env, as_value(new_obj.get_ptr()), nargs, env_top_index(env), "???");
                        } else if (vobj && vobj->is(5)) {
                            new_obj = ::gameswf::call_method(val, env, as_value(), nargs, env_top_index(env), "???").to_object();
                        }
                    }
                }
                env_drop(env, nargs);
                env->push(as_value(new_obj.get_ptr()));
                break;
            }
            case 0x54: {
                as_function *ctor = reinterpret_cast<as_function *>(env_top(env, 0).to_function());
                bool ret = env_top(env, 1).is_instance_of(ctor);
                env_top(env, 1).set_bool(ret);
                env_drop(env, 1);
                break;
            }
            case 0x55: {
                as_value var = env->pop();
                enumerate(env, var.to_object());
                break;
            }
            case 0x60:
                env_top(env, 1) &= to_int(env_top(env, 0));
                env_drop(env, 1);
                break;
            case 0x61:
                env_top(env, 1) |= to_int(env_top(env, 0));
                env_drop(env, 1);
                break;
            case 0x62:
                env_top(env, 1) ^= to_int(env_top(env, 0));
                env_drop(env, 1);
                break;
            case 0x63:
                env_top(env, 1).shl(to_int(env_top(env, 0)));
                env_drop(env, 1);
                break;
            case 0x64:
                env_top(env, 1).asr(to_int(env_top(env, 0)));
                env_drop(env, 1);
                break;
            case 0x65:
                env_top(env, 1).lsr(to_int(env_top(env, 0)));
                env_drop(env, 1);
                break;
            case 0x66: {
                bool eq = (env_top(env, 1) == env_top(env, 0));
                env_top(env, 1).set_bool(eq);
                env_drop(env, 1);
                break;
            }
            case 0x67:
                if (env_top(env, 1).is_string()) {
                    const tu_string &s1 = *env_top(env, 1).to_tu_string();
                    const tu_string &s0 = *env_top(env, 0).to_tu_string();
                    env_top(env, 1).set_bool(std::strcmp(tu_cstr(s1), tu_cstr(s0)) > 0);
                } else {
                    env_top(env, 1).set_bool(env_top(env, 1).to_number() > env_top(env, 0).to_number());
                }
                env_drop(env, 1);
                break;
            case 0x68: {
                const tu_string &s1 = *env_top(env, 1).to_tu_string();
                const tu_string &s0 = *env_top(env, 0).to_tu_string();
                env_top(env, 1).set_bool(std::strcmp(tu_cstr(s1), tu_cstr(s0)) > 0);
                env_drop(env, 1);
                break;
            }
            case 0x69: {
                as_value &super = env_top(env, 0);
                as_value &sub = env_top(env, 1);
                as_value super_proto;
                tu_string protoKey("prototype");
                super.to_object()->get_member(*reinterpret_cast<const tu_stringi *>(&protoKey), &super_proto);
                as_object *new_proto = new (static_cast<swf::MemHint>(0)) as_object(env_player(env));
                new_proto->m_proto = super_proto.to_object();
                new_proto->set_ctor(super);
                sub.to_object()->set_member(*reinterpret_cast<const tu_stringi *>(&protoKey), as_value(new_proto));
                env_drop(env, 2);
                break;
            }
            }
            ++pc;
        } else {
            int length = code[pc + 1] | (code[pc + 2] << 8);
            int next_pc = pc + length + 3;

            switch (action_id) {
            default:
                break;

            case 0x81: {
                int frame = code[pc + 3] | (code[pc + 4] << 8);
                character *t = env->get_target();
                if (t) t->goto_frame(frame);
                break;
            }
            case 0x83: {
                const char *url = reinterpret_cast<const char *>(&code[pc + 3]);
                int url_len = static_cast<int>(std::strlen(url));
                const char *target = reinterpret_cast<const char *>(&code[pc + 3 + url_len + 1]);
                if (std::strncmp(url, "FSCommand:", 10) == 0) {
                    if (get_fscommand_callback()) {
                        character *mroot = env->get_target()->get_root_movie();
                        get_fscommand_callback()(mroot, url + 10, target);
                    }
                } else {
                    as_value tv;
                    tv.set_string(target);
                    env->load_file(url, tv);
                }
                break;
            }
            case 0x87: {
                int reg = code[pc + 3];
                if (is_function2) {
                    env_local_reg(env, reg) = env_top(env, 0);
                } else if (reg >= 0 && reg < 4) {
                    env->m_unk_10[reg] = env_top(env, 0);
                } else {
                    log_error("store_register[%d] -- register out of bounds!", reg);
                }
                break;
            }
            case 0x88:
                const_cast<action_buffer *>(this)->process_decl_dict(pc, next_pc, env_player(env));
                break;
            case 0x8B: {
                as_value val;
                val.set_string(reinterpret_cast<const char *>(&code[pc + 3]));
                env->set_target(val, original_target);
                break;
            }
            case 0x8C: {
                character *t = env->get_target();
                if (t) {
                    tu_string lbl(reinterpret_cast<const char *>(&code[pc + 3]));
                    t->goto_labeled_frame(*reinterpret_cast<const tu_stringi *>(&lbl));
                }
                break;
            }
            case 0x8D:
                env_drop(env, 1);
                break;
            case 0x8E: {
                int i = pc + 3;
                last_varname = reinterpret_cast<const char *>(&code[i]);
                tu_string &name = last_varname;
                i += tu_len(name) + 1;

                bool function_exists = false;
                if (tu_len(name) > 0) {
                    as_value value;
                    env->get_member(*reinterpret_cast<const tu_stringi *>(&name), &value);
                    as_object *obj = value.to_object();
                    if (obj && obj->is(6)) {
                        as_s_function *existing = static_cast<as_s_function *>(obj);
                        if (existing->m_action_buffer.m_membuf == m_membuf && existing->m_unk_58 == next_pc) {
                            function_exists = true;
                        }
                    }
                }

                if (!function_exists) {
                    as_s_function *func = new (static_cast<swf::MemHint>(0)) as_s_function(env_player(env), this, next_pc, with_stack);
                    func->m_unk_74 = env->get_target();
                    func->m_unk_70 = true;

                    int nargs = code[i] | (code[i + 1] << 8);
                    i += 2;
                    func->m_unk_71 = code[i] != 0;
                    i += 1;
                    func->m_unk_72 = static_cast<unsigned short>(code[i] | (code[i + 1] << 8));
                    i += 2;
                    for (int n = 0; n < nargs; ++n) {
                        int arg_reg = code[i++];
                        func->add_arg(arg_reg, reinterpret_cast<const char *>(&code[i]));
                        i += tu_len(func->m_unk_60.back().m_name) + 1;
                    }
                    int flen = code[i] | (code[i + 1] << 8);
                    i += 2;
                    func->m_unk_5C = flen;
                    next_pc += flen;

                    as_value fv(func);
                    if (tu_len(name) > 0) {
                        env->set_member(*reinterpret_cast<const tu_stringi *>(&name), fv);
                    } else {
                        env->push(fv);
                    }
                } else {
                    int nargs = code[i] | (code[i + 1] << 8);
                    i += 5;
                    for (int n = 0; n < nargs; ++n) {
                        ++i;
                        i += static_cast<int>(std::strlen(reinterpret_cast<const char *>(&code[i]))) + 1;
                    }
                    int flen = code[i] | (code[i + 1] << 8);
                    next_pc += flen;
                }
                break;
            }
            case 0x94:
                if (with_stack.size() < 8) {
                    int block_len = code[pc + 3] | (code[pc + 4] << 8);
                    with_stack_entry e;
                    e.m_ref_counted = env_top(env, 0).to_object();
                    e.m_unk_4 = next_pc + block_len;
                    with_stack.push_back(e);
                }
                env_drop(env, 1);
                break;
            case 0x96: {
                int i = pc;
                while (i - pc < length) {
                    int type = code[3 + i++];
                    switch (type) {
                    case 0: {
                        const char *str = reinterpret_cast<const char *>(&code[3 + i]);
                        int len = static_cast<int>(std::strlen(str));
                        if (len <= 0) {
                            tu_string tmp(str);
                            const tu_string *cached = env_player(env)->m_permanent_string_cache.get(tmp);
                            i += len + 1;
                            env->m_as_value.push_back(cached);
                            break;
                        }
                        int id = buffer.m_unk_14.size();
                        tu_string tmp(str);
                        const tu_string *cached = env_player(env)->m_permanent_string_cache.get(tmp);
                        buffer.m_unk_14.push_back(cached);
                        unsigned char *mcode = static_cast<unsigned char *>(buffer.m_unk_8);
                        mcode[i + 2] = 10;
                        mcode[i + 3] = static_cast<unsigned char>(id & 0xff);
                        mcode[i + 4] = static_cast<unsigned char>((id >> 8) & 0xff);
                        // fall through to case 10
                    }
                    case 10: {
                        int id = code[3 + i] | (code[4 + i] << 8);
                        const tu_string *cached = buffer.m_unk_14[id];
                        i += tu_len(*cached) + 1;
                        env->m_as_value.push_back(cached);
                        break;
                    }
                    case 1: {
                        float f;
                        std::memcpy(&f, &code[3 + i], 4);
                        i += 4;
                        env->m_as_value.push_back(f);
                        break;
                    }
                    case 2:
                        env->m_as_value.push_back(null_value);
                        break;
                    case 3:
                        env->m_as_value.push_back(undefined_value);
                        break;
                    case 4: {
                        int reg = code[3 + i++];
                        if (is_function2) {
                            env->push(env_local_reg(env, reg));
                        } else if (reg < 0 || reg >= 4) {
                            env->m_as_value.push_back(undefined_value);
                            log_error("push register[%d] -- register out of bounds!", reg);
                        } else {
                            env->push(env->m_unk_10[reg]);
                        }
                        break;
                    }
                    case 5: {
                        bool b = code[3 + i++] != 0;
                        env->m_as_value.push_back(b);
                        break;
                    }
                    case 6: {
                        union {
                            double d;
                            struct { unsigned int lo; unsigned int hi; } sub;
                        } u;
                        std::memcpy(&u.sub.hi, &code[3 + i], 4);
                        std::memcpy(&u.sub.lo, &code[3 + i + 4], 4);
                        i += 8;
                        env->m_as_value.push_back(u.d);
                        break;
                    }
                    case 7: {
                        int val = code[3 + i] | (code[3 + i + 1] << 8) | (code[3 + i + 2] << 16) | (code[3 + i + 3] << 24);
                        i += 4;
                        env->m_as_value.push_back(val);
                        break;
                    }
                    case 8: {
                        int id = code[3 + i++];
                        if (id < buffer.m_unk_14.size()) {
                            env->m_as_value.push_back(buffer.m_unk_14[id]);
                        } else {
                            log_error("error: dict_lookup(%d) is out of bounds!\n", id);
                            env->m_as_value.push_back(0);
                        }
                        break;
                    }
                    case 9: {
                        int id = code[3 + i] | (code[4 + i] << 8);
                        i += 2;
                        if (id < buffer.m_unk_14.size()) {
                            env->m_as_value.push_back(buffer.m_unk_14[id]);
                        } else {
                            log_error("error: dict_lookup(%d) is out of bounds!\n", id);
                            env->m_as_value.push_back(0);
                        }
                        break;
                    }
                    default:
                        break;
                    }
                }
                break;
            }
            case 0x99: {
                short offset = static_cast<short>(code[pc + 3] | (code[pc + 4] << 8));
                next_pc += offset;
                break;
            }
            case 0x9A: {
                const char *url = tu_cstr(env_top(env, 1).to_string(last_varname));
                if (std::strncmp(url, "FSCommand:", 10) == 0) {
                    if (get_fscommand_callback()) {
                        character *mroot = env->get_target()->get_root_movie();
                        get_fscommand_callback()(mroot, url + 10, tu_cstr(env_top(env, 0).to_string(last_varname)));
                    }
                } else {
                    env->load_file(url, env_top(env, 0));
                }
                env_drop(env, 2);
                break;
            }
            case 0x9B: {
                int i = pc + 3;
                last_varname = reinterpret_cast<const char *>(&code[i]);
                tu_string &name = last_varname;
                i += tu_len(name) + 1;

                bool function_exists = false;
                if (tu_len(name) > 0) {
                    as_value value;
                    env->get_member(*reinterpret_cast<const tu_stringi *>(&name), &value);
                    as_object *obj = value.to_object();
                    if (obj && obj->is(6)) {
                        as_s_function *existing = static_cast<as_s_function *>(obj);
                        if (existing->m_action_buffer.m_membuf == m_membuf && existing->m_unk_58 == next_pc) {
                            function_exists = true;
                        }
                    }
                }

                if (!function_exists) {
                    as_s_function *func = new (static_cast<swf::MemHint>(0)) as_s_function(env_player(env), this, next_pc, with_stack);
                    func->m_unk_74 = env->get_target();

                    int nargs = code[i] | (code[i + 1] << 8);
                    i += 2;
                    for (int n = 0; n < nargs; ++n) {
                        func->add_arg(0, reinterpret_cast<const char *>(&code[i]));
                        i += tu_len(func->m_unk_60.back().m_name) + 1;
                    }
                    int flen = code[i] | (code[i + 1] << 8);
                    func->m_unk_5C = flen;
                    next_pc += flen;

                    as_value fv(func);
                    if (tu_len(name) > 0) {
                        env->set_member(*reinterpret_cast<const tu_stringi *>(&name), fv);
                    } else {
                        env->push(fv);
                    }
                } else {
                    int nargs = code[i] | (code[i + 1] << 8);
                    i += 2;
                    for (int n = 0; n < nargs; ++n) {
                        i += static_cast<int>(std::strlen(reinterpret_cast<const char *>(&code[i]))) + 1;
                    }
                    int flen = code[i] | (code[i + 1] << 8);
                    next_pc += flen;
                }
                break;
            }
            case 0x9D: {
                short offset = static_cast<short>(code[pc + 3] | (code[pc + 4] << 8));
                bool test = env_top(env, 0).to_bool();
                env_drop(env, 1);
                if (test) {
                    next_pc += offset;
                    if (next_pc > stop_pc) {
                        log_error("branch to offset %d -- this section only runs to %d\n", next_pc, stop_pc);
                    }
                }
                break;
            }
            case 0x9E: {
                character *t = env->get_target();
                if (t) t->call_frame_actions(env_top(env, 0));
                env_drop(env, 1);
                break;
            }
            case 0x9F: {
                unsigned char play_flag = code[pc + 3];
                character::play_state state = static_cast<character::play_state>(play_flag ? 0 : 1);
                character *target = env->get_target();
                bool success = false;
                if (env_top(env, 0).is_string()) {
                    const tu_string &s = *env_top(env, 0).to_tu_string();
                    if (target->goto_labeled_frame(*reinterpret_cast<const tu_stringi *>(&s))) {
                        success = true;
                    } else {
                        double num = 0.0;
                        if (string_to_number(&num, env_top(env, 0).to_string())) {
                            target->goto_frame(static_cast<int>(num));
                            success = true;
                        }
                    }
                } else if (env_top(env, 0).m_unk_1 == 2) {
                    target->goto_frame(to_int(env_top(env, 0)));
                    success = true;
                }
                if (success) target->set_play_state(state);
                env_drop(env, 1);
                break;
            }
            }
            pc = next_pc;
        }
    }

    env->set_target(original_target);
}

} // namespace gameswf
