// Based on public-domain gameswf (r1714): gameswf_function.cpp
#include "gameswf/action_buffer.h"
#include "gameswf/array.h"
#include "gameswf/as_function.h"
#include "gameswf/as_object.h"
#include "gameswf/as_s_function.h"
#include "gameswf/as_value.h"
#include "gameswf/with_stack_entry.h"
#include "functions.h"

void *operator new(unsigned long, swf::MemHint);

namespace gameswf {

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
    m_as_object = this;
    builtin_member("prototype", as_value(new (static_cast<swf::MemHint>(0)) as_object(p)));
    builtin_member("call", as_value(as_s_function_call));
}

} // namespace gameswf
