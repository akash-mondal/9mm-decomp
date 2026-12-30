#include "game/CCustomFileSystem.h"

extern void GetSaveFilePath(char *out, const char *filename);

glitch::io::IReadFile *CCustomFileSystem::createAndOpenFile(const char *filename)
{
    glitch::core::stringc path(filename);

    size_t pos = path.find(".psd");
    if (pos != glitch::core::stringc::npos ||
        (pos = path.find(".tga")) != glitch::core::stringc::npos ||
        (pos = path.find(".TGA")) != glitch::core::stringc::npos ||
        (pos = path.find(".dds")) != glitch::core::stringc::npos ||
        (pos = path.find(".pvx")) != glitch::core::stringc::npos)
    {
        path.replace(pos, path.size(), ".pvx");
        return reinterpret_cast<glitch::io::IReadFile *>(customCreateAndOpenFile(path.c_str()));
    }

    pos = path.find(".glsl");
    if (pos != glitch::core::stringc::npos && m_unk_2D)
    {
        path.replace(pos, path.size(), "_LOW.glsl");
        glitch::io::IReadFile *file = reinterpret_cast<glitch::io::IReadFile *>(customCreateAndOpenFile(path.c_str()));
        if (file)
            return file;
    }

    if (path.find(".sav") != glitch::core::stringc::npos || path.find(".dat") != glitch::core::stringc::npos)
    {
        char savePath[512];
        GetSaveFilePath(savePath, path.c_str());
        return reinterpret_cast<glitch::io::IReadFile *>(customCreateAndOpenFile(savePath));
    }

    return reinterpret_cast<glitch::io::IReadFile *>(customCreateAndOpenFile(filename));
}
