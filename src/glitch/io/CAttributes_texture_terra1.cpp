#include "glitch/core/SAllocator.h"
#include "glitch/video/CTextureManager.h"
#include "glitch/video/ITexture.h"
#include "glitch/video/IVideoDriver.h"
#include <boost/intrusive_ptr.hpp>

namespace glitch { namespace io {

boost::intrusive_ptr<video::ITexture> fromString(const core::stringc &str, video::IVideoDriver *driver)
{
    boost::intrusive_ptr<video::ITexture> result;
    if (driver && str != "") {
        const size_t sep = str.find(';', 0);
        const core::stringc first = str.substr(0, sep);
        const core::stringc second = str.substr(sep + 1, core::stringc::npos);
        result = driver->m_textureManager->getTexture(first.c_str(), second.c_str());
    }
    return result;
}

core::stringc toString(const boost::intrusive_ptr<video::ITexture> &texture, video::IVideoDriver *driver)
{
    core::stringc result;
    if (texture && driver) {
        const unsigned short id = texture->m_unk_28;
        const char *text = "<null>";
        if (driver->m_textureManager->get(id)) {
            const core::stringc *name = reinterpret_cast<const core::stringc *>(&driver->m_textureManager->m_entries[id].m_name->second.m_unk_0);
            if (!name->empty() && name->c_str())
                text = name->c_str();
        }
        result = text;
        result.push_back(';');
        result.append(texture->m_unk_8);
    }
    return result;
}

}} // namespace glitch::io
