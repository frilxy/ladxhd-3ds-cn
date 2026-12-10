#include "cn_terms.h"

#include <string>
#include <string_view>

namespace cn {
namespace {
struct Term {
    std::u16string_view from;
    std::u16string_view to;
};
// Nintendo's glossary (Xzonn/NintendoOfficialChineseGames CNzh.txt) beats the HD pack
// where the two disagree. Longest entries first so a phrase is not half-replaced.
constexpr Term kTerms[] = {
    {u"\n\n当心恶犬！", u""},                 // map_madam_meow: the place name is 喵喵夫人的家
    {u"狗粮", u"狗食"},                       // Item48
    {u"陶笛", u"笛子"},                       // Item64
};
} // namespace

::System::String* terms(::System::String* s) {
    if (!s) return s;
    bool changed = false;
    std::u16string text = s->s;
    for (const auto& t : kTerms) {
        size_t pos = 0;
        while ((pos = text.find(t.from, pos)) != std::u16string::npos) {
            text.replace(pos, t.from.size(), t.to);
            pos += t.to.size();
            changed = true;
        }
    }
    // The .lng files keep "\n" as two characters; the warning is often on the next line.
    if (auto cut = text.find(u"当心恶犬！"); cut != std::u16string::npos) {
        text.erase(cut);
        for (;;) {
            if (!text.empty() && (text.back() == u' ' || text.back() == u'\t' || text.back() == u'\n' || text.back() == u'\r')) {
                text.pop_back();
                continue;
            }
            if (text.size() >= 2 && text[text.size() - 2] == u'\\' && text.back() == u'n') {
                text.resize(text.size() - 2);
                continue;
            }
            break;
        }
        changed = true;
    }
    return changed ? ::System::String::New(std::move(text)) : s;
}

::System::String* levelName(::System::String* s) {
    if (!s) return s;
    std::u16string text = s->s;
    const auto space = [](char16_t c) { return c == u' ' || c == u'\n' || c == u'\r' || c == u'\t' || c == u'\u3000'; };
    const auto trimLeft = [&](size_t i) {
        for (;;) {
            while (i < text.size() && space(text[i])) ++i;
            if (i + 1 < text.size() && text[i] == u'\\' && text[i + 1] == u'n') { i += 2; continue; }
            return i;
        }
    };
    const auto trimRight = [&](size_t i) {
        for (;;) {
            while (i > 0 && space(text[i - 1])) --i;
            if (i >= 2 && text[i - 2] == u'\\' && text[i - 1] == u'n') { i -= 2; continue; }
            return i;
        }
    };
    size_t pos = text.find(u"--");
    if (pos != std::u16string::npos) pos += 2;
    else if (text.compare(0, 6, u"Level ") == 0) pos = 5;
    else pos = 0;
    const size_t begin = trimLeft(pos);
    const size_t end = trimRight(text.size());
    return ::System::String::New(begin < end ? text.substr(begin, end - begin) : std::u16string());
}
} // namespace cn
