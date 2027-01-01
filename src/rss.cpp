#include "game/channel.h"
#include "game/item.h"
#include "game/rss.h"
#include "slim/XmlNode.h"
#include <assert.h>

#line 9 "extern/GLXPlayer/platform/macosx/libGLXPlayer/../../../src/Online/3rdParty/XMLParser/rss.cpp"
void rss::read(const slim::XmlNode *node)
{
    assert(node != NULL);
    std::_List_const_iterator<slim::XmlNode *> it;
    for (const slim::XmlNode *child = node->findFirstChild("channel", it); child != nullptr;
         child = node->findNextChild("channel", it)) {
        m_channels.resize(m_channels.size() + 1, channel());
        m_channels.back().read(child);
    }
}

#line 32 "extern/GLXPlayer/platform/macosx/libGLXPlayer/../../../src/Online/3rdParty/XMLParser/rss.cpp"
void channel::read(const slim::XmlNode *node) {
    assert(node != NULL);
    if (const slim::XmlNode *child = node->findChild("title")) {
        m_unk_0.assign(child->m_unk_4.c_str());
    }
    if (const slim::XmlNode *child = node->findChild("link")) {
        m_unk_4.assign(child->m_unk_4.c_str());
    }
    if (const slim::XmlNode *child = node->findChild("description")) {
        m_unk_8.assign(child->m_unk_4.c_str());
    }
    std::_List_const_iterator<slim::XmlNode *> cursor;
    for (const slim::XmlNode *entry = node->findFirstChild("item", cursor); entry != 0;
         entry = node->findNextChild("item", cursor)) {
        m_unk_C.resize(m_unk_C.size() + 1, item());
        m_unk_C.back().read(entry);
    }
}

#line 100 "extern/GLXPlayer/platform/macosx/libGLXPlayer/../../../src/Online/3rdParty/XMLParser/rss.cpp"
void item::read(const slim::XmlNode *node)
{
    assert(node != NULL);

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

