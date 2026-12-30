#include "slim/XmlDocument.h"

namespace slim {

bool XmlDocument::findLabel(const char *&input, unsigned long length,
                            const char *&label, unsigned long &labelLength)
{
    const char *open = static_cast<const char *>(memchr(input, '<', length));
    if (!open)
        return false;

    label = open + 1;
    unsigned long remaining = length - (label - input);
    if (remaining > 6 &&
        open[1] == '!' && label[1] == '-' && label[2] == '-')
    {
        const char *search = open + 4;
        remaining -= 5;
        for (;;)
        {
            const char *dash = static_cast<const char *>(memchr(search, '-', remaining));
            if (!dash)
                return false;

            const char *next = dash + 1;
            if (dash[1] == '-' && dash[2] == '>')
            {
                labelLength = static_cast<unsigned long>((dash - label) + 2);
                input = dash + 3;
                return true;
            }

            remaining += (search - dash) - 1;
            search = next;
        }
    }

    const char *close = static_cast<const char *>(memchr(label, '>', remaining));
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
    if (length > 2)
    {
        bool isUnicode = false;
        if (data[0] == '\xfe')
        {
            if (data[1] == '\xff')
                isUnicode = true;
        }
        else if (data[0] == '\xff')
        {
            if (data[1] == '\xfe')
                isUnicode = true;
        }
        else if (data[0] == '\xef' && data[1] == '\xbb')
        {
            if (data[2] == '\xbf')
                isUnicode = true;
        }

        if (!isUnicode)
            return parse(data, length);
    }

    return false;
}

}
