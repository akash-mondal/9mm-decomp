#include "game/CTemplateSkyBox.h"
#include "game/CMemoryStream.h"

void CTemplateSkyBox::Load(CMemoryStream* stream)
{
    CComponentBuiltinSkyBox::Load(stream);
    m_unk_C = stream->ReadInt();
}

DEFINED_IN_HEADER(CTemplateSkyBox::~CTemplateSkyBox() {})
