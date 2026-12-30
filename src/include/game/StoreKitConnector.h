#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

// size not seen
struct StoreKitConnector {
    static bool BuyItem(int); // 0x1cb841
    static bool CanBuyItems(); // 0x1cb869
    static void Create(); // 0x1cb88a
    static void RetryRequestingProductData(); // 0x1cb8c8

    static StoreKitConnector *pInstance; // 0x55b634
};
