#include "glitch/gui/CGUIMeshViewer.h"
#include "glitch/scene/IAnimatedMesh.h"
#include "functions.h"
#include "globals.h"

boost::intrusive_ptr<glitch::scene::IAnimatedMesh> glitch::gui::CGUIMeshViewer::getMesh() const
{
    glitch::scene::IAnimatedMesh *animatedMesh = m_mesh.get();
    return animatedMesh;
}

glitch::gui::CGUIMeshViewer::~CGUIMeshViewer()
{
}
