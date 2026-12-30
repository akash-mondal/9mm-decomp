#include "glitch/ps/PSConstants.h"
#include "game/CCollisionManager.h"
#include "game/Application.h"
#include "game/CCollisionComponent.h"
#include "game/CCollisionZone.h"
#include "game/CLevel.h"
#include "game/CZone.h"
#include "game/SmoothValue.h"
#include "glitch/video/SColor.h"
#include <cstdio>
void DebugRenderTriangle2(const glitch::core::triangle3df&, const glitch::video::SColor&);
extern int dbgTriangles0;
extern int dbgTriangles1;
extern int dbgTriangles2;
extern int dbgTriangles3;
extern SmoothValue<float> _dbgTriangles0;
extern SmoothValue<float> _dbgTriangles1;
extern SmoothValue<float> _dbgTriangles2;
extern SmoothValue<float> _dbgTriangles3;

template <>
void std::vector<CCollisionComponent*>::push_back(
    CCollisionComponent* const&) ;

static const char* const kCollisionManagerFile =
    "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/Gameplay/Core/Collisions/CollisionManager.cpp";

bool CCollisionManager::GetLowestRoot(float a, float b, float c, float maxRoot, float* root)
{
    const float discriminant = a * -4.0f * c + b * b;
    if (discriminant < 0.0f) {
        return false;
    }

    const float squareRoot = __builtin_sqrtf(discriminant);
    const float denominator = a + a;
    float lowerRoot = (-b - squareRoot) / denominator;
    float upperRoot = (squareRoot - b) / denominator;
    if (lowerRoot > upperRoot) {
        const float temporary = lowerRoot;
        lowerRoot = upperRoot;
        upperRoot = temporary;
    }

    if (lowerRoot > 0.0f && lowerRoot < maxRoot) {
        *root = lowerRoot;
        return true;
    }
    if (upperRoot > 0.0f && upperRoot < maxRoot) {
        *root = upperRoot;
        return true;
    }
    return false;
}

void CCollisionManager::AddCollisionObject(int zoneIndex, CCollisionComponent* component)
{
    if (zoneIndex < 0) {
        printf("assert %s failed(%d) %s\n", "zoneIndex >= 0", 0x5e,
            kCollisionManagerFile);
    }
    std::vector<CCollisionZone*>::iterator zones = m_unk_18.begin();
    if (static_cast<unsigned int>(zoneIndex) >= m_unk_18.size()) {
        printf("assert %s failed(%d) %s\n", "zoneIndex < m_zones.size()", 0x5f,
            kCollisionManagerFile);
        zones = m_unk_18.begin();
    }
    zones[zoneIndex]->m_unk_0.push_back(component);
}

void CCollisionManager::Debug()
{
    const int deltaTime = Application::GetInstance()->m_unk_70;

    CLevel::s_iDebugInfoCollTris0 = static_cast<int>(
        _dbgTriangles0.smooth(static_cast<float>(dbgTriangles0), deltaTime, 0.9f, 1000)->m_value);
    CLevel::s_iDebugInfoCollTris1 = static_cast<int>(
        _dbgTriangles1.smooth(static_cast<float>(dbgTriangles1), deltaTime, 0.9f, 1000)->m_value);
    CLevel::s_iDebugInfoCollTris2 = static_cast<int>(
        _dbgTriangles2.smooth(static_cast<float>(dbgTriangles2), deltaTime, 0.9f, 1000)->m_value);
    CLevel::s_iDebugInfoCollTris3 = static_cast<int>(
        _dbgTriangles3.smooth(static_cast<float>(dbgTriangles3), deltaTime, 0.9f, 1000)->m_value);

    dbgTriangles0 = 0;
    dbgTriangles1 = 0;
    dbgTriangles2 = 0;
    dbgTriangles3 = 0;
}

void CCollisionManager::RemoveCollisionObject(int zoneIndex, CCollisionComponent* component)
{
    if (zoneIndex < 0) {
        printf("assert %s failed(%d) %s\n", "zoneIndex >= 0", 0x6a,
            kCollisionManagerFile);
    }
    if (static_cast<unsigned int>(zoneIndex) >= m_unk_18.size()) {
        printf("assert %s failed(%d) %s\n", "zoneIndex < m_zones.size()", 0x6b,
            kCollisionManagerFile);
    }
    m_unk_18[zoneIndex]->RemoveCollisionObject(component);
}

void CCollisionManager::DrawActiveZoneTriangles()
{
    const int zoneCount = static_cast<int>(m_unk_18.size());

    for (int i = 0; i < zoneCount; ++i) {
        CCollisionZone* zone = m_unk_18[i];
        if (zone->m_unk_C && zone->m_unk_C->m_unk_8C <= 0) {
            continue;
        }

        std::vector<CCollisionComponent*>::iterator componentIt = zone->m_unk_0.begin();
        while (componentIt != zone->m_unk_0.end()) {
            CCollisionComponent* component = *componentIt;
            if (component->IsCollisionEnabled()) {
                std::vector<glitch::core::triangle3df>::iterator triangleIt = component->m_unk_38.begin();
                while (triangleIt != component->m_unk_38.end()) {
                    const glitch::video::SColor color(0xff, 0xff, 0xff, 0xff);
                    DebugRenderTriangle2(*triangleIt, color);
                    ++triangleIt;
                }
            }
            ++componentIt;
        }
    }
}

int CCollisionManager::GetActiveZoneTriangleCount()
{
    int triangleCount = 0;
    const int zoneCount = static_cast<int>(m_unk_18.size());

    for (int i = 0; i < zoneCount; ++i) {
        CCollisionZone* zone = m_unk_18[i];
        if (zone->m_unk_C && zone->m_unk_C->m_unk_8C <= 0) {
            continue;
        }

        std::vector<CCollisionComponent*>::iterator it = zone->m_unk_0.begin();
        while (it != zone->m_unk_0.end()) {
            CCollisionComponent* component = *it;
            if (component->IsCollisionEnabled()) {
                triangleCount += static_cast<int>(component->m_unk_38.size());
            }
            ++it;
        }
    }

    return triangleCount;
}

int CCollisionManager::AddCollisionZone(CZone* zone)
{
    CCollisionZone* collisionZone = new CCollisionZone;
    collisionZone->m_unk_C = zone;
    m_unk_18.push_back(collisionZone);
    return static_cast<int>(m_unk_18.size()) - 1;
}

CCollisionManager::~CCollisionManager()
{
    m_unk_C.clear();
    for (std::vector<CCollisionZone*>::size_type i = 0; i < m_unk_18.size(); ++i) {
        delete m_unk_18[i];
    }
    m_unk_18.clear();
}

void CCollisionManager::ForceCheckZone(CZone* zone)
{
    m_zone = zone;
}
