#include "gameswf/as_environment.h"
#include "gameswf/as_listener.h"
#include "gameswf/fn_call.h"

template<>
struct tu_queue<gameswf::array<gameswf::as_value> >::elem {
    gameswf::array<gameswf::as_value> value;
    elem *next;
};

namespace gameswf {

template<typename T> void destruct(const T *p);

static inline array<as_value> &env_stack(as_environment *env)
{
    return *reinterpret_cast<array<as_value> *>(env);
}

static inline as_value &fn_arg(const fn_call &fn, int n)
{
    return env_stack(fn.m_as_environment)[fn.m_unk_14 - n];
}

void as_listener::broadcast(const fn_call &fn)
{
    if (m_unk_48) {
        array<as_value> arg;
        for (int i = 0; i < fn.m_unk_10; i++) {
            arg.push_back(fn_arg(fn, i));
        }
        m_unk_4C.push(arg);
        return;
    }

    m_unk_48 = true;

    tu_string event_name(*fn_arg(fn, 0).to_tu_string());
    for (int j = fn.m_unk_10 - 1; j > 0; j--) {
        env_stack(fn.m_as_environment).push_back(fn_arg(fn, j));
    }

    as_value res;
    res.m_unk_1 = 5;
    res.m_tu_string = NULL;

    fn_call sub;
    sub.m_unk_0 = NULL;
    sub.m_as_object = NULL;
    sub.m_unk_8 = &res;
    sub.m_as_environment = fn.m_as_environment;
    sub.m_unk_10 = fn.m_unk_10 - 1;
    sub.m_unk_14 = env_stack(fn.m_as_environment).size() - 1;

    m_listener.notify(event_name, sub);

    env_stack(fn.m_as_environment).resize(env_stack(fn.m_as_environment).size() - (fn.m_unk_10 - 1));

    while (m_unk_4C.m_unk_8 > 0) {
        typedef tu_queue<array<as_value> >::elem qelem;
        qelem *head = reinterpret_cast<qelem *>(m_unk_4C.m_unk_4);
        array<as_value> &arg = head->value;

        tu_string ev_name(*arg[0].to_tu_string());
        for (int j = arg.size() - 1; j > 0; j--) {
            env_stack(fn.m_as_environment).push_back(arg[j]);
        }

        as_value sub_res;
        sub_res.m_unk_1 = 5;
        sub_res.m_tu_string = NULL;

        fn_call sub_fn;
        sub_fn.m_unk_0 = NULL;
        sub_fn.m_as_object = NULL;
        sub_fn.m_unk_8 = &sub_res;
        sub_fn.m_as_environment = fn.m_as_environment;
        sub_fn.m_unk_10 = arg.size() - 1;
        sub_fn.m_unk_14 = env_stack(fn.m_as_environment).size() - 1;

        m_listener.notify(ev_name, sub_fn);

        env_stack(fn.m_as_environment).resize(env_stack(fn.m_as_environment).size() - sub_fn.m_unk_10);

        qelem *popped = reinterpret_cast<qelem *>(m_unk_4C.m_unk_4);
        m_unk_4C.m_unk_4 = reinterpret_cast<as_object *>(popped->next);
        --m_unk_4C.m_unk_8;
        destruct(popped);
        if (reinterpret_cast<qelem *>(m_unk_4C.m_unk_0) == popped) {
            m_unk_4C.m_unk_0 = NULL;
        }
    }

    m_unk_48 = false;
}

}
