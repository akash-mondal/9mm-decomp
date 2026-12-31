// FlashManager_texture.cpp
#include "game/FlashManager.h"
#include "game/MyMenuFX.h"
#include "gameswf/bitmap_info.h"
#include "gameswf/movie_definition.h"
#include "gameswf/root.h"
#include "glitch/video/ITexture.h"

// replaces every picture of the menu film whose name contains the text
void FlashManager::SubstituteTexture(const char *name, boost::intrusive_ptr<glitch::video::ITexture> texture)
{
    gameswf::movie_definition *movie = m_myMenuFX->GetRoot()->get_movie_definition();
    const int count = movie->get_bitmap_info_count();
    for (int i = 0; i < count; ++i) {
        gameswf::bitmap_info *bitmap = movie->get_bitmap_info(i);
        if (strstr(bitmap->get_name().c_str(), name))
            bitmap->set_texture(texture.get(), bitmap->get_width(), bitmap->get_height());
    }
}
