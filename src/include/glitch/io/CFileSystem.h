#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/io/IFileSystem.h"

namespace glitch { namespace io {
// size 0x2C
struct CFileSystem : glitch::io::IFileSystem {
    virtual ~CFileSystem(); // slot +0x00 0x328f06
    virtual glitch::io::IReadFile *createAndOpenFile(const char *); // slot +0x0C 0x3298ec
    virtual glitch::io::IReadFile *createMemoryReadFile(void *, int, const char *, bool = false); // slot +0x10 0x328c62
    virtual glitch::io::IWriteFile *createAndWriteFile(const char *, bool = false); // slot +0x14 0x32981c
    virtual bool addZipFileArchive(const char *, bool, bool, unsigned int); // slot +0x18 0x328b0c
    virtual bool addFolderFileArchive(const char *, bool = true, bool = true); // slot +0x1C 0x328bb6
    virtual bool addPakFileArchive(const char *, bool = true, bool = true); // slot +0x20 0x328a6c
    virtual bool addObfuscationFileMap(const char *, unsigned char, const glitch::core::stringc &); // slot +0x24 0x3295ae
    virtual bool removeFileArchive(const char *); // slot +0x28 0x328d8e
    virtual const char *getWorkingDirectory(); // slot +0x2C 0x328a4a
    virtual bool changeWorkingDirectoryTo(const char *); // slot +0x30 0x328a10
    virtual glitch::core::stringc getAbsolutePath(const glitch::core::stringc &) const; // slot +0x34 0x329038
    virtual glitch::core::stringc getFileDir(const glitch::core::stringc &) const; // slot +0x38 0x328fa2
    virtual glitch::core::stringc getFileBasename(const glitch::core::stringc &, bool = true) const; // slot +0x3C 0x329120
    virtual glitch::io::CFileList *createFileList() const; // slot +0x40 0x3289ea
    virtual bool existFile(const char *) const; // slot +0x44 0x3294f8
    virtual bool existFile(const glitch::core::stringc &) const; // slot +0x48 0x328d3a
    virtual glitch::io::IIrrXMLReader<wchar_t, glitch::IReferenceCounted> *createXMLReader(const char *); // slot +0x4C 0x32881a
    virtual glitch::io::IIrrXMLReader<wchar_t, glitch::IReferenceCounted> *createXMLReader(glitch::io::IReadFile *); // slot +0x50 0x3289d2
    virtual glitch::io::IIrrXMLReader<char, glitch::IReferenceCounted> *createXMLReaderUTF8(const char *); // slot +0x54 0x328990
    virtual glitch::io::IIrrXMLReader<char, glitch::IReferenceCounted> *createXMLReaderUTF8(glitch::io::IReadFile *); // slot +0x58 0x328978
    virtual glitch::io::CXMLWriter *createXMLWriter(const char *); // slot +0x5C 0x328866
    virtual glitch::io::CXMLWriter *createXMLWriter(glitch::io::IWriteFile *); // slot +0x60 0x32894c
    virtual glitch::io::CAttributes *createEmptyAttributes(glitch::video::IVideoDriver *); // slot +0x64 0x328920
    virtual void clear(); // slot +0x68 0x3288ae
    virtual int releaseUnusedPoolHandles(); // slot +0x6C 0x328d5a
    virtual int releaseUnusedPoolHandles(const char *); // slot +0x70 0x328ea2

    CFileSystem(); // 0x328cbc
    glitch::io::IReadFile *createAndOpenFileFromArchives(const char *); // 0x328798
    static boost::intrusive_ptr<glitch::io::CFile> open(const char *, const char *); // 0x32927a

    typedef std::map<glitch::core::stringc, glitch::core::stringc, std::less<glitch::core::stringc>, glitch::core::SAllocator<std::pair<const glitch::core::stringc, glitch::core::stringc> > > NameMap;
    static NameMap ObfuscationMap; // 0x598ba0
    static char WorkingDirectory[1024]; // 0x5987a0

    std::vector<glitch::io::CZipReader *, glitch::core::SAllocator<glitch::io::CZipReader *> > m_unk_8; // +0x8
    std::vector<glitch::io::CPakReader *, glitch::core::SAllocator<glitch::io::CPakReader *> > m_unk_14; // +0x14
    std::vector<glitch::io::CUnZipReader *, glitch::core::SAllocator<glitch::io::CUnZipReader *> > m_unk_20; // +0x20
};
}}
SIZE_IS(glitch::io::CFileSystem, 0x2C);
AT(glitch::io::CFileSystem, m_unk_8, 0x8);
AT(glitch::io::CFileSystem, m_unk_20, 0x20);
