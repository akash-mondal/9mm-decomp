#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

// size about 0x40 (never allocated alone)
struct EventManager {
    struct EventAssociation;
    struct EventHolder;
    // size 0x8
    struct EventAssociation {

        unsigned int m_unk_0; // +0x0, event id
        IEventRecv *m_unk_4; // +0x4
    };
    // size 0x40
    struct EventHolder {

        char pad_0[64]; // +0x0
    };
    virtual ~EventManager(); // slot +0x00 0xe71a2
    HEADER_INLINE virtual void OnReceiverAttached(unsigned int, bool); // slot +0x08 0xe7720
    HEADER_INLINE virtual void OnReceiverDetached(unsigned int, bool); // slot +0x0C 0xe7726

    HEADER_INLINE EventManager(); // 0xe76b4
    void ClearEventsFromQueue(); // 0xe6e0e
    void attach(unsigned int, IEventRecv *); // 0xe6e1c
    void detach(unsigned int, IEventRecv *); // 0xe6e46
    void raiseSync(const IEvent &); // 0xe6eac
    void sendEvent(const IEvent &); // 0xe6f48
    void raiseAsync(const IEvent &); // 0xe6ff6
    void internal_detach(unsigned int, IEventRecv *); // 0xe7000
    void internal_attach(unsigned int, IEventRecv *); // 0xe745c
    void UpdateEvents(int); // 0xe7604

    std::map<unsigned int, std::set<IEventRecv *> > m_unk_4; // +0x4
    std::vector<EventManager::EventHolder> m_unk_1C; // +0x1C
    std::vector<EventManager::EventAssociation> m_unk_28; // +0x28
    std::vector<EventManager::EventAssociation> m_unk_34; // +0x34
};
SIZE_IS(EventManager, 0x40); // estimated
AT(EventManager, m_unk_4, 0x4);
AT(EventManager, m_unk_34, 0x34);
SIZE_IS(EventManager::EventAssociation, 0x8);
AT(EventManager::EventAssociation, m_unk_0, 0x0);
AT(EventManager::EventAssociation, m_unk_4, 0x4);
SIZE_IS(EventManager::EventHolder, 0x40);
