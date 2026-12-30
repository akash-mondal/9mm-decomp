#include "glitch/io/CXMLAttributesReader.h"
#include "glitch/IReferenceCounted.h"
#include "functions.h"
#include "globals.h"

glitch::io::CXMLAttributesReader::~CXMLAttributesReader()
{
    reinterpret_cast<glitch::IReferenceCounted *>(m_unk_4)->drop();
}
