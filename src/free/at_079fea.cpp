#include "glitch/ps/PSConstants.h"
#include "glitch/core/vector3d.h"
#include <cstdio>

extern unsigned int g_005597d4;

static unsigned int NextRand()
{
    g_005597d4 = g_005597d4 * 0x19660d + 0x3c6ef35f;
    return g_005597d4 >> 16;
}

static float Clamp01(float n)
{
    if (n < 0.0f) {
        n = 0.0f;
    }
    if (n < 1.0f) {
        return n;
    }
    return 1.0f;
}

float ClosestPointSegmentSegment(const glitch::core::vector3df &p1,
                                 const glitch::core::vector3df &q1,
                                 const glitch::core::vector3df &p2,
                                 const glitch::core::vector3df &q2,
                                 float &s,
                                 float &t,
                                 glitch::core::vector3df &c1,
                                 glitch::core::vector3df &c2)
{
    float d1x = q1.X - p1.X;
    float d1y = q1.Y - p1.Y;
    float d1z = q1.Z - p1.Z;

    float d2x = q2.X - p2.X;
    float d2y = q2.Y - p2.Y;
    float d2z = q2.Z - p2.Z;

    float rx = p1.X - p2.X;
    float ry = p1.Y - p2.Y;
    float rz = p1.Z - p2.Z;

    float a = d1x * d1x + d1y * d1y + d1z * d1z;
    float e = d2x * d2x + d2y * d2y + d2z * d2z;
    float f = d2x * rx + d2y * ry + d2z * rz;

    if (a <= 0.001f && e <= 0.001f) {
        s = 0.0f;
        t = 0.0f;
    } else if (a <= 0.001f) {
        s = 0.0f;
        t = Clamp01(f / e);
    } else {
        float c = d1x * rx + d1y * ry + d1z * rz;
        if (e <= 0.001f) {
            t = 0.0f;
            s = Clamp01(-c / a);
        } else {
            float b = d1x * d2x + d1y * d2y + d1z * d2z;
            float denom = a * e - b * b;
            if (denom != 0.0f) {
                s = Clamp01((b * f - c * e) / denom);
            } else {
                s = 0.0f;
            }
            t = b * s + f;
            if (t < 0.0f) {
                t = 0.0f;
                s = Clamp01(-c / a);
            } else if (t > e) {
                t = 1.0f;
                s = Clamp01((b - c) / a);
            } else {
                t = t / e;
            }
        }
    }

    c1.X = p1.X + d1x * s;
    c1.Y = p1.Y + d1y * s;
    c1.Z = p1.Z + d1z * s;

    c2.X = p2.X + d2x * t;
    c2.Y = p2.Y + d2y * t;
    c2.Z = p2.Z + d2z * t;

    float diffX = c1.X - c2.X;
    float diffY = c1.Y - c2.Y;
    float diffZ = c1.Z - c2.Z;
    return diffX * diffX + diffY * diffY + diffZ * diffZ;
}

static inline unsigned int NextRandS(unsigned int &s)
{
    s = s * 0x19660d + 0x3c6ef35f;
    return s >> 16;
}

void DECODE_XOR32(char *inBuf, unsigned int inSize, char *outBuf, unsigned int seed)
{
    unsigned int st = seed;
    unsigned int i;
    for (i = 0; i + 3 < inSize;) {
        unsigned int dir = NextRandS(st) & 1;
        unsigned int shift = NextRandS(st) & 31;
        unsigned int val =
            (static_cast<unsigned int>(static_cast<unsigned char>(inBuf[i + 3])) << 24) |
            (static_cast<unsigned int>(static_cast<unsigned char>(inBuf[i + 2])) << 16) |
            static_cast<unsigned int>(static_cast<unsigned char>(inBuf[i])) |
            (static_cast<unsigned int>(static_cast<unsigned char>(inBuf[i + 1])) << 8);
        if (dir) {
            val = (val >> shift) | (val << (32 - shift));
        } else {
            val = (val << shift) | (val >> (32 - shift));
        }
        i += 4;

        unsigned int k3 = NextRandS(st);
        unsigned int k2 = NextRandS(st);
        unsigned int k1 = NextRandS(st);
        unsigned int k0 = NextRandS(st);
        val ^= (k3 << 24) | ((k2 & 0xff) << 16) | ((k1 & 0xff) << 8) | (k0 & 0xff);

        outBuf[i - 4] = static_cast<char>(val);
        outBuf[i - 3] = static_cast<char>(val >> 8);
        outBuf[i - 2] = static_cast<char>(val >> 16);
        outBuf[i - 1] = static_cast<char>(val >> 24);
    }

    int rem = static_cast<int>(inSize - i);
    unsigned int dir = NextRandS(st) & 1;
    g_005597d4 = st;
    switch (rem) {
    case 1: {
        unsigned int shift = NextRandS(st) & 7;
        unsigned char b = static_cast<unsigned char>(inBuf[i]);
        unsigned char rotated = dir
            ? static_cast<unsigned char>((b << (8 - shift)) | (b >> shift))
            : static_cast<unsigned char>((b >> (8 - shift)) | (b << shift));
        outBuf[i] = static_cast<char>(rotated ^ static_cast<unsigned char>(NextRandS(st)));
        break;
    }
    case 2: {
        unsigned int shift = NextRandS(st) & 15;
        unsigned int val =
            static_cast<unsigned int>(static_cast<unsigned char>(inBuf[i])) |
            (static_cast<unsigned int>(static_cast<unsigned char>(inBuf[i + 1])) << 8);
        unsigned int rotated = dir
            ? ((val << (16 - shift)) | (val >> shift))
            : ((val >> (16 - shift)) | (val << shift));
        unsigned int k1 = NextRandS(st);
        unsigned int k0 = NextRandS(st);
        unsigned int res = rotated ^ (((k1 & 0xff) << 8) | (k0 & 0xff));
        outBuf[i] = static_cast<char>(res);
        outBuf[i + 1] = static_cast<char>(res >> 8);
        break;
    }
    case 3: {
        unsigned int shift = NextRandS(st) % 24;
        unsigned int val =
            static_cast<unsigned int>(static_cast<unsigned char>(inBuf[i])) |
            (static_cast<unsigned int>(static_cast<unsigned char>(inBuf[i + 1])) << 8) |
            (static_cast<unsigned int>(static_cast<unsigned char>(inBuf[i + 2])) << 16);
        unsigned int rotated = dir
            ? ((val << (24 - shift)) | (val >> shift))
            : ((val >> (24 - shift)) | (val << shift));
        unsigned int k2 = NextRandS(st);
        unsigned int k1 = NextRandS(st);
        unsigned int k0 = NextRandS(st);
        unsigned int res = rotated ^ (((k2 & 0xff) << 16) | ((k1 & 0xff) << 8) | (k0 & 0xff));
        outBuf[i] = static_cast<char>(res);
        outBuf[i + 1] = static_cast<char>(res >> 8);
        outBuf[i + 2] = static_cast<char>(res >> 16);
        break;
    }
    case 0:
        break;
    default:
        std::printf("something went wrong %d !\n", rem);
        break;
    }
}
