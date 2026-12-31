// Dungeon Hunter 2 reconstruction: github.com/AdamCelermajer/DH_sc
#include "glitch/io/CXMLAttributesReader.h"
#include "functions.h"
#include "glitch/io/IAttributes.h"
#include "glitch/io/IIrrXMLReader.h"

namespace glitch {

namespace core {
stringw int2stringw(int value);
}

namespace io {

CXMLAttributesReader::CXMLAttributesReader(IIrrXMLReader<wchar_t, IReferenceCounted> *reader, bool readHeader, const wchar_t *name)
    : m_unk_4(reader), m_unk_8(readHeader), m_unk_C(name)
{
    reader->grab();
}

CXMLAttributesReader::~CXMLAttributesReader()
{
    m_unk_4->drop();
}

void CXMLAttributesReader::readAttributeFromXML(IAttributes *attributes)
{
    const core::stringw tag(m_unk_4->getNodeName());
    const core::stringc attributeName = core::stringw2stringc(m_unk_4->getAttributeValue(L"n"));
    const char *const nameText = attributeName.c_str();

    if (tag == L"group") {
        attributes->push(nameText);
    } else if (tag == L"enum") {
        const core::stringc literal = core::stringw2stringc(m_unk_4->getAttributeValue(L"value"));
        attributes->addEnum(nameText, literal.c_str(), 0, false);
    } else if (tag == L"color") {
        attributes->addStringAsColor(nameText, m_unk_4->getAttributeValue(L"value"), false);
    } else if (tag == L"colorf") {
        attributes->addStringAsColorf(nameText, m_unk_4->getAttributeValue(L"value"), false);
    } else if (tag == L"float") {
        attributes->addStringAsFloat(nameText, m_unk_4->getAttributeValue(L"value"), false);
    } else if (tag == L"int") {
        attributes->addStringAsInt(nameText, m_unk_4->getAttributeValue(L"value"), false);
    } else if (tag == L"bool") {
        attributes->addStringAsBool(nameText, m_unk_4->getAttributeValue(L"value"), false);
    } else if (tag == L"string") {
        const core::stringc text = core::stringw2stringc(m_unk_4->getAttributeValue(L"value"));
        attributes->addString(nameText, text.c_str(), false);
    } else if (tag == L"texture") {
        attributes->addStringAsTexture(nameText, m_unk_4->getAttributeValue(L"value"), false);
    } else if (tag == L"vector3d") {
        attributes->addStringAsVector3d(nameText, m_unk_4->getAttributeValue(L"value"), false);
    } else if (tag == L"vector4d") {
        attributes->addStringAsVector4d(nameText, m_unk_4->getAttributeValue(L"value"), false);
    } else if (tag == L"position") {
        attributes->addStringAsPosition2d(nameText, m_unk_4->getAttributeValue(L"value"), false);
    } else if (tag == L"rect") {
        attributes->addStringAsRect(nameText, m_unk_4->getAttributeValue(L"value"), false);
    } else if (tag == L"matrix") {
        attributes->addStringAsMatrix(nameText, m_unk_4->getAttributeValue(L"value"), false);
    } else if (tag == L"quaternion") {
        attributes->addStringAsQuaternion(nameText, m_unk_4->getAttributeValue(L"value"), false);
    } else if (tag == L"box3d") {
        attributes->addStringAsBox3d(nameText, m_unk_4->getAttributeValue(L"value"), false);
    } else if (tag == L"plane") {
        attributes->addStringAsPlane3d(nameText, m_unk_4->getAttributeValue(L"value"), false);
    } else if (tag == L"triangle") {
        attributes->addStringAsTriangle3d(nameText, m_unk_4->getAttributeValue(L"value"), false);
    } else if (tag == L"line2d") {
        attributes->addStringAsLine2d(nameText, m_unk_4->getAttributeValue(L"value"), false);
    } else if (tag == L"line3d") {
        attributes->addStringAsLine3d(nameText, m_unk_4->getAttributeValue(L"value"), false);
    } else if (tag == L"stringwarray") {
        std::vector<core::stringw, core::SAllocator<core::stringw> > values;
        const int count = m_unk_4->getAttributeValueAsInt(L"c");
        const core::stringw prefix(L"value");
        for (int i = 0; i < count; ++i) {
            const core::stringw key = prefix + core::int2stringw(i);
            values.push_back(core::stringw(m_unk_4->getAttributeValue(key.c_str())));
        }
        attributes->addArray(nameText, values, false);
    } else {
        (void)(tag == L"binary");
    }
}

bool CXMLAttributesReader::read(IAttributes *attributes)
{
    attributes->clear();
    core::stringw root(L"attributes");
    if (m_unk_C)
        root = m_unk_C;

    bool inAttributes = !m_unk_8;
    if (m_unk_8) {
        while (m_unk_4->read()) {
            if (m_unk_4->getNodeType() == EXN_ELEMENT && root == m_unk_4->getNodeName()) {
                inAttributes = true;
                break;
            }
        }
    }
    if (!inAttributes)
        return true;

    while (m_unk_4->read()) {
        EXML_NODE nodeType = m_unk_4->getNodeType();
        if (nodeType == EXN_ELEMENT) {
            readAttributeFromXML(attributes);
        } else if (nodeType == EXN_ELEMENT_END) {
            const core::stringw endTag(m_unk_4->getNodeName());
            if (endTag == L"group")
                attributes->pop();
            else if (endTag == root)
                return true;
        }
    }
    return true;
}

}

}
