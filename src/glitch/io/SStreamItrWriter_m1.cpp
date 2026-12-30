#include "glitch/io/IWriteFile.h"
#include "glitch/io/SStreamItrWriter.h"

namespace glitch { namespace io {

void SStreamItrWriter::writeAndAdvance(glitch::io::IWriteFile *file, bool swapEndian)
{
    unsigned short count = reinterpret_cast<const unsigned short *>(&m_unk_14)[0];
    unsigned short elemSize = reinterpret_cast<const unsigned short *>(&m_unk_14)[1];

    if (swapEndian && elemSize >= 2) {
        switch (elemSize) {
        case 2:
            for (unsigned short i = 0; i < count; ++i) {
                unsigned short val = reinterpret_cast<unsigned short *>(m_unk_10)[i];
                *reinterpret_cast<unsigned short *>(&m_unk_0) = val;
                unsigned char *src = reinterpret_cast<unsigned char *>(&m_unk_0);
                unsigned short tmp = 0;
                unsigned char *dst = reinterpret_cast<unsigned char *>(&tmp);
                dst[0] = src[1];
                dst[1] = src[0];
                *reinterpret_cast<unsigned short *>(&m_unk_0) = tmp;
                file->write(&m_unk_0, 2);
            }
            break;
        case 4:
            for (unsigned short i = 0; i < count; ++i) {
                unsigned int val = reinterpret_cast<unsigned int *>(m_unk_10)[i];
                *reinterpret_cast<unsigned int *>(&m_unk_0) = val;
                unsigned char *src = reinterpret_cast<unsigned char *>(&m_unk_0);
                unsigned int tmp = 0;
                unsigned char *dst = reinterpret_cast<unsigned char *>(&tmp);
                dst[0] = src[3];
                dst[1] = src[2];
                dst[2] = src[1];
                dst[3] = src[0];
                *reinterpret_cast<unsigned int *>(&m_unk_0) = tmp;
                file->write(&m_unk_0, 4);
            }
            break;
        case 8:
            for (unsigned short i = 0; i < count; ++i) {
                unsigned long long val = reinterpret_cast<unsigned long long *>(m_unk_10)[i];
                *reinterpret_cast<unsigned long long *>(&m_unk_0) = val;
                unsigned char *src = reinterpret_cast<unsigned char *>(&m_unk_0);
                unsigned char tmp[8];
                for (int j = 0; j < 8; ++j) {
                    tmp[j] = src[7 - j];
                }
                *reinterpret_cast<unsigned long long *>(&m_unk_0) =
                    *reinterpret_cast<unsigned long long *>(tmp);
                file->write(&m_unk_0, 8);
            }
            break;
        default:
            break;
        }
    } else {
        file->write(reinterpret_cast<const void *>(m_unk_10),
                    static_cast<unsigned int>(count) * static_cast<unsigned int>(elemSize));
    }

    m_unk_10 += m_unk_18;
}

}}
