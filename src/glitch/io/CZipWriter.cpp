// Dungeon Hunter 2 reconstruction: github.com/AdamCelermajer/DH_sc
#include "glitch/io/CZipWriter.h"
#include "glitch/io/IWriteFile.h"
#include "glitch/io/SZIPCDFileHeader.h"
#include <boost/crc.hpp>
#include <cstring>

namespace glitch { namespace io {

#pragma pack(push, 1)
struct SZIPFileHeaderLocal {
    unsigned int Sig;
    unsigned short VersionToExtract;
    unsigned short GeneralBitFlag;
    unsigned short CompressionMethod;
    unsigned short LastModFileTime;
    unsigned short LastModFileDate;
    unsigned int CRC32;
    unsigned int CompressedSize;
    unsigned int UncompressedSize;
    unsigned short FilenameLength;
    unsigned short ExtraFieldLength;
};

struct SZIPDirectoryEnd {
    unsigned int Sig;
    unsigned short DiskNumber;
    unsigned short DiskStart;
    unsigned short EntriesOnDisk;
    unsigned short TotalEntries;
    unsigned int DirectorySize;
    unsigned int DirectoryOffset;
    unsigned short CommentLength;
};
#pragma pack(pop)

CZipWriter::CZipWriter(IWriteFile *writeFile)
    : IReferenceCounted(1), m_writeFile(writeFile), m_unk_C(false), m_unk_10(0), m_unk_14(0)
{
}

CZipWriter::~CZipWriter()
{
    close();
}

void CZipWriter::close()
{
    m_unk_C = true;
    std::vector<core::stringc, core::SAllocator<core::stringc> >::iterator nameIt = m_unk_24.begin();
    std::vector<SZIPCDFileHeader, core::SAllocator<SZIPCDFileHeader> >::iterator headerIt = m_unk_18.begin();
    for (; headerIt != m_unk_18.end(); ++headerIt, ++nameIt) {
        m_writeFile->write(&*headerIt, sizeof(SZIPCDFileHeader));
        m_writeFile->write(nameIt->c_str(), nameIt->size());
    }
    SZIPDirectoryEnd end;
    end.Sig = 0x06054b50;
    end.DiskNumber = 0;
    end.DiskStart = 0;
    end.EntriesOnDisk = static_cast<unsigned short>(m_unk_18.size());
    end.TotalEntries = static_cast<unsigned short>(m_unk_18.size());
    end.DirectorySize = m_unk_14;
    end.DirectoryOffset = m_unk_10;
    end.CommentLength = 0;
    m_writeFile->write(&end, sizeof(end));
    m_writeFile->flush();
}

inline unsigned int sum(unsigned int a, unsigned int b) { return a + b; }

void CZipWriter::addNewFile(const core::stringc &name, const void *data, unsigned long size)
{
    boost::crc_32_type crcCalc;
    crcCalc.process_bytes(data, size);

    SZIPFileHeaderLocal header;
    header.Sig = 0x04034b50;
    header.VersionToExtract = 10;
    header.GeneralBitFlag = 0;
    header.CompressionMethod = 0;
    header.CRC32 = crcCalc.checksum();
    header.CompressedSize = size;
    header.UncompressedSize = size;
    header.FilenameLength = static_cast<unsigned short>(name.size());
    header.ExtraFieldLength = 0;

    SZIPCDFileHeader record;
    record.Sig = 0x02014b50;
    record.VersionMadeBy = 10;
    record.VersionToExtract = 10;
    record.GeneralBitFlag = 0;
    record.CompressionMethod = 0;
    record.CRC32 = header.CRC32;
    record.CompressedSize = size;
    record.UncompressedSize = size;
    record.FilenameLength = header.FilenameLength;
    record.ExtraFieldLength = 0;
    record.FileCommentLength = 0;
    record.DiskNumberStart = 0;
    record.InternalFileAttributes = 0;
    record.ExternalFileAttributes = 0;
    record.RelativeOffsetOfLocalHeader = m_unk_10;
    m_unk_18.push_back(record);
    m_unk_24.push_back(name);

    m_unk_14 += sum(sizeof(SZIPCDFileHeader), name.size());
    m_unk_10 += sum(sum(sizeof(SZIPFileHeaderLocal), name.size()), size);
    m_writeFile->write(&header, sizeof(header));
    m_writeFile->write(name.c_str(), name.size());
    m_writeFile->write(data, size);
}

}}
