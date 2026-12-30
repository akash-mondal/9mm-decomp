#include "glitch/ps/PSConstants.h"
#include "glitch/collada/STriggeredEvent.h"
#include "glitch/os/Printer.h"





// place unknown
namespace glitch {
namespace collada {
void FxEchoNotHandledEvents(const STriggeredEvent &event, void *)
{
    os::Printer::log("Warning - Event not handled : See collada::CSceneNodeAnimator::setEventsCallback", ELOGL_1);
    os::Printer::log(event.m_unk_4, ELOGL_1);
}
}
}
