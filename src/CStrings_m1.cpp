#include "glitch/ps/PSConstants.h"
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

    short countValue;
    a2->read(&countValue, 2);
    const int count = countValue;
    const unsigned int size = a1->getSize();
    int result = -1;
    if (size) {
        m_unk_0 = static_cast<char *>(::operator new[](size));
        result = -1;
        if (m_unk_0) {
            const int tableSize = count << 2;
            m_unk_4 = static_cast<int *>(::operator new[](tableSize));
            result = -1;
            if (m_unk_4) {
                unsigned char *buffer = static_cast<unsigned char *>(::operator new[](tableSize));
                result = -1;
                if (buffer) {
                    result = -1;
                    if (static_cast<int>(a2->read(buffer, tableSize)) >= 0) {
                        m_unk_4[0] = 0;
                        for (int index = 1; index < count; ++index) {
                            m_unk_4[index] =
                                static_cast<unsigned int>(buffer[index * 4 - 4]) +
                                static_cast<unsigned int>(buffer[index * 4 - 3]) * 0x100 +
                                static_cast<unsigned int>(buffer[index * 4 - 2]) * 0x10000 +
                                static_cast<unsigned int>(buffer[index * 4 - 1]) * 0x1000000;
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

int CStrings::LoadStringMap(glitch::io::IReadFile *a1)
{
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

        m_unk_10[std::string(text)] = index;
    }
    return 0;
}
