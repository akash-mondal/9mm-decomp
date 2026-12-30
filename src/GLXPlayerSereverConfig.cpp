#include "game/GLXPlayerSereverConfig.h"
#include "functions.h"
#include "globals.h"

char *GLXPlayerSereverConfig::GetXPlayerURL()
{
    return reinterpret_cast<char *>(GetValue("XplayerURL"));
}

char *GLXPlayerSereverConfig::GetPhpVer()
{
    return reinterpret_cast<char *>(GetValue("XPPHPVerNo"));
}

void GLXPlayerSereverConfig::GetGameLatestVersion()
{
    GetValue("latest");
}

void GLXPlayerSereverConfig::GetGameMinVersion()
{
    GetValue("min");
}

GLXPlayerSereverConfig::~GLXPlayerSereverConfig()
{
    if (m_unk_3C) {
        delete m_unk_3C;
        m_unk_3C = 0;
    }
    if (m_unk_40) {
        delete m_unk_40;
        m_unk_40 = 0;
    }
}
