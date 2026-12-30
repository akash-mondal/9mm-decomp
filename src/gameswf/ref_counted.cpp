#include "gameswf/ref_counted.h"
#include "functions.h"
#include "globals.h"
#include "gameswf/weak_proxy.h"

void gameswf::ref_counted::add_ref() const
{
    m_unk_4 = m_unk_4 + 1;
}

void gameswf::ref_counted::drop_ref() throw()
{
    int number = m_unk_4 - 1;
    m_unk_4 = number;
    if (!number) {
        gameswf::destruct(this);
    }
}

gameswf::ref_counted::~ref_counted()
{
    if (m_as_object) {
        m_as_object->m_unk_4 = 0;
        gameswf::weak_proxy *a_weak_proxy = m_as_object;
        int number = a_weak_proxy->m_unk_0 - 1;
        a_weak_proxy->m_unk_0 = number;
        if (!number) {
            gameswf::free_internal(a_weak_proxy, 0);
        }
    }
}

void gameswf::ref_counted::detach_weak_proxy()
{
    if (m_as_object) {
        m_as_object->m_unk_4 = 0;
        gameswf::weak_proxy *a_weak_proxy = m_as_object;
        int number = a_weak_proxy->m_unk_0 - 1;
        a_weak_proxy->m_unk_0 = number;
        if (!number) {
            gameswf::free_internal(a_weak_proxy, 0);
        }
        m_as_object = 0;
    }
}

gameswf::ref_counted::ref_counted()
{
    m_unk_4 = 0;
    m_as_object = 0;
}
