#include "game/StateAutomat.h"
#include "game/CMemoryStream.h"
#include "Structs/GameObjectState.h"
#include "glitch/IDevice.h"
#include "glitch/io/IFileSystem.h"
#include "glitch/io/IReadFile.h"
#include <cstdio>

extern glitch::IDevice **g_00514658;

StateAutomat::Data::Data(glitch::core::stringc &filename, StateAutomat::Interface &interface)
{
    m_unk_0 = 0;
    m_unk_4 = NULL;
    m_unk_8 = 0;

    glitch::core::stringc path(filename);
    path.append(".graphml");

    glitch::io::IReadFile *file = (*g_00514658)->m_fileSystem->createAndOpenFile(path.c_str());
    if (!file)
        return;

    const unsigned int size = static_cast<unsigned int>(file->getSize());
    char *data = new char[size];
    file->read(data, size);
    file->drop();

    CMemoryStream *stream = new CMemoryStream(data, size, true);

    m_unk_0 = stream->ReadInt();
    m_unk_4 = new Structs::GameObjectState *[m_unk_0];
    for (int i = 0; i < m_unk_0; ++i) {
        const int type = stream->ReadInt();
        stream->m_unk_C -= 4;
        if (stream->m_unk_C > stream->m_unk_8)
            printf("assert %s failed(%d) %s\n", "m_pos <= m_length", 26,
                   "../../src/IO/Memory/MemoryStream.h");

        Structs::GameObjectState *state = interface.SA_CreateStateData(type, stream);
        if (!state)
            printf("assert %s failed(%d) %s\n", "data", 138,
                   "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/Gameplay/Core/AI/StateAutomat.cpp");
        m_unk_4[i] = state;
    }
}
