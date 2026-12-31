#pragma once
#include "std.h"
#include "fwd.h"

namespace gameswf {
// interface from gameswf, the order of the functions is confirmed by the calls (create 0x0, play 0xC, stop 0x14, stop_all 0x18, pause 0x38)
struct sound_handler {
    typedef void (*aux_streamer_ptr)(gameswf::as_object *netstream, unsigned char *stream, int len);

    virtual int create_sound(void *data, int data_bytes, int sample_count, int format, int sample_rate, bool stereo) = 0;
    virtual int load_sound(const char *url) = 0;
    virtual void append_sound(int sound_handle, void *data, int data_bytes) = 0;
    virtual void play_sound(int sound_handle, int loop_count) = 0;
    virtual void set_volume(int sound_handle, int volume) = 0;
    virtual void stop_sound(int sound_handle) = 0;
    virtual void stop_all_sounds() = 0;
    virtual void delete_sound(int sound_handle) = 0;
    virtual void attach_aux_streamer(aux_streamer_ptr, gameswf::as_object *) {}
    virtual void detach_aux_streamer(gameswf::as_object *) {}
    virtual void cvt(short **, int *, unsigned char *, int, int, int) {}
    virtual ~sound_handler() {}
    virtual bool is_open() { return false; }
    virtual void pause(int, bool) {}
    virtual int get_position(int) { return 0; }
};
}
