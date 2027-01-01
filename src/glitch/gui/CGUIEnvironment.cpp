// Copyright (C) 2002-2008 Nikolaus Gebhardt
// This file is part of the "Irrlicht Engine", version 1.5. It is altered: changed as in the engine of the game.
// For conditions of distribution and use, see copyright notice in irrlicht.h

#include "glitch/gui/CGUIEnvironment.h"
#include "glitch/core/binary_search_templates.h"
#include "glitch/irrString.h"
#include "glitch/io/CXMLWriter.h"
#include "glitch/io/CAttributes.h"

template<typename T, typename U> inline bool isEqualRef(const T &a, const U &b) { return a == b; }

namespace glitch { namespace core {
glitch::core::stringc stringw2stringc(const glitch::core::stringw &);
glitch::core::stringc stringw2stringc(const wchar_t *);
glitch::core::stringw stringc2stringw(const glitch::core::stringc &);
glitch::core::stringw stringc2stringw(const char *);
}}
namespace glitch { namespace io {
glitch::io::IReadFile *createMemoryReadFile(void *, long, const char *, bool);
}}
namespace glitch { namespace gui {
extern unsigned char BuiltInFontData[8268];
extern int BuiltInFontDataSize;
}}
#include "glitch/video/SScopedDriverOption.h"
#include "glitch/io/CXMLAttributesReader.h"
#include "glitch/io/CXMLAttributesWriter.h"
#include "glitch/gui/CDefaultGUIElementFactory.h"
#include "glitch/gui/CGUIButton.h"
#include "glitch/gui/CGUICheckBox.h"
#include "glitch/gui/CGUIColorSelectDialog.h"
#include "glitch/gui/CGUIComboBox.h"
#include "glitch/gui/CGUIContextMenu.h"
#include "glitch/gui/CGUIEditBox.h"
#include "glitch/gui/CGUIFileOpenDialog.h"
#include "glitch/gui/CGUIFont.h"
#include "glitch/gui/CGUIImage.h"
#include "glitch/gui/CGUIInOutFader.h"
#include "glitch/gui/CGUIListBox.h"
#include "glitch/gui/CGUIMenu.h"
#include "glitch/gui/CGUIMeshViewer.h"
#include "glitch/gui/CGUIMessageBox.h"
#include "glitch/gui/CGUIModalScreen.h"
#include "glitch/gui/CGUIScrollBar.h"
#include "glitch/gui/CGUISkin.h"
#include "glitch/gui/CGUISpinBox.h"
#include "glitch/gui/CGUISpriteBank.h"
#include "glitch/gui/CGUIStaticText.h"
#include "glitch/gui/CGUITab.h"
#include "glitch/gui/CGUITabControl.h"
#include "glitch/gui/CGUITable.h"
#include "glitch/gui/CGUIToolBar.h"
#include "glitch/gui/CGUIWindow.h"
#include "glitch/io/IAttributes.h"
#include "glitch/IEventReceiver.h"
#include "glitch/io/IFileSystem.h"
#include "glitch/gui/IGUIButton.h"
#include "glitch/gui/IGUICheckBox.h"
#include "glitch/gui/IGUIColorSelectDialog.h"
#include "glitch/gui/IGUIComboBox.h"
#include "glitch/gui/IGUIContextMenu.h"
#include "glitch/gui/IGUIEditBox.h"
#include "glitch/gui/IGUIElement_bodies.h"
#include "glitch/gui/IGUIElementFactory.h"
#include "glitch/gui/IGUIFileOpenDialog.h"
#include "glitch/gui/IGUIFont.h"
#include "glitch/gui/IGUIFontBitmap.h"
#include "glitch/gui/IGUIImage.h"
#include "glitch/gui/IGUIInOutFader.h"
#include "glitch/gui/IGUIListBox.h"
#include "glitch/gui/IGUIMeshViewer.h"
#include "glitch/gui/IGUIScrollBar.h"
#include "glitch/gui/IGUISkin.h"
#include "glitch/gui/IGUISpinBox.h"
#include "glitch/gui/IGUISpriteBank.h"
#include "glitch/gui/IGUIStaticText.h"
#include "glitch/gui/IGUITab.h"
#include "glitch/gui/IGUITabControl.h"
#include "glitch/gui/IGUITable.h"
#include "glitch/gui/IGUIToolBar.h"
#include "glitch/gui/IGUIWindow.h"
#include "glitch/io/IIrrXMLReader.h"
#include "glitch/IOSOperator.h"
#include "glitch/io/IReadFile.h"
#include "glitch/IReferenceCounted.h"
#include "glitch/video/ITexture.h"
#include "glitch/video/IVideoDriver.h"
#include "glitch/io/IWriteFile.h"
#include "glitch/io/IXMLWriter.h"
#include "glitch/os/Printer.h"
#include "glitch/core/SAllocator.h"
#include "glitch/io/SAttributeReadWriteOptions.h"
#include "glitch/SEvent.h"
#include "glitch/os/Timer.h"
#include "glitch/irrEnums.h"
#include "glitch/irrNames.h"
#include "glitch/irrString.h"

namespace glitch { namespace gui {

const wchar_t* GLITCH_XML_FORMAT_GUI_ENV			= L"irr_gui";
const wchar_t* GLITCH_XML_FORMAT_GUI_ELEMENT		= L"element";
const wchar_t* GLITCH_XML_FORMAT_GUI_ELEMENT_ATTR_TYPE	= L"type";

glitch::gui::IGUISpriteBank *CGUIEnvironment::addEmptySpriteBank(const char *name)
{
	// no duplicate names allowed

	SSpriteBank b;
	if (!name)
		b.m_unk_0 = "";
	else
		b.m_unk_0 = name;

	const int index = core::binary_search(m_unk_E8, b);
	if (index != -1)
		return 0; 

	// create a new sprite bank

	b.m_referenceCounted = new CGUISpriteBank(this);

	m_unk_E8.push_back(b);

	return b.m_referenceCounted;
}

glitch::gui::IGUIFont *CGUIEnvironment::getFont(const char *filename)
{
	// search existing font

	SFont f;
	IGUIFont* ifont=0;
	if (!filename)
		f.m_unk_0 = "";
	else
		f.m_unk_0 = filename;

	for (unsigned int i = 0; i < f.m_unk_0.size(); ++i) {
		const unsigned char c = f.m_unk_0.begin()[i];
		f.m_unk_0.begin()[i] = c >= 'A' && c <= 'Z' ? c + 0x20 : c;
	}

	int index = core::binary_search(m_unk_DC, f);
	if (index != -1)
		return m_unk_DC[index].m_unk_4;

	// font doesn't exist, attempt to load it

	// does the file exist?

	if (!m_fileSystem->existFile(filename))
	{
		os::Printer::log("Could not load font because the file does not exist", f.m_unk_0.c_str(), ELOGL_3);
		return 0;
	}

	io::IXMLReader *xml = m_fileSystem->createXMLReader(filename);
	if (xml)
	{
		// this is an XML font, but we need to know what type
		EGUI_FONT_TYPE t = EGFT_CUSTOM;

		bool found=false;
		while(xml->read() && !found)
		{
			if (isEqualRef(io::EXN_ELEMENT, xml->getNodeType()))
			{
				if (core::stringw(L"font") == xml->getNodeName())
				{
					if (core::stringw(L"vector") == xml->getAttributeValue(L"type"))
					{
						t = EGFT_VECTOR;
						found=true;
					}
					else if (core::stringw(L"bitmap") == xml->getAttributeValue(L"type"))
					{
						t = EGFT_BITMAP;
						found=true;
					}
					else found=true;
				}
			}
		}

		if (t==EGFT_BITMAP)
		{
			CGUIFont* font = new CGUIFont(this, filename);
			ifont = (IGUIFont*)font;
			// change working directory, for loading textures
			core::stringc workingDir = m_fileSystem->getWorkingDirectory();
			m_fileSystem->changeWorkingDirectoryTo(m_fileSystem->getFileDir(f.m_unk_0).c_str());

			// load the font
			if (!font->load(xml))
			{
				font->drop();
				font  = 0;
				ifont = 0;
			}
			// change working dir back again
			m_fileSystem->changeWorkingDirectoryTo( workingDir.c_str());
		}
		else if (t==EGFT_VECTOR)
		{
			// todo: vector fonts
			os::Printer::log("Unable to load font, XML vector fonts are not supported yet", f.m_unk_0.c_str(), ELOGL_3);

			//CGUIFontVector* font = new CGUIFontVector(Driver);
			//ifont = (IGUIFont*)font;
			//if (!font->load(xml))
		}
		xml->drop();
	}


	if (!ifont)
	{

		CGUIFont* font = new CGUIFont(this, f.m_unk_0.c_str());
		ifont = (IGUIFont*)font;
		if (!font->load(f.m_unk_0.c_str()))
		{
			font->drop();
			return 0;
		}
	}

	// add to fonts.

	f.m_unk_4 = ifont;
	m_unk_DC.push_back(f);

	return ifont;
}

CGUIEnvironment::CGUIEnvironment(const boost::intrusive_ptr<glitch::io::IFileSystem> &fs, glitch::video::IVideoDriver *driver, glitch::IOSOperator *op)
: IGUIElement(EGUIET_23, 0, 0, 0, core::recti(core::position2d<int>(0,0), driver ? driver->getScreenSize() : core::dimension2d<int>(0,0))),
	m_videoDriver(driver), m_unk_F8(0), m_focus(0), m_unk_100(0,0), m_skin(0),
	m_fileSystem(fs), m_userEventReceiver(0), m_osOperator(op)
{
	if (m_videoDriver)
		m_videoDriver->grab();


	if (m_osOperator)
		m_osOperator->grab();


	// gui factory
	IGUIElementFactory* factory = new CDefaultGUIElementFactory(this);
	registerGUIElementFactory(factory);
	factory->drop();

	loadBuiltInFont();

	IGUISkin* skin = createSkin( gui::EGUIST_WINDOWS_METALLIC );
	setSkin(skin);
	skin->drop();

	//set tooltip default
	m_toolTip.LastTime = 0;
	m_toolTip.LaunchTime = 1000;
	m_toolTip.Element = 0;

	// environment is root tab group
	m_cguiEnvironment = this;
	setTabGroup(true);
}

void CGUIEnvironment::loadBuiltInFont()
{
	const video::SScopedDriverOption noMipMaps(m_videoDriver, static_cast<video::E_VIDEO_DRIVER_OPTION>(0x2000), false);

	const char* filename = "#DefaultFont";
	io::IReadFile* file = io::createMemoryReadFile(BuiltInFontData, BuiltInFontDataSize, filename, false);

	CGUIFont* font = new CGUIFont(this, "#DefaultFont");
	if (!font->load(file))
	{
		os::Printer::log("Error: Could not load built-in Font. Did you compile without the BMP loader?", ELOGL_3);
		font->drop();
		file->drop();
		return;
	}

	SFont f;
	f.m_unk_0 = filename;
	f.m_unk_4 = font;
	m_unk_DC.push_back(f);

	file->drop();
}

CGUIEnvironment::~CGUIEnvironment()
{
	if (m_unk_F8 && m_unk_F8 != this)
	{
		m_unk_F8->drop();
		m_unk_F8 = 0;
	}

	if (m_videoDriver)
	{
		m_videoDriver->drop();
		m_videoDriver = 0;
	}

	if (m_focus)
	{
		m_focus->drop();
		m_focus = 0;
	}

	if (m_toolTip.Element)
	{
		m_toolTip.Element->drop();
		m_toolTip.Element = 0;
	}

	if (m_osOperator)
	{
		m_osOperator->drop();
		m_osOperator = 0;
	}

	// drop skin
	if (m_skin)
	{
		m_skin->drop();
		m_skin = 0;
	}

	unsigned int i;

	// delete all sprite banks
	for (i=0; i<m_unk_E8.size(); ++i)
		if (m_unk_E8[i].m_referenceCounted)
			m_unk_E8[i].m_referenceCounted->drop();

	// delete all fonts
	for (i=0; i<m_unk_DC.size(); ++i)
		m_unk_DC[i].m_unk_4->drop();

	// remove all factories
	for (i=0; i<m_unk_D0.size(); ++i)
		m_unk_D0[i]->drop();
}

glitch::gui::IGUISpriteBank *CGUIEnvironment::getSpriteBank(const char *filename)
{
	// search for the file name

	SSpriteBank b;
	if (!filename)
		b.m_unk_0 = "";
	else
		b.m_unk_0 = filename;

	for (unsigned int i = 0; i < b.m_unk_0.size(); ++i) {
		unsigned char c = static_cast<unsigned char>(b.m_unk_0[i]);
		b.m_unk_0[i] = (c >= 'A' && c <= 'Z') ? static_cast<char>(c + 0x20) : static_cast<char>(c);
	}

	int index = core::binary_search(m_unk_E8, b);
	if (index != -1)
		return m_unk_E8[index].m_referenceCounted;

	// we don't have this sprite bank, we should load it

	if (!m_fileSystem->existFile(b.m_unk_0.c_str()))
	{
		os::Printer::log("Could not load sprite bank because the file does not exist", filename, ELOGL_3);
		return 0;
	}

	// todo: load it!

	return 0;
}

glitch::gui::IGUIInOutFader *CGUIEnvironment::addInOutFader(const glitch::core::recti *rectangle, glitch::gui::IGUIElement *parent, int id)
{
	core::recti rect;

	if (rectangle)
		rect = *rectangle;
	else
		if (m_videoDriver)
			rect = core::recti(core::position2d<int>(0,0), m_videoDriver->getScreenSize());

	if (!parent)
		parent = this;

	IGUIInOutFader* fader = new CGUIInOutFader(this, parent, id, rect);
	fader->drop();
	return fader;
}

void CGUIEnvironment::drawAll()
{
	if (m_videoDriver)
	{
		core::dimension2d<int> dim = m_videoDriver->getScreenSize();
		if (m_unk_24.LowerRightCorner.X != dim.Width ||
			m_unk_24.LowerRightCorner.Y != dim.Height)
		{
			// resize gui environment
			m_rect.LowerRightCorner.X = m_videoDriver->getScreenSize().Width;
			m_rect.LowerRightCorner.Y = m_videoDriver->getScreenSize().Height;
			m_unk_34 = m_rect;
			m_unk_24 = m_rect;
			updateAbsolutePosition();
		}		
	}

	// make sure tooltip is always on top
	if (m_toolTip.Element)
		bringToFront(m_toolTip.Element);

	draw();
	OnPostRender ( os::Timer::getTime () );
}

glitch::gui::IGUIWindow *CGUIEnvironment::addMessageBox(const wchar_t *caption, const wchar_t *text, bool modal, int flag, glitch::gui::IGUIElement *parent, int id)
{
	if (!m_skin)
		return 0;

	parent = parent ? parent : this;

	core::recti rect;
	core::dimension2d<int> screenDim, msgBoxDim;

	screenDim.Width = parent->getAbsolutePosition().getWidth();
	screenDim.Height = parent->getAbsolutePosition().getHeight();
	msgBoxDim.Width = m_skin->getSize(gui::EGUIDS_MESSAGE_BOX_WIDTH);
	msgBoxDim.Height = m_skin->getSize(gui::EGUIDS_MESSAGE_BOX_HEIGHT);

	rect.UpperLeftCorner.X = (screenDim.Width - msgBoxDim.Width) / 2;
	rect.UpperLeftCorner.Y = (screenDim.Height - msgBoxDim.Height) / 2;
	rect.LowerRightCorner.X = rect.UpperLeftCorner.X + msgBoxDim.Width;
	rect.LowerRightCorner.Y = rect.UpperLeftCorner.Y + msgBoxDim.Height;

	if (modal)
	{
		parent = new CGUIModalScreen(this, parent, -1);
		parent->drop();
	}

	IGUIWindow* win = new CGUIMessageBox(this, caption, text, flag,
		parent, id, rect);

	win->drop();
	return win;
}

void CGUIEnvironment::OnPostRender(unsigned int time)
{
	// check tooltip

	// launch tooltip
	if ( time - m_toolTip.LastTime >= m_toolTip.LaunchTime &&
		m_unk_F8 && m_unk_F8 != this &&
		m_toolTip.Element == 0 &&
		m_unk_F8 != m_toolTip.Element &&
		m_unk_F8->getToolTipText().size() &&
		getSkin() && 
		getSkin()->getFont(EGDF_TOOLTIP)
		)
	{
		core::recti pos;

		pos.UpperLeftCorner.X = m_unk_100.X;
		pos.UpperLeftCorner.Y = m_unk_100.Y;
		core::dimension2di dim = getSkin()->getFont(EGDF_TOOLTIP)->getDimension(m_unk_F8->getToolTipText().c_str());
		dim.Width += getSkin()->getSize(EGUIDS_TEXT_DISTANCE_X)*2;
		dim.Height += getSkin()->getSize(EGUIDS_TEXT_DISTANCE_Y)*2;

		pos.UpperLeftCorner.Y -= dim.Height+1;
		pos.LowerRightCorner.Y = pos.UpperLeftCorner.Y + dim.Height-1;
		pos.LowerRightCorner.X = pos.UpperLeftCorner.X + dim.Width;

		pos.constrainTo(getAbsolutePosition());

		m_toolTip.Element = addStaticText(m_unk_F8->getToolTipText().c_str(), pos, true, true, this, -1, true);
		m_toolTip.Element->setOverrideColor(getSkin()->getColor(EGUIDC_TOOL_TIP));
		m_toolTip.Element->setBackgroundColor(getSkin()->getColor(EGUIDC_TOOL_TIP_BACKGROUND));
		m_toolTip.Element->setOverrideFont(getSkin()->getFont(EGDF_TOOLTIP));
		m_toolTip.Element->setSubElement(true);
		m_toolTip.Element->grab();

		int textHeight = m_toolTip.Element->getTextHeight();
		pos = m_toolTip.Element->getRelativePosition();
		pos.LowerRightCorner.Y = pos.UpperLeftCorner.Y + textHeight;
		m_toolTip.Element->setRelativePosition(pos);

	}

	IGUIElement::OnPostRender ( time );
}

unsigned int CGUIEnvironment::getRegisteredGUIElementFactoryCount() const
{
	return m_unk_D0.size();
}

glitch::gui::IGUIElementFactory *CGUIEnvironment::getGUIElementFactory(unsigned int index) const
{
	if (index < m_unk_D0.size())
		return m_unk_D0[index];
	else
		return 0;
}

glitch::gui::IGUIElement *CGUIEnvironment::addGUIElement(const char *elementName, glitch::gui::IGUIElement *parent)
{
	IGUIElement* node=0;

	if (!parent)
		parent = this;

	for (unsigned int i=0; i<m_unk_D0.size() && !node; ++i)
		node = m_unk_D0[i]->addGUIElement(elementName, parent);

	return node;
}

glitch::gui::IGUIContextMenu *CGUIEnvironment::addMenu(glitch::gui::IGUIElement *parent, int id)
{
	if (!parent)
		parent = this;

	IGUIContextMenu* c = new CGUIMenu(this, 
		parent, id, core::recti(0,0,
				parent->getAbsolutePosition().getWidth(),
				parent->getAbsolutePosition().getHeight()));

	c->drop();
	return c;
}

glitch::gui::IGUIToolBar *CGUIEnvironment::addToolBar(glitch::gui::IGUIElement *parent, int id)
{
	if (!parent)
		parent = this;

	IGUIToolBar* b = new CGUIToolBar(this, parent, id, core::recti(0,0,10,10));
	b->drop();
	return b;
}

glitch::gui::IGUIElement *CGUIEnvironment::getElementById(int id, glitch::gui::IGUIElement *start)
{
	if (!start)
		start = getRootGUIElement();

	if (start->getID() == id)
		return start;

	const std::list<IGUIElement *, core::SAllocator<IGUIElement *> > &children = start->getChildren();
	for (std::list<IGUIElement *, core::SAllocator<IGUIElement *> >::const_iterator it = children.begin(); it != children.end(); ++it)
	{
		IGUIElement *element = getElementById(id, *it);
		if (element)
			return element;
	}
	return 0;
}

glitch::gui::IGUIElement *CGUIEnvironment::getElementByName(const char *name, glitch::gui::IGUIElement *start)
{
	if (!start)
		start = getRootGUIElement();

	if (!strcmp(start->getName(), name))
		return start;

	const std::list<IGUIElement *, core::SAllocator<IGUIElement *> > &children = start->getChildren();
	for (std::list<IGUIElement *, core::SAllocator<IGUIElement *> >::const_iterator it = children.begin(); it != children.end(); ++it)
	{
		IGUIElement *element = getElementByName(name, *it);
		if (element)
			return element;
	}
	return 0;
}

void CGUIEnvironment::deserializeAttributes(glitch::io::IAttributes *in, glitch::io::SAttributeReadWriteOptions *options)
{
	if (in->existsAttribute("Skin"))
	{
		IGUISkin *skin = getSkin();

		EGUI_SKIN_TYPE t = (EGUI_SKIN_TYPE) in->getEnum("Skin",GUISkinTypeNames);
		if ( !skin || t != skin->getType())
		{
			skin = createSkin(t);
			setSkin(skin);
			skin->drop();
		}

		skin = getSkin();

		if (skin)
		{
			skin->deserializeAttributes(in, options);
		}

	}

	m_unk_14 = m_unk_24 = 
			core::recti(core::position2d<int>(0,0), 
					m_videoDriver ? m_videoDriver->getScreenSize() : core::dimension2d<int>(0,0));
}

bool CGUIEnvironment::setFocus(glitch::gui::IGUIElement *element)
{
	if (m_focus == element)
	{
				return false;
	}

	// GUI Environment should not get the focus
	if (element == this)
		element = 0;

	// stop element from being deleted
	if (element)
		element->grab();

	// focus may change or be removed in this call
	IGUIElement *currentFocus = 0;
	if (m_focus)
	{
		currentFocus = m_focus;
		currentFocus->grab();
		SEvent e;
		e.m_unk_0 = EET_GUI_EVENT;
		e.m_iguiElement = m_focus;
		e.m_cguiModalScreen = element;
		e.m_unk_10 = EGET_ELEMENT_FOCUS_LOST;
		if (m_focus->onEvent(e))
		{
			if (element)
				element->drop();
			currentFocus->drop();
						return false;
		}
		currentFocus->drop();
		currentFocus = 0;
	}
	
	if (element)
	{
		currentFocus = m_focus;
		if (currentFocus)
			currentFocus->grab();

		// send focused event
		SEvent e;
		e.m_unk_0 = EET_GUI_EVENT;
		e.m_iguiElement = element;
		e.m_cguiModalScreen = m_focus;
		e.m_unk_10 = EGET_ELEMENT_FOCUSED;
		if (element->onEvent(e))
		{
			if (element)
				element->drop();
			if (currentFocus)
				currentFocus->drop();
						return false;
		}
	}

	if (currentFocus)
		currentFocus->drop();

	if (m_focus)
		m_focus->drop();

	// element is the new focus so it doesn't have to be dropped
	m_focus = element;
	
	return true;
}

bool CGUIEnvironment::postEventFromUser(const glitch::SEvent &event)
{
	switch(event.m_unk_0)
	{
	case EET_GUI_EVENT:
		// hey, why is the user sending gui events..?
		break;
	case EET_MOUSE_INPUT_EVENT:

		updateHoveredElement(core::position2d<int>(event.m_mouseX, event.m_mouseY));

		if (event.m_mouseEvent == EMIE_LMOUSE_PRESSED_DOWN)
			if ( (m_unk_F8 && m_unk_F8 != m_focus) || !m_focus )
		{
			setFocus(m_unk_F8);
		}

		// sending input to focus
		if (m_focus && m_focus->onEvent(event))
			return true;

		// focus could have died in last call
		if (!m_focus && m_unk_F8)
		{
						return m_unk_F8->onEvent(event);
		}

		break;
	case EET_KEY_INPUT_EVENT:
		{
			// send focus changing event
			if (event.m_unk_0 == EET_KEY_INPUT_EVENT && 
				event.m_isKeyPressed && 
				event.m_key == KEY_TAB)
			{
				IGUIElement *next = getNextElement(event.m_isShift, event.m_isControl);
				if (next && next != m_focus)
				{
					if (setFocus(next))
						return true;
				}
			}
			if (m_focus)
			{
								return m_focus->onEvent(event);
			}
		}
		break;
	default:
		break;
	} // end switch

		return false;
}

glitch::gui::IGUIWindow *CGUIEnvironment::addWindow(const glitch::core::recti &rectangle, bool modal, const wchar_t *text, glitch::gui::IGUIElement *parent, int id)
{
	parent = parent ? parent : this;

	if (modal)
	{
		parent = new CGUIModalScreen(this, parent, -1);
		parent->drop();
	}

	IGUIWindow* win = new CGUIWindow(this, parent, id, rectangle);
	if (text)
		win->setText(text);
	win->drop();

	return win;
}

glitch::gui::IGUIScrollBar *CGUIEnvironment::addScrollBar(bool horizontal, const glitch::core::recti &rectangle, glitch::gui::IGUIElement *parent, int id)
{
	IGUIScrollBar* bar = new CGUIScrollBar(horizontal, this, parent ? parent : this, id, rectangle);
	bar->drop();
	return bar;
}

glitch::gui::IGUITable *CGUIEnvironment::addTable(const glitch::core::recti &rectangle, glitch::gui::IGUIElement *parent, int id, bool drawBackground)
{
	CGUITable* b = new CGUITable(this, parent ? parent : this, id, rectangle, true, drawBackground, false);
	b->drop();
	return b;
}

glitch::gui::IGUIMeshViewer *CGUIEnvironment::addMeshViewer(const glitch::core::recti &rectangle, glitch::gui::IGUIElement *parent, int id, const wchar_t *text)
{
	IGUIMeshViewer* v = new CGUIMeshViewer(this, parent ? parent : this,
		id, rectangle);

	if (text)
		v->setText(text);

	v->drop();
	return v;
}

glitch::gui::IGUICheckBox *CGUIEnvironment::addCheckBox(bool checked, const glitch::core::recti &rectangle, glitch::gui::IGUIElement *parent, int id, const wchar_t *text)
{
	IGUICheckBox* b = new CGUICheckBox(checked, this, 
		parent ? parent : this , id , rectangle);

	if (text)
		b->setText(text);

	b->drop();
	return b;
}

glitch::gui::IGUIListBox *CGUIEnvironment::addListBox(const glitch::core::recti &rectangle, glitch::gui::IGUIElement *parent, int id, bool drawBackground)
{
	IGUIListBox* b = new CGUIListBox(this, parent ? parent : this, id, rectangle,
		true, drawBackground, false);

	if (m_skin && m_skin->getSpriteBank())
	{
		b->setSpriteBank(m_skin->getSpriteBank());
	}
	else if (getBuiltInFont() && getBuiltInFont()->getType() == EGFT_BITMAP)
	{
		b->setSpriteBank( ((IGUIFontBitmap*)getBuiltInFont())->getSpriteBank());
	}

	b->drop();
	return b;
}

glitch::gui::IGUIContextMenu *CGUIEnvironment::addContextMenu(const glitch::core::recti &rectangle, glitch::gui::IGUIElement *parent, int id)
{
	IGUIContextMenu* c = new CGUIContextMenu(this, 
		parent ? parent : this, id, rectangle, true);
	c->drop();
	return c;
}

glitch::gui::IGUIComboBox *CGUIEnvironment::addComboBox(const glitch::core::recti &rectangle, glitch::gui::IGUIElement *parent, int id)
{
	IGUIComboBox* t = new CGUIComboBox(this, parent ? parent : this,
		id, rectangle);
	t->drop();
	return t;
}

bool CGUIEnvironment::saveGUI(glitch::io::IWriteFile *file, glitch::gui::IGUIElement *start)
{
	if (!file)
	{
				return false;
	}

	io::IXMLWriter* writer = m_fileSystem->createXMLWriter(file);
	if (!writer)
	{
				return false;
	}

	writer->writeXMLHeader();
	writeGUIElement(writer, start ? start : this);
	writer->drop();

	return true;
}

bool CGUIEnvironment::loadGUI(const char *filename, glitch::gui::IGUIElement *parent)
{
	io::IReadFile* read = m_fileSystem->createAndOpenFile(filename);
	if (!read)
	{
		os::Printer::log("Unable to open gui file", filename, ELOGL_3);
				return false;
	}

	bool ret = loadGUI(read, parent);
	read->drop();

		return ret;
}

bool CGUIEnvironment::loadGUI(glitch::io::IReadFile *file, glitch::gui::IGUIElement *parent)
{
	if (!file)
	{
		os::Printer::log("Unable to open GUI file", ELOGL_3);
				return false;
	}

	io::IXMLReader* reader = m_fileSystem->createXMLReader(file);
	if (!reader)
	{
		os::Printer::log("GUI is not a valid XML file", file->getFileName(), ELOGL_3);
				return false;
	}
	
	// read file
	while(reader->read())
	{
		readGUIElement(reader, parent);
	}

	// finish up

	reader->drop(); 
	return true; 
}

void CGUIEnvironment::updateHoveredElement(glitch::core::position2d<int> mousePos)
{
	IGUIElement* lastHovered = m_unk_F8;
	m_unk_100 = mousePos;

	m_unk_F8 = getElementFromPoint(mousePos);

	if (m_unk_F8)
	{
		unsigned int now = os::Timer::getTime ();

		if (m_unk_F8 != this)
			m_unk_F8->grab();

		if (m_unk_F8 != lastHovered)
		{
			SEvent event; 
			event.m_unk_0 = EET_GUI_EVENT;

			if (lastHovered)
			{
				event.m_iguiElement = lastHovered;
				event.m_unk_10 = EGET_ELEMENT_LEFT;
				lastHovered->onEvent(event);
			}

			if ( m_toolTip.Element )
			{
				m_toolTip.Element->remove();
				m_toolTip.Element->drop();
				m_toolTip.Element = 0;
				m_toolTip.LastTime += 500;
			}
			else
			{
				// boost tooltip generation for relaunch
				if ( now - m_toolTip.LastTime < m_toolTip.LastTime )
				{
					m_toolTip.LastTime += 500;
				}
				else
				{
					m_toolTip.LastTime = now;
				}
			}


			event.m_iguiElement = m_unk_F8;
			event.m_unk_10 = EGET_ELEMENT_HOVERED;
			m_unk_F8->onEvent(event);
		}
	}	

	if (lastHovered && lastHovered != this)
		lastHovered->drop();
}

glitch::gui::IGUISkin *CGUIEnvironment::createSkin(glitch::gui::EGUI_SKIN_TYPE type)
{
	IGUISkin* skin = new CGUISkin(type, m_videoDriver);

	IGUIFont* builtinfont = getBuiltInFont();
	IGUIFontBitmap* bitfont = 0;
	if (builtinfont && builtinfont->getType() == EGFT_BITMAP)
		bitfont = (IGUIFontBitmap*)builtinfont;

	IGUISpriteBank* bank = 0;
	skin->setFont(builtinfont);

	if (bitfont)
		bank = bitfont->getSpriteBank();

	skin->setSpriteBank(bank);

	return skin;
}

glitch::gui::IGUIButton *CGUIEnvironment::addButton(const glitch::core::recti &rectangle, glitch::gui::IGUIElement *parent, int id, const wchar_t *text, const wchar_t *tooltiptext)
{
	IGUIButton* button = new CGUIButton(this, parent ? parent : this, id, rectangle);
	if (text)
		button->setText(text);

	if ( tooltiptext )
		button->setToolTipText ( tooltiptext );

	button->drop();
	return button;
}

glitch::gui::IGUIFileOpenDialog *CGUIEnvironment::addFileOpenDialog(const wchar_t *title, bool modal, glitch::gui::IGUIElement *parent, int id)
{
	parent = parent ? parent : this;

	if (modal)
	{
		parent = new CGUIModalScreen(this, parent, -1);
		parent->drop();
	}

	IGUIFileOpenDialog* d = new CGUIFileOpenDialog(title, this, parent, id);

	d->drop();
	return d;
}

glitch::gui::IGUIColorSelectDialog *CGUIEnvironment::addColorSelectDialog(const wchar_t *title, bool modal, glitch::gui::IGUIElement *parent, int id)
{
	parent = parent ? parent : this;

	if (modal)
	{
		parent = new CGUIModalScreen(this, parent, -1);
		parent->drop();
	}

	IGUIColorSelectDialog* d = new CGUIColorSelectDialog( title,
			this, parent, id);

	d->drop();
	return d;
}

glitch::gui::IGUIElement *CGUIEnvironment::addModalScreen(glitch::gui::IGUIElement *parent)
{
	parent = parent ? parent : this;

	IGUIElement *win = new CGUIModalScreen(this, parent, -1);
	win->drop();

	return win;
}

glitch::gui::IGUIStaticText *CGUIEnvironment::addStaticText(const wchar_t *text, const glitch::core::recti &rectangle, bool border, bool wordWrap, glitch::gui::IGUIElement *parent, int id, bool background)
{
	IGUIStaticText* d = new CGUIStaticText(text, border, this,
			parent ? parent : this, id, rectangle, background);

	d->setWordWrap(wordWrap);
	d->drop();

	return d;
}

glitch::gui::IGUIEditBox *CGUIEnvironment::addEditBox(const wchar_t *text, const glitch::core::recti &rectangle, bool border, glitch::gui::IGUIElement *parent, int id)
{
	IGUIEditBox* d = new CGUIEditBox(text, border, this,
			parent ? parent : this, id, rectangle);

	d->drop();
	return d;
}

glitch::gui::IGUISpinBox *CGUIEnvironment::addSpinBox(const wchar_t *text, const glitch::core::recti &rectangle, glitch::gui::IGUIElement *parent, int id)
{
	IGUISpinBox* d = new CGUISpinBox(text, this, parent ? parent : this, id, rectangle);

	d->drop();
	return d;
}

glitch::gui::IGUITabControl *CGUIEnvironment::addTabControl(const glitch::core::recti &rectangle, glitch::gui::IGUIElement *parent, bool fillbackground, bool border, int id)
{
	IGUITabControl* t = new CGUITabControl(this, parent ? parent : this,
		rectangle, fillbackground, border, id);
	t->drop();
	return t;
}

glitch::gui::IGUITab *CGUIEnvironment::addTab(const glitch::core::recti &rectangle, glitch::gui::IGUIElement *parent, int id)
{
	IGUITab* t = new CGUITab(-1, this, parent ? parent : this,
		rectangle, id);
	t->drop();
	return t;
}

void CGUIEnvironment::registerGUIElementFactory(glitch::gui::IGUIElementFactory *factoryToAdd)
{
	if (factoryToAdd)
	{
		factoryToAdd->grab();
		m_unk_D0.push_back(factoryToAdd);
	}
}

glitch::gui::IGUIFont *CGUIEnvironment::getBuiltInFont() const
{
	if (m_unk_DC.empty())
		return 0;

	return m_unk_DC[0].m_unk_4;
}

void CGUIEnvironment::serializeAttributes(glitch::io::IAttributes *out, glitch::io::SAttributeReadWriteOptions *options) const
{
	IGUISkin* skin = getSkin();

	if (skin)
	{
		const EGUI_SKIN_TYPE type = getSkin()->getType();
		out->addEnum("Skin", static_cast<int>(type), GUISkinTypeNames);
		skin->serializeAttributes(out, options);

}
}

void CGUIEnvironment::clear()
{
	// Remove the focus
	if (m_focus)
	{
		m_focus->drop();
		m_focus = 0;
	}

	if (m_unk_F8 && m_unk_F8 != this)
	{
		m_unk_F8->drop();
		m_unk_F8 = 0;
	}

	// get the root's children in case the root changes in future
	const std::list<IGUIElement*, glitch::core::SAllocator<IGUIElement*> >& children = getRootGUIElement()->getChildren();

	while (!children.empty())
		children.back()->remove();
}

bool CGUIEnvironment::saveGUI(const char *filename, glitch::gui::IGUIElement *start)
{
	io::IWriteFile* file = m_fileSystem->createAndWriteFile(filename);
	if (!file)
	{
				return false;
	}

	bool ret = saveGUI(file, start);
	file->drop();
		return ret;
}

glitch::gui::IGUIElement *CGUIEnvironment::getNextElement(bool reverse, bool group)
{
	// start the search at the root of the current tab group
	IGUIElement *startPos = m_focus ? m_focus->getTabGroup() : 0;
	int startOrder = -1;

	// if we're searching for a group
	if (group && startPos)
	{
		startOrder = startPos->getTabOrder();
	}
	else 
	if (!group && m_focus && !m_focus->isTabGroup())
	{
		startOrder = m_focus->getTabOrder();
		if (startOrder == -1)
		{
			// this element is not part of the tab cycle, 
			// but its parent might be...
			IGUIElement *el = m_focus;
			while (el && el->getParent() && startOrder == -1)
			{
				el = el->getParent();
				startOrder = el->getTabOrder();
			}

		}
	}

	if (group || !startPos)
		startPos = this; // start at the root

	// find the element
	IGUIElement *closest = 0;
	IGUIElement *first = 0;
	startPos->getNextElement(startOrder, reverse, group, first, closest);

	if (closest)
		return closest; // we found an element
	else if (first)
		return first; // go to the end or the start
	else if (group)
		return this; // no group found? root group
	else
		return 0;
}

glitch::gui::IGUIElement *CGUIEnvironment::getRootGUIElement()
{
	return this;
}

glitch::gui::IGUIElementFactory *CGUIEnvironment::getDefaultGUIElementFactory() const
{
	return getGUIElementFactory(0);
}

void CGUIEnvironment::setSkin(glitch::gui::IGUISkin *skin)
{
	if (m_skin==skin)
		return;

	if (m_skin)
		m_skin->drop();

	m_skin = skin;

	if (m_skin)
		m_skin->grab();
}

glitch::gui::IGUISkin *CGUIEnvironment::getSkin() const
{
	return m_skin;
}

void CGUIEnvironment::setUserEventReceiver(glitch::IEventReceiver *evr)
{
	m_userEventReceiver = evr;
}

bool CGUIEnvironment::onEvent(const glitch::SEvent &event)
{
	bool ret = false;
	if (m_userEventReceiver
		&& (event.m_unk_0 != EET_MOUSE_INPUT_EVENT)
		&& (event.m_unk_0 != EET_KEY_INPUT_EVENT)
		&& (event.m_unk_0 != EET_GUI_EVENT || event.m_iguiElement != this)) 
	{
		ret = m_userEventReceiver->onEvent(event);
	}

		return ret;
}

glitch::IOSOperator *CGUIEnvironment::getOSOperator() const
{
	return m_osOperator;
}

glitch::video::IVideoDriver *CGUIEnvironment::getVideoDriver() const
{
	return m_videoDriver;
}

bool CGUIEnvironment::hasFocus(glitch::gui::IGUIElement *element) const
{
		return (element == m_focus); 
}

bool CGUIEnvironment::removeFocus(glitch::gui::IGUIElement *element)
{
	if (m_focus && m_focus==element)
	{
		SEvent e;
		e.m_unk_0 = EET_GUI_EVENT;
		e.m_iguiElement = m_focus;
		e.m_cguiModalScreen = 0;
		e.m_unk_10 = EGET_ELEMENT_FOCUS_LOST;
		if (m_focus->onEvent(e))
		{
						return false;
		}
	}
	if (m_focus)
	{
		m_focus->drop();
		m_focus = 0;
	}
	
	return true;
}

glitch::gui::IGUIElement *CGUIEnvironment::getFocus() const
{
	return m_focus;
}

glitch::gui::CGUIImage *CGUIEnvironment::addImage(const glitch::core::recti &rectangle, glitch::gui::IGUIElement *parent, int id, const wchar_t *text)
{
	CGUIImage* img = new CGUIImage(this, parent ? parent : this,
		id, rectangle);

	if (text)
		img->setText(text);

	img->drop();
	return img;
}

glitch::gui::CGUIImage *CGUIEnvironment::addImage(const boost::intrusive_ptr<glitch::video::ITexture> &image, glitch::core::position2d<int> pos, bool useAlphaChannel, glitch::gui::IGUIElement *parent, int id, const wchar_t *text)
{
	core::dimension2d<int> sz(0,0);
	if (image)
		sz = image->getSize();

	CGUIImage* img = new CGUIImage(this, parent ? parent : this,
		id, core::recti(pos, sz));

	if (text)
		img->setText(text);

	if (useAlphaChannel)
		img->setUseAlphaChannel(true);

	if (image)
		img->setImage(image);

	img->drop();
	return img;
}

void CGUIEnvironment::writeGUIElement(glitch::io::IXMLWriter *writer, glitch::gui::IGUIElement *node)
{
	if (!writer || !node )
		return;

	const wchar_t* name = 0;

	// write properties

	io::IAttributes* attr = m_fileSystem->createEmptyAttributes();
	node->serializeAttributes(attr);

	// all gui elements must have at least one attribute
	// if they have nothing then we ignore them.
	if (attr->getAttributeCount() != 0)
	{
		if (node == this)
		{
			name = GLITCH_XML_FORMAT_GUI_ENV;
			writer->writeElement(name, false);
		}
		else
		{
			name = GLITCH_XML_FORMAT_GUI_ELEMENT;
			const core::stringw typeName = core::stringc2stringw(node->getTypeName());
			writer->writeElement(name, false, GLITCH_XML_FORMAT_GUI_ELEMENT_ATTR_TYPE, typeName.c_str());
		}

		writer->writeLineBreak();
		writer->writeLineBreak();

		io::CXMLAttributesWriter attributesWriter(writer, true, 0);
		attributesWriter.write(attr);
		writer->writeLineBreak();
	}

	// write children

	std::list<IGUIElement*, glitch::core::SAllocator<IGUIElement*> >::const_iterator it = node->getChildren().begin();
	for (; it != node->getChildren().end(); ++it)
	{
		if (!(*it)->isSubElement())
			writeGUIElement(writer, (*it));
	}

	// write closing brace if required
	if (attr->getAttributeCount() != 0)
	{
		writer->writeClosingTag(name);
		writer->writeLineBreak();
		writer->writeLineBreak();
	}

	attr->drop();
}

void CGUIEnvironment::readGUIElement(glitch::io::IIrrXMLReader<wchar_t, glitch::IReferenceCounted> *reader, glitch::gui::IGUIElement *parent)
{
	if (!reader)
		return;

	gui::IGUIElement* node = 0;

	io::EXML_NODE nodeType = reader->getNodeType();

	if (nodeType == io::EXN_NONE || nodeType == io::EXN_UNKNOWN || nodeType == io::EXN_ELEMENT_END)
		return;

	if (!parent && !wcscmp(GLITCH_XML_FORMAT_GUI_ENV, reader->getNodeName()))
	{
		node = this; // root
	}
	else if	(!wcscmp(GLITCH_XML_FORMAT_GUI_ELEMENT, reader->getNodeName()))
	{
		// find node type and create it
		core::stringc attrName = core::stringw2stringc(reader->getAttributeValue(GLITCH_XML_FORMAT_GUI_ELEMENT_ATTR_TYPE));

		node = addGUIElement(attrName.c_str(), parent);

		if (!node)
			os::Printer::log("Could not create GUI element of unknown type", attrName.c_str(), ELOGL_1);
	}

	// read attributes

	while(reader->read())
	{
		bool endreached = false;

		switch (reader->getNodeType())
		{
		case io::EXN_ELEMENT_END:
			if (!wcscmp(GLITCH_XML_FORMAT_GUI_ELEMENT,  reader->getNodeName()) ||
				!wcscmp(GLITCH_XML_FORMAT_GUI_ENV, reader->getNodeName()))
			{
				endreached = true;
			}
			break;
		case io::EXN_ELEMENT:
			if (!wcscmp(L"attributes", reader->getNodeName()))
			{
				// read attributes
				io::IAttributes* attr = m_fileSystem->createEmptyAttributes(m_videoDriver);
				io::CXMLAttributesReader attributesReader(reader, true, 0);
				attributesReader.read(attr);

				if (node)
					node->deserializeAttributes(attr);

				attr->drop();
			}
			else
			if (!wcscmp(GLITCH_XML_FORMAT_GUI_ELEMENT, reader->getNodeName()) ||
				!wcscmp(GLITCH_XML_FORMAT_GUI_ENV, reader->getNodeName()))
			{
				readGUIElement(reader, node);
			}
			else
			{
				core::stringc nodeName = core::stringw2stringc(reader->getNodeName());
				os::Printer::log("Found unknown element in glitch GUI file",
								 nodeName.c_str(), ELOGL_1);
			}

			break;
		default:
			break;
		}

		if (endreached)
			break;
	}
}


bool CGUIEnvironment::getTTFont(const char *text, unsigned int value)
{
    return false;
}

bool CGUIEnvironment::getTTFont(glitch::io::IReadFile *readFile, unsigned int value)
{
    return false;
}

bool CGUIEnvironment::removeTTFontFace(const char *text)
{
    return true;
}


bool CGUIEnvironment::removeTTFont(const char *text, unsigned int value)
{
    return true;
}

bool CGUIEnvironment::removeTTFontFace(glitch::io::IReadFile *readFile)
{
    return true;
}

bool CGUIEnvironment::removeTTFont(glitch::io::IReadFile *readFile, unsigned int value)
{
    return true;
}

}}



const boost::intrusive_ptr<glitch::io::IFileSystem> &glitch::gui::CGUIEnvironment::getFileSystem() const
{
    return m_fileSystem;
}

