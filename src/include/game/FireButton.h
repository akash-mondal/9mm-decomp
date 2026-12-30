#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "game/FlashButton.h"
#include "game/FlashCharacter.h"
#include "game/FlashEventableObject.h"

// size 0xA4
struct FireButton : FlashButton {
    HEADER_INLINE virtual ~FireButton() HEADER_EMPTY_BODY // slot +0x04 0x1a65bc
    virtual void SetPos(int, int); // slot +0x18 0x1a64a0
    virtual void OnStateChange(FlashEventableObject::eState); // slot +0x28 0x1a63d8

    FireButton(const char *, int); // 0x1a64e4

    FlashCharacter m_flashCharacter; // +0x7C
};
SIZE_IS(FireButton, 0xA4);
AT(FireButton, m_flashCharacter, 0x7C);
