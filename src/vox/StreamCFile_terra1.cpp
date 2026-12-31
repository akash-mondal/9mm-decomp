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

StreamCFile::StreamCFile(const char *path)
{
    m_unk_4 = 0;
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
    if (file_path(this).empty() || fs == 0) {
        return;
    }
    FileInterface *file = fs->OpenFile(const_cast<char *>(file_path(this).c_str()), static_cast<VoxFileAccessMode>(6));
    if (file != 0) {
        file->Seek(0, static_cast<VoxFileSeekOrigin>(2));
        m_unk_4 = file->Tell();
        file_fs(this)->CloseFile(file);
    } else {
        std::printf("[VOX W%d] %s could not access %s\n", 1, __FUNCTION__, file_path(this).c_str());
    }
}

StreamCursorInterface *StreamCFile::CreateNewCursor()
{
    if (m_unk_4 <= 0) {
        return 0;
    }
    void *mem = VoxAlloc(sizeof(StreamCFileCursor), (VoxMemHint)0);
    if (mem == 0) {
        return 0;
    }
    StreamCFileCursor *cursor = reinterpret_cast<StreamCFileCursor *>(mem);
    cursor->m_streamInterface = this;
    cursor->m_fileInterface = 0;
    cursor->m_unk_C = -1;
    cursor->Init();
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
        if (!file_path(m_streamInterface).empty()) {
            m_fileInterface = file_fs(m_streamInterface)->OpenFile(const_cast<char *>(file_path(m_streamInterface).c_str()), static_cast<VoxFileAccessMode>(6));
        }
    }
}

void StreamCFileCursor::Shutdown()
{
    if (m_fileInterface != 0) {
        FileSystemInterface *fs = m_streamInterface != 0 ? file_fs(m_streamInterface) : FileSystemInterface::GetInstance();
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
    int size = m_streamInterface != 0 ? m_streamInterface->Size() : 0;
    return (size - 1) <= m_unk_C;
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
    int target;
    if (whence == 1) {
        int base = m_unk_C < 0 ? m_fileInterface->Tell() : m_unk_C;
        target = base + offset;
        m_unk_C = target;
    } else if (whence == 2) {
        int size = m_streamInterface != 0 ? m_streamInterface->Size() : 0;
        target = size + ~offset;
        m_unk_C = target;
    } else if (whence == 0) {
        target = offset;
        m_unk_C = target;
    } else {
        target = m_unk_C;
    }
    int size = m_streamInterface != 0 ? m_streamInterface->Size() : 0;
    if (target >= 0 && target <= size) {
        int res = m_fileInterface->Seek(m_unk_C, static_cast<VoxFileSeekOrigin>(0));
        if (res != 0) {
            m_unk_C = -1;
        }
        return res;
    }
    m_unk_C = -1;
    return -1;
}

int StreamCFileCursor::Read(unsigned char *dst, int size)
{
    if (m_fileInterface == 0 || dst == 0 || size <= 0) {
        return 0;
    }
    if (m_unk_C < 0) {
        m_unk_C = m_fileInterface->Tell();
    }
    int read = m_fileInterface->Read(dst, 1, size);
    m_unk_C += read;
    return read;
}

void AccessController::GetWriteAccess()
{
    m_mutex.Lock();
    while (m_writers != 0 || m_readers != 0) {
        m_mutex.Unlock();
        usleep(1000);
        m_mutex.Lock();
    }
    m_writers = 1;
    m_mutex.Unlock();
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
    m_mutex.Lock();
    while (m_writers != 0) {
        m_mutex.Unlock();
        usleep(1000);
        m_mutex.Lock();
    }
    ++m_readers;
    m_mutex.Unlock();
}

void AccessController::ReleaseReadAccess()
{
    m_mutex.Lock();
    --m_readers;
    m_mutex.Unlock();
}

} // namespace vox
