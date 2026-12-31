#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "vox/BankXMLDef.h"
#include "vox/EventXMLDef.h"
#include "vox/GroupXMLDef.h"
#include "vox/SoundXMLDef.h"
#include "vox/c8stringcomp.h"
#include "vox/stringcomp.h"

namespace vox {
// size about 0x60 (never allocated alone)
struct VoxSoundPackXML {
    HEADER_INLINE VoxSoundPackXML() HEADER_EMPTY_BODY // 0x6fef2
    ~VoxSoundPackXML(); // 0x1d8f9c
    bool GetBankInfo(int, int &, int &, vox::PriorityBankBehavior &) const; // 0x1d8984
    bool GetGroupInfo(int, const char *&, vox::Vox3DSoundType &) const; // 0x1d89fa
    bool GetDataSourceInfo(int, const char *&, vox::FormatTypes &, int &, int &, vox::VoxSourceLoadingFlags &) const; // 0x1d8a58
    bool GetDataSourceInfo(int, vox::DataSourceInfoXML &) const; // 0x1d8ad0
    bool GetEmitterInfo(int, vox::EmitterInfoXML &) const; // 0x1d8b76
    int GetEventUid(const char *) const; // 0x1d8cae
    bool GetEventSoundUid(int, int &); // 0x1d8d06
    bool GetEventSoundUid(const char *, int &); // 0x1d8eb2
    int GetSoundUid(const char *) const; // 0x1d8ee8
    bool GetGroupMask(const char *, int &) const; // 0x1d8f22
    bool LoadXML(const char *); // 0x1d9002

    std::vector<vox::SoundXMLDef, vox::SAllocator<vox::SoundXMLDef> > m_unk_0; // +0x0
    std::vector<vox::GroupXMLDef, vox::SAllocator<vox::GroupXMLDef> > m_unk_C; // +0xC
    std::vector<vox::BankXMLDef, vox::SAllocator<vox::BankXMLDef> > m_unk_18; // +0x18
    std::vector<vox::EventXMLDef, vox::SAllocator<vox::EventXMLDef> > m_unk_24; // +0x24
    std::map<char *, int, vox::c8stringcomp, vox::SAllocator<std::pair<const char *, int> > > m_unk_30; // +0x30
    std::map<std::basic_string<char, std::char_traits<char>, vox::SAllocator<char> >, int, vox::stringcomp, vox::SAllocator<std::pair<const std::basic_string<char, std::char_traits<char>, vox::SAllocator<char> >, int> > > m_unk_48; // +0x48
};
}
SIZE_IS(vox::VoxSoundPackXML, 0x60); // estimated
AT(vox::VoxSoundPackXML, m_unk_0, 0x0);
AT(vox::VoxSoundPackXML, m_unk_18, 0x18);
AT(vox::VoxSoundPackXML, m_unk_48, 0x48);
