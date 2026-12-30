#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/core/detail/SIDedCollection.h"
#include "glitch/core/detail/sidedcollection/SValueTraits.h"
#include "glitch/video/detail/shadermanager/SShaderProperties.h"

namespace glitch { namespace video {
// size 0x40
struct IShaderManager {
    virtual ~IShaderManager(); // slot +0x00 0x393c88
    virtual void init(glitch::video::IVideoDriver *, bool); // slot +0x08 0x393e7a
    virtual int removeUnusedShaders(); // slot +0x0C 0x393ab0
    virtual void clearDriverSpecificResources(); // slot +0x10 0x393852
    virtual boost::intrusive_ptr<glitch::video::CGLSLShader> createEmptyShader(const char *) = 0; // slot +0x14
    virtual boost::intrusive_ptr<glitch::video::CGenericBaker> createBatchBaker(const glitch::video::IShader *) const; // slot +0x18 0x3937f8

    IShaderManager(); // 0x3938a6
    HEADER_INLINE boost::intrusive_ptr<glitch::video::IBatchBaker> getBatchBaker(unsigned short) const; // 0x39362e
    HEADER_INLINE bool removeBatchBaker(unsigned short); // 0x3936ec
    bool addShader(const boost::intrusive_ptr<glitch::video::IShader> &); // 0x393bfa
    void addShaderSearchPath(const char *, bool); // 0x393d1e

    glitch::core::detail::SIDedCollection<boost::intrusive_ptr<glitch::video::IShader>, unsigned short, false, glitch::video::detail::shadermanager::SShaderProperties, glitch::core::detail::sidedcollection::SValueTraits> m_unk_4; // +0x4
    glitch::video::IVideoDriver *m_videoDriver; // +0x2C
    std::vector<glitch::core::stringc, glitch::core::SAllocator<glitch::core::stringc> > m_unk_30; // +0x30
    glitch::core::stringc m_unk_3C; // +0x3C
};
}}
SIZE_IS(glitch::video::IShaderManager, 0x40);
AT(glitch::video::IShaderManager, m_unk_4, 0x4);
AT(glitch::video::IShaderManager, m_unk_3C, 0x3C);
