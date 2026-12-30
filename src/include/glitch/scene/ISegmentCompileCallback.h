#pragma once
#include "std.h"
#include "fwd.h"

namespace glitch { namespace scene {
// size about 0x4 (never allocated alone)
struct ISegmentCompileCallback {
    virtual ~ISegmentCompileCallback() {} // slot +0x00
    virtual void operator()(glitch::scene::CBatchMesh *, void *, const glitch::scene::SCompileInfo &) = 0; // slot +0x08
};
// size about 0x4 (never allocated alone), the name is a guess
struct IEndOfBatchCallback {
    virtual ~IEndOfBatchCallback() {} // slot +0x00
    virtual void operator()(const glitch::scene::CAppendMeshBuffer &, const boost::intrusive_ptr<glitch::video::CMaterial> &) = 0; // slot +0x08
};
}}
