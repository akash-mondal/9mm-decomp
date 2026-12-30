#include "game/RenderFX.h"

RenderFX::DepthSearchData::~DepthSearchData()
{
    m_unk_10.release_buffer();
    m_unk_0.release_buffer();
}

void RenderFX::DepthSearchData::Init(gameswf::character *character, const char *name)
{
    m_unk_10.resize(0);
    m_unk_0.resize(0);
    int entryCount = m_unk_10.m_unk_4;
    m_unk_0.push_back(entryCount);

    DepthSearchEntry entry = { character, name };
    m_unk_10.push_back(entry);
}
