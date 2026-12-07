#pragma once
#include "xna.h"

namespace cn {
using Microsoft::Xna::Framework::Color;
using Microsoft::Xna::Framework::Nullable;
using Microsoft::Xna::Framework::Rectangle;
using Microsoft::Xna::Framework::Vector2;
using Microsoft::Xna::Framework::Graphics::SpriteBatch;
using Microsoft::Xna::Framework::Graphics::SpriteEffects;

// Raw bitmap pixel size: Fusion Pixel 8 / 10 / 12, GNU Unifont 16.
Vector2 measure(::System::String* text, int px);
float advance(char16_t ch, int px);
void draw(SpriteBatch* sb, ::System::String* text, Vector2 pos, Color color, int px);
void draw(SpriteBatch* sb, ::System::String* text, Vector2 pos, Color color, int px,
          float rotation, Vector2 origin, Vector2 scale, SpriteEffects effects,
          float depth, Nullable<Rectangle> clipping = {});
}
