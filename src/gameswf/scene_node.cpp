#include "gameswf/scene_node.h"
#include "functions.h"
#include "globals.h"
#include "gameswf/character.h"
#include "gameswf/matrix.h"
#include "gameswf/player.h"
#include "gameswf/player_context.h"
#include "gameswf/root.h"
#include "glitch/IDevice.h"
#include "glitch/core/irrMath.h"
#include "glitch/core/position2d.h"
#include "glitch/scene/CSceneCollisionManager.h"
#include "glitch/scene/CSceneManager.h"
#include "glitch/video/IVideoDriver.h"
#include <cfloat>

namespace gameswf {

template<> void weak_ptr<character>::check_proxy() const;

using namespace glitch;

// Where the ray hits our rectangle: u and v run from 0 to 1 along its edges. The search is the one of Irrlicht's collision manager.
bool scene_node::get_collision_uv(core::line3df &ray, point &uv)
{
    core::matrix4 transformation(m_unk_118->getAbsoluteTransformation());

    core::triangle3df triangles[2];
    for (int i = 0; i != 2; ++i) {
        transformation.transformVect(triangles[i].pointA, m_triangles[i].pointA);
        transformation.transformVect(triangles[i].pointB, m_triangles[i].pointB);
        transformation.transformVect(triangles[i].pointC, m_triangles[i].pointC);
    }

    const core::vector3df direction = ray.getVector().normalize();
    core::vector3df intersection;
    float nearest;
    bool found = false;
    const float rayLength = ray.getLengthSQ();

    const float minX = core::min_(ray.start.X, ray.end.X);
    const float maxX = core::max_(ray.start.X, ray.end.X);
    const float minY = core::min_(ray.start.Y, ray.end.Y);
    const float maxY = core::max_(ray.start.Y, ray.end.Y);
    const float minZ = core::min_(ray.start.Z, ray.end.Z);
    const float maxZ = core::max_(ray.start.Z, ray.end.Z);
    nearest = FLT_MAX;

    for (int i = 0; i != 2; ++i) {
        const core::triangle3df &triangle = triangles[i];

        const bool isFlag30 = minX > triangle.pointA.X && minX > triangle.pointB.X && minX > triangle.pointC.X;
        if (isFlag30)
            continue;
        const bool outX = maxX < triangle.pointA.X && maxX < triangle.pointB.X && maxX < triangle.pointC.X;
        if (outX)
            continue;
        const bool isFlag31 = minY > triangle.pointA.Y && minY > triangle.pointB.Y && minY > triangle.pointC.Y;
        if (isFlag31)
            continue;
        const bool isFlag33 = maxY < triangle.pointA.Y && maxY < triangle.pointB.Y && maxY < triangle.pointC.Y;
        if (isFlag33)
            continue;
        const bool isFlag36 = minZ > triangle.pointA.Z && minZ > triangle.pointB.Z && minZ > triangle.pointC.Z;
        if (isFlag36)
            continue;
        const bool isFlag38 = maxZ < triangle.pointA.Z && maxZ < triangle.pointB.Z && maxZ < triangle.pointC.Z;
        if (isFlag38)
            continue;

        if (ray.start.getDistanceFromSQ(triangle.pointA) >= nearest
            && ray.start.getDistanceFromSQ(triangle.pointB) >= nearest
            && ray.start.getDistanceFromSQ(triangle.pointC) >= nearest)
            continue;

        if (triangle.getIntersectionWithLine(ray.start, direction, intersection)) {
            const float distance = intersection.getDistanceFromSQ(ray.start);
            const float distanceToEnd = intersection.getDistanceFromSQ(ray.end);

            if (distance < rayLength && distanceToEnd < rayLength && distance < nearest) {
                nearest = distance;
                found = true;
            }
        }
    }

    if (found) {
        transformation.makeInverse();
        core::vector3df transformed = intersection;
        transformation.transformVect(transformed);
        intersection = transformed;

        const core::vector3df &corner = m_corners[m_cornerIndices[1]];
        const core::vector3df edgeU = m_corners[m_cornerIndices[3]] - corner;
        const core::vector3df edgeV = m_corners[m_cornerIndices[0]] - corner;
        const core::vector3df position = intersection - corner;
        uv.m_unk_0 = edgeU.dotProduct(position) / edgeU.getLengthSQ();
        uv.m_unk_4 = edgeV.dotProduct(position) / edgeV.getLengthSQ();
    }
    return found;
}

static inline bool matrices_equal(const glitch::core::CMatrix4<float> &a, const glitch::core::CMatrix4<float> &b)
{
    if (a.definitelyIdentityMatrix && b.definitelyIdentityMatrix)
        return true;
    for (int i = 0; i < 16; ++i) {
        const float bv = b.M[i];
        if (bv != a.M[i])
            return false;
    }
    return true;
}

void scene_node::update_inverse_transform()
{
    root *movie = m_player->get_root();
    const float mouseY = movie->m_unk_4C;
    const float mouseX = movie->m_unk_48;

    if (mouseX != m_lastMouse.m_unk_0 || mouseY != m_lastMouse.m_unk_4
        || !matrices_equal(m_unk_118->getAbsoluteTransformation(), m_lastTransformation)) {
        scene::ISceneCollisionManager *collisionManager
            = static_cast<video::IVideoDriver *>(m_player->m_context->m_unk_28)->m_device->m_unk_1C->m_sceneCollisionManager;
        core::position2d<int> mouse(static_cast<int>(mouseX), static_cast<int>(mouseY));
        core::line3df ray = collisionManager->getRayFromScreenCoordinates(mouse);

        point uv;
        if (get_collision_uv(ray, uv)) {
            m_point = point(uv.m_unk_0 * m_player->get_root()->m_unk_1C, uv.m_unk_4 * m_player->get_root()->m_unk_20);
            m_player->get_root()->screen_to_logical(m_point);
        } else {
            m_point.m_unk_4 = -100000.0f;
            m_point.m_unk_0 = -100000.0f;
        }
    }

    m_lastTransformation = m_unk_118->getAbsoluteTransformation();
    m_lastMouse.m_unk_4 = mouseY;
    m_lastMouse.m_unk_0 = mouseX;
}

void scene_node::get_local_mouse(character *ch, float &x, float &y)
{
    update_inverse_transform();

    const float TWIPS_PER_PIXEL = 20.0f;
    point position(m_point.m_unk_0, m_point.m_unk_4);
    position.m_unk_0 *= TWIPS_PER_PIXEL;
    position.m_unk_4 *= TWIPS_PER_PIXEL;
    point local = position;
    if (ch->m_smart_ptr_proxy.get_ptr()) {
        ch->m_smart_ptr_proxy.get_ptr()->get_world_matrix()->transform_by_inverse(&local, position);
    }
    x = local.m_unk_0;
    y = local.m_unk_4;
}

void scene_node::get_world_mouse(int &x, int &y)
{
    update_inverse_transform();
    x = static_cast<int>(m_point.m_unk_0);
    y = static_cast<int>(m_point.m_unk_4);
}

}
