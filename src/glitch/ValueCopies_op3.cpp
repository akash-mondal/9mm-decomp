// Memberwise copies. The original compiler wrote them itself, for the vectors of these types.
#include "glitch/core/SSharedString.h"
#include "glitch/gui/CGUITable.h"
#include "glitch/io/SPakFileEntry.h"
#include "glitch/res/File.h"

HEADER_IMPLICIT(glitch::io::SPakFileEntry &glitch::io::SPakFileEntry::operator=(const SPakFileEntry &other)
{
    m_unk_0 = other.m_unk_0;
    m_unk_4 = other.m_unk_4;
    m_unk_8 = other.m_unk_8;
    m_unk_C = other.m_unk_C;
    m_unk_10 = other.m_unk_10;
    return *this;
})

HEADER_IMPLICIT(glitch::gui::CGUITable::Cell &glitch::gui::CGUITable::Cell::operator=(const Cell &other)
{
    m_unk_0 = other.m_unk_0;
    m_unk_4 = other.m_unk_4;
    m_unk_8 = other.m_unk_8;
    m_unk_C = other.m_unk_C;
    return *this;
})

glitch::res::File &glitch::res::File::operator=(const File &other)
{
    m_unk_0 = other.m_unk_0;
    m_unk_4 = other.m_unk_4;
    m_unk_8 = other.m_unk_8;
    m_unk_C = other.m_unk_C;
    m_unk_10 = other.m_unk_10;
    m_unk_14 = other.m_unk_14;
    m_unk_20 = other.m_unk_20;
    m_unk_24 = other.m_unk_24;
    m_unk_28 = other.m_unk_28;
    m_unk_2C = other.m_unk_2C;
    m_unk_30 = other.m_unk_30;
    m_unk_34 = other.m_unk_34;
    m_unk_38 = other.m_unk_38;
    m_unk_3C = other.m_unk_3C;
    return *this;
}
