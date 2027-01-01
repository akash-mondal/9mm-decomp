#include "glitch/ps/PSConstants.h"
#include "game/CCustomFileSystem.h"
#include "game/CCustomPakReader.h"
#include "glitch/io/IReadFile.h"

extern void GetSaveFilePath(char *out, const char *filename);
extern char vt_0051db48[];
extern "C" void fn_00444476(void *archives, void *position);
typedef std::vector<CCustomPakReader *, glitch::core::SAllocator<CCustomPakReader *> >
    CustomPakReaderVector;

glitch::io::IWriteFile *CCustomFileSystem::createAndWriteFile(const char *filename, bool overwrite)
{
    glitch::core::stringc path(filename);
    char savePath[512];

    if (path.find(".sav") != glitch::core::stringc::npos) {
        GetSaveFilePath(savePath, path.c_str());
        return glitch::io::CFileSystem::createAndWriteFile(savePath, overwrite);
    }

    return glitch::io::CFileSystem::createAndWriteFile(filename, overwrite);
}

bool CCustomFileSystem::existFile(const char *filename) const
{
    glitch::core::stringc path(filename);
    char savePath[512];

    if (path.find(".sav") != glitch::core::stringc::npos ||
        path.find(".dat") != glitch::core::stringc::npos) {
        GetSaveFilePath(savePath, path.c_str());
        return glitch::io::CFileSystem::existFile(savePath);
    }

    for (unsigned int i = 0; i < m_unk_30.size(); ++i) {
        if (m_unk_30[i]->findFile(filename) != -1)
            return true;
    }
    return glitch::io::CFileSystem::existFile(filename);
}

glitch::io::IReadFile *CCustomFileSystem::createAndOpenFile(const char *filename)
{
    glitch::core::stringc path(filename);
    glitch::io::IReadFile *result = 0;

    size_t pos = path.find(".psd");
    if (pos != glitch::core::stringc::npos ||
        (pos = path.find(".tga")) != glitch::core::stringc::npos ||
        (pos = path.find(".TGA")) != glitch::core::stringc::npos ||
        (pos = path.find(".dds")) != glitch::core::stringc::npos ||
        (pos = path.find(".pvx")) != glitch::core::stringc::npos)
    {
        path.replace(pos, path.size(), ".pvx");
        result = reinterpret_cast<glitch::io::IReadFile *>(customCreateAndOpenFile(path.c_str()));
        return result;
    }

    pos = path.find(".glsl");
    if (pos != glitch::core::stringc::npos && m_unk_2D)
    {
        path.replace(pos, path.size(), "_LOW.glsl");
        result = reinterpret_cast<glitch::io::IReadFile *>(customCreateAndOpenFile(path.c_str()));
    }
    if (!result)
    {
        if (path.find(".sav") != glitch::core::stringc::npos || path.find(".dat") != glitch::core::stringc::npos)
        {
            char savePath[512];
            GetSaveFilePath(savePath, path.c_str());
            result = reinterpret_cast<glitch::io::IReadFile *>(customCreateAndOpenFile(savePath));
        }
        else
        {
            result = reinterpret_cast<glitch::io::IReadFile *>(customCreateAndOpenFile(filename));
        }
    }
    return result;
}

bool CCustomFileSystem::removeFileArchive(const char *filename)
{
    for (int i = static_cast<int>(m_unk_30.size()) - 1; i >= 0; --i) {
        glitch::io::IReadFile *file = m_unk_30[i]->m_readFile;
        const char *archiveName = file ? file->getFileName() : 0;
        if (strcmp(filename, archiveName) != 0)
            continue;

        m_unk_30[i]->drop();
        fn_00444476(&m_unk_30, &*(m_unk_30.begin() + i));
        return true;
    }
    return glitch::io::CFileSystem::removeFileArchive(filename);
}

CCustomFileSystem::CCustomFileSystem() : m_unk_2D(false)
{
}

CCustomFileSystem::~CCustomFileSystem()
{
    for (unsigned int i = 0; i < m_unk_30.size(); ++i)
        m_unk_30[i]->drop();
    m_unk_30.clear();
}

int CCustomFileSystem::customCreateAndOpenFile(const char *filename)
{
    for (unsigned int i = 0; i < m_unk_30.size(); ++i) {
        int file = m_unk_30[i]->openFile(filename);
        if (file)
            return file;
    }
    return reinterpret_cast<int>(glitch::io::CFileSystem::createAndOpenFile(filename));
}

bool CCustomFileSystem::addCustomPakArchive(const char *filename, bool addToPack, bool addToServer)
{
    CCustomPakReader *reader = 0;
    glitch::io::IReadFile *file = createAndOpenFile(filename);
    if (file) {
        reader = new CCustomPakReader(file, addToPack, addToServer);
        if (reader)
            m_unk_30.push_back(reader);
        file->drop();
    }
    return reader != 0;
}

glitch::core::stringc CCustomFileSystem::getAbsolutePath(const glitch::core::stringc &path) const
{
    return glitch::io::CFileSystem::getAbsolutePath(path);
}
