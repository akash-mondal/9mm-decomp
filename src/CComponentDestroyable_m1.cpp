#include "game/CComponentDestroyable.h"
#include "game/CContainerDestroyableObject.h"
#include "game/CContainerHitProperty.h"
#include "game/CContainerDestroySound.h"
#include "game/CMemoryStream.h"

template <>
void std::vector<CContainerDestroyableObject>::push_back(
    const CContainerDestroyableObject &) __attribute__((noinline));

template <>
void std::vector<CContainerHitProperty>::push_back(
    const CContainerHitProperty &) __attribute__((noinline));

template <>
void std::vector<CContainerDestroySound>::push_back(
    const CContainerDestroySound &) __attribute__((noinline));

template <>
void std::basic_string<char, std::char_traits<char>,
    glitch::core::SAllocator<char, glitch::memory::EMH_0> >::_Rep::_M_dispose(
        const glitch::core::SAllocator<char, glitch::memory::EMH_0>&)
    __attribute__((noinline));

void CComponentDestroyable::Load(CMemoryStream *stream)
{
    m_unk_4 = stream->ReadInt();

    const int objectCount = stream->ReadInt();
    m_unk_8.clear();
    for (int i = 0; i < objectCount; ++i)
    {
        m_unk_8.push_back(CContainerDestroyableObject());
        m_unk_8.back().m_unk_0 = stream->ReadInt();
    }

    m_unk_14 = stream->ReadChar() != '\0';
    stream->ReadString(m_unk_18);
    stream->ReadString(m_unk_1C);

    const int hitPropertyCount = stream->ReadInt();
    m_unk_20.clear();
    for (int i = 0; i < hitPropertyCount; ++i)
    {
        m_unk_20.push_back(CContainerHitProperty());
        m_unk_20.back().Load(stream);
    }

    m_unk_2C = stream->ReadInt();
    stream->ReadString(m_unk_30);
    m_unk_34 = stream->ReadInt();
    stream->ReadString(m_unk_38);

    const int soundCount = stream->ReadInt();
    m_unk_3C.clear();

    for (int i = 0; i < soundCount; ++i)
    {
        m_unk_3C.push_back(CContainerDestroySound());
        stream->ReadString(m_unk_3C.back().m_unk_0);
    }

    stream->ReadString(m_unk_48);
    m_unk_4C = stream->ReadInt();
    m_unk_50 = stream->ReadInt();
    m_unk_54 = stream->ReadFloat();
    m_unk_58 = stream->ReadFloat();
    m_unk_5C = stream->ReadChar() != '\0';
    m_unk_5D = stream->ReadChar() != '\0';
    m_unk_5E = stream->ReadChar() != '\0';
    m_unk_5F = stream->ReadChar() != '\0';
}
