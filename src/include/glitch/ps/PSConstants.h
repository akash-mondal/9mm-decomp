#pragma once
#include "glitch/core/vector3d.h"
#include "glitch/ps/PSManager.h"

// Every file of the original that includes the engine sets this constant in its own start-up routine (507 copies).
namespace glitch { namespace ps {
static const glitch::core::vector3df vHalf(0.5f, 0.5f, 0.5f);
}}
