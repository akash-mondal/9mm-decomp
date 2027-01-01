#include "gameswf/as_sound.h"
#include "functions.h"
#include "globals.h"

bool gameswf::as_sound::is(int value) const
{
    if (value == 0x12) {
        return true;
    }
    return !value;
}

namespace gameswf {
void as_global_sound_ctor(const fn_call &fn)
{
	player *p = fn.m_as_environment->get_player();
	as_sound *snd = new (swf::MEM_HINT_0) as_sound(p);
	snd->add_ref();
	if (fn.m_unk_10 > 0) {
		as_object *t = fn.m_as_environment->find_target(fn.arg(0));
		character *c = 0;
		if (t) {
			c = t->is(1) ? static_cast<character *>(t) : 0;
		}
		snd->m_unk_40 = c;
	}
	{
		as_value v_attach;
		v_attach.set_as_c_function(sound_attach);
		tu_stringi name("attachSound");
		snd->builtin_member(name, v_attach);
	}
	{
		as_value v_start;
		v_start.set_as_c_function(sound_start);
		tu_stringi name("start");
		snd->builtin_member(name, v_start);
	}
	{
		as_value v_stop;
		v_stop.set_as_c_function(sound_stop);
		tu_stringi name("stop");
		snd->builtin_member(name, v_stop);
	}
	{
		as_value v_vol;
		v_vol.set_as_c_function(sound_volume);
		tu_stringi name("setVolume");
		snd->builtin_member(name, v_vol);
	}
	{
		as_value v_load;
		v_load.set_as_c_function(sound_load);
		tu_stringi name("loadSound");
		snd->builtin_member(name, v_load);
	}
	{
		as_value v_null;
		as_value v_get;
		v_get.set_as_c_function(get_position);
		as_value v_pos(v_get, v_null);
		tu_stringi name("position");
		snd->builtin_member(name, v_pos);
	}
	fn.m_unk_0->set_as_object(snd);
	snd->drop_ref();
}
}
