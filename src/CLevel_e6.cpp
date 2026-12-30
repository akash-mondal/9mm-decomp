#include "game/CLevel.h"
#include "functions.h"
#include "globals.h"

void CLevel::RenderActiveCollisions()
{
    if (s_bDebugCol) {
        m_collisionManager->DrawActiveZoneTriangles();
    }
}
