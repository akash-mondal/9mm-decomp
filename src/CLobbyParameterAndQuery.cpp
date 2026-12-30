#include "game/CLobbyParameterAndQuery.h"

extern "C" {
char *XP_API_ITOA(int value, char *string, int radix);
}

void CLobbyParameterAndQuery::AddQueryMaxPlayerCount(compareOptT option, int count)
{
    m_unk_40 = option;
    m_unk_44 = count;
}

int CLobbyParameterAndQuery::AddQueryCondition(int index, compareOptT option, int value)
{
    char valueString[32] = {0};
    AddQueryCondition(index, option, XP_API_ITOA(value, valueString, 10));
    return 0;
}
