#include "game/SockUtility.h"
#include <netdb.h>

extern "C" {
int XP_API_STRLEN(const char *);
char *XP_API_STRNEW(const char *);
void *XP_API_MEMSET(void *, int, unsigned int);
void *XP_API_MEMCPY(void *, const void *, unsigned int);
int XP_API_STRCMP(const char *, const char *);
int XP_API_GET_TIME();
void XP_DEBUG_OUT(const char *, ...);
}

struct SockHostEntry {
    char *m_name;
    char *m_1;
    int m_2;
    int m_addressLength;
    char **m_addresses;
};

pthread_t SockUtility::m_threadId;
SockHostEntry *SockUtility::m_hostTable[10];
volatile int SockUtility::m_hostTableLen;
volatile int SockUtility::m_gethostbynameState;
SockTime64 SockUtility::m_gethostbynametimeStart;

void SockUtility::threadGetHostByNameProcess(void *argument)
{
    pthread_setcanceltype(0, 0);
    m_gethostbynameState = 1;
    pthread_testcancel();

    char *hostName = static_cast<char *>(argument);
    hostent *host = gethostbyname(hostName);
    pthread_testcancel();

    if (host != NULL && m_hostTableLen <= 9) {
        int index = m_hostTableLen;
        SockHostEntry *entry = new SockHostEntry;
        m_hostTable[index] = entry;
        XP_API_MEMSET(entry, 0, sizeof(SockHostEntry));
        entry->m_addressLength = host->h_length;
        entry->m_name = XP_API_STRNEW(hostName);
        entry->m_addresses = new char *[1];
        entry->m_addresses[0] = new char[host->h_length];
        XP_API_MEMCPY(entry->m_addresses[0], host->h_addr_list[0], host->h_length);
        m_hostTableLen++;
    }

    m_gethostbynameState = 0;
}

SockHostEntry *SockUtility::GetHostByName(char *hostName)
{
    if (hostName == NULL || XP_API_STRLEN(hostName) > 1024) {
        XP_DEBUG_OUT("SockUtility::GetHostByName server name invalid:%s.", hostName);
        return NULL;
    }

    if (m_gethostbynameState == 1) {
        XP_DEBUG_OUT("SockUtility::GetHostByName he gethostbyname thread is running.");
        return NULL;
    }

    for (int index = 0; index < m_hostTableLen; index++) {
        SockHostEntry *entry = m_hostTable[index];
        if (entry != NULL && entry->m_name != NULL &&
            XP_API_STRCMP(hostName, entry->m_name) == 0) {
            XP_DEBUG_OUT("SockUtility::GetHostByName The gethostbyname thread is running.");
            return m_hostTable[index];
        }
    }

    if (m_gethostbynameState != 0)
        return NULL;

    XP_DEBUG_OUT("SockUtility::GetHostByName start get server:%s.", hostName);
    int startTime = XP_API_GET_TIME();
    m_gethostbynametimeStart.m_low = startTime;
    m_gethostbynametimeStart.m_high = startTime >> 31;
    m_gethostbynameState = 1;

    int result = pthread_create(
        &m_threadId, NULL,
        reinterpret_cast<void *(*)(void *)>(threadGetHostByNameProcess),
        hostName);
    if (result == 0)
        return NULL;

    XP_DEBUG_OUT("SockUtility::GetHostByName pthread_create failed:%d.", result);
    m_gethostbynameState = 0;
    return NULL;
}
