#include "vox/FileInterface.h"
#include "functions.h"
#include "globals.h"

char *vox::FileInterface::GetFilePath()
{
    return const_cast<char *>(m_filePath.c_str());
}

void *vox::FileInterface::GetFilePtr()
{
    return m_filePtr;
}
