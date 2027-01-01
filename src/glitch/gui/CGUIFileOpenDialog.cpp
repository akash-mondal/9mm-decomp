#include "glitch/ps/PSConstants.h"
#include "glitch/gui/CGUIFileOpenDialog.h"
#include "glitch/io/IFileSystem.h"
#include "glitch/gui/IGUIElement.h"
#include "glitch/gui/IGUIEnvironment.h"
#include "glitch/gui/IGUIFileOpenDialog.h"
#include "glitch/gui/IGUIFont.h"
#include "glitch/gui/IGUISkin.h"
#include "glitch/gui/IGUISpriteBank.h"
#include "glitch/video/SColor.h"
#include "glitch/SEvent.h"
#include "glitch/irrEnums.h"
#include "glitch/irrNames.h"
#include "glitch/irrString.h"
#include "glitch/gui/IGUIButton.h"
#include "glitch/gui/IGUIListBox.h"
#include "glitch/io/IFileList.h"
#include "glitch/gui/IGUIStaticText.h"

namespace glitch {
namespace core {
glitch::core::stringw stringc2stringw(const glitch::core::stringc &);
}
}
namespace glitch {
namespace core {
glitch::core::stringw stringc2stringw(const char *);
}
}
namespace glitch {
namespace gui {
const int FOD_WIDTH = 350;
}
}
namespace glitch {
namespace gui {
const int FOD_HEIGHT = 250;
}
}

namespace glitch {
namespace gui {
HEADER_INLINE IGUIFileOpenDialog::~IGUIFileOpenDialog()
{
}
}
}

namespace glitch {
namespace gui {
HEADER_INLINE IGUIFileOpenDialog::IGUIFileOpenDialog(IGUIEnvironment *environment, IGUIElement *parent, int id, core::recti rectangle)
	: IGUIElement(EGUIET_FILE_OPEN_DIALOG, environment, parent, id, rectangle)
{
}
}
}

namespace glitch {
namespace gui {
CGUIFileOpenDialog::~CGUIFileOpenDialog()
{
	if (m_unk_CC)
		m_unk_CC->drop();

	if (m_unk_D0)
		m_unk_D0->drop();

	if (m_unk_D4)
		m_unk_D4->drop();

	if (m_cguiListBox)
		m_cguiListBox->drop();

	if (m_cguiStaticText)
		m_cguiStaticText->drop();


	if (m_fileList)
		m_fileList->drop();
}
}
}

namespace glitch {
namespace gui {
CGUIFileOpenDialog::CGUIFileOpenDialog(const wchar_t *title, glitch::gui::IGUIEnvironment *environment, glitch::gui::IGUIElement *parent, int id)
: IGUIFileOpenDialog(environment, parent, id,
		core::recti((parent->getAbsolutePosition().getWidth()-FOD_WIDTH)/2,
					(parent->getAbsolutePosition().getHeight()-FOD_HEIGHT)/2,
					(parent->getAbsolutePosition().getWidth()-FOD_WIDTH)/2+FOD_WIDTH,
					(parent->getAbsolutePosition().getHeight()-FOD_HEIGHT)/2+FOD_HEIGHT)),
	m_unk_C8(false), m_cguiStaticText(0), m_fileList(0)
{

	m_text = title;

	IGUISkin* skin = m_cguiEnvironment->getSkin();
	IGUISpriteBank* sprites = 0;
	video::SColor color(255,255,255,255);
	if (skin)
	{
		sprites = skin->getSpriteBank();
		color = skin->getColor(EGUIDC_WINDOW_SYMBOL);
	}

	int buttonw = environment->getSkin()->getSize(EGUIDS_WINDOW_BUTTON_WIDTH);
	int posx = m_unk_14.getWidth() - buttonw - 4;

	m_unk_CC = m_cguiEnvironment->addButton(core::recti(posx, 3, posx + buttonw, 3 + buttonw), this, -1,
		L"", skin ? skin->getDefaultText(EGUIDT_WINDOW_BUTTON_CLOSE) : L"Close");
	m_unk_CC->setSubElement(true);
	m_unk_CC->setTabStop(false);
	if (sprites)
	{
		m_unk_CC->setSpriteBank(sprites);
		m_unk_CC->setSprite(EGUIBS_0, skin->getIcon(EGUIDI_WINDOW_CLOSE), color);
		m_unk_CC->setSprite(static_cast<EGUI_BUTTON_STATE>(1), skin->getIcon(EGUIDI_WINDOW_CLOSE), color);
	}
	m_unk_CC->setAlignment(EGUIA_LOWER_RIGHT, EGUIA_LOWER_RIGHT, EGUIA_UPPER_LEFT, EGUIA_UPPER_LEFT);
	m_unk_CC->grab();

	m_unk_D0 = m_cguiEnvironment->addButton(
		core::recti(m_unk_14.getWidth()-80, 30, m_unk_14.getWidth()-10, 50),
		this, -1, skin ? skin->getDefaultText(EGUIDT_MESSAGE_BOX_OKAY) : L"OK");
	m_unk_D0->setSubElement(true);
	m_unk_D0->setAlignment(EGUIA_LOWER_RIGHT, EGUIA_LOWER_RIGHT, EGUIA_UPPER_LEFT, EGUIA_UPPER_LEFT);
	m_unk_D0->grab();

	m_unk_D4 = m_cguiEnvironment->addButton(
		core::recti(m_unk_14.getWidth()-80, 55, m_unk_14.getWidth()-10, 75),
		this, -1, skin ? skin->getDefaultText(EGUIDT_MESSAGE_BOX_CANCEL) : L"Cancel");
	m_unk_D4->setSubElement(true);
	m_unk_D4->setAlignment(EGUIA_LOWER_RIGHT, EGUIA_LOWER_RIGHT, EGUIA_UPPER_LEFT, EGUIA_UPPER_LEFT);
	m_unk_D4->grab();

	m_cguiListBox = m_cguiEnvironment->addListBox(core::recti(10, 55, m_unk_14.getWidth()-90, 230), this, -1, true);
	m_cguiListBox->setSubElement(true);
	m_cguiListBox->setAlignment(EGUIA_UPPER_LEFT, EGUIA_LOWER_RIGHT, EGUIA_UPPER_LEFT, EGUIA_LOWER_RIGHT);
	m_cguiListBox->grab();

	m_cguiStaticText = m_cguiEnvironment->addStaticText(0, core::recti(10, 30, m_unk_14.getWidth()-90, 50), true, false, this);
	m_cguiStaticText->setSubElement(true);
	m_cguiStaticText->setAlignment(EGUIA_UPPER_LEFT, EGUIA_LOWER_RIGHT, EGUIA_UPPER_LEFT, EGUIA_UPPER_LEFT);
	m_cguiStaticText->grab();

	m_fileSystem = m_cguiEnvironment->getFileSystem();


	setTabGroup(true);

	fillListBox();
}
}
}

namespace glitch {
namespace gui {
void CGUIFileOpenDialog::fillListBox()
{
	IGUISkin *skin = m_cguiEnvironment->getSkin();

	if (!m_fileSystem || !m_cguiListBox || !skin)
		return;

	if (m_fileList)
		m_fileList->drop();

	m_cguiListBox->clear();

	m_fileList = reinterpret_cast<io::IFileList *>(m_fileSystem->createFileList());
	core::stringw s;

	for (unsigned int i=0; i<m_fileList->getFileCount(); ++i)
	{
		s = core::stringc2stringw(m_fileList->getFileName(i));
		m_cguiListBox->addItem(s.c_str(), skin->getIcon(m_fileList->isDirectory(i) ? EGUIDI_DIRECTORY : EGUIDI_FILE));
	}

	if (m_cguiStaticText)
	{
		s = core::stringc2stringw(m_fileSystem->getWorkingDirectory());
		m_cguiStaticText->setText(s.c_str());
	}
}
}
}

namespace glitch {
namespace gui {
void CGUIFileOpenDialog::draw()
{
	if (!m_visible)
		return;

	IGUISkin* skin = m_cguiEnvironment->getSkin();

	core::recti rect = m_unk_24;

	rect = skin->draw3DWindowBackground(this, true, skin->getColor(EGUIDC_ACTIVE_BORDER),
		rect, &m_unk_34);

	if (m_text.size())
	{
		rect.UpperLeftCorner.X += 2;
		rect.LowerRightCorner.X -= skin->getSize(EGUIDS_WINDOW_BUTTON_WIDTH) + 5;

		IGUIFont* font = skin->getFont(EGDF_WINDOW);
		if (font)
			font->draw(m_text.c_str(), rect,
					skin->getColor(EGUIDC_ACTIVE_CAPTION),
					false, true, &m_unk_34);
	}

	IGUIElement::draw();
}
}
}

namespace glitch {
namespace gui {
const wchar_t *CGUIFileOpenDialog::getFileName() const
{
	return m_fileName.c_str();
}
}
}

namespace glitch {
namespace gui {
FORCE_INLINE void CGUIFileOpenDialog::sendSelectedEvent()
{
	SEvent event;
	event.m_unk_0 = EET_GUI_EVENT;
	event.m_iguiElement = this;
	event.m_cguiModalScreen = 0;
	event.m_unk_10 = EGET_FILE_SELECTED;
	m_iguiElement->onEvent(event);
}
}
}

namespace glitch {
namespace gui {
FORCE_INLINE void CGUIFileOpenDialog::sendCancelEvent()
{
	SEvent event;
	event.m_unk_0 = EET_GUI_EVENT;
	event.m_iguiElement = this;
	event.m_cguiModalScreen = 0;
	event.m_unk_10 = EGET_FILE_CHOOSE_DIALOG_CANCELLED;
	m_iguiElement->onEvent(event);
}
}
}

namespace glitch {
namespace gui {
bool CGUIFileOpenDialog::onEvent(const glitch::SEvent &event)
{
	if (m_enabled)
	{
		switch(event.m_unk_0)
		{
		case EET_GUI_EVENT:
			switch(event.m_unk_10)
			{
			case EGET_ELEMENT_FOCUS_LOST:
				m_unk_C8 = false;
				break;
			case EGET_BUTTON_CLICKED:
				if (event.m_iguiElement == m_unk_CC ||
					event.m_iguiElement == m_unk_D4)
				{
					sendCancelEvent();
					remove();
					return true;
				}
				else
				if (event.m_iguiElement == m_unk_D0 && m_fileName != L"")
				{
					sendSelectedEvent();
					remove();
					return true;
				}
				break;

			case EGET_LISTBOX_CHANGED:
				{
					int selected = m_cguiListBox->getSelected();
					if (m_fileList && m_fileSystem)
					{
						if (m_fileList->isDirectory(selected))
							m_fileName = L"";
						else
							m_fileName = core::stringc2stringw(m_fileList->getFullFileName(selected));
					}
				}
				break;

			case EGET_LISTBOX_SELECTED_AGAIN:
				{
					const int selected = m_cguiListBox->getSelected();
					if (m_fileList && m_fileSystem)
					{
						if (m_fileList->isDirectory(selected))
						{
							m_fileSystem->changeWorkingDirectoryTo(m_fileList->getFileName(selected));
							fillListBox();
							m_fileName = L"";
						}
						else
						{
							m_fileName = core::stringc2stringw(m_fileList->getFullFileName(selected));
							return true;
						}
					}
				}
				break;
			default:
				break;
			}
			break;
		case EET_MOUSE_INPUT_EVENT:
			switch(static_cast<int>(event.m_mouseEvent))
			{
			case EMIE_MOUSE_WHEEL:
				return m_cguiListBox->onEvent(event);
			case EMIE_LMOUSE_PRESSED_DOWN:
				m_unk_BC.X = event.m_mouseX;
				m_unk_BC.Y = event.m_mouseY;
				m_unk_C8 = true;
				m_cguiEnvironment->setFocus(this);
				return true;
			case EMIE_LMOUSE_LEFT_UP:
				m_unk_C8 = false;
				return true;
			case EMIE_MOUSE_MOVED:
				if (m_unk_C8)
				{
					// gui window should not be dragged outside its parent
					if (m_iguiElement)
						if (event.m_mouseX < m_iguiElement->getAbsolutePosition().UpperLeftCorner.X +1 ||
							event.m_mouseY < m_iguiElement->getAbsolutePosition().UpperLeftCorner.Y +1 ||
							event.m_mouseX > m_iguiElement->getAbsolutePosition().LowerRightCorner.X -1 ||
							event.m_mouseY > m_iguiElement->getAbsolutePosition().LowerRightCorner.Y -1)

							return true;

					move(core::position2d<int>(event.m_mouseX - m_unk_BC.X, event.m_mouseY - m_unk_BC.Y));
					m_unk_BC.X = event.m_mouseX;
					m_unk_BC.Y = event.m_mouseY;
					return true;
				}
				break;
			default:
				break;
			}
		default:
			break;
		}
	}

	return IGUIElement::onEvent(event);
}
}
}
