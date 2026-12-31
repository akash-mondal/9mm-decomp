// gameswf/as_s_function_h1.cpp
#include "gameswf/as_s_function.h"
#include "gameswf/as_array.h"
#include "gameswf/as_environment.h"
#include "gameswf/as_object.h"
#include "gameswf/as_value.h"
#include "gameswf/character.h"
#include "gameswf/fn_call.h"
#include "gameswf/player.h"
#include "gameswf/root.h"
#include "gameswf/tu_string.h"
#include "gameswf/weak_proxy.h"
#include "gameswf/with_stack_entry.h"

namespace gameswf {

static inline player *getEnvPlayer(const smart_ptr_proxy &proxy)
{
    if (proxy.m_player && !proxy.m_weak_proxy->m_unk_4) {
        const_cast<smart_ptr_proxy &>(proxy).set_ref(0);
        const_cast<smart_ptr_proxy &>(proxy).m_player = 0;
    }
    return reinterpret_cast<player *>(proxy.m_player);
}

void as_s_function::operator()(const fn_call &fn)
{
    smart_ptr<as_object> keepTargetAlive = m_unk_74;

    as_environment *env = fn.m_as_environment;
    if (fn.m_as_object && fn.m_as_object->get_environment()) {
        env = fn.m_as_object->get_environment();
    }

    as_object *this_ptr = env->get_target();
    this_ptr = fn.m_as_object;
    if (this_ptr && this_ptr->m_unk_20.get_ptr()) {
        this_ptr = this_ptr->m_unk_20.get_ptr();
    }

    if (m_unk_74.get_ptr()) {
        as_object *target = m_unk_74.get_ptr();
        if (target->is(1) && reinterpret_cast<character *>(target)->is_alive()) {
            env = m_unk_74->get_environment();
        }
    }

    const int localStackTop = env->m_unk_54.size();
    env->add_frame_barrier();

    
    if (!m_unk_70) {
        int argsToPass = fn.m_unk_10 <= m_unk_60.size() ? fn.m_unk_10 : m_unk_60.size();
        for (int i = 0; i < argsToPass; i++) {
            env->add_local(m_unk_60[i].m_name, fn.arg(i));
        }

        env->set_local("this", as_value(this_ptr));

        if (fn.m_as_object) {
            env->add_local("super", as_value(fn.m_as_object->get_proto()));
        }
    } else {
        env->m_unk_40.resize(env->m_unk_40.size() + 1 + m_unk_71);

        int argsToPass = fn.m_unk_10 <= m_unk_60.size() ? fn.m_unk_10 : m_unk_60.size();
        for (int i = 0; i < argsToPass; i++) {
            if (m_unk_60[i].m_register == 0) {
                env->add_local(m_unk_60[i].m_name, fn.arg(i));
            } else {
                env->m_unk_40[env->m_unk_40.size() - 1 - m_unk_60[i].m_register] = fn.arg(i);
            }
        }

        int currentReg = 1;
        if (m_unk_72 & 0x01) {
            env->m_unk_40[env->m_unk_40.size() - 1 - currentReg] = as_value(this_ptr);
            currentReg++;
        }

        if (!(m_unk_72 & 0x02)) {
            env->add_local("this", as_value(this_ptr));
        }

        smart_ptr<as_array> argArray;
        if ((m_unk_72 & 0x0c) != 8) {
            argArray.set_ref(new as_array(getEnvPlayer(env->m_smart_ptr_proxy)));
            for (int i = 0; i < fn.m_unk_10; i++) {
                argArray->set_member(i, fn.arg(i));
            }
        }

        if (m_unk_72 & 0x04) {
            env->m_unk_40[env->m_unk_40.size() - 1 - currentReg] = as_value(argArray.get_ptr());
            currentReg++;
        }

        if (!(m_unk_72 & 0x08)) {
            env->add_local("arguments", as_value(argArray.get_ptr()));
        }

        if (m_unk_72 & 0x10) {
            env->m_unk_40[env->m_unk_40.size() - 1 - currentReg] = as_value(fn.m_as_object->get_proto());
            currentReg++;
        }

        if (!(m_unk_72 & 0x20)) {
            env->add_local("super", as_value(fn.m_as_object->get_proto()));
        }

        if (m_unk_72 & 0x40) {
            env->m_unk_40[env->m_unk_40.size() - 1 - currentReg] = as_value(env->get_root()->get_root_movie());
            currentReg++;
        }

        if (m_unk_72 & 0x80) {
            array<with_stack_entry> withStack;
            as_value parent = env->get_variable("_parent", withStack, 0);
            env->m_unk_40[env->m_unk_40.size() - 1 - currentReg] = parent;
            currentReg++;
        }

        if (m_unk_72 & 0x100) {
            env->m_unk_40[env->m_unk_40.size() - 1 - currentReg] = as_value(get_global());
            currentReg++;
        }
    }

    const int stackSize = env->m_as_value.size();
    m_action_buffer.execute(env, m_unk_58, m_unk_5C, fn.m_unk_0, m_unk_48, m_unk_70);

    if (stackSize != env->m_as_value.size()) {
        env->m_unk_40.resize(stackSize);
    }

    env->m_unk_54.resize(localStackTop);

    if (m_unk_70) {
        env->m_unk_40.resize(env->m_unk_40.size() - 1 - m_unk_71);
    }
}

}
