#include "game/CContainerFlare.h"
#include "game/CTemplateSun.h"
#include "game/CMemoryStream.h"

CTemplateSun::CTemplateSun()
{
}

CTemplateSun::~CTemplateSun()
{
}

void CTemplateSun::Load(CMemoryStream *stream)
{
    CComponentBase::Load(stream);
    CComponentLensFlare::Load(stream);
}
