// The vectors of the small structs of the game.
#include "game/CContainerDestroySound.h"
#include "game/CContainerGrenadeSound.h"
#include "game/CContainerHitProperty.h"
#include "glitch/core/rect.h"
#include "glitch/core/vector2d.h"
#include "glitch/io/SStreamItrWriter.h"
#include <algorithm>
#include <memory>
#include <vector>

template CContainerDestroySound *std::__uninitialized_copy_aux(CContainerDestroySound *, CContainerDestroySound *, CContainerDestroySound *, std::__false_type);
template CContainerGrenadeSound *std::__uninitialized_copy_aux(CContainerGrenadeSound *, CContainerGrenadeSound *, CContainerGrenadeSound *, std::__false_type);
template CContainerHitProperty *std::__uninitialized_copy_aux(CContainerHitProperty *, CContainerHitProperty *, CContainerHitProperty *, std::__false_type);
template glitch::core::recti *std::__uninitialized_copy_aux(glitch::core::recti *, glitch::core::recti *, glitch::core::recti *, std::__false_type);
template void std::vector<CContainerDestroySound>::_M_insert_aux(iterator, const CContainerDestroySound &);
template std::vector<int>::iterator std::vector<int>::erase(iterator, iterator);
template glitch::io::SStreamItrWriter *std::__copy_backward<false, std::random_access_iterator_tag>::__copy_b(glitch::io::SStreamItrWriter *, glitch::io::SStreamItrWriter *, glitch::io::SStreamItrWriter *);
