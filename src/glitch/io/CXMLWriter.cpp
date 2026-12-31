// Copyright (C) 2002-2009 Nikolaus Gebhardt
// This file is part of the "Irrlicht Engine" (libs/irrlicht-1.5-reference/source/Irrlicht/CXMLWriter.cpp).
// For conditions of distribution and use, see copyright notice in irrlicht.h
#include "glitch/io/CXMLWriter.h"
#include "glitch/io/CMemoryWriteFile.h"

extern "C" unsigned long wcslen(const wchar_t *);

namespace glitch { namespace io {

CXMLWriter::CXMLWriter(IWriteFile *file)
    : IXMLWriter(), m_memoryWriteFile(static_cast<CMemoryWriteFile *>(file)), m_unk_C(0), m_unk_10(false)
{
    if (m_memoryWriteFile)
        m_memoryWriteFile->grab();
}

CXMLWriter::~CXMLWriter()
{
    if (m_memoryWriteFile)
        m_memoryWriteFile->drop();
}

void CXMLWriter::writeXMLHeader()
{
    if (!m_memoryWriteFile)
        return;

    const unsigned int h = 0x0000FEFF;
    m_memoryWriteFile->write(&h, sizeof(wchar_t));

    const wchar_t *const p = L"<?xml version=\"1.0\"?>";
    m_memoryWriteFile->write(p, wcslen(p) * sizeof(wchar_t));

    writeLineBreak();
    m_unk_10 = false;
}

void CXMLWriter::writeElement(const wchar_t *name, bool empty,
    const wchar_t *attr1Name, const wchar_t *attr1Value,
    const wchar_t *attr2Name, const wchar_t *attr2Value,
    const wchar_t *attr3Name, const wchar_t *attr3Value,
    const wchar_t *attr4Name, const wchar_t *attr4Value,
    const wchar_t *attr5Name, const wchar_t *attr5Value)
{
    if (!m_memoryWriteFile || !name)
        return;

    if (m_unk_C > 0) {
        for (int i = 0; i < m_unk_C; ++i)
            m_memoryWriteFile->write(L"\t", sizeof(wchar_t));
    }

    m_memoryWriteFile->write(L"<", sizeof(wchar_t));
    m_memoryWriteFile->write(name, wcslen(name) * sizeof(wchar_t));

    writeAttribute(attr1Name, attr1Value);
    writeAttribute(attr2Name, attr2Value);
    writeAttribute(attr3Name, attr3Value);
    writeAttribute(attr4Name, attr4Value);
    writeAttribute(attr5Name, attr5Value);

    if (empty) {
        m_memoryWriteFile->write(L" />", 3 * sizeof(wchar_t));
    } else {
        m_memoryWriteFile->write(L">", sizeof(wchar_t));
        ++m_unk_C;
    }

    m_unk_10 = false;
}

void CXMLWriter::writeElement(const wchar_t *name, bool empty,
    std::vector<core::stringw, core::SAllocator<core::stringw> > &names,
    std::vector<core::stringw, core::SAllocator<core::stringw> > &values)
{
    if (!m_memoryWriteFile || !name)
        return;

    if (m_unk_C > 0) {
        for (int i = 0; i < m_unk_C; ++i)
            m_memoryWriteFile->write(L"\t", sizeof(wchar_t));
    }

    m_memoryWriteFile->write(L"<", sizeof(wchar_t));
    m_memoryWriteFile->write(name, wcslen(name) * sizeof(wchar_t));

    for (unsigned int i = 0; i < names.size(); ++i)
        writeAttribute(names[i].c_str(), values[i].c_str());

    if (empty) {
        m_memoryWriteFile->write(L" />", 3 * sizeof(wchar_t));
    } else {
        m_memoryWriteFile->write(L">", sizeof(wchar_t));
        ++m_unk_C;
    }

    m_unk_10 = false;
}

void CXMLWriter::writeComment(const wchar_t *comment)
{
    if (!m_memoryWriteFile || !comment)
        return;

    m_memoryWriteFile->write(L"<!--", 4 * sizeof(wchar_t));
    writeText(comment);
    m_memoryWriteFile->write(L"-->", 3 * sizeof(wchar_t));
}

void CXMLWriter::writeClosingTag(const wchar_t *name)
{
    if (!m_memoryWriteFile || !name)
        return;

    --m_unk_C;

    if (m_unk_C > 0 && !m_unk_10) {
        for (int i = 0; i < m_unk_C; ++i)
            m_memoryWriteFile->write(L"\t", sizeof(wchar_t));
    }

    m_memoryWriteFile->write(L"</", 2 * sizeof(wchar_t));
    m_memoryWriteFile->write(name, wcslen(name) * sizeof(wchar_t));
    m_memoryWriteFile->write(L">", sizeof(wchar_t));
    m_memoryWriteFile->flush();
    m_unk_10 = false;
}

void CXMLWriter::writeAttribute(const wchar_t *name, const wchar_t *value)
{
    if (!name || !value)
        return;

    m_memoryWriteFile->write(L" ", sizeof(wchar_t));
    m_memoryWriteFile->write(name, wcslen(name) * sizeof(wchar_t));
    m_memoryWriteFile->write(L"=\"", 2 * sizeof(wchar_t));
    writeText(value);
    m_memoryWriteFile->write(L"\"", sizeof(wchar_t));
}

void CXMLWriter::writeText(const wchar_t *text)
{
    if (!m_memoryWriteFile || !text)
        return;

    struct XMLSpecialCharacters {
        wchar_t Character;
        const wchar_t *Symbol;
    };

    const XMLSpecialCharacters XMLWSChars[] = {
        { L'&', L"&amp;" },
        { L'<', L"&lt;" },
        { L'>', L"&gt;" },
        { L'"', L"&quot;" },
        { 0, 0 }
    };

    core::stringw s;
    const wchar_t *p = text;

    while (*p) {
        bool found = false;
        for (int i = 0; XMLWSChars[i].Character != 0; ++i) {
            if (*p == XMLWSChars[i].Character) {
                s.append(XMLWSChars[i].Symbol);
                found = true;
                break;
            }
        }
        if (!found) {
            wchar_t ch[2] = { *p, 0 };
            s.append(ch);
        }
        ++p;
    }

    m_memoryWriteFile->write(s.c_str(), s.size() * sizeof(wchar_t));
    m_unk_10 = true;
}

void CXMLWriter::writeLineBreak()
{
    if (!m_memoryWriteFile)
        return;

    m_memoryWriteFile->write(L"\r", sizeof(wchar_t));
}

}}
