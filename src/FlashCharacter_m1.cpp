#include "game/FlashCharacter.h"
#include "game/FlashManager.h"
#include "game/MyMenuFX.h"
#include "gameswf/cxform.h"
#include "gameswf/edit_text_character.h"
#include "gameswf/matrix.h"
#include <cfloat>
#include <cstring>

bool FlashCharacter::validate() const
{
    if (!m_myMenuFX) {
        return false;
    }

    if (!m_edit_text_character ||
        (m_edit_text_character->m_unk_94 == 0 &&
         (m_edit_text_character->m_smart_ptr_proxy.get_ptr() != NULL ||
          m_edit_text_character->m_unk_38 != -1)) ||
        !m_edit_text_character->gameswf::character::m_tu_string->c_str() ||
        *m_edit_text_character->gameswf::character::m_tu_string != *this) {
        const_cast<FlashCharacter *>(this)->m_edit_text_character =
            static_cast<gameswf::edit_text_character *>(m_myMenuFX->Find(c_str()));
    }

    return m_edit_text_character != NULL;
}

void FlashCharacter::SetScaleAndRotation(float scaleX, float scaleY, float rotation)
{
    if (!validate()) {
        return;
    }

    gameswf::matrix m = *m_edit_text_character->m_matrix;
    m.set_scale_rotation(scaleX, scaleY, rotation);
    m_edit_text_character->set_matrix(m);
}

void FlashCharacter::SetAlpha(float alpha)
{
    if (!validate()) {
        return;
    }

    gameswf::cxform transform = *m_edit_text_character->m_unk_48;
    if (!(alpha >= -FLT_MAX && alpha <= FLT_MAX)) {
        alpha = 0.0f;
    }
    transform.m_unk_18 = alpha;
    m_edit_text_character->set_cxform(transform);
}

void FlashCharacter::SetText(const char *text, bool parseHtml, bool resize)
{
    float spacing;
    if (!validate()) {
        return;
    }

    if (m_unk_20) {
        if (FlashManager::GetInstance()->GetLetterSpacing(c_str(), spacing)) {
            m_edit_text_character->m_unk_1B0 = spacing;
        }
    }

    gameswf::edit_text_character *edit = m_edit_text_character;
    if (m_unk_24 > 0.0f) {
        edit->m_unk_194 = m_unk_24;
    } else {
        if (resize) {
            float reduction = m_flashManager->GetCurrSizeReduction();
            edit->Resize(reduction);
        }
        m_unk_24 = edit->m_unk_194;
    }

    m_myMenuFX->SetText(m_edit_text_character, text, parseHtml);
}

FlashCharacter &FlashCharacter::operator=(const char *name)
{
    if (name) {
        gameswf::tu_string::operator=(name);
        m_flashManager = FlashManager::GetInstance();
        m_myMenuFX = m_flashManager->m_myMenuFX;
        m_edit_text_character = NULL;
        m_unk_20 = false;
    } else {
        clear();
        m_hash = 0xffffff;
        m_flashManager = NULL;
        m_myMenuFX = NULL;
        m_edit_text_character = NULL;
    }
    m_unk_24 = 0.0f;
    return *this;
}

const char *FlashCharacter::GetName() const
{
    return c_str();
}

void FlashCharacter::SetText(const char *text, bool parseHtml)
{
    if (!validate()) {
        return;
    }

    if (m_unk_20) {
        float spacing;
        if (FlashManager::GetInstance()->GetLetterSpacing(c_str(), spacing)) {
            m_edit_text_character->m_unk_1B0 = spacing;
        }
    }

    m_myMenuFX->SetText(m_edit_text_character, text, parseHtml);
}

FlashCharacter::FlashCharacter(const char *name, bool hasLetterSpacing)
    : m_unk_24(0.0f)
{
    *this = name;
    m_unk_20 = hasLetterSpacing;
}

FlashCharacter::FlashCharacter()
    : m_flashManager(NULL)
    , m_myMenuFX(NULL)
    , m_edit_text_character(NULL)
    , m_unk_20(false)
    , m_unk_24(0.0f)
{
}
