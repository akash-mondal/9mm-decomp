#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

// size about 0x90 (never allocated alone)
struct MPNotifier {
    struct KillNotification;
    struct Notification;
    // size 0x14
    struct KillNotification {

        int m_unk_0; // +0x0
        int m_unk_4; // +0x4
        int m_unk_8; // +0x8
        int m_unk_C; // +0xC
        bool m_unk_10; // +0x10
    };
    // size about 0x104 (never allocated alone)
    struct Notification {

        int m_unk_0; // +0x0
        int m_unk_4; // +0x4
        int m_unk_8; // +0x8
        int m_unk_C; // +0xC
        char pad_10[240]; // +0x10
        int m_unk_100; // +0x100
    };
    ~MPNotifier(); // 0x137526
    MPNotifier(); // 0x137632
    void Init(); // 0x1372d2
    void ShowNotification(const MPNotifier::Notification &); // 0x13730e
    void ShowXPNotification(const MPNotifier::Notification &); // 0x13734c
    void AddNotification(int, int); // 0x13738a
    void ShowKillerInfo(); // 0x13787a
    int AddXPNotification(int, int); // 0x137ad0
    void ShowKillNotification(const MPNotifier::KillNotification &); // 0x137f8c
    void AddKillNotification(int, int, int, bool); // 0x1384f2
    void Update(); // 0x138542

    char pad_0[8]; // +0x0
    const MPNotifier::Notification *m_notification; // +0x8
    char pad_C[4]; // +0xC
    int m_unk_10; // +0x10
    char pad_14[4]; // +0x14
    int m_unk_18; // +0x18
    char pad_1C[4]; // +0x1C
    int m_unk_20; // +0x20
    char pad_24[4]; // +0x24
    std::deque<MPNotifier::Notification> m_unk_28; // +0x28
    std::deque<MPNotifier::KillNotification> m_unk_50; // +0x50
    FlashCharacter *m_unk_78; // +0x78
    FlashCharacter *m_unk_7C; // +0x7C
    FlashCharacter *m_unk_80; // +0x80
    FlashCharacter *m_unk_84; // +0x84
    FlashCharacter *m_unk_88; // +0x88
    int m_unk_8C; // +0x8C
};
SIZE_IS(MPNotifier, 0x90); // estimated
AT(MPNotifier, m_notification, 0x8);
AT(MPNotifier, m_unk_78, 0x78);
AT(MPNotifier, m_unk_8C, 0x8C);
SIZE_IS(MPNotifier::KillNotification, 0x14);
AT(MPNotifier::KillNotification, m_unk_0, 0x0);
AT(MPNotifier::KillNotification, m_unk_8, 0x8);
AT(MPNotifier::KillNotification, m_unk_10, 0x10);
SIZE_IS(MPNotifier::Notification, 0x104); // estimated
AT(MPNotifier::Notification, m_unk_0, 0x0);
AT(MPNotifier::Notification, m_unk_8, 0x8);
AT(MPNotifier::Notification, m_unk_100, 0x100);
