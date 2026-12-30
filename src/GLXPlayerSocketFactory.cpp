#include "game/GLXPlayerSocketFactory.h"
#include "game/CIPhoneSocket.h"



CIPhoneSocket *GLXPlayerSocketFactory::GetSocket(char *host, int port, GLXPlayerSocketObserver *observer)
{
    return new CIPhoneSocket(host, port, observer);
}
