#include "gameswf/triangle_intersector.h"
#include "functions.h"
#include "globals.h"

gameswf::triangle_intersector::~triangle_intersector()
{
    gameswf::destruct(m_tesselator_accepter);
}
