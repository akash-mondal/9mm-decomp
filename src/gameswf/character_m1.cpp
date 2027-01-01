#include "gameswf/character.h"
#include "gameswf/point.h"
#include "gameswf/scene_node.h"
#include <float.h>

namespace gameswf {

float fclamp(float, float, float);

static inline float finite(float value)
{
    return value >= -FLT_MAX && value <= FLT_MAX ? value : 0.0f;
}

void character::do_mouse_drag()
{
    drag_state drag;
    int mouse_x;
    int mouse_y;
    int buttons;
    get_drag_state(&drag);

    if (drag.m_character != this) {
        return;
    }

    m_unk_9D = true;

    get_root_movie()->get_mouse_state(&mouse_x, &mouse_y, &buttons);

    for (character *current = this; current != NULL;
         current = current->m_smart_ptr_proxy.get_ptr()) {
        if (current->m_custom != NULL) {
            scene_node *node = current->m_custom->m_scene_node;
            if (node != NULL) {
                node->get_world_mouse(mouse_x, mouse_y);
                break;
            }
        }
    }

    point world_mouse(mouse_x * 20.0f, mouse_y * 20.0f);

    matrix world_matrix = *get_world_matrix();
    point local_mouse;
    world_matrix.transform_by_inverse(&local_mouse, world_mouse);

    if (drag.m_unk_5) {
        matrix parent_world_matrix;
        if (m_smart_ptr_proxy.get_ptr() != NULL) {
            parent_world_matrix = *m_smart_ptr_proxy.get_ptr()->get_world_matrix();
        }

        point parent_mouse;
        parent_world_matrix.transform_by_inverse(&parent_mouse, world_mouse);

        matrix local = *m_matrix;
        local.m_unk_8 = finite(parent_mouse.m_unk_0);
        local.m_unk_14 = finite(parent_mouse.m_unk_4);

        if (drag.m_unk_6) {
            local.m_unk_8 = finite(fclamp(local.m_unk_8, drag.m_unk_8 * 20.0f,
                                          drag.m_unk_10 * 20.0f));
            local.m_unk_14 = finite(fclamp(local.m_unk_14, drag.m_unk_C * 20.0f,
                                           drag.m_unk_14 * 20.0f));
        }

        set_matrix(local);
    } else {
        if (!drag.m_unk_4) {
            float ox = world_mouse.m_unk_0;
            ox -= m_matrix->m_unk_8;
            drag.m_unk_18 = ox;
            float oy = world_mouse.m_unk_4;
            oy -= m_matrix->m_unk_14;
            drag.m_unk_1C = oy;
            drag.m_unk_4 = true;
            set_drag_state(drag);
        }

        matrix local = *m_matrix;
        local.m_unk_8 = finite(world_mouse.m_unk_0 - drag.m_unk_18);
        local.m_unk_14 = finite(world_mouse.m_unk_4 - drag.m_unk_1C);

        if (drag.m_unk_6) {
            local.m_unk_8 = finite(fclamp(local.m_unk_8, drag.m_unk_8 * 20.0f,
                                          drag.m_unk_10 * 20.0f));
            local.m_unk_14 = finite(fclamp(local.m_unk_14, drag.m_unk_C * 20.0f,
                                           drag.m_unk_14 * 20.0f));
        }

        set_matrix(local);
    }
}

}
