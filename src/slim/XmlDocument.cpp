#include "slim/XmlDocument.h"

namespace slim {

XmlDocument::XmlDocument()
    : XmlNode(NODE_TYPE_0, 0)
{
}

bool XmlDocument::findLabel(const char *&input, unsigned long length,
                            const char *&label, unsigned long &labelLength)
{
    const char *open = static_cast<const char *>(memchr(input, '<', length));
    if (!open)
        return false;

    label = open + 1;
    length -= static_cast<unsigned long>(label - input);
    if (length > 6 && open[1] == '!' && open[2] == '-' && open[3] == '-')
    {
        length -= 5;
        const char *search = open + 4;
        for (;;)
        {
            const char *dash = static_cast<const char *>(memchr(search, '-', length));
            if (!dash)
                return false;

            if (dash[1] == '-' && dash[2] == '>')
            {
                labelLength = static_cast<unsigned long>((dash - label) + 2);
                input = dash + 3;
                return true;
            }

            length -= static_cast<unsigned long>(dash - search) + 1;
            search = dash + 1;
        }
    }

    const char *close = static_cast<const char *>(memchr(label, '>', length));
    if (!close)
        return false;

    labelLength = static_cast<unsigned long>(close - label);
    input = close + 1;
    return labelLength != 0;
}

void XmlDocument::parseLabel(XmlNode *node, const char *text, unsigned long length)
{
    const char *scan = text;
    while (*scan != ' ' && *scan != '/' && *scan != '>')
        ++scan;

    node->m_unk_0.assign(text, static_cast<unsigned long>(scan - text));
    if (*scan != ' ')
        return;

    const char *end = text + length;
    while (scan < end)
    {
        while (*scan == ' ')
            ++scan;

        const char *name = scan;
        while (*scan != ' ' && *scan != '=' && *scan != '/' && *scan != '>')
            ++scan;

        const char *quote = static_cast<const char *>(memchr(scan, '"', end - scan));
        if (!quote)
            return;

        const char *value = quote + 1;
        const char *valueEnd = static_cast<const char *>(memchr(value, '"', end - value));
        if (!valueEnd)
            return;

        std::string *attribute = node->addAttribute(0, 0);
        attribute[0].assign(name, static_cast<unsigned long>(scan - name));
        attribute[1].assign(value, static_cast<unsigned long>(valueEnd - value));
        scan = valueEnd + 1;
    }
}

bool XmlDocument::loadFromMemory(const char *data, unsigned long length)
{
    clearChild();
    if (length <= 2)
        return false;

    if ((data[0] == '\xfe' && data[1] == '\xff') ||
        (data[0] == '\xff' && data[1] == '\xfe') ||
        (data[0] == '\xef' && data[1] == '\xbb' && data[2] == '\xbf'))
    {
        return false;
    }

    return parse(data, length);
}

}
