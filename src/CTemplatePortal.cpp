#include "game/CTemplatePortal.h"
#include "game/CComponentBase.h"
#include "functions.h"
#include "globals.h"

void CTemplatePortal::Load(CMemoryStream *stream)
{
    CComponentBase::Load(stream);
    CComponentZonesLink::Load(stream);
    CComponentBuiltinPlane::Load(stream);
}

CTemplatePortal::CTemplatePortal()
{
}

DEFINED_IN_HEADER(CComponentBase::~CComponentBase() {})
