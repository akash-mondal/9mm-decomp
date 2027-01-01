#include "gameswf/as_3_function.h"
#include "gameswf/as_object.h"
#include "gameswf/player.h"
#include "gameswf/stream.h"
#include "gameswf/abc_def.h"
#include "gameswf/as_environment.h"
#include "gameswf/tu_stringi.h"
#include "functions.h"
// gameswf/as_3_function.cpp


void *operator new(unsigned long, swf::MemHint);

namespace gameswf {

struct option_detail {
    int m_value;
    unsigned char m_kind;
};

static inline bool isObject(int class_id) { return class_id == 0; }
static inline bool isFunction(int class_id) { return class_id == 4 ? true : isObject(class_id); }

bool as_3_function::is(int class_id) const
{
    return class_id == 7 ? true : isFunction(class_id);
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

// gameswf/as_3_function_h1.cpp


namespace gameswf {

struct multiname {
    int m_kind;
    int m_flags;
    int m_namespace;
    int m_namespace_set;
    int m_name; // index of the string
};

// real functions of the program, one per type of value
template<> template<> void array<as_value>::push_back<int>(const int &) throw();
template<> template<> void array<as_value>::push_back<double>(const double &) throw();
template<> template<> void array<as_value>::push_back<const char *>(const char *const &) throw();
template<> template<> void array<as_value>::push_back<as_object *>(as_object *const &) throw();

namespace {

// ActionScript 3 byte code, the part that is implemented here
enum opcode_t {
    OP_PUSHBYTE = 0x24,
    OP_PUSHSTRING = 0x2C,
    OP_PUSHINT = 0x2D,
    OP_PUSHDOUBLE = 0x2F,
    OP_PUSHSCOPE = 0x30,
    OP_RETURNVOID = 0x47,
    OP_CONSTRUCTSUPER = 0x49,
    OP_CALLPROPVOID = 0x4F,
    OP_FINDPROPSTRICT = 0x5D,
    OP_FINDPROPERTY = 0x5E,
    OP_GETLEX = 0x60,
    OP_GETPROPERTY = 0x66,
    OP_INITPROPERTY = 0x68,
    OP_GETLOCAL_0 = 0xD0,
    OP_GETLOCAL_1 = 0xD1,
    OP_GETLOCAL_2 = 0xD2,
    OP_GETLOCAL_3 = 0xD3
};

inline const unsigned char &byte_at(const membuf &code, int index)
{
    return static_cast<const unsigned char *>(code.m_unk_8)[index];
}

inline const char *get_string(const abc_def *abc, int index)
{
    return abc->m_unk_3C[index].c_str();
}

inline const char *get_multiname(const abc_def *abc, int index)
{
    return get_string(abc, abc->m_unk_6C[index].m_name);
}

inline as_value &top(array<as_value> &stack, int distance)
{
    return stack[stack.size() - 1 - distance];
}

inline void drop(array<as_value> &stack, int count)
{
    stack.resize(stack.size() - count);
}

}

void as_3_function::execute(array<as_value> &lregister, array<as_value> &stack, array<as_value> &scope,
                            as_value *result)
{
    int ip = 0;
    do {
        int opcode = byte_at(m_membuf, ip++);

        switch (opcode) {
        case OP_PUSHBYTE: {
            int value;
            ip += read_vu30(value, &byte_at(m_membuf, ip));
            stack.push_back(value);
            break;
        }

        case OP_PUSHINT: {
            int index;
            ip += read_vu30(index, &byte_at(m_membuf, ip));
            int value = m_abc_def->m_unk_C[index];
            stack.push_back(value);
            break;
        }

        case OP_PUSHSTRING: {
            int index;
            ip += read_vu30(index, &byte_at(m_membuf, ip));
            const char *value = get_string(m_abc_def.get_ptr(), index);
            stack.push_back(value);
            break;
        }

        case OP_PUSHDOUBLE: {
            int index;
            ip += read_vu30(index, &byte_at(m_membuf, ip));
            double value = m_abc_def->m_unk_2C[index];
            stack.push_back(value);
            break;
        }

        case OP_PUSHSCOPE:
            scope.push_back(top(stack, 0));
            drop(stack, 1);
            break;

        case OP_RETURNVOID:
            result->drop_refs();
            result->m_unk_1 = 0;
            break;

        case OP_CONSTRUCTSUPER: { // only takes the object and its arguments off the stack
            int argCount;
            ip += read_vu30(argCount, &byte_at(m_membuf, ip));
            drop(stack, 1);
            for (int i = 0; i < argCount; ++i)
                drop(stack, 1);
            break;
        }

        case OP_CALLPROPVOID: {
            int index;
            ip += read_vu30(index, &byte_at(m_membuf, ip));
            const char *name = get_multiname(m_abc_def.get_ptr(), index);
            int argCount;
            ip += read_vu30(argCount, &byte_at(m_membuf, ip));

            as_environment env(m_smart_ptr_proxy.get_ptr());
            for (int i = 0; i < argCount; ++i)
                env.push(top(stack, i));
            drop(stack, argCount);

            as_object *object = top(stack, 0).to_object();
            drop(stack, 1);

            as_value function;
            if (object != NULL) {
                if (object->get_member(name, &function))
                    call_method(function, &env, object, argCount, env.m_as_value.size() - 1, "???");
            }
            break;
        }

        case OP_FINDPROPSTRICT: {
            int index;
            ip += read_vu30(index, &byte_at(m_membuf, ip));
            const char *name = get_multiname(m_abc_def.get_ptr(), index);
            as_object *object = NULL;
            for (int i = scope.size() - 1; i >= 0; --i) {
                as_value value;
                if (scope[i].get_member(name, &value)) {
                    object = scope[i].to_object();
                    break;
                }
            }
            stack.push_back(object);
            break;
        }

        case OP_FINDPROPERTY: {
            int index;
            ip += read_vu30(index, &byte_at(m_membuf, ip));
            const char *name = get_multiname(m_abc_def.get_ptr(), index);
            as_object *object = NULL;
            for (int i = scope.size() - 1; i >= 0; --i) {
                as_value value;
                if (scope[i].get_member(name, &value)) {
                    object = scope[i].to_object();
                    break;
                }
            }
            stack.push_back(object);
            break;
        }

        case OP_GETLEX: {
            int index;
            ip += read_vu30(index, &byte_at(m_membuf, ip));
            const char *name = get_multiname(m_abc_def.get_ptr(), index);
            as_value value;
            for (int i = scope.size() - 1; i >= 0; --i) {
                if (scope[i].get_member(name, &value))
                    break;
            }
            stack.push_back(value);
            break;
        }

        case OP_GETPROPERTY: {
            int index;
            ip += read_vu30(index, &byte_at(m_membuf, ip));
            const char *name = get_multiname(m_abc_def.get_ptr(), index);
            as_value &target = top(stack, 0);
            as_object *object = target.to_object();
            if (object != NULL) {
                object->get_member(name, &target);
            } else {
                target.drop_refs();
                target.m_unk_1 = 0;
            }
            break;
        }

        case OP_INITPROPERTY: {
            int index;
            ip += read_vu30(index, &byte_at(m_membuf, ip));
            const char *name = get_multiname(m_abc_def.get_ptr(), index);
            as_value &value = stack[stack.size() - 1];
            as_object *object = stack[stack.size() - 2].to_object();
            if (object != NULL)
                object->set_member(name, value);
            drop(stack, 2);
            break;
        }

        case OP_GETLOCAL_0:
        case OP_GETLOCAL_1:
        case OP_GETLOCAL_2:
        case OP_GETLOCAL_3:
            stack.push_back(lregister[opcode & 3]);
            break;

        default:
            log_msg("TODO opcode 0x%02X\n", opcode);
            return;
        }
    } while (ip < m_membuf.m_unk_0);
}

}
