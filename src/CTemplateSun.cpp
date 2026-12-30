#include "game/CContainerFlare.h"
#include "game/CTemplateSun.h"
#include "game/CMemoryStream.h"

extern void *g_00514778;

CTemplateSun::CTemplateSun()
{
    *reinterpret_cast<void **>(this) = reinterpret_cast<char *>(g_00514778) + 8;
    *reinterpret_cast<void **>(static_cast<CComponentLensFlare *>(this)) =
        reinterpret_cast<char *>(g_00514778) + 0x18;
}

CTemplateSun::~CTemplateSun()
{
}

void CTemplateSun::Load(CMemoryStream *stream)
{
    CComponentBase::Load(stream);
    CComponentLensFlare::Load(stream);
}
