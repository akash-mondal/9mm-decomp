#pragma once
#include "std.h"
#include "fwd.h"
#include "glitch/core/SAllocator.h"
#include "vox/SAllocator.h"
#include "glitch/IReferenceCounted.h"

namespace glitch { namespace io {
// size about 0x8 (never allocated alone)
struct IFileSystem : glitch::IReferenceCounted {
    IFileSystem() : glitch::IReferenceCounted(0) {} // nobody owns it at the start
    HEADER_IMPLICIT(virtual ~IFileSystem();) // slot +0x00 0x32a1a6
    virtual glitch::io::IReadFile *createAndOpenFile(const char *) = 0; // slot +0x0C
    virtual glitch::io::IReadFile *createMemoryReadFile(void *, int, const char *, bool = false) = 0; // slot +0x10
    virtual glitch::io::IWriteFile *createAndWriteFile(const char *, bool = false) = 0; // slot +0x14
    virtual bool addZipFileArchive(const char *, bool, bool, unsigned int) = 0; // slot +0x18
    virtual bool addFolderFileArchive(const char *, bool = true, bool = true) = 0; // slot +0x1C
    virtual bool addPakFileArchive(const char *, bool = true, bool = true) = 0; // slot +0x20
    virtual bool addObfuscationFileMap(const char *, unsigned char, const glitch::core::stringc &) = 0; // slot +0x24
    virtual bool removeFileArchive(const char *) = 0; // slot +0x28
    virtual const char *getWorkingDirectory() = 0; // slot +0x2C
    virtual bool changeWorkingDirectoryTo(const char *) = 0; // slot +0x30
    virtual glitch::core::stringc getAbsolutePath(const glitch::core::stringc &) const = 0; // slot +0x34
    virtual glitch::core::stringc getFileDir(const glitch::core::stringc &) const = 0; // slot +0x38
    virtual glitch::core::stringc getFileBasename(const glitch::core::stringc &, bool = true) const = 0; // slot +0x3C
    virtual glitch::io::CFileList *createFileList() const = 0; // slot +0x40
    virtual bool existFile(const char *) const = 0; // slot +0x44
    virtual bool existFile(const glitch::core::stringc &) const = 0; // slot +0x48
    virtual glitch::io::IIrrXMLReader<wchar_t, glitch::IReferenceCounted> *createXMLReader(const char *) = 0; // slot +0x4C
    virtual glitch::io::IIrrXMLReader<wchar_t, glitch::IReferenceCounted> *createXMLReader(glitch::io::IReadFile *) = 0; // slot +0x50
    virtual glitch::io::IIrrXMLReader<char, glitch::IReferenceCounted> *createXMLReaderUTF8(const char *) = 0; // slot +0x54
    virtual glitch::io::IIrrXMLReader<char, glitch::IReferenceCounted> *createXMLReaderUTF8(glitch::io::IReadFile *) = 0; // slot +0x58
    virtual glitch::io::CXMLWriter *createXMLWriter(const char *) = 0; // slot +0x5C
    virtual glitch::io::CXMLWriter *createXMLWriter(glitch::io::IWriteFile *) = 0; // slot +0x60
    virtual glitch::io::CAttributes *createEmptyAttributes(glitch::video::IVideoDriver * = 0) = 0; // slot +0x64
    virtual void clear() = 0; // slot +0x68
    virtual int releaseUnusedPoolHandles() = 0; // slot +0x6C
    virtual int releaseUnusedPoolHandles(const char *) = 0; // slot +0x70
};
}}
SIZE_IS(glitch::io::IFileSystem, 0x8); // estimated
