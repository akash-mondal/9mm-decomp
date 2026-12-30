#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/IReferenceCounted.h"

namespace glitch { namespace io {
// size about 0x10 (never allocated alone)
struct IAttribute : glitch::IReferenceCounted {
    virtual ~IAttribute(); // slot +0x00 0x3269ac
    virtual int getInt(); // slot +0x0C 0x3217d4
    virtual float getFloat(); // slot +0x10 0x3217dc
    virtual glitch::video::SColorf getColorf(); // slot +0x14 0x322f46
    virtual glitch::video::SColor getColor(); // slot +0x18 0x3217e4
    virtual glitch::core::stringc getString(); // slot +0x1C 0x326958
    virtual glitch::core::stringw getStringW(); // slot +0x20 0x321e38
    virtual std::vector<glitch::core::stringw, glitch::core::SAllocator<glitch::core::stringw> > getArray(); // slot +0x24 0x323e64
    virtual bool getBool(); // slot +0x28 0x3217f2
    virtual void getBinary(void *, int); // slot +0x2C 0x3217fa
    virtual glitch::core::vector3df getVector3d(); // slot +0x30 0x3230ec
    virtual glitch::core::vector4d<float> getVector4d(); // slot +0x34 0x323178
    virtual glitch::core::position2d<int> getPosition(); // slot +0x38 0x321e48
    virtual glitch::core::recti getRect(); // slot +0x3C 0x321e60
    virtual glitch::core::quaternion getQuaternion(); // slot +0x40 0x321800
    virtual glitch::core::matrix4 getMatrix(); // slot +0x44 0x3274e8
    virtual glitch::core::triangle3df getTriangle(); // slot +0x48 0x323e82
    virtual glitch::core::vector2di getVector2d(); // slot +0x4C 0x321e86
    virtual glitch::core::vector2di getVector2di(); // slot +0x50 0x321e98
    virtual glitch::core::vector3df getVector3di(); // slot +0x54 0x321eb0
    virtual glitch::core::vector4d<float> getVector4di(); // slot +0x58 0x321ece
    virtual glitch::core::line2df getLine2d(); // slot +0x5C 0x323fce
    virtual glitch::core::line2d<int> getLine2di(); // slot +0x60 0x321ef4
    virtual glitch::core::aabbox3df getLine3d(); // slot +0x64 0x321f1a
    virtual glitch::core::aabbox3df getLine3di(); // slot +0x68 0x321f3c
    virtual bool getDimension2d(); // slot +0x6C 0x321f70
    virtual glitch::core::aabbox3df getBBox(); // slot +0x70 0x321e12
    virtual glitch::core::plane3df getPlane(); // slot +0x74 0x321f7a
    virtual boost::intrusive_ptr<glitch::video::ITexture> getTexture(); // slot +0x78 0x321f9e
    virtual boost::intrusive_ptr<glitch::video::CLight> getLight(); // slot +0x7C 0x321fae
    virtual const char *getEnum(); // slot +0x80 0x32181c
    virtual void *getUserPointer(); // slot +0x84 0x321824
    virtual void setInt(int); // slot +0x88 0x32182c
    virtual void setFloat(float); // slot +0x8C 0x321832
    virtual void setString(const char *); // slot +0x90 0x321838
    virtual void setString(const wchar_t *); // slot +0x94 0x327650
    virtual void setArray(std::vector<glitch::core::stringw, glitch::core::SAllocator<glitch::core::stringw> >); // slot +0x98 0x32183e
    virtual void setColor(glitch::video::SColorf); // slot +0x9C 0x321844
    virtual void setColor(glitch::video::SColor); // slot +0xA0 0x32184a
    virtual void setBool(bool); // slot +0xA4 0x321850
    virtual void setBinary(void *, int); // slot +0xA8 0x321856
    virtual void setVector2d(glitch::core::vector2df); // slot +0xAC 0x32185c
    virtual void setVector3d(const glitch::core::vector3df &); // slot +0xB0 0x321862
    virtual void setVector4d(const glitch::core::vector4d<float> &); // slot +0xB4 0x321868
    virtual void setPosition(glitch::core::position2d<int>); // slot +0xB8 0x32186e
    virtual void setRect(glitch::core::recti); // slot +0xBC 0x321874
    virtual void setQuaternion(glitch::core::quaternion); // slot +0xC0 0x32187a
    virtual void setMatrix(glitch::core::matrix4); // slot +0xC4 0x321880
    virtual void setTriangle(glitch::core::triangle3df); // slot +0xC8 0x321886
    virtual void setVector2di(glitch::core::vector2di); // slot +0xCC 0x32188c
    virtual void setVector3di(const glitch::core::vector3di &); // slot +0xD0 0x321892
    virtual void setVector4di(const glitch::core::vector4d<int> &); // slot +0xD4 0x321898
    virtual void setLine2d(glitch::core::line2df); // slot +0xD8 0x32189e
    virtual void setLine2d(glitch::core::line2d<int>); // slot +0xDC 0x3218a4
    virtual void setLine3d(glitch::core::line3df); // slot +0xE0 0x3218aa
    virtual void setLine3d(glitch::core::line3d<int>); // slot +0xE4 0x3218b0
    virtual void setDimension2d(glitch::core::dimension2di); // slot +0xE8 0x3218b6
    virtual void setBBox(glitch::core::aabbox3df); // slot +0xEC 0x3218bc
    virtual void setPlane(glitch::core::plane3df); // slot +0xF0 0x3218c2
    virtual void setUserPointer(void *); // slot +0xF4 0x3218c8
    virtual void setEnum(const char *, const char *const *); // slot +0xF8 0x3218ce
    virtual void setTexture(const boost::intrusive_ptr<glitch::video::ITexture> &); // slot +0xFC 0x3218d4
    virtual void setLight(boost::intrusive_ptr<glitch::video::CLight>); // slot +0x100 0x3218da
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
