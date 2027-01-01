// glitch/io/CReadFile.cpp
// A file on the disk. After CReadFile.cpp of the Irrlicht Engine 1.5 (zlib licence).
#define NO_DYNAMIC_LIGHT_BODY
#include "glitch/ps/PSConstants.h"
#include "glitch/io/CReadFile.h"
#include "glitch/io/CFileSystem.h"
#include "functions.h"
#include <aio.h>
#include <stdio.h>
#include <algorithm>

namespace glitch { namespace io {

struct CReadFile::SAsyncReadDesc {
    CReadFile *file;
    void (*callback)(int, int, IReadFile *, void *);
    void *userData;
    aiocb control;
};

// a std::queue in the original: its constructor copies an empty deque
static inline const std::deque<CReadFile::SAsyncReadDesc *> &container(const std::deque<CReadFile::SAsyncReadDesc *> &container = std::deque<CReadFile::SAsyncReadDesc *>()) { return container; }

std::deque<CReadFile::SAsyncReadDesc *> CReadFile::AioReadInQueue(container());
CReadFile::SAsyncReadDesc *CReadFile::AioReadInProgress = 0;
struct sigaction CReadFile::OriginalSigAction;

IReadFile *CReadFile::clone(bool keepPosition) const
{
    CReadFile *file = new CReadFile(getFullPath(), false);
    file->m_unk_18 = m_unk_18;
    if (keepPosition)
        file->seek(getPos(), false);
    return file;
}

IReadFile *createReadFile(const char *fileName)
{
    CReadFile *file = new CReadFile(fileName, false);
    if (file->isOpen())
        return file;

    file->drop();
    return 0;
}

// The request in progress is ready: starts the next one
void CReadFile::aioSignalDone(int signal)
{
    SAsyncReadDesc *request = AioReadInProgress;
    const int bytesRead = aio_return(&request->control);
    const int error = aio_error(&request->control);
    request->file->m_unk_8 = false;
    request->callback(bytesRead, error, request->file, request->userData);
    delete request;

    if (AioReadInQueue.empty()) {
        AioReadInProgress = 0;
        sigaction(signal, &OriginalSigAction, 0);
    } else {
        AioReadInProgress = AioReadInQueue.front();
        AioReadInQueue.pop_front();
        aio_read(&AioReadInProgress->control);
    }
}

CReadFile::CReadFile(const char *fileName, bool obfuscated)
    : m_unk_C(0), m_size(0), m_fileName(fileName), m_unk_18(obfuscated)
{
    openFile();
    if (m_unk_18 && m_size < 4)
        m_unk_18 = false;
}

void CReadFile::openFile()
{
    if (m_fileName.size() == 0) {
        m_unk_C = 0;
        return;
    }

    m_unk_C = CFileSystem::open(m_fileName.c_str(), "rb");
    if (m_unk_C) {
        fseek(m_unk_C->m___sFILE, 0, SEEK_END);
        m_size = getPos();
        fseek(m_unk_C->m___sFILE, 0, SEEK_SET);
        m_unk_18 = m_unk_C->m_unk_10;
    }
}

bool CReadFile::readAsync(void *buffer, unsigned int sizeToRead, long position, void (*callback)(int, int, IReadFile *, void *), void *userData)
{
    SAsyncReadDesc *request = new SAsyncReadDesc;
    request->file = this;
    request->callback = callback;
    request->userData = userData;
    request->control.aio_fildes = fileno(m_unk_C->m___sFILE);
    request->control.aio_offset = position;
    request->control.aio_buf = buffer;
    request->control.aio_nbytes = sizeToRead;
    request->control.aio_sigevent.sigev_notify = SIGEV_SIGNAL;
    request->control.aio_sigevent.sigev_signo = SIGIO;
    m_unk_8 = true;

    if (AioReadInProgress) {
        sigset_t signals = sigmask(SIGIO);
        sigset_t oldSignals;
        sigprocmask(SIG_BLOCK, &signals, &oldSignals);
        AioReadInQueue.push_back(request);
        sigprocmask(SIG_SETMASK, &oldSignals, 0);
        return true;
    }

    AioReadInProgress = request;
    struct sigaction action;
    memset(&action, 0, sizeof(action));
    action.sa_handler = aioSignalDone;
    sigaction(SIGIO, &action, &OriginalSigAction);
    return aio_read(&request->control) == 0;
}

char *CReadFile::getFullPath() const
{
    return const_cast<char *>(m_unk_C->m_unk_8.c_str());
}

bool CReadFile::seek(long finalPos, bool relativeMovement)
{
    if (!isOpen())
        return false;

    return fseek(m_unk_C->m___sFILE, finalPos, relativeMovement ? SEEK_CUR : SEEK_SET) == 0;
}

long CReadFile::getPos() const
{
    return ftell(m_unk_C->m___sFILE);
}

// The first four bytes of an obfuscated file are changed
int CReadFile::read(void *buffer, unsigned int sizeToRead)
{
    if (!isOpen())
        return 0;

    int position = 0;
    if (m_unk_18)
        position = getPos();

    const int bytesRead = fread(buffer, 1, sizeToRead, m_unk_C->m___sFILE);

    if (m_unk_18 && position < 4) {
        const int count = std::min<unsigned int>(4 - position, sizeToRead);
        for (int i = 0; i < count; ++i)
            static_cast<char *>(buffer)[i] -= position + i + 1;
    }
    return bytesRead;
}

CReadFile::~CReadFile()
{
}

const char *CReadFile::getFileName() const
{
    return m_fileName.c_str();
}

long CReadFile::getSize() const
{
    return m_size;
}

bool CReadFile::readAsync(void *buffer, unsigned int sizeToRead, void (*callback)(int, int, IReadFile *, void *), void *userData)
{
    return readAsync(buffer, sizeToRead, getPos(), callback, userData);
}

} }
