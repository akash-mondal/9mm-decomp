#include "game/CMinigameControls.h"

namespace glitch {
namespace core {
void tolower(char *destination, const char *source);
}
}

void PlayBeginSound();

void CMinigameControls::start(std::string command, std::string target,
                              int count, std::string word, int time,
                              std::string text, int limit,
                              std::string subtitle)
{
    m_unk_14 = true;
    m_unk_10.assign(command);
    m_unk_18.assign(target);
    m_unk_20 = 1;
    m_unk_24 = count;
    m_unk_28 = time;
    m_unk_2C = limit;
    m_unk_30.assign(word);
    m_unk_34.assign(text);
    m_unk_38.assign(subtitle);
    m_unk_3C = false;
    m_unk_1C = 0;
    m_unk_40 = 0;

    char *commandChars = &m_unk_10[0];
    glitch::core::tolower(commandChars, commandChars);
    char *targetChars = &m_unk_18[0];
    glitch::core::tolower(targetChars, targetChars);

    m_unk_44 = -1;
    m_unk_48 = -1;
    setupHud();
    PlayBeginSound();
}

CMinigameControls::~CMinigameControls()
{
}

void CMinigameControls::Update(int)
{
}

int CMinigameControls::GetType() const
{
    return 0x1d;
}
