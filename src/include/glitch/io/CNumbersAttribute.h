#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/io/IAttribute.h"

namespace glitch { namespace io {
// size about 0x30 (never allocated alone)
struct CNumbersAttribute : glitch::io::IAttribute {
    virtual ~CNumbersAttribute(); // slot +0x00 0x326cdc
    virtual int getInt(); // slot +0x0C 0x3228d8
    virtual float getFloat(); // slot +0x10 0x322b18
    virtual glitch::video::SColorf getColorf(); // slot +0x14 0x322e18
    virtual glitch::video::SColor getColor(); // slot +0x18 0x321a30
    virtual glitch::core::stringc getString(); // slot +0x1C 0x327516
    virtual glitch::core::stringw getStringW(); // slot +0x20 0x3267c6
    virtual bool getBool(); // slot +0x28 0x322ac4
    virtual glitch::core::vector3df getVector3d(); // slot +0x30 0x323040
    virtual glitch::core::vector4d<float> getVector4d(); // slot +0x34 0x324260
    virtual glitch::core::position2d<int> getPosition(); // slot +0x38 0x322f60
    virtual glitch::core::recti getRect(); // slot +0x3C 0x323190
    virtual glitch::core::quaternion getQuaternion(); // slot +0x40 0x324340
    virtual glitch::core::matrix4 getMatrix(); // slot +0x44 0x3273b2
    virtual glitch::core::triangle3df getTriangle(); // slot +0x48 0x322b4a
    virtual glitch::core::vector2di getVector2d(); // slot +0x4C 0x322fc6
    virtual glitch::core::line2df getLine2d(); // slot +0x5C 0x322d36
    virtual glitch::core::aabbox3df getLine3d(); // slot +0x64 0x323fea
    virtual glitch::core::aabbox3df getBBox(); // slot +0x70 0x324136
    virtual glitch::core::plane3df getPlane(); // slot +0x74 0x3246d4
    virtual void setInt(int); // slot +0x88 0x322a8c
    virtual void setFloat(float); // slot +0x8C 0x322a52
    virtual void setString(const char *); // slot +0x90 0x32299e
    virtual void setColor(glitch::video::SColorf); // slot +0x9C 0x323c56
    virtual void setColor(glitch::video::SColor); // slot +0xA0 0x323b42
    virtual void setBool(bool); // slot +0xA4 0x321aa6
    virtual void setVector2d(glitch::core::vector2df); // slot +0xAC 0x3235e8
    virtual void setVector3d(const glitch::core::vector3df &); // slot +0xB0 0x323d3c
    virtual void setVector4d(const glitch::core::vector4d<float> &); // slot +0xB4 0x3244f0
    virtual void setPosition(glitch::core::position2d<int>); // slot +0xB8 0x323ddc
    virtual void setRect(glitch::core::recti); // slot +0xBC 0x323a76
    virtual void setQuaternion(glitch::core::quaternion); // slot +0xC0 0x324426
    virtual void setMatrix(glitch::core::matrix4); // slot +0xC4 0x323998
    virtual void setLine2d(glitch::core::line2df); // slot +0xD8 0x3233d4
    virtual void setLine2d(glitch::core::line2d<int>); // slot +0xDC 0x323494
    virtual void setDimension2d(glitch::core::dimension2di); // slot +0xE8 0x323350
    virtual void setPlane(glitch::core::plane3df); // slot +0xF0 0x3237d8
    virtual glitch::io::E_ATTRIBUTE_TYPE getType() const; // slot +0x104 0x321ad4
    virtual const wchar_t *getTypeString() const; // slot +0x108 0x321ae8
    virtual std::vector<float, glitch::core::SAllocator<float> > getFloatArray(); // slot +0x10C 0x3249f6
    virtual std::vector<int, glitch::core::SAllocator<int> > getIntArray(); // slot +0x110 0x324810
    virtual void setBoundingBox(glitch::core::aabbox3df); // slot +0x114 0x323898
    virtual void setTriangle3d(glitch::core::triangle3df); // slot +0x118 0x32366c
    virtual void setVector2d(glitch::core::vector2di); // slot +0x11C 0x323560
    virtual void setFloatArray(std::vector<float, glitch::core::SAllocator<float> > &); // slot +0x120 0x3232da
    virtual void setIntArray(std::vector<int, glitch::core::SAllocator<int> > &); // slot +0x124 0x323262
    virtual bool isNumberList(); // slot +0x128 0x321abe
    virtual bool isFloat(); // slot +0x12C 0x321ac8

    CNumbersAttribute(const char *, glitch::core::line3df, bool); // 0x32562c
    CNumbersAttribute(const char *, glitch::core::line2df, bool); // 0x3256fa
    CNumbersAttribute(const char *, glitch::core::triangle3df, bool); // 0x3257aa
    CNumbersAttribute(const char *, glitch::core::plane3df, bool); // 0x325912
    CNumbersAttribute(const char *, glitch::core::aabbox3df, bool); // 0x3259c2
    CNumbersAttribute(const char *, glitch::core::quaternion, bool); // 0x325a90
    CNumbersAttribute(const char *, glitch::core::matrix4, bool); // 0x325b78
    CNumbersAttribute(const char *, glitch::core::recti, bool); // 0x325c3e
    CNumbersAttribute(const char *, glitch::core::position2d<int>, bool); // 0x325cee
    CNumbersAttribute(const char *, const glitch::core::vector4d<int> &, bool); // 0x325d80
    CNumbersAttribute(const char *, const glitch::core::vector3di &, bool); // 0x325e4c
    CNumbersAttribute(const char *, const glitch::core::vector2di &, bool); // 0x325eee
    CNumbersAttribute(const char *, const glitch::core::vector4d<float> &, bool); // 0x325f80
    CNumbersAttribute(const char *, const glitch::core::vector3df &, bool); // 0x32604c
    CNumbersAttribute(const char *, const glitch::core::vector2df &, bool); // 0x3260ee
    CNumbersAttribute(const char *, const glitch::video::SColorf &, bool); // 0x326180

    std::vector<int, glitch::core::SAllocator<int> > m_unk_10; // +0x10
    std::vector<float, glitch::core::SAllocator<float> > m_unk_1C; // +0x1C
    unsigned int m_unk_28; // +0x28
    bool m_isFloat; // +0x2C
    char pad_2D[3]; // +0x2D
};
}}
SIZE_IS(glitch::io::CNumbersAttribute, 0x30); // estimated
AT(glitch::io::CNumbersAttribute, m_unk_10, 0x10);
AT(glitch::io::CNumbersAttribute, m_isFloat, 0x2C);
