#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/IReferenceCounted.h"

namespace glitch { namespace io {
// size about 0x10 (never allocated alone)
struct IAttribute : glitch::IReferenceCounted {
    FORCE_INLINE IAttribute(bool userDefined = false) : m_unk_C(false) { m_unk_C = userDefined; }
    HEADER_INLINE virtual ~IAttribute(); // slot +0x00 0x3269ac
    HEADER_INLINE virtual int getInt(); // slot +0x0C 0x3217d4
    HEADER_INLINE virtual float getFloat(); // slot +0x10 0x3217dc
    HEADER_INLINE virtual glitch::video::SColorf getColorf(); // slot +0x14 0x322f46
    HEADER_INLINE virtual glitch::video::SColor getColor(); // slot +0x18 0x3217e4
    HEADER_INLINE virtual glitch::core::stringc getString(); // slot +0x1C 0x326958
    HEADER_INLINE virtual glitch::core::stringw getStringW(); // slot +0x20 0x321e38
    HEADER_INLINE virtual std::vector<glitch::core::stringw, glitch::core::SAllocator<glitch::core::stringw> > getArray(); // slot +0x24 0x323e64
    HEADER_INLINE virtual bool getBool(); // slot +0x28 0x3217f2
    HEADER_INLINE virtual void getBinary(void *, int); // slot +0x2C 0x3217fa
    HEADER_INLINE virtual glitch::core::vector3df getVector3d(); // slot +0x30 0x3230ec
    HEADER_INLINE virtual glitch::core::vector4d<float> getVector4d(); // slot +0x34 0x323178
    HEADER_INLINE virtual glitch::core::position2d<int> getPosition(); // slot +0x38 0x321e48
    HEADER_INLINE virtual glitch::core::recti getRect(); // slot +0x3C 0x321e60
    HEADER_INLINE virtual glitch::core::quaternion getQuaternion(); // slot +0x40 0x321800
    HEADER_INLINE virtual glitch::core::matrix4 getMatrix(); // slot +0x44 0x3274e8
    HEADER_INLINE virtual glitch::core::triangle3df getTriangle(); // slot +0x48 0x323e82
    HEADER_INLINE virtual glitch::core::vector2df getVector2d(); // slot +0x4C 0x321e86
    HEADER_INLINE virtual glitch::core::vector2di getVector2di(); // slot +0x50 0x321e98
    HEADER_INLINE virtual glitch::core::vector3di getVector3di(); // slot +0x54 0x321eb0
    HEADER_INLINE virtual glitch::core::vector4d<int> getVector4di(); // slot +0x58 0x321ece
    HEADER_INLINE virtual glitch::core::line2df getLine2d(); // slot +0x5C 0x323fce
    HEADER_INLINE virtual glitch::core::line2d<int> getLine2di(); // slot +0x60 0x321ef4
    HEADER_INLINE virtual glitch::core::line3df getLine3d(); // slot +0x64 0x321f1a
    HEADER_INLINE virtual glitch::core::line3d<int> getLine3di(); // slot +0x68 0x321f3c
    HEADER_INLINE virtual glitch::core::dimension2di getDimension2d(); // slot +0x6C 0x321f70
    HEADER_INLINE virtual glitch::core::aabbox3df getBBox(); // slot +0x70 0x321e12
    HEADER_INLINE virtual glitch::core::plane3df getPlane(); // slot +0x74 0x321f7a
    HEADER_INLINE virtual boost::intrusive_ptr<glitch::video::ITexture> getTexture(); // slot +0x78 0x321f9e
    HEADER_INLINE virtual boost::intrusive_ptr<glitch::video::CLight> getLight(); // slot +0x7C 0x321fae
    HEADER_INLINE virtual const char *getEnum(); // slot +0x80 0x32181c
    HEADER_INLINE virtual void *getUserPointer(); // slot +0x84 0x321824
    HEADER_INLINE virtual void setInt(int); // slot +0x88 0x32182c
    HEADER_INLINE virtual void setFloat(float); // slot +0x8C 0x321832
    HEADER_INLINE virtual void setString(const char *); // slot +0x90 0x321838
    HEADER_INLINE virtual void setString(const wchar_t *); // slot +0x94 0x327650
    HEADER_INLINE virtual void setArray(std::vector<glitch::core::stringw, glitch::core::SAllocator<glitch::core::stringw> >); // slot +0x98 0x32183e
    HEADER_INLINE virtual void setColor(glitch::video::SColorf); // slot +0x9C 0x321844
    HEADER_INLINE virtual void setColor(glitch::video::SColor); // slot +0xA0 0x32184a
    HEADER_INLINE virtual void setBool(bool); // slot +0xA4 0x321850
    HEADER_INLINE virtual void setBinary(void *, int); // slot +0xA8 0x321856
    HEADER_INLINE virtual void setVector2d(glitch::core::vector2df); // slot +0xAC 0x32185c
    HEADER_INLINE virtual void setVector3d(const glitch::core::vector3df &); // slot +0xB0 0x321862
    HEADER_INLINE virtual void setVector4d(const glitch::core::vector4d<float> &); // slot +0xB4 0x321868
    HEADER_INLINE virtual void setPosition(glitch::core::position2d<int>); // slot +0xB8 0x32186e
    HEADER_INLINE virtual void setRect(glitch::core::recti); // slot +0xBC 0x321874
    HEADER_INLINE virtual void setQuaternion(glitch::core::quaternion); // slot +0xC0 0x32187a
    HEADER_INLINE virtual void setMatrix(glitch::core::matrix4); // slot +0xC4 0x321880
    HEADER_INLINE virtual void setTriangle(glitch::core::triangle3df); // slot +0xC8 0x321886
    HEADER_INLINE virtual void setVector2di(glitch::core::vector2di); // slot +0xCC 0x32188c
    HEADER_INLINE virtual void setVector3di(const glitch::core::vector3di &); // slot +0xD0 0x321892
    HEADER_INLINE virtual void setVector4di(const glitch::core::vector4d<int> &); // slot +0xD4 0x321898
    HEADER_INLINE virtual void setLine2d(glitch::core::line2df); // slot +0xD8 0x32189e
    HEADER_INLINE virtual void setLine2d(glitch::core::line2d<int>); // slot +0xDC 0x3218a4
    HEADER_INLINE virtual void setLine3d(glitch::core::line3df); // slot +0xE0 0x3218aa
    HEADER_INLINE virtual void setLine3d(glitch::core::line3d<int>); // slot +0xE4 0x3218b0
    HEADER_INLINE virtual void setDimension2d(glitch::core::dimension2di); // slot +0xE8 0x3218b6
    HEADER_INLINE virtual void setBBox(glitch::core::aabbox3df); // slot +0xEC 0x3218bc
    HEADER_INLINE virtual void setPlane(glitch::core::plane3df); // slot +0xF0 0x3218c2
    HEADER_INLINE virtual void setUserPointer(void *); // slot +0xF4 0x3218c8
    HEADER_INLINE virtual void setEnum(const char *, const char *const *); // slot +0xF8 0x3218ce
    HEADER_INLINE virtual void setTexture(const boost::intrusive_ptr<glitch::video::ITexture> &); // slot +0xFC 0x3218d4
    HEADER_INLINE virtual void setLight(boost::intrusive_ptr<glitch::video::CLight>); // slot +0x100 0x3218da
    virtual glitch::io::E_ATTRIBUTE_TYPE getType() const = 0; // slot +0x104
    virtual const wchar_t *getTypeString() const = 0; // slot +0x108

    glitch::core::stringc m_unk_8; // +0x8
    bool m_unk_C; // +0xC
    bool m_bool; // +0xD
    char pad_E[2]; // +0xE
};
}}
SIZE_IS(glitch::io::IAttribute, 0x10); // estimated
AT(glitch::io::IAttribute, m_unk_8, 0x8);
AT(glitch::io::IAttribute, m_bool, 0xD);
