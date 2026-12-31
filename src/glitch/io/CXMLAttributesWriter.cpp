// Dungeon Hunter 2 reconstruction: github.com/AdamCelermajer/DH_sc
#include "glitch/io/CXMLAttributesWriter.h"
#include "glitch/core/SScopedProcessArray.h"
#include "functions.h"
#include "glitch/io/IAttributes.h"
#include "glitch/io/IXMLWriter.h"
#include <cstdio>
#include <cwchar>

namespace glitch {

namespace core {

stringw int2stringw(int value)
{
    const int LENGTH = 16;
    SScopedProcessArray<wchar_t> text(LENGTH + 1);
    swprintf(text.get(), LENGTH, L"%d", value);
    return stringw(text.get());
}

}

namespace io {

CXMLAttributesWriter::CXMLAttributesWriter(IXMLWriter *xmlWriter, bool enabled, const wchar_t *text)
{
    m_ixmlWriter = xmlWriter;
    m_unk_8 = enabled;
    m_unk_C = text;
    xmlWriter->grab();
}

CXMLAttributesWriter::~CXMLAttributesWriter()
{
    m_ixmlWriter->drop();
}

void CXMLAttributesWriter::writeGroup(IAttributes *attributes)
{
    if (!attributes->getGroupName().empty()) {
        core::stringw groupName = core::stringc2stringw(attributes->getGroupName());
        m_ixmlWriter->writeElement(L"group", false, L"n", groupName.c_str(), 0, 0, 0, 0, 0, 0, 0, 0);
        m_ixmlWriter->writeLineBreak();
    }

    for (unsigned int index = 0; index < attributes->getAttributeCount(); ++index) {
        if (attributes->getAttributeType(index) == 22) {
            std::vector<core::stringw, core::SAllocator<core::stringw> > array = attributes->getArray(index);
            std::vector<core::stringw, core::SAllocator<core::stringw> > names;
            std::vector<core::stringw, core::SAllocator<core::stringw> > values;
            names.push_back(core::stringw(L"n"));
            values.push_back(core::stringc2stringw(attributes->getAttributeName(index)));
            names.push_back(core::stringw(L"c"));
            values.push_back(core::int2stringw(static_cast<int>(array.size())));
            const core::stringw prefix(L"value");
            for (unsigned int i = 0; i < array.size(); ++i) {
                names.push_back(prefix + core::int2stringw(static_cast<int>(i)));
                values.push_back(array[i]);
            }
            m_ixmlWriter->writeElement(attributes->getAttributeTypeString(index), true, names, values);
        } else {
            const wchar_t *typeString = attributes->getAttributeTypeString(index);
            const core::stringw attributeName = core::stringc2stringw(attributes->getAttributeName(index));
            const core::stringw text = attributes->getStringW(index);
            m_ixmlWriter->writeElement(typeString, true, L"n", attributeName.c_str(), L"value", text.c_str(), 0, 0, 0, 0, 0, 0);
        }
        m_ixmlWriter->writeLineBreak();
    }

    for (int child = 0; child < attributes->getGroupsCount(); ++child) {
        attributes->setGroup(child);
        writeGroup(attributes);
        attributes->pop();
    }

    if (!attributes->getGroupName().empty()) {
        m_ixmlWriter->writeClosingTag(L"group");
        m_ixmlWriter->writeLineBreak();
    }
}

bool CXMLAttributesWriter::write(IAttributes *attributes)
{
    if (m_unk_8)
        m_ixmlWriter->writeXMLHeader();
    core::stringw root(L"attributes");
    if (m_unk_C)
        root = m_unk_C;
    m_ixmlWriter->writeElement(root.c_str(), false, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
    m_ixmlWriter->writeLineBreak();
    writeGroup(attributes);
    m_ixmlWriter->writeClosingTag(root.c_str());
    m_ixmlWriter->writeLineBreak();
    return true;
}

}

}
