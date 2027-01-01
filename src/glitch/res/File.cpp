// Dungeon Hunter 2 reconstruction: github.com/AdamCelermajer/DH_sc
#define NO_DYNAMIC_LIGHT_BODY
#include "glitch/ps/PSConstants.h"
#include "glitch/res/File.h"
#include "glitch/collada/CResFileManager.h"
#include "glitch/core/SScopedProcessArray.h"
#include "glitch/core/SSharedString.h"
#include "glitch/core/detail/SSharedStringHeapEntry.h"
#include "glitch/res/FileReader.h"
#include "functions.h"
#include "globals.h"
#include <string.h>
#include <iostream>

namespace glitch { namespace res {

int File::SizeOfHeader = 0;
unsigned int File::ExternalFilePtr[2] = { 0, 0 };
unsigned int File::ExternalFileOffsetTableSize[2] = { 0, 0 };
unsigned int File::ExternalFileStringTableSize[2] = { 0, 0 };
bool File::ExtractStringTable = false;

const unsigned short POINTERS_READY = 0x8000;
const unsigned int EXTERNAL_FILE = 0x80000000;

int File::Init(FileReader *reader)
{
    m_unk_10 = reader->getSize();
    SHeader *header = new SHeader;
    reader->read(header, sizeof(SHeader));

    const int nameOffset = header->m_externalNameOffset;
    if (header->m_base == 0) {
        // the file this one refers to has to be there first
        int nameLength = 0;
        reader->seek(nameOffset, false);
        reader->read(&nameLength, sizeof(nameLength));
        if (nameLength > 1) {
            char name[256];
            reader->seek(nameOffset + sizeof(nameLength), false);
            reader->read(name, (nameLength + 3) & ~3);
            collada::CResFileManager::Inst->get(name, true);
        }
    }
    reader->seek(sizeof(SHeader), false);

    const unsigned int offsetsSize = header->m_offsetCount * sizeof(unsigned int);
    int stringsSize = 0;
    if (ExtractStringTable)
        stringsSize = static_cast<char *>(header->m_root) - header->m_strings;
    m_unk_20 = header->m_sharedSize;
    m_unk_24 = header->m_sharedCount;
    m_unk_28 = m_unk_10 - offsetsSize - stringsSize - m_unk_20 - header->m_tailSize;
    m_unk_38 = header->m_isShared != 0;

    char *offsets = new char[offsetsSize];
    char *strings = 0;
    if (ExtractStringTable)
        strings = new char[stringsSize];
    char *data = static_cast<char *>(GlitchAlloc(m_unk_28, memory::EMH_1024));
    *reinterpret_cast<SHeader *>(data) = *header;

    reader->read(offsets, offsetsSize);
    if (stringsSize)
        reader->read(strings, stringsSize);
    reader->read(data + sizeof(SHeader), m_unk_28 - sizeof(SHeader));

    m_unk_34 = 0;
    if (m_unk_20 > 0) {
        m_unk_34 = new void *[m_unk_24];
        m_unk_30 = new unsigned int[m_unk_24 * 2];
        reader->read(m_unk_30, m_unk_24 * 8);
        if (m_unk_38) {
            for (int i = 0; i < m_unk_24; ++i) {
                void *&block = m_unk_34[i];
                block = new char[m_unk_30[i * 2]];
                reader->read(m_unk_34[i], m_unk_30[i * 2]);
            }
        } else {
            m_unk_34[0] = new char[m_unk_20 - m_unk_24 * 8];
            reader->read(m_unk_34[0], m_unk_20 - m_unk_24 * 8);
            for (int i = 1; i < m_unk_24; ++i)
                m_unk_34[i] = static_cast<char *>(m_unk_34[0]) + m_unk_30[i * 2 + 1] - m_unk_30[1];
        }
    }
    delete header;

    *this = File(data, m_unk_30, m_unk_34, m_unk_38, offsets, strings);
    delete[] offsets;
    m_unk_8 = 0;
    delete[] strings;
    m_unk_C = 0;
    delete[] m_unk_30;
    m_unk_30 = 0;
    return !m_unk_4;
}

int File::Init()
{
    SHeader *header = static_cast<SHeader *>(m_unk_0);
    m_unk_10 = header->m_fileSize;
    m_unk_2C = 0;
    if (m_unk_8)
        m_unk_2C = header->m_offsetCount * sizeof(unsigned int);
    if (m_unk_C && ExtractStringTable)
        m_unk_2C = m_unk_2C + reinterpret_cast<int>(header->m_root) - reinterpret_cast<int>(header->m_strings);
    m_unk_3C = header->m_tailSize;
    m_unk_20 = header->m_sharedSize;
    m_unk_28 = m_unk_10 - m_unk_20 - header->m_tailSize;
    m_unk_24 = header->m_sharedCount;
    ExternalFilePtr[header->m_base >> 31] = reinterpret_cast<unsigned int>(header);

    const char *magic = header->m_magic;
    if (magic[0] != 'B' || magic[1] != 'R' || magic[2] != 'E' || magic[3] != 'S')
        return -1;
    if (header->m_flags & POINTERS_READY)
        return 0;
    header->m_flags |= POINTERS_READY;

    if (m_unk_8) {
        // the pointers of this file can lead into its strings, its shared blocks or another file
        void *table = m_unk_8;
        header->m_offsets = reinterpret_cast<char **&>(table);
        const int offsetCount = header->m_offsetCount;
        unsigned int stringsSize = 0;
        if (ExtractStringTable)
            stringsSize = reinterpret_cast<int>(header->m_root) - reinterpret_cast<int>(header->m_strings);
        SizeOfHeader = header->m_headerSize;
        const int offsetsEnd = SizeOfHeader + offsetCount * sizeof(unsigned int);
        unsigned int stringsEnd;
        if (ExtractStringTable)
            stringsEnd = stringsSize + offsetsEnd;
        else
            stringsEnd = offsetsEnd;
        const char *strings = static_cast<const char *>(m_unk_C);
        ExternalFileOffsetTableSize[header->m_base >> 31] = offsetsEnd;
        ExternalFileStringTableSize[header->m_base >> 31] = stringsEnd;

        for (unsigned int i = 0; i < header->m_offsetCount; ++i) {
            char **slot = &header->m_offsets[i];
            const unsigned int base = header->m_base;
            unsigned int offset = reinterpret_cast<unsigned int &>(*slot) - base;
            unsigned int file;
            unsigned int fileBase;
            unsigned int fileOffsetsEnd;
            unsigned int fileStringsEnd;
            bool isExternal;
            int targetBlock = 0;
            if (offset <= m_unk_10) {
                file = reinterpret_cast<unsigned int>(header);
                fileBase = base;
                fileOffsetsEnd = offsetsEnd;
                fileStringsEnd = stringsEnd;
                isExternal = false;
            } else {
                offset += base;
                file = ExternalFilePtr[offset >> 31];
                fileBase = offset & EXTERNAL_FILE;
                fileOffsetsEnd = ExternalFileOffsetTableSize[offset >> 31];
                fileStringsEnd = ExternalFileStringTableSize[offset >> 31];
                isExternal = true;
            }

            if (offset >= fileOffsetsEnd) {
                if (stringsEnd > offset && m_unk_C) {
                    const int length = reinterpret_cast<const int *>(strings + (offset - fileOffsetsEnd))[-1];
                    core::SScopedProcessArray<char> text(length + 1);
                    memcpy(text.get(), strings + (offset - fileOffsetsEnd), length);
                    text[length] = 0;
                    const core::SSharedString shared(text.get());
                    m_unk_14.push_back(shared);
                    *slot = const_cast<char *>(shared.c_str());
                } else if (offset > m_unk_28) {
                    const int index = (offset - m_unk_28 - 4) >> 3;
                    if (index <= m_unk_24)
                        continue;
                    int block = 0;
                    for (; block < m_unk_24 - 1; ++block) {
                        if (offset > m_unk_30[block * 2 + 1] && offset < m_unk_30[block * 2 + 3])
                            break;
                    }
                    char **target = reinterpret_cast<char **>(*slot + (reinterpret_cast<int>(m_unk_34[block]) - static_cast<int>(m_unk_30[block * 2 + 1])));
                    *slot = reinterpret_cast<char *>(target);
                    offset = reinterpret_cast<unsigned int &>(*target) - header->m_base;
                    if (offset > m_unk_28) {
                        const int last = m_unk_24 - 1;
                        targetBlock = 0;
                        for (; targetBlock < last; ++targetBlock) {
                            if (offset > m_unk_30[targetBlock * 2 + 1] && offset < m_unk_30[targetBlock * 2 + 3])
                                break;
                        }
                        *target += reinterpret_cast<int>(m_unk_34[targetBlock]) - static_cast<int>(m_unk_30[targetBlock * 2 + 1]);
                        continue;
                    }
                } else {
                    *slot += file - (fileStringsEnd - SizeOfHeader) - fileBase;
                }
            } else {
                *slot += file - fileBase;
            }

            if (isExternal || i == 0)
                continue;

            // what the pointer leads to is a pointer as well
            char **target = reinterpret_cast<char **&>(*slot);
            const unsigned int targetBase = header->m_base;
            unsigned int targetOffset = reinterpret_cast<unsigned int &>(*target) - targetBase;
            if (targetOffset <= m_unk_10) {
                file = reinterpret_cast<unsigned int>(header);
                fileBase = targetBase;
                fileOffsetsEnd = offsetsEnd;
            } else {
                targetOffset += targetBase;
                file = ExternalFilePtr[targetOffset >> 31];
                fileBase = targetOffset & EXTERNAL_FILE;
                fileOffsetsEnd = ExternalFileOffsetTableSize[targetOffset >> 31];
                fileStringsEnd = ExternalFileStringTableSize[targetOffset >> 31];
            }

            if (fileOffsetsEnd <= targetOffset) {
                if (targetOffset != fileOffsetsEnd && stringsEnd > targetOffset) {
                    const int length = reinterpret_cast<const int *>(strings + (targetOffset - fileOffsetsEnd))[-1];
                    core::SScopedProcessArray<char> text(length + 1);
                    memcpy(text.get(), strings + (targetOffset - fileOffsetsEnd), length);
                    text[length] = 0;
                    const core::SSharedString shared(text.get());
                    m_unk_14.push_back(shared);
                    const char *value = shared.c_str();
                    *reinterpret_cast<const char **>(*slot) = value;
                } else if (targetOffset > m_unk_28) {
                    const int sharedCount = m_unk_24;
                    int block = 0;
                    for (; block < sharedCount; ++block) {
                        if (m_unk_30[block * 2 + 1] == targetOffset)
                            break;
                    }
                    const int distance = reinterpret_cast<int>(static_cast<char *>(m_unk_34[block]) - targetOffset + 4);
                    *target += distance;
                } else {
                    fileStringsEnd -= SizeOfHeader;
                    *target += file - fileStringsEnd - fileBase;
                }
            } else {
                *target += file - fileBase;
            }
        }
    } else {
        // everything is in one piece
        const unsigned int base = reinterpret_cast<unsigned int>(header);
        header->m_offsets = reinterpret_cast<char **>(reinterpret_cast<unsigned int>(header->m_offsets) + base);
        for (unsigned int i = 0; i < header->m_offsetCount; ++i) {
            char **slot = &header->m_offsets[i];
            *slot = reinterpret_cast<char *>(base + reinterpret_cast<unsigned int>(*slot));
            if (i != 0)
                *reinterpret_cast<unsigned int *>(*slot) += base;
        }
    }
    return 0;
}

}}
