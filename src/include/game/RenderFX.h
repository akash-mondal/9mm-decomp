#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "gameswf/array.h"
#include "gameswf/hash.h"
#include "gameswf/character.h"
#include "gameswf/player.h"
#include "gameswf/root.h"
#include "gameswf/smart_ptr.h"
#include "gameswf/tu_string.h"

// size about 0x100 (never allocated alone)
struct RenderFX {
    struct Controller;
    struct Cursor;
    struct DepthSearchData;
    struct DepthSearchEntry;
    struct Event;
    struct EventListener;
    struct InitializationParameters;
    struct SearchIndex {
        struct Entry;
        HEADER_INLINE ~SearchIndex(); // 0x43576c
        HEADER_INLINE void Clear() throw(); // 0x4356ce

        gameswf::hash<gameswf::tu_string, gameswf::array<RenderFX::SearchIndex::Entry>*, gameswf::string_hash_functor<gameswf::tu_string> > m_unk_0; // +0x0
    };
    // size about 0x28 (never allocated alone)
    struct Controller {
        Controller() : m_unk_0(0), m_unk_4(0), m_unk_8(0), m_unk_C(0), m_unk_24(true) { Reset(); }
        HEADER_INLINE ~Controller(); // 0x4353c8
        HEADER_INLINE void Reset(); // 0x434d98

        int m_unk_0; // +0x0
        int m_unk_4; // +0x4
        int m_unk_8; // +0x8
        int m_unk_C; // +0xC
        gameswf::smart_ptr<gameswf::character> m_unk_10; // +0x10
        gameswf::smart_ptr<gameswf::character> m_unk_14; // +0x14
        gameswf::smart_ptr<gameswf::character> m_unk_18; // +0x18
        gameswf::smart_ptr<gameswf::character> m_unk_1C; // +0x1C
        gameswf::smart_ptr<gameswf::character> m_unk_20; // +0x20
        bool m_unk_24; // +0x24
        char pad_25[3]; // +0x25
    };
    // size about 0x10 (never allocated alone)
    struct Cursor {

        float m_unk_0; // +0x0
        float m_unk_4; // +0x4
        float m_unk_8; // +0x8
        int m_unk_C; // +0xC
    };
    // size about 0x8 (never allocated alone)
    struct DepthSearchEntry {

        gameswf::character *m_unk_0; // +0x0
        const char *m_unk_4; // +0x4
    };
    // size about 0x20 (never allocated alone)
    struct DepthSearchData {
        HEADER_INLINE ~DepthSearchData(); // 0x4350d2
        HEADER_INLINE void Init(gameswf::character *, const char *); // 0x4350f4

        gameswf::array<int> m_unk_0; // +0x0
        gameswf::array<RenderFX::DepthSearchEntry> m_unk_10; // +0x10
    };
    // size about 0x28 (never allocated alone)
    struct Event {

        gameswf::character *m_character; // +0x0
        const char *m_name; // +0x4
        unsigned int m_unk_8; // +0x8
        int m_unk_C; // +0xC
        int m_unk_10; // +0x10
        int m_unk_14; // +0x14
        int m_unk_18; // +0x18
        int m_unk_1C; // +0x1C
        int m_unk_20; // +0x20
        bool m_unk_24; // +0x24
        bool m_unk_25; // +0x25
        char pad_26[2]; // +0x26
    };
    // size about 0x4 (never allocated alone)
    struct EventListener {
        virtual void OnEvent(RenderFX::Event &) = 0; // slot +0x00
        virtual void OnFSCommand(const char *, const char *) = 0; // slot +0x04
        HEADER_INLINE virtual bool CanHandleEvent(RenderFX::Event &); // slot +0x08 0x25f2a
    };
    // size about 0x24 (never allocated alone)
    struct InitializationParameters {
        InitializationParameters() : m_unk_0(0), m_unk_4(NULL), m_unk_8(0), m_unk_C(0), m_unk_10(0), m_unk_14(0), m_unk_18(0), m_unk_1C(true), m_unk_20(1.0f) {}

        int m_unk_0; // +0x0
        glitch::video::ITexture *(*m_unk_4)(const char *, int &, int &); // +0x4
        int m_unk_8; // +0x8
        int m_unk_C; // +0xC
        int m_unk_10; // +0x10
        int m_unk_14; // +0x14
        int m_unk_18; // +0x18
        bool m_unk_1C; // +0x1C
        float m_unk_20; // +0x20
    };
    virtual ~RenderFX(); // slot +0x00 0x431ce4
    virtual int Load(const char *, gameswf::player_context *); // slot +0x08 0x4320ca
    virtual void Unload(); // slot +0x0C 0x430a14
    virtual void Update(int, bool); // slot +0x10 0x433bbe
    virtual int UpdateCursor(RenderFX::Cursor &, int); // slot +0x14 0x432ca0

    RenderFX(); // 0x4306b6
    void SetInputBehavior(int); // 0x430524
    void GotoFrame(gameswf::character *, int, bool); // 0x430536
    gameswf::root *GetRoot() const; // 0x4305c2
    static void DestroyContext(gameswf::player_context *); // 0x4305ce
    void CollectCharacters(gameswf::character *, const char *, int); // 0x43083c
    gameswf::array<gameswf::character *> *FindCharacters(gameswf::character *, const char *, int); // 0x430952
    static gameswf::player_context *CreateContext(RenderFX::InitializationParameters &); // 0x430aa8
    static void Initialize(RenderFX::InitializationParameters &); // 0x430b66
    gameswf::character *GetFlashRoot() const; // 0x430c50
    static void ClearGlyphTextureCaches(gameswf::player_context *); // 0x430c96
    void SetOrientation(gameswf::orientation_mode); // 0x430ce6
    gameswf::character *DepthSearch(int); // 0x430cfe
    gameswf::character *Find(const char *, gameswf::character *); // 0x430e84
    gameswf::edit_text_character *Find(const char *); // 0x430ecc
    void GotoFrame(const char *, int, bool); // 0x430f56
    unsigned int GetTextWidth(const char *); // 0x430fae
    unsigned int GetTextHeight(const char *); // 0x430fec
    void SetVisible(const char *, bool); // 0x43102a
    void SetViewport(int, int, int, int); // 0x4311a8
    void Render(); // 0x4312ba
    void SetColorTransform(gameswf::character *, unsigned int, unsigned int); // 0x4313ea
    void SetAlpha(const char *, float); // 0x43163c
    void SetPosition(gameswf::character *, int, int); // 0x4316cc
    void SetPosition(const char *, int, int); // 0x43182a
    static void ForceTexturesToVRAM(bool, gameswf::player_context *); // 0x43186c
    bool GotoFrame(gameswf::character *, const char *, bool); // 0x4319d2
    void GotoFrame(const char *, const char *, bool); // 0x431a94
    bool PlayAnim(gameswf::character *, const char *, int); // 0x431ada
    void SetEnabled(gameswf::character *, bool); // 0x431b06
    void SetText(gameswf::character *, const char *, bool); // 0x431bac
    void SetText(const char *, const char *, bool); // 0x431c42
    void SetText(const char *, const char *, bool, float); // 0x431c88
    static void ClearFonts(gameswf::player_context *); // 0x431eb8
    void SetTextWithCorrection(const char *, const char *, bool, float, float); // 0x431fe8
    int InvokeASCallback(gameswf::character *, const char *, const gameswf::as_value *, int); // 0x432774
    void SendEvent(RenderFX::Event &); // 0x432892
    void SetFocus(gameswf::character *, int); // 0x4329fa
    void ResetFocus(int); // 0x432bfc

    static gameswf::player_context *s_default_context; // 0x51d6f8

    gameswf::array<gameswf::character *> m_unk_4; // +0x4
    RenderFX::SearchIndex m_searchIndex; // +0x14
    RenderFX::DepthSearchData m_depthSearchData; // +0x18
    gameswf::smart_ptr<gameswf::player> m_unk_38; // +0x38
    gameswf::smart_ptr<gameswf::root> m_root; // +0x3C
    gameswf::character *m_character; // +0x40
    gameswf::tu_string m_tu_string; // +0x44
    RenderFX::Controller m_controller[4]; // +0x58
    int m_inputBehavior; // +0xF8
    RenderFX::EventListener *m_unk_FC; // +0xFC
};
SIZE_IS(RenderFX, 0x100); // estimated
AT(RenderFX, m_unk_4, 0x4);
AT(RenderFX, m_character, 0x40);
AT(RenderFX, m_unk_FC, 0xFC);
SIZE_IS(RenderFX::Controller, 0x28); // estimated
AT(RenderFX::Controller, m_unk_0, 0x0);
AT(RenderFX::Controller, m_unk_14, 0x14);
AT(RenderFX::Controller, m_unk_24, 0x24);
SIZE_IS(RenderFX::Cursor, 0x10); // estimated
AT(RenderFX::Cursor, m_unk_0, 0x0);
AT(RenderFX::Cursor, m_unk_C, 0xC);
SIZE_IS(RenderFX::DepthSearchData, 0x20); // estimated
AT(RenderFX::DepthSearchData, m_unk_0, 0x0);
AT(RenderFX::DepthSearchData, m_unk_10, 0x10);
SIZE_IS(RenderFX::DepthSearchEntry, 0x8); // estimated
AT(RenderFX::DepthSearchEntry, m_unk_0, 0x0);
AT(RenderFX::DepthSearchEntry, m_unk_4, 0x4);
SIZE_IS(RenderFX::Event, 0x28); // estimated
AT(RenderFX::Event, m_character, 0x0);
AT(RenderFX::Event, m_unk_24, 0x24);
SIZE_IS(RenderFX::EventListener, 0x4); // estimated
SIZE_IS(RenderFX::InitializationParameters, 0x24); // estimated
AT(RenderFX::InitializationParameters, m_unk_0, 0x0);
AT(RenderFX::InitializationParameters, m_unk_10, 0x10);
AT(RenderFX::InitializationParameters, m_unk_20, 0x20);
SIZE_IS(RenderFX::SearchIndex, 0x4); // estimated
AT(RenderFX::SearchIndex, m_unk_0, 0x0);
