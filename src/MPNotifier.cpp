#include "game/MPNotifier.h"
#include "game/FlashCharacter.h"
#include <queue>
#include "functions.h"
#include "globals.h"

void MPNotifier::Init()
{
    m_unk_84->SetVisible(true);
    m_unk_88->SetVisible(true);
}

void MPNotifier::ShowNotification(const MPNotifier::Notification &notification)
{
    m_unk_78->SetVisible(true);
    m_unk_78->SetText(reinterpret_cast<const char *>(&notification), false);
}

void MPNotifier::ShowXPNotification(const MPNotifier::Notification &notification)
{
    m_unk_7C->SetVisible(true);
    m_unk_7C->SetText(reinterpret_cast<const char *>(&notification), false);
}

MPNotifier::MPNotifier()
    : m_unk_8C(0)
{
    m_unk_78 = new FlashCharacter("txt_mpnotify", false);
    m_unk_7C = new FlashCharacter("txt_xp", false);
    m_unk_80 = new FlashCharacter("mp_notify", false);
    m_unk_84 = new FlashCharacter("txt_player1", false);
    m_unk_88 = new FlashCharacter("txt_player2", false);
}

MPNotifier::~MPNotifier()
{
    FlashCharacter *flashCharacter = m_unk_78;
    if (flashCharacter) {
        delete flashCharacter;
        m_unk_78 = 0;
    }
    flashCharacter = m_unk_7C;
    if (flashCharacter) {
        delete flashCharacter;
        m_unk_7C = 0;
    }
    flashCharacter = m_unk_80;
    if (flashCharacter) {
        delete flashCharacter;
        m_unk_80 = 0;
    }
    flashCharacter = m_unk_84;
    if (flashCharacter) {
        delete flashCharacter;
        m_unk_84 = 0;
    }
    flashCharacter = m_unk_88;
    if (flashCharacter) {
        delete flashCharacter;
        m_unk_88 = 0;
    }
}
