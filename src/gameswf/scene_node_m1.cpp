// gameswf/scene_node_m1.cpp
#include "gameswf/scene_node.h"
#include "gameswf/player.h"
#include "gameswf/root.h"
#include "gameswf/point.h"
#include "glitch/core/CMatrix4.h"
#include "glitch/core/line3d.h"
#include "glitch/core/position2d.h"
#include "glitch/scene/ISceneNode.h"
#include "glitch/scene/CSceneManager.h"
#include "glitch/scene/ICameraSceneNode.h"
#include "glitch/video/IVideoDriver.h"
#include "glitch/IDevice.h"
#include <cstring>

namespace gameswf {

void scene_node::update_inverse_transform()
{
    root *r = m_player->get_root();
    float mouseY = r->m_unk_4C;
    float mouseX = r->m_unk_48;

    glitch::scene::ISceneNode *node = reinterpret_cast<glitch::scene::ISceneNode *>(m_unk_118);
    bool changed = false;
    if (mouseX != m_unk_240 || mouseY != m_unk_244) {
        changed = true;
    } else {
        const glitch::core::matrix4 &mat = node->getAbsoluteTransformation();
        if (!mat.definitelyIdentityMatrix || !m_unk_200) {
            const float *cached = reinterpret_cast<const float *>(pad_1C0);
            for (int i = 0; i < 16; ++i) {
                if (mat.M[i] != cached[i]) {
                    changed = true;
                    break;
                }
            }
        }
    }

    if (changed) {
        glitch::video::IVideoDriver *driver = reinterpret_cast<glitch::video::IVideoDriver *>(
            reinterpret_cast<unsigned char *>(m_player->m_display_list.m_unk_0) + 0);
        struct RayCaster {
            virtual void pad0();
            virtual void pad1();
            virtual void pad2();
            virtual void pad3();
            virtual void pad4();
            virtual glitch::core::line3df getRayFromScreenCoordinates(const glitch::core::position2d<int> &, glitch::scene::ICameraSceneNode *);
        };
        (void)driver;
        unsigned char *p0 = reinterpret_cast<unsigned char *>(m_player->m_display_list.m_unk_0);
        unsigned char *p1 = *reinterpret_cast<unsigned char **>(p0 + 0x28);
        unsigned char *p2 = *reinterpret_cast<unsigned char **>(p1 + 0xac);
        unsigned char *p3 = *reinterpret_cast<unsigned char **>(p2 + 0x1c);
        RayCaster *caster = *reinterpret_cast<RayCaster **>(p3 + 0x2c);

        glitch::core::position2d<int> screenPos(static_cast<int>(mouseX), static_cast<int>(mouseY));
        glitch::core::line3df ray = caster->getRayFromScreenCoordinates(screenPos, 0);

        point uv;
        uv.m_unk_0 = 0.0f;
        uv.m_unk_4 = 0.0f;
        if (get_collision_uv(ray, uv)) {
            float y = uv.m_unk_4;
            y *= static_cast<float>(m_player->get_root()->m_unk_20);
            float x = uv.m_unk_0;
            x *= static_cast<float>(m_player->get_root()->m_unk_1C);
            m_point.m_unk_4 = y;
            m_point.m_unk_0 = x;
            m_player->get_root()->screen_to_logical(m_point);
        } else {
            m_point.m_unk_4 = -100000.0f;
            m_point.m_unk_0 = -100000.0f;
        }
    }

    const glitch::core::matrix4 &mat = node->getAbsoluteTransformation();
    std::memcpy(pad_1C0, &mat, 0x41);
    m_unk_244 = mouseY;
    m_unk_240 = mouseX;
}

}
