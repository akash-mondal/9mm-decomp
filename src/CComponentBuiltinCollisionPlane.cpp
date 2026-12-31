#include "game/CComponentBuiltinCollisionPlane.h"
#include "game/CMemoryStream.h"

void CComponentBuiltinCollisionPlane::Load(CMemoryStream *stream)
{
    m_unk_4.X = stream->ReadFloat();
    m_unk_4.Y = stream->ReadFloat();
    m_unk_C = stream->ReadInt();
    m_unk_10 = stream->ReadInt();
}

DEFINED_IN_HEADER(CComponentBuiltinCollisionPlane::~CComponentBuiltinCollisionPlane() {})
