#include "vox/VoxUtils.h"
#include "vox/DataHandle.h"
#include "vox/VoxEngine.h"
#include "vox/FileSystemInterface.h"
#include "vox/FileSystemStdio.h"
#include "vox/FileInterface.h"
#include "vox/StreamMemoryBufferParams.h"
#include "functions.h"
#include "globals.h"

namespace vox {

DataHandle VoxUtils::LoadDataSourceFromFileEx(const char *path, int decoderType, VoxSourceLoadingFlags flags, int group)
{
    VoxEngine *engine = VoxEngine::GetVoxEngine();
    if (flags & 0x10000) {
        return engine->LoadDataSourceAsync(1, const_cast<char *>(path), decoderType, NULL, group, static_cast<VoxSourceLoadingFlags>(flags & 0xffff));
    }
    if (flags & 1) {
        return LoadDataSourceFromFileToRAM(path, decoderType, group);
    }
    if (flags == 2) {
        return LoadDataSourceFromFileAsRAW(path, decoderType, group);
    }
    return LoadDataSourceFromFile(path, decoderType, group);
}

DataHandle VoxUtils::LoadDataSourceFromFileAsRAW(const char *path, int decoderType, int group)
{
    VoxEngine *engine = VoxEngine::GetVoxEngine();
    DataHandle handle = LoadDataSourceFromFile(path, decoderType, group);
    return engine->ConvertToRawSource(handle);
}

DataHandle VoxUtils::LoadDataSourceFromFile(const char *path, int decoderType, int group)
{
    return VoxEngine::GetVoxEngine()->LoadDataSource(1, const_cast<char *>(path), decoderType, NULL, group);
}

DataHandle VoxUtils::LoadDataSourceFromFileToRAM(const char *path, int decoderType, int group)
{
    VoxEngine *engine = VoxEngine::GetVoxEngine();
    FileSystemInterface *fs = FileSystemInterface::GetInstance();
    if (fs) {
        FileInterface *file = fs->OpenFile(const_cast<char *>(path), static_cast<VoxFileAccessMode>(6));
        if (file) {
            file->Seek(0, static_cast<VoxFileSeekOrigin>(2));
            int size = file->Tell();
            if (size > 0) {
                file->Seek(0, static_cast<VoxFileSeekOrigin>(0));
                void *buffer = VoxAlloc(size);
                if (buffer) {
                    int totalRead = 0;
                    int bytesRead;
                    do {
                        int remaining = size - totalRead;
                        if (remaining < 0x10000) {
                            bytesRead = file->Read(static_cast<char *>(buffer) + totalRead, 1, remaining);
                        } else {
                            bytesRead = file->Read(static_cast<char *>(buffer) + totalRead, 1, 0x10000);
                        }
                        totalRead += bytesRead;
                    } while (bytesRead > 0);
                    fs->CloseFile(file);
                    if (totalRead > size) {
                        printf("[VOX W%d] Assertion failed (%s:%d): Read more data from file then size\n", 1, __FUNCTION__, 0x73);
                    }
                    StreamMemoryBufferParams params;
                    params.m_unk_0 = reinterpret_cast<int>(buffer);
                    params.m_unk_4 = size;
                    params.m_unk_8 = false;
                    params.m_unk_9 = true;
                    return engine->LoadDataSource(0, &params, decoderType, NULL, group);
                }
            }
            fs->CloseFile(file);
        }
    }
    return DataHandle();
}

}
