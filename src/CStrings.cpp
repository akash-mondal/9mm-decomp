#include "game/CStrings.h"
#include "glitch/io/IReadFile.h"

int CStrings::LoadStringPack(glitch::io::IReadFile *textFile, glitch::io::IReadFile *indexFile)
{
    if (m_unk_0) {
        delete[] m_unk_0;
        m_unk_0 = 0;
    }
    if (m_unk_4) {
        delete[] m_unk_4;
        m_unk_4 = 0;
    }

    short storedCount;
    indexFile->read(&storedCount, 2);
    const int count = storedCount;
    const int size = textFile->getSize();
    if (size == 0)
        return -1;
    m_unk_0 = new char[size];
    if (!m_unk_0)
        return -1;
    m_unk_4 = new int[count];
    if (!m_unk_4)
        return -1;
    unsigned char *offsets = new unsigned char[count * 4];
    if (!offsets)
        return -1;
    if (indexFile->read(offsets, count * 4) < 0)
        return -1;

    m_unk_4[0] = 0;
    for (int i = 1; i < count; ++i) {
        m_unk_4[i] = offsets[(i - 1) * 4] + (offsets[(i - 1) * 4 + 1] << 8) + (offsets[(i - 1) * 4 + 2] << 16)
            + (offsets[(i - 1) * 4 + 3] << 24);
    }
    delete[] offsets;

    textFile->seek(0, false);
    if (textFile->read(m_unk_0, size) < 0)
        return -1;
    return 0;
}
int CStrings::LoadVoicePack(glitch::io::IReadFile *a1, glitch::io::IReadFile *a2)
{
    if (m_unk_8) {
        ::operator delete[](m_unk_8);
        m_unk_8 = NULL;
    }
    if (m_unk_C) {
        ::operator delete[](m_unk_C);
        m_unk_C = NULL;
    }

    short countValue;
    a2->read(&countValue, 2);
    const int count = countValue;
    const unsigned int size = a1->getSize();
    int result = -1;
    if (size) {
        m_unk_8 = static_cast<char *>(::operator new[](size));
        result = -1;
        if (m_unk_8) {
            m_unk_C = static_cast<int *>(::operator new[](count * 4));
            result = -1;
            if (m_unk_C) {
                const int dataSize = count * 2;
                unsigned char *buffer = static_cast<unsigned char *>(::operator new[](dataSize));
                result = -1;
                if (buffer) {
                    result = -1;
                    if (static_cast<int>(a2->read(buffer, dataSize)) >= 0) {
                        m_unk_C[0] = 0;
                        for (int index = 1; index < count; ++index) {
                            m_unk_C[index] =
                                static_cast<unsigned int>(buffer[index * 2 - 2]) +
                                (static_cast<unsigned int>(buffer[index * 2 - 1]) << 8);
                        }
                        ::operator delete[](buffer);
                        a1->seek(0, false);
                        result = static_cast<int>(a1->read(m_unk_8, size)) >> 31;
                    }
                }
            }
        }
    }
    return result;
}

CStrings::CStrings()
{
    m_unk_0 = 0;
    m_unk_4 = 0;
    m_unk_8 = 0;
    m_unk_C = 0;
}

void CStrings::FreeMemory()
{
    if (m_unk_0) {
        delete[] m_unk_0;
        m_unk_0 = 0;
    }
    if (m_unk_4) {
        delete[] m_unk_4;
        m_unk_4 = 0;
    }
    if (m_unk_8) {
        delete[] m_unk_8;
        m_unk_8 = 0;
    }
    if (m_unk_C) {
        delete[] m_unk_C;
        m_unk_C = 0;
    }
    m_unk_10.clear();
}

int CStrings::LoadStringMap(glitch::io::IReadFile *file)
{
    m_unk_10.clear();

    int value;
    file->read(&value, 2);
    const int count = static_cast<short>(value);
    for (int i = 0; i < count; ++i) {
        file->read(&value, 4);
        const int length = value;
        char name[256];
        file->read(name, length);
        name[length] = '\0';
        m_unk_10[name] = i;
    }
    return 0;
}

int CStrings::GetStringIdFromName(const char *name)
{
    std::string key(name);
    std::map<std::string, int>::const_iterator it = m_unk_10.find(key);
    if (it == m_unk_10.end())
        return -1;
    return it->second;
}
