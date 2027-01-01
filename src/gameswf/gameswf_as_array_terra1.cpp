// Based on public-domain gameswf (tu-testbed): gameswf_as_classes/as_array.cpp
#include "gameswf/array.h"
#include "gameswf/as_array.h"
#include "gameswf/as_environment.h"
#include "gameswf/as_value.h"
#include "gameswf/fn_call.h"
#include "gameswf/player.h"
#include "gameswf/smart_ptr.h"
#include "gameswf/tu_string.h"
#include "gameswf/weak_ptr.h"
#include "functions.h"

void *operator new(unsigned long, swf::MemHint);

namespace gameswf {

static inline const as_value &fn_arg(const fn_call &fn, int n)
{
    return fn.m_as_environment->m_as_value[fn.m_unk_14 - n];
}

static inline int iclamp(int i, int lo, int hi)
{
    if (i < lo) return lo;
    if (i > hi) return hi;
    return i;
}

static inline int iclamp_hi_first(int i, int lo, int hi)
{
    const int r = i > hi ? hi : i;
    return r < lo ? lo : r;
}

void as_array_splice(const fn_call &fn)
{
    as_object *obj = fn.m_as_object;
    as_array *a = (obj && obj->is(0x10)) ? static_cast<as_array *>(obj) : 0;
    int size = a->m_unk_4C.size();

    int start = 0;
    if (fn.m_unk_10 > 0) {
        start = fn_arg(fn, 0).to_int();
        if (start < 0) {
            start += size;
        }
    }

    int count = size - start;
    if (fn.m_unk_10 > 1) {
        count = fn_arg(fn, 1).to_int();
    }

    as_value new_val;
    if (fn.m_unk_10 > 2) {
        new_val = fn_arg(fn, 2);
    }

    int first = iclamp_hi_first(start, 0, size);
    int last = iclamp_hi_first(start + count, 0, size);

    fn.m_as_environment->m_smart_ptr_proxy.check_proxy();
    player *p = fn.m_as_environment->m_smart_ptr_proxy.m_player;
    smart_ptr<as_array> removed(new (static_cast<swf::MemHint>(0)) as_array(p));
    array<as_value> rest;
    for (int i = 0; i < size; i++) {
        as_value val(a->m_unk_4C[i]);
        if (i == first && new_val.m_unk_1 != 0) {
            rest.push_back(new_val);
        }
        if (i >= first && i < last) {
            removed->m_unk_4C.push_back(val);
        } else {
            rest.push_back(val);
        }
    }
    a->m_unk_4C = rest;
    fn.m_unk_0->set_as_object(removed.get_ptr());
}

} // namespace gameswf
