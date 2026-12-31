// glitch/IReferenceCounted_drop.cpp
// After IReferenceCounted.h of the Irrlicht Engine 1.5 (zlib licence).
#include "glitch/IReferenceCounted.h"

namespace glitch {

bool IReferenceCounted::drop() const
{
    if (--m_refCounter == 0) {
        const_cast<IReferenceCounted *>(this)->onDelete();
        delete this;
        return true;
    }
    return false;
}

}
