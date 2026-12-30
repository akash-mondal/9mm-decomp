#include "game/GS_IngameLoading.h"
#include "functions.h"
#include "globals.h"
#include "game/EventManager.h"
#include "game/IEvent.h"

bool GS_IngameLoading::isKindOf(int value)
{
    return value == 7;
}

GS_IngameLoading::~GS_IngameLoading()
{
}

void GS_IngameLoading::Resume()
{
}

void GS_IngameLoading::onEvent(const IEvent *event, const EventManager *eventManager)
{
}

GS_IngameLoading::GS_IngameLoading(bool enabled)
{
    m_unk_14 = -1;
    m_level = 0;
    m_unk_1C = enabled;
    m_unk_20 = 0;
    m_loadingFX = 0;
}
