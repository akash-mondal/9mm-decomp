// Dungeon Hunter 2 reconstruction: github.com/AdamCelermajer/DH_sc
#include "vox/AccessController.h"
#include "vox/FileInterface.h"
#include "vox/FileSystemInterface.h"
#include "vox/StreamCFile.h"
#include "vox/StreamCFileCursor.h"
#include "functions.h"
#include <cstdio>
#include <string>
#include <unistd.h>
#include <new>
#include "globals.h"

namespace vox { struct _VoxSCFNewTag {}; }
inline void *operator new(size_t size, vox::VoxMemHint hint, vox::_VoxSCFNewTag)
{
    return VoxAlloc(size, hint);
}
inline void operator delete(void *ptr, vox::VoxMemHint, vox::_VoxSCFNewTag)
{
    VoxFree(ptr);
}

namespace vox {

typedef std::basic_string<char, std::char_traits<char>, SAllocator<char, (VoxMemHint)0> > VoxString;

static inline VoxString &file_path(StreamInterface *s)
{
    return *reinterpret_cast<VoxString *>(&s->m_unk_8);
}

static inline FileSystemInterface *&file_fs(StreamInterface *s)
{
    return *reinterpret_cast<FileSystemInterface **>(&s->m_unk_C);
}

StreamCFile::StreamCFile(const char *path) : StreamInterface()
{
    new (&file_path(this)) VoxString();
    if (path != 0) {
        file_path(this).assign(path);
        Init();
    }
}

void StreamCFile::Init()
{
    m_unk_4 = 0;
    FileSystemInterface *fs = FileSystemInterface::GetInstance();
    file_fs(this) = fs;
    if (!file_path(this).empty()) {
        if (fs != 0) {
            FileInterface *file = fs->OpenFile(const_cast<char *>(file_path(this).c_str()), static_cast<VoxFileAccessMode>(6));
            if (file != 0) {
                file->Seek(0, static_cast<VoxFileSeekOrigin>(2));
                m_unk_4 = file->Tell();
                file_fs(this)->CloseFile(file);
            } else {
                std::printf("[VOX W%d] %s could not access %s\n", 1, __FUNCTION__, file_path(this).c_str());
            }
        }
    }
}

StreamCursorInterface *StreamCFile::CreateNewCursor()
{
    if (m_unk_4 <= 0) {
        return 0;
    }
    StreamCFileCursor *cursor = reinterpret_cast<StreamCFileCursor *>(VoxAlloc(sizeof(StreamCFileCursor), (VoxMemHint)0));
    cursor->m_streamInterface = this;
    cursor = new (cursor) StreamCFileCursor();
    cursor->m_fileInterface = 0;
    cursor->m_unk_C = -1;
    cursor->StreamCFileCursor::Init();
    return cursor;
}

void StreamCFile::DestroyCursor(StreamCursorInterface *cursor)
{
    if (cursor != 0) {
        cursor->~StreamCursorInterface();
        VoxFree(cursor);
    }
}

void StreamCFileCursor::Init()
{
    if (m_streamInterface != 0 && m_fileInterface == 0) {
        const char *p = file_path(m_streamInterface).c_str();
        FileSystemInterface *fs = file_fs(m_streamInterface);
        if (p != 0) {
            m_fileInterface = fs->OpenFile(const_cast<char *>(p), static_cast<VoxFileAccessMode>(6));
        }
    }
    if (m_fileInterface == 0) {
        printf("[VOX W%d] Could not load file %s\n\n", 2, file_path(m_streamInterface).c_str());
    }
}

void StreamCFileCursor::Shutdown()
{
    if (m_streamInterface != 0) {
        if (m_fileInterface != 0) {
            FileSystemInterface *fs = file_fs(m_streamInterface);
            if (fs != 0) {
                fs->CloseFile(m_fileInterface);
            }
        }
    } else if (m_fileInterface != 0) {
        FileSystemInterface *fs = FileSystemInterface::GetInstance();
        if (fs != 0) {
            fs->CloseFile(m_fileInterface);
        }
    }
}

int StreamCFileCursor::Tell()
{
    if (m_fileInterface == 0) {
        return -1;
    }
    if (m_unk_C < 0) {
        m_unk_C = m_fileInterface->Tell();
    }
    return m_unk_C;
}

bool StreamCFileCursor::EndOfStream()
{
    if (m_fileInterface == 0) {
        return true;
    }
    if (m_unk_C < 0) {
        m_unk_C = Tell();
    }
    int pos = m_unk_C;
    int size = m_streamInterface != 0 ? m_streamInterface->Size() : 0;
    return (size - 1) <= pos;
}

StreamInterface *StreamCFileFactory(void *path)
{
    return new (static_cast<VoxMemHint>(0), _VoxSCFNewTag()) StreamCFile(static_cast<const char *>(path));
}

StreamCFile::~StreamCFile()
{
    file_path(this).~VoxString();
}

int StreamCFileCursor::Seek(int offset, int whence)
{
    if (m_fileInterface == 0) {
        return -1;
    }
    switch (whence) {
    case 0:
        m_unk_C = offset;
        break;
    case 1:
        if (m_unk_C < 0) {
            m_unk_C = m_fileInterface->Tell();
        }
        m_unk_C += offset;
        break;
    case 2: {
        int size = m_streamInterface != 0 ? m_streamInterface->Size() : 0;
        m_unk_C = size - offset - 1;
        break;
    }
    }
    int target = m_unk_C;
    if (target < 0) {
        m_unk_C = -1;
        return -1;
    }
    int size = m_streamInterface != 0 ? m_streamInterface->Size() : 0;
    if (target > size) {
        m_unk_C = -1;
        return -1;
    }
    return m_fileInterface->Seek(m_unk_C, static_cast<VoxFileSeekOrigin>(0));
}

int StreamCFileCursor::Read(unsigned char *dst, int size)
{
    if (m_fileInterface == 0 || size <= 0) {
        return 0;
    }
    if (m_unk_C < 0) {
        m_unk_C = m_fileInterface->Tell();
    }
    int n = m_fileInterface->Read(dst, 1, size);
    m_unk_C += n;
    return n;
}

void AccessController::GetWriteAccess()
{
    for (;;) {
        m_mutex.Lock();
        if (m_writers == 0 && m_readers == 0) {
            m_writers = 1;
            m_mutex.Unlock();
            return;
        }
        m_mutex.Unlock();
        usleep(1000);
    }
}

void Mutex::Unlock()
{
    pthread_mutex_unlock(reinterpret_cast<pthread_mutex_t *>(pad_0));
}

void Mutex::Lock()
{
    pthread_mutex_lock(reinterpret_cast<pthread_mutex_t *>(pad_0));
}

void AccessController::ReleaseWriteAccess()
{
    m_mutex.Lock();
    --m_writers;
    m_mutex.Unlock();
}

void AccessController::GetReadAccess()
{
    while (true) {
        m_mutex.Lock();
        if (m_writers == 0) {
            ++m_readers;
            m_mutex.Unlock();
            return;
        }
        m_mutex.Unlock();
        usleep(1000);
    }
}

void AccessController::ReleaseReadAccess()
{
    m_mutex.Lock();
    --m_readers;
    m_mutex.Unlock();
}

} // namespace vox

vox::Mutex::Mutex()
{
    pthread_mutex_init(reinterpret_cast<pthread_mutex_t *>(this), NULL);
}

static void *funcUpdate(void *p)
{
    return p;
}

vox::VoxThread::VoxThread(void (*callback)(void *, void *), void *first, void *second, const char *name)
    : m_unk_0(callback), m_unk_4(first), m_unk_8(second)
{
    m_unk_38 = true;
    m_unk_39 = true;
    m_unk_3C = 0.0;
    if (m_unk_0 == 0) {
        printf("[VOX W%d] Assertion failed (%s:%d): No callback defined, no thread created\n", 1, __FUNCTION__, 62);
        if (m_unk_0 == 0) {
            m_unk_39 = false;
            return;
        }
    }
    if (name != 0) {
        strncpy((char *)&m_unk_44, name, 63);
        m_unk_83 = false;
    } else {
        strcpy((char *)&m_unk_44, "VoxThread");
    }
    extern void *funcUpdate(void *) __attribute__((visibility("hidden")));
    if (pthread_create((pthread_t *)&m_unk_84, 0, funcUpdate, this)) {
        printf("[VOX W%d] Error in Creating thread\n\n", 1, 0);
    }
}

vox::StreamCFileCursor::~StreamCFileCursor()
{
    vox::StreamCFileCursor::Shutdown();
}
