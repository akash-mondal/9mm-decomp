#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/io/IAttribute.h"

namespace glitch { namespace io {
// size about 0x30 (never allocated alone)
struct CNumbersAttribute : glitch::io::IAttribute {
    HEADER_INLINE virtual ~CNumbersAttribute(); // slot +0x00 0x326cdc
    HEADER_INLINE virtual int getInt(); // slot +0x0C 0x3228d8
    HEADER_INLINE virtual float getFloat(); // slot +0x10 0x322b18
    HEADER_INLINE virtual glitch::video::SColorf getColorf(); // slot +0x14 0x322e18
    HEADER_INLINE virtual glitch::video::SColor getColor(); // slot +0x18 0x321a30
    HEADER_INLINE virtual glitch::core::stringc getString(); // slot +0x1C 0x327516
    HEADER_INLINE virtual glitch::core::stringw getStringW(); // slot +0x20 0x3267c6
    HEADER_INLINE virtual bool getBool(); // slot +0x28 0x322ac4
    HEADER_INLINE virtual glitch::core::vector3df getVector3d(); // slot +0x30 0x323040
    HEADER_INLINE virtual glitch::core::vector4d<float> getVector4d(); // slot +0x34 0x324260
    HEADER_INLINE virtual glitch::core::position2d<int> getPosition(); // slot +0x38 0x322f60
    HEADER_INLINE virtual glitch::core::recti getRect(); // slot +0x3C 0x323190
    HEADER_INLINE virtual glitch::core::quaternion getQuaternion(); // slot +0x40 0x324340
    HEADER_INLINE virtual glitch::core::matrix4 getMatrix(); // slot +0x44 0x3273b2
    HEADER_INLINE virtual glitch::core::triangle3df getTriangle(); // slot +0x48 0x322b4a
    HEADER_INLINE virtual glitch::core::vector2df getVector2d(); // slot +0x4C 0x322fc6
    HEADER_INLINE virtual glitch::core::line2df getLine2d(); // slot +0x5C 0x322d36
    HEADER_INLINE virtual glitch::core::line3df getLine3d(); // slot +0x64 0x323fea
    HEADER_INLINE virtual glitch::core::aabbox3df getBBox(); // slot +0x70 0x324136
    HEADER_INLINE virtual glitch::core::plane3df getPlane(); // slot +0x74 0x3246d4
    HEADER_INLINE virtual void setInt(int); // slot +0x88 0x322a8c
    HEADER_INLINE virtual void setFloat(float); // slot +0x8C 0x322a52
    HEADER_INLINE virtual void setString(const char *); // slot +0x90 0x32299e
    HEADER_INLINE virtual void setColor(glitch::video::SColorf); // slot +0x9C 0x323c56
    HEADER_INLINE virtual void setColor(glitch::video::SColor); // slot +0xA0 0x323b42
    HEADER_INLINE virtual void setBool(bool); // slot +0xA4 0x321aa6
    HEADER_INLINE virtual void setVector2d(glitch::core::vector2df); // slot +0xAC 0x3235e8
    HEADER_INLINE virtual void setVector3d(const glitch::core::vector3df &); // slot +0xB0 0x323d3c
    HEADER_INLINE virtual void setVector4d(const glitch::core::vector4d<float> &); // slot +0xB4 0x3244f0
    HEADER_INLINE virtual void setPosition(glitch::core::position2d<int>); // slot +0xB8 0x323ddc
    HEADER_INLINE virtual void setRect(glitch::core::recti); // slot +0xBC 0x323a76
    HEADER_INLINE virtual void setQuaternion(glitch::core::quaternion); // slot +0xC0 0x324426
    HEADER_INLINE virtual void setMatrix(glitch::core::matrix4); // slot +0xC4 0x323998
    HEADER_INLINE virtual void setLine2d(glitch::core::line2df); // slot +0xD8 0x3233d4
    HEADER_INLINE virtual void setLine2d(glitch::core::line2d<int>); // slot +0xDC 0x323494
    HEADER_INLINE virtual void setDimension2d(glitch::core::dimension2di); // slot +0xE8 0x323350
    HEADER_INLINE virtual void setPlane(glitch::core::plane3df); // slot +0xF0 0x3237d8
    HEADER_INLINE virtual glitch::io::E_ATTRIBUTE_TYPE getType() const; // slot +0x104 0x321ad4
    HEADER_INLINE virtual const wchar_t *getTypeString() const; // slot +0x108 0x321ae8
    HEADER_INLINE virtual std::vector<float, glitch::core::SAllocator<float> > getFloatArray(); // slot +0x10C 0x3249f6
    HEADER_INLINE virtual std::vector<int, glitch::core::SAllocator<int> > getIntArray(); // slot +0x110 0x324810
    HEADER_INLINE virtual void setBoundingBox(glitch::core::aabbox3df); // slot +0x114 0x323898
    HEADER_INLINE virtual void setTriangle3d(glitch::core::triangle3df); // slot +0x118 0x32366c
    HEADER_INLINE virtual void setVector2d(glitch::core::vector2di); // slot +0x11C 0x323560
    HEADER_INLINE virtual void setFloatArray(std::vector<float, glitch::core::SAllocator<float> > &); // slot +0x120 0x3232da
    HEADER_INLINE virtual void setIntArray(std::vector<int, glitch::core::SAllocator<int> > &); // slot +0x124 0x323262
    HEADER_INLINE virtual bool isNumberList(); // slot +0x128 0x321abe
    HEADER_INLINE virtual bool isFloat(); // slot +0x12C 0x321ac8

    HEADER_INLINE CNumbersAttribute(const char *, glitch::core::line3df, bool); // 0x32562c
    HEADER_INLINE CNumbersAttribute(const char *, glitch::core::line2df, bool); // 0x3256fa
    HEADER_INLINE CNumbersAttribute(const char *, glitch::core::triangle3df, bool); // 0x3257aa
    HEADER_INLINE CNumbersAttribute(const char *, glitch::core::plane3df, bool); // 0x325912
    HEADER_INLINE CNumbersAttribute(const char *, glitch::core::aabbox3df, bool); // 0x3259c2
    HEADER_INLINE CNumbersAttribute(const char *, glitch::core::quaternion, bool); // 0x325a90
    HEADER_INLINE CNumbersAttribute(const char *, glitch::core::matrix4, bool); // 0x325b78
    HEADER_INLINE CNumbersAttribute(const char *, glitch::core::recti, bool); // 0x325c3e
    HEADER_INLINE CNumbersAttribute(const char *, glitch::core::position2d<int>, bool); // 0x325cee
    HEADER_INLINE CNumbersAttribute(const char *, const glitch::core::vector4d<int> &, bool); // 0x325d80
    HEADER_INLINE CNumbersAttribute(const char *, const glitch::core::vector3di &, bool); // 0x325e4c
    HEADER_INLINE CNumbersAttribute(const char *, const glitch::core::vector2di &, bool); // 0x325eee
    HEADER_INLINE CNumbersAttribute(const char *, const glitch::core::vector4d<float> &, bool); // 0x325f80
    HEADER_INLINE CNumbersAttribute(const char *, const glitch::core::vector3df &, bool); // 0x32604c
    HEADER_INLINE CNumbersAttribute(const char *, const glitch::core::vector2df &, bool); // 0x3260ee
    HEADER_INLINE CNumbersAttribute(const char *, const glitch::video::SColorf &, bool); // 0x326180

    // sets all numbers to zero
    FORCE_INLINE void reset()
    {
        if (m_isFloat) {
            for (unsigned int i = 0; i < m_unk_28; ++i)
                m_unk_1C[i] = 0.0f;
        } else {
            for (unsigned int i = 0; i < m_unk_28; ++i)
                m_unk_10[i] = 0;
        }
    }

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
