// Based on public-domain gameswf (r1714): gameswf_action.cpp

#include "gameswf/action_buffer.h"
#include "gameswf/as_c_function.h"
#include "gameswf/as_environment.h"
#include "gameswf/as_object.h"
#include "gameswf/as_s_function.h"
#include "gameswf/as_value.h"
#include "gameswf/cast_to.h"
#include "gameswf/character.h"
#include "gameswf/counted_buffer.h"
#include "gameswf/fn_call.h"
#include "gameswf/permanent_string_cache.h"
#include "gameswf/player.h"
#include "gameswf/smart_ptr.h"
#include "gameswf/sound_handler.h"
#include "gameswf/sprite_instance.h"
#include "gameswf/tu_string.h"
#include "gameswf/tu_stringi.h"
#include "gameswf/with_stack_entry.h"
#include "functions.h"
#include <cmath>
#include <cstring>

namespace gameswf {

namespace {

const int GLOBAL_REGISTER_COUNT = 4;
const int MAX_WITH_DEPTH = 8; // depends on the Flash version, could be 16

inline int imax(int a, int b) { if (a < b) return b; else return a; }
inline int imin(int a, int b) { if (a < b) return a; else return b; }
inline int iclamp(int i, int min, int max) { return imax(min, imin(i, max)); }

} // namespace

// Interprets a part of the actions of this buffer. The caller cleans up the local stack
// frame (it may have passed arguments in it). is_function2 selects the local registers
// instead of the global ones.
void action_buffer::execute(
    as_environment *env,
    int start_pc,
    int exec_bytes,
    as_value *retval,
    const array<with_stack_entry> &initial_with_stack,
    bool is_function2) const throw()
{
    array<with_stack_entry> with_stack(initial_with_stack);
    character *original_target = env->get_target();
    counted_buffer &buffer = *m_membuf;

    const as_value undefined_value;
    const as_value null_value(static_cast<as_object *>(NULL));

    // the last name that was looked up; most cases use it as buffer for text
    tu_string last_varname;

    int stop_pc = start_pc + exec_bytes;
    for (int pc = start_pc; pc < stop_pc; ) {
        // clean up "with" blocks that are over
        while (with_stack.size() > 0 && pc >= with_stack.back().m_unk_4)
            with_stack.resize(with_stack.size() - 1);

        int action_id = buffer[pc];
        if ((action_id & 0x80) == 0) {
            // simple action without data
            switch (action_id) {
            default:
                break;

            case 0x00: // end of actions
                return;

            case 0x04: // next frame
                env->get_target()->goto_frame(env->get_target()->get_current_frame() + 1);
                break;

            case 0x05: // previous frame
                env->get_target()->goto_frame(env->get_target()->get_current_frame() - 1);
                break;

            case 0x06: // play
                env->get_target()->set_play_state(static_cast<character::play_state>(0));
                break;

            case 0x07: // stop
                env->get_target()->set_play_state(static_cast<character::play_state>(1));
                break;

            case 0x08: // toggle quality
                log_error("todo opcode: %02X\n", action_id);
                break;

            case 0x09: { // stop sounds
                sound_handler *sound = get_sound_handler();
                if (sound != NULL)
                    sound->stop_all_sounds();
                break;
            }

            case 0x0A: // add
                env->top(1) += env->top(0).to_number();
                env->drop(1);
                break;

            case 0x0B: // subtract
                env->top(1) -= env->top(0).to_number();
                env->drop(1);
                break;

            case 0x0C: // multiply
                env->top(1) *= env->top(0).to_number();
                env->drop(1);
                break;

            case 0x0D: // divide
                env->top(1) /= env->top(0).to_number();
                env->drop(1);
                break;

            case 0x0E: // equal
                env->top(1).set_bool(env->top(1) == env->top(0));
                env->drop(1);
                break;

            case 0x0F: // less than
                env->top(1).set_bool(env->top(1) < env->top(0).to_number());
                env->drop(1);
                break;

            case 0x10: // logical and
                env->top(1).set_bool(env->top(1).to_bool() && env->top(0).to_bool());
                env->drop(1);
                break;

            case 0x11: // logical or
                env->top(1).set_bool(env->top(1).to_bool() || env->top(0).to_bool());
                env->drop(1);
                break;

            case 0x12: // logical not
                env->top(0).set_bool(!env->top(0).to_bool());
                break;

            case 0x13: // string equal
                env->top(1).set_bool(*env->top(1).to_tu_string() == *env->top(0).to_tu_string());
                env->drop(1);
                break;

            case 0x14: { // string length
                const tu_string &str = *env->top(0).to_tu_string();
                env->top(0).set_int(tu_string::utf8_char_count(str.c_str(), str.length()));
                break;
            }

            case 0x15: { // substring
                int size = env->top(0).to_int();
                int base = env->top(1).to_int() - 1; // the script counts from 1
                const tu_string &str = *env->top(2).to_tu_string();

                int str_len = str.length();
                base = iclamp(base, 0, str_len);
                last_varname = str.c_str() + base;
                size = imin(str_len - base, size);
                last_varname.resize(size);

                env->drop(2);
                env->top(0).set_tu_string(last_varname);
                break;
            }

            case 0x17: // pop
                if (env->m_as_value.size() > 0)
                    env->drop(1);
                break;

            case 0x18: // int
                env->top(0).set_int(static_cast<int>(std::floor(env->top(0).to_number())));
                break;

            case 0x1C: { // get variable
                as_value variable = env->get_variable(*env->top(0).to_tu_string(), with_stack, NULL);
                env->top(0) = variable;
                break;
            }

            case 0x1D: // set variable
                env->set_variable(*env->top(1).to_tu_string(), env->top(0), with_stack);
                env->drop(2);
                break;

            case 0x20: // set target expression
                env->set_target(env->top(0), original_target);
                env->drop(1);
                break;

            case 0x21: // string concat
                last_varname = *env->top(1).to_tu_string();
                last_varname += *env->top(0).to_tu_string();
                env->drop(1);
                env->top(0).set_tu_string(last_varname);
                break;

            case 0x22: { // get property
                character *target = cast_to<character>(env->find_target(env->top(1)));
                if (target)
                    env->top(1) = get_property(target, env->top(0).to_int());
                else
                    env->top(1) = undefined_value;
                env->drop(1);
                break;
            }

            case 0x23: { // set property
                character *target = cast_to<character>(env->find_target(env->top(2)));
                if (target)
                    set_property(target, env->top(1).to_int(), env->top(0));
                env->drop(3);
                break;
            }

            case 0x24: { // duplicateMovieClip(target, newname, depth): the target is a clip or its name
                character *target = cast_to<character>(env->top(2).to_object());
                if (target == NULL) {
                    as_value val = env->get_variable(env->top(2).to_string(last_varname), with_stack, NULL);
                    target = cast_to<character>(val.to_object());
                }
                if (target)
                    target->clone_display_object(env->top(1).to_string(last_varname), env->top(0).to_int());
                env->drop(3);
                break;
            }

            case 0x25: { // remove clip
                character *target = cast_to<character>(env->find_target(env->top(0)));
                if (target) {
                    sprite_instance *parent = cast_to<sprite_instance>(target->m_smart_ptr_proxy.get_ptr());
                    if (parent)
                        parent->remove_display_object(target);
                }
                env->drop(1);
                break;
            }

            case 0x26: // trace
                as_global_trace(fn_call(&env->top(0), undefined_value, env, 1, env->get_top_index(), "trace"));
                env->drop(1);
                break;

            case 0x27: { // start to drag a clip
                character::drag_state state;

                state.m_character = cast_to<character>(env->find_target(env->top(0)));
                if (state.m_character == NULL)
                    log_error("error: start_drag of invalid target '%s'.\n", env->top(0).to_string());

                state.m_unk_5 = env->top(1).to_bool();
                state.m_unk_6 = env->top(2).to_bool();
                if (state.m_unk_6) {
                    state.m_unk_8 = env->top(6).to_float();
                    state.m_unk_C = env->top(5).to_float();
                    state.m_unk_10 = env->top(4).to_float();
                    state.m_unk_14 = env->top(3).to_float();
                    env->drop(4);
                }
                env->drop(3);

                character *root_movie = env->get_target()->get_root_movie();
                if (root_movie && state.m_character)
                    root_movie->set_drag_state(state);
                break;
            }

            case 0x28: // stop to drag
                env->get_target()->get_root_movie()->stop_drag();
                break;

            case 0x29: // string less than
                env->top(1).set_bool(*env->top(1).to_tu_string() < *env->top(0).to_tu_string());
                break;

            case 0x2A: // throw
                log_error("todo opcode: %02X\n", action_id);
                break;

            case 0x2B: { // cast object: the object when it is an instance of the constructor
                as_object *obj = env->top(0).to_object();
                as_function *constructor = env->top(1).to_function();
                if ((obj && obj->is_instance_of(constructor)) == false)
                    obj = NULL;
                env->drop(1);
                env->top(0).set_as_object(obj);
                break;
            }

            case 0x2C: // implements
                log_error("todo opcode: %02X\n", action_id);
                break;

            case 0x30: { // random
                int max = env->top(0).to_int();
                if (max < 1)
                    max = 1;
                env->top(0).set_int(tu_random::next_random() % max);
                break;
            }

            case 0x31: // mb length
                log_error("todo opcode: %02X\n", action_id);
                break;

            case 0x32: // ord: code of the first character
                env->top(0).set_int(env->top(0).to_string(last_varname).c_str()[0]);
                break;

            case 0x33: { // chr
                char text[2];
                text[0] = env->top(0).to_int();
                text[1] = 0;
                env->top(0).set_string(text);
                break;
            }

            case 0x34: // milliseconds since the start
                env->push(static_cast<double>(tu_timer::get_ticks() - env->get_player()->m_unk_3C));
                break;

            case 0x35: // mb substring
                log_error("todo opcode: %02X\n", action_id);
                break;

            case 0x37: // mb chr
                log_error("todo opcode: %02X\n", action_id);
                break;

            case 0x3A: { // delete
                last_varname = *env->top(0).to_tu_string();
                as_object *obj = env->top(1).to_object();
                env->drop(1);

                bool deleted = false;
                if (obj) {
                    as_value val;
                    if (obj->get_member(last_varname.to_tu_stringi(), &val)) {
                        obj->set_member(last_varname.to_tu_stringi(), undefined_value);
                        deleted = true;
                    }
                }
                env->top(0).set_bool(deleted);
                break;
            }

            case 0x3B: { // delete2
                tu_string varname(*env->top(0).to_tu_string());
                as_value obj = env->get_variable_raw(varname, with_stack, NULL);

                if (obj.is_undefined() == false) {
                    obj.set_undefined();

                    int local_index = env->find_local(varname, true);
                    if (local_index >= 0) {
                        env->m_unk_54[local_index].m_as_value.set_undefined();
                        env->top(0).set_bool(true);
                        break;
                    } else {
                        as_value val;
                        if (env->get_member(varname.to_tu_stringi(), &val)) {
                            env->set_member(varname.to_tu_stringi(), obj);
                            env->top(0).set_bool(true);
                            break;
                        }
                    }
                }

                env->top(0).set_bool(false);
                break;
            }

            case 0x3C: // set local
                env->set_local(*env->top(1).to_tu_string(), env->top(0));
                env->drop(2);
                break;

            case 0x3D: { // call function
                smart_ptr<character> save_target;
                as_value function;
                as_value this_value = null_value;
                const char *name;

                if (env->top(0).is_string()) {
                    const tu_string &function_name = *env->top(0).to_tu_string();
                    name = function_name.c_str();

                    int with_stack_index = -1;
                    function = env->get_variable(function_name, with_stack, &with_stack_index);
                    if (with_stack_index != -1) {
                        // the function was found in a "with" block: that object is the target during the call
                        save_target = env->get_target();
                        character *with_target = cast_to<character>(with_stack[with_stack_index].m_ref_counted.get_ptr());
                        if (with_target)
                            env->set_target(with_target);
                    }

                    // constructor of the base class, Flash 6
                    if (function.is_object()) {
                        as_object *obj = function.to_object();
                        if (obj && obj->get_ctor(&function) && function_name == "super") {
                            this_value = as_value(obj);
                            obj->create_proto(function);
                        }
                    }

                    if (function.is_function() == false)
                        log_error("error in call_function: '%s' is not a function\n", function_name.c_str());
                } else {
                    function = env->top(0);
                    name = "?";
                }

                int nargs = env->top(1).to_int();
                as_value result = call_method(function, env, this_value, nargs, env->get_top_index() - 2, name);
                env->drop(nargs + 1);
                env->top(0) = result;

                if (save_target != NULL)
                    env->set_target(save_target.get_ptr());
                break;
            }

            case 0x3E: // return
                if (retval)
                    *retval = env->top(0);
                env->drop(1);
                pc = stop_pc; // skip the rest of this buffer
                break;

            case 0x3F: { // modulo
                as_value result;
                double y = env->pop().to_number();
                double x = env->pop().to_number();
                if (y != 0)
                    result.set_double(std::fmod(x, y));
                env->push(result);
                break;
            }

            case 0x40: { // new
                as_value classname = env->pop();
                int nargs = env->pop().to_int();
                const tu_string &name = classname.to_string(last_varname);
                as_value constructor = env->get_variable(name, with_stack, NULL);
                as_value new_obj;

                if (as_c_function *c_constructor = cast_to<as_c_function>(constructor.to_object())) {
                    // a C function makes the object itself
                    (*c_constructor)(fn_call(&new_obj, null_value, env, nargs, env->get_top_index(), "new"));
                } else if (as_s_function *s_constructor = cast_to<as_s_function>(constructor.to_object())) {
                    smart_ptr<as_object> new_obj_ptr = new (static_cast<swf::MemHint>(0)) as_object(env->get_player());
                    as_object *proto = new_obj_ptr->create_proto(as_value(s_constructor));
                    proto->m_unk_20 = new_obj_ptr.get_ptr();
                    call_method(as_value(s_constructor), env, new_obj_ptr.get_ptr(), nargs, env->get_top_index(), name.c_str());
                    new_obj_ptr->set_ctor(as_value(s_constructor));
                    new_obj.set_as_object(new_obj_ptr.get_ptr());
                } else {
                    // maybe a class of a shared library
                    array<as_value> params;
                    int first_arg_bottom_index = env->get_top_index();
                    for (int i = 0; i < nargs; i++)
                        params.push_back(env->bottom(first_arg_bottom_index - i));

                    as_object *plugin = load_as_plugin(env->get_player(), *classname.to_tu_string(), params);
                    if (plugin)
                        new_obj.set_as_object(plugin);
                    else
                        log_error("can't create object with unknown class '%s'\n", classname.to_tu_string()->c_str());
                }

                if (new_obj.to_object())
                    env->get_player()->set_alive(new_obj.to_object());

                env->drop(nargs);
                env->push(new_obj);
                break;
            }

            case 0x41: // declare local
                env->declare_local(*env->top(0).to_tu_string());
                env->drop(1);
                break;

            case 0x42: { // init array
                as_value result;
                as_global_array_ctor(fn_call(&result, null_value, env, -1, -1, "array"));
                env->push(result);
                break;
            }

            case 0x43: { // declare object: a count and that many pairs of name and value
                int count = env->pop().to_int();
                as_object *obj = new (static_cast<swf::MemHint>(0)) as_object(env->get_player());
                for (int i = 0; i < count; i++) {
                    obj->set_member(env->top(1).to_tu_string()->to_tu_stringi(), env->top(0));
                    env->drop(2);
                }
                env->push(obj);
                break;
            }

            case 0x44: // type of
                env->top(0).set_string(env->top(0)._typeof());
                break;

            case 0x45: // get target
                log_error("todo opcode: %02X\n", action_id);
                break;

            case 0x46: { // enumerate
                as_value variable = env->get_variable(*env->top(0).to_tu_string(), with_stack, NULL);
                enumerate(env, variable.to_object());
                env->drop(1);
                break;
            }

            case 0x47: // add (typed)
                if (env->top(0).is_string() || env->top(1).is_string()) {
                    tu_string str;
                    str = env->top(1).to_string(last_varname);
                    str += env->top(0).to_string(last_varname);
                    env->top(1).set_tu_string(str);
                } else {
                    env->top(1) += env->top(0).to_number();
                }
                env->drop(1);
                break;

            case 0x48: // less than (typed)
                if (env->top(1).is_string())
                    env->top(1).set_bool(*env->top(1).to_tu_string() < *env->top(0).to_tu_string());
                else
                    env->top(1).set_bool(env->top(1) < env->top(0).to_number());
                env->drop(1);
                break;

            case 0x49: // equal (typed)
                env->top(1).set_bool(env->top(1) == env->top(0));
                env->drop(1);
                break;

            case 0x4A: // to number
                env->top(0).set_double(env->top(0).to_number());
                break;

            case 0x4B: // to string
                env->top(0).set_tu_string(env->top(0).to_string(last_varname));
                break;

            case 0x4C: { // dup
                as_value val = env->top(0);
                env->push(val);
                break;
            }

            case 0x4D: { // swap
                as_value temp = env->top(1);
                env->top(1) = env->top(0);
                env->top(0) = temp;
                break;
            }

            case 0x4E: { // get member
                as_object *obj = env->top(1).to_object();
                if (obj == NULL) {
                    // property or method of a primitive type, like String.length
                    as_value val;
                    env->top(1).get_member(*env->top(0).to_tu_string(), &val);
                    if (val.is_property())
                        val.get_property(env->top(1), &val);
                    env->top(1) = val;
                } else {
                    env->top(1).set_undefined();
                    const as_value &index = env->top(0);
                    if (index.is_number()) {
                        obj->get_member(index.to_int(), &env->top(1));
                    } else if (obj->get_member(index.to_string(last_varname).to_tu_stringi(), &env->top(1)) == false) {
                        as_value val;
                        if (obj->get_member("__resolve", &val)) {
                            as_function *resolve = cast_to<as_function>(val.to_object());
                            if (resolve) {
                                (*resolve)(fn_call(&val, obj, env, 1, env->get_top_index(), "__resolve"));
                                env->top(1) = val;
                            }
                        }
                    }
                }
                env->drop(1);
                break;
            }

            case 0x4F: { // set member
                as_object *obj = env->top(2).to_object();
                if (obj) {
                    const as_value &index = env->top(1);
                    if (index.is_number())
                        obj->set_member(index.to_int(), env->top(0));
                    else
                        obj->set_member(index.to_tu_string()->to_tu_stringi(), env->top(0));
                }
                env->drop(3);
                break;
            }

            case 0x50: // increment
                env->top(0) += 1;
                break;

            case 0x51: // decrement
                env->top(0) -= 1;
                break;

            case 0x52: { // call method
                int nargs = env->top(2).to_int();
                const as_value &method = env->top(0);
                as_value result;
                tu_string method_name(method.is_string() ? tu_string(method.to_string(last_varname)) : tu_string());
                as_value func;

                if (env->top(1).get_member(method_name, &func)) {
                    result = call_method(func, env, env->top(1), nargs, env->get_top_index() - 3, method_name.c_str());
                } else if (method.is_undefined() || method_name.length() == 0) {
                    // the object itself is called
                    as_object *obj = env->top(1).to_object();
                    if (obj->is(class_id<as_function>::value)) {
                        result = call_method(env->top(1), env, obj, nargs, env->get_top_index() - 3, method_name.c_str());
                    } else if (obj->m_unk_20 != NULL) {
                        as_value constructor;
                        if (obj->get_ctor(&constructor)) {
                            obj->create_proto(constructor);
                            result = call_method(constructor, env, obj, nargs, env->get_top_index() - 3, method_name.c_str());
                        }
                    } else {
                        log_error("error: call_method can't call constructor 0x%p.%s\n", env->top(1).to_object(), method_name.c_str());
                    }
                } else {
                    log_error("error: can't find method %s\n", method_name.c_str());
                }

                env->drop(nargs + 2);
                env->top(0) = result;
                break;
            }

            case 0x53: { // new method
                as_value constructor = env->pop();
                as_object *obj = env->pop().to_object();
                int nargs = env->pop().to_int();
                smart_ptr<as_object> new_obj;

                if (cast_to<as_c_function>(constructor.to_object())) {
                    new_obj = call_method(constructor, env, null_value, nargs, env->get_top_index(), "???").to_object();
                } else if (cast_to<as_s_function>(constructor.to_object())) {
                    new_obj = new (static_cast<swf::MemHint>(0)) as_object(env->get_player());
                    as_object *proto = new_obj->create_proto(constructor);
                    proto->m_unk_20 = new_obj.get_ptr();
                    call_method(constructor, env, new_obj.get_ptr(), nargs, env->get_top_index(), "???");
                } else {
                    as_value val;
                    if (obj && obj->get_member(constructor.to_tu_string()->to_tu_stringi(), &val)) {
                        if (as_s_function *s_function = cast_to<as_s_function>(val.to_object())) {
                            new_obj = new (static_cast<swf::MemHint>(0)) as_object(env->get_player());
                            as_object *proto = new_obj->create_proto(as_value(s_function));
                            proto->m_unk_20 = new_obj.get_ptr();
                            call_method(as_value(s_function), env, new_obj.get_ptr(), nargs, env->get_top_index(), "???");
                        } else if (as_c_function *c_function = cast_to<as_c_function>(val.to_object())) {
                            new_obj = call_method(static_cast<as_object *>(c_function), env, null_value, nargs, env->get_top_index(), "???").to_object();
                        }
                    }
                }

                env->get_player()->set_alive(new_obj.get_ptr());
                env->drop(nargs);
                env->push(new_obj.get_ptr());
                break;
            }

            case 0x54: { // instance of
                bool is_instance = env->top(1).is_instance_of(env->top(0).to_function());
                env->top(1).set_bool(is_instance);
                env->drop(1);
                break;
            }

            case 0x55: { // enumerate object
                as_value variable = env->pop();
                enumerate(env, variable.to_object());
                break;
            }

            case 0x60: // bitwise and
                env->top(1) &= env->top(0).to_int();
                env->drop(1);
                break;

            case 0x61: // bitwise or
                env->top(1) |= env->top(0).to_int();
                env->drop(1);
                break;

            case 0x62: // bitwise xor
                env->top(1) ^= env->top(0).to_int();
                env->drop(1);
                break;

            case 0x63: // shift left
                env->top(1).shl(env->top(0).to_int());
                env->drop(1);
                break;

            case 0x64: // shift right (signed)
                env->top(1).asr(env->top(0).to_int());
                env->drop(1);
                break;

            case 0x65: // shift right (unsigned)
                env->top(1).lsr(env->top(0).to_int());
                env->drop(1);
                break;

            case 0x66: // strict equal
                env->top(1).set_bool(env->top(1) == env->top(0));
                env->drop(1);
                break;

            case 0x67: // greater than (typed)
                if (env->top(1).is_string())
                    env->top(1).set_bool(*env->top(1).to_tu_string() > *env->top(0).to_tu_string());
                else
                    env->top(1).set_bool(env->top(1).to_number() > env->top(0).to_number());
                env->drop(1);
                break;

            case 0x68: // string greater than
                env->top(1).set_bool(*env->top(1).to_tu_string() > *env->top(0).to_tu_string());
                env->drop(1);
                break;

            case 0x69: { // extends
                as_value &super = env->top(0);
                as_value &sub = env->top(1);

                as_value super_prototype;
                super.to_object()->get_member("prototype", &super_prototype);

                as_object *new_prototype = new (static_cast<swf::MemHint>(0)) as_object(env->get_player());
                new_prototype->m_proto = super_prototype.to_object();
                new_prototype->set_ctor(super);
                sub.to_object()->set_member("prototype", new_prototype);

                env->drop(2);
                break;
            }
            }
            pc++;
        } else {
            // action with data: two bytes with its length follow
            int length = buffer[pc + 1] | (buffer[pc + 2] << 8);
            int next_pc = pc + 3 + length;

            switch (action_id) {
            default:
                break;

            case 0x81: { // go to frame
                int frame = buffer[pc + 3] | (buffer[pc + 4] << 8);
                env->get_target()->goto_frame(frame);
                break;
            }

            case 0x83: { // get url
                const char *url = reinterpret_cast<const char *>(&buffer[pc + 3]);
                int url_len = static_cast<int>(std::strlen(url));
                const char *target = reinterpret_cast<const char *>(&buffer[pc + 3 + url_len + 1]);
                if (std::strncmp(url, "FSCommand:", 10) == 0) {
                    if (get_fscommand_callback())
                        (*get_fscommand_callback())(env->get_target()->get_root_movie(), url + 10, target);
                } else {
                    env->load_file(url, as_value(target));
                }
                break;
            }

            case 0x87: { // store register
                int reg = buffer[pc + 3];
                if (is_function2)
                    env->local_register(reg) = env->top(0);
                else if (reg >= 0 && reg < GLOBAL_REGISTER_COUNT)
                    env->m_unk_10[reg] = env->top(0);
                else
                    log_error("store_register[%d] -- register out of bounds!", reg);
                break;
            }

            case 0x88: // declare dictionary
                const_cast<action_buffer *>(this)->process_decl_dict(pc, next_pc, env->get_player());
                break;

            case 0x8B: { // set target
                as_value val(reinterpret_cast<const char *>(&buffer[pc + 3]));
                env->set_target(val, original_target);
                break;
            }

            case 0x8C: // go to labeled frame
                env->get_target()->goto_labeled_frame(reinterpret_cast<const char *>(&buffer[pc + 3]));
                break;

            case 0x8D: // wait for frame expression
                env->drop(1);
                break;

            case 0x8E: { // function2
                int i = pc;
                i += 3;

                last_varname = reinterpret_cast<const char *>(&buffer[i]);
                i += last_varname.length() + 1;

                // the same function may have been declared before
                bool function_exists = false;
                if (last_varname.length() > 0) {
                    as_value value;
                    as_s_function *existing_function;
                    if (env->get_member(last_varname.to_tu_stringi(), &value) && (existing_function = cast_to<as_s_function>(value.to_object()))) {
                        if (existing_function->m_action_buffer.m_membuf == m_membuf && existing_function->m_unk_58 == next_pc)
                            function_exists = true;
                    }
                }

                if (!function_exists) {
                    as_s_function *func = new (static_cast<swf::MemHint>(0)) as_s_function(env->get_player(), this, next_pc, with_stack);
                    func->m_unk_74 = env->get_target();
                    func->m_unk_70 = true;

                    int nargs = buffer[i] | (buffer[i + 1] << 8);
                    i += 2;
                    func->m_unk_71 = buffer[i];
                    i += 1;
                    unsigned short flags = buffer[i] | (buffer[i + 1] << 8);
                    i += 2;
                    func->m_unk_72 = flags;

                    for (int n = 0; n < nargs; n++) {
                        int arg_register = buffer[i];
                        i++;
                        func->add_arg(arg_register, reinterpret_cast<const char *>(&buffer[i]));
                        i += func->m_unk_60.back().m_name.length() + 1;
                    }

                    int code_length = buffer[i] | (buffer[i + 1] << 8);
                    i += 2;
                    func->m_unk_5C = code_length;
                    next_pc += code_length;

                    as_value function_value(func);
                    if (last_varname.length() > 0)
                        env->set_member(last_varname.to_tu_stringi(), function_value);
                    else
                        env->push(function_value);
                } else {
                    int nargs = buffer[i] | (buffer[i + 1] << 8);
                    i += 2;
                    i += 1; // register count
                    i += 2; // flags
                    for (int n = 0; n < nargs; n++) {
                        i++; // register
                        i += static_cast<int>(std::strlen(reinterpret_cast<const char *>(&buffer[i]))) + 1;
                    }
                    int code_length = buffer[i] | (buffer[i + 1] << 8);
                    i += 2;
                    next_pc += code_length;
                }
                break;
            }

            case 0x94: // with
                if (with_stack.size() < MAX_WITH_DEPTH) {
                    int block_length = buffer[pc + 3] | (buffer[pc + 4] << 8);
                    int block_end = next_pc + block_length;
                    as_object *with_obj = env->top(0).to_object();
                    with_stack.push_back(with_stack_entry(with_obj, block_end));
                }
                env->drop(1);
                break;

            case 0x96: { // push data
                int i = pc;
                while (i - pc < length) {
                    int type = buffer[3 + i];
                    i++;
                    switch (type) {
                    case 0: {
                        // text: it goes to the dictionary, and the code becomes a push of the entry (type 10)
                        const char *str = reinterpret_cast<const char *>(&buffer[3 + i]);
                        int str_len = static_cast<int>(std::strlen(str));
                        if (str_len <= 0) {
                            const tu_string *cached = env->get_player()->m_permanent_string_cache.get(str);
                            i += str_len + 1;
                            env->push(cached);
                            break;
                        }
                        int id = buffer.m_unk_14.size();
                        buffer.m_unk_14.push_back(env->get_player()->m_permanent_string_cache.get(str));
                        buffer[3 + i - 1] = 10;
                        buffer[3 + i] = id;
                        buffer[3 + i + 1] = id >> 8;
                    }
                    // fall through
                    case 10: {
                        int id = buffer[3 + i] | (buffer[4 + i] << 8);
                        const tu_string *str = buffer.m_unk_14[id];
                        i += str->length() + 1;
                        env->push(str);
                        break;
                    }
                    case 1: {
                        union {
                            float f;
                            unsigned int i;
                        } u;
                        memcpy(&u.i, &buffer[3 + i], 4);
                        i += 4;
                        env->push(u.f);
                        break;
                    }
                    case 2:
                        env->push(null_value);
                        break;
                    case 3:
                        env->push(undefined_value);
                        break;
                    case 4: {
                        int reg = buffer[3 + i];
                        i++;
                        if (is_function2) {
                            env->push(env->local_register(reg));
                        } else if (reg < 0 || reg >= GLOBAL_REGISTER_COUNT) {
                            env->push(undefined_value);
                            log_error("push register[%d] -- register out of bounds!\n", reg);
                        } else {
                            env->push(env->m_unk_10[reg]);
                        }
                        break;
                    }
                    case 5: {
                        bool value = buffer[3 + i] ? true : false;
                        i++;
                        env->push(value);
                        break;
                    }
                    case 6: {
                        // the two halves of the number are the wrong way round in the file
                        union {
                            double d;
                            struct {
                                unsigned int lo;
                                unsigned int hi;
                            } sub;
                        } u;
                        memcpy(&u.sub.hi, &buffer[3 + i], 4);
                        memcpy(&u.sub.lo, &buffer[3 + i + 4], 4);
                        i += 8;
                        env->push(u.d);
                        break;
                    }
                    case 7: {
                        int value = buffer[3 + i] | (buffer[3 + i + 1] << 8) | (buffer[3 + i + 2] << 16) | (buffer[3 + i + 3] << 24);
                        i += 4;
                        env->push(value);
                        break;
                    }
                    case 8: {
                        int id = buffer[3 + i];
                        i++;
                        if (id < buffer.m_unk_14.size()) {
                            env->push(buffer.m_unk_14[id]);
                        } else {
                            log_error("error: dict_lookup(%d) is out of bounds!\n", id);
                            env->push(0);
                        }
                        break;
                    }
                    case 9: {
                        int id = buffer[3 + i] | (buffer[4 + i] << 8);
                        i += 2;
                        if (id < buffer.m_unk_14.size()) {
                            env->push(buffer.m_unk_14[id]);
                        } else {
                            log_error("error: dict_lookup(%d) is out of bounds!\n", id);
                            env->push(0);
                        }
                        break;
                    }
                    }
                }
                break;
            }

            case 0x99: { // branch always
                short offset = buffer[pc + 3] | (buffer[pc + 4] << 8);
                next_pc += offset;
                break;
            }

            case 0x9A: { // get url 2
                tu_string target_text;
                const char *target = env->top(0).to_string(target_text).c_str();
                const char *url = env->top(1).to_string(last_varname).c_str();
                if (std::strncmp(url, "FSCommand:", 10) == 0) {
                    if (get_fscommand_callback())
                        (*get_fscommand_callback())(env->get_target()->get_root_movie(), url + 10, target);
                } else {
                    env->load_file(url, env->top(0));
                }
                env->drop(2);
                break;
            }

            case 0x9B: { // declare function
                int i = pc;
                i += 3;

                last_varname = reinterpret_cast<const char *>(&buffer[i]);
                i += last_varname.length() + 1;

                bool function_exists = false;
                if (last_varname.length() > 0) {
                    as_value value;
                    as_s_function *existing_function;
                    if (env->get_member(last_varname.to_tu_stringi(), &value) && (existing_function = cast_to<as_s_function>(value.to_object()))) {
                        if (existing_function->m_action_buffer.m_membuf == m_membuf && existing_function->m_unk_58 == next_pc)
                            function_exists = true;
                    }
                }

                if (!function_exists) {
                    as_s_function *func = new (static_cast<swf::MemHint>(0)) as_s_function(env->get_player(), this, next_pc, with_stack);
                    func->m_unk_74 = env->get_target();

                    int nargs = buffer[i] | (buffer[i + 1] << 8);
                    i += 2;
                    for (int n = 0; n < nargs; n++) {
                        func->add_arg(0, reinterpret_cast<const char *>(&buffer[i]));
                        i += func->m_unk_60.back().m_name.length() + 1;
                    }

                    int code_length = buffer[i] | (buffer[i + 1] << 8);
                    i += 2;
                    func->m_unk_5C = code_length;
                    next_pc += code_length;

                    as_value function_value(func);
                    if (last_varname.length() > 0)
                        env->set_member(last_varname.to_tu_stringi(), function_value);
                    else
                        env->push(function_value);
                } else {
                    int nargs = buffer[i] | (buffer[i + 1] << 8);
                    i += 2;
                    for (int n = 0; n < nargs; n++)
                        i += static_cast<int>(std::strlen(reinterpret_cast<const char *>(&buffer[i]))) + 1;
                    int code_length = buffer[i] | (buffer[i + 1] << 8);
                    next_pc += code_length;
                }
                break;
            }

            case 0x9D: { // branch if true
                short offset = buffer[pc + 3] | (buffer[pc + 4] << 8);
                bool test = env->top(0).to_bool();
                env->drop(1);
                if (test) {
                    next_pc += offset;
                    if (next_pc > stop_pc)
                        log_error("branch to offset %d -- this section only runs to %d\n", next_pc, stop_pc);
                }
                break;
            }

            case 0x9E: // call frame
                env->get_target()->call_frame_actions(env->top(0));
                env->drop(1);
                break;

            case 0x9F: { // go to frame: a number or a label
                unsigned char play_flag = buffer[pc + 3];
                character::play_state state = static_cast<character::play_state>(play_flag ? 0 : 1);
                character *target = env->get_target();
                bool success = false;

                if (env->top(0).is_undefined()) {
                    // no frame, nothing to do
                } else if (env->top(0).is_string()) {
                    const tu_string &label = *env->top(0).to_tu_string();
                    if (target->goto_labeled_frame(label.to_tu_stringi())) {
                        success = true;
                    } else {
                        // no such label: maybe it is a number
                        double num;
                        if (string_to_number(&num, env->top(0).to_string())) {
                            target->goto_frame(static_cast<int>(num));
                            success = true;
                        }
                    }
                } else if (env->top(0).is_number()) {
                    int frame_number = env->top(0).to_int();
                    target->goto_frame(frame_number);
                    success = true;
                }

                if (success)
                    target->set_play_state(state);

                env->drop(1);
                break;
            }
            }
            pc = next_pc;
        }
    }

    env->set_target(original_target);
}

} // namespace gameswf
