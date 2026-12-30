#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "game/CContainerTrackCinematicCameraEvent.h"

template <>
std::basic_string<char, std::char_traits<char>,
    glitch::core::SAllocator<char, glitch::memory::EMH_0> >::basic_string(
    const std::basic_string<char, std::char_traits<char>,
        glitch::core::SAllocator<char, glitch::memory::EMH_0> >&)
    __attribute__((noinline));

template <>
std::vector<CContainerTrackCinematicCameraEvent>::vector(
    const std::vector<CContainerTrackCinematicCameraEvent>&)
    __attribute__((noinline));

#include "game/CContainerTrackCinematicCamera.h"
#include "game/CMemoryStream.h"

CContainerTrackCinematicCamera::CContainerTrackCinematicCamera()
{
}

CContainerTrackCinematicCamera::CContainerTrackCinematicCamera(
    const CContainerTrackCinematicCamera& other)
    : m_unk_0(other.m_unk_0), m_unk_4(other.m_unk_4)
{
}

CContainerTrackCinematicCamera::~CContainerTrackCinematicCamera()
{
}

CContainerTrackCinematicCamera& CContainerTrackCinematicCamera::operator=(
    const CContainerTrackCinematicCamera& other)
{
    m_unk_0 = other.m_unk_0;
    m_unk_4 = other.m_unk_4;
    return *this;
}

void CContainerTrackCinematicCamera::Load(CMemoryStream* stream)
{
    stream->ReadString(m_unk_0);
    int eventCount = stream->ReadInt();
    m_unk_4.clear();

    for (int i = 0; i < eventCount; ++i)
    {
        m_unk_4.push_back(CContainerTrackCinematicCameraEvent());
        m_unk_4.back().Load(stream);
    }
}
