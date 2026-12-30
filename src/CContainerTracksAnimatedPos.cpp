#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "std.h"
#include "game/CContainerTrackPosEvent.h"

extern "C" void CopyString(glitch::core::stringc*, const glitch::core::stringc&);
#pragma redefine_extname CopyString __ZNSbIcSt11char_traitsIcEN6glitch4core10SAllocatorIcLNS1_6memory13E_MEMORY_HINTE0EEEEC2ERKS7_

extern "C" void CopyVector(
    std::vector<CContainerTrackPosEvent>*,
    const std::vector<CContainerTrackPosEvent>&);
#pragma redefine_extname CopyVector __ZNSt6vectorI23CContainerTrackPosEventSaIS0_EEC2ERKS2_

template <>
__attribute__((always_inline))
glitch::core::stringc::basic_string(const glitch::core::stringc& other)
    : _M_dataplus(other._M_data(), other.get_allocator())
{
    CopyString(this, other);
}

template <>
__attribute__((always_inline))
std::vector<CContainerTrackPosEvent>::vector(
    const std::vector<CContainerTrackPosEvent>& other)
    : _Base(other._M_get_Tp_allocator())
{
    CopyVector(this, other);
}

template <>
void std::basic_string<char, std::char_traits<char>,
    glitch::core::SAllocator<char, glitch::memory::EMH_0> >::_Rep::_M_dispose(
    const glitch::core::SAllocator<char, glitch::memory::EMH_0>&)
    __attribute__((noinline));

#include "game/CContainerTracksAnimatedPos.h"
#include "game/CMemoryStream.h"

CContainerTracksAnimatedPos::CContainerTracksAnimatedPos()
{
}

__attribute__((noinline, optimize("O0")))
CContainerTracksAnimatedPos::CContainerTracksAnimatedPos(
    const CContainerTracksAnimatedPos& other)
    : m_unk_0(other.m_unk_0), m_unk_4(other.m_unk_4)
{
}

__attribute__((noinline, optnone))
CContainerTracksAnimatedPos::~CContainerTracksAnimatedPos()
{
}

CContainerTracksAnimatedPos& CContainerTracksAnimatedPos::operator=(
    const CContainerTracksAnimatedPos& other)
{
    m_unk_0 = other.m_unk_0;
    m_unk_4 = other.m_unk_4;
    return *this;
}

void CContainerTracksAnimatedPos::Load(CMemoryStream* stream)
{
    stream->ReadString(m_unk_0);
    int eventCount = stream->ReadInt();
    m_unk_4.clear();

    for (int i = 0; i < eventCount; ++i)
    {
        m_unk_4.push_back(CContainerTrackPosEvent());
        m_unk_4.back().Load(stream);
    }
}
