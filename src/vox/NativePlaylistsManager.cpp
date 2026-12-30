// Dungeon Hunter 2 reconstruction: github.com/AdamCelermajer/DH_sc
#include "vox/NativePlaylistsManager.h"
#include "functions.h"
#include "globals.h"
#include "vox/GroupInfos.h"
#include "vox/NativePlaylist.h"
#include "vox/PlaylistElement.h"
#include "vox/PlaylistElementInfos.h"
#include "vox/PlaylistInfos.h"
#include "vox/PlaylistState.h"
#include "vox/RandomGroup.h"
#include "vox/RandomGroupElement.h"
#include "vox/RandomGroupState.h"
#include "vox/SequentialGroup.h"
#include "vox/SequentialGroupState.h"
#include "vox/VoxNew.h"

void *VoxAlloc(unsigned long);

namespace vox {

void NativePlaylistsManager::SetPlaylistToPreviousState(int index)
{
    m_unk_C[index]->SetToPreviousState();
}

PlaylistElement *NativePlaylistsManager::GetPlaylistElement(int index, int mode, int elementIndex)
{
    NativePlaylist *playlist = m_unk_C[index];
    if (mode == 0)
        return playlist->GetPlaylistElement();
    if (mode == 1)
        return playlist->GetCurrentElement();
    if (mode == 2)
        return playlist->GetPlaylistElement(elementIndex);
    return NULL;
}

void NativePlaylistsManager::AddGroup(GroupInfos *infos)
{
    m_unk_C[infos->m_unk_0]->AddGroup(infos);
    m_isValid = m_unk_C[infos->m_unk_0]->IsValid();
}

void NativePlaylist::AddGroup(GroupInfos *infos)
{
    SegmentGroup *group;
    if (infos->m_unk_8 == 0)
        group = new ((VoxMemHint)0, _VoxNewTag()) SequentialGroup(infos, m_unk_4);
    else
        group = new ((VoxMemHint)0, _VoxNewTag()) RandomGroup(infos, m_unk_4);
    if (group)
        m_unk_24.push_back(group);
    else
        m_unk_0 = false;
}

void NativePlaylistsManager::AddPlaylist(int index, PlaylistInfos *infos)
{
    m_unk_C[index] = new ((VoxMemHint)0, _VoxNewTag()) NativePlaylist(infos);
    if (m_unk_C[index])
        ++m_nbPlaylists;
    else
        m_isValid = false;
}

RandomGroup::~RandomGroup()
{
    int count = m_unk_24.size();
    for (int i = 0; i < count; ++i) {
        if (m_unk_24[i])
            VoxFree(m_unk_24[i]);
    }
    std::list<RandomGroupElement *, SAllocator<RandomGroupElement *> >::iterator end = m_unk_30.end();
    for (std::list<RandomGroupElement *, SAllocator<RandomGroupElement *> >::iterator it = m_unk_30.begin(); it != end; ++it) {
        if (*it)
            VoxFree(*it);
    }
}

void RandomGroup::SetState(RandomGroupState *state)
{
    m_unk_14 = state->m_unk_0;
    m_unk_18 = state->m_unk_4;
    m_unk_44 = state->m_unk_8;
    m_unk_48 = state->m_unk_C;
    m_unk_4C = state->m_unk_10;
    m_unk_1C = state->m_unk_14;
    m_unk_20 = state->m_unk_18;
    m_unk_50 = state->m_unk_1C;
    m_unk_54 = state->m_unk_20;

    m_unk_24.clear();
    std::vector<RandomGroupElement *, SAllocator<RandomGroupElement *> >::iterator lastElement = state->m_unk_24->end();
    for (std::vector<RandomGroupElement *, SAllocator<RandomGroupElement *> >::iterator it = state->m_unk_24->begin(); it != lastElement; ++it)
        m_unk_24.push_back(*it);

    m_unk_30.clear();
    std::list<RandomGroupElement *, SAllocator<RandomGroupElement *> >::iterator lastRemoved = state->m_unk_28->end();
    for (std::list<RandomGroupElement *, SAllocator<RandomGroupElement *> >::iterator it = state->m_unk_28->begin(); it != lastRemoved; ++it)
        m_unk_30.push_back(*it);
}

void RandomGroup::SetToPreviousState()
{
    m_unk_14 = m_unk_1C;
    m_unk_18 = m_unk_20;
    m_unk_44 = m_unk_50;
    m_unk_4C = m_unk_54;
    if (m_unk_3C > 0) {
        RandomGroupElement *returned = NULL;
        if (m_unk_58) {
            returned = m_unk_24.back();
            m_unk_24.pop_back();
            m_unk_48 -= returned->m_unk_4;
        }
        m_unk_24.push_back(m_unk_30.back());
        m_unk_48 += m_unk_30.back()->m_unk_4;
        m_unk_30.pop_back();
        if (returned)
            m_unk_30.push_back(returned);
    }
}

int RandomGroup::GetGroupElementPosition()
{
    if (m_unk_18 == 0 || m_unk_14 == 0 || m_unk_44 < 0)
        return -1;

    int position = m_unk_24[m_unk_44]->m_unk_0;
    if (m_unk_3C > 0) {
        m_unk_30.push_back(m_unk_24[m_unk_44]);
        m_unk_48 -= m_unk_24[m_unk_44]->m_unk_4;
        m_unk_24[m_unk_44] = m_unk_24[m_unk_24.size() - 1];
        m_unk_24.pop_back();
        if (static_cast<int>(m_unk_30.size()) > m_unk_3C) {
            m_unk_24.push_back(m_unk_30.front());
            m_unk_48 += m_unk_30.front()->m_unk_4;
            m_unk_30.pop_front();
            m_unk_58 = 1;
        } else {
            m_unk_58 = 0;
        }
    }
    m_unk_20 = m_unk_18;
    --m_unk_18;
    m_unk_54 = m_unk_4C;
    --m_unk_4C;
    if (m_unk_4C == 0) {
        m_unk_1C = m_unk_14;
        --m_unk_14;
    }
    m_unk_50 = m_unk_44;
    m_unk_44 = GetActiveElementIndex();
    return position;
}

void RandomGroup::Reset(int keepLoopCount)
{
    while (m_unk_30.size() != 0) {
        RandomGroupElement *element = m_unk_30.front();
        m_unk_48 += element->m_unk_4;
        m_unk_24.push_back(element);
        m_unk_30.pop_front();
    }
    m_unk_1C = m_unk_14;
    m_unk_14 = m_unk_C;
    m_unk_54 = m_unk_4C;
    m_unk_4C = m_unk_38;
    m_unk_50 = m_unk_44;
    m_unk_44 = GetActiveElementIndex();
    if (keepLoopCount == 0) {
        m_unk_20 = m_unk_18;
        m_unk_18 = m_unk_10;
    }
}

void NativePlaylistsManager::TransposePlaylistParameters(int from, int to)
{
    if (from != to) {
        PlaylistState state;
        NativePlaylist *source = m_unk_C[from];
        NativePlaylist *destination = m_unk_C[to];
        source->GetState(&state);
        destination->SetState(&state);
    }
}

void RandomGroup::SetState(RandomGroup &other)
{
    SegmentGroup::SetState(other);

    int elementCount = other.m_unk_24.size();
    int missing = elementCount - static_cast<int>(m_unk_24.size());
    if (missing > 0) {
        for (int i = 0; i < missing; ++i)
            m_unk_24.push_back(m_unk_30.front());
    } else if (missing < 0) {
        missing = -missing;
        for (int i = 0; i < missing; ++i)
            m_unk_24.push_back(m_unk_30.front());
        m_unk_30.push_front(m_unk_24.back());
    }
    for (int i = 0; i < elementCount; ++i)
        m_unk_24[i] = other.m_unk_24[i];

    std::list<RandomGroupElement *, SAllocator<RandomGroupElement *> >::iterator source = other.m_unk_30.begin();
    std::list<RandomGroupElement *, SAllocator<RandomGroupElement *> >::iterator destination = other.m_unk_30.begin();
    int removedCount = other.m_unk_30.size();
    for (int i = 0; i < removedCount; ++i) {
        **destination = **source;
        ++source;
        ++destination;
    }

    m_unk_40 = other.m_unk_40;
    m_unk_3C = other.m_unk_3C;
    m_unk_48 = other.m_unk_48;
    m_unk_4C = other.m_unk_4C;
    m_unk_54 = other.m_unk_54;
    m_unk_44 = other.m_unk_44;
    m_unk_50 = other.m_unk_50;
    m_unk_58 = other.m_unk_58;
}

void SequentialGroup::SetState(SequentialGroup &value)
{
    SegmentGroup::SetState(value);
    m_unk_30 = value.m_unk_30;
    m_unk_34 = value.m_unk_34;
}

void NativePlaylistsManager::AddPlaylistElement(PlaylistElementInfos *infos)
{
    m_unk_C[reinterpret_cast<int>(infos->m_unk_0)]->AddPlaylistElement(infos);
    m_isValid = m_unk_C[reinterpret_cast<int>(infos->m_unk_0)]->IsValid();
}

int SequentialGroup::PeekAtNextGroupElement(GroupPeekMode mode)
{
    if (mode == GROUP_PEEK_MODE_0 && (m_unk_18 == 0 || m_unk_14 == 0))
        return -1;
    return m_unk_24[m_unk_30];
}

int RandomGroup::PeekAtNextGroupElement(GroupPeekMode)
{
    if (m_unk_44 < 0)
        return -1;
    return m_unk_24[m_unk_44]->m_unk_0;
}

NativePlaylistsManager::NativePlaylistsManager(NativePlaylistsManager &other)
{
    m_isValid = true;
    m_unk_4 = other.m_unk_4;
    m_nbPlaylists = 0;
    m_unk_C = static_cast<NativePlaylist **>(VoxAlloc(other.m_nbPlaylists * sizeof(NativePlaylist *)));
    if (!m_unk_C) {
        m_isValid = false;
        return;
    }
    for (int i = 0; i < other.m_nbPlaylists; ++i) {
        m_unk_C[i] = new ((VoxMemHint)0, _VoxNewTag()) NativePlaylist(*other.m_unk_C[i]);
        if (m_unk_C[i]) {
            ++m_nbPlaylists;
            if (!m_unk_C[i]->IsValid()) {
                m_isValid = false;
                return;
            }
        } else {
            m_isValid = false;
            return;
        }
    }
}

NativePlaylist::NativePlaylist(NativePlaylist &other)
{
    m_unk_0 = true;
    m_unk_4 = other.m_unk_4;
    m_unk_8 = other.m_unk_8;
    m_unk_C = other.m_unk_C;
    m_unk_10 = other.m_unk_10;
    m_unk_14 = other.m_unk_14;
    m_unk_18 = other.m_unk_18;
    m_unk_1C = other.m_unk_1C;
    m_unk_20 = other.m_unk_20;

    std::vector<SegmentGroup *, SAllocator<SegmentGroup *> >::iterator lastGroup = other.m_unk_24.end();
    for (std::vector<SegmentGroup *, SAllocator<SegmentGroup *> >::iterator it = other.m_unk_24.begin(); it != lastGroup; ++it) {
        SegmentGroup *group;
        if ((*it)->m_unk_8 == 0)
            group = new ((VoxMemHint)0, _VoxNewTag()) SequentialGroup(static_cast<SequentialGroup &>(**it));
        else
            group = new ((VoxMemHint)0, _VoxNewTag()) RandomGroup(static_cast<RandomGroup &>(**it));
        if (!group) {
            m_unk_0 = false;
            return;
        }
        if (group->m_unk_4) {
            m_unk_24.push_back(group);
        } else {
            m_unk_0 = false;
            return;
        }
    }

    std::vector<PlaylistElement *, SAllocator<PlaylistElement *> >::iterator lastElement = other.m_unk_30.end();
    for (std::vector<PlaylistElement *, SAllocator<PlaylistElement *> >::iterator it = other.m_unk_30.begin(); it != lastElement;) {
        PlaylistElement *source = *it++;
        m_unk_30.push_back(new ((VoxMemHint)0, _VoxNewTag()) PlaylistElement(*source));
    }
}

RandomGroup::RandomGroup(RandomGroup &other)
    : SegmentGroup(other)
{
    std::vector<RandomGroupElement *, SAllocator<RandomGroupElement *> >::iterator end = other.m_unk_24.end();
    for (std::vector<RandomGroupElement *, SAllocator<RandomGroupElement *> >::iterator it = other.m_unk_24.begin(); it != end;) {
        RandomGroupElement *source = *it++;
        RandomGroupElement *element = new ((VoxMemHint)0, _VoxNewTag()) RandomGroupElement();
        *element = *source;
        m_unk_24.push_back(element);
        ++m_unk_38;
    }
    m_unk_40 = other.m_unk_40;
    m_unk_3C = other.m_unk_3C;
    m_unk_48 = other.m_unk_48;
    m_unk_4C = m_unk_38;
    m_unk_54 = m_unk_38;
    m_unk_44 = GetActiveElementIndex();
    m_unk_50 = -1;
    m_unk_58 = other.m_unk_58;
}

int RandomGroup::GetActiveElementIndex()
{
    int count = m_unk_24.size();
    if (count <= 0)
        return -1;
    int value = rand() % m_unk_48;
    int weight = 0;
    int i = 0;
    do {
        weight += m_unk_24[i]->m_unk_4;
        if (value < weight)
            break;
        ++i;
    } while (i != count);
    return i;
}

SequentialGroup::~SequentialGroup()
{
}

void NativePlaylist::AddPlaylistElement(PlaylistElementInfos *infos)
{
    PlaylistElement *element = new ((VoxMemHint)0, _VoxNewTag()) PlaylistElement();
    element->m_unk_0 = infos->m_unk_C;
    element->m_unk_8 = infos->m_unk_10;
    element->m_unk_C = infos->m_unk_14;
    element->m_unk_10 = infos->m_unk_18;
    m_unk_30.push_back(element);

    if (m_unk_24[infos->m_unk_8]->m_unk_8 == 0) {
        static_cast<SequentialGroup *>(m_unk_24[infos->m_unk_8])->m_unk_24.push_back(static_cast<int>(infos->m_unk_4));
    } else {
        RandomGroupElement randomElement;
        randomElement.m_unk_0 = infos->m_unk_4;
        randomElement.m_unk_4 = infos->m_unk_1C;
        static_cast<RandomGroup *>(m_unk_24[infos->m_unk_8])->AddElement(&randomElement);
    }
    if (!m_unk_24[infos->m_unk_8]->m_unk_4)
        m_unk_0 = false;
}

void RandomGroup::AddElement(RandomGroupElement *source)
{
    RandomGroupElement *element = new ((VoxMemHint)0, _VoxNewTag()) RandomGroupElement();
    *element = *source;
    m_unk_24.push_back(element);
    m_unk_48 += element->m_unk_4;
    ++m_unk_38;
    if (m_unk_40 == -1)
        ++m_unk_3C;
}

SequentialGroup::SequentialGroup(SequentialGroup &other)
    : SegmentGroup(other)
{
    m_unk_30 = other.m_unk_30;
    m_unk_34 = other.m_unk_34;
    std::vector<int, SAllocator<int> >::iterator end = other.m_unk_24.end();
    for (std::vector<int, SAllocator<int> >::iterator it = other.m_unk_24.begin(); it != end; ++it)
        m_unk_24.push_back(*it);
}

void NativePlaylist::SetState(PlaylistState *state)
{
    m_unk_C = state->m_unk_0;
    m_unk_10 = state->m_unk_4;
    m_unk_14 = state->m_unk_8;
    m_unk_18 = state->m_unk_C;
    m_unk_1C = state->m_unk_10;
    m_unk_20 = state->m_unk_14;

    SequentialGroupState sequentialState;
    RandomGroupState randomState;
    int groupCount = m_unk_24.size();
    for (int i = 0; i < groupCount; ++i) {
        if (state->m_unk_18->at(i)->m_unk_8 == 0) {
            static_cast<SequentialGroup *>((*state->m_unk_18)[i])->GetState(&sequentialState);
            static_cast<SequentialGroup *>(m_unk_24[i])->SetState(&sequentialState);
        } else {
            static_cast<RandomGroup *>((*state->m_unk_18)[i])->GetState(&randomState);
            static_cast<RandomGroup *>(m_unk_24[i])->SetState(&randomState);
        }
    }
}

NativePlaylistsManager::~NativePlaylistsManager()
{
    if (m_unk_C) {
        for (int i = 0; i < m_nbPlaylists; ++i) {
            if (m_unk_C[i]) {
                m_unk_C[i]->~NativePlaylist();
                VoxFree(m_unk_C[i]);
            }
        }
        VoxFree(m_unk_C);
        m_unk_C = NULL;
    }
}

NativePlaylist::~NativePlaylist()
{
    int groupCount = m_unk_24.size();
    for (int i = 0; i < groupCount; ++i) {
        if (m_unk_24[i]->m_unk_8 == 0) {
            static_cast<SequentialGroup *>(m_unk_24[i])->~SequentialGroup();
            VoxFree(m_unk_24[i]);
        } else {
            static_cast<RandomGroup *>(m_unk_24[i])->~RandomGroup();
            VoxFree(m_unk_24[i]);
        }
    }
    int elementCount = m_unk_30.size();
    for (int i = 0; i < elementCount; ++i) {
        if (m_unk_30[i])
            VoxFree(m_unk_30[i]);
    }
}

void NativePlaylistsManager::Init(int count)
{
    m_unk_C = static_cast<NativePlaylist **>(VoxAlloc(count * sizeof(NativePlaylist *)));
    if (!m_unk_C)
        m_isValid = false;
}

int SequentialGroup::GetGroupElementPosition()
{
    if (m_unk_18 == 0 || m_unk_14 == 0)
        return -1;
    int position = m_unk_30;
    m_unk_34 = position;
    m_unk_30 = position + 1;
    if (m_unk_30 >= static_cast<int>(m_unk_24.size())) {
        m_unk_30 = 0;
        m_unk_1C = m_unk_14;
        --m_unk_14;
    }
    m_unk_20 = m_unk_18;
    --m_unk_18;
    return m_unk_24[position];
}

void NativePlaylistsManager::SetState(NativePlaylistsManager &other)
{
    m_isValid = other.m_isValid;
    m_unk_4 = other.m_unk_4;
    for (int i = 0; i < m_nbPlaylists; ++i)
        m_unk_C[i]->SetState(*other.m_unk_C[i]);
}

void NativePlaylistsManager::ResetPlaylist(int index)
{
    if (index >= 0)
        m_unk_C[index]->Reset();
}

PlaylistElement *NativePlaylistsManager::PeekAtNextPlaylistElement(int index)
{
    return m_unk_C[index]->PeekAtNextElement();
}

bool NativePlaylistsManager::IsValid()
{
    return m_isValid;
}

int NativePlaylistsManager::GetNbPlaylists()
{
    return m_nbPlaylists;
}

NativePlaylistsManager::NativePlaylistsManager()
{
    m_isValid = true;
    m_unk_4 = 0;
    m_nbPlaylists = 0;
    m_unk_C = NULL;
}

void NativePlaylist::SetState(NativePlaylist &other)
{
    m_unk_0 = other.m_unk_0;
    m_unk_4 = other.m_unk_4;
    m_unk_8 = other.m_unk_8;
    m_unk_C = other.m_unk_C;
    m_unk_10 = other.m_unk_10;
    m_unk_14 = other.m_unk_14;
    m_unk_18 = other.m_unk_18;
    m_unk_1C = other.m_unk_1C;
    m_unk_20 = other.m_unk_20;
    unsigned int groupCount = m_unk_24.size();
    for (unsigned int i = 0; i != groupCount; ++i)
        m_unk_24[i]->SetState(*other.m_unk_24[i]);
}

void NativePlaylist::Reset()
{
    m_unk_18 = m_unk_C;
    m_unk_C = 0;
    m_unk_1C = m_unk_10;
    m_unk_10 = 0;
    m_unk_14 = m_unk_8;
    m_unk_20 = m_unk_14;
    int groupCount = m_unk_24.size();
    for (int i = 0; i < groupCount; ++i)
        m_unk_24[i]->Reset(0);
}

PlaylistElement *NativePlaylist::PeekAtNextElement()
{
    int groupIndex = m_unk_C;
    int loopsLeft = m_unk_14;
    int groupCount = m_unk_24.size();
    if (loopsLeft == 0)
        return NULL;

    int position = -1;
    int tried = 0;
    if (m_unk_4 == 0) {
        position = m_unk_24[groupIndex]->PeekAtNextGroupElement(GROUP_PEEK_MODE_0);
        if (position == -1) {
            ++groupIndex;
            if (groupIndex >= static_cast<int>(m_unk_24.size())) {
                if (loopsLeft == 1)
                    return NULL;
                groupIndex = 0;
            }
            position = m_unk_24[groupIndex]->PeekAtNextGroupElement(GROUP_PEEK_MODE_1);
        }
    } else {
        while (position == -1 && tried < groupCount) {
            position = m_unk_24[groupIndex]->PeekAtNextGroupElement(GROUP_PEEK_MODE_0);
            ++tried;
            if (position == -1 && tried == groupCount) {
                --loopsLeft;
                if (loopsLeft != 0)
                    position = m_unk_24[0]->PeekAtNextGroupElement(GROUP_PEEK_MODE_0);
                groupIndex = 0;
            }
            ++groupIndex;
            if (groupIndex >= groupCount)
                groupIndex = 0;
        }
    }
    if (position < 0)
        return NULL;
    return m_unk_30[position];
}

PlaylistElement *NativePlaylist::GetPlaylistElement()
{
    int groupCount = static_cast<int>(m_unk_24.size());
    if (m_unk_14 == 0) {
        return NULL;
    }

    int elementIndex = -1;
    int tried = 0;

    if (m_unk_4 == 0) {
        elementIndex = m_unk_24[m_unk_C]->GetGroupElementPosition();
        if (elementIndex == -1) {
            m_unk_18 = m_unk_C;
            ++m_unk_C;
            if (m_unk_C >= static_cast<int>(m_unk_24.size())) {
                m_unk_C = 0;
                m_unk_20 = m_unk_14;
                --m_unk_14;
                for (unsigned int i = 0; i < m_unk_24.size(); ++i) {
                    m_unk_24[i]->Reset(1);
                }
            }
            if (m_unk_14 == 0) {
                return NULL;
            }
            elementIndex = m_unk_24[m_unk_C]->GetGroupElementPosition();
        }
    } else {
        while (elementIndex == -1 && tried < groupCount) {
            elementIndex = m_unk_24[m_unk_C]->GetGroupElementPosition();
            ++tried;
            if (elementIndex == -1 && tried == groupCount) {
                m_unk_20 = m_unk_14;
                --m_unk_14;
                for (unsigned int i = 0; i < m_unk_24.size(); ++i) {
                    m_unk_24[i]->Reset(1);
                }
                m_unk_18 = m_unk_C;
                m_unk_C = 0;
                if (m_unk_14 != 0) {
                    elementIndex = m_unk_24[m_unk_C]->GetGroupElementPosition();
                }
            }
            m_unk_18 = m_unk_C;
            if (m_unk_C + 1 < groupCount) {
                m_unk_C = m_unk_C + 1;
            } else {
                m_unk_C = 0;
            }
        }
    }

    if (elementIndex <= -1) {
        return NULL;
    }

    m_unk_1C = m_unk_10;
    m_unk_10 = elementIndex;
    return m_unk_30[elementIndex];
}

void SequentialGroup::SetToPreviousState()
{
    m_unk_14 = m_unk_1C;
    m_unk_18 = m_unk_20;
    m_unk_30 = m_unk_34;
}

void SequentialGroup::SetState(SequentialGroupState *value)
{
    m_unk_14 = value->m_unk_0;
    m_unk_18 = value->m_unk_4;
    m_unk_30 = value->m_unk_8;
    m_unk_1C = value->m_unk_C;
    m_unk_20 = value->m_unk_10;
    m_unk_34 = value->m_unk_14;
}

void SequentialGroup::Reset(int value)
{
    m_unk_34 = m_unk_30;
    m_unk_30 = 0;
    m_unk_1C = m_unk_14;
    m_unk_14 = m_unk_C;
    if (!value) {
        m_unk_20 = m_unk_18;
        m_unk_18 = m_unk_10;
    }
}

void SequentialGroup::GetState(SequentialGroupState *sequentialGroupState)
{
    sequentialGroupState->m_unk_0 = m_unk_14;
    sequentialGroupState->m_unk_4 = m_unk_18;
    sequentialGroupState->m_unk_8 = m_unk_30;
    sequentialGroupState->m_unk_C = m_unk_1C;
    sequentialGroupState->m_unk_10 = m_unk_20;
    sequentialGroupState->m_unk_14 = m_unk_34;
}

void RandomGroup::GetState(RandomGroupState *randomGroupState)
{
    randomGroupState->m_unk_0 = m_unk_14;
    randomGroupState->m_unk_4 = m_unk_18;
    randomGroupState->m_unk_8 = m_unk_44;
    randomGroupState->m_unk_C = m_unk_48;
    randomGroupState->m_unk_10 = m_unk_4C;
    randomGroupState->m_unk_24 = &m_unk_24;
    randomGroupState->m_unk_28 = &m_unk_30;
    randomGroupState->m_unk_14 = m_unk_1C;
    randomGroupState->m_unk_18 = m_unk_20;
    randomGroupState->m_unk_1C = m_unk_50;
    randomGroupState->m_unk_20 = m_unk_54;
}

RandomGroup::RandomGroup(GroupInfos *infos, int playEachGroupOnce)
    : SegmentGroup(infos, playEachGroupOnce)
{
    m_unk_40 = infos->m_unk_C;
    int window = 0;
    if (m_unk_40 != -1)
        window = m_unk_40;
    m_unk_3C = window;
    m_unk_48 = 0;
    m_unk_58 = 0;
}

void SegmentGroup::SetState(SegmentGroup &value)
{
    m_unk_4 = value.m_unk_4;
    m_unk_C = value.m_unk_C;
    m_unk_10 = value.m_unk_10;
    m_unk_14 = value.m_unk_14;
    m_unk_18 = value.m_unk_18;
    m_unk_1C = value.m_unk_1C;
    m_unk_20 = value.m_unk_20;
    m_unk_8 = value.m_unk_8;
}

void PlaylistElement::Reset()
{
    m_unk_0 = -1;
    m_unk_4 = 0;
    m_unk_8 = 0;
    m_unk_C = 0;
    m_unk_10 = 1;
}

PlaylistElement::PlaylistElement()
{
    m_unk_0 = -1;
    m_unk_4 = 0;
    m_unk_8 = 0;
    m_unk_C = 0;
    m_unk_10 = 1;
}

}
