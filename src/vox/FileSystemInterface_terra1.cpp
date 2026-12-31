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
    void *file = m_filePtr;
    if (file && dst) {
        const ReadFn read = io_read();
        if (read)
            return read(dst, size, count, file);
    }
    return 0;
}

int FileInterface::Seek(int offset, VoxFileSeekOrigin whence)
{
    if (m_filePtr && io_seek()) return io_seek()(m_filePtr, offset, whence);
    return -1;
}

int FileInterface::Tell()
{
    if (m_filePtr && io_tell()) return io_tell()(m_filePtr);
    return -1;
}

int FileInterface::Write(const void *src, int size, int count)
{
    if (m_filePtr && src && io_write())
        return io_write()(src, size, count, m_filePtr);
    return 0;
}

int FileLimited::Read(void *dst, int size, int count)
{
    int result = 0;
    if (m_unk_18 + count * size <= m_unk_14) {
        result = io_read()(dst, size, count, m_filePtr);
        m_unk_18 += result * size;
    } else {
        int fit = (m_unk_14 - m_unk_18) / size;
        if (fit > 0) {
            result = io_read()(dst, size, fit, m_filePtr);
            m_unk_18 += result * size;
        }
    }
    return result;
}

int FileLimited::Seek(int offset, VoxFileSeekOrigin whence)
{
    int new_pos = 0;
    int file_pos = 0;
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
        file_pos = m_unk_18 + m_unk_10 + offset;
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
    if (!io_seek()) { m_unk_18 = -1; return -1; }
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
    if (handle && io_close()) io_close()(handle);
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
    void *raw = VoxAlloc(sizeof(CZipReader), static_cast<VoxMemHint>(0));
    m_zipReader = new (raw) CZipReader(path, lower, strip);
    m_unk_4 = use;
    if (m_zipReader && m_zipReader->m_fileInterface) return 0;
    if (m_zipReader) {
        m_zipReader->~CZipReader();
        VoxFree(m_zipReader);
        m_zipReader = 0;
    }
    m_unk_4 = false;
    return -1;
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

FileInterface *FileSystemInterface::OpenFile(char *name, VoxFileAccessMode mode)
{
    if (!io_open()) return 0;
    std::basic_string<char, std::char_traits<char>, SAllocator<char> > path;
    if (!m_unk_C.empty()) path = m_unk_C.back();
    path.append(name);

    if (m_zipReader && m_unk_4) {
        int off = 0, sz = 0;
        if (m_zipReader->getFileInfo(path.c_str(), off, sz)) {
            void *h = io_open()(m_zipReader->m_unk_8.c_str(), mode);
            if (h) {
                void *raw = VoxAlloc(sizeof(FileLimited), static_cast<VoxMemHint>(0));
                return new (raw) FileLimited(h, m_zipReader->m_unk_8.c_str(), off, sz);
            }
        }
    }
    if (void *h = io_open()(path.c_str(), mode)) {
        void *raw = VoxAlloc(sizeof(FileInterface), static_cast<VoxMemHint>(0));
        FileInterface *f = static_cast<FileInterface *>(raw);
        f->m_filePtr = h;
        f->m_filePath = path;
        f->m_unk_C = 0;
        return f;
    }
    if (m_zipReader && !m_unk_4) {
        int off = 0, sz = 0;
        if (m_zipReader->getFileInfo(path.c_str(), off, sz)) {
            void *h = io_open()(m_zipReader->m_unk_8.c_str(), mode);
            if (h) {
                void *raw = VoxAlloc(sizeof(FileLimited), static_cast<VoxMemHint>(0));
                return new (raw) FileLimited(h, m_zipReader->m_unk_8.c_str(), off, sz);
            }
        }
    }
    return 0;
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
{
    m_filePtr = file;
    m_unk_C = 0;
    if (name)
        m_filePath.assign(name);
    m_unk_10 = base;
    m_unk_14 = limit;
    m_unk_18 = 0;
    m_unk_C = 1;
    Seek(0, (VoxFileSeekOrigin)0);
}
