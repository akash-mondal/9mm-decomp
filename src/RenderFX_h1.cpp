#include "game/RenderFX.h"
#include "gameswf/matrix.h"
#include "gameswf/point.h"
#include <float.h>

gameswf::point GetLocalPosition(gameswf::character *character, float x, float y);
bool CanHandleMouseEvent(gameswf::character *character);

static inline const char* CharacterName(const gameswf::character *character)
{
    return character->m_tu_string->c_str();
}

static inline float ClampFinite(float value)
{
    if (!(value >= -FLT_MAX && value <= FLT_MAX)) {
        return 0.0f;
    }
    return value;
}

static inline void ConcatenateTranslation(gameswf::matrix &matrix, float x, float y)
{
    matrix.m_unk_8 = ClampFinite(matrix.m_unk_4 * y + matrix.m_unk_0 * x + matrix.m_unk_8);
    matrix.m_unk_14 = ClampFinite(matrix.m_unk_C * x + matrix.m_unk_10 * y + matrix.m_unk_14);
}

static inline gameswf::point TransformPoint(const gameswf::matrix &matrix, const gameswf::point &input)
{
    gameswf::point point;
    point.m_unk_0 = input.m_unk_4 * matrix.m_unk_4 + input.m_unk_0 * matrix.m_unk_0 + matrix.m_unk_8;
    point.m_unk_4 = input.m_unk_0 * matrix.m_unk_C + input.m_unk_4 * matrix.m_unk_10 + matrix.m_unk_14;
    return point;
}

static inline void BeginEvent(RenderFX::Event &event, gameswf::character *character, unsigned int type)
{
    event.m_unk_C = 0;
    event.m_unk_10 = 0;
    event.m_unk_14 = 0;
    event.m_unk_18 = 0;
    event.m_unk_8 = type;
    event.m_character = character;
    event.m_name = CharacterName(character);
    event.m_unk_25 = false;
    event.m_unk_1C = 0;
    event.m_unk_24 = false;
}

int RenderFX::UpdateCursor(RenderFX::Cursor &cursor, int index)
{
    volatile char scratch[0x250];
    scratch[0] = 0;
    if (static_cast<unsigned int>(index) >= 4) {
        return 0;
    }

    volatile char scratch[0x1e0];
    scratch[0] = 0;
    RenderFX::Controller &controller = m_controller[index];
    const float lastY = reinterpret_cast<const float &>(controller.m_unk_4);
    const float lastX = reinterpret_cast<const float &>(controller.m_unk_0);
    const int lastButtons = controller.m_unk_C;
    const int cursorC = cursor.m_unk_C;
    controller.m_unk_0 = reinterpret_cast<const int &>(cursor.m_unk_0);
    controller.m_unk_4 = reinterpret_cast<const int &>(cursor.m_unk_4);
    controller.m_unk_8 = reinterpret_cast<const int &>(cursor.m_unk_8);
    controller.m_unk_C = cursorC;

    gameswf::point position(cursor.m_unk_0, cursor.m_unk_4);
    m_root->m_unk_48 = position.m_unk_0;
    m_root->m_unk_4C = position.m_unk_4;
    m_root->m_unk_50 = index;
    m_root->screen_to_logical(position);
    const float x = position.m_unk_0;
    const float y = position.m_unk_4;

    if (controller.m_unk_18.m_traits_info) {
        gameswf::matrix matrix;
        ConcatenateTranslation(matrix, x * 20.0f, y * 20.0f);
        matrix.set_scale_rotation(1.0f, 1.0f, cursor.m_unk_8);
        controller.m_unk_18->set_matrix(matrix);
    }

    if (!controller.m_unk_24 || !m_character || (m_inputBehavior & 0x20 && controller.m_unk_1C.m_traits_info)) {
        return 0;
    }
    m_root->notify_mouse_state(static_cast<int>(x), static_cast<int>(y), 0);

    bool pressed;
    bool released;
    bool moved;
    if (!cursor.m_unk_C) {
        released = lastButtons != 0;
        pressed = false;
        moved = false;
    } else {
        pressed = lastButtons == 0;
        moved = lastX != cursor.m_unk_0 || lastY != cursor.m_unk_4;
        released = false;
    }

    gameswf::smart_ptr<gameswf::character> target((m_inputBehavior & 4)
        ? m_root->m_root_movie.m_traits_info
        : m_character);
    const float hitY = y * 20.0f;
    const float hitX = x * 20.0f;
    gameswf::smart_ptr<gameswf::character> hit(target->get_topmost_mouse_entity(hitX, hitY));
    gameswf::smart_ptr<gameswf::character> previous(controller.m_unk_10.m_traits_info);

    if (!controller.m_unk_20.m_traits_info) {
        if (pressed || !(m_inputBehavior & 0x10) || ((m_inputBehavior & 0x80) && moved && hit.m_traits_info)) {
            SetFocus(hit.m_traits_info, index);
        }
    } else if ((m_inputBehavior & 0x80) && hit.m_traits_info && moved) {
        SetFocus(hit.m_traits_info, index);
    }
    if (pressed || released) {
        if (controller.m_unk_10.m_traits_info != controller.m_unk_1C.m_traits_info) {
            controller.m_unk_1C.set_ref(0);
        }
    }
    if (controller.m_unk_20.m_traits_info && !CanHandleMouseEvent(controller.m_unk_20.m_traits_info)) {
        controller.m_unk_20.set_ref(0);
    }

    if (previous.m_traits_info != controller.m_unk_10.m_traits_info) {
        RenderFX::Event event;
        if (controller.m_unk_14.m_traits_info && CanHandleMouseEvent(controller.m_unk_14.m_traits_info)) {
            const gameswf::point local = GetLocalPosition(controller.m_unk_14.m_traits_info, x, y);
            BeginEvent(event, controller.m_unk_14.m_traits_info, 9);
            event.m_unk_20 = index;
            event.m_unk_18 = cursor.m_unk_C;
            event.m_unk_C = reinterpret_cast<const int &>(local.m_unk_0);
            event.m_unk_10 = reinterpret_cast<const int &>(local.m_unk_4);
            if (m_unk_FC->CanHandleEvent(event)) {
                SendEvent(event);
            }
        }
        if (hit.m_traits_info && CanHandleMouseEvent(hit.m_traits_info)) {
            const gameswf::point local = GetLocalPosition(hit.m_traits_info, x, y);
            BeginEvent(event, hit.m_traits_info, 8);
            event.m_unk_20 = index;
            event.m_unk_18 = cursor.m_unk_C;
            event.m_unk_C = reinterpret_cast<const int &>(local.m_unk_0);
            event.m_unk_10 = reinterpret_cast<const int &>(local.m_unk_4);
            if (m_unk_FC->CanHandleEvent(event)) {
                SendEvent(event);
            }
        }
    }

    if (moved && controller.m_unk_10.m_traits_info) {
        RenderFX::Event event;
        if (controller.m_unk_10.m_traits_info == controller.m_unk_14.m_traits_info
            && hit.m_traits_info != controller.m_unk_10.m_traits_info
            && CanHandleMouseEvent(controller.m_unk_10.m_traits_info)) {
            BeginEvent(event, controller.m_unk_10.m_traits_info, 11);
            event.m_unk_20 = index;
            const gameswf::point local = GetLocalPosition(controller.m_unk_10.m_traits_info, x, y);
            event.m_unk_18 = cursor.m_unk_C;
            event.m_unk_C = reinterpret_cast<const int &>(local.m_unk_0);
            event.m_unk_10 = reinterpret_cast<const int &>(local.m_unk_4);
            if (m_unk_FC->CanHandleEvent(event)) {
                SendEvent(event);
            }
        }
        if (controller.m_unk_14.m_traits_info != controller.m_unk_10.m_traits_info
            && hit.m_traits_info == controller.m_unk_10.m_traits_info
            && CanHandleMouseEvent(hit.m_traits_info)) {
            BeginEvent(event, controller.m_unk_10.m_traits_info, 10);
            event.m_unk_20 = index;
            const gameswf::point local = GetLocalPosition(controller.m_unk_10.m_traits_info, x, y);
            event.m_unk_18 = cursor.m_unk_C;
            event.m_unk_C = reinterpret_cast<const int &>(local.m_unk_0);
            event.m_unk_10 = reinterpret_cast<const int &>(local.m_unk_4);
            if (m_unk_FC->CanHandleEvent(event)) {
                SendEvent(event);
            }
        }
    }
    controller.m_unk_14.set_ref(hit.m_traits_info);

    gameswf::smart_ptr<gameswf::character> focus(controller.m_unk_10.m_traits_info);
    if (focus.m_traits_info && CanHandleMouseEvent(focus.m_traits_info)) {
        const gameswf::matrix world = *focus->get_world_matrix();
        gameswf::matrix inverse;
        inverse.set_inverse(world);
        const gameswf::point local = TransformPoint(inverse, gameswf::point(hitX, hitY));
        const int localX = reinterpret_cast<const int &>(local.m_unk_0);
        const int localY = reinterpret_cast<const int &>(local.m_unk_4);

        if (pressed) {
            if (m_inputBehavior & 1 || hit.m_traits_info) {
                if (!(m_inputBehavior & 0x40)) {
                    GotoFrame(focus.m_traits_info, "pressed", true);
                }
                RenderFX::Event event;
                BeginEvent(event, focus.m_traits_info, 4);
                event.m_unk_20 = index;
                event.m_unk_18 = cursor.m_unk_C;
                event.m_unk_C = localX;
                event.m_unk_10 = localY;
                SendEvent(event);
                controller.m_unk_20.set_ref(focus.m_traits_info);
            } else {
                ResetFocus(index);
            }
        } else if (released) {
            if (!(m_inputBehavior & 1 || hit.m_traits_info == focus.m_traits_info)) {
                RenderFX::Event event;
                BeginEvent(event, focus.m_traits_info, 7);
                event.m_unk_20 = index;
                event.m_unk_18 = cursor.m_unk_C;
                event.m_unk_C = localX;
                event.m_unk_10 = localY;
                SendEvent(event);
                ResetFocus(index);
            } else {
                RenderFX::Event event;
                BeginEvent(event, focus.m_traits_info, 6);
                event.m_unk_20 = index;
                event.m_unk_18 = cursor.m_unk_C;
                event.m_unk_C = localX;
                event.m_unk_10 = localY;
                if (m_unk_FC->CanHandleEvent(event)) {
                    bool clicked = false;
                    if (!(m_inputBehavior & 0x40)) {
                        clicked = GotoFrame(focus.m_traits_info, "released", true);
                        if (!clicked) {
                            clicked = GotoFrame(focus.m_traits_info, "clicked", true);
                        }
                    }
                    SendEvent(event);
                    if (clicked) {
                        controller.m_unk_1C.set_ref(focus.m_traits_info);
                    } else {
                        RenderFX::Event clickEvent;
                        BeginEvent(clickEvent, focus.m_traits_info, 2);
                        clickEvent.m_unk_20 = index;
                        clickEvent.m_unk_18 = cursor.m_unk_C;
                        clickEvent.m_unk_C = localX;
                        clickEvent.m_unk_10 = localY;
                        SendEvent(clickEvent);
                    }
                }
                controller.m_unk_20.set_ref(0);
            }
        } else if (moved) {
            if (!(m_inputBehavior & 0x40)) {
                RenderFX::Event event;
                BeginEvent(event, focus.m_traits_info, 5);
                event.m_unk_20 = index;
                event.m_unk_18 = cursor.m_unk_C;
                event.m_unk_C = localX;
                event.m_unk_10 = localY;
                SendEvent(event);
            }
            controller.m_unk_20.set_ref(focus.m_traits_info);
        } else if (!(m_inputBehavior & 1) && !hit.m_traits_info && !controller.m_unk_20.m_traits_info) {
            ResetFocus(index);
        }
    }
    return 0;
}
