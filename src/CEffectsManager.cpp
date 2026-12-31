#include "game/CEffectsManager.h"
#include "game/CMemoryStream.h"
#include "glitch/IDevice.h"
#include "glitch/io/IFileSystem.h"
#include "glitch/io/IReadFile.h"
#include <cstdio>
#include "glitch/ps/PSConstants.h"

extern glitch::IDevice *g_device;
CEffectsManager *CEffectsManager::Singleton;

int CEffectsManager::Deserialize(const char *filename)
{
    glitch::io::IReadFile *file = g_device->m_fileSystem->createAndOpenFile(filename);
    if (file == 0) {
        printf("assert %s failed(%d) %s\n", "false", 54,
               "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/Gameplay/Core/EffectsManager.cpp");
        return -1;
    }

    int version;
    file->read(&version, 4);
    if (version != 6) {
        printf("assert %s failed(%d) %s\n", "false", 65,
               "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/Gameplay/Core/EffectsManager.cpp");
        return -1;
    }

    for (int index = 0; m_unk_8.size() > index; ++index) {
        if (m_unk_8[index] != 0) {
            delete[] m_unk_8[index];
        }
    }
    m_unk_8.clear();

    file->read(&m_unk_0, 4);

    if (m_unk_4 != 0) {
        delete[] m_unk_4;
        m_unk_4 = 0;
    }
    m_unk_4 = new int[m_unk_0];

    for (unsigned int index = 0; index < static_cast<unsigned int>(m_unk_0); ++index) {
        int length;
        file->read(&length, 4);
        char *name = new char[length + 1];
        name[length] = '\0';
        file->read(name, length);
        m_unk_8.push_back(name);
        file->read(&m_unk_4[index], 4);
    }

    int dataSize;
    file->read(&dataSize, 4);
    char *data = new char[dataSize];
    file->read(data, dataSize);
    file->drop();

    if (m_memoryStream != 0) {
        delete m_memoryStream;
        m_memoryStream = 0;
    }
    m_memoryStream = new CMemoryStream(data, dataSize, true);
    return 0;
}

CEffectsManager::CEffectsManager()
{
    if (Singleton != NULL)
        printf("assert %s failed(%d) %s\n", "0 == Singleton", 0x16, "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/Gameplay/Core/EffectsManager.cpp");
    Singleton = this;
    m_memoryStream = NULL;
    m_unk_4 = NULL;
}

CMemoryStream *CEffectsManager::GetEffectStream(const char *effectName)
{
    const int count = m_unk_0;

    for (int index = 0; index != count; ++index) {
        char *name = m_unk_8[index];
        if (strcmp(effectName, name) == 0) {
            const int position = m_unk_4[index];
            CMemoryStream *stream = m_memoryStream;
            if (position > stream->m_unk_8)
                printf("assert %s failed(%d) %s\n", "pos <= m_length", 0x19, "../../src/IO/Memory/MemoryStream.h");
            stream->m_unk_C = position;
            return m_memoryStream;
        }
    }

    return NULL;
}
