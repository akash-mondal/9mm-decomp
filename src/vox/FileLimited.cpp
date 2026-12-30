#include "vox/FileLimited.h"
#include "functions.h"
#include "globals.h"

int vox::FileLimited::Tell()
{
    return m_unk_18;
}

bool vox::FileLimited::Write(const void *data, int value, int value2)
{
    return 0;
}
