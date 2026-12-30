#include "game/item.h"
#include "slim/XmlNode.h"

extern "C" void __assert_rtn(const char *, const char *, int, const char *) __attribute__((noreturn));

item::item(const item& other)
    : m_unk_0(other.m_unk_0),
      m_unk_4(other.m_unk_4),
      m_unk_8(other.m_unk_8),
      m_unk_C(other.m_unk_C),
      m_unk_10(other.m_unk_10),
      m_unk_14(other.m_unk_14),
      m_unk_18(other.m_unk_18),
      m_unk_1C(other.m_unk_1C),
      m_unk_20(other.m_unk_20),
      m_unk_24(other.m_unk_24),
      m_unk_28(other.m_unk_28),
      m_unk_2C(other.m_unk_2C)
{
}

DEFINED_IN_HEADER(item::~item()
{
})

void item::read(const slim::XmlNode *node)
{
    if (!node)
    {
        __assert_rtn("read",
                     "extern/GLXPlayer/platform/macosx/libGLXPlayer/../../../src/Online/3rdParty/XMLParser/rss.cpp",
                     0x66,
                     "node != NULL");
    }

    const slim::XmlNode *child = node->findChild("id");
    if (child)
        m_unk_0.assign(child->m_unk_4.c_str());

    child = node->findChild("title");
    if (child)
        m_unk_4.assign(child->m_unk_4.c_str());

    child = node->findChild("description");
    if (child)
        m_unk_8.assign(child->m_unk_4.c_str());

    child = node->findChild("link");
    if (child)
        m_unk_C.assign(child->m_unk_4.c_str());

    child = node->findChild("attachment_id");
    if (child)
        m_unk_10.assign(child->m_unk_4.c_str());

    child = node->findChild("fileType");
    if (child)
        m_unk_14.assign(child->m_unk_4.c_str());

    child = node->findChild("fileSize");
    if (child)
        m_unk_18.assign(child->m_unk_4.c_str());

    child = node->findChild("width");
    if (child)
        m_unk_1C.assign(child->m_unk_4.c_str());

    child = node->findChild("height");
    if (child)
        m_unk_20.assign(child->m_unk_4.c_str());

    child = node->findChild("times");
    if (child)
        m_unk_24.assign(child->m_unk_4.c_str());

    child = node->findChild("button_left");
    if (child)
        m_unk_28.assign(child->m_unk_4.c_str());

    child = node->findChild("button_right");
    if (child)
        m_unk_2C.assign(child->m_unk_4.c_str());
}
