#include "game/CComponentItemsDroppable.h"
#include "game/CContainerItemsToDrop.h"
#include "game/CMemoryStream.h"

CComponentItemsDroppable::~CComponentItemsDroppable()
{
}

void CComponentItemsDroppable::Load(CMemoryStream *stream)
{
    m_unk_4 = static_cast<char>(reinterpret_cast<unsigned long>(stream->ReadChar())) != 0;

    int count = stream->ReadInt();
    m_unk_8.clear();
    for (int i = 0; i < count; ++i)
    {
        m_unk_8.push_back(CContainerItemsToDrop());
        m_unk_8.back().Load(stream);
    }
}
