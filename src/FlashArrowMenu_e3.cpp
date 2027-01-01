#include <string>
#include <vector>

#include "std.h"
#include "game/FlashArrowMenu.h"
#include "game/FlashManager.h"

extern "C" std::vector<std::string> &
fn_00444578(std::vector<std::string> *, const std::vector<std::string> &);

void FlashArrowMenu::LoadNewContent(std::vector<std::string> &items,
                                    int index, std::string activeSpot)
{
    if (items.empty())
        return;

    FlashManager *manager = FlashManager::GetInstance();
    bool empty = m_unk_10.empty();
    if (!empty)
    {
        for (int i = 0; i < m_unk_10.size(); ++i)
            manager->SetVisible(m_unk_10[i].c_str(), false, false);
    }

    fn_00444578(&m_unk_10, items);
    m_unk_12C = index;
    m_currentMenuIndex = index;
    InitMenu(true, false, false);

    bool noSpot = activeSpot.empty();
    if (!noSpot)
        SetActiveSpot(activeSpot);
}

extern "C" void _ZN14FlashArrowMenuC2EPKciS1_iRSt6vectorISsSaISsEEiibib(
    FlashArrowMenu *, const char *, int, const char *, int,
    std::vector<std::string> &, int, int, char, int, int);

extern "C" void _ZN14FlashArrowMenuC1EPKciS1_iRSt6vectorISsSaISsEEiibib(
                                 FlashArrowMenu *self,
                                 const char *firstButtonText,
                                 int firstButtonFrame,
                                 const char *secondButtonText,
                                 int secondButtonFrame,
                                 std::vector<std::string> &items,
                                 int itemSpacing, int initialIndex,
                                 bool unkFlag, int offset, int isVertical)
{
    _ZN14FlashArrowMenuC2EPKciS1_iRSt6vectorISsSaISsEEiibib(
        self, firstButtonText, firstButtonFrame,
        secondButtonText, secondButtonFrame, items,
        itemSpacing, initialIndex, unkFlag, offset, isVertical);
}
