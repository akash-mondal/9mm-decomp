#undef _GLIBCXX_EXTERN_TEMPLATE
#define _GLIBCXX_EXTERN_TEMPLATE 1
#include "game/sFieldData.h"

HEADER_IMPLICIT(sFieldData::~sFieldData()
{
})

sFieldData::sFieldData() throw()
{
}

sFieldData::sFieldData(const sFieldData &other)
    : m_unk_0(other.m_unk_0)
    , m_unk_4(other.m_unk_4)
    , m_unk_8(other.m_unk_8)
    , m_unk_C(other.m_unk_C)
{
}
