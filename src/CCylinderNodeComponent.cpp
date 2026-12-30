#include "game/CCylinderNodeComponent.h"
#include "game/CMemoryStream.h"
#include "functions.h"
#include "globals.h"

void CCylinderNodeComponent::Load(CMemoryStream *memoryStream)
{
    m_componentBuiltinCylinder.Load(memoryStream);
}
