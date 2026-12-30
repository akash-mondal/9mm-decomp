#include "game/CCustomFileSystem.h"
#include "game/CCustomPakReader.h"
#include "glitch/io/IReadFile.h"

extern void GetSaveFilePath(char *out, const char *filename);
extern char vt_0051db48[];

typedef std::vector<CCustomPakReader *, glitch::core::SAllocator<CCustomPakReader *> >
    CustomPakReaderVector;

CustomPakReaderVector::iterator (CustomPakReaderVector::*volatile g_eraseReader)(
    CustomPakReaderVector::iterator) = &CustomPakReaderVector::erase;

glitch::core::stringc CCustomFileSystem::getAbsolutePath(const glitch::core::stringc &path) const
{
    return glitch::io::CFileSystem::getAbsolutePath(path);
}

bool CCustomFileSystem::addCustomPakArchive(const char *filename, bool addToPack, bool addToServer)
{
    CCustomPakReader *volatile reader = 0;
    glitch::io::IReadFile *file = createAndOpenFile(filename);
    if (file) {
        reader = new CCustomPakReader(file, addToPack, addToServer);
        if (reader)
            m_unk_30.push_back(static_cast<CCustomPakReader *>(reader));
        file->drop();
    }
    return reader != 0;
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

CCustomFileSystem::~CCustomFileSystem()
{
    for (unsigned int i = 0; i < m_unk_30.size(); ++i)
        m_unk_30[i]->drop();
    m_unk_30.clear();
}

CCustomFileSystem::CCustomFileSystem() : m_unk_2D(false)
{
    *reinterpret_cast<void **>(this) = vt_0051db48;
}

bool CCustomFileSystem::removeFileArchive(const char *filename)
{
    for (int i = static_cast<int>(m_unk_30.size()) - 1; i >= 0; --i) {
        glitch::io::IReadFile *file = m_unk_30[i]->m_readFile;
        const char *archiveName = file ? file->getFileName() : 0;
        if (strcmp(filename, archiveName) != 0)
            continue;

        m_unk_30[i]->drop();
        m_unk_30.erase(m_unk_30.begin() + i);
        return true;
    }
    return glitch::io::CFileSystem::removeFileArchive(filename);
}

bool CCustomFileSystem::existFile(const char *filename) const
{
    glitch::core::stringc path(filename);
    char savePath[512];
    const char *targetPath = filename;

    if (path.find(".sav") != glitch::core::stringc::npos ||
        path.find(".dat") != glitch::core::stringc::npos) {
        GetSaveFilePath(savePath, path.c_str());
        targetPath = savePath;
    } else {
        for (unsigned int i = 0; i < m_unk_30.size(); ++i) {
            if (m_unk_30[i]->findFile(filename) != -1)
                return true;
        }
    }

    return glitch::io::CFileSystem::existFile(targetPath);
}

glitch::io::CWriteFile *CCustomFileSystem::createAndWriteFile(const char *filename, bool overwrite)
{
    glitch::core::stringc path(filename);
    char savePath[512];
    const char *targetPath = filename;

    if (path.find(".sav") != glitch::core::stringc::npos) {
        GetSaveFilePath(savePath, path.c_str());
        targetPath = savePath;
    }

    return glitch::io::CFileSystem::createAndWriteFile(targetPath, overwrite);
}
