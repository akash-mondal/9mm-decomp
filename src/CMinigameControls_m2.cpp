#include "game/CMinigameControls.h"

template <>
std::_Deque_base<int, std::allocator<int> >::_Deque_base(
    const std::allocator<int> &, std::size_t) __attribute__((noinline));

CMinigameControls::CMinigameControls()
{
    IComponent::m_gameObject = 0;
    IComponent::m_unk_8 = 0;
    IComponent::m_unk_C = false;
    IComponent::m_unk_D = true;

    m_unk_3C = false;
    m_unk_44 = 0;
    m_unk_48 = 0;
    m_unk_74 = 0.0f;
    m_unk_78 = 0.0f;
    m_unk_7C = 0.0f;
    m_unk_98 = false;
    m_unk_9C = -1;
    m_unk_14C = 0;
    m_unk_150 = 0;

    if (Singleton)
        printf("assert %s failed(%d) %s\n", "0 == Singleton", 0x7b,
               "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/Game/Gameplay/MinigameControls.cpp");
    Singleton = this;

    m_unk_14 = false;
    m_unk_15 = false;
}
