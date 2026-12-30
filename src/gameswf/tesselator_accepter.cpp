#include "gameswf/tesselator_accepter.h"
#include "functions.h"
#include "globals.h"

void gameswf::tesselator_accepter::callback_error(int value, gameswf::tesselator_accepter *a_tesselator_accepter)
{
}

void gameswf::tesselator_accepter::callback_begin(int value, gameswf::tesselator_accepter *a_tesselator_accepter)
{
    a_tesselator_accepter->m_unk_0 = value;
    a_tesselator_accepter->m_unk_4.resize(0);
}

void gameswf::tesselator_accepter::begin_shape()
{
    gluTessBeginPolygon(m_glUtesselator, this);
    if (m_unk_34) {
        m_unk_0 = 3;
        m_unk_4.resize(0);
    }
}
