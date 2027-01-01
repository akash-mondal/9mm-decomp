// Dungeon Hunter 2 reconstruction: github.com/AdamCelermajer/DH_sc
#include "vox/FileSystemInterface.h"
#include "vox/CZipReader.h"
#include "vox/FileInterface.h"
#include "vox/FileLimited.h"
#include "vox/FileSystemStdio.h"
#include "functions.h"
#include <cstring>
#include <new>
#include <string>
#include "globals.h"
#include "vox/VoxNew.h"

namespace vox {

typedef int (*ReadFn)(void *, int, int, void *);
typedef int (*WriteFn)(const void *, int, int, void *);
typedef int (*SeekFn)(void *, int, VoxFileSeekOrigin);
typedef int (*TellFn)(void *);
typedef void *(*OpenFn)(const char *, VoxFileAccessMode);
typedef void (*CloseFn)(void *);

static inline ReadFn io_read() { return reinterpret_cast<ReadFn *>(FileSystemInterface::m_IOFunc)[0]; }
static inline WriteFn io_write() { return reinterpret_cast<WriteFn *>(FileSystemInterface::m_IOFunc)[1]; }
static inline SeekFn io_seek() { return reinterpret_cast<SeekFn *>(FileSystemInterface::m_IOFunc)[2]; }
static inline TellFn io_tell() { return reinterpret_cast<TellFn *>(FileSystemInterface::m_IOFunc)[3]; }
static inline OpenFn io_open() { return reinterpret_cast<OpenFn *>(FileSystemInterface::m_IOFunc)[4]; }
static inline CloseFn io_close() { return reinterpret_cast<CloseFn *>(FileSystemInterface::m_IOFunc)[5]; }

int FileInterface::Read(void *dst, int size, int count)
{
    if (m_filePtr && dst) {
        const ReadFn read = io_read();
        if (read)
            return read(dst, size, count, m_filePtr);
    }
    return 0;
}

int FileInterface::Seek(int offset, VoxFileSeekOrigin whence)
{
    void *ptr = m_filePtr;
    if (ptr) {
        SeekFn fn = io_seek();
        if (fn) return fn(ptr, offset, whence);
    }
    return -1;
}

static inline TellFn io_tell2() { return reinterpret_cast<TellFn *>(FileSystemInterface::m_IOFunc)[3]; }
int FileInterface::Tell()
{
    void *filePtr = m_filePtr;
    if (filePtr) {
        TellFn fn = io_tell2();
        if (fn) return fn(filePtr);
    }
    return -1;
}

int FileInterface::Write(const void *src, int size, int count)
{
    if (m_filePtr && src) {
        const WriteFn fn = reinterpret_cast<WriteFn *>(&FileSystemInterface::m_IOFunc)[1];
        if (fn)
            return fn(src, size, count, m_filePtr);
    }
    return 0;
}

int FileLimited::Read(void *dst, int size, int count)
{
    if (m_unk_18 + count * size <= m_unk_14) {
        int result = io_read()(dst, size, count, m_filePtr);
        m_unk_18 += result * size;
        return result;
    }
    int fit = (m_unk_14 - m_unk_18) / size;
    if (fit <= 0)
        return 0;
    int result = io_read()(dst, size, fit, m_filePtr);
    m_unk_18 += result * size;
    return result;
}

int FileLimited::Seek(int offset, VoxFileSeekOrigin whence)
{
    int new_pos;
    int file_pos;
    switch (whence) {
    case 0:
        if (m_unk_14 < offset) { m_unk_18 = m_unk_14; return -1; }
        if (offset < 0) { m_unk_18 = -1; return -1; }
        new_pos = offset;
        file_pos = offset + m_unk_10;
        break;
    case 1:
        new_pos = m_unk_18 + offset;
        if (new_pos > m_unk_14) { m_unk_18 = m_unk_14; return -1; }
        if (new_pos < 0) { m_unk_18 = -1; return -1; }
        file_pos = new_pos - offset + m_unk_10 + offset;
        break;
    case 2:
        if (-offset > m_unk_14) { m_unk_18 = -1; return -1; }
        if (offset > 0) { m_unk_18 = m_unk_14; return -1; }
        new_pos = offset + m_unk_14;
        file_pos = m_unk_14 + m_unk_10 + offset;
        break;
    default:
        return -1;
    }
    int result = io_seek()(m_filePtr, file_pos, static_cast<VoxFileSeekOrigin>(0));
    if (result == 0) m_unk_18 = new_pos;
    return result;
}

int FileLimited::Tell()
{
    return m_unk_18;
}

FileSystemInterface::~FileSystemInterface()
{
    if (m_zipReader) {
        m_zipReader->~CZipReader();
        VoxFree(m_zipReader);
        m_zipReader = 0;
    }
}

vox::FileSystemStdio *vox::FileSystemInterface::m_instance = 0;

void FileSystemInterface::DestroyInstance() throw()
{
    if (m_instance) {
        m_instance->~FileSystemStdio();
        VoxFree(m_instance);
    }
    m_instance = 0;
}

FileSystemStdio *FileSystemInterface::GetInstance()
{
    if (!m_instance) {
        m_instance = static_cast<FileSystemStdio *>(VoxNewFileSystem());
    }
    return m_instance;
}

int FileSystemInterface::CloseFile(FileInterface *file)
{
    if (!file) return -1;
    void *handle = file->GetFilePtr();
    if (handle) io_close()(handle);
    file->~FileInterface();
    VoxFree(file);
    return 0;
}

int FileSystemInterface::SetArchive(const char *path, bool lower, bool strip, bool use)
{
    if (m_zipReader) {
        m_zipReader->~CZipReader();
        VoxFree(m_zipReader);
    }
    m_zipReader = new ((vox::VoxMemHint)0, vox::_VoxNewTag()) CZipReader(path, lower, strip);
    m_unk_4 = use;
    int result = 0;
    if (!m_zipReader->m_fileInterface) {
        m_zipReader->~CZipReader();
        VoxFree(m_zipReader);
        m_zipReader = 0;
        m_unk_4 = false;
        result = -1;
    }
    return result;
}

int FileSystemInterface::PushDirectory(char *path)
{
    if (!path) return -1;
    std::basic_string<char, std::char_traits<char>, vox::SAllocator<char> > s(path);
    m_unk_C.push_back(s);
    return 0;
}

int FileSystemInterface::PopDirectory()
{
    if (m_unk_C.size() != 0)
        m_unk_C.pop_back();
    return -1;
}

unsigned char FileSystemInterface::m_IOFunc[48] __attribute__((visibility("hidden")));
FileInterface *FileSystemInterface::OpenFile(char *name, VoxFileAccessMode mode)
{
    std::basic_string<char, std::char_traits<char>, SAllocator<char> > path("");
    if (m_unk_C.size()) path = m_unk_C.back();
    path.append(name);

    FileInterface *result = 0;
    void *h = 0;
    if (m_zipReader && m_unk_4) {
        int off, sz;
        if (m_zipReader->getFileInfo(path.c_str(), off, sz)) {
            h = io_open()(m_zipReader->m_unk_8.c_str(), mode);
            if (h) {
                result = new ((vox::VoxMemHint)0, vox::_VoxNewTag()) FileLimited(h, path.c_str(), off, sz);
            }
        }
    } else {
        h = io_open()(path.c_str(), mode);
        if (h) {
            result = new ((vox::VoxMemHint)0, vox::_VoxNewTag()) FileInterface(h, path.c_str());
        }
    }
    if (!result && m_zipReader && !m_unk_4) {
        int off, sz;
        if (m_zipReader->getFileInfo(path.c_str(), off, sz)) {
            h = io_open()(m_zipReader->m_unk_8.c_str(), mode);
            if (h) {
                result = new ((vox::VoxMemHint)0, vox::_VoxNewTag()) FileLimited(h, path.c_str(), off, sz);
            }
        }
    }
    if (!result && h) io_close()(h);
    return result;
}

} // namespace vox

vox::FileInterface::~FileInterface()
{
}

vox::FileSystemStdio *vox::VoxNewFileSystem()
{
    vox::FileSystemStdio *v0 = (vox::FileSystemStdio *)VoxAlloc(0x14, 0);
    v0->m_unk_4 = false;
    v0->m_zipReader = 0;
    new (&v0->m_unk_C) std::list<std::basic_string<char, std::char_traits<char>, vox::SAllocator<char> >, vox::SAllocator<std::basic_string<char, std::char_traits<char>, vox::SAllocator<char> > > >();
    *reinterpret_cast<void **>(v0) = (void *)0x52b048;
    void **t = reinterpret_cast<void **>(*(void **)0x514028);
    t[4] = (void *)0x1ccf08;
    t[5] = (void *)0x1cceff;
    t[0] = (void *)0x1ccfd5;
    t[1] = (void *)0x1ccfcc;
    t[2] = (void *)0x1ccf9d;
    t[3] = (void *)0x1ccf94;
    return v0;
}

vox::FileLimited::FileLimited(void *file, const char *name, int base, int limit)
    : FileInterface(file, name), m_unk_10(base), m_unk_14(limit), m_unk_18(0)
{
    m_unk_C = 1;
    Seek(0, (VoxFileSeekOrigin)0);
}

vox::FileLimited::~FileLimited()
{
}
