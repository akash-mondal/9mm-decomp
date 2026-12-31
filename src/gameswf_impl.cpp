// gameswf_impl.cpp: memory, files and fonts for the Flash player
#include "game/Application.h"
#include "game/MpManager.h"
#include "gameswf/tu_file.h"
#include "gameswf/tu_string.h"
#include "glitch/IDevice.h"
#include "glitch/io/IFileSystem.h"
#include "glitch/io/IReadFile.h"
#include <cstdio>
#include <cstring>

extern glitch::IDevice *g_device;

void GlitchFree(void *memory);
void *GlitchAlloc(unsigned long size, glitch::memory::E_MEMORY_HINT hint);
gameswf::tu_string GetConfigValue(const char *name, const char *defaultValue);

enum { SEEK_OK = 0, SEEK_ERROR = 4 };

int fs_read_func(void *buffer, int size, void *appdata)
{
    return static_cast<glitch::io::IReadFile *>(appdata)->read(buffer, size);
}

void SwfFree(void *memory)
{
    GlitchFree(memory);
}

void *SwfAlloc(unsigned long size, swf::MemHint)
{
    return GlitchAlloc(size, static_cast<glitch::memory::E_MEMORY_HINT>(0));
}

#define ASSERT_FAILED(text, line) printf("assert %s failed(%d) %s\n", text, line, "/Developer/Gameloft/9mm/trunk/prj/MacOsx/../../src/gameswf_impl.cpp")

int fs_close_func(void *appdata)
{
    if (!appdata)
        ASSERT_FAILED("appdata", 0x6c);
    static_cast<glitch::io::IReadFile *>(appdata)->drop();
    return 0;
}

int fs_get_eof_func(void *appdata)
{
    if (!appdata)
        ASSERT_FAILED("appdata", 0x5b);
    glitch::io::IReadFile *file = static_cast<glitch::io::IReadFile *>(appdata);
    return file->getPos() == file->getSize();
}

int fs_tell_func(const void *appdata)
{
    if (!appdata)
        ASSERT_FAILED("appdata", 0x50);
    return static_cast<const glitch::io::IReadFile *>(appdata)->getPos();
}

int fs_seek_to_end_func(void *appdata)
{
    if (!appdata)
        ASSERT_FAILED("appdata", 0x3e);
    glitch::io::IReadFile *file = static_cast<glitch::io::IReadFile *>(appdata);
    return file->seek(file->getSize(), false) ? SEEK_OK : SEEK_ERROR;
}

int fs_seek_func(int position, void *appdata)
{
    if (!appdata)
        ASSERT_FAILED("appdata", 0x2c);
    return static_cast<glitch::io::IReadFile *>(appdata)->seek(position, false) ? SEEK_OK : SEEK_ERROR;
}

void *fs_open_func(const char *filename, const char *mode)
{
    if (!filename)
        ASSERT_FAILED("filename", 0x10);
    if (!mode)
        ASSERT_FAILED("mode", 0x11);
    return g_device->m_fileSystem->createAndOpenFile(filename);
}

int fs_write_func(const void *buffer, int size, void *appdata)
{
    ASSERT_FAILED("!\"not supported\"", 0x25);
    return fwrite(buffer, 1, size, static_cast<FILE *>(appdata));
}

bool get_fontfile(const char *fontName, bool bold, bool italic, char *path, int)
{
    const int language = Application::GetInstance()->m_unk_88;
    const bool isRussian = language == 9;
    if ((language >= 5 && language <= 7) || isRussian) {
        if (strcmp(fontName, "Lane A") == 0 || strcmp(fontName, "Uptown") == 0 || strcmp(fontName, "Blue Highway") == 0
            || strcmp(fontName, "Data Control") == 0 || strcmp(fontName, "Downcome") == 0
            || (isRussian && strcmp(fontName, "Daniel") == 0)
            || (MpManager::GetInstance()->IsMultiplayerGame() && (language == 6 || language == 7))) {
            switch (language) {
            case 5:
                fontName = "NewRodinPro-B";
                break;
            case 6:
                fontName = "NanumGothic";
                break;
            case 7:
                fontName = "wqy-zenhei";
                break;
            case 9:
                fontName = "Arial";
                break;
            }
        }
    }

    const char *style;
    if (bold)
        style = italic ? "BI" : "B";
    else
        style = italic ? "I" : "";

    const gameswf::tu_string folder = GetConfigValue("WorkingFolder", "./");
    sprintf(path, "%s/%s%s.ttf", folder.c_str(), fontName, style);

    gameswf::tu_file file(path, "rb");
    if (!file.m_unk_0)
        ASSERT_FAILED("false", 0xab);
    return true;
}
