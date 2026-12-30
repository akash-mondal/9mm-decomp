#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"

namespace glitch { namespace core { namespace detail {
// size not seen, from glitch::core::detail::SIDedCollection<boost::intrusive_ptr<glitch::video::ITexture>, unsigned short, false, glitch::video::detail::texturemanager::STe
template<typename T0, typename T1, bool T2, typename T3, typename T4> struct SIDedCollection {
    struct SEntry;
    struct SIdValue;
    struct SName;
    // size not seen, from glitch::core::detail::SIDedCollection<glitch::video::SShaderParameterDef, unsigned short, false, glitch::video::detail::globalmaterialparametermanager
    struct SEntry {
        T0 m_value;
        std::_Rb_tree_node_base* m_name; // iterator into m_names
        void reset(); // 0x37b94a
    };
    // size not seen, from glitch::core::detail::SIDedCollection<glitch::video::SShaderParameterDef, unsigned short, false, glitch::video::detail::globalmaterialparametermanager
    struct SIdValue : T3 {
        T1 m_id; // sits in the tail padding of the properties
    };
    // size about 0x8 (never allocated alone), from glitch::core::detail::SIDedCollection<glitch::video::SShaderParameterDef, unsigned short, false, glitch::video::detail::globalmaterialparametermanager
    struct SName {
        bool operator<(const SName& o) const { return strcmp(m_string, o.m_string) < 0; }

        const char *m_string; // +0x0
        bool m_owned; // +0x4
        char pad_5[3]; // +0x5
    };
    ~SIDedCollection();
    unsigned short getId(const char *) const; // 0x388396
    bool remove(T1, bool); // 0x3890aa
    int removeAll(bool); // 0x3891a6
    T1 insert(const char *, const T0 &, bool); // 0x3892a4

    const T0 &get(T1 id) const { return id < m_entries.size() ? m_entries[id].m_value : Invalid; } // inlined everywhere

    typedef std::map<SName, SIdValue, std::less<SName>, glitch::core::SAllocator<std::pair<const SName, SIdValue> > > Names;

    static T0 Invalid; // 0x599070

    std::map<typename glitch::core::detail::SIDedCollection<T0, T1, T2, T3, T4>::SName, typename glitch::core::detail::SIDedCollection<T0, T1, T2, T3, T4>::SIdValue, std::less<typename glitch::core::detail::SIDedCollection<T0, T1, T2, T3, T4>::SName>, glitch::core::SAllocator<std::pair<const typename glitch::core::detail::SIDedCollection<T0, T1, T2, T3, T4>::SName, typename glitch::core::detail::SIDedCollection<T0, T1, T2, T3, T4>::SIdValue> > > m_names; // +0x0
    std::vector<typename glitch::core::detail::SIDedCollection<T0, T1, T2, T3, T4>::SEntry, glitch::core::SAllocator<typename glitch::core::detail::SIDedCollection<T0, T1, T2, T3, T4>::SEntry> > m_entries; // +0x18
    T1 m_firstFree; // +0x24
    unsigned char m_count[2]; // +0x26
};

#ifdef SIDED_COLLECTION_BODIES // the program has it only in the files that instantiate the class
template<typename T0, typename T1, bool T2, typename T3, typename T4> T0 SIDedCollection<T0, T1, T2, T3, T4>::Invalid;
#endif
}}}
