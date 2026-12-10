#pragma once
#include "xna.h"

namespace cn {
// Official Chinese terms (Nintendo's own glossary) win over the HD fan
// translation. Only Chinese strings are touched; ASCII, tags and the rest of
// the sentence are left alone.
::System::String* terms(::System::String* s);
}
