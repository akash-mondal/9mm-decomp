#include "game/CStrings.h"
#include "glitch/io/IReadFile.h"
#include <new>

int CStrings::LoadStringPack(glitch::io::IReadFile *a1, glitch::io::IReadFile *a2)
{
    if (m_unk_0) {
        ::operator delete[](m_unk_0);
        m_unk_0 = NULL;
    }
    if (m_unk_4) {
        ::operator delete[](m_unk_4);
        m_unk_4 = NULL;
    }

    int countWord;
    a2->read(&countWord, 2);
    const int count = static_cast<short>(countWord);
    const unsigned int size = a1->getSize();
    int result = -1;
    if (size) {
        void *volatile allocated = ::operator new[](size);
        m_unk_0 = static_cast<char *>(allocated);
        if (m_unk_0) {
            const int tableSize = count << 2;
            allocated = ::operator new[](tableSize);
            m_unk_4 = static_cast<int *>(allocated);
            if (m_unk_4) {
                allocated = ::operator new[](tableSize);
                unsigned char *buffer = static_cast<unsigned char *>(allocated);
                if (buffer) {
                    if (static_cast<int>(a2->read(buffer, tableSize)) >= 0) {
                        m_unk_4[0] = 0;
                        for (int index = 1; index < count; ++index) {
                            m_unk_4[index] =
                                static_cast<unsigned int>(buffer[index * 4 - 4]) +
                                (static_cast<unsigned int>(buffer[index * 4 - 3]) << 8) +
                                (static_cast<unsigned int>(buffer[index * 4 - 2]) << 16) +
                                (static_cast<unsigned int>(buffer[index * 4 - 1]) << 24);
                        }
                        ::operator delete[](buffer);
                        a1->seek(0, false);
                        result = static_cast<int>(a1->read(m_unk_0, size)) >> 31;
                    }
                }
            }
        }
    }
    return result;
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
    const unsigned int size = a1->getSize();
    int result = -1;
    if (size) {
        void *volatile allocated = ::operator new[](size);
        m_unk_8 = static_cast<char *>(allocated);
        result = -1;
        if (m_unk_8) {
            const int count = countValue;
            allocated = ::operator new[](count * 4);
            m_unk_C = static_cast<int *>(allocated);
            result = -1;
            if (m_unk_C) {
                const int dataSize = count * 2;
                allocated = ::operator new[](dataSize);
                unsigned char *buffer = static_cast<unsigned char *>(allocated);
                result = -1;
                if (buffer) {
                    result = -1;
                    if (static_cast<int>(a2->read(buffer, dataSize)) >= 0) {
                        m_unk_C[0] = 0;
                        for (int index = 1; index < count; ++index) {
                            m_unk_C[index] =
                                static_cast<unsigned int>(buffer[index * 2 - 2]) |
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

int CStrings::LoadStringMap(glitch::io::IReadFile *a1)
{
    if (a1) {
        new (&m_unk_10) std::map<std::string, int>();
    }
    m_unk_10.clear();
    int word;
    a1->read(&word, 2);
    const int count = static_cast<short>(word);
    for (int index = 0; index < count; ++index) {
        a1->read(&word, 4);
        const int length = word;

        char text[256];
        a1->read(text, length);
        text[length] = '\0';

        std::string name(text);
        m_unk_10[name] = index;
    }
    return 0;
}
