#include "game/CWayPointObject.h"
#include "game/CComponentWaypoint.h"
#include "game/CMemoryStream.h"
#include "functions.h"
#include "globals.h"

CWayPointObject::~CWayPointObject()
{
}

void CWayPointObject::Create(CMemoryStream *memoryStream)
{
    reinterpret_cast<CComponentWaypoint *>(this)->Load(memoryStream);
}

void CWayPointObject::Update(int value)
{
}
