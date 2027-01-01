// Copyright (C) 2002-2008 Nikolaus Gebhardt
// This file is part of the "Irrlicht Engine", version 1.5. It is altered: changed as in the engine of the game.
// For conditions of distribution and use, see copyright notice in irrlicht.h
// Dungeon Hunter 2 reconstruction: github.com/AdamCelermajer/DH_sc
#include "glitch/video/CImageLoaderPng.h"
#include "functions.h"
#include "globals.h"
#include "game/png_struct_def.h"
#include "glitch/io/IReadFile.h"
#include "glitch/os/Printer.h"
#include "glitch/ps/PSHalf.h"
#include "glitch/video/CImage.h"
#include <boost/scoped_array.hpp>
#include <cstring>

// libpng 1.2.32
struct png_info_struct;
typedef void (*png_error_ptr)(png_struct_def *, const char *);
typedef void (*png_rw_ptr)(png_struct_def *, unsigned char *, unsigned long);
extern "C" {
int png_sig_cmp(unsigned char *sig, unsigned long start, unsigned long num_to_check);
png_struct_def *png_create_read_struct(const char *user_png_ver, void *error_ptr, png_error_ptr error_fn, png_error_ptr warn_fn);
png_info_struct *png_create_info_struct(png_struct_def *png_ptr);
void png_destroy_read_struct(png_struct_def **png_ptr_ptr, png_info_struct **info_ptr_ptr, png_info_struct **end_info_ptr_ptr);
void png_error(png_struct_def *png_ptr, const char *error_message);
void png_set_read_fn(png_struct_def *png_ptr, void *io_ptr, png_rw_ptr read_data_fn);
void png_set_sig_bytes(png_struct_def *png_ptr, int num_bytes);
void png_read_info(png_struct_def *png_ptr, png_info_struct *info_ptr);
unsigned long png_get_IHDR(png_struct_def *png_ptr, png_info_struct *info_ptr, unsigned long *width, unsigned long *height,
	int *bit_depth, int *color_type, int *interlace_method, int *compression_method, int *filter_method);
void png_set_palette_to_rgb(png_struct_def *png_ptr);
void png_set_gray_1_2_4_to_8(png_struct_def *png_ptr);
void png_set_packing(png_struct_def *png_ptr);
unsigned long png_get_valid(png_struct_def *png_ptr, png_info_struct *info_ptr, unsigned long flag);
void png_set_tRNS_to_alpha(png_struct_def *png_ptr);
void png_set_strip_16(png_struct_def *png_ptr);
void png_set_gray_to_rgb(png_struct_def *png_ptr);
void png_read_update_info(png_struct_def *png_ptr, png_info_struct *info_ptr);
void png_read_image(png_struct_def *png_ptr, unsigned char **image);
void png_read_end(png_struct_def *png_ptr, png_info_struct *info_ptr);
}

enum
{
	PNG_COLOR_TYPE_GRAY = 0,
	PNG_COLOR_TYPE_PALETTE = 3,
	PNG_COLOR_TYPE_GRAY_ALPHA = 4,
	PNG_COLOR_TYPE_RGB_ALPHA = 6,
	PNG_INFO_tRNS = 0x10
};

namespace glitch { namespace video {

const ELOG_LEVEL LOG_ERROR = static_cast<ELOG_LEVEL>(3);

namespace {

// PNG function for error handling
void png_cpexcept_error(png_struct_def *png_ptr, const char *msg)
{
	os::Printer::log("PNG FATAL ERROR", msg, LOG_ERROR);
	longjmp(png_ptr->jmpbuf, 1);
}

}

// PNG function for file reading
void user_read_data_fcn(png_struct_def *png_ptr, unsigned char *data, unsigned long length)
{
	io::IReadFile *file = static_cast<io::IReadFile *>(png_ptr->io_ptr);
	const unsigned long check = file->read(data, length);

	if (check != length)
		png_error(png_ptr, "Read Error");
}

CImageLoaderPng::~CImageLoaderPng()
{
}

//! returns true if the file maybe is able to be loaded by this class
//! based on the file extension (e.g. ".tga")
bool CImageLoaderPng::isALoadableFileExtension(const char *fileName) const
{
	const char *dot = strrchr(fileName, '.');
	if (dot == 0)
		return false;
	return (!strcmp(dot, ".PNG") || !strcmp(dot, ".png"));
}

//! returns true if the file maybe is able to be loaded by this class
bool CImageLoaderPng::isALoadableFileFormat(io::IReadFile *file) const
{
	if (!file)
		return false;

	unsigned char buffer[8];
	// Read the first few bytes of the PNG file
	if (file->read(buffer, 8) != 8)
		return false;

	// Check if it really is a PNG file
	return !png_sig_cmp(buffer, 0, 8);
}

// load in the image data
boost::intrusive_ptr<CImage> CImageLoaderPng::loadImage(io::IReadFile *file) const
{
	if (!file)
		return 0;

	boost::intrusive_ptr<CImage> image;
	// Used to point to image rows
	boost::scoped_array<unsigned char *> rowPointers;

	unsigned char buffer[8];
	// Read the first few bytes of the PNG file
	if (file->read(buffer, 8) != 8)
	{
		os::Printer::log("LOAD PNG: can't read file\n", file->getFileName(), LOG_ERROR);
		return 0;
	}

	// Check if it really is a PNG file
	if (png_sig_cmp(buffer, 0, 8))
	{
		os::Printer::log("LOAD PNG: not really a png\n", file->getFileName(), LOG_ERROR);
		return 0;
	}

	// Allocate the png read struct
	png_struct_def *png_ptr = png_create_read_struct("1.2.32", 0, png_cpexcept_error, 0);
	if (!png_ptr)
	{
		os::Printer::log("LOAD PNG: Internal PNG create read struct failure\n", file->getFileName(), LOG_ERROR);
		return 0;
	}

	// Allocate the png info struct
	png_info_struct *info_ptr = png_create_info_struct(png_ptr);
	if (!info_ptr)
	{
		os::Printer::log("LOAD PNG: Internal PNG create info struct failure\n", file->getFileName(), LOG_ERROR);
		png_destroy_read_struct(&png_ptr, 0, 0);
		return 0;
	}

	// for proper error handling
	if (setjmp(png_ptr->jmpbuf))
	{
		png_destroy_read_struct(&png_ptr, &info_ptr, 0);
		return 0;
	}

	png_set_read_fn(png_ptr, file, user_read_data_fcn);

	png_set_sig_bytes(png_ptr, 8); // Tell png that we read the signature

	png_read_info(png_ptr, info_ptr); // Read the info section of the png file

	unsigned long width;
	unsigned long height;
	int bitDepth;
	int colorType;
	{
		// Use temporary variables to avoid passing casted pointers
		unsigned long w, h;
		// Extract info
		png_get_IHDR(png_ptr, info_ptr, &w, &h, &bitDepth, &colorType, 0, 0, 0);
		width = w;
		height = h;
	}

	// Convert palette color to true color
	if (colorType == PNG_COLOR_TYPE_PALETTE)
		png_set_palette_to_rgb(png_ptr);

	// Convert low bit colors to 8 bit colors
	if (bitDepth < 8)
	{
		if (colorType == PNG_COLOR_TYPE_GRAY || colorType == PNG_COLOR_TYPE_GRAY_ALPHA)
			png_set_gray_1_2_4_to_8(png_ptr);
		else
			png_set_packing(png_ptr);
	}

	if (png_get_valid(png_ptr, info_ptr, PNG_INFO_tRNS))
		png_set_tRNS_to_alpha(png_ptr);

	// Convert high bit colors to 8 bit colors
	if (bitDepth == 16)
		png_set_strip_16(png_ptr);

	// Convert gray color to true color
	if (colorType == PNG_COLOR_TYPE_GRAY || colorType == PNG_COLOR_TYPE_GRAY_ALPHA)
		png_set_gray_to_rgb(png_ptr);

	// Update the changes
	png_read_update_info(png_ptr, info_ptr);
	png_get_IHDR(png_ptr, info_ptr, &width, &height, &bitDepth, &colorType, 0, 0, 0);

	const E_PIXEL_FORMAT format = colorType == PNG_COLOR_TYPE_RGB_ALPHA ? EPF_R8_G8_B8_A8 : EPF_R8_G8_B8;

	png_get_IHDR(png_ptr, info_ptr, &width, &height, &bitDepth, &colorType, 0, 0, 0);

	// Create the image structure to be filled by png data
	image = new CImage(format, core::dimension2di(width, height));
	if (!image)
	{
		os::Printer::log("LOAD PNG: Internal PNG create image struct failure\n", file->getFileName(), LOG_ERROR);
		png_destroy_read_struct(&png_ptr, 0, 0);
		return 0;
	}

	// Create array of pointers to rows in image data
	rowPointers.reset(new unsigned char *[height]);
	if (!rowPointers)
	{
		os::Printer::log("LOAD PNG: Internal PNG create row pointers failure\n", file->getFileName(), LOG_ERROR);
		png_destroy_read_struct(&png_ptr, 0, 0);
		return 0;
	}

	// Fill array of pointers to rows in image data
	unsigned char *data = image->m_unk_8;
	for (unsigned int i = 0; i < height; ++i)
	{
		rowPointers[i] = data;
		data += image->m_unk_18;
	}

	// for proper error handling
	if (setjmp(png_ptr->jmpbuf))
	{
		png_destroy_read_struct(&png_ptr, &info_ptr, 0);
		return 0;
	}

	// Read data using the library function that handles all transformations including interlacing
	png_read_image(png_ptr, rowPointers.get());

	png_read_end(png_ptr, 0);
	png_destroy_read_struct(&png_ptr, &info_ptr, 0); // Clean up memory

	return image;
}

CImageLoaderPng *createImageLoaderPNG()
{
	return new CImageLoaderPng();
}

}}
