// Copyright (C) 2002-2008 Nikolaus Gebhardt
// This file is part of the "Irrlicht Engine", altered.
// For conditions of distribution and use, see copyright notice in irrlicht.h
#include "glitch/video/CVideoModeList.h"
#include "glitch/core/heapsort_templates.h"
#include "glitch/ps/PSHalf.h"
#include "functions.h"
#include "globals.h"

namespace glitch { namespace video {

//! constructor
CVideoModeList::CVideoModeList()
{
	m_desktopDepth = 0;
	m_desktopResolution = core::dimension2di(0, 0);
}

//! adds a new mode to the list
void CVideoModeList::addMode(const core::dimension2di &size, int depth)
{
	SVideoMode m;
	m.m_unk_8 = depth;
	m.m_unk_0 = size;

	for (unsigned int i = 0; i < m_unk_8.size(); ++i)
	{
		const SVideoMode &e = m_unk_8[i];
		if (e.m_unk_0.Width != m.m_unk_0.Width || e.m_unk_0.Height != m.m_unk_0.Height || e.m_unk_8 != m.m_unk_8)
			continue;
		return;
	}

	m_unk_8.push_back(m);
	if (m_unk_8.size() > 1)
		core::heapsort(&m_unk_8[0], m_unk_8.size());
}

core::dimension2di CVideoModeList::getVideoModeResolution(int modeNumber) const
{
	if (modeNumber < 0 || modeNumber > (int)m_unk_8.size())
		return core::dimension2di(0, 0);

	return m_unk_8[modeNumber].m_unk_0;
}

int CVideoModeList::getVideoModeDepth(int modeNumber) const
{
	if (modeNumber < 0 || modeNumber > (int)m_unk_8.size())
		return 0;

	return m_unk_8[modeNumber].m_unk_8;
}

int CVideoModeList::getVideoModeCount() const
{
	return m_unk_8.size();
}

int CVideoModeList::getDesktopDepth() const
{
	return m_desktopDepth;
}

const core::dimension2di &CVideoModeList::getDesktopResolution() const
{
	return m_desktopResolution;
}

}}
