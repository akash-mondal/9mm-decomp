// gameswf/as_point_m1.cpp
#include "gameswf/as_point.h"
#include "gameswf/as_value.h"
#include "gameswf/tu_stringi.h"

extern "C" {
void fn_003de5b5(const gameswf::fn_call &);
void fn_003de6e0(const gameswf::fn_call &);
void fn_003de50d(const gameswf::fn_call &);
}

namespace gameswf {

as_point::as_point(player *p, float x, float y)
    : as_object(p)
    , m_unk_38(x)
    , m_unk_3C(y)
{
    {
        as_value addFn;
        addFn.set_as_c_function(fn_003de5b5);
        builtin_member("add", addFn);
    }

    {
        as_value subFn;
        subFn.set_as_c_function(fn_003de6e0);
        builtin_member("subtract", subFn);
    }

    {
        as_value normFn;
        normFn.set_as_c_function(fn_003de50d);
        builtin_member("normalize", normFn);
    }
}

}
