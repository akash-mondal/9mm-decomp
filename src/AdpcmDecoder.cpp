#include "game/AdpcmDecoder.h"

static signed char *g_005142fc = reinterpret_cast<signed char *>(AdpcmDecoder::cAdpcmIndexTable);
static short *g_00514300 = reinterpret_cast<short *>(AdpcmDecoder::cAdpcmStepSizeTable);

struct AdpcmState {
    short m_unk_0;
    unsigned char m_unk_2;
};

void AdpcmDecoder::DecodeAdpcm(int data, AdpcmState *state, short *output, int stride, int sampleCount)
{
    int code = data & 0xf;
    int predictor = state->m_unk_0;
    unsigned char stepIndex = state->m_unk_2;
    unsigned char indexDelta;
    unsigned char nextIndex;

    for (int i = 0; i < sampleCount; i++) {
        int step = g_00514300[stepIndex];
        int delta = step >> 3;

        if (code & 4)
            delta += step;
        if (code & 2)
            delta += step >> 1;
        if (code & 1)
            delta += step >> 2;

        if (code & 8) {
            predictor -= delta;
            if (predictor < -0x8000)
                predictor = -0x8000;
        } else {
            predictor += delta;
            if (predictor > 0x7fff)
                predictor = 0x7fff;
        }

        indexDelta = g_005142fc[code];
        nextIndex = stepIndex + indexDelta;
        if ((signed char)nextIndex >= 0) {
            stepIndex = 0x58;
            if (nextIndex <= 0x58)
                stepIndex = nextIndex;
        } else {
            stepIndex = 0;
        }

        data >>= 4;
        code = data & 0xf;
        *output = predictor;
        output += stride;
    }

    state->m_unk_0 = predictor;
    state->m_unk_2 = stepIndex;
}
