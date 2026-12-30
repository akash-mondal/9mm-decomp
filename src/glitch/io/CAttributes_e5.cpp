#include "glitch/io/CAttributes.h"
#include "functions.h"
#include "globals.h"

void glitch::io::CAttributes::clear()
{
    m_context.clear();
    m_referenceCounted = &m_context;
    m_unk_34 = &m_context.m_unk_C;
}
