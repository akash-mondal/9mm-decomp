// gameswf/as_matrix_m1.cpp
#include "gameswf/as_matrix.h"
#include "gameswf/tu_stringi.h"

extern "C" {
void fn_003dc2d7(const gameswf::fn_call &);
void fn_003dc42e(const gameswf::fn_call &);
void fn_003dc578(const gameswf::fn_call &);
void fn_003dc657(const gameswf::fn_call &);
void fn_003dc735(const gameswf::fn_call &);
void fn_003dc83f(const gameswf::fn_call &);
void fn_003dc93f(const gameswf::fn_call &);
}

namespace gameswf {

as_matrix::as_matrix(player *p, const matrix *m)
    : as_object(p)
{
    if (m)
        m_matrix = *m;

    {
        as_value function;
        function.set_as_c_function(fn_003dc42e);
        builtin_member(tu_stringi("translate"), function);
    }

    {
        as_value function;
        function.set_as_c_function(fn_003dc578);
        builtin_member(tu_stringi("rotate"), function);
    }

    {
        as_value function;
        function.set_as_c_function(fn_003dc83f);
        builtin_member(tu_stringi("scale"), function);
    }

    {
        as_value function;
        function.set_as_c_function(fn_003dc735);
        builtin_member(tu_stringi("concat"), function);
    }

    {
        as_value function;
        function.set_as_c_function(fn_003dc657);
        builtin_member(tu_stringi("clone"), function);
    }

    {
        as_value function;
        function.set_as_c_function(fn_003dc93f);
        builtin_member(tu_stringi("invert"), function);
    }

    {
        as_value function;
        function.set_as_c_function(fn_003dc2d7);
        builtin_member(tu_stringi("transformPoint"), function);
    }
}

}
