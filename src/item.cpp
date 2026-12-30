#include "game/item.h"

item &item::operator=(const item &other)
{
    m_unk_0.assign(other.m_unk_0);
    m_unk_4.assign(other.m_unk_4);
    m_unk_8.assign(other.m_unk_8);
    m_unk_C.assign(other.m_unk_C);
    m_unk_10.assign(other.m_unk_10);
    m_unk_14.assign(other.m_unk_14);
    m_unk_18.assign(other.m_unk_18);
    m_unk_1C.assign(other.m_unk_1C);
    m_unk_20.assign(other.m_unk_20);
    m_unk_24.assign(other.m_unk_24);
    m_unk_28.assign(other.m_unk_28);
    m_unk_2C.assign(other.m_unk_2C);
    return *this;
}

item::item()
{
}
