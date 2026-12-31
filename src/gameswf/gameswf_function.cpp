// gameswf/gameswf_function.cpp
// Based on public-domain gameswf (r1714)
#include "functions.h"
#include "gameswf/action_buffer.h"
#include "gameswf/array.h"
#include "gameswf/as_array.h"
#include "gameswf/as_environment.h"
#include "gameswf/as_function.h"
#include "gameswf/as_object.h"
#include "gameswf/as_s_function.h"
#include "gameswf/as_value.h"
#include "gameswf/cast_to.h"
#include "gameswf/character.h"
#include "gameswf/fn_call.h"
#include "gameswf/player.h"
#include "gameswf/root.h"
#include "gameswf/tu_string.h"
#include "gameswf/weak_proxy.h"
#include "gameswf/weak_ptr.h"
#include "gameswf/with_stack_entry.h"

void *operator new(unsigned long, swf::MemHint);

namespace gameswf {

static inline int imin(int a, int b)
{
    return a < b ? a : b;
}

void as_s_function_call(const fn_call &fn)
{
    if (fn.m_unk_10 > 0) {
        as_object *properties = fn.m_as_object;
        if (properties->m_unk_20 != NULL) {
            as_object *func = properties->m_unk_20.get_ptr();
            if (func) {
                as_environment env(fn.m_as_environment->get_player());
                int nargs = fn.m_unk_10 - 1;
                for (int i = nargs - 1; i >= 0; --i) {
                    env.push(fn.arg(i + 1));
                }

                *fn.m_unk_0 = call_method(func, &env, fn.arg(0).to_object(), nargs, env.get_top_index(), "call");
            }
        }
    }
}

as_s_function::as_s_function(player *p, const action_buffer *ab, int start, const array<with_stack_entry> &with_stack)
    : as_function(p)
    , m_action_buffer()
    , m_unk_48(with_stack)
    , m_unk_58(start)
    , m_unk_5C(0)
    , m_unk_60()
    , m_unk_70(false)
    , m_unk_71(false)
    , m_unk_72(0)
    , m_unk_74()
{
    m_action_buffer = *ab;
    m_unk_20 = this;
    m_unk_38 = new (static_cast<swf::MemHint>(0)) as_object(p);
}

as_s_function::~as_s_function()
{
}

void as_s_function::operator()(const fn_call &fn)
{
    smart_ptr<as_object> keepTargetAlive = m_unk_74;

    as_environment *env = fn.m_as_environment;
    if (fn.m_as_object && fn.m_as_object->get_environment()) {
        env = fn.m_as_object->get_environment();
    }

    as_object *this_ptr = env->get_target();
    if (fn.m_as_object) {
        this_ptr = fn.m_as_object;
        if (this_ptr->m_unk_20.get_ptr()) {
            this_ptr = this_ptr->m_unk_20.get_ptr();
        }
    }

    if (m_unk_74.get_ptr()) {
        character *target = cast_to<character>(m_unk_74.get_ptr());
        if (target && target->is_alive()) {
            env = m_unk_74->get_environment();
        }
    }

    const int localStackTop = env->m_unk_54.size();
    env->add_frame_barrier();

    
    if (!m_unk_70) {
        int argsToPass = imin(fn.m_unk_10, m_unk_60.size());
        for (int i = 0; i < argsToPass; i++) {
            env->add_local(m_unk_60[i].m_name, fn.arg(i));
        }

        env->set_local("this", this_ptr);

        if (fn.m_as_object) {
            env->add_local("super", fn.m_as_object->get_proto());
        }
    } else {
        env->m_unk_40.resize(env->m_unk_40.size() + (m_unk_71 + 1));

        int argsToPass = imin(fn.m_unk_10, m_unk_60.size());
        for (int i = 0; i < argsToPass; i++) {
            if (m_unk_60[i].m_register == 0) {
                env->add_local(m_unk_60[i].m_name, fn.arg(i));
            } else {
                env->local_register(m_unk_60[i].m_register) = fn.arg(i);
            }
        }

        int currentReg = 1;
        if (m_unk_72 & 0x01) {
            env->local_register(currentReg) = this_ptr;
            currentReg++;
        }

        if (!(m_unk_72 & 0x02)) {
            env->add_local("this", as_value(this_ptr));
        }

        smart_ptr<as_array> argArray;
        if ((m_unk_72 & 0x0c) != 8) {
            argArray.set_ref(new (static_cast<swf::MemHint>(0)) as_array(env->get_player()));
            for (int i = 0; i < fn.m_unk_10; i++) {
                argArray->set_member(i, fn.arg(i));
            }
        }

        if (m_unk_72 & 0x04) {
            env->local_register(currentReg) = argArray.get_ptr();
            currentReg++;
        }

        if (!(m_unk_72 & 0x08)) {
            env->add_local("arguments", as_value(argArray.get_ptr()));
        }

        if (m_unk_72 & 0x10) {
            env->local_register(currentReg) = fn.m_as_object->get_proto();
            currentReg++;
        }

        if (!(m_unk_72 & 0x20)) {
            env->add_local("super", fn.m_as_object->get_proto());
        }

        if (m_unk_72 & 0x40) {
            env->local_register(currentReg) = env->get_root()->get_root_movie();
            currentReg++;
        }

        if (m_unk_72 & 0x80) {
            array<with_stack_entry> withStack;
            as_value parent = env->get_variable("_parent", withStack, 0);
            env->local_register(currentReg) = parent;
            currentReg++;
        }

        if (m_unk_72 & 0x100) {
            env->local_register(currentReg) = get_global();
            currentReg++;
        }
    }

    const int stackSize = env->m_as_value.size();
    m_action_buffer.execute(env, m_unk_58, m_unk_5C, fn.m_unk_0, m_unk_48, m_unk_70);

    if (stackSize != env->m_as_value.size()) {
        env->m_as_value.resize(stackSize);
    }

    env->m_unk_54.resize(localStackTop);

    if (m_unk_70) {
        env->m_unk_40.resize(env->m_unk_40.size() - m_unk_71 - 1);
    }
}

}
