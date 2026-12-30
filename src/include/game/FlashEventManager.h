#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

// size 0x28
struct FlashEventManager {
    enum MenuBehavior { MENU_BEHAVIOR_0 = 0, MENU_BEHAVIOR_1 = 1 }; // values seen in the code, names unknown
    struct EventHolder;
    // size not seen
    struct EventHolder {
        char m_unk_0[0x44]; // copied with memcpy
    };
    virtual ~FlashEventManager(); // slot +0x00 0x523c0

    FlashEventManager(); // 0x5213c
    void SetHandler(MenuState *); // 0x5218a
    void SetMenuBehavior(FlashEventManager::MenuBehavior); // 0x521a8
    void ClearAllEvents(); // 0x521b6
    void Add(FlashEventableObject *); // 0x521ee
    void ProcessEventSync(const IEvent *, const EventManager *); // 0x5223a
    FlashEventableObject *GetObject(int); // 0x522d6
    void Remove(FlashEventableObject *); // 0x522fc
    void OnInterrupt(bool); // 0x52326
    void RemoveAllObjects(); // 0x5238e
    void ProcessEventAsync(const IEvent *, const EventManager *); // 0x5247c
    void Update(); // 0x52cae

    std::list<FlashEventableObject *> m_unk_4; // +0x4
    std::list<SEventInfo> m_unk_C; // +0xC
    std::vector<FlashEventManager::EventHolder> m_unk_14; // +0x14
    MenuState *m_menuState; // +0x20
    FlashEventManager::MenuBehavior m_menuBehavior; // +0x24
};
SIZE_IS(FlashEventManager, 0x28);
AT(FlashEventManager, m_unk_4, 0x4);
AT(FlashEventManager, m_unk_14, 0x14);
AT(FlashEventManager, m_menuBehavior, 0x24);
