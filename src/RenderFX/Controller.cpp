#include "game/RenderFX.h"

void RenderFX::Controller::Reset()
{
    m_unk_10.set_ref(0);
    m_unk_14.set_ref(0);
    m_unk_18.set_ref(0);
    m_unk_1C.set_ref(0);
    m_unk_20.set_ref(0);
}

RenderFX::Controller::~Controller()
{
    if (m_unk_20.m_traits_info) {
        m_unk_20.m_traits_info->drop_ref();
    }
    if (m_unk_1C.m_traits_info) {
        m_unk_1C.m_traits_info->drop_ref();
    }
    if (m_unk_18.m_traits_info) {
        m_unk_18.m_traits_info->drop_ref();
    }
    if (m_unk_14.m_traits_info) {
        m_unk_14.m_traits_info->drop_ref();
    }
    if (m_unk_10.m_traits_info) {
        m_unk_10.m_traits_info->drop_ref();
    }
}
