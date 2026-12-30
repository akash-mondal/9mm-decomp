#include "glitch/gui/CGUIFileOpenDialog.h"
#include "functions.h"
#include "globals.h"

wchar_t *glitch::gui::CGUIFileOpenDialog::getFileName() const
{
    return const_cast<wchar_t *>(m_fileName.c_str());
}
