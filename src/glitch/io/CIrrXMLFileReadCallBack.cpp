#include "glitch/io/CIrrXMLFileReadCallBack.h"
#include "functions.h"
#include "globals.h"

void glitch::io::CIrrXMLFileReadCallBack::read(void *data, int value)
{
    m_readFile->read(data, value);
}

glitch::io::CIrrXMLFileReadCallBack::~CIrrXMLFileReadCallBack()
{
    m_readFile->drop();
}

void glitch::io::CIrrXMLFileReadCallBack::getSize() const
{
    m_readFile->getSize();
}
