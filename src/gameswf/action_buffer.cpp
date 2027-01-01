#include "gameswf/action_buffer.h"
#include "gameswf/as_environment.h"
#include "gameswf/as_object.h"
#include "gameswf/as_value.h"
#include "gameswf/counted_buffer.h"
#include "gameswf/hash.h"
#include "gameswf/stream.h"
#include "gameswf/string_hash_functor.h"
#include "gameswf/tu_loadlib.h"
#include "gameswf/tu_string.h"
#include "gameswf/with_stack_entry.h"

void *operator new(unsigned long, swf::MemHint);

namespace gameswf {

typedef as_object *(*gameswf_module_init)(player *, const array<as_value> &);
hash<tu_string, tu_loadlib *, string_hash_functor<tu_string> > *get_shared_libs();

void action_buffer::execute(as_environment *env)
{
    array<with_stack_entry> empty_with_stack;
    execute(env, 0, m_membuf->m_unk_0, NULL, empty_with_stack, false);
}

as_object *action_buffer::load_as_plugin(player *player, const tu_string &classname,
                                         const array<as_value> &params)
{
    tu_loadlib *lib = NULL;
    if (get_shared_libs()->get(classname, &lib) == false) {
        lib = new (swf::MEM_HINT_0) tu_loadlib(classname.c_str());
        get_shared_libs()->add(classname, lib);
    }

    gameswf_module_init module_init =
        reinterpret_cast<gameswf_module_init>(lib->get_function("gameswf_module_init"));
    if (module_init)
        return module_init(player, params);
    return NULL;
}

void action_buffer::read(stream *in)
{
    counted_buffer *buffer = m_membuf.get_ptr();
    const int tag_end = in->get_tag_end_position();
    const int position = in->get_position();
    buffer->reserve(tag_end + buffer->m_unk_0 - position);

    if (in->m_unk_0)
        m_unk_8 = in->get_position() + 8;
    else
        m_unk_8 = in->get_position();

    int action_id;
    do {
        action_id = in->read_u8();
        buffer->append(action_id);

        if ((action_id & 0x80) != 0) {
            const int length = in->read_u16();
            buffer->append(static_cast<unsigned char>(length));
            buffer->append(static_cast<unsigned char>(length >> 8));
            for (int i = 0; i < length; ++i)
                buffer->append(in->read_u8());
        }
    } while (action_id != 0);
}

void action_buffer::enumerate(as_environment *env, as_object *obj)
{
    as_object *target = obj;
    as_value nullvalue;
    nullvalue.set_as_object(NULL);
    env->push(nullvalue);

    if (!target)
        return;
    target->enumerate(env);
}

void action_buffer::operator=(const action_buffer &other)
{
    m_membuf = other.m_membuf;
    m_unk_4 = other.m_unk_4;
    m_unk_8 = other.m_unk_8;
}

action_buffer::action_buffer()
    : m_membuf(new (swf::MEM_HINT_0) counted_buffer)
    , m_unk_4(-1)
    , m_unk_8(0)
{
}

}

#include "gameswf/tu_stringi.h"
#include "gameswf/event_id.h"
namespace gameswf {
static array<tu_stringi> s_fnames_string;
static const char *s_function_names[27];

const tu_stringi *event_id::get_function_name() const
{
	if (s_fnames_string.size() == 0)
	{
		s_fnames_string.reserve(27);
		for (int i = 0; i != 27; ++i)
		{
			s_fnames_string.push_back(s_function_names[i]);
		}
	}
	return &s_fnames_string[m_unk_0];
}
}

namespace gameswf {
void log_error(const char *, ...);
template<typename T> void swap(T *a, T *b);
as_value call_method(const as_value &, as_environment *, const as_value &, int, int, const char *);
const char* call_method_parsed(as_environment* env, as_object* this_ptr, const char* method_name, const char* method_arg_fmt, char* arg_buf)
{
	const int initial_size = env->m_as_value.size();
	while (true) {
		if (!*method_arg_fmt) break;
		if (*method_arg_fmt == '%') {
			++method_arg_fmt;
			if (*method_arg_fmt == 'd') {
				char* next = arg_buf + 4;
				const int v = *(int*)arg_buf;
				env->m_as_value.push_back(v);
				arg_buf = next;
			}
			else if (*method_arg_fmt == 'f') {
				char* next = arg_buf + 8;
				const double v = *(double*)arg_buf;
				env->m_as_value.push_back(v);
				arg_buf = next;
			}
			else if (*method_arg_fmt == 's') {
				char* next = arg_buf + 4;
				const char* v = *(const char**)arg_buf;
				env->m_as_value.push_back(v);
				arg_buf = next;
			}
			else if (*method_arg_fmt == 'l') {
				++method_arg_fmt;
				if (*method_arg_fmt == 's') {
					char* next = arg_buf + 4;
					const wchar_t* v = *(const wchar_t**)arg_buf;
					env->m_as_value.push_back(v);
					arg_buf = next;
				}
				else {
					log_error("call_method_parsed('%s','%s') -- invalid fmt '%%l%c'\n", method_name, method_arg_fmt, *method_arg_fmt);
				}
			}
			else {
				log_error("call_method_parsed('%s','%s') -- invalid fmt '%%%c'\n", method_name, method_arg_fmt, *method_arg_fmt);
			}
		}
		else if (*method_arg_fmt == ' ' || *method_arg_fmt == '\t' || *method_arg_fmt == ',') {
		}
		else {
			log_error("call_method_parsed('%s','%s') -- invalid char '%c'\n", method_name, method_arg_fmt, *method_arg_fmt);
		}
		++method_arg_fmt;
	}
	array<with_stack_entry> stack;
	as_value method = env->get_variable(tu_string(method_name), stack, 0);
	const int nargs = env->m_as_value.size() - initial_size;
	const int top = env->m_as_value.size() - 1;
	for (int i = 0; i < (nargs >> 1); ++i) {
		swap(&env->m_as_value[initial_size + i], &env->m_as_value[top - i]);
	}
	as_value retval = call_method(method, env, as_value(this_ptr), nargs, env->m_as_value.size() - 1, "???");
	env->drop(nargs);
	static tu_string s_retval;
	s_retval = *retval.to_tu_string();
	const char* ret = s_retval.c_str();
	return ret;
}
}
