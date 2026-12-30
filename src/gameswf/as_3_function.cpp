// gameswf/as_3_function.cpp
#include "gameswf/as_3_function.h"
#include "gameswf/as_object.h"
#include "gameswf/player.h"
#include "gameswf/stream.h"

void *operator new(unsigned long, swf::MemHint);

namespace gameswf {

struct option_detail {
    int m_value;
    unsigned char m_kind;
};

bool as_3_function::is(int class_id) const
{
    bool result = true;
    if (class_id == 7)
        return result;
    if (class_id != 4)
        result = class_id == 0;
    return result;
}

as_3_function::as_3_function(abc_def *abc, int method, player *player)
    : as_function(player),
      m_abc_def(abc),
      m_unk_48(-1),
      m_unk_5C(-1),
      m_unk_60(0),
      m_unk_74(method),
      m_unk_78(0),
      m_unk_7C(0),
      m_unk_80(0),
      m_unk_84(0)
{
    m_unk_20 = this;
    as_value prototype;
    prototype.set_as_object(new (swf::MEM_HINT_0) as_object(player));
    builtin_member("prototype", prototype);
}

as_3_function::~as_3_function() throw()
{
}

void as_3_function::read(stream *in)
{
    int param_count = in->read_vu32();
    m_unk_48 = in->read_vu32();
    m_unk_4C.resize(param_count);
    for (int i = 0; i < param_count; ++i)
        m_unk_4C[i] = in->read_vu32();

    m_unk_5C = in->read_vu32();
    m_unk_60 = in->read_u8();
    if (m_unk_60 & 8) {
        int option_count = in->read_vu32();
        m_unk_64.resize(option_count);
        for (int option = 0; option < option_count; ++option) {
            m_unk_64[option].m_value = in->read_vu32();
            m_unk_64[option].m_kind = in->read_u8();
        }
    }
}

}
