#include "gameswf/as_mcloader.h"
#include "gameswf/character.h"
#include "gameswf/event_id.h"
#include "gameswf/movie_def_impl.h"
#include "gameswf/root.h"

namespace gameswf {

template<> template<> void array<as_value>::push_back<character *>(character * const &) throw();
template<> template<> void array<as_value>::push_back<int>(const int &) throw();

static inline event_id make_event(unsigned char id, array<as_value> *args)
{
    event_id ev(static_cast<event_id::id_code>(id), 0);
    ev.m_unk_4 = args;
    return ev;
}

void as_mcloader::advance(float delta_time)
{
    (void)delta_time;
    if (m_unk_48.size() == 0) {
        get_root()->m_unk_B8.remove(this);
        return;
    }

    for (int i = 0; i < m_unk_48.size();) {
        array<as_value> event_args;
        event_args.push_back(reinterpret_cast<character *>(m_unk_48[i].m_unk_C));

        loadable_movie &lm = m_unk_48[i];
        movie_def_impl *def = reinterpret_cast<movie_def_impl *>(lm.m_ref_counted);
        int nframe = def->m_unk_3C;
        if (nframe > 0 && lm.m_unk_C == 0) {
            weak_ptr<character> &target = *reinterpret_cast<weak_ptr<character> *>(&lm.m_unk_4);
            if (target.get_ptr() != NULL) {
                lm.m_unk_C = reinterpret_cast<int>(target.get_ptr()->replace_me(def));
            }
            m_listener.notify(make_event(0x18, &event_args));
        }

        movie_def_impl *cur_def = reinterpret_cast<movie_def_impl *>(m_unk_48[i].m_ref_counted);
        int loaded = cur_def->get_loaded_bytes();
        int total = cur_def->get_file_bytes();

        if (loaded < total) {
            event_args.push_back(loaded);
            event_args.push_back(total);
            m_listener.notify(make_event(0x19, &event_args));
        } else {
            event_args.push_back(loaded);
            event_args.push_back(total);
            m_listener.notify(make_event(0x19, &event_args));
            m_listener.notify(make_event(0x16, &event_args));

            m_unk_48.remove(i);
            continue;
        }

        i++;
    }
}

}

#include "gameswf/fn_call.h"
#include "gameswf/sprite_instance.h"
namespace gameswf
{
}
void *operator new(unsigned long, swf::MemHint);
namespace gameswf {
void as_mcloader_getprogress(const fn_call& fn)
{
	as_object* progress = NULL;
	if (fn.m_unk_10 == 1)
	{
		as_object* obj = fn.arg(0).to_object();
		if (obj && obj->is(2))
		{
			sprite_instance* movie = (sprite_instance*) obj;
			progress = new (static_cast<swf::MemHint>(0)) as_object(fn.m_as_environment->get_player());
			progress->set_member(tu_stringi("bytesLoaded"), as_value((double) movie->get_loaded_bytes()));
			const as_value total((double) movie->get_file_bytes());
			progress->set_member(tu_stringi("bytesTotal"), total);
			fn.m_unk_0->set_as_object(progress);
			return;
		}
	}
	fn.m_unk_0->set_as_object(progress);
}
}
