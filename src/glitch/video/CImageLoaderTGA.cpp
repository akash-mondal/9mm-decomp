// Copyright (C) 2002-2008 Nikolaus Gebhardt
// This file is part of the "Irrlicht Engine", version 1.5. It is altered: changed as in the engine of the game.
// For conditions of distribution and use, see copyright notice in irrlicht.h
// Dungeon Hunter 2 reconstruction: github.com/AdamCelermajer/DH_sc
#include "glitch/video/CImageLoaderTGA.h"
#include "functions.h"
#include "globals.h"
#include "glitch/io/IReadFile.h"
#include "glitch/os/Printer.h"
#include "glitch/ps/PSHalf.h"
#include "glitch/video/CImage.h"
#include <boost/scoped_array.hpp>
#include <cstring>

namespace glitch { namespace video {

const ELOG_LEVEL LOG_ERROR = static_cast<ELOG_LEVEL>(3);

// byte-align structures
#pragma pack(push, 1)
struct STGAHeader
{
	unsigned char IdLength;
	unsigned char ColorMapType;
	unsigned char ImageType;
	unsigned char FirstEntryIndex[2];
	unsigned short ColorMapLength;
	unsigned char ColorMapEntrySize;
	unsigned char XOrigin[2];
	unsigned char YOrigin[2];
	unsigned short ImageWidth;
	unsigned short ImageHeight;
	unsigned char PixelDepth;
	unsigned char ImageDescriptor;
};

struct STGAFooter
{
	unsigned int ExtensionOffset;
	unsigned int DeveloperOffset;
	char Signature[18];
};
#pragma pack(pop)

enum ETGAImageType
{
	TGA_TRUE_COLOR = 2,
	TGA_TRUE_COLOR_COMPRESSED = 10
};

CImageLoaderTGA::~CImageLoaderTGA()
{
}

//! returns true if the file maybe is able to be loaded by this class
bool CImageLoaderTGA::isALoadableFileExtension(const char *fileName) const
{
	return strstr(fileName, ".tga") || strstr(fileName, ".TGA");
}

//! loads a compressed tga
static unsigned char *loadCompressedImage(io::IReadFile *file, const STGAHeader &header)
{
	const int bytesPerPixel = header.PixelDepth / 8;
	const int imageSize = header.ImageHeight * header.ImageWidth * bytesPerPixel;
	unsigned char *data = new unsigned char[imageSize];
	int currentByte = 0;

	while (currentByte < imageSize)
	{
		unsigned char chunkheader = 0;
		file->read(&chunkheader, sizeof(unsigned char));

		if (chunkheader < 128) // a raw chunk
		{
			chunkheader++; // the number of raw pixels

			file->read(&data[currentByte], bytesPerPixel * chunkheader);
			currentByte += bytesPerPixel * chunkheader;
		}
		else
		{
			// a run length chunk
			chunkheader -= 127;

			const int dataOffset = currentByte;
			file->read(&data[dataOffset], bytesPerPixel);

			currentByte += bytesPerPixel;

			for (int counter = 1; counter < chunkheader; counter++)
			{
				for (int elementCounter = 0; elementCounter < bytesPerPixel; elementCounter++)
					data[currentByte + elementCounter] = data[dataOffset + elementCounter];

				currentByte += bytesPerPixel;
			}
		}
	}

	return data;
}

//! returns true if the file maybe is able to be loaded by this class
bool CImageLoaderTGA::isALoadableFileFormat(io::IReadFile *file) const
{
	if (!file)
		return false;

	if (static_cast<unsigned int>(file->getSize()) < sizeof(STGAFooter))
		return false;

	STGAFooter footer;
	memset(&footer, 0, sizeof(STGAFooter));
	file->seek(file->getSize() - sizeof(STGAFooter));
	file->read(&footer, sizeof(STGAFooter));
	return !strcmp(footer.Signature, "TRUEVISION-XFILE."); // very old tgas are refused.
}

//! creates a surface from the file
boost::intrusive_ptr<CImage> CImageLoaderTGA::loadImage(io::IReadFile *file) const
{
	STGAHeader header;
	file->read(&header, sizeof(STGAHeader));

	// skip image identification field
	if (header.IdLength)
		file->seek(header.IdLength, true);

	boost::scoped_array<unsigned char> colorMap;
	if (header.ColorMapType)
	{
		colorMap.reset(new unsigned char[header.ColorMapEntrySize / 8 * header.ColorMapLength]);
		file->read(colorMap.get(), header.ColorMapEntrySize / 8 * header.ColorMapLength);
	}

	E_PIXEL_FORMAT sourceFormat;
	E_PIXEL_FORMAT format;
	switch (header.PixelDepth)
	{
	case 16:
		format = EPF_A1_R5_G5_B5;
		sourceFormat = EPF_A1_R5_G5_B5;
		break;
	case 24:
		format = EPF_R8_G8_B8;
		sourceFormat = EPF_B8_G8_R8;
		break;
	case 32:
		format = EPF_B8_G8_R8_A8;
		sourceFormat = EPF_B8_G8_R8_A8;
		break;
	default:
		os::Printer::log("Unsupported TGA format", file->getFileName(), LOG_ERROR);
		return 0;
	}

	if (header.ImageType != TGA_TRUE_COLOR && header.ImageType != TGA_TRUE_COLOR_COMPRESSED)
	{
		os::Printer::log("Unsupported TGA file type", file->getFileName(), LOG_ERROR);
		return 0;
	}

	boost::intrusive_ptr<CImage> image(new CImage(format, core::dimension2di(header.ImageWidth, header.ImageHeight)));
	if (image)
	{
		unsigned char *pixels = image->m_unk_8;
		if (header.ImageType == TGA_TRUE_COLOR)
		{
			file->read(pixels, header.ImageHeight * header.ImageWidth * header.PixelDepth / 8);
			pixel_format::convert(sourceFormat, pixels, 0, format, pixels, 0,
				header.ImageWidth, header.ImageHeight, (header.ImageDescriptor & 0x20) == 0);
			return image;
		}

		boost::scoped_array<unsigned char> data(loadCompressedImage(file, header));
		pixel_format::convert(sourceFormat, data.get(), 0, format, pixels, 0,
			header.ImageWidth, header.ImageHeight, (header.ImageDescriptor & 0x20) == 0);
		return image;
	}
	return 0;
}

//! creates a loader which is able to load tgas
CImageLoaderTGA *createImageLoaderTGA()
{
	return new CImageLoaderTGA();
}

}}
