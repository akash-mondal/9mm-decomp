#include "vox/DecoderStbVorbis.h"
#include "vox/DecoderStbVorbisCursor.h"
#include "functions.h"
#include "globals.h"
#include "game/stb_vorbis.h"

namespace vox {

int DecoderStbVorbis::GetType()
{
    return 2;
}

stb_vorbis **DecoderStbVorbis::GetParam()
{
    return 0;
}

DecoderStbVorbis::~DecoderStbVorbis()
{
    if (m_param) {
        stb_vorbis_close(m_param);
    }
}

}
struct _VoxNewTag {};
inline void *operator new(size_t size, vox::VoxMemHint hint, _VoxNewTag)
{
    return VoxAlloc(size, hint);
}
namespace vox {
DecoderCursorInterface *DecoderStbVorbis::CreateNewCursor(StreamCursorInterface *stream)
{
    return new ((VoxMemHint)0, _VoxNewTag()) DecoderStbVorbisCursor(this, stream);
}

void DecoderStbVorbis::DestroyCursor(DecoderCursorInterface *cursor)
{
    if (cursor) {
        cursor->~DecoderCursorInterface();
        VoxFree(cursor);
    }
}

DecoderInterface *DecoderStbVorbisFactory(void *)
{
    DecoderStbVorbis *decoder = static_cast<DecoderStbVorbis *>(VoxAlloc(sizeof(DecoderStbVorbis), static_cast<VoxMemHint>(0)));
    new (decoder) DecoderStbVorbis;
    decoder->m_param = 0;
    return decoder;
}

} // namespace vox
