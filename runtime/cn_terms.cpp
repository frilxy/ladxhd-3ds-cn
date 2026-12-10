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
    {u"古怪崔西的药店", u"古怪崔西的家"},     // Place52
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
    return changed ? ::System::String::New(std::move(text)) : s;
}
} // namespace cn
