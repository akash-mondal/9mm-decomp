#include "game/CContainerFlare.h"
#include "game/CTemplateSun.h"
#include "game/CMemoryStream.h"

DEFINED_IN_HEADER(CTemplateSun::~CTemplateSun() {})

void CTemplateSun::Load(CMemoryStream *stream)
{
    CComponentBase::Load(stream);
    CComponentLensFlare::Load(stream);
}

CTemplateSun::CTemplateSun()
{
}
