// 9mm decompilation (modes per Gangstar Vegas vox_engine.cpp)
#include "vox/FileSystemStdio.h"
#include "functions.h"
#include <cstdio>
#include <new>

namespace vox { struct _VoxFSNewTag {}; }
inline void *operator new(size_t size, vox::VoxMemHint hint, vox::_VoxFSNewTag)
{
    return VoxAlloc(size, hint);
}
inline void operator delete(void *ptr, vox::VoxMemHint, vox::_VoxFSNewTag)
{
    VoxFree(ptr);
}

namespace vox {

// openStdIO returns FILE* (void*)
void *openStdIO(const char *path, VoxFileAccessMode mode)
{
    switch (static_cast<int>(mode)) {
    case 0: return fopen(path, "r");
    case 1: return fopen(path, "w");
    case 2: return fopen(path, "a");
    case 3: return fopen(path, "r+");
    case 4: return fopen(path, "w+");
    case 5: return fopen(path, "a+");
    case 6: return fopen(path, "rb");
    case 7: return fopen(path, "wb");
    case 8: return fopen(path, "ab");
    case 9: return fopen(path, "r+b");
    case 10: return fopen(path, "w+b");
    case 11: return fopen(path, "a+b");
    default: return 0;
    }
}

FileSystemStdio *VoxNewFileSystem()
{
    FileSystemStdio *fs = new (static_cast<VoxMemHint>(0), _VoxFSNewTag()) FileSystemStdio();
    void **io = reinterpret_cast<void **>(FileSystemInterface::m_IOFunc);
    io[4] = reinterpret_cast<void *>(&openStdIO);
    io[5] = reinterpret_cast<void *>(&closeStdIO);
    io[0] = reinterpret_cast<void *>(&readStdIO);
    io[1] = reinterpret_cast<void *>(&writeStdIO);
    io[2] = reinterpret_cast<void *>(&seekStdIO);
    io[3] = reinterpret_cast<void *>(&tellStdIO);
    return fs;
}

}
