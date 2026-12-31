// Based on public-domain gameswf (tu-testbed): gameswf_sound.cpp
#include "gameswf/character_def.h"
#include "gameswf/movie_definition_sub.h"
#include "gameswf/player.h"
#include "gameswf/sound_handler.h"
#include "gameswf/sound_sample.h"
#include "gameswf/stream.h"
#include "gameswf/weak_ptr.h"
#include "functions.h"

void *operator new(unsigned long, swf::MemHint);
void *operator new[](unsigned long, swf::MemHint);

namespace gameswf {

static sound_handler *s_sound_handler = 0;

void set_sound_handler(sound_handler *s)
{
    s_sound_handler = s;
}
static int s_sample_rate_table[] = { 5512, 11025, 22050, 44100 };
static int s_index_update_table_2bits[2] = { -1, 2 };
static int s_index_update_table_3bits[4] = { -1, -1, 2, 4 };
static int s_index_update_table_4bits[8] = { -1, -1, -1, -1, 2, 4, 6, 8 };
static int s_index_update_table_5bits[16] = { -1, -1, -1, -1, -1, -1, -1, -1, 1, 2, 4, 6, 8, 10, 13, 16 };

static int *s_index_update_tables[4] = {
    s_index_update_table_2bits,
    s_index_update_table_3bits,
    s_index_update_table_4bits,
    s_index_update_table_5bits,
};

static const int STEPSIZE_CT = 89;
static int s_stepsize[STEPSIZE_CT] = {
    7, 8, 9, 10, 11, 12, 13, 14, 16, 17,
    19, 21, 23, 25, 28, 31, 34, 37, 41, 45,
    50, 55, 60, 66, 73, 80, 88, 97, 107, 118,
    130, 143, 157, 173, 190, 209, 230, 253, 279, 307,
    337, 371, 408, 449, 494, 544, 598, 658, 724, 796,
    876, 963, 1060, 1166, 1282, 1411, 1552, 1707, 1878, 2066,
    2272, 2499, 2749, 3024, 3327, 3660, 4026, 4428, 4871, 5358,
    5894, 6484, 7132, 7845, 8630, 9493, 10442, 11487, 12635, 13899,
    15289, 16818, 18500, 20350, 22385, 24623, 27086, 29794, 32767
};

static inline int iclamp(int i, int min_v, int max_v)
{
    if (i < min_v) return min_v;
    if (i > max_v) return max_v;
    return i;
}

static inline int imin(int a, int b)
{
    return (a < b) ? a : b;
}

#define DO_SAMPLE(n_bits, sample, stepsize_index, raw_code)                         \
    {                                                                               \
        static const int HI_BIT = (1 << (n_bits - 1));                              \
        int *index_update_table = s_index_update_tables[n_bits - 2];                \
        int code_mag = raw_code & (HI_BIT - 1);                                     \
        bool code_sign_bit = (raw_code & HI_BIT) ? 1 : 0;                           \
        int mag = (code_mag << 1) + 1;                                              \
        int stepsize = s_stepsize[stepsize_index];                                  \
        int delta = (stepsize * mag) >> (n_bits - 1);                               \
        if (code_sign_bit) delta = -delta;                                          \
        sample += delta;                                                            \
        sample = iclamp(sample, -32768, 32767);                                     \
        stepsize_index += index_update_table[code_mag];                             \
        stepsize_index = iclamp(stepsize_index, 0, STEPSIZE_CT - 1);                \
    }

#define DO_MONO_BLOCK(out_data, n_bits, sample_count, in, sample, stepsize_index)   \
    {                                                                               \
        sample_count--;                                                             \
        *(*out_data)++ = static_cast<short>(sample);                                \
        while (sample_count--) {                                                    \
            int raw_code = in->read_uint(n_bits);                                   \
            DO_SAMPLE(n_bits, sample, stepsize_index, raw_code);                    \
            *(*out_data)++ = static_cast<short>(sample);                            \
        }                                                                           \
    }

#define DO_STEREO_BLOCK(out_data, n_bits, sample_count, in, left_sample, left_stepsize_index, right_sample, right_stepsize_index) \
    {                                                                               \
        sample_count--;                                                             \
        *(*out_data)++ = static_cast<short>(left_sample);                           \
        *(*out_data)++ = static_cast<short>(right_sample);                          \
        while (sample_count--) {                                                    \
            int left_raw_code = in->read_uint(n_bits);                              \
            DO_SAMPLE(n_bits, left_sample, left_stepsize_index, left_raw_code);     \
            *(*out_data)++ = static_cast<short>(left_sample);                       \
            int right_raw_code = in->read_uint(n_bits);                             \
            DO_SAMPLE(n_bits, right_sample, right_stepsize_index, right_raw_code);  \
            *(*out_data)++ = static_cast<short>(right_sample);                      \
        }                                                                           \
    }

static void adpcm_expand(void *out_data_void, stream *in, int sample_count, bool stereo)
{
    short *out_data = static_cast<short *>(out_data_void);
    int n_bits = in->read_uint(2) + 2;

    while (sample_count) {
        int sample = in->read_sint(16);
        int stepsize_index = in->read_uint(6);
        int samples_this_block = imin(sample_count, 4096);
        sample_count -= samples_this_block;

        if (!stereo) {
#define DO_MONO(n) DO_MONO_BLOCK(&out_data, n, samples_this_block, in, sample, stepsize_index)
            switch (n_bits) {
            default: break;
            case 2: DO_MONO(2); break;
            case 3: DO_MONO(3); break;
            case 4: DO_MONO(4); break;
            case 5: DO_MONO(5); break;
            }
#undef DO_MONO
        } else {
            int right_sample = in->read_sint(16);
            int right_stepsize_index = in->read_uint(6);
#define DO_STEREO(n) DO_STEREO_BLOCK(&out_data, n, samples_this_block, in, sample, stepsize_index, right_sample, right_stepsize_index)
            switch (n_bits) {
            default: break;
            case 2: DO_STEREO(2); break;
            case 3: DO_STEREO(3); break;
            case 4: DO_STEREO(4); break;
            case 5: DO_STEREO(5); break;
            }
#undef DO_STEREO
        }
    }
}

void define_sound_loader(stream *in, int tag_type, movie_definition_sub *m)
{
    (void)tag_type;
    unsigned short character_id = in->read_u16();

    int format = in->read_uint(4);
    int sample_rate = in->read_uint(2);
    bool sample_16bit = in->read_uint(1) ? true : false;
    bool stereo = in->read_uint(1) ? true : false;
    int sample_count = in->read_u32();

    if (s_sound_handler) {
        int data_bytes = 0;
        unsigned char *data = 0;

        if (format == 1) {
            data_bytes = sample_count * (stereo ? 4 : 2);
            data = new (static_cast<swf::MemHint>(0)) unsigned char[data_bytes];
            adpcm_expand(data, in, sample_count, stereo);
            format = 7;
        } else {
            data_bytes = in->get_tag_end_position() - in->get_position();
            data = new (static_cast<swf::MemHint>(0)) unsigned char[data_bytes];
            for (int i = 0; i < data_bytes; i++) {
                data[i] = in->read_u8();
            }
            if (format == 3 && sample_16bit) {
                format = 7;
            }
        }

        typedef int (*CreateSoundFn)(sound_handler *, void *, int, int, int, int, bool);
        CreateSoundFn create_sound = reinterpret_cast<CreateSoundFn>((*reinterpret_cast<void *const *const *>(s_sound_handler))[0]);
        int rate = s_sample_rate_table[sample_rate];
        int handler_id = create_sound(s_sound_handler, data, data_bytes, sample_count, format, rate, stereo);

        weak_ptr<player> *wp = reinterpret_cast<weak_ptr<player> *>(&static_cast<movie_definition *>(m)->m_unk_18);
        player *p = wp->get_ptr();
        sound_sample *sam = new (static_cast<swf::MemHint>(0)) sound_sample(p, handler_id);
        m->add_sound_sample(character_id, sam);

        if (data) {
            free_internal(data, 0);
        }
    }
}

} // namespace gameswf
