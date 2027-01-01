#include "game/CLobbyParameterAndQuery.h"

#include <cstring>
#include <new>

extern "C" {
int XP_API_FILE_CLOSE(void *);
int XP_API_FILE_GET_LENGTH(void *);
void *XP_API_FILE_OPEN(const char *, const char *);
void XP_API_FILE_READ(void *, unsigned int, unsigned int, void *);
int XP_API_STRLEN(const char *);
int XP_API_ATOI(const char *);
int XP_API_STRCMP(const char *, const char *);
void XP_API_MEMCPY(void *, const void *, unsigned int);
void XP_API_MEMSET(void *, int, unsigned int);
void XP_API_STRTRIM(char *);
int XP_API_PARSE_DATA(char *, char *, int, char);
char *XP_API_STRNCPY(char *, const char *, unsigned int);
char *XP_API_ITOA(unsigned int, char *, int);
void XP_DEBUG_OUT(const char *, ...);
}

char *CLobbyParameterAndQuery::PackParameter(int &outputLength)
{
    outputLength = 0;

    int totalSize = 0;
    for (int i = 0; i < m_unk_4; i++)
        totalSize += m_unk_18[i];

    char number[8] = {};
    int numberLength = 0;
    if (m_unk_44 > 0) {
        numberLength = strlen(XP_API_ITOA(static_cast<unsigned int>(m_unk_44), number, 10));
        totalSize += numberLength + 4;
    }

    char *result = NULL;
    if (totalSize != 0) {
        result = new char[totalSize + 2];
        XP_API_MEMSET(result, 0, totalSize + 2);

        int offset = 1;
        int parameterCount = m_unk_4;
        for (int i = 0; i < m_unk_4; i++) {
            int parameterLength = m_unk_18[i];
            if (parameterLength == 0) {
                parameterCount--;
                continue;
            }
            XP_API_MEMCPY(result + offset, m_unk_14[i], parameterLength);
            offset += parameterLength;
        }

        if (m_unk_44 > 0) {
            parameterCount++;
            int encodedLength = numberLength + 4;
            char *encoded = new char[encodedLength];
            XP_API_MEMSET(encoded, 0, encodedLength);
            encoded[0] = 0x0b;
            encoded[1] = static_cast<char>(m_unk_40);
            encoded[2] = static_cast<char>((numberLength & 0xff00) >> 8);
            encoded[3] = static_cast<char>(numberLength);
            XP_API_MEMCPY(encoded + 4, number, numberLength);
            XP_API_MEMCPY(result + offset, encoded, encodedLength);
            offset += encodedLength;
        }

        result[0] = static_cast<char>(parameterCount);
        outputLength = offset;
    }

    return result;
}

CLobbyParameterAndQuery::~CLobbyParameterAndQuery()
{
}

CLobbyParameterAndQuery::CLobbyParameterAndQuery()
{
    int bufferSize;
    void *file = XP_API_FILE_OPEN("oconf.bar", "r");
    if (!file) {
        XP_DEBUG_OUT("[CLobbyParameterAndQuery] not found \n", "oconf.bar");
        return;
    }

    int fileLength = XP_API_FILE_GET_LENGTH(file);
    bufferSize = fileLength + 1;

    char *data = new char[bufferSize];
    XP_API_MEMSET(data, 0, bufferSize);
    XP_API_FILE_READ(data, fileLength, 1, file);

    int lineIndex = 1;
    char *line = new char[bufferSize];
    XP_API_MEMSET(line, 0, bufferSize);
    XP_API_PARSE_DATA(data, line, 0, '\n');
    int lineLength = XP_API_STRLEN(line);
    if (lineLength >= 1 && line[lineLength - 1] == '\r')
        line[lineLength - 1] = '\0';

    char key[32];
    char value[256];
    while (lineLength > 0) {
        memset(key, 0, sizeof(key));
        memset(value, 0, sizeof(value));
        XP_API_PARSE_DATA(line, key, 0, ':');
        int valueOffset = XP_API_PARSE_DATA(line, value, 1, ':');
        XP_API_MEMSET(value, 0, sizeof(value));
        XP_API_MEMCPY(value, line + valueOffset, XP_API_STRLEN(line) - valueOffset);
        XP_API_STRTRIM(key);
        XP_API_STRTRIM(value);

        if (!XP_API_STRCMP(key, "GAME_PARAM_COUNT")) {
            int count = XP_API_ATOI(value);
            if (count >= 11)
                m_unk_4 = 10;
            else
                m_unk_4 = count;
        }

        if (!XP_API_STRCMP(key, "GAME_PARAM_TYPE")) {
            int i = 0;
            int valueLength = XP_API_STRLEN(value);
            int typeIndex = 0;
            int tokenStart = 0;
            for (; i < valueLength; i++) {
                int next = i + 1;
                if ((next == valueLength || value[next] == '|') && typeIndex < m_unk_4) {
                    char token[10];
                    memset(token, 0, sizeof(token));
                    XP_API_STRNCPY(token, value + tokenStart, next - tokenStart);
                    m_unk_8[typeIndex] = static_cast<unsigned char>(XP_API_ATOI(token));
                    tokenStart = next + 1;
                    typeIndex++;
                }
            }
        }

        XP_API_MEMSET(line, 0, bufferSize);
        XP_API_PARSE_DATA(data, line, lineIndex, '\n');
        lineLength = XP_API_STRLEN(line);
        if (lineLength >= 1 && line[lineLength - 1] == '\r')
            line[lineLength - 1] = '\0';
        lineIndex++;
    }

    if (line)
        delete line;
    if (data)
        delete data;
    XP_API_FILE_CLOSE(file);

    m_unk_14 = NULL;
    if (m_unk_4) {
        m_unk_14 = static_cast<char **>(
            operator new[](static_cast<unsigned long>(m_unk_4) * sizeof(char *)));
        for (int i = 0; i < m_unk_4; i++) {
            m_unk_14[i] = NULL;
            m_unk_18[i] = 0;
        }
    }
    m_unk_40 = COMPARE_OPT_T_7;
    m_unk_44 = 0;
}
