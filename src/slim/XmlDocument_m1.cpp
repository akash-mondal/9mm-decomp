#include "slim/XmlDocument.h"
#include "slim/XmlNode.h"

extern "C" void __assert_rtn(const char *, const char *, int, const char *);

namespace slim {

bool XmlDocument::parse(const char *input, unsigned long size)
{
    const char *cursor = input;
    const char *end = input + size;
    const char *label = NULL;
    unsigned long labelLength = 0;
    XmlNode *currentNode = this;
    int depth = 0;

    static const char *const kSourceFile =
        "extern/GLXPlayer/platform/macosx/libGLXPlayer/../../../src/Online/3rdParty/XMLParser/SlimXml.cpp";

    while (cursor < end) {
        if (depth < 0) {
            __assert_rtn("parse", kSourceFile, 462, "depth >= 0");
        }
        if (!currentNode) {
            __assert_rtn("parse", kSourceFile, 463, "currentNode != NULL");
        }

        const char *textStart = cursor;
        unsigned long remaining = static_cast<unsigned long>(end - textStart);
        if (!findLabel(cursor, remaining, label, labelLength)) {
            break;
        }

        if (label[0] == '/') {
            if (depth == 0) {
                return false;
            }
            if (currentNode->m_unk_8 == static_cast<NodeType>(1) &&
                currentNode->m_unk_18.empty()) {
                currentNode->m_unk_4.assign(
                    textStart, static_cast<unsigned long>((label - textStart) - 1));
            }
            currentNode = currentNode->m_xmlNode;
            --depth;
        } else if (label[0] == '?') {
            continue;
        } else if (label[0] == '!') {
            if (labelLength <= 4) {
                return false;
            }
            XmlNode *comment =
                currentNode->addChild(NULL, static_cast<NodeType>(2));
            comment->m_unk_0.assign(label + 3, labelLength - 5);
        } else {
            XmlNode *child =
                currentNode->addChild(NULL, static_cast<NodeType>(1));
            parseLabel(child, label, labelLength);
            if (label[labelLength - 1] != '/') {
                ++depth;
                currentNode = child;
            }
        }
    }

    if (depth != 0) {
        return false;
    }
    if (currentNode != this) {
        __assert_rtn("parse", kSourceFile, 516, "currentNode == this");
    }
    return true;
}

}
