#include "gameswf/as_environment.h"
#include "gameswf/player.h"
#include "gameswf/root.h"
#include "gameswf/smart_ptr_proxy.h"
#include "functions.h"
#include "globals.h"

gameswf::root *gameswf::as_environment::get_root() const
{
    return m_smart_ptr_proxy->get_root();
}
