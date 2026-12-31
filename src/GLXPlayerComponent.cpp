#include "game/GLXPlayerComponent.h"
#include "functions.h"
#include "globals.h"
#include "game/GLXPlayerObserver.h"

void GLXPlayerComponent::SetGGI(unsigned long value)
{
    m_ggi = value;
}

int GLXPlayerComponent::GetUID()
{
    return reinterpret_cast<int>(m_uid);
}

unsigned long GLXPlayerComponent::GetGGI()
{
    return static_cast<unsigned long>(m_ggi);
}

void GLXPlayerComponent::RegisterObserver(GLXPlayerObserver *glxPlayerObserver)
{
    m_glxPlayerObserver = glxPlayerObserver;
}

extern "C" int XP_API_STRNEW(...);

void GLXPlayerComponent::SetUID(char *value)
{
    if (m_uid) {
        delete m_uid;
        m_uid = 0;
    }
    m_uid = reinterpret_cast<char *>(XP_API_STRNEW(value));
}

GLXPlayerComponent::~GLXPlayerComponent()
{
    m_glxPlayerObserver = 0;
    m_ggi = 0;
    if (m_uid) {
        delete m_uid;
        m_uid = 0;
    }
}

GLXPlayerComponent::GLXPlayerComponent()
    : m_glxPlayerObserver(0)
    , m_ggi(0)
    , m_uid(0)
{
}
