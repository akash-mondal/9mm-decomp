#include "game/GLXPlayerComponent.h"
#include "game/GLXPlayerObserver.h"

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

int GLXPlayerComponent::GetUID()
{
    return reinterpret_cast<int>(m_uid);
}

unsigned long GLXPlayerComponent::GetGGI()
{
    return static_cast<unsigned long>(m_ggi);
}

void GLXPlayerComponent::SetGGI(unsigned long value)
{
    m_ggi = value;
}

void GLXPlayerComponent::RegisterObserver(GLXPlayerObserver *glxPlayerObserver)
{
    m_glxPlayerObserver = glxPlayerObserver;
}

GLXPlayerComponent::GLXPlayerComponent()
    : m_glxPlayerObserver(0)
    , m_ggi(0)
    , m_uid(0)
{
}
