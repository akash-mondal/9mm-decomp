#include "game/CContainerSecondaryWeapon.h"
#include "game/CMemoryStream.h"

void CContainerSecondaryWeapon::Load(CMemoryStream* stream)
{
    m_unk_0 = stream->ReadInt();
    m_unk_4 = stream->ReadInt();
}
