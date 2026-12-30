#include "game/GLXPlayerUserFriend.h"
#include "functions.h"
#include "globals.h"

int GLXPlayerUserFriend::GetFriendsCount()
{
    return m_friendsCount;
}

wchar_t *GLXPlayerUserFriend::GetName(int value)
{
    if (m_unk_44 && 0 <= value && (m_friendsCount - 1) >= value) {
        return reinterpret_cast<int *>(m_unk_44[value]);
    }
    return 0;
}

int GLXPlayerUserFriend::GetState(int value)
{
    if (m_unk_58 && 0 <= value && m_friendsCount >= value) {
        return m_unk_58[value];
    }
    return -1;
}
