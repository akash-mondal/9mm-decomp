// Copyright (C) 2002-2008 Nikolaus Gebhardt
// This file is part of the "Irrlicht Engine", version 1.5. It is altered: changed as in the engine of the game.
// For conditions of distribution and use, see copyright notice in irrlicht.h

#include "glitch/gui/CDefaultGUIElementFactory.h"
#include "glitch/gui/IGUIElement.h"
#include "glitch/gui/IGUIEnvironment.h"
#include "glitch/irrEnums.h"
#include "glitch/irrNames.h"
#include "glitch/irrString.h"
#include "glitch/gui/IGUITabControl.h"
#include "glitch/gui/IGUIFileOpenDialog.h"
#include "glitch/gui/CGUIImage.h"
#include "glitch/gui/IGUIListBox.h"
#include "glitch/gui/IGUITab.h"
#include "glitch/gui/IGUIMeshViewer.h"
#include "glitch/gui/IGUITable.h"
#include "glitch/gui/IGUIToolBar.h"
#include "glitch/gui/IGUIStaticText.h"
#include "glitch/gui/IGUIColorSelectDialog.h"
#include "glitch/gui/IGUIComboBox.h"
#include "glitch/gui/IGUIWindow.h"
#include "glitch/gui/IGUICheckBox.h"
#include "glitch/gui/IGUIScrollBar.h"
#include "glitch/gui/IGUIButton.h"
#include "glitch/gui/IGUIEditBox.h"
#include "glitch/gui/IGUIInOutFader.h"
#include "glitch/gui/IGUIContextMenu.h"
#include "glitch/gui/IGUISpinBox.h"
#include "glitch/video/ITexture.h"

namespace glitch { namespace gui {

FORCE_INLINE EGUI_ELEMENT_TYPE CDefaultGUIElementFactory::getTypeFromName(const char * name) const
{
	for ( unsigned int i=0; GUIElementTypeNames[i]; ++i)
		if (!strcmp(name, GUIElementTypeNames[i]) )
			return (EGUI_ELEMENT_TYPE)i;

	return EGUIET_23;
}

glitch::gui::IGUIElement *CDefaultGUIElementFactory::addGUIElement(const char *typeName, glitch::gui::IGUIElement *parent)
{
	return addGUIElement( getTypeFromName(typeName), parent );
}

CDefaultGUIElementFactory::CDefaultGUIElementFactory(glitch::gui::IGUIEnvironment *env)
: Environment(env)
{


	// don't grab the gui environment here to prevent cyclic references
}

glitch::gui::IGUIElement *CDefaultGUIElementFactory::addGUIElement(glitch::gui::EGUI_ELEMENT_TYPE type, glitch::gui::IGUIElement *parent)
{
	switch(type)
	{
		case EGUIET_BUTTON:
			return Environment->addButton(core::recti(0,0,100,100),parent);
		case EGUIET_CHECK_BOX:
			return Environment->addCheckBox(false, core::recti(0,0,100,100), parent);
		case EGUIET_COLOR_SELECT_DIALOG:
			return Environment->addColorSelectDialog(0,true,parent);
		case EGUIET_COMBO_BOX:
			return Environment->addComboBox(core::recti(0,0,100,100),parent);
		case EGUIET_CONTEXT_MENU:
			return Environment->addContextMenu(core::recti(0,0,100,100),parent);
		case EGUIET_MENU:
			return Environment->addMenu(parent);
		case EGUIET_EDIT_BOX:
			return Environment->addEditBox(0,core::recti(0,0,100,100),true, parent);
		case EGUIET_FILE_OPEN_DIALOG:
			return Environment->addFileOpenDialog(0,true,parent);
		case EGUIET_IMAGE:
			return Environment->addImage(0,core::position2d<int>(0,0), true, parent);
		case EGUIET_IN_OUT_FADER:
			return Environment->addInOutFader(0,parent);
		case EGUIET_LIST_BOX:
			return Environment->addListBox(core::recti(0,0,100,100),parent);
		case EGUIET_MESH_VIEWER:
			return Environment->addMeshViewer(core::recti(0,0,100,100),parent);
		case EGUIET_MODAL_SCREEN:
			return Environment->addModalScreen(parent);
		case EGUIET_MESSAGE_BOX:
			return Environment->addMessageBox(0,0,false,0,parent);
		case EGUIET_SCROLL_BAR:
			return Environment->addScrollBar(false,core::recti(0,0,100,100),parent);
		case EGUIET_STATIC_TEXT:
			return Environment->addStaticText(0,core::recti(0,0,100,100),false,true,parent);
		case EGUIET_TAB:
			return Environment->addTab(core::recti(0,0,100,100),parent);
		case EGUIET_TAB_CONTROL:
			return Environment->addTabControl(core::recti(0,0,100,100),parent);
		case EGUIET_TABLE:
			return Environment->addTable(core::recti(0,0,100,100), parent);
		case EGUIET_TOOL_BAR:
			return Environment->addToolBar(parent);
		case EGUIET_WINDOW:
			return Environment->addWindow(core::recti(0,0,100,100),false,0,parent);
		case EGUIET_SPIN_BOX:
			return Environment->addSpinBox(L"0.0", core::recti(0,0,100,100), parent);
		default:
 			return 0;
	}
}

const char *CDefaultGUIElementFactory::getCreateableGUIElementTypeName(glitch::gui::EGUI_ELEMENT_TYPE type) const
{
	// for this factory, type == index

	if (type>=0 && type<static_cast<EGUI_ELEMENT_TYPE>(22))
		return GUIElementTypeNames[type];

	return 0;
}

const char *CDefaultGUIElementFactory::getCreateableGUIElementTypeName(int idx) const
{
	if (idx>=0 && idx<static_cast<EGUI_ELEMENT_TYPE>(22))
		return GUIElementTypeNames[idx];

	return 0;
}

glitch::gui::EGUI_ELEMENT_TYPE CDefaultGUIElementFactory::getCreateableGUIElementType(int idx) const
{
	if (idx>=0 && idx<static_cast<EGUI_ELEMENT_TYPE>(22))
		return (EGUI_ELEMENT_TYPE)idx;

	return EGUIET_23;
}

int CDefaultGUIElementFactory::getCreatableGUIElementTypeCount() const
{
	return static_cast<EGUI_ELEMENT_TYPE>(22);
}

}}
