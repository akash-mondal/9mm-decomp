#include "glitch/ps/PSConstants.h"
#include "glitch/CLogger.h"
#include "glitch/IEventReceiver.h"
#include "functions.h"
#include "globals.h"



void glitch::CLogger::setReceiver(glitch::IEventReceiver *value)
{
    m_receiver = value;
}
