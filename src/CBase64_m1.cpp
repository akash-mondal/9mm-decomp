#include "glitch/ps/PSConstants.h"
#include "game/CBase64.h"

extern "C" void *objc_msgSend(void *receiver, const void *selector, ...);
extern const char *base64EncodeTable;
extern const char g_0044a348[];
extern const char g_004629ed[];
extern const char g_004629d9[];

extern "C" void *objc_msgSend(void *receiver, const void *selector, ...);

bool CBase64::encode(NSData *data, NSMutableData *output)
{
    if (data == NULL || output == NULL)
        return false;

    const int length = static_cast<int>(
        reinterpret_cast<long>(objc_msgSend(data, g_0044a348)));
    const char *bytes = reinterpret_cast<const char *>(
        objc_msgSend(data, g_004629ed));

    const int fullLength = (length / 3) * 3;
    for (int offset = 0; offset < fullLength; offset += 3) {
        char encoded[4];
        encoded[0] = base64EncodeTable[bytes[offset] >> 2];
        encoded[1] = base64EncodeTable[((bytes[offset] & 3) << 4) +
                                        (bytes[offset + 1] >> 4)];
        encoded[2] = (base64EncodeTable + ((bytes[offset + 2] & 0xc0) >> 6))[(bytes[offset + 1] & 0xf) << 2];
        encoded[3] = base64EncodeTable[bytes[offset + 2] & 0x3f];
        objc_msgSend(output, g_004629d9, encoded, 4);
    }

    if (fullLength != length) {
        char encoded[4];
        *reinterpret_cast<unsigned int *>(encoded) = 0x3d3d3d3d;
        if (length - fullLength == 1) {
            encoded[0] = base64EncodeTable[bytes[fullLength] >> 2];
            encoded[1] = base64EncodeTable[(bytes[fullLength] & 3) << 4];
        } else {
            encoded[0] = base64EncodeTable[bytes[fullLength] >> 2];
            encoded[1] = base64EncodeTable[((bytes[fullLength] & 3) << 4) +
                                            (bytes[fullLength + 1] >> 4)];
            encoded[2] = base64EncodeTable[(bytes[fullLength + 1] & 0xf) * 4];
        }
        objc_msgSend(output, g_004629d9, encoded, 4);
    }

    return true;
}
