#include "game/CComponentBuiltinSkyBox.h"
#include "game/CMemoryStream.h"

void CComponentBuiltinSkyBox::Load(CMemoryStream *stream)
{
    stream->ReadString(m_unk_4);
    m_unk_8 = stream->ReadChar() != '\0';
}

DEFINED_IN_HEADER(CComponentBuiltinSkyBox::~CComponentBuiltinSkyBox() {})
