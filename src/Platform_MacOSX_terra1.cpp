#include <cstdio>
#include <cstring>
#include <sys/sysctl.h>
#include <sys/time.h>

extern char g_moudlePath[];

void GetSystemInfo(char **deviceModel, char **osName)
{
    size_t len;
    sysctlbyname("hw.machine", 0, &len, 0, 0);
    *deviceModel = new char[len];
    std::memset(*deviceModel, 0, len);
    sysctlbyname("hw.machine", *deviceModel, &len, 0, 0);

    *osName = new char[7];
    std::memset(*osName, 0, 7);
    std::strcpy(*osName, "MacOSX");
}

int GetMSTime()
{
    struct timeval tv;
    gettimeofday(&tv, 0);
    return (static_cast<unsigned int>(tv.tv_sec) & 0xffff) * 1000 + tv.tv_usec / 1000;
}

void GetSaveFilePath(char *out, const char *filename)
{
    std::sprintf(out, "%s%s%s", g_moudlePath, "/", filename);
}
