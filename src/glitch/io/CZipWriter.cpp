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
    for (unsigned int i = 0; i < m_unk_18.size(); ++i) {
        m_writeFile->write(&m_unk_18[i], sizeof(SZIPCDFileHeader));
        m_writeFile->write(m_unk_24[i].c_str(), m_unk_24[i].size());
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

void CZipWriter::addNewFile(const core::stringc &name, const void *data, unsigned long size)
{
    boost::crc_32_type crcCalc;
    crcCalc.process_bytes(data, size);
    const unsigned int crc = crcCalc.checksum();
    const unsigned short nameLength = static_cast<unsigned short>(name.size());

    SZIPFileHeaderLocal header;
    memset(&header, 0, sizeof(header));
    header.Sig = 0x04034b50;
    header.VersionToExtract = 10;
    header.CRC32 = crc;
    header.CompressedSize = size;
    header.UncompressedSize = size;
    header.FilenameLength = nameLength;

    SZIPCDFileHeader record;
    memset(&record, 0, sizeof(record));
    record.Sig = 0x02014b50;
    record.VersionMadeBy = 10;
    record.VersionToExtract = 10;
    record.CRC32 = crc;
    record.CompressedSize = size;
    record.UncompressedSize = size;
    record.FilenameLength = nameLength;
    record.RelativeOffsetOfLocalHeader = m_unk_10;
    m_unk_18.push_back(record);
    m_unk_24.push_back(name);

    m_unk_14 += sizeof(SZIPCDFileHeader) + name.size();
    m_unk_10 += sizeof(SZIPFileHeaderLocal) + name.size() + size;
    m_writeFile->write(&header, sizeof(header));
    m_writeFile->write(name.c_str(), name.size());
    m_writeFile->write(data, size);
}

}}
