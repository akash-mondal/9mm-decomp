// Dungeon Hunter 2 reconstruction: github.com/AdamCelermajer/DH_sc
#include "glitch/core/SAllocator.h"
#include "glitch/io/CXMLAttributesReader.h"
#include "glitch/io/IAttributes.h"
#include "glitch/io/IIrrXMLReader.h"
#include <string>

namespace glitch { namespace io {

bool CXMLAttributesReader::read(IAttributes *attributes)
{
    typedef std::basic_string<wchar_t, std::char_traits<wchar_t>, core::SAllocator<wchar_t> > StringW;
    attributes->clear();
    StringW root(L"attributes");
    if (m_unk_C != 0) {
        root = m_unk_C;
    }
    if (m_unk_8 && !(root == m_unk_4->getNodeName())) {
        return false;
    }
    while (m_unk_4->read()) {
        switch (m_unk_4->getNodeType()) {
        case 1:
            readAttributeFromXML(attributes);
            break;
        case 2: {
            StringW closing(m_unk_4->getNodeName());
            if (root == closing) {
                return true;
            }
            if (closing == L"group") {
                attributes->pop();
            }
            break;
        }
        default:
            break;
        }
    }
    return true;
}

}} // namespace glitch::io
