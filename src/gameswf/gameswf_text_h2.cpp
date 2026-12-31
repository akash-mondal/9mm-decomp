// Dungeon Hunter 2 reconstruction: github.com/AdamCelermajer/DH_sc

#include "gameswf/edit_text_character.h"
#include "gameswf/font.h"
#include "gameswf/hash.h"
#include "gameswf/html_reader.h"
#include "gameswf/player.h"
#include "gameswf/rgba.h"
#include "gameswf/smart_ptr.h"
#include "gameswf/stringi_hash_functor.h"
#include "gameswf/tu_string.h"
#include "gameswf/tu_stringi.h"
#include "functions.h"
#include <cctype>
#include <cstdlib>
#include <cstring>

namespace gameswf {

template<typename T>
struct stringi_hash : public hash<tu_stringi, T, stringi_hash_functor<tu_stringi> > {};

static const int MAX_TAG_LENGTH = 512;
static const float TWIPS_PER_PIXEL = 20.0f;

// "#rrggbb" or a decimal number, as ActionScript passes colours: in a double
static inline double ParseColor(const tu_string &text)
{
    if (text[0] == '#') {
        int rgb = 0xff000000;
        for (int i = text.length() - 1, shift = 0; i > 0; --i, shift += 4) {
            const char digit = tolower(text.c_str()[i]);
            if (digit >= '0' && digit <= '9')
                rgb |= (digit - '0') << shift;
            else if (digit >= 'a' && digit <= 'f')
                rgb |= (digit - 'a' + 10) << shift;
        }
        return rgb;
    }
    return static_cast<int>(atoi(text.c_str()) | 0xff000000);
}

static inline void SetColor(rgba &color, double value)
{
    int rgb = static_cast<int>(value);
    color.pad_0[3] = 0xff;
    color.pad_0[2] = rgb;
    rgb >>= 8;
    color.pad_0[1] = rgb;
    rgb >>= 8;
    color.pad_0[0] = rgb;
}

int html_reader::parse_tag(stringi_hash<tu_string> &attrs, const char *tag)
{
    if (*tag == '/')
        return 0;

    const char *tagNameEnd = strchr(tag, ' ');
    if (tagNameEnd == NULL)
        tagNameEnd = strchr(tag, '/');
    if (tagNameEnd == NULL)
        tagNameEnd = tag + strlen(tag);

    tu_string tagName(tag, tagNameEnd - tag);
    attrs.set(tu_string("name"), tagName);

    const char *assignment = strchr(tag, '=');
    while (assignment) {
        const char *nameEnd = assignment;
        while (*nameEnd == ' ')
            --nameEnd;
        const char *nameStart = assignment;
        while (*nameStart != ' ')
            --nameStart;

        const char *doubleQuote = strchr(assignment, '"');
        const char *singleQuote = strchr(assignment, '\'');
        if (doubleQuote == NULL && singleQuote == NULL)
            return 0;

        const char *open;
        if (doubleQuote && singleQuote)
            open = doubleQuote <= singleQuote ? doubleQuote : singleQuote;
        else
            open = singleQuote ? singleQuote : doubleQuote;

        const char *close = strchr(open + 1, *open);
        if (close == NULL)
            return 0;

        tu_string name(nameStart + 1, nameEnd - nameStart - 1);
        tu_string value(open + 1, close - open - 1);
        attrs.set(name, value);
        assignment = strchr(close, '=');
    }
    return 1;
}

void html_reader::parse(edit_text_character *ch)
{
    if (ch->m_tu_string.length() == 0)
        return;

    edit_text_character::text_attributes initial;
    initial.m_unk_8 = reinterpret_cast<const rgba &>(ch->m_unk_190);
    initial.m_font = ch->m_unk_198;
    initial.m_unk_4 = static_cast<int>(ch->m_unk_194);
    m_unk_0.push_back(initial);

    const char *text = ch->m_tu_string.c_str();
    int paragraphCount = 0;
    int position = 0;
    while (position < ch->m_tu_string.length()) {
        const char *current = text + position;
        if (*current == '<') {
            const char *tagEnd = strchr(current, '>');
            if (tagEnd == NULL || position + 1 >= ch->m_tu_string.length())
                break;

            if (text[position + 1] == '/') {
                if (m_unk_0.size() > 1)
                    m_unk_0.pop_back();
            } else {
                char tagText[MAX_TAG_LENGTH];
                memset(tagText, 0, sizeof(tagText));
                memcpy(tagText, &text[position + 1], tagEnd - current - 1);

                stringi_hash<tu_string> attrs;
                parse_tag(attrs, tagText);

                edit_text_character::text_attributes attributes;
                attributes = m_unk_0.back();

                tu_string name;
                if (attrs.get(tu_string("name"), &name)) {
                    if (name == "p") {
                        if (paragraphCount > 0)
                            ch->append_text(tu_string("\n"), m_unk_0.back(), true);
                        ++paragraphCount;
                    } else if (name == "font") {
                        tu_string face;
                        if (attrs.get("face", &face)) {
                            font *newFont = new (swf::MEM_HINT_0) font(ch->as_object::m_smart_ptr_proxy.get_ptr());
                            newFont->copy_from(attributes.m_font.get_ptr());
                            newFont->m_tu_string = face;
                            attributes.m_font = newFont;
                        }

                        tu_string color;
                        if (attrs.get("color", &color) && color.length() > 0)
                            SetColor(attributes.m_unk_8, ParseColor(color));

                        tu_string size;
                        if (attrs.get("size", &size)) {
                            if (strchr(size.c_str(), '%')) {
                                size.erase(size.length() - 1, 1);
                                attributes.m_unk_4 = m_unk_0.back().m_unk_4 * atoi(size.c_str()) / 100;
                            } else if (strchr(size.c_str(), '+') == size.c_str()) {
                                attributes.m_unk_4 = m_unk_0.back().m_unk_4 + static_cast<int>(atoi(size.c_str() + 1) * TWIPS_PER_PIXEL);
                            } else if (strchr(size.c_str(), '-') == size.c_str()) {
                                attributes.m_unk_4 = m_unk_0.back().m_unk_4 - static_cast<int>(atoi(size.c_str() + 1) * TWIPS_PER_PIXEL);
                            } else if (atoi(size.c_str()) > 0) {
                                attributes.m_unk_4 = static_cast<int>(atoi(size.c_str()) * TWIPS_PER_PIXEL);
                            }
                        }
                        m_unk_0.push_back(attributes);
                    } else if (name == "b") {
                        font *newFont = new (swf::MEM_HINT_0) font(ch->as_object::m_smart_ptr_proxy.get_ptr());
                        newFont->copy_from(attributes.m_font.get_ptr());
                        newFont->m_unk_4D = true;
                        attributes.m_font = newFont;
                        m_unk_0.push_back(attributes);
                    } else if (name == "i") {
                        font *newFont = new (swf::MEM_HINT_0) font(ch->as_object::m_smart_ptr_proxy.get_ptr());
                        newFont->copy_from(attributes.m_font.get_ptr());
                        newFont->m_unk_4C = true;
                        attributes.m_font = newFont;
                        m_unk_0.push_back(attributes);
                    } else if (name == "u") {
                        attributes.m_unk_C = true;
                        m_unk_0.push_back(attributes);
                    } else if (name == "img") {
                        tu_string source;
                        tu_string width;
                        tu_string height;
                        attrs.get("src", &source);
                        attrs.get("width", &width);
                        attrs.get("height", &height);
                        ch->append_image(source, atoi(width.c_str()), atoi(height.c_str()));
                    }
                }
            }
            position = tagEnd + 1 - text;
        } else {
            const char *next = strchr(current, '<');
            const int length = next == NULL ? text + ch->m_tu_string.length() - current : next - current;
            tu_string part(current, length);
            ch->append_text(part, m_unk_0.back(), true);
            if (next == NULL)
                break;
            position = next - text;
        }
    }
}

} // namespace gameswf
