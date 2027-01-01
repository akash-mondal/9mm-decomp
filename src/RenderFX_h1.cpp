// Dungeon Hunter 2 reconstruction: github.com/AdamCelermajer/DH_sc
#include "game/RenderFX.h"
#include "gameswf/matrix.h"
#include "gameswf/point.h"
#include <float.h>

gameswf::point GetLocalPosition(gameswf::character *character, float x, float y);
bool CanHandleMouseEvent(gameswf::character *character);

static inline const char *CharacterName(const gameswf::character *character)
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
    point.m_unk_0 = input.m_unk_0 * matrix.m_unk_0 + input.m_unk_4 * matrix.m_unk_4 + matrix.m_unk_8;
    point.m_unk_4 = input.m_unk_0 * matrix.m_unk_C + input.m_unk_4 * matrix.m_unk_10 + matrix.m_unk_14;
    return point;
}

static inline void InitEvent(RenderFX::Event &event, gameswf::character *character, unsigned int type, int controller)
{
    event.m_unk_C = event.m_unk_10 = 0.0f;
    event.m_unk_14 = 0.0f;
    event.m_unk_18 = 0;
    event.m_unk_8 = type;
    event.m_character = character;
    event.m_name = CharacterName(character);
    event.m_unk_25[0] = 0;
    event.m_unk_1C = 0;
    event.m_unk_24 = false;
    event.m_unk_20 = controller;
}

static inline void SetPointer(gameswf::root *root, float x, float y)
{
    root->m_unk_48 = x;
    root->m_unk_4C = y;
}

void RenderFX::UpdateCursor(RenderFX::Cursor &cursor, int index)
{
    if (static_cast<unsigned int>(index) >= 4)
        return;

    const RenderFX::Cursor previous = m_controller[index].m_unk_0;
    m_controller[index].m_unk_0 = cursor;

    gameswf::point logical(cursor.m_unk_0, cursor.m_unk_4);
    SetPointer(m_root.m_traits_info, logical.m_unk_0, logical.m_unk_4);
    m_root->m_unk_50 = index;
    m_root->screen_to_logical(logical);
    const float x = logical.m_unk_0;
    const float y = logical.m_unk_4;

    if (m_controller[index].m_unk_18.m_traits_info) {
        gameswf::matrix matrix;
        ConcatenateTranslation(matrix, x * 20.0f, y * 20.0f);
        matrix.set_scale_rotation(1.0f, 1.0f, cursor.m_unk_8);
        m_controller[index].m_unk_18->set_matrix(matrix);
    }

    if (!m_controller[index].m_unk_24)
        return;
    const bool isLocked = !m_character || ((m_inputBehavior & 0x20) && m_controller[index].m_unk_1C != static_cast<gameswf::character *>(NULL));
    if (isLocked)
        return;
    m_root->notify_mouse_state(static_cast<int>(x), static_cast<int>(y), 0);

    const bool pressed = cursor.m_unk_C != 0 && previous.m_unk_C == 0;
    const bool released = cursor.m_unk_C == 0 && previous.m_unk_C != 0;
    const bool moved = cursor.m_unk_C != 0 && (previous.m_unk_0 != cursor.m_unk_0 || previous.m_unk_4 != cursor.m_unk_4);

    gameswf::smart_ptr<gameswf::character> root((m_inputBehavior & 4) ? m_root->m_root_movie : gameswf::smart_ptr<gameswf::character>(m_character));
    gameswf::smart_ptr<gameswf::character> hit(root->get_topmost_mouse_entity(x * 20.0f, y * 20.0f));
    gameswf::smart_ptr<gameswf::character> oldFocus(m_controller[index].m_unk_10.m_traits_info);

    if (!m_controller[index].m_unk_20.m_traits_info) {
        const int behavior = m_inputBehavior;
        if (pressed || !(behavior & 0x10) || ((behavior & 0x80) && moved && hit.m_traits_info))
            SetFocus(hit.m_traits_info, index);
    } else {
        if ((m_inputBehavior & 0x80) && hit.m_traits_info && moved)
            SetFocus(hit.m_traits_info, index);
    }
    if (pressed || released) {
        if (m_controller[index].m_unk_10.m_traits_info != m_controller[index].m_unk_1C.m_traits_info)
            m_controller[index].m_unk_1C.set_ref(0);
    }
    if (m_controller[index].m_unk_20.m_traits_info && !CanHandleMouseEvent(m_controller[index].m_unk_20.m_traits_info))
        m_controller[index].m_unk_20.set_ref(0);

    if (oldFocus.m_traits_info != m_controller[index].m_unk_10.m_traits_info) {
        if (m_controller[index].m_unk_14.m_traits_info && CanHandleMouseEvent(m_controller[index].m_unk_14.m_traits_info)) {
            RenderFX::Event event;
            const gameswf::point position = GetLocalPosition(m_controller[index].m_unk_14.m_traits_info, x, y);
            InitEvent(event, m_controller[index].m_unk_14.m_traits_info, 9, index);
            event.m_unk_18 = cursor.m_unk_C;
            event.m_unk_C = position.m_unk_0;
            event.m_unk_10 = position.m_unk_4;
            if (m_unk_FC->CanHandleEvent(event))
                SendEvent(event);
        }
        if (hit.m_traits_info && CanHandleMouseEvent(hit.m_traits_info)) {
            RenderFX::Event event;
            const gameswf::point position = GetLocalPosition(hit.m_traits_info, x, y);
            InitEvent(event, hit.m_traits_info, 8, index);
            event.m_unk_18 = cursor.m_unk_C;
            event.m_unk_C = position.m_unk_0;
            event.m_unk_10 = position.m_unk_4;
            if (m_unk_FC->CanHandleEvent(event))
                SendEvent(event);
        }
    }

    if (moved && m_controller[index].m_unk_10.m_traits_info) {
        if (m_controller[index].m_unk_10.m_traits_info == m_controller[index].m_unk_14.m_traits_info
            && hit.m_traits_info != m_controller[index].m_unk_10.m_traits_info
            && CanHandleMouseEvent(m_controller[index].m_unk_10.m_traits_info)) {
            RenderFX::Event event;
            InitEvent(event, m_controller[index].m_unk_10.m_traits_info, 11, index);
            const gameswf::point position = GetLocalPosition(m_controller[index].m_unk_10.m_traits_info, x, y);
            event.m_unk_18 = cursor.m_unk_C;
            event.m_unk_C = position.m_unk_0;
            event.m_unk_10 = position.m_unk_4;
            if (m_unk_FC->CanHandleEvent(event))
                SendEvent(event);
        }
        if (m_controller[index].m_unk_14.m_traits_info != m_controller[index].m_unk_10.m_traits_info
            && hit.m_traits_info == m_controller[index].m_unk_10.m_traits_info
            && CanHandleMouseEvent(hit.m_traits_info)) {
            RenderFX::Event event;
            InitEvent(event, m_controller[index].m_unk_10.m_traits_info, 10, index);
            const gameswf::point position = GetLocalPosition(m_controller[index].m_unk_10.m_traits_info, x, y);
            event.m_unk_18 = cursor.m_unk_C;
            event.m_unk_C = position.m_unk_0;
            event.m_unk_10 = position.m_unk_4;
            if (m_unk_FC->CanHandleEvent(event))
                SendEvent(event);
        }
    }
    m_controller[index].m_unk_14.set_ref(hit.m_traits_info);

    gameswf::smart_ptr<gameswf::character> focus(m_controller[index].m_unk_10.m_traits_info);
    if (focus.m_traits_info && CanHandleMouseEvent(focus.m_traits_info)) {
        const gameswf::matrix world = *focus->get_world_matrix();
        gameswf::matrix inverse;
        inverse.set_inverse(world);
        const gameswf::point local = TransformPoint(inverse, gameswf::point(x * 20.0f, y * 20.0f));

        if (pressed) {
            const bool isMissed = !(m_inputBehavior & 1) && !hit.m_traits_info;
            if (!isMissed) {
                if (!(m_inputBehavior & 0x40))
                    GotoFrame(focus.m_traits_info, "pressed", true);
                RenderFX::Event event;
                InitEvent(event, focus.m_traits_info, 4, index);
                event.m_unk_18 = cursor.m_unk_C;
                event.m_unk_C = local.m_unk_0;
                event.m_unk_10 = local.m_unk_4;
                SendEvent(event);
                m_controller[index].m_unk_20.set_ref(focus.m_traits_info);
            } else {
                ResetFocus(index);
            }
        } else if (released) {
            const bool isOutside = !(m_inputBehavior & 1) && hit.m_traits_info != focus.m_traits_info;
            if (isOutside) {
                RenderFX::Event event;
                InitEvent(event, focus.m_traits_info, 7, index);
                event.m_unk_18 = cursor.m_unk_C;
                event.m_unk_C = local.m_unk_0;
                event.m_unk_10 = local.m_unk_4;
                SendEvent(event);
                ResetFocus(index);
            } else {
                RenderFX::Event event;
                InitEvent(event, focus.m_traits_info, 6, index);
                event.m_unk_18 = cursor.m_unk_C;
                event.m_unk_C = local.m_unk_0;
                event.m_unk_10 = local.m_unk_4;
                if (m_unk_FC->CanHandleEvent(event)) {
                    bool clicked = false;
                    if (!(m_inputBehavior & 0x40)) {
                        clicked = GotoFrame(focus.m_traits_info, "released", true);
                        if (!clicked)
                            clicked = GotoFrame(focus.m_traits_info, "clicked", true);
                    }
                    SendEvent(event);
                    if (clicked) {
                        m_controller[index].m_unk_1C.set_ref(focus.m_traits_info);
                    } else {
                        RenderFX::Event clickEvent;
                        InitEvent(clickEvent, focus.m_traits_info, 2, index);
                        clickEvent.m_unk_C = local.m_unk_0;
                        clickEvent.m_unk_10 = local.m_unk_4;
                        SendEvent(clickEvent);
                    }
                }
            }
            m_controller[index].m_unk_20.set_ref(0);
        } else if (moved) {
            if (!(m_inputBehavior & 0x40)) {
                RenderFX::Event event;
                InitEvent(event, focus.m_traits_info, 5, index);
                event.m_unk_18 = cursor.m_unk_C;
                event.m_unk_C = local.m_unk_0;
                event.m_unk_10 = local.m_unk_4;
                SendEvent(event);
            }
            m_controller[index].m_unk_20.set_ref(focus.m_traits_info);
        } else if (!(m_inputBehavior & 1) && !hit.m_traits_info && !m_controller[index].m_unk_20.m_traits_info) {
            ResetFocus(index);
        }
    }
}
