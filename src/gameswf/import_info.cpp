#include "gameswf/import_info.h"
#include "gameswf/tu_string.h"
#include "functions.h"
#include "globals.h"

gameswf::import_info::~import_info()
{
}

gameswf::import_info::import_info(const gameswf::tu_string &a_tu_string, int value, const gameswf::tu_string &a_tu_string2)
    : gameswf::tu_string(a_tu_string), m_tu_string(a_tu_string2), m_unk_14(value)
{
}

gameswf::import_info::import_info(const gameswf::import_info &a_import_info)
    : gameswf::tu_string(a_import_info), m_tu_string(a_import_info.m_tu_string), m_unk_14(a_import_info.m_unk_14)
{
}
