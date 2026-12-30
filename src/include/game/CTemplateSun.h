#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/CComponentBase.h"
#include "game/CComponentLensFlare.h"

// size about 0x50 (never allocated alone)
struct CTemplateSun : CComponentBase, CComponentLensFlare {
    virtual ~CTemplateSun(); // slot +0x00 0x2054a

    CTemplateSun(); // 0x1ee9e
    void Load(CMemoryStream *); // 0x20c18
};
SIZE_IS(CTemplateSun, 0x50); // estimated
