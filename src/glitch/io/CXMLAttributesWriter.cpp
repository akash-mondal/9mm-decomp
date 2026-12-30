#include "glitch/io/CXMLAttributesWriter.h"
#include "glitch/IReferenceCounted.h"
#include "glitch/io/IXMLWriter.h"
#include "functions.h"
#include "globals.h"

glitch::io::CXMLAttributesWriter::CXMLAttributesWriter(glitch::io::IXMLWriter *xmlWriter, bool enabled, const wchar_t *text)
{
    m_ixmlWriter = xmlWriter;
    m_unk_8 = enabled;
    m_unk_C = text;
    xmlWriter->m_unk_4 = xmlWriter->m_unk_4 + 1;
}

glitch::io::CXMLAttributesWriter::~CXMLAttributesWriter()
{
    reinterpret_cast<glitch::IReferenceCounted *>(m_ixmlWriter)->drop();
}
