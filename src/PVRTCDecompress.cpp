// The PVRTC decompression of the PowerVR tools.
// Taken over from the Gangstar Rio decompilation, altered: other types, assertions through assert().
//
// MIT License
//
// Copyright (c) 2026 the Gangstar Rio: City of Saints decompilation contributors
//
// Copyright (c) 2026 the Gangstar: Miami Vindication decompilation contributors
//
// Copyright (c) 2026 the Gangstar: West Coast Hustle decompilation contributors
//
// Permission is hereby granted, free of charge, to any person obtaining a copy
// of this software and associated documentation files (the "Software"), to deal
// in the Software without restriction, including without limitation the rights
// to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
// copies of the Software, and to permit persons to whom the Software is
// furnished to do so, subject to the following conditions:
//
// The above copyright notice and this permission notice shall be included in all
// copies or substantial portions of the Software.
//
// THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
// IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
// FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
// AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
// LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
// OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
// SOFTWARE.
//
// ---------------------------------------------------------------------------
// NOTICE ABOUT THE REVERSE ENGINEERED CONTENT
// ---------------------------------------------------------------------------
//
// The MIT license above covers the tooling, the documentation and the original
// contributions made to this repository.
//
// It does not cover the game itself.  Gangstar Rio: City of Saints was developed
// and published by Gameloft.  All trademarks, artwork, audio, level data and
// other game content remain the property of Gameloft and its licensors.
//
// This repository contains a reverse engineering analysis of the game's native
// library and a reconstruction of the game's behaviour in source form.  That
// material is published for the purpose of preserving a game that is no longer
// available for purchase, and for interoperability and research.
//
// No game data is distributed here.  The retail shared object that this project
// analyses is git ignored and must be obtained from your own copy of the game.
#define NDEBUG // the release build has no assertions
#include "functions.h"
#include <cassert>
#include <cstring>

enum {
    BlockHeight = 4,
    BlockWidth2Bpp = 8,
    BlockWidth4Bpp = 4,
    PunchThrough = 2
};

struct AMTC_BLOCK_STRUCT {
    unsigned int modulation;
    unsigned int colours; // bit 0 selects the modulation mode
};

struct BlockColours {
    int channels[2][4]; // colours A and B: red, green, blue with 5 bits and alpha with 4
};

// Reads the two colours of a block. Bit 15 marks an opaque colour.
static void unpackColours(const AMTC_BLOCK_STRUCT *block, int colours[2][4])
{
    unsigned int packed[2];
    packed[0] = block->colours & 0xfffe;
    packed[1] = block->colours >> 16;

    for (int i = 0; i < 2; i++) {
        if (packed[i] & 0x8000) {
            colours[i][0] = (packed[i] >> 10) & 0x1f;
            colours[i][1] = (packed[i] >> 5) & 0x1f;
            colours[i][2] = packed[i] & 0x1f;
            if (i == 0)
                colours[0][2] |= colours[0][2] >> 4;
            colours[i][3] = 0xf;
        } else {
            colours[i][0] = (packed[i] >> 7) & 0x1e;
            colours[i][1] = (packed[i] >> 3) & 0x1e;
            colours[i][0] |= colours[i][0] >> 4;
            colours[i][1] |= colours[i][1] >> 4;
            colours[i][2] = (packed[i] & 0xf) << 1;
            // Retail widens the blue of colour A in both cases, also for colour B.
            if (i == 0)
                colours[0][2] |= colours[0][2] >> 3;
            else
                colours[0][2] |= colours[0][2] >> 4;
            colours[i][3] = (packed[i] >> 11) & 0xe;
        }
    }
}

// Expands the modulation bits of one block into its part of the 2x2 block neighbourhood.
static void UnpackModulations(const AMTC_BLOCK_STRUCT *block, int twoBitMode, int values[8][16], int modes[8][16],
                             int startX, int startY)
{
    int mode = block->colours & 1;
    unsigned int ModulationBits = block->modulation;

    if (twoBitMode && mode) {
        // Only every second pixel is stored; the others are interpolated later.
        for (int y = 0; y < BlockHeight; y++) {
            for (int x = 0; x < BlockWidth2Bpp; x++) {
                modes[y + startY][x + startX] = mode;
                if (((x ^ y) & 1) == 0) {
                    values[y + startY][x + startX] = ModulationBits & 3;
                    ModulationBits >>= 2;
                }
            }
        }
    } else if (twoBitMode) {
        for (int y = 0; y < BlockHeight; y++) {
            for (int x = 0; x < BlockWidth2Bpp; x++) {
                modes[y + startY][x + startX] = mode;
                if (ModulationBits & 1)
                    values[y + startY][x + startX] = 3;
                else
                    values[y + startY][x + startX] = 0;
                ModulationBits >>= 1;
            }
        }
    } else {
        for (int y = 0; y < BlockHeight; y++) {
            for (int x = 0; x < BlockWidth4Bpp; x++) {
                modes[y + startY][x + startX] = mode;
                values[y + startY][x + startX] = ModulationBits & 3;
                ModulationBits >>= 2;
            }
        }
    }

    assert(ModulationBits == 0);
}

// Position of a pixel relative to the centre of the top left block, plus half a block.
static inline int blockColumn(int x, int twoBitMode)
{
    if (twoBitMode)
        return (x & 7) | ((~x & 4) << 1);
    return (x & 3) | ((~x & 2) << 1);
}

static inline int blockRow(int y)
{
    return (y & 3) | ((~y & 2) << 1);
}

// Bilinear blend of one colour of four neighbouring blocks, widened to 8 bits per channel.
static void InterpolateColours(const int *P, const int *Q, const int *R, const int *S, int twoBitMode,
                               int x, int y, int *Result)
{
    int topLeft[4], topRight[4], bottomLeft[4], bottomRight[4];
    int k;

    for (k = 0; k < 4; k++) {
        topLeft[k] = P[k];
        topRight[k] = Q[k];
        bottomLeft[k] = R[k];
        bottomRight[k] = S[k];
    }

    int v = blockRow(y);
    int u = blockColumn(x, twoBitMode);
    int width;
    v -= BlockHeight / 2;
    if (twoBitMode) {
        u -= BlockWidth2Bpp / 2;
        width = 8;
    } else {
        u -= BlockWidth4Bpp / 2;
        width = 4;
    }

    for (k = 0; k < 4; k++) {
        int top = topLeft[k] * width + u * (topRight[k] - topLeft[k]);
        int bottom = bottomLeft[k] * width + u * (bottomRight[k] - bottomLeft[k]);
        top = top * 4 + v * (bottom - top);
        Result[k] = top;
    }

    if (twoBitMode) {
        for (k = 0; k < 3; k++)
            Result[k] >>= 2;
        Result[3] >>= 1;
    } else {
        for (k = 0; k < 3; k++)
            Result[k] >>= 1;
    }

    for (k = 0; k < 4; k++)
        assert(Result[k] < 256);

    for (k = 0; k < 3; k++)
        Result[k] += Result[k] >> 5;
    Result[3] += Result[3] >> 4;

    for (k = 0; k < 4; k++)
        assert(Result[k] < 256);
}

// Finds the blend weight of a pixel, 0 to 8, and whether the pixel is fully transparent.
static void GetModulationValue(int x, int y, int twoBitMode, const int values[8][16], const int modes[8][16],
                               int *weight, int *transparent)
{
    static const int linearWeights[4] = {0, 3, 5, 8};
    static const int punchThroughWeights[4] = {0, 4, 4, 8};
    int result;

    y = blockRow(y);
    x = blockColumn(x, twoBitMode);
    *transparent = 0;

    if (modes[y][x] == 0) {
        result = linearWeights[values[y][x]];
    } else if (twoBitMode) {
        if (((x ^ y) & 1) == 0)
            result = linearWeights[values[y][x]];
        else if (modes[y][x] == 1)
            result = (linearWeights[values[y - 1][x]] + linearWeights[values[y + 1][x]] +
                      linearWeights[values[y][x - 1]] + linearWeights[values[y][x + 1]] + 2) / 4;
        else if (modes[y][x] == 2)
            result = (linearWeights[values[y][x - 1]] + linearWeights[values[y][x + 1]] + 1) / 2;
        else
            result = (linearWeights[values[y - 1][x]] + linearWeights[values[y + 1][x]] + 1) / 2;
    } else {
        result = punchThroughWeights[values[y][x]];
        *transparent = values[y][x] == PunchThrough;
    }
    *weight = result;
}

// Index of a block in the twiddled order: the bits of both coordinates alternate.
static unsigned int TwiddleUV(unsigned int YSize, unsigned int XSize, unsigned int YPos, unsigned int XPos)
{
    assert(YPos < YSize);
    assert(XPos < XSize);
    assert((YSize & (YSize - 1)) == 0);
    assert((XSize & (XSize - 1)) == 0);

    unsigned int smallerSize, remaining;
    if (YSize < XSize) {
        smallerSize = YSize;
        remaining = XPos;
    } else {
        smallerSize = XSize;
        remaining = YPos;
    }

    unsigned int twiddled = 0;
    unsigned int sourceBit = 1;
    unsigned int targetBit = 1;
    int shift = 0;
    while (sourceBit < smallerSize) {
        if (YPos & sourceBit)
            twiddled |= targetBit;
        if (XPos & sourceBit)
            twiddled |= targetBit << 1;
        sourceBit <<= 1;
        targetBit <<= 2;
        shift++;
    }

    remaining >>= shift;
    return twiddled | (remaining << (2 * shift));
}

// Coordinates wrap around because textures are assumed to tile; sizes are powers of two.
#define WRAP(position, size) (tile ? (position) & ((size) - 1) : (position) < 0 ? 0 : (position) > (size) - 1 ? (size) - 1 : (position))

static void decompress(const AMTC_BLOCK_STRUCT *blocks, int twoBitMode, int width, int height, int tile, unsigned char *pixels)
{
    int values[8][16];
    int modes[8][16];
    int weight, transparent;
    const AMTC_BLOCK_STRUCT *current[2][2];
    const AMTC_BLOCK_STRUCT *previous[2][2] = {{0, 0}, {0, 0}};
    BlockColours colours[2][2];
    int colourA[4], colourB[4], result[4];
    int blockWidth;

    if (twoBitMode)
        blockWidth = BlockWidth2Bpp;
    else
        blockWidth = BlockWidth4Bpp;

    int columns = 2 > width / blockWidth ? 2 : width / blockWidth;
    int rows = 2 > height / BlockHeight ? 2 : height / BlockHeight;

    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            unsigned int column = WRAP(x - blockWidth / 2, width) / blockWidth;
            unsigned int row = WRAP(y - BlockHeight / 2, height) / BlockHeight;
            unsigned int nextColumn = WRAP(column + 1, columns);
            unsigned int nextRow = WRAP(row + 1, rows);

            current[0][0] = blocks + TwiddleUV(rows, columns, row, column);
            current[0][1] = blocks + TwiddleUV(rows, columns, row, nextColumn);
            current[1][0] = blocks + TwiddleUV(rows, columns, nextRow, column);
            current[1][1] = blocks + TwiddleUV(rows, columns, nextRow, nextColumn);

            // Neighbouring pixels mostly share their blocks, so unpack only new ones.
            if (memcmp(previous, current, sizeof(current)) != 0) {
                int startY = 0;
                for (int i = 0; i < 2; i++) {
                    int startX = 0;
                    for (int j = 0; j < 2; j++) {
                        unpackColours(current[i][j], colours[i][j].channels);
                        UnpackModulations(current[i][j], twoBitMode, values, modes, startX, startY);
                        startX += blockWidth;
                    }
                    startY += BlockHeight;
                }
                memcpy(previous, current, sizeof(current));
            }

            InterpolateColours(colours[0][0].channels[0], colours[0][1].channels[0],
                               colours[1][0].channels[0], colours[1][1].channels[0], twoBitMode, x, y, colourA);
            InterpolateColours(colours[0][0].channels[1], colours[0][1].channels[1],
                               colours[1][0].channels[1], colours[1][1].channels[1], twoBitMode, x, y, colourB);
            GetModulationValue(x, y, twoBitMode, values, modes, &weight, &transparent);

            for (int i = 0; i < 4; i++) {
                result[i] = colourA[i] * 8 + weight * (colourB[i] - colourA[i]);
                result[i] >>= 3;
            }
            if (transparent)
                result[3] = 0;

            unsigned int offset = (x + y * width) << 2;
            pixels[offset] = result[0];
            pixels[offset + 1] = result[1];
            pixels[offset + 2] = result[2];
            pixels[offset + 3] = result[3];
        }
    }
}

void PVRTCDecompress(const void *compressed, int twoBitMode, int width, int height, unsigned char *pixels)
{
    decompress(static_cast<const AMTC_BLOCK_STRUCT *>(compressed), twoBitMode, width, height, 1, pixels);
}
