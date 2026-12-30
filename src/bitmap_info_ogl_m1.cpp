#include "game/bitmap_info_ogl.h"
#include "functions.h"
#include "gameswf/membuf.h"
#include "glitch/video/CImage.h"
#include "glitch/io/CMemoryReadFile.h"
#include "glitch/video/CTextureManager.h"
#include "glitch/video/ITexture.h"
#include "glitch/video/IVideoDriver.h"
#include "glitch/video/SScopedDriverOption.h"

extern int g_004970c0[];
extern unsigned char (*g_00514238)[0x28];

void bitmap_info_ogl::layout()
{
    if (m_unk_10) {
        return;
    }

    char name[64];
    sprintf(name, "bitmap_info_ogl_0x%x", this);

    glitch::video::SScopedDriverOption option(
        m_videoDriver, glitch::video::EVDO_16, false);

    glitch::video::CTextureManager *textureManager =
        m_videoDriver->m_textureManager;
    bool tiled = false;
    if (textureManager) {
        tiled = ((textureManager->m_unk_74 >> 4) & 1) != 0;
        if (m_unk_C != tiled) {
            if (m_unk_C) {
                textureManager->m_unk_74 |= 0x10;
            } else {
                textureManager->m_unk_74 &= ~0x10u;
            }
        }
    }

    if (m_unk_18) {
        if (m_unk_C &&
            (m_videoDriver->m_unk_74 & 0x2000) != 0 &&
            (m_videoDriver->m_unk_74 & 0x4000) != 0 &&
            (g_00514238[m_unk_18->m_unk_20][0] & 8) == 0 &&
            !m_unk_18->m_unk_28) {
            m_unk_10 = textureManager->addTexture(
                name, m_unk_18, false,
                glitch::video::ETL_LINEAR_UNIFORM_PITCH);
        } else {
            m_unk_10 = textureManager->addTexture(
                name, m_unk_18, false, glitch::video::ETL_LINEAR);
        }

        m_unk_D = true;

        const int minFilter = g_004970c0[static_cast<int>(m_unk_2C)];
        if (static_cast<unsigned int>(minFilter) !=
                ((m_unk_10->m_unk_24 >> 12) & 7u) &&
            (m_unk_10->m_unk_2A > 1 || minFilter <= 1)) {
            m_unk_10->m_unk_24 =
                (m_unk_10->m_unk_24 & ~(7u << 12)) |
                ((static_cast<unsigned int>(minFilter) & 7u) << 12);
            m_unk_10->m_unk_2C |= 4;
        }

        const int magFilter = g_004970c0[static_cast<int>(m_mag_filter)];
        if (static_cast<unsigned int>(magFilter) !=
            ((m_unk_10->m_unk_24 >> 15) & 7u)) {
            m_unk_10->m_unk_24 =
                (m_unk_10->m_unk_24 & ~(7u << 15)) |
                ((static_cast<unsigned int>(magFilter) & 7u) << 15);
            m_unk_10->m_unk_2C |= 8;
        }

        m_unk_18 = 0;
    } else if (m_membuf) {
        glitch::io::CMemoryReadFile *file = glitch::io::createMemoryReadFile(
            m_membuf->m_unk_8, static_cast<long>(m_membuf->m_unk_0),
            name, false);
        m_unk_10 = textureManager->getTexture(file, 0, false);

        const int minFilter = g_004970c0[static_cast<int>(m_unk_2C)];
        if (static_cast<unsigned int>(minFilter) !=
                ((m_unk_10->m_unk_24 >> 12) & 7u) &&
            (m_unk_10->m_unk_2A > 1 || minFilter <= 1)) {
            m_unk_10->m_unk_24 =
                (m_unk_10->m_unk_24 & ~(7u << 12)) |
                ((static_cast<unsigned int>(minFilter) & 7u) << 12);
            m_unk_10->m_unk_2C |= 4;
        }

        const int magFilter = g_004970c0[static_cast<int>(m_mag_filter)];
        if (static_cast<unsigned int>(magFilter) !=
            ((m_unk_10->m_unk_24 >> 15) & 7u)) {
            m_unk_10->m_unk_24 =
                (m_unk_10->m_unk_24 & ~(7u << 15)) |
                ((static_cast<unsigned int>(magFilter) & 7u) << 15);
            m_unk_10->m_unk_2C |= 8;
        }

        m_unk_D = true;
        file->drop();
        gameswf::destruct(m_membuf);
        m_membuf = 0;
    }

    if (textureManager) {
        unsigned int flags = textureManager->m_unk_74;
        if (((flags >> 4) & 1) != tiled) {
            if (tiled) {
                flags |= 0x10;
            } else {
                flags &= ~0x10u;
            }
            textureManager->m_unk_74 = flags;
        }
    }

    if (option.m_videoDriver &&
        option.m_unk_8 !=
            ((option.m_videoDriver->m_unk_60 & option.m_unk_4) != 0)) {
        option.m_videoDriver->setOption(option.m_unk_4, option.m_unk_8);
    }
}
