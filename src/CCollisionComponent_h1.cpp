// CCollisionComponent_h1.cpp
#include "game/CCollisionComponent.h"
#include "game/CComponentCollision.h"
#include "game/CMemoryStream.h"
#include "game/CGameObject.h"
#include "game/CTriLooseOctTree.h"
#include "game/SCollisionTriangleInfo.h"
#include "glitch/core/triangle3d.h"
#include "glitch/core/vector3d.h"

void CCollisionComponent::Load(CMemoryStream *stream)
{
    m_unk_10.reset(m_gameObject->m_unk_58);

    if (stream) {
        m_componentCollision = new CComponentCollision();
        m_componentCollision->Load(stream);

        glitch::core::matrix4 transform(glitch::core::matrix4::EM4CONST_IDENTITY);
        transform.setRotationDegrees(m_gameObject->m_unk_64);
        transform.postScale(m_gameObject->m_scale);
        const glitch::core::vector3df &position = m_gameObject->m_unk_58;
        transform.definitelyIdentityMatrix = false;
        transform.setTranslation(position);

        m_unk_38.reserve(m_componentCollision->m_unk_18);
        m_unk_44.reserve(m_componentCollision->m_unk_18);
        if (!m_componentCollision->m_unk_4)
            m_unk_2C.reserve(m_componentCollision->m_unk_18);

        for (int i = 0; i < m_componentCollision->m_unk_18; ++i) {
            glitch::core::triangle3df triangle;
            SCollisionTriangleInfo info;
            triangle.pointA.X = stream->ReadFloat();
            triangle.pointA.Y = stream->ReadFloat();
            triangle.pointA.Z = stream->ReadFloat();
            triangle.pointB.X = stream->ReadFloat();
            triangle.pointB.Y = stream->ReadFloat();
            triangle.pointB.Z = stream->ReadFloat();
            triangle.pointC.X = stream->ReadFloat();
            triangle.pointC.Y = stream->ReadFloat();
            triangle.pointC.Z = stream->ReadFloat();

            info.m_unk_C = stream->ReadChar();

            if (!m_componentCollision->m_unk_4)
                m_unk_2C.push_back(triangle);

            transform.transformVect(triangle.pointA);
            transform.transformVect(triangle.pointB);
            transform.transformVect(triangle.pointC);
            m_unk_38.push_back(triangle);

            info.m_unk_0 = triangle.getNormal();
            m_unk_44.push_back(info);

            m_unk_10.addInternalPoint(triangle.pointA);
            m_unk_10.addInternalPoint(triangle.pointB);
            m_unk_10.addInternalPoint(triangle.pointC);
        }

        if (m_componentCollision->m_unk_4) {
            m_triLooseOctTree = new CTriLooseOctTree();
            m_triLooseOctTree->SetTriangles(m_unk_38);
        }
    } else {
        printf("assert %s failed(%d) %s\n", "0 && \"No Golbal Collision Component Please !!!\"",
               0x8b,
               "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/Gameplay/Core/Components/CollisionComponent.cpp");
    }
}
