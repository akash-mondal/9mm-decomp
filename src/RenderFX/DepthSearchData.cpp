#include "game/RenderFX.h"
#include "functions.h"
#include "globals.h"

void RenderFX::DepthSearchData::Init(gameswf::character *character, const char *name)
{
    m_unk_10.resize(0);
    m_unk_0.resize(0);
    int entryCount = m_unk_10.m_unk_4;
    m_unk_0.push_back(entryCount);

    DepthSearchEntry entry = { character, name };
    m_unk_10.push_back(entry);
}

RenderFX::DepthSearchData::~DepthSearchData()
{
}
