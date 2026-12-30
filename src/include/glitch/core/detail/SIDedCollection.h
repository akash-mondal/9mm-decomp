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
    // size not seen, from glitch::core::detail::SIDedCollection<glitch::video::SShaderParameterDef, unsigned short, false, glitch::video::detail::globalmaterialparametermanager
    struct SIdValue : T3 {
        explicit SIdValue(T1 id) : m_id(id) {}

        T1 m_id; // sits in the tail padding of the properties
    };
    // size about 0x8 (never allocated alone), from glitch::core::detail::SIDedCollection<glitch::video::SShaderParameterDef, unsigned short, false, glitch::video::detail::globalmaterialparametermanager
    struct SName {
        explicit SName(const char *name) : m_string(name), m_owned(false) {}
        SName(const SName &other) : m_string(other.m_string), m_owned(other.m_owned) {}
        ~SName()
        {
            if (m_owned)
                delete[] m_string;
        }
        bool operator<(const SName& o) const { return strcmp(m_string, o.m_string) < 0; }

        const char *m_string; // +0x0
        mutable bool m_owned; // +0x4
    };
    SIDedCollection() : m_firstFree(0), m_count(0) {}
    ~SIDedCollection();
    T1 getId(const char *) const; // 0x388396
    bool remove(T1, bool); // 0x3890aa
    T1 removeAll(bool); // 0x3891a6
    T1 insert(const char *, const T0 &, bool); // 0x3892a4

    const T0 &get(T1 id) const { return id < m_entries.size() ? m_entries[id].m_value : Invalid; } // inlined everywhere

    typedef std::map<SName, SIdValue, std::less<SName>, glitch::core::SAllocator<std::pair<const SName, SIdValue> > > Names;

    struct SEntry {
        SEntry() : m_value(), m_name() {}
        SEntry(const T0 &value, const typename Names::iterator &name) : m_value(value), m_name(name) {}
        void reset(); // 0x37b94a

        T0 m_value;
        typename Names::iterator m_name;
    };

    static T0 Invalid; // 0x599070

    std::map<typename glitch::core::detail::SIDedCollection<T0, T1, T2, T3, T4>::SName, typename glitch::core::detail::SIDedCollection<T0, T1, T2, T3, T4>::SIdValue, std::less<typename glitch::core::detail::SIDedCollection<T0, T1, T2, T3, T4>::SName>, glitch::core::SAllocator<std::pair<const typename glitch::core::detail::SIDedCollection<T0, T1, T2, T3, T4>::SName, typename glitch::core::detail::SIDedCollection<T0, T1, T2, T3, T4>::SIdValue> > > m_names; // +0x0
    std::vector<typename glitch::core::detail::SIDedCollection<T0, T1, T2, T3, T4>::SEntry, glitch::core::SAllocator<typename glitch::core::detail::SIDedCollection<T0, T1, T2, T3, T4>::SEntry> > m_entries; // +0x18
    T1 m_firstFree; // +0x24
    T1 m_count; // +0x26
};

#ifdef SIDED_COLLECTION_BODIES // the program has it only in the files that instantiate the class
template<typename T0, typename T1, bool T2, typename T3, typename T4> T0 SIDedCollection<T0, T1, T2, T3, T4>::Invalid;

// Dungeon Hunter 2 reconstruction: github.com/AdamCelermajer/DH_sc
template<typename T0, typename T1, bool T2, typename T3, typename T4> SIDedCollection<T0, T1, T2, T3, T4>::~SIDedCollection()
{
}

template<typename T0, typename T1, bool T2, typename T3, typename T4> void SIDedCollection<T0, T1, T2, T3, T4>::SEntry::reset()
{
    m_value = T0();
    m_name = typename Names::iterator();
}

template<typename T0, typename T1, bool T2, typename T3, typename T4> T1 SIDedCollection<T0, T1, T2, T3, T4>::getId(const char *name) const
{
    typename Names::const_iterator it = m_names.find(SName(name));
    return it == m_names.end() ? T1(-1) : it->second.m_id;
}

template<typename T0, typename T1, bool T2, typename T3, typename T4> T1 SIDedCollection<T0, T1, T2, T3, T4>::insert(const char *name, const T0 &value, bool takeName)
{
    const T1 id = m_firstFree;
    ++m_count;
    typename Names::iterator it = m_names.insert(typename Names::value_type(SName(name), SIdValue(id))).first;
    if (takeName)
        it->first.m_owned = true;
    if (id >= m_entries.size()) {
        m_entries.push_back(SEntry(value, it));
    } else {
        SEntry &entry = m_entries[id];
        entry.m_value = value;
        entry.m_name = it;
    }
    const unsigned int size = m_entries.size();
    do {
        ++m_firstFree;
    } while (m_firstFree < size && T4::isSet(m_entries[m_firstFree].m_value));
    return id;
}

template<typename T0, typename T1, bool T2, typename T3, typename T4> bool SIDedCollection<T0, T1, T2, T3, T4>::remove(T1 id, bool force)
{
    if (id < m_entries.size() && T4::isSet(m_entries[id].m_value)) {
        SEntry &entry = m_entries[id];
        if (T4::isUnused(entry.m_value) || force) {
            entry.m_name->second.onRemove(*this);
            m_names.erase(entry.m_name);
            entry.reset();
            --m_count;
            if (id < m_firstFree)
                m_firstFree = id;
            typedef typename std::vector<SEntry, glitch::core::SAllocator<SEntry> >::reverse_iterator Iterator;
            for (Iterator it = m_entries.rbegin(), end = m_entries.rend(); it != end; ++it) {
                if (T4::isSet(it->m_value)) {
                    m_entries.resize(m_entries.size() - (it - m_entries.rbegin()), SEntry());
                    break;
                }
            }
            return true;
        }
    }
    return false;
}

template<typename T0, typename T1, bool T2, typename T3, typename T4> T1 SIDedCollection<T0, T1, T2, T3, T4>::removeAll(bool force)
{
    T1 removed = 0;
    for (typename Names::iterator it = m_names.begin(), end = m_names.end(); it != end;) {
        typename Names::iterator next = it;
        ++next;
        if (remove(it->second.m_id, force))
            ++removed;
        it = next;
    }
    return removed;
}
#endif
}}}
