#include "game/channel.h"
#include "game/item.h"

template void std::vector<channel>::resize(size_type, value_type);
template std::vector<channel>& std::vector<channel>::operator=(const std::vector<channel> &);
template void std::vector<item>::resize(size_type, value_type);
template std::vector<item>& std::vector<item>::operator=(const std::vector<item> &);
