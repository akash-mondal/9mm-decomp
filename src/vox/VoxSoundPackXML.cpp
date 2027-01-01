// The sound pack: tables of sounds, groups, banks and events that are read from an XML file.
// Copy constructor and operator= of the records are the compiler's own; the vectors of the pack need them.
#include "vox/VoxSoundPackXML.h"
#include "vox/BankXMLDef.h"
#include "vox/GroupXMLDef.h"
#include "vox/EventXMLDef.h"
#include "vox/DataSourceInfoXML.h"
#include "vox/EmitterInfoXML.h"
#include "vox/FormatTypes.h"
#include "vox/Vox3DSoundType.h"
#include "vox/FileSystemInterface.h"
#include "vox/FileSystemStdio.h"
#include "vox/FileInterface.h"
#include "game/TiXmlDocument.h"
#include "game/TiXmlHandle.h"
#include "game/TiXmlElement.h"
#include "functions.h"
#include <strings.h>

TiXmlElement *TiXmlHandle::ToElement() const
{
    return (m_unk_0 && m_unk_0->ToElement()) ? m_unk_0->ToElement() : 0;
}

namespace vox {

typedef std::basic_string<char, std::char_traits<char>, vox::SAllocator<char> > VoxString;

GroupXMLDef::GroupXMLDef()
    : m_unk_0(0), m_unk_4(""), m_unk_8(""), m_unk_C(0)
{
}

bool VoxSoundPackXML::LoadXML(const char *path)
{
    m_unk_0.clear();
    m_unk_C.clear();
    m_unk_18.clear();
    m_unk_24.clear();
    m_unk_30.clear();

    FileSystemInterface *fs = FileSystemInterface::GetInstance();
    if (!fs) return false;
    FileInterface *file = fs->OpenFile(const_cast<char *>(path), static_cast<VoxFileAccessMode>(6));
    if (!file) return false;

    file->Seek(0, static_cast<VoxFileSeekOrigin>(2));
    int size = file->Tell();
    file->Seek(0, static_cast<VoxFileSeekOrigin>(0));
    char *buffer = static_cast<char *>(VoxAlloc(size + 1));
    if (!buffer) {
        fs->CloseFile(file);
        return false;
    }
    buffer[size] = '\0';
    int readCount = file->Read(buffer, size, 1);
    fs->CloseFile(file);
    if (readCount != 1) {
        VoxFree(buffer);
        return false;
    }

    TiXmlDocument doc(true);
    doc.Parse(buffer, NULL, static_cast<TiXmlEncoding>(0));
    if (!doc.error) {
        TiXmlElement *el = TiXmlHandle(&doc).FirstChild("soundpack").FirstChild("sounds").ToElement();
        int count;
        el->QueryIntAttribute("size", &count);
        m_unk_0 = std::vector<SoundXMLDef, SAllocator<SoundXMLDef> >(count);

        for (TiXmlElement *sound = TiXmlHandle(&doc).FirstChild("soundpack").FirstChild("sounds").FirstChild("sound").ToElement();
             sound != NULL;
             sound = sound->NextSiblingElement()) {
            int uid;
            int val;
            double dval;
            if (sound->QueryIntAttribute("uid", &uid) == 0) {
                m_unk_0[uid].m_unk_0 = uid;
            }
            if (sound->QueryIntAttribute("bank", &val) == 0) {
                m_unk_0[uid].m_unk_15 = static_cast<char>(val);
            }
            if (sound->QueryIntAttribute("group", &val) == 0) {
                m_unk_0[uid].m_unk_16 = static_cast<char>(val);
            }
            if (sound->QueryIntAttribute("priority", &val) == 0) {
                m_unk_0[uid].m_unk_4 = val;
            }
            const char *attr = sound->Attribute("loop");
            if (attr) {
                m_unk_0[uid].m_unk_17 = (attr[0] == 'y');
            }
            attr = sound->Attribute("label");
            if (attr) {
                m_unk_0[uid].m_unk_8 = static_cast<char *>(VoxAlloc(strlen(attr) + 1));
                if (m_unk_0[uid].m_unk_8) {
                    strcpy(m_unk_0[uid].m_unk_8, attr);
                }
            } else {
                m_unk_0[uid].m_unk_8 = static_cast<char *>(VoxAlloc(1));
                if (m_unk_0[uid].m_unk_8) {
                    m_unk_0[uid].m_unk_8[0] = '\0';
                }
            }
            attr = sound->Attribute("format");
            if (attr) {
                if (strcmp(attr, "pcm") == 0 || strcmp(attr, "adpcm") == 0) {
                    m_unk_0[uid].m_unk_14 = 1;
                } else if (strcmp(attr, "mpc8") == 0 || strcmp(attr, "mpc") == 0) {
                    m_unk_0[uid].m_unk_14 = 3;
                } else if (strcmp(attr, "ogg") == 0) {
                    m_unk_0[uid].m_unk_14 = 2;
                } else if (strcmp(attr, "vxn") == 0) {
                    m_unk_0[uid].m_unk_14 = 4;
                } else if (strcmp(attr, "bcwav") == 0) {
                    m_unk_0[uid].m_unk_14 = 5;
                }
            }
            attr = sound->Attribute("loadingflags");
            if (attr) {
                if (strcmp(attr, "none") == 0) {
                    m_unk_0[uid].m_unk_10 = 0;
                } else if (strcmp(attr, "load to ram") == 0) {
                    m_unk_0[uid].m_unk_10 = 1;
                } else if (strcmp(attr, "load and decode") == 0) {
                    m_unk_0[uid].m_unk_10 = 2;
                }
            }
            attr = sound->Attribute("filename");
            if (attr) {
                m_unk_0[uid].m_unk_C = static_cast<char *>(VoxAlloc(strlen(attr) + 1));
                if (m_unk_0[uid].m_unk_C) {
                    strcpy(m_unk_0[uid].m_unk_C, attr);
                }
            } else if (m_unk_0[uid].m_unk_14 != -1) {
                m_unk_0[uid].m_unk_C = static_cast<char *>(VoxAlloc(strlen(m_unk_0[uid].m_unk_8) + 7));
                if (m_unk_0[uid].m_unk_C) {
                    strcpy(m_unk_0[uid].m_unk_C, m_unk_0[uid].m_unk_8);
                    if (m_unk_0[uid].m_unk_14 == 1) {
                        strcat(m_unk_0[uid].m_unk_C, ".wav");
                    } else if (m_unk_0[uid].m_unk_14 == 3) {
                        strcat(m_unk_0[uid].m_unk_C, ".mpc");
                    } else if (m_unk_0[uid].m_unk_14 == 2) {
                        strcat(m_unk_0[uid].m_unk_C, ".ogg");
                    } else if (m_unk_0[uid].m_unk_14 == 4) {
                        strcat(m_unk_0[uid].m_unk_C, ".vxn");
                    } else if (m_unk_0[uid].m_unk_14 == 5) {
                        strcat(m_unk_0[uid].m_unk_C, ".bcwav");
                    }
                }
            }
            if (sound->QueryDoubleAttribute("refdistance", &dval) == 0) {
                m_unk_0[uid].m_unk_18 = static_cast<float>(dval);
            }
            if (sound->QueryDoubleAttribute("maxdistance", &dval) == 0) {
                m_unk_0[uid].m_unk_1C = static_cast<float>(dval);
            }
            if (sound->QueryDoubleAttribute("rolloff", &dval) == 0) {
                m_unk_0[uid].m_unk_20 = static_cast<float>(dval);
            }
            if (sound->QueryDoubleAttribute("basegain", &dval) == 0) {
                m_unk_0[uid].m_unk_24 = static_cast<float>(dval);
            }
            if (sound->QueryDoubleAttribute("mingainmod", &dval) == 0) {
                const float value = static_cast<float>(dval);
                m_unk_0[uid].m_unk_28 = value;
                if (value != 1.0f) {
                    m_unk_0[uid].m_unk_30 = true;
                }
            }
            if (sound->QueryDoubleAttribute("maxgainmod", &dval) == 0) {
                const float value = static_cast<float>(dval);
                m_unk_0[uid].m_unk_2C = value;
                if (value != 1.0f) {
                    m_unk_0[uid].m_unk_30 = true;
                }
            }
            if (sound->QueryDoubleAttribute("basepitch", &dval) == 0) {
                m_unk_0[uid].m_unk_34 = static_cast<float>(dval);
            }
            if (sound->QueryDoubleAttribute("minpitchmod", &dval) == 0) {
                const float value = static_cast<float>(dval);
                m_unk_0[uid].m_unk_38 = value;
                if (value != 1.0f) {
                    m_unk_0[uid].m_unk_40 = true;
                }
            }
            if (sound->QueryDoubleAttribute("maxpitchmod", &dval) == 0) {
                const float value = static_cast<float>(dval);
                m_unk_0[uid].m_unk_3C = value;
                if (value != 1.0f) {
                    m_unk_0[uid].m_unk_40 = true;
                }
            }
            attr = sound->Attribute("customparam");
            if (attr) {
                if (sound->QueryIntAttribute("customparamqty", &val) == 0) {
                    m_unk_0[uid].m_unk_44 = val;
                }
                if (m_unk_0[uid].m_unk_44 > 0) {
                    m_unk_0[uid].m_unk_48 = static_cast<char **>(VoxAlloc(m_unk_0[uid].m_unk_44 * sizeof(char *)));
                    if (m_unk_0[uid].m_unk_48) {
                        m_unk_0[uid].m_unk_48[0] = static_cast<char *>(VoxAlloc(strlen(attr) + 1));
                        if (m_unk_0[uid].m_unk_48[0]) {
                            strcpy(m_unk_0[uid].m_unk_48[0], attr);
                            for (int i = 1; i < m_unk_0[uid].m_unk_44; ++i) {
                                char *sep = strchr(m_unk_0[uid].m_unk_48[i - 1], ';');
                                m_unk_0[uid].m_unk_48[i] = sep + 1;
                                *sep = '\0';
                            }
                        } else {
                            m_unk_0[uid].m_unk_44 = 0;
                        }
                    } else {
                        m_unk_0[uid].m_unk_44 = 0;
                    }
                }
            }
            if (m_unk_0[uid].m_unk_8) {
                m_unk_30[m_unk_0[uid].m_unk_8] = uid;
            }
        }

        TiXmlElement *groupsEl = TiXmlHandle(&doc).FirstChild("soundpack").FirstChild("groups").ToElement();
        int groupCount;
        groupsEl->QueryIntAttribute("size", &groupCount);
        m_unk_C = std::vector<GroupXMLDef, SAllocator<GroupXMLDef> >(groupCount + 1);

        for (TiXmlElement *group = TiXmlHandle(&doc).FirstChild("soundpack").FirstChild("groups").FirstChild("group").ToElement();
             group != NULL;
             group = group->NextSiblingElement()) {
            int uid;
            if (group->QueryIntAttribute("uid", &uid) == 0) {
                m_unk_C[uid].m_unk_0 = uid;
            }
            const char *attr = group->Attribute("pos3d");
            if (attr) {
                if (attr[0] == 'y') {
                    m_unk_C[uid].m_unk_C = 1;
                } else if (attr[0] == 'r') {
                    m_unk_C[uid].m_unk_C = 2;
                } else {
                    m_unk_C[uid].m_unk_C = 0;
                }
            }
            attr = group->Attribute("bus");
            m_unk_C[uid].m_unk_4 = attr ? attr : "";
            attr = group->Attribute("name");
            m_unk_C[uid].m_unk_8 = attr ? attr : "";
        }

        for (TiXmlElement *mask = TiXmlHandle(&doc).FirstChild("soundpack").FirstChild("groupmasks").FirstChild("groupmask").ToElement();
             mask != NULL;
             mask = mask->NextSiblingElement()) {
            int val;
            const char *label = mask->Attribute("label");
            if (mask->QueryIntAttribute("mask", &val) == 0 && label) {
                m_unk_48[VoxString(label)] = val;
            }
        }

        TiXmlElement *banksEl = TiXmlHandle(&doc).FirstChild("soundpack").FirstChild("banks").ToElement();
        int bankCount;
        banksEl->QueryIntAttribute("size", &bankCount);
        m_unk_18 = std::vector<BankXMLDef, SAllocator<BankXMLDef> >(bankCount + 1);

        for (TiXmlElement *bank = TiXmlHandle(&doc).FirstChild("soundpack").FirstChild("banks").FirstChild("bank").ToElement();
             bank != NULL;
             bank = bank->NextSiblingElement()) {
            int uid;
            int val;
            if (bank->QueryIntAttribute("uid", &uid) == 0) {
                m_unk_18[uid].m_unk_0 = uid;
            }
            if (bank->QueryIntAttribute("maxplaybacks", &val) == 0) {
                m_unk_18[uid].m_unk_8 = val;
            }
            if (bank->QueryIntAttribute("threshold", &val) == 0) {
                m_unk_18[uid].m_unk_C = val;
            }
            const char *attr = bank->Attribute("name");
            m_unk_18[uid].m_unk_10 = attr ? attr : "";
            attr = bank->Attribute("behaviour");
            if (attr) {
                if (strcmp(attr, "steal oldest") == 0) {
                    m_unk_18[uid].m_unk_4 = 0;
                } else if (strcmp(attr, "steal lowest priority") == 0) {
                    m_unk_18[uid].m_unk_4 = 1;
                } else if (strcmp(attr, "steal low. prio. or old. same prio") == 0) {
                    m_unk_18[uid].m_unk_4 = 2;
                }
            }
        }

        TiXmlElement *eventsEl = TiXmlHandle(&doc).FirstChild("soundpack").FirstChild("events").ToElement();
        int eventCount;
        eventsEl->QueryIntAttribute("size", &eventCount);
        m_unk_24 = std::vector<EventXMLDef, SAllocator<EventXMLDef> >(eventCount);

        for (TiXmlElement *ev = TiXmlHandle(&doc).FirstChild("soundpack").FirstChild("events").FirstChild("event").ToElement();
             ev != NULL;
             ev = ev->NextSiblingElement()) {
            int uid;
            if (ev->QueryIntAttribute("uid", &uid) == 0) {
                m_unk_24[uid].m_unk_0 = uid;
            }
            const char *attr = ev->Attribute("label");
            if (attr) {
                m_unk_24[uid].m_unk_4 = static_cast<char *>(VoxAlloc(strlen(attr) + 1));
                if (m_unk_24[uid].m_unk_4) {
                    strcpy(m_unk_24[uid].m_unk_4, attr);
                }
            } else {
                m_unk_24[uid].m_unk_4 = static_cast<char *>(VoxAlloc(1));
                if (m_unk_24[uid].m_unk_4) {
                    m_unk_24[uid].m_unk_4[0] = '\0';
                }
            }
            attr = ev->Attribute("type");
            if (attr) {
                if (strcmp(attr, "random") == 0) {
                    m_unk_24[uid].m_unk_1C = 0;
                } else if (strcmp(attr, "playlist") == 0) {
                    m_unk_24[uid].m_unk_1C = 1;
                } else if (strcmp(attr, "pl_random") == 0) {
                    m_unk_24[uid].m_unk_1C = 2;
                }
            }
            attr = ev->Attribute("value");
            if (attr) {
                char *tok = strtok(const_cast<char *>(attr), " ,");
                while (tok) {
                    m_unk_24[uid].m_unk_10.push_back(atoi(tok));
                    tok = strtok(NULL, " ,");
                }
            }
            attr = ev->Attribute("params");
            if (attr) {
                char *tok = strtok(const_cast<char *>(attr), " ;");
                if (tok) {
                    int maxUsed = atoi(tok);
                    int n = static_cast<int>(m_unk_24[uid].m_unk_10.size());
                    m_unk_24[uid].m_unk_1E = static_cast<short>(maxUsed < n ? maxUsed : n);
                    tok = strtok(NULL, " ;");
                    if (tok) {
                        int prob = atoi(tok);
                        if (prob == 0) {
                            printf("[VOX W%d] Playback probability of %s is 0\n", 3, m_unk_24[uid].m_unk_4);
                        }
                        m_unk_24[uid].m_unk_20 = static_cast<short>(prob < 101 ? prob : 100);
                    }
                }
            }
            attr = ev->Attribute("customparam");
            if (attr) {
                ev->QueryIntAttribute("customparamqty", &m_unk_24[uid].m_unk_24);
                m_unk_24[uid].m_unk_28 = static_cast<char **>(VoxAlloc(m_unk_24[uid].m_unk_24 * sizeof(char *)));
                if (m_unk_24[uid].m_unk_28) {
                    m_unk_24[uid].m_unk_28[0] = static_cast<char *>(VoxAlloc(strlen(attr) + 1));
                    if (m_unk_24[uid].m_unk_28[0]) {
                        strcpy(m_unk_24[uid].m_unk_28[0], attr);
                        for (int i = 1; i < m_unk_24[uid].m_unk_24; ++i) {
                            int previous = i - 1;
                            char *sep = strchr(m_unk_24[uid].m_unk_28[previous], ';');
                            m_unk_24[uid].m_unk_28[i] = sep + 1;
                            *sep = '\0';
                        }
                    } else {
                        m_unk_24[uid].m_unk_24 = 0;
                    }
                } else {
                    m_unk_24[uid].m_unk_24 = 0;
                }
            }
            if (m_unk_24[uid].m_unk_1C != 2) {
                m_unk_24[uid].m_unk_22 = static_cast<short>(m_unk_24[uid].m_unk_10.size());
            } else {
                m_unk_24[uid].m_unk_22 = static_cast<short>(rand() % static_cast<int>(m_unk_24[uid].m_unk_10.size()));
            }
        }
    }

    VoxFree(buffer);
    return true;
}

SoundXMLDef::~SoundXMLDef()
{
    if (m_unk_8) {
        VoxFree(m_unk_8);
    }
    if (m_unk_C) {
        VoxFree(m_unk_C);
    }
    if (m_unk_48) {
        if (m_unk_48[0]) {
            VoxFree(m_unk_48[0]);
        }
        VoxFree(m_unk_48);
    }
}

EventXMLDef::~EventXMLDef()
{
    if (m_unk_4) {
        VoxFree(m_unk_4);
    }
    if (m_unk_28) {
        if (m_unk_28[0]) {
            VoxFree(m_unk_28[0]);
        }
        VoxFree(m_unk_28);
    }
}

VoxSoundPackXML::~VoxSoundPackXML()
{
}

bool VoxSoundPackXML::GetGroupMask(const char *label, int &outMask) const
{
    std::map<VoxString, int, stringcomp, SAllocator<std::pair<const VoxString, int> > >::const_iterator it = m_unk_48.find(VoxString(label));
    if (it != m_unk_48.end()) {
        outMask = it->second;
        return true;
    }
    outMask = 0;
    return false;
}

int VoxSoundPackXML::GetSoundUid(const char *label) const
{
    std::map<char *, int, c8stringcomp, SAllocator<std::pair<const char *, int> > >::const_iterator it = m_unk_30.find(const_cast<char *>(label));
    if (it != m_unk_30.end()) {
        return it->second;
    }
    return -1;
}

bool VoxSoundPackXML::GetEventSoundUid(const char *name, int &outUid)
{
    int uid = GetEventUid(name);
    return GetEventSoundUid(uid, outUid);
}

bool VoxSoundPackXML::GetEventSoundUid(int uid, int &outUid)
{
    if (uid >= 0 && uid < static_cast<int>(m_unk_24.size())) {
        int count = static_cast<int>(m_unk_24[uid].m_unk_10.size());
        if (count > 0) {
            int r = rand() % 100;
            if (r >= m_unk_24[uid].m_unk_20) {
                outUid = -1;
                return true;
            }
            switch (m_unk_24[uid].m_unk_1C) {
            case 0: {
                int poolSize = static_cast<int>(m_unk_24[uid].m_unk_10.size());
                int idx = rand() % poolSize;
                outUid = m_unk_24[uid].m_unk_10[idx];
                m_unk_24[uid].m_unk_8.push_back(outUid);
                m_unk_24[uid].m_unk_10[idx] = m_unk_24[uid].m_unk_10[poolSize - 1];
                m_unk_24[uid].m_unk_10.pop_back();
                if (static_cast<int>(m_unk_24[uid].m_unk_8.size()) > m_unk_24[uid].m_unk_1E || m_unk_24[uid].m_unk_10.size() == 0) {
                    m_unk_24[uid].m_unk_10.push_back(m_unk_24[uid].m_unk_8.front());
                    m_unk_24[uid].m_unk_8.pop_front();
                }
                break;
            }
            case 1:
            case 2:
                if (m_unk_24[uid].m_unk_22 >= count) {
                    m_unk_24[uid].m_unk_22 = 0;
                }
                outUid = m_unk_24[uid].m_unk_10[m_unk_24[uid].m_unk_22++];
                break;
            }
            return true;
        }
    }
    return false;
}

int VoxSoundPackXML::GetEventUid(const char *name) const
{
    int n = m_unk_24.size();
    for (int i = 0; i != n; ++i) {
        if (strcasecmp(m_unk_24[i].m_unk_4, name) == 0) {
            return m_unk_24[i].m_unk_0;
        }
    }
    return -1;
}

bool VoxSoundPackXML::GetEmitterInfo(int uid, EmitterInfoXML &info) const
{
    if (uid < 0 || uid >= static_cast<int>(m_unk_0.size())) {
        return false;
    }
    if (m_unk_0[uid].m_unk_0 != uid) {
        return false;
    }
    const char *bus;
    Vox3DSoundType type3d;
    if (!GetGroupInfo(m_unk_0[uid].m_unk_16, bus, type3d)) {
        return false;
    }
    info.m_unk_0 = m_unk_0[uid].m_unk_0;
    info.m_unk_4 = m_unk_0[uid].m_unk_8;
    info.m_unk_8 = m_unk_0[uid].m_unk_4;
    info.m_unk_C = m_unk_0[uid].m_unk_16;
    info.m_unk_10 = m_unk_0[uid].m_unk_17;
    info.m_unk_14 = type3d.m_unk_0;
    info.m_unk_18 = bus;
    info.m_unk_1C = m_unk_0[uid].m_unk_18;
    info.m_unk_20 = m_unk_0[uid].m_unk_1C;
    info.m_unk_24 = m_unk_0[uid].m_unk_20;
    info.m_unk_28 = m_unk_0[uid].m_unk_24;
    info.m_unk_2C = m_unk_0[uid].m_unk_28;
    info.m_unk_30 = m_unk_0[uid].m_unk_2C;
    info.m_unk_34 = m_unk_0[uid].m_unk_30;
    info.m_unk_38 = m_unk_0[uid].m_unk_34;
    info.m_unk_3C = m_unk_0[uid].m_unk_38;
    info.m_unk_40 = m_unk_0[uid].m_unk_3C;
    info.m_unk_44 = m_unk_0[uid].m_unk_40;
    info.m_unk_48 = m_unk_0[uid].m_unk_44;
    info.m_unk_4C = m_unk_0[uid].m_unk_48;
    return true;
}

bool VoxSoundPackXML::GetDataSourceInfo(int uid, DataSourceInfoXML &info) const
{
    if (uid < 0 || uid >= static_cast<int>(m_unk_0.size())) {
        return false;
    }
    if (m_unk_0[uid].m_unk_0 != uid) {
        return false;
    }
    info.m_unk_0 = m_unk_0[uid].m_unk_0;
    info.m_unk_4 = m_unk_0[uid].m_unk_8;
    info.m_unk_8 = m_unk_0[uid].m_unk_C;
    info.m_unk_C = m_unk_0[uid].m_unk_14;
    info.m_unk_10 = m_unk_0[uid].m_unk_16;
    info.m_unk_14 = m_unk_0[uid].m_unk_15;
    info.m_unk_18 = m_unk_0[uid].m_unk_10;
    info.m_unk_1C = m_unk_0[uid].m_unk_44;
    info.m_unk_20 = m_unk_0[uid].m_unk_48;
    return true;
}

bool VoxSoundPackXML::GetDataSourceInfo(int uid, const char *&filename, FormatTypes &format, int &group, int &bank, VoxSourceLoadingFlags &flags) const
{
    if (uid < 0 || uid >= static_cast<int>(m_unk_0.size())) {
        return false;
    }
    if (m_unk_0[uid].m_unk_0 != uid) {
        return false;
    }
    filename = m_unk_0[uid].m_unk_C;
    format.m_unk_0 = m_unk_0[uid].m_unk_14;
    group = m_unk_0[uid].m_unk_16;
    bank = m_unk_0[uid].m_unk_15;
    flags = static_cast<VoxSourceLoadingFlags>(m_unk_0[uid].m_unk_10);
    return true;
}

bool VoxSoundPackXML::GetGroupInfo(int uid, const char *&bus, Vox3DSoundType &type3d) const
{
    if (uid < 0 || uid >= static_cast<int>(m_unk_C.size())) {
        return false;
    }
    if (m_unk_C[uid].m_unk_0 != uid) {
        return false;
    }
    bus = m_unk_C[uid].m_unk_4.c_str();
    type3d.m_unk_0 = m_unk_C[uid].m_unk_C;
    return true;
}

bool VoxSoundPackXML::GetBankInfo(int uid, int &threshold, int &maxPlaybacks, PriorityBankBehavior &behavior) const
{
    if (uid < 0 || uid >= static_cast<int>(m_unk_18.size())) {
        return false;
    }
    if (m_unk_18[uid].m_unk_0 != uid) {
        return false;
    }
    threshold = m_unk_18[uid].m_unk_C;
    maxPlaybacks = m_unk_18[uid].m_unk_8;
    behavior = static_cast<PriorityBankBehavior>(m_unk_18[uid].m_unk_4);
    return true;
}

}
