// Dungeon Hunter 2 reconstruction: github.com/AdamCelermajer/DH_sc
#include "game/channel.h"
#include "game/item.h"
#include "game/rss.h"
#include "slim/XmlNode.h"
#include <cassert>

extern "C" void __assert_rtn(const char *, const char *, int, const char *);

static const char *const kRssFile = "extern/GLXPlayer/platform/macosx/libGLXPlayer/../../../src/Online/3rdParty/XMLParser/rss.cpp";

void channel::read(const slim::XmlNode *node)
{
    if (!node)
        __assert_rtn("read", kRssFile, 33, "node != NULL");
    std::_List_const_iterator<slim::XmlNode *> it(0);
    if (const slim::XmlNode *child = node->findChild("title"))
        m_unk_0 = child->m_unk_4.c_str();
    if (const slim::XmlNode *child = node->findChild("link"))
        m_unk_4 = child->m_unk_4.c_str();
    if (const slim::XmlNode *child = node->findChild("description"))
        m_unk_8 = child->m_unk_4.c_str();

    for (const slim::XmlNode *entry = node->findFirstChild("item", it);
         entry != 0;
         entry = node->findNextChild("item", it)) {
        m_unk_C.resize(m_unk_C.size() + 1);
        m_unk_C.back().read(entry);
    }
}

void rss::read(const slim::XmlNode *node)
{
    if (!node)
        __assert_rtn("read", kRssFile, 11, "node != NULL");

    std::_List_const_iterator<slim::XmlNode *> it(0);
    for (const slim::XmlNode *child = node->findFirstChild("channel", it);
         child != 0;
         child = node->findNextChild("channel", it)) {
        m_channels.resize(m_channels.size() + 1);
        m_channels.back().read(child);
    }
}

template void std::vector<channel>::resize(size_type, value_type);
template std::vector<channel>& std::vector<channel>::operator=(const std::vector<channel> &);
template void std::vector<item>::resize(size_type, value_type);
template std::vector<item>& std::vector<item>::operator=(const std::vector<item> &);
