#include "game/CComponentBuiltinSkyBox.h"
#include "game/CMemoryStream.h"

void CComponentBuiltinSkyBox::Load(CMemoryStream *stream)
{
    stream->ReadString(m_unk_4);
    m_unk_8 = static_cast<char>(reinterpret_cast<unsigned long>(stream->ReadChar())) != 0;
}

CComponentBuiltinSkyBox::~CComponentBuiltinSkyBox()
{
}
