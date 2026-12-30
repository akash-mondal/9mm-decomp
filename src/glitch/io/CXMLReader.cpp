// The XML parser of glitch::io.
// It follows CXMLReaderImpl.h and CXMLReader.cpp of the Irrlicht Engine 1.5 (zlib licence).
#include "glitch/io/CXMLReaderImpl.h"
#include "glitch/io/CIrrXMLFileReadCallBack.h"
#include "functions.h"
#include <cstdlib>

#define READER(...) template<typename T0, typename T1> __VA_ARGS__ CXMLReaderImpl<T0, T1>
#define STRING std::basic_string<T0, std::char_traits<T0>, core::SAllocator<T0> >

namespace glitch { namespace io {

namespace {

inline core::stringc toNarrow(const char *text) { return core::stringc(text); }
inline core::stringc toNarrow(const wchar_t *text) { return core::stringw2stringc(text); }

template<typename T> inline bool isWhiteSpace(T c)
{
    return c == ' ' || c == '\t' || c == '\n' || c == '\r';
}

inline bool isLittleEndian(ETEXT_FORMAT format)
{
    return format == ETF_ASCII || format == ETF_UTF8 || format == ETF_UTF16_LE || format == ETF_UTF32_LE;
}

template<typename T> inline void convertToLittleEndian(T *text)
{
    if (sizeof(T) == 4) {
        while (*text) {
            *text = ((*text & 0xff000000) >> 24) | ((*text & 0x00ff0000) >> 8) | ((*text & 0x0000ff00) << 8) | ((*text & 0x000000ff) << 24);
            ++text;
        }
    } else {
        while (*text) {
            *text = (*text >> 8) | (*text << 8);
            ++text;
        }
    }
}

}

READER()::CXMLReaderImpl(IFileReadCallBack *callback, bool deleteCallback)
    : m_unk_8(0), m_unk_C(0), m_unk_10(0), m_unk_14(0), m_nodeType(EXN_NONE), m_sourceFormat(ETF_ASCII), m_parserFormat(ETF_ASCII)
{
    if (!callback)
        return;
    switch (sizeof(T0)) {
    case 1: m_parserFormat = ETF_UTF8; break;
    case 2: m_parserFormat = ETF_UTF16_LE; break;
    case 4: m_parserFormat = ETF_UTF32_LE; break;
    default: m_parserFormat = ETF_ASCII;
    }
    readFile(callback);
    if (deleteCallback)
        delete callback;
    createSpecialCharacterList();
    m_unk_C = m_unk_10;
}

READER()::~CXMLReaderImpl()
{
    delete[] m_unk_8;
}

READER(bool)::read()
{
    if (isEmptyElement()) { // <node/> is reported as a node with an end
        m_nodeType = EXN_ELEMENT_END;
        m_isEmptyElement = false;
        m_unk_3C.clear();
        return true;
    }
    if (m_unk_C && static_cast<unsigned int>(m_unk_C - m_unk_10) < m_unk_14 - 1 && *m_unk_C != 0)
        return parseCurrentNode();
    return false;
}

READER(bool)::readToNextElement()
{
    while (this->read()) {
        if (this->getNodeType() == EXN_ELEMENT)
            return true;
    }
    return false;
}

READER(EXML_NODE)::getNodeType() const
{
    return m_nodeType;
}

READER(unsigned int)::getAttributeCount() const
{
    return m_unk_3C.size();
}

READER(const T0 *)::getAttributeName(int index) const
{
    if (static_cast<unsigned int>(index) >= m_unk_3C.size())
        return 0;
    return m_unk_3C[index].m_unk_0.c_str();
}

READER(const T0 *)::getAttributeValue(int index) const
{
    if (static_cast<unsigned int>(index) >= m_unk_3C.size())
        return 0;
    return m_unk_3C[index].m_unk_4.c_str();
}

READER(const T0 *)::getAttributeValue(const T0 *name) const
{
    const SAttribute *attribute = getAttributeByName(name);
    if (!attribute)
        return 0;
    return attribute->m_unk_4.c_str();
}

READER(const T0 *)::getAttributeValueSafe(const T0 *name) const
{
    const SAttribute *attribute = getAttributeByName(name);
    if (!attribute)
        return m_unk_28.c_str();
    return attribute->m_unk_4.c_str();
}

READER(int)::getAttributeValueAsInt(const T0 *name) const
{
    return static_cast<int>(this->getAttributeValueAsFloat(name));
}

READER(int)::getAttributeValueAsInt(int index) const
{
    return static_cast<int>(this->getAttributeValueAsFloat(index));
}

READER(float)::getAttributeValueAsFloat(const T0 *name) const
{
    const SAttribute *attribute = getAttributeByName(name);
    if (!attribute)
        return 0;
    core::stringc text = toNarrow(attribute->m_unk_4.c_str());
    return static_cast<float>(atof(text.c_str()));
}

READER(float)::getAttributeValueAsFloat(int index) const
{
    const T0 *value = this->getAttributeValue(index);
    if (!value)
        return 0;
    core::stringc text = toNarrow(value);
    float number;
    core::fast_atof_move(text.c_str(), number);
    return number;
}

READER(const T0 *)::getNodeName() const
{
    return m_nodeName.c_str();
}

READER(const T0 *)::getNodeData() const
{
    return m_nodeName.c_str();
}

READER(bool)::isEmptyElement() const
{
    return m_isEmptyElement;
}

READER(ETEXT_FORMAT)::getSourceFormat() const
{
    return m_sourceFormat;
}

READER(ETEXT_FORMAT)::getParserFormat() const
{
    return m_parserFormat;
}

// Reads the current node; false if there is none
READER(bool)::parseCurrentNode()
{
    T0 *start = m_unk_C;
    while (*m_unk_C != '<' && *m_unk_C)
        ++m_unk_C;
    if (!*m_unk_C)
        return false;
    if (m_unk_C - start > 0) {
        if (setText(start, m_unk_C))
            return true;
    }
    ++m_unk_C;
    switch (*m_unk_C) {
    case '/':
        parseClosingXMLElement();
        break;
    case '?':
        m_nodeType = EXN_UNKNOWN;
        while (*m_unk_C != '>')
            ++m_unk_C;
        ++m_unk_C;
        break;
    case '!':
        if (!parseCDATA())
            parseComment();
        break;
    default:
        parseOpeningXMLElement();
        break;
    }
    return true;
}

// Text of up to two characters that is only white space is not reported
READER(bool)::setText(T0 *start, T0 *end)
{
    if (end - start < 3) {
        T0 *p = start;
        for (; p != end; ++p)
            if (!isWhiteSpace(*p))
                break;
        if (p == end)
            return false;
    }
    STRING text(start, static_cast<int>(end - start));
    m_nodeName = replaceSpecialCharacters(text);
    m_nodeType = EXN_TEXT;
    return true;
}

READER(void)::parseComment()
{
    m_nodeType = EXN_COMMENT;
    m_unk_C += 1;
    T0 *commentBegin = m_unk_C;
    int count = 1;
    while (count) {
        if (*m_unk_C == '>')
            --count;
        else if (*m_unk_C == '<')
            ++count;
        ++m_unk_C;
    }
    m_unk_C -= 3;
    m_nodeName = STRING(commentBegin + 2, static_cast<int>(m_unk_C - commentBegin - 2));
    m_unk_C += 3;
}

READER(void)::parseOpeningXMLElement()
{
    m_nodeType = EXN_ELEMENT;
    m_isEmptyElement = false;
    m_unk_3C.clear();
    const T0 *startName = m_unk_C;
    while (*m_unk_C != '>' && !isWhiteSpace(*m_unk_C))
        ++m_unk_C;
    const T0 *endName = m_unk_C;
    while (*m_unk_C != '>') {
        if (isWhiteSpace(*m_unk_C))
            ++m_unk_C;
        else {
            if (*m_unk_C != '/') {
                const T0 *nameBegin = m_unk_C;
                while (!isWhiteSpace(*m_unk_C) && *m_unk_C != '=')
                    ++m_unk_C;
                const T0 *nameEnd = m_unk_C;
                ++m_unk_C;
                // the quotes are really tested twice
                while (*m_unk_C != '\"' && *m_unk_C != '\'' && *m_unk_C != '\"' && *m_unk_C != '\'' && *m_unk_C)
                    ++m_unk_C;
                if (!*m_unk_C) // malformed file
                    return;
                const T0 quote = *m_unk_C;
                ++m_unk_C;
                const T0 *valueBegin = m_unk_C;
                while (*m_unk_C != quote && *m_unk_C)
                    ++m_unk_C;
                if (!*m_unk_C) // malformed file
                    return;
                const T0 *valueEnd = m_unk_C;
                ++m_unk_C;
                SAttribute attribute;
                attribute.m_unk_0 = STRING(nameBegin, static_cast<int>(nameEnd - nameBegin));
                STRING value(valueBegin, static_cast<int>(valueEnd - valueBegin));
                attribute.m_unk_4 = replaceSpecialCharacters(value);
                m_unk_3C.push_back(attribute);
            } else {
                ++m_unk_C;
                m_isEmptyElement = true;
                break;
            }
        }
    }
    if (endName > startName && *(endName - 1) == '/') {
        m_isEmptyElement = true;
        endName--;
    }
    m_nodeName = STRING(startName, static_cast<int>(endName - startName));
    ++m_unk_C;
}

READER(void)::parseClosingXMLElement()
{
    m_nodeType = EXN_ELEMENT_END;
    m_isEmptyElement = false;
    m_unk_3C.clear();
    ++m_unk_C;
    const T0 *nameBegin = m_unk_C;
    while (*m_unk_C != '>')
        ++m_unk_C;
    m_nodeName = STRING(nameBegin, static_cast<int>(m_unk_C - nameBegin));
    ++m_unk_C;
}

// False if this is not a CDATA section
READER(bool)::parseCDATA()
{
    if (*(m_unk_C + 1) != '[')
        return false;
    m_nodeType = EXN_CDATA;
    int count = 0; // skip '<![CDATA['
    while (*m_unk_C && count < 8) {
        ++m_unk_C;
        ++count;
    }
    if (!*m_unk_C)
        return true;
    T0 *dataBegin = m_unk_C;
    T0 *dataEnd = 0;
    while (*m_unk_C && !dataEnd) {
        if (*m_unk_C == '>' && *(m_unk_C - 1) == ']' && *(m_unk_C - 2) == ']')
            dataEnd = m_unk_C - 2;
        ++m_unk_C;
    }
    if (dataEnd)
        m_nodeName = STRING(dataBegin, static_cast<int>(dataEnd - dataBegin));
    else
        m_nodeName = STRING();
    return true;
}

template<typename T0, typename T1> const typename CXMLReaderImpl<T0, T1>::SAttribute *CXMLReaderImpl<T0, T1>::getAttributeByName(const T0 *name) const
{
    if (!name)
        return 0;
    STRING text(name);
    for (int i = 0; i < static_cast<int>(m_unk_3C.size()); ++i)
        if (m_unk_3C[i].m_unk_0 == text)
            return &m_unk_3C[i];
    return 0;
}

READER(STRING)::replaceSpecialCharacters(STRING &source)
{
    int position = source.find('&');
    int oldPosition = 0;
    if (position == -1)
        position = source.find('&');
    if (position == -1)
        return source;
    STRING result;
    while (position != -1 && position < static_cast<int>(source.size()) - 2) {
        int character = -1;
        for (int i = 0; i < static_cast<int>(m_unk_30.size()); ++i) {
            const T0 *p = &source.c_str()[position] + 1;
            if (equalsn(&m_unk_30[i][1], p, m_unk_30[i].size() - 1)) {
                character = i;
                break;
            }
        }
        if (character != -1) {
            result.append(source.substr(oldPosition, position - oldPosition));
            T0 text[2] = { 0 };
            text[0] = m_unk_30[character][0];
            STRING special(text);
            result.append(special);
            position += m_unk_30[character].size();
        } else {
            result.append(source.substr(oldPosition, position - oldPosition + 1));
            position += 1;
        }
        oldPosition = position;
        position = source.find('&', position);
    }
    if (oldPosition < static_cast<int>(source.size()) - 1)
        result.append(source.substr(oldPosition, source.size() - oldPosition));
    return result;
}

READER(bool)::readFile(IFileReadCallBack *callback)
{
    int size = callback->getSize();
    if (size < 0)
        return false;
    size += 4; // UTF-32 needs four zeros at the end
    char *data8 = new char[size];
    if (!callback->read(data8, size - 4)) {
        delete[] data8;
        return false;
    }
    data8[size - 1] = 0;
    data8[size - 2] = 0;
    data8[size - 3] = 0;
    data8[size - 4] = 0;
    unsigned short *data16 = reinterpret_cast<unsigned short *>(data8);
    unsigned long *data32 = reinterpret_cast<unsigned long *>(data8);
    const int UTF16_BE = 0xFFFE;
    const int UTF16_LE = 0xFEFF;
    const unsigned int UTF32_BE = 0xFFFE0000;
    const unsigned int UTF32_LE = 0x0000FEFF;
    if (size >= 4 && data32[0] == UTF32_BE) {
        m_sourceFormat = ETF_UTF32_BE;
        convertTextData(data32 + 1, data8, size / 4 - 1);
    } else if (size >= 4 && data32[0] == UTF32_LE) {
        m_sourceFormat = ETF_UTF32_LE;
        convertTextData(data32 + 1, data8, size / 4 - 1);
    } else if (size >= 2 && data16[0] == UTF16_BE) {
        m_sourceFormat = ETF_UTF16_BE;
        convertTextData(data16 + 1, data8, size / 2 - 1);
    } else if (size >= 2 && data16[0] == UTF16_LE) {
        m_sourceFormat = ETF_UTF16_LE;
        convertTextData(data16 + 1, data8, size / 2 - 1);
    } else {
        m_sourceFormat = ETF_ASCII;
        convertTextData(data8, data8, size);
    }
    return true;
}

// Brings the text into the wanted character size; data is the block that source lies in
template<typename T0, typename T1> template<typename M0> void CXMLReaderImpl<T0, T1>::convertTextData(M0 *source, char *data, int size)
{
    if (sizeof(M0) > 1 && isLittleEndian(m_parserFormat) != isLittleEndian(m_sourceFormat))
        convertToLittleEndian(source);
    if (sizeof(M0) == sizeof(T0)) {
        m_unk_10 = reinterpret_cast<T0 *>(source);
        m_unk_8 = reinterpret_cast<T0 *>(data);
        m_unk_14 = size;
    } else {
        m_unk_8 = new T0[size];
        for (int i = 0; i < size; ++i)
            m_unk_8[i] = static_cast<T0>(source[i]);
        m_unk_10 = m_unk_8;
        m_unk_14 = size;
        delete[] data;
    }
}

// The first character is the special character, then follows its name without the leading &
READER(void)::createSpecialCharacterList()
{
    static const T0 amp[] = { '&', 'a', 'm', 'p', ';', 0 };
    static const T0 lt[] = { '<', 'l', 't', ';', 0 };
    static const T0 gt[] = { '>', 'g', 't', ';', 0 };
    static const T0 quot[] = { '"', 'q', 'u', 'o', 't', ';', 0 };
    static const T0 apos[] = { '\'', 'a', 'p', 'o', 's', ';', 0 };
    m_unk_30.push_back(amp);
    m_unk_30.push_back(lt);
    m_unk_30.push_back(gt);
    m_unk_30.push_back(quot);
    m_unk_30.push_back(apos);
}

READER(bool)::equalsn(const T0 *a, const T0 *b, int length)
{
    int i;
    for (i = 0; a[i] && b[i] && i < length; ++i)
        if (a[i] != b[i])
            return false;
    return i == length || (a[i] == 0 && b[i] == 0);
}

CIrrXMLFileReadCallBack::~CIrrXMLFileReadCallBack()
{
    m_readFile->drop();
}

int CIrrXMLFileReadCallBack::read(void *buffer, int size)
{
    return m_readFile->read(buffer, size);
}

long CIrrXMLFileReadCallBack::getSize() const
{
    return m_readFile->getSize();
}

IIrrXMLReader<char, IReferenceCounted> *createIXMLReaderUTF8(IReadFile *file)
{
    if (!file)
        return 0;
    return new CXMLReaderImpl<char, IReferenceCounted>(new CIrrXMLFileReadCallBack(file), true);
}

IIrrXMLReader<wchar_t, IReferenceCounted> *createIXMLReader(IReadFile *file)
{
    if (!file)
        return 0;
    return new CXMLReaderImpl<wchar_t, IReferenceCounted>(new CIrrXMLFileReadCallBack(file), true);
}

}}
