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
template <typename T> void destruct(const T *);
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
    counted_buffer *buffer = m_membuf;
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
    counted_buffer *new_buffer = other.m_membuf;
    counted_buffer *old_buffer = m_membuf;
    if (new_buffer != old_buffer) {
        if (old_buffer) {
            if (--old_buffer->m_ref_count == 0)
                destruct(old_buffer);
        }
        m_membuf = new_buffer;
        if (new_buffer)
            ++new_buffer->m_ref_count;
    }
    m_unk_4 = other.m_unk_4;
    m_unk_8 = other.m_unk_8;
}

action_buffer::action_buffer()
{
    m_membuf = new (swf::MEM_HINT_0) counted_buffer;
    ++m_membuf->m_ref_count;
    m_unk_4 = -1;
    m_unk_8 = 0;
}

}
