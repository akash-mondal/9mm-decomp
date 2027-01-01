#include "all.h"
#include "functions.h"
#include "globals.h"
#include "gameswf/fn_call.h"

void gameswf::key_is_toggled(const gameswf::fn_call &a_fn_call)
{
    a_fn_call.m_unk_0->set_bool(0);
}

void gameswf::as_global_get_active_controller(const gameswf::fn_call &a_fn_call)
{
    a_fn_call.m_unk_0->set_double(static_cast<double>(a_fn_call.get_root()->m_unk_50));
}

void gameswf::as_global_trace(const gameswf::fn_call& fn)
{
	tu_string s;
	const char* msg = fn.arg(0).to_string(s);
	log_msg("%s\n", msg);
}

template<> void gameswf::weak_ptr<gameswf::player>::check_proxy() const;

void gameswf::as_global_assetpropflags(const fn_call &fn)
{
	typedef gameswf::hash<gameswf::stringi_pointer, gameswf::as_value, gameswf::string_pointer_hash_functor<gameswf::stringi_pointer> > as_hash;
	const int version = fn.m_as_environment->get_player()->get_root()->get_movie_version();
	as_object *obj = fn.arg(0).to_object();
	if (obj == NULL) {
		log_error("error: assetpropflags for NULL object\n");
		return;
	}
	as_object *list = fn.arg(1).to_object();
	const double setValue = fn.arg(2).to_number();
	int setFlags = static_cast<int>(setValue) & 7;
	int clearFlags;
	if (fn.m_unk_10 == 3) {
		clearFlags = (version == 5) ? -1 : 0;
	} else {
		clearFlags = static_cast<int>(fn.arg(3).to_number());
	}
	clearFlags &= 7;
	if ((setFlags | clearFlags) == 0) {
		setFlags = 1;
		clearFlags = 0;
	} else if (list) {
		for (as_hash::iterator it = list->m_unk_C.begin(); it != list->m_unk_C.end(); ++it) {
			if (it->second.is_string()) {
				gameswf::stringi_pointer key;
				key.m_tu_string = it->second.to_tu_string();
				as_hash::iterator found = obj->m_unk_C.find(key);
				if (found != obj->m_unk_C.end())
					found->second.m_unk_0 = (found->second.m_unk_0 & ~clearFlags) | setFlags;
			}
		}
		return;
	}
	for (as_hash::iterator it = obj->m_unk_C.begin(); it != obj->m_unk_C.end(); ++it)
		it->second.m_unk_0 = (it->second.m_unk_0 & ~clearFlags) | setFlags;
}
