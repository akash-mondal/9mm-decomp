#include "vox/AccessController.h"
#include "functions.h"
#include "globals.h"

vox::AccessController::~AccessController()
{
    m_mutex.Unlock();
}
