// Based on public-domain gameswf (tu-testbed): gameswf_function.cpp
#include "gameswf/as_environment.h"
#include "gameswf/as_object.h"
#include "gameswf/as_value.h"
#include "gameswf/fn_call.h"
#include "gameswf/player.h"
#include "gameswf/tu_string.h"
#include "gameswf/weak_ptr.h"
#include "functions.h"

namespace gameswf {

void as_s_function_call(const fn_call &fn)
{
    if (fn.m_unk_10 > 0) {
        as_object *func = fn.m_as_object->m_unk_20.get_ptr();
        if (func) {
            player *p = reinterpret_cast<weak_ptr<player> *>(&fn.m_as_environment->m_smart_ptr_proxy)->get_ptr();
            as_environment env(p);
            int nargs = fn.m_unk_10 - 1;
            for (int i = nargs - 1; i >= 0; --i) {
                env.push(fn.arg(i + 1));
            }

            as_value target(fn.arg(0).to_object());
            as_value callee(func);
            *fn.m_unk_0 = call_method(callee, &env, target, nargs, env.m_as_value.size() - 1, "call");
        }
    }
}

} // namespace gameswf
