// Generated. Do not edit.
#include "types_impl.h"
// ---- InputHandler.cs
auto ::ProjectZ::Base::InputCharacter::__ctor_s_s_s_KeysA(::System::String* upper, ::System::String* lower, ::System::String* alt, ::System::Array<::Microsoft::Xna::Framework::Input::Keys>* code) -> ::ProjectZ::Base::InputCharacter* {
    (this->_upper = upper);
    (this->_lower = lower);
    (this->_alt = alt);
    (this->_code = code);
    return this;
}

auto ::ProjectZ::Base::InputCharacter::__ctor_s_s_KeysA(::System::String* upper, ::System::String* lower, ::System::Array<::Microsoft::Xna::Framework::Input::Keys>* code) -> ::ProjectZ::Base::InputCharacter* {
    this->::ProjectZ::Base::InputCharacter::__ctor_s_s_s_KeysA(upper, lower, lower, code);
    return this;
}

auto ::ProjectZ::Base::InputCharacter::ReturnCharacter(bool shiftDown, bool altDown) -> ::System::String* {
    return (altDown ? this->_alt : (shiftDown ? this->_upper : this->_lower));
}

auto ::ProjectZ::Base::InputCharacter::ReturnKeys() -> ::System::Array<::Microsoft::Xna::Framework::Input::Keys>* {
    return this->_code;
}

auto ::ProjectZ::Base::InputHandler::__ctor(::Microsoft::Xna::Framework::Game* game) -> ::ProjectZ::Base::InputHandler* {
    this->::Microsoft::Xna::Framework::GameComponent::__ctor(game);
    return this;
}

auto ::ProjectZ::Base::InputHandler::Update(::Microsoft::Xna::Framework::GameTime* gameTime) -> void {
    (::ProjectZ::Base::InputHandler::_lastKeyboardState = ::ProjectZ::Base::InputHandler::_keyboardState);
    (::ProjectZ::Base::InputHandler::_keyboardState = ::ProjectZ::Game1::get_PlatformInput()->FilterKeyboardState(::Microsoft::Xna::Framework::Input::Keyboard::GetState()));
    (::ProjectZ::Base::InputHandler::_lastMouseState = ::ProjectZ::Base::InputHandler::_mouseState);
    (::ProjectZ::Base::InputHandler::_mouseState = ::Microsoft::Xna::Framework::Input::Mouse::GetState());
    ::ProjectZ::Game1::get_PlatformInput()->BeginFrame();
    {
        int32_t i = 0;
        for (; (i < 4); (i++))
        {
            (::ProjectZ::Base::InputHandler::_lastGamePadStates->at(i) = ::ProjectZ::Base::InputHandler::_gamePadStates->at(i));
            (::ProjectZ::Base::InputHandler::_gamePadStates->at(i) = ::Microsoft::Xna::Framework::Input::GamePad::GetState(i));
        }
    }
    ::ProjectZ::Base::InputHandler::DetectGamePad();
    (::ProjectZ::Base::InputHandler::_lastGamePadState = ::ProjectZ::Base::InputHandler::_gamePadState);
    (::ProjectZ::Base::InputHandler::_gamePadState = (::ProjectZ::Base::InputHandler::MergeControllerInput ? ::ProjectZ::Base::InputHandler::BuildMergedState(::ProjectZ::Base::InputHandler::_gamePadStates) : ::ProjectZ::Base::InputHandler::_gamePadStates->at(::ProjectZ::Base::InputHandler::_gamePadIndex)));
    if ((!::ProjectZ::Game1::WasActive))
    {
        ::ProjectZ::Base::InputHandler::ResetInputState();
    }
}

auto ::ProjectZ::Base::InputHandler::BuildMergedState(::System::Array<::Microsoft::Xna::Framework::Input::GamePadState>* states) -> ::Microsoft::Xna::Framework::Input::GamePadState {
    bool anyConnected = false;
    ::Microsoft::Xna::Framework::Vector2 bestLeft = ::Microsoft::Xna::Framework::Vector2::get_Zero();
    float bestLeftMag = 0.0f;
    ::Microsoft::Xna::Framework::Vector2 bestRight = ::Microsoft::Xna::Framework::Vector2::get_Zero();
    float bestRightMag = 0.0f;
    float leftTrig = 0.0f;
    float rightTrig = 0.0f;
    ::Microsoft::Xna::Framework::Input::Buttons merged = static_cast<::Microsoft::Xna::Framework::Input::Buttons>(0);
    bool dUp = false;
    bool dDown = false;
    bool dLeft = false;
    bool dRight = false;
    {
        int32_t i = 0;
        for (; (i < states->get_Length()); (i++))
        {
            ::Microsoft::Xna::Framework::Input::GamePadState s = states->at(i);
            if ((!(s).get_IsConnected()))
            {
                continue;
            }
            (anyConnected = true);
            ::Microsoft::Xna::Framework::Vector2 l = ((s).get_ThumbSticks()).get_Left();
            float lm = (l).LengthSquared();
            if ((lm > bestLeftMag))
            {
                (bestLeftMag = lm);
                (bestLeft = l);
            }
            ::Microsoft::Xna::Framework::Vector2 r = ((s).get_ThumbSticks()).get_Right();
            float rm = (r).LengthSquared();
            if ((rm > bestRightMag))
            {
                (bestRightMag = rm);
                (bestRight = r);
            }
            if ((((s).get_Triggers()).get_Left() > leftTrig))
            {
                (leftTrig = ((s).get_Triggers()).get_Left());
            }
            if ((((s).get_Triggers()).get_Right() > rightTrig))
            {
                (rightTrig = ((s).get_Triggers()).get_Right());
            }
            {
                int32_t b = 0;
                for (; (b < ::ProjectZ::Base::InputHandler::_digitalButtons->get_Length()); (b++))
                {
                    ::Microsoft::Xna::Framework::Input::Buttons btn = ::ProjectZ::Base::InputHandler::_digitalButtons->at(b);
                    if ((s).IsButtonDown(btn))
                    {
                        (merged |= btn);
                    }
                }
            }
            if ((((s).get_DPad()).get_Up() == static_cast<::Microsoft::Xna::Framework::Input::ButtonState>(1)))
            {
                (dUp = true);
            }
            if ((((s).get_DPad()).get_Down() == static_cast<::Microsoft::Xna::Framework::Input::ButtonState>(1)))
            {
                (dDown = true);
            }
            if ((((s).get_DPad()).get_Left() == static_cast<::Microsoft::Xna::Framework::Input::ButtonState>(1)))
            {
                (dLeft = true);
            }
            if ((((s).get_DPad()).get_Right() == static_cast<::Microsoft::Xna::Framework::Input::ButtonState>(1)))
            {
                (dRight = true);
            }
        }
    }
    if ((!anyConnected))
    {
        return ::Microsoft::Xna::Framework::Input::GamePadState{};
    }
    return ::Microsoft::Xna::Framework::Input::GamePadState(::Microsoft::Xna::Framework::Input::GamePadThumbSticks(bestLeft, bestRight), ::Microsoft::Xna::Framework::Input::GamePadTriggers(leftTrig, rightTrig), ::Microsoft::Xna::Framework::Input::GamePadButtons(merged), ::Microsoft::Xna::Framework::Input::GamePadDPad((dUp ? static_cast<::Microsoft::Xna::Framework::Input::ButtonState>(1) : static_cast<::Microsoft::Xna::Framework::Input::ButtonState>(0)), (dDown ? static_cast<::Microsoft::Xna::Framework::Input::ButtonState>(1) : static_cast<::Microsoft::Xna::Framework::Input::ButtonState>(0)), (dLeft ? static_cast<::Microsoft::Xna::Framework::Input::ButtonState>(1) : static_cast<::Microsoft::Xna::Framework::Input::ButtonState>(0)), (dRight ? static_cast<::Microsoft::Xna::Framework::Input::ButtonState>(1) : static_cast<::Microsoft::Xna::Framework::Input::ButtonState>(0))));
}

auto ::ProjectZ::Base::InputHandler::DetectGamePad() -> void {
    {
        int32_t i = 0;
        for (; (i < 4); (i++))
        {
            if ((::ProjectZ::Base::InputHandler::_gamePadStates->at(i)).get_IsConnected())
            {
                (::ProjectZ::Base::InputHandler::_gamePadIndex = i);
                return;
            }
        }
    }
    (::ProjectZ::Base::InputHandler::_gamePadIndex = 0);
}

auto ::ProjectZ::Base::InputHandler::ResetInputState() -> void {
    (::ProjectZ::Base::InputHandler::_lastKeyboardState = ::ProjectZ::Base::InputHandler::_keyboardState);
    (::ProjectZ::Base::InputHandler::_lastMouseState = ::ProjectZ::Base::InputHandler::_mouseState);
    (::ProjectZ::Base::InputHandler::_lastGamePadState = ::ProjectZ::Base::InputHandler::_gamePadState);
    {
        int32_t i = 0;
        for (; (i < 4); (i++))
        {
            (::ProjectZ::Base::InputHandler::_lastGamePadStates->at(i) = ::ProjectZ::Base::InputHandler::_gamePadStates->at(i));
        }
    }
}

auto ::ProjectZ::Base::InputHandler::LastKeyDown(::Microsoft::Xna::Framework::Input::Keys key) -> bool {
    return (::ProjectZ::Base::InputHandler::_lastKeyboardState).IsKeyDown(key);
}

auto ::ProjectZ::Base::InputHandler::KeyDown(::Microsoft::Xna::Framework::Input::Keys key) -> bool {
    return (::ProjectZ::Base::InputHandler::_keyboardState).IsKeyDown(key);
}

auto ::ProjectZ::Base::InputHandler::KeyPressed(::Microsoft::Xna::Framework::Input::Keys key) -> bool {
    return ((::ProjectZ::Base::InputHandler::_keyboardState).IsKeyDown(key) && (::ProjectZ::Base::InputHandler::_lastKeyboardState).IsKeyUp(key));
}

auto ::ProjectZ::Base::InputHandler::KeyReleased(::Microsoft::Xna::Framework::Input::Keys key) -> bool {
    return ((::ProjectZ::Base::InputHandler::_keyboardState).IsKeyUp(key) && (::ProjectZ::Base::InputHandler::_lastKeyboardState).IsKeyDown(key));
}

auto ::ProjectZ::Base::InputHandler::GetPressedKeys() -> ::System::Collections::Generic::List<::Microsoft::Xna::Framework::Input::Keys>* {
    ::System::Collections::Generic::List<::Microsoft::Xna::Framework::Input::Keys>* pressedKeys = ::System::gc_new<::System::Collections::Generic::List<::Microsoft::Xna::Framework::Input::Keys>>();
    ::System::Array<::Microsoft::Xna::Framework::Input::Keys>* downKeys = (::ProjectZ::Base::InputHandler::_keyboardState).GetPressedKeys();
    {
        int32_t i = 0;
        for (; (i < downKeys->get_Length()); (i++))
        {
            if (::ProjectZ::Base::InputHandler::KeyPressed(downKeys->at(i)))
            {
                pressedKeys->Add(downKeys->at(i));
            }
        }
    }
    return pressedKeys;
}

auto ::ProjectZ::Base::InputHandler::GetPressedButtons() -> ::System::Collections::Generic::List<::Microsoft::Xna::Framework::Input::Buttons>* {
    ::System::Collections::Generic::List<::Microsoft::Xna::Framework::Input::Buttons>* pressedKeys = ::System::gc_new<::System::Collections::Generic::List<::Microsoft::Xna::Framework::Input::Buttons>>();
    for (auto __e_button : ::System::iter(*(::System::Enum::GetValues(::System::TypeOf<::Microsoft::Xna::Framework::Input::Buttons>()))))
    {
        ::Microsoft::Xna::Framework::Input::Buttons button = ::System::unbox<::Microsoft::Xna::Framework::Input::Buttons>(__e_button);
        {
            if (::ProjectZ::Base::InputHandler::GamePadPressed(button))
            {
                pressedKeys->Add(button);
            }
        }
    }
    return pressedKeys;
}

auto ::ProjectZ::Base::InputHandler::PlatformSelectPressed() -> bool {
    return ::ProjectZ::Game1::get_PlatformInput()->ConsumeSelectPressed();
}

auto ::ProjectZ::Base::InputHandler::TriggerDown(bool left) -> bool {
    float v = (left ? ((::ProjectZ::Base::InputHandler::_gamePadState).get_Triggers()).get_Left() : ((::ProjectZ::Base::InputHandler::_gamePadState).get_Triggers()).get_Right());
    return (v > 0.5f);
}

auto ::ProjectZ::Base::InputHandler::TriggerDownLast(bool left) -> bool {
    float v = (left ? ((::ProjectZ::Base::InputHandler::_lastGamePadState).get_Triggers()).get_Left() : ((::ProjectZ::Base::InputHandler::_lastGamePadState).get_Triggers()).get_Right());
    return (v > 0.5f);
}

auto ::ProjectZ::Base::InputHandler::GamePadDown(::Microsoft::Xna::Framework::Input::Buttons button) -> bool {
    if (::ProjectZ::Base::InputHandler::_useAnalogTriggerFallback)
    {
        if ((button == static_cast<::Microsoft::Xna::Framework::Input::Buttons>(8388608)))
        {
            return ::ProjectZ::Base::InputHandler::TriggerDown(true);
        }
        if ((button == static_cast<::Microsoft::Xna::Framework::Input::Buttons>(4194304)))
        {
            return ::ProjectZ::Base::InputHandler::TriggerDown(false);
        }
    }
    return (::ProjectZ::Base::InputHandler::_gamePadState).IsButtonDown(button);
}

auto ::ProjectZ::Base::InputHandler::LastGamePadDown(::Microsoft::Xna::Framework::Input::Buttons button) -> bool {
    if (::ProjectZ::Base::InputHandler::_useAnalogTriggerFallback)
    {
        if ((button == static_cast<::Microsoft::Xna::Framework::Input::Buttons>(8388608)))
        {
            return ::ProjectZ::Base::InputHandler::TriggerDownLast(true);
        }
        if ((button == static_cast<::Microsoft::Xna::Framework::Input::Buttons>(4194304)))
        {
            return ::ProjectZ::Base::InputHandler::TriggerDownLast(false);
        }
    }
    return (::ProjectZ::Base::InputHandler::_lastGamePadState).IsButtonDown(button);
}

auto ::ProjectZ::Base::InputHandler::GamePadPressed(::Microsoft::Xna::Framework::Input::Buttons button) -> bool {
    if (::ProjectZ::Base::InputHandler::_useAnalogTriggerFallback)
    {
        if ((button == static_cast<::Microsoft::Xna::Framework::Input::Buttons>(8388608)))
        {
            return (::ProjectZ::Base::InputHandler::TriggerDown(true) && (!::ProjectZ::Base::InputHandler::TriggerDownLast(true)));
        }
        if ((button == static_cast<::Microsoft::Xna::Framework::Input::Buttons>(4194304)))
        {
            return (::ProjectZ::Base::InputHandler::TriggerDown(false) && (!::ProjectZ::Base::InputHandler::TriggerDownLast(false)));
        }
    }
    return ((::ProjectZ::Base::InputHandler::_gamePadState).IsButtonDown(button) && (::ProjectZ::Base::InputHandler::_lastGamePadState).IsButtonUp(button));
}

auto ::ProjectZ::Base::InputHandler::GamePadReleased(::Microsoft::Xna::Framework::Input::Buttons button) -> bool {
    if (::ProjectZ::Base::InputHandler::_useAnalogTriggerFallback)
    {
        if ((button == static_cast<::Microsoft::Xna::Framework::Input::Buttons>(8388608)))
        {
            return ((!::ProjectZ::Base::InputHandler::TriggerDown(true)) && ::ProjectZ::Base::InputHandler::TriggerDownLast(true));
        }
        if ((button == static_cast<::Microsoft::Xna::Framework::Input::Buttons>(4194304)))
        {
            return ((!::ProjectZ::Base::InputHandler::TriggerDown(false)) && ::ProjectZ::Base::InputHandler::TriggerDownLast(false));
        }
    }
    return ((::ProjectZ::Base::InputHandler::_gamePadState).IsButtonUp(button) && (::ProjectZ::Base::InputHandler::_lastGamePadState).IsButtonDown(button));
}

auto ::ProjectZ::Base::InputHandler::GamePadLeftStick(::Microsoft::Xna::Framework::Vector2 dir) -> bool {
    return ((((((dir).X < 0.0f) && ((((::ProjectZ::Base::InputHandler::_gamePadState).get_ThumbSticks()).get_Left()).X < (-::ProjectZ::Base::InputHandler::_gamePadAccuracy))) || (((dir).X > 0.0f) && ((((::ProjectZ::Base::InputHandler::_gamePadState).get_ThumbSticks()).get_Left()).X > ::ProjectZ::Base::InputHandler::_gamePadAccuracy))) || (((dir).Y < 0.0f) && ((((::ProjectZ::Base::InputHandler::_gamePadState).get_ThumbSticks()).get_Left()).Y < (-::ProjectZ::Base::InputHandler::_gamePadAccuracy)))) || (((dir).Y > 0.0f) && ((((::ProjectZ::Base::InputHandler::_gamePadState).get_ThumbSticks()).get_Left()).Y > ::ProjectZ::Base::InputHandler::_gamePadAccuracy)));
}

auto ::ProjectZ::Base::InputHandler::LastGamePadLeftStick(::Microsoft::Xna::Framework::Vector2 dir) -> bool {
    return ((((((dir).X < 0.0f) && ((((::ProjectZ::Base::InputHandler::_lastGamePadState).get_ThumbSticks()).get_Left()).X < (-::ProjectZ::Base::InputHandler::_gamePadAccuracy))) || (((dir).X > 0.0f) && ((((::ProjectZ::Base::InputHandler::_lastGamePadState).get_ThumbSticks()).get_Left()).X > ::ProjectZ::Base::InputHandler::_gamePadAccuracy))) || (((dir).Y < 0.0f) && ((((::ProjectZ::Base::InputHandler::_lastGamePadState).get_ThumbSticks()).get_Left()).Y < (-::ProjectZ::Base::InputHandler::_gamePadAccuracy)))) || (((dir).Y > 0.0f) && ((((::ProjectZ::Base::InputHandler::_lastGamePadState).get_ThumbSticks()).get_Left()).Y > ::ProjectZ::Base::InputHandler::_gamePadAccuracy)));
}

auto ::ProjectZ::Base::InputHandler::GamePadRightStick(::Microsoft::Xna::Framework::Vector2 dir) -> bool {
    return ((((((dir).X < 0.0f) && ((((::ProjectZ::Base::InputHandler::_gamePadState).get_ThumbSticks()).get_Right()).X < (-::ProjectZ::Base::InputHandler::_gamePadAccuracy))) || (((dir).X > 0.0f) && ((((::ProjectZ::Base::InputHandler::_gamePadState).get_ThumbSticks()).get_Right()).X > ::ProjectZ::Base::InputHandler::_gamePadAccuracy))) || (((dir).Y < 0.0f) && ((((::ProjectZ::Base::InputHandler::_gamePadState).get_ThumbSticks()).get_Right()).Y < (-::ProjectZ::Base::InputHandler::_gamePadAccuracy)))) || (((dir).Y > 0.0f) && ((((::ProjectZ::Base::InputHandler::_gamePadState).get_ThumbSticks()).get_Right()).Y > ::ProjectZ::Base::InputHandler::_gamePadAccuracy)));
}

auto ::ProjectZ::Base::InputHandler::MouseWheelUp() -> bool {
    return ((::ProjectZ::Base::InputHandler::_mouseState).get_ScrollWheelValue() > (::ProjectZ::Base::InputHandler::_lastMouseState).get_ScrollWheelValue());
}

auto ::ProjectZ::Base::InputHandler::MouseWheelDown() -> bool {
    return ((::ProjectZ::Base::InputHandler::_mouseState).get_ScrollWheelValue() < (::ProjectZ::Base::InputHandler::_lastMouseState).get_ScrollWheelValue());
}

auto ::ProjectZ::Base::InputHandler::MouseLeftDown_0() -> bool {
    return ((::ProjectZ::Base::InputHandler::_mouseState).get_LeftButton() == static_cast<::Microsoft::Xna::Framework::Input::ButtonState>(1));
}

auto ::ProjectZ::Base::InputHandler::MouseLeftDown_Rectangle(::Microsoft::Xna::Framework::Rectangle rectangle) -> bool {
    return (::ProjectZ::Base::InputHandler::MouseIntersect(rectangle) && ::ProjectZ::Base::InputHandler::MouseLeftDown_0());
}

auto ::ProjectZ::Base::InputHandler::MouseRightDown() -> bool {
    return ((::ProjectZ::Base::InputHandler::_mouseState).get_RightButton() == static_cast<::Microsoft::Xna::Framework::Input::ButtonState>(1));
}

auto ::ProjectZ::Base::InputHandler::MouseMiddleDown() -> bool {
    return ((::ProjectZ::Base::InputHandler::_mouseState).get_MiddleButton() == static_cast<::Microsoft::Xna::Framework::Input::ButtonState>(1));
}

auto ::ProjectZ::Base::InputHandler::MouseLeftStart() -> bool {
    return (((::ProjectZ::Base::InputHandler::_mouseState).get_LeftButton() == static_cast<::Microsoft::Xna::Framework::Input::ButtonState>(1)) && ((::ProjectZ::Base::InputHandler::_lastMouseState).get_LeftButton() == static_cast<::Microsoft::Xna::Framework::Input::ButtonState>(0)));
}

auto ::ProjectZ::Base::InputHandler::MouseRightStart() -> bool {
    return (((::ProjectZ::Base::InputHandler::_mouseState).get_RightButton() == static_cast<::Microsoft::Xna::Framework::Input::ButtonState>(1)) && ((::ProjectZ::Base::InputHandler::_lastMouseState).get_RightButton() == static_cast<::Microsoft::Xna::Framework::Input::ButtonState>(0)));
}

auto ::ProjectZ::Base::InputHandler::MouseMiddleStart() -> bool {
    return (((::ProjectZ::Base::InputHandler::_mouseState).get_MiddleButton() == static_cast<::Microsoft::Xna::Framework::Input::ButtonState>(1)) && ((::ProjectZ::Base::InputHandler::_lastMouseState).get_MiddleButton() == static_cast<::Microsoft::Xna::Framework::Input::ButtonState>(0)));
}

auto ::ProjectZ::Base::InputHandler::MouseLeftReleased() -> bool {
    return (((::ProjectZ::Base::InputHandler::_mouseState).get_LeftButton() == static_cast<::Microsoft::Xna::Framework::Input::ButtonState>(0)) && ((::ProjectZ::Base::InputHandler::_lastMouseState).get_LeftButton() == static_cast<::Microsoft::Xna::Framework::Input::ButtonState>(1)));
}

auto ::ProjectZ::Base::InputHandler::MouseRightReleased() -> bool {
    return (((::ProjectZ::Base::InputHandler::_mouseState).get_RightButton() == static_cast<::Microsoft::Xna::Framework::Input::ButtonState>(0)) && ((::ProjectZ::Base::InputHandler::_lastMouseState).get_RightButton() == static_cast<::Microsoft::Xna::Framework::Input::ButtonState>(1)));
}

auto ::ProjectZ::Base::InputHandler::MouseLeftPressed_0() -> bool {
    return (((::ProjectZ::Base::InputHandler::_mouseState).get_LeftButton() == static_cast<::Microsoft::Xna::Framework::Input::ButtonState>(1)) && ((::ProjectZ::Base::InputHandler::_lastMouseState).get_LeftButton() == static_cast<::Microsoft::Xna::Framework::Input::ButtonState>(0)));
}

auto ::ProjectZ::Base::InputHandler::MouseLeftPressed_Rectangle(::Microsoft::Xna::Framework::Rectangle rectangle) -> bool {
    return ((rectangle).Contains(::ProjectZ::Base::InputHandler::MousePosition()) && ::ProjectZ::Base::InputHandler::MouseLeftPressed_0());
}

auto ::ProjectZ::Base::InputHandler::MouseRightPressed_0() -> bool {
    return (((::ProjectZ::Base::InputHandler::_mouseState).get_RightButton() == static_cast<::Microsoft::Xna::Framework::Input::ButtonState>(1)) && ((::ProjectZ::Base::InputHandler::_lastMouseState).get_RightButton() == static_cast<::Microsoft::Xna::Framework::Input::ButtonState>(0)));
}

auto ::ProjectZ::Base::InputHandler::MouseRightPressed_Rectangle(::Microsoft::Xna::Framework::Rectangle rectangle) -> bool {
    return (::ProjectZ::Base::InputHandler::MouseIntersect(rectangle) && ::ProjectZ::Base::InputHandler::MouseRightPressed_0());
}

auto ::ProjectZ::Base::InputHandler::MouseIntersect(::Microsoft::Xna::Framework::Rectangle rectangle) -> bool {
    return (rectangle).Contains(::ProjectZ::Base::InputHandler::MousePosition());
}

auto ::ProjectZ::Base::InputHandler::MousePosition() -> ::Microsoft::Xna::Framework::Point {
    ::Microsoft::Xna::Framework::Point offset = ::ProjectZ::Base::InputHandler::get_RawMouseClientOffset();
    return ::Microsoft::Xna::Framework::Point(((::ProjectZ::Base::InputHandler::_mouseState).get_X() - (offset).X), ((::ProjectZ::Base::InputHandler::_mouseState).get_Y() - (offset).Y));
}

auto ::ProjectZ::Base::InputHandler::LastMousePosition() -> ::Microsoft::Xna::Framework::Point {
    ::Microsoft::Xna::Framework::Point offset = ::ProjectZ::Base::InputHandler::get_RawMouseClientOffset();
    return ::Microsoft::Xna::Framework::Point(((::ProjectZ::Base::InputHandler::_lastMouseState).get_X() - (offset).X), ((::ProjectZ::Base::InputHandler::_lastMouseState).get_Y() - (offset).Y));
}

auto ::ProjectZ::Base::InputHandler::EnableTextInput() -> void {
    (::ProjectZ::Base::InputHandler::_textInputEnabled = true);
    (::ProjectZ::Base::InputHandler::_textInputBuffer = __S(0));
    ::ProjectZ::Game1::get_TextInputService()->SetEnabled(true);
}

auto ::ProjectZ::Base::InputHandler::DisableTextInput() -> void {
    (::ProjectZ::Base::InputHandler::_textInputEnabled = false);
    (::ProjectZ::Base::InputHandler::_textInputBuffer = __S(0));
    ::ProjectZ::Game1::get_TextInputService()->SetEnabled(false);
}

auto ::ProjectZ::Base::InputHandler::ReceiveTextInput(char16_t character) -> void {
    if ((!::ProjectZ::Base::InputHandler::_textInputEnabled))
    {
        return;
    }
    if ((!::System::Prim<char16_t>::IsControl(character)))
    {
        (::ProjectZ::Base::InputHandler::_textInputBuffer = ::System::String::Concat(::ProjectZ::Base::InputHandler::_textInputBuffer, ::System::ToStr(character)));
    }
}

auto ::ProjectZ::Base::InputHandler::ReturnCharacter() -> ::System::String* {
    ::System::String* result = ::ProjectZ::Base::InputHandler::_textInputBuffer;
    (::ProjectZ::Base::InputHandler::_textInputBuffer = __S(0));
    return result;
}

auto ::ProjectZ::Base::InputHandler::ReturnNumber() -> int32_t {
    {
        int32_t i = 0;
        for (; (i < 10); (i++))
        {
            if ((::ProjectZ::Base::InputHandler::KeyPressed((static_cast<::Microsoft::Xna::Framework::Input::Keys>(48) + i)) || ::ProjectZ::Base::InputHandler::KeyPressed((static_cast<::Microsoft::Xna::Framework::Input::Keys>(96) + i))))
            {
                return i;
            }
        }
    }
    return -1;
}

auto ::ProjectZ::Base::InputHandler::get_KeyboardState() -> ::Microsoft::Xna::Framework::Input::KeyboardState {
    return ::ProjectZ::Base::InputHandler::_keyboardState;
}

auto ::ProjectZ::Base::InputHandler::get_LastKeyboardState() -> ::Microsoft::Xna::Framework::Input::KeyboardState {
    return ::ProjectZ::Base::InputHandler::_lastKeyboardState;
}

auto ::ProjectZ::Base::InputHandler::get_MouseState() -> ::Microsoft::Xna::Framework::Input::MouseState {
    return ::ProjectZ::Base::InputHandler::_mouseState;
}

auto ::ProjectZ::Base::InputHandler::get_LastMouseState() -> ::Microsoft::Xna::Framework::Input::MouseState {
    return ::ProjectZ::Base::InputHandler::_lastMouseState;
}

auto ::ProjectZ::Base::InputHandler::get_GamePadIndex() -> int32_t {
    return ::ProjectZ::Base::InputHandler::_gamePadIndex;
}

auto ::ProjectZ::Base::InputHandler::get_GamePadState() -> ::Microsoft::Xna::Framework::Input::GamePadState {
    return ::ProjectZ::Base::InputHandler::_gamePadState;
}

auto ::ProjectZ::Base::InputHandler::get_LastGamePadState() -> ::Microsoft::Xna::Framework::Input::GamePadState {
    return ::ProjectZ::Base::InputHandler::_lastGamePadState;
}

auto ::ProjectZ::Base::InputHandler::get_WantsTextInput() -> bool {
    return ::ProjectZ::Base::InputHandler::_textInputEnabled;
}

auto ::ProjectZ::Base::InputHandler::get_RawMouseClientOffset() -> ::Microsoft::Xna::Framework::Point {
    ::Microsoft::Xna::Framework::Point offset{};
    return (::ProjectZ::Game1::get_PlatformInput()->TryGetRawMouseClientOffset(static_cast<::Microsoft::Xna::Framework::Game*>(::ProjectZ::Game1::Instance), offset) ? offset : ::Microsoft::Xna::Framework::Point::get_Zero());
}

// ---- BossGenieFireball.cs
auto ::ProjectZ::InGame::GameObjects::Bosses::BossGenieFireball::__ctor(::ProjectZ::InGame::Map::Map* map, ::ProjectZ::InGame::GameObjects::Bosses::BossGenie* owner, ::Microsoft::Xna::Framework::Vector3 position, bool useShader) -> ::ProjectZ::InGame::GameObjects::Bosses::BossGenieFireball* {
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->Tags = ::ProjectZ::InGame::Things::Values_GameObjectTag::Enemy);
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_Vector3(position));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(-7, -64, 14, 64));
    (this->_sprite = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_s_CPosition_Vector2(__S(928), this->EntityPosition, ::Microsoft::Xna::Framework::Vector2(-7.0f, -16.0f)));
    (this->_useShader = useShader);
    (this->_owner = owner);
    (this->_body = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent* { auto __t1 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent>())->__ctor(this->EntityPosition, -5, -10, 10, 10, 8); (__t1->IgnoresZ = true); (__t1->DragAir = 1.0f); (__t1->Gravity = 0.0f); (__t1->FieldRectangle = ::ProjectZ::Base::RectangleF::op_Implicit(map->GetField_f_f((position).X, (position).Y))); (__t1->FieldLocked = false); (__t1->CollisionTypes = ::ProjectZ::InGame::Things::Values_CollisionTypes::None); (__t1->MoveCollision = ([&]() { auto __t2 = this; return ::System::Delegate<void(::ProjectZ::InGame::Things::Values_BodyCollision)>::Method((intptr_t)283, __t2, [__t2](::ProjectZ::InGame::Things::Values_BodyCollision __a0) -> void { __t2->OnCollision(__a0); }); }())); return __t1; }()));
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* damageCollider = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, -6.0f, -12.0f, 0.0f, 12.0f, 12.0f, 8.0f, true);
    ([&]() { auto __t3 = ::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent::Index; auto __t4 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent* { auto __t5 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent>())->__ctor(damageCollider, ::ProjectZ::InGame::Things::HitType::Enemy, 4); (__t5->OnDamagedPlayer = ([&]() { auto __t6 = this; return ::System::Delegate<void()>::Method((intptr_t)284, __t6, [__t6]() -> void { __t6->OnDamagedPlayer(); }); }())); return __t5; }())); this->AddComponent(__t3, __t4); }());
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_body));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DrawCSpriteComponent>())->__ctor(this->_sprite, ::ProjectZ::InGame::Things::Values::LayerPlayer)));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawShadowComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawShadowComponent>())->__ctor(this->_body, this->_sprite)));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent>())->__ctor_UpdateTemplate(([&]() { auto __t7 = this; return ::System::Delegate<void()>::Method((intptr_t)285, __t7, [__t7]() -> void { __t7->Update(); }); }()))));
    this->Map->Objects->RegisterAlwaysAnimateObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
    (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Things::ObjSpriteShadow>())->__ctor_Map_GameObject_i_s(map, static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this), ::ProjectZ::InGame::Things::Values::LayerPlayer, __S(924));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossGenieFireball::Update() -> void {
    if ((!this->_useShader))
    {
        return;
    }
    (this->_sprite->SpriteShader = ((::System::fmod_(::ProjectZ::Game1::TotalGameTime, 132.0) < 66.0) ? ::ProjectZ::InGame::Graphics::Resources::DamageSpriteShader0 : static_cast<::ProjectZ::InGame::Graphics::SpriteShader*>(nullptr)));
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossGenieFireball::OnDamagedPlayer() -> void {
    if ((static_cast<::System::Object*>(this->_owner) != static_cast<::System::Object*>(nullptr)))
    {
        this->_owner->OnDamagedPlayer();
    }
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossGenieFireball::ThrowFireball(::Microsoft::Xna::Framework::Vector3 velocity) -> void {
    (this->_body->IgnoresZ = false);
    (this->_body->Velocity = velocity);
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossGenieFireball::SetPosition(::Microsoft::Xna::Framework::Vector3 newPosition) -> void {
    this->EntityPosition->Set_Vector3(newPosition);
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossGenieFireball::OnCollision(::ProjectZ::InGame::Things::Values_BodyCollision collision) -> void {
    this->Map->Objects->DeleteObjects->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
}

// ---- BossSlimeEel.cs
auto ::ProjectZ::InGame::GameObjects::Bosses::BossSlimeEel::__ctor(::ProjectZ::InGame::Map::Map* map, ::Microsoft::Xna::Framework::Vector2 centerPosition, ::ProjectZ::InGame::GameObjects::Bosses::BossSlimeEelSpawn* eelSpawner, ::System::String* saveKey) -> ::ProjectZ::InGame::GameObjects::Bosses::BossSlimeEel* {
    this->_tailParts = ::System::Array<::ProjectZ::InGame::GameObjects::Bosses::BossSlimeEelTail*>::New(5);
    this->_moveDirection = 1;
    this->_lives = ::ProjectZ::InGame::GameObjects::EnemyLives::SlimeEel;
    this->_rotationDir = 1.0f;
    this->_tailDistance = ::System::Array<float>::Of({10.0f, 8.0f, 9.0f});
    this->_savedPosition = ::System::Array<::Microsoft::Xna::Framework::Vector2>::New(30);
    this->_tailPositions = ::System::Array<::Microsoft::Xna::Framework::Vector2>::New(3);
    this->_saveInterval = 33.0f;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->Tags = ::ProjectZ::InGame::Things::Values_GameObjectTag::Enemy);
    (this->_centerPosition = centerPosition);
    (this->_eelSpawner = eelSpawner);
    (this->_saveKey = saveKey);
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f((centerPosition).X, (centerPosition).Y, 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(-16, -16, 32, 32));
    (this->_body = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent* { auto __t1 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent>())->__ctor(this->EntityPosition, -8, -8, 16, 16, 8); (__t1->FieldRectangle = ::ProjectZ::Base::RectangleF::op_Implicit(map->GetField_f_f((centerPosition).X, (centerPosition).Y))); (__t1->FieldLocked = false); (__t1->MoveCollision = ([&]() { auto __t2 = this; return ::System::Delegate<void(::ProjectZ::InGame::Things::Values_BodyCollision)>::Method((intptr_t)344, __t2, [__t2](::ProjectZ::InGame::Things::Values_BodyCollision __a0) -> void { __t2->OnCollision(__a0); }); }())); (__t1->IgnoreHoles = true); return __t1; }()));
    (this->_spriteTail = ::ProjectZ::InGame::Graphics::Resources::GetSprite(__S(963)));
    (this->_spriteTailEnd = ::ProjectZ::InGame::Graphics::Resources::GetSprite(__S(964)));
    (this->_spriteHeart0 = ::ProjectZ::InGame::Graphics::Resources::GetSprite(__S(965)));
    (this->_spriteHeart1 = ::ProjectZ::InGame::Graphics::Resources::GetSprite(__S(966)));
    {
        int32_t i = 0;
        for (; (i < this->_tailParts->get_Length()); (i++))
        {
            if ((i == 0))
            {
                (this->_tailParts->at(i) = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Bosses::BossSlimeEelTail>())->__ctor_Map_BossSlimeEelSpawn_Vector2_i_HitTemplate(this->Map, this->_eelSpawner, this->EntityPosition->get_Position(), 0, ([&]() { auto __t3 = this; return ::System::Delegate<::ProjectZ::InGame::Things::Values_HitCollision(::ProjectZ::InGame::GameObjects::Base::GameObject*, ::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::Things::HitType, int32_t, bool)>::Method((intptr_t)345, __t3, [__t3](::ProjectZ::InGame::GameObjects::Base::GameObject* __a0, ::Microsoft::Xna::Framework::Vector2 __a1, ::ProjectZ::InGame::Things::HitType __a2, int32_t __a3, bool __a4) -> ::ProjectZ::InGame::Things::Values_HitCollision { return __t3->OnHitHeart(__a0, __a1, __a2, __a3, __a4); }); }())));
            }
            else
            {
                (this->_tailParts->at(i) = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Bosses::BossSlimeEelTail>())->__ctor_Map_BossSlimeEelSpawn_Vector2_i_HitTemplate(this->Map, this->_eelSpawner, this->EntityPosition->get_Position(), 0, static_cast<::System::Delegate<::ProjectZ::InGame::Things::Values_HitCollision(::ProjectZ::InGame::GameObjects::Base::GameObject*, ::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::Things::HitType, int32_t, bool)>*>(nullptr)));
            }
            this->_tailParts->at(i)->SetActive(false);
            this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this->_tailParts->at(i)));
        }
    }
    (this->_explosionAnimator = ::ProjectZ::InGame::SaveLoad::AnimatorSaveLoad::LoadAnimator(__S(967), false));
    (this->_animator = ::ProjectZ::InGame::SaveLoad::AnimatorSaveLoad::LoadAnimator(__S(968), false));
    (this->_sprite = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_CPosition(this->EntityPosition));
    (this->_animationComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent>())->__ctor(this->_animator, this->_sprite, ::Microsoft::Xna::Framework::Vector2::get_Zero()));
    (this->_aiComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AiComponent>())->__ctor());
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateSpawn = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t4 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0(); (__t4->Init = ([&]() { auto __t5 = this; return ::System::Delegate<void()>::Method((intptr_t)346, __t5, [__t5]() -> void { __t5->InitSpawn(); }); }())); return __t4; }());
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateSpawnAttack = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t6 = this; return ::System::Delegate<void()>::Method((intptr_t)347, __t6, [__t6]() -> void { __t6->UpdateSpawnAttack(); }); }()));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateStart = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t7 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0(); (__t7->Init = ([&]() { auto __t8 = this; return ::System::Delegate<void()>::Method((intptr_t)348, __t8, [__t8]() -> void { __t8->InitHidden(); }); }())); return __t7; }());
    stateStart->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown>())->__ctor(6500, static_cast<::System::Delegate<void(double)>*>(nullptr), ([&]() { auto __t9 = this; return ::System::Delegate<void()>::Method((intptr_t)349, __t9, [__t9]() -> void { __t9->EndHidden(); }); }()), true)));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateHidden = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t10 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0(); (__t10->Init = ([&]() { auto __t11 = this; return ::System::Delegate<void()>::Method((intptr_t)348, __t11, [__t11]() -> void { __t11->InitHidden(); }); }())); return __t10; }());
    stateHidden->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown>())->__ctor(1000, static_cast<::System::Delegate<void(double)>*>(nullptr), ([&]() { auto __t12 = this; return ::System::Delegate<void()>::Method((intptr_t)349, __t12, [__t12]() -> void { __t12->EndHidden(); }); }()), true)));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateAttack = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t14 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t13 = this; return ::System::Delegate<void()>::Method((intptr_t)350, __t13, [__t13]() -> void { __t13->UpdateAttack(); }); }())); (__t14->Init = ([&]() { auto __t15 = this; return ::System::Delegate<void()>::Method((intptr_t)351, __t15, [__t15]() -> void { __t15->InitAttack(); }); }())); return __t14; }());
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* statePulled = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t17 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t16 = this; return ::System::Delegate<void()>::Method((intptr_t)352, __t16, [__t16]() -> void { __t16->UpdatePulled(); }); }())); (__t17->Init = ([&]() { auto __t18 = this; return ::System::Delegate<void()>::Method((intptr_t)353, __t18, [__t18]() -> void { __t18->InitPulled(); }); }())); return __t17; }());
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateRetreat = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t20 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t19 = this; return ::System::Delegate<void()>::Method((intptr_t)354, __t19, [__t19]() -> void { __t19->UpdateRetreat(); }); }())); (__t20->Init = ([&]() { auto __t21 = this; return ::System::Delegate<void()>::Method((intptr_t)355, __t21, [__t21]() -> void { __t21->InitRetreat(); }); }())); return __t20; }());
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateJumpingOut = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t23 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t22 = this; return ::System::Delegate<void()>::Method((intptr_t)356, __t22, [__t22]() -> void { __t22->UpdateJumpingOut(); }); }())); (__t23->Init = ([&]() { auto __t24 = this; return ::System::Delegate<void()>::Method((intptr_t)357, __t24, [__t24]() -> void { __t24->InitJumpingOut(); }); }())); return __t23; }());
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* statePulledOut = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t26 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t25 = this; return ::System::Delegate<void()>::Method((intptr_t)358, __t25, [__t25]() -> void { __t25->UpdatePulledOut(); }); }())); (__t26->Init = ([&]() { auto __t27 = this; return ::System::Delegate<void()>::Method((intptr_t)359, __t27, [__t27]() -> void { __t27->InitPulledOut(); }); }())); return __t26; }());
    statePulledOut->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerRandomTime>())->__ctor(([&]() { auto __t28 = this; return ::System::Delegate<void()>::Method((intptr_t)360, __t28, [__t28]() -> void { __t28->ChangeDirection(); }); }()), 650, 1000)));
    statePulledOut->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown>())->__ctor(1600, static_cast<::System::Delegate<void(double)>*>(nullptr), ::System::Delegate<void()>::New({static_cast<::System::Object*>(this)}, [=, this]() -> void
        {
            this->_aiComponent->ChangeState(__S(713), false);
            return;
        }), true)));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateBlink = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t29 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0(); (__t29->Init = ([&]() { auto __t30 = this; return ::System::Delegate<void()>::Method((intptr_t)361, __t30, [__t30]() -> void { __t30->InitBlink(); }); }())); return __t29; }());
    stateBlink->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown>())->__ctor(396, ([&]() { auto __t31 = this; return ::System::Delegate<void(double)>::Method((intptr_t)362, __t31, [__t31](double __a0) -> void { __t31->TickBlink(__a0); }); }()), ([&]() { auto __t32 = this; return ::System::Delegate<void()>::Method((intptr_t)363, __t32, [__t32]() -> void { __t32->Explode(); }); }()), true)));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateExplode = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t34 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t33 = this; return ::System::Delegate<void()>::Method((intptr_t)364, __t33, [__t33]() -> void { __t33->UpdateExplode(); }); }())); (__t34->Init = ([&]() { auto __t35 = this; return ::System::Delegate<void()>::Method((intptr_t)365, __t35, [__t35]() -> void { __t35->InitExplode(); }); }())); return __t34; }());
    this->_aiComponent->States->Add(__S(752), stateSpawn);
    this->_aiComponent->States->Add(__S(969), stateSpawnAttack);
    this->_aiComponent->States->Add(__S(970), stateStart);
    this->_aiComponent->States->Add(__S(759), stateHidden);
    this->_aiComponent->States->Add(__S(236), stateAttack);
    this->_aiComponent->States->Add(__S(971), statePulled);
    this->_aiComponent->States->Add(__S(972), stateRetreat);
    this->_aiComponent->States->Add(__S(973), stateJumpingOut);
    this->_aiComponent->States->Add(__S(974), statePulledOut);
    this->_aiComponent->States->Add(__S(713), stateBlink);
    this->_aiComponent->States->Add(__S(832), stateExplode);
    (this->_aiDamageState = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiDamageState* { auto __t36 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiDamageState>())->__ctor(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this), this->_body, this->_aiComponent, this->_sprite, this->_lives, 0, false, false, 396); (__t36->HitMultiplierX = 0.0f); (__t36->HitMultiplierY = 0.0f); (__t36->ExplosionOffsetY = 16); (__t36->BossHitSound = true); (__t36->PlayDeathSound = false); (__t36->PlayDeathExplosions = true); return __t36; }()));
    this->_aiDamageState->AddBossDamageState(([&]() { auto __t37 = this; return ::System::Delegate<void()>::Method((intptr_t)366, __t37, [__t37]() -> void { __t37->OnDeath(); }); }()));
    this->_aiComponent->ChangeState(__S(752), false);
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* damageCollider = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, -6.0f, -6.0f, 0.0f, 12.0f, 12.0f, 8.0f, false);
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* hittableBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, -9.0f, -9.0f, 0.0f, 18.0f, 18.0f, 8.0f, false);
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::AiComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_aiComponent));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_body));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BaseAnimationComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_animationComponent));
    ([&]() { auto __t38 = ::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent::Index; auto __t39 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_hitComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent>())->__ctor(hittableBox, ([&]() { auto __t40 = this; return ::System::Delegate<::ProjectZ::InGame::Things::Values_HitCollision(::ProjectZ::InGame::GameObjects::Base::GameObject*, ::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::Things::HitType, int32_t, bool)>::Method((intptr_t)367, __t40, [__t40](::ProjectZ::InGame::GameObjects::Base::GameObject* __a0, ::Microsoft::Xna::Framework::Vector2 __a1, ::ProjectZ::InGame::Things::HitType __a2, int32_t __a3, bool __a4) -> ::ProjectZ::InGame::Things::Values_HitCollision { return __t40->OnHit(__a0, __a1, __a2, __a3, __a4); }); }())))); this->AddComponent(__t38, __t39); }());
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent>())->__ctor_DrawTemplate_i_CPosition(([&]() { auto __t41 = this; return ::System::Delegate<void(::Microsoft::Xna::Framework::Graphics::SpriteBatch*)>::Method((intptr_t)368, __t41, [__t41](::Microsoft::Xna::Framework::Graphics::SpriteBatch* __a0) -> void { __t41->Draw(__a0); }); }()), ::ProjectZ::InGame::Things::Values::LayerBottom, this->EntityPosition)));
    ([&]() { auto __t42 = ::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent::Index; auto __t43 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_damageField = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent* { auto __t44 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent>())->__ctor(damageCollider, ::ProjectZ::InGame::Things::HitType::Enemy, 6); (__t44->IsActive = false); (__t44->OnDamagedPlayer = ([&]() { auto __t45 = this; return ::System::Delegate<void()>::Method((intptr_t)369, __t45, [__t45]() -> void { __t45->OnDamagedPlayer(); }); }())); return __t44; }()))); this->AddComponent(__t42, __t43); }());
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossSlimeEel::OnDamagedPlayer() -> void {
    (this->_eelSpawner->DealtPlayerDamage = true);
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossSlimeEel::SpawnAttack(int32_t positionIndex) -> void {
    this->SetAttackPosition(positionIndex);
    (this->_attackSound = false);
    (this->_sprite->IsVisible = true);
    this->_animator->Play_s(__S(975));
    this->_aiComponent->ChangeState(__S(969), false);
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossSlimeEel::ToSpawned() -> void {
    this->_aiComponent->ChangeState(__S(970), false);
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossSlimeEel::InitSpawn() -> void {
    (this->_sprite->IsVisible = false);
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossSlimeEel::UpdateSpawnAttack() -> void {
    if (((!this->_attackSound) && (this->_animator->get_CurrentFrameIndex() == 2)))
    {
        (this->_attackSound = true);
        ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(947), true, 1.0f, 0.0f, false, 0.0f);
    }
    if ((!this->_animator->IsPlaying))
    {
        this->_aiComponent->ChangeState(__S(752), false);
    }
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossSlimeEel::InitExplode() -> void {
    ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(333), true, 1.0f, 0.0f, false, 0.0f);
    this->_explosionAnimator->Play_s(__S(96));
    (this->_isFullyOut = false);
    (this->_sprite->IsVisible = false);
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossSlimeEel::UpdateExplode() -> void {
    ::Microsoft::Xna::Framework::Rectangle collisionRect = this->_explosionAnimator->CollisionRectangle;
    if ((collisionRect != ::Microsoft::Xna::Framework::Rectangle::get_Empty()))
    {
        ::ProjectZ::Base::Box collisionBox = ::ProjectZ::Base::Box((this->EntityPosition->get_X() + static_cast<float>((collisionRect).X)), (this->EntityPosition->get_Y() + static_cast<float>((collisionRect).Y)), 0.0f, static_cast<float>((collisionRect).Width), static_cast<float>((collisionRect).Height), 16.0f);
        if ((collisionBox).Intersects(::ProjectZ::InGame::Map::MapManager::ObjLink->get_Body()->BodyBox->Box))
        {
            ::ProjectZ::InGame::Map::MapManager::ObjLink->HitPlayer_Box_HitType_i_f_i_d_b_b(collisionBox, ::ProjectZ::InGame::Things::HitType::Bomb, 6, 1.75f, -1, 0.0, false, false);
        }
    }
    this->_explosionAnimator->Update();
    if ((!this->_explosionAnimator->IsPlaying))
    {
        this->_aiComponent->ChangeState(__S(759), false);
    }
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossSlimeEel::InitBlink() -> void {
    (this->_damageField->IsActive = false);
    (this->_body->VelocityTarget = ::Microsoft::Xna::Framework::Vector2::get_Zero());
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossSlimeEel::TickBlink(double counter) -> void {
    (this->_sprite->SpriteShader = ((::System::fmod_((396.0 - counter), 132.0) < 66.0) ? ::ProjectZ::InGame::Graphics::Resources::DamageSpriteShader0 : static_cast<::ProjectZ::InGame::Graphics::SpriteShader*>(nullptr)));
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossSlimeEel::Explode() -> void {
    this->_aiComponent->ChangeState(__S(832), false);
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossSlimeEel::InitJumpingOut() -> void {
    ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(947), true, 1.0f, 0.0f, false, 0.0f);
    this->_animator->Play_s(__S(976));
    (this->_body->VelocityTarget = ((static_cast<float>(this->_moveDirection) * ::Microsoft::Xna::Framework::Vector2(0.0f, 1.0f)) * 1.5f));
    (this->_moveRotation = ((this->_moveDirection != 1) ? 3.1415927f : 0.0f));
    (this->_isFullyOut = true);
    {
        int32_t i = 0;
        for (; (i < this->_savedPosition->get_Length()); (i++))
        {
            (this->_savedPosition->at(i) = this->_startPosition);
        }
    }
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossSlimeEel::UpdateJumpingOut() -> void {
    float distance = ::System::Math::Abs(((this->_startPosition).Y - this->EntityPosition->get_Y()));
    float tailState = (1.0f - ::System::Math::Clamp((distance / 48.0f), 0.0f, 1.0f));
    this->_eelSpawner->SetTailState(tailState);
    if ((distance > 48.0f))
    {
        this->_aiComponent->ChangeState(__S(974), false);
    }
    this->UpdateTailPositions();
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossSlimeEel::ChangeDirection() -> void {
    (this->_rotationDir = (-this->_rotationDir));
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossSlimeEel::OnCollision(::ProjectZ::InGame::Things::Values_BodyCollision collision) -> void {
    (this->_moveRotation += 3.1415927f);
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossSlimeEel::InitPulledOut() -> void {
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossSlimeEel::UpdatePulledOut() -> void {
    (this->_moveRotation += ((this->_rotationDir * ::ProjectZ::Game1::TimeMultiplier) * 0.1f));
    ::Microsoft::Xna::Framework::Vector2 newVelocity = (::Microsoft::Xna::Framework::Vector2((-::System::MathF::Sin(this->_moveRotation)), ::System::MathF::Cos(this->_moveRotation)) * 0.75f);
    (this->_body->VelocityTarget = newVelocity);
    this->UpdateTailPositions();
    while ((this->_moveRotation < 6.2831855f))
    {
        (this->_moveRotation += 6.2831855f);
    }
    int32_t animationIndex = (static_cast<int32_t>(((static_cast<double>(this->_moveRotation) + 0.39269908169872414) / 0.7853981852531433)) % 8);
    if (((animationIndex % 2) == 0))
    {
        if (((animationIndex == 0) || (animationIndex == 4)))
        {
            this->_animator->Play_s(__S(976));
        }
        else
        {
            this->_animator->Play_s(__S(977));
        }
    }
    else
    {
        this->_animationComponent->set_MirroredH((animationIndex > 4));
        this->_animationComponent->set_MirroredV(((animationIndex != 1) && (animationIndex != 7)));
        this->_animator->Play_s(__S(978));
    }
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossSlimeEel::OnDeath() -> void {
    ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(717), true, 1.0f, 0.0f, false, 0.0f);
    this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Things::ObjItem>())->__ctor_Map_i_i_s_s_s_s_b(this->Map, (static_cast<int32_t>(this->EntityPosition->get_X()) - 8), (static_cast<int32_t>(this->EntityPosition->get_Y()) - 8), __S(691), __S(979), __S(438), static_cast<::System::String*>(nullptr), false)));
    ::ProjectZ::Game1::GameManager->SaveManager->SetString(this->_saveKey, __S(73));
    this->DespawnObjects();
    if ((!this->_eelSpawner->DealtPlayerDamage))
    {
        ::ProjectZ::InGame::SaveLoad::AchievementManager::Earn(69, true);
    }
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossSlimeEel::DespawnObjects() -> void {
    this->Map->Objects->DeleteObjects->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
    {
        int32_t i = 0;
        for (; (i < this->_tailParts->get_Length()); (i++))
        {
            this->Map->Objects->DeleteObjects->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this->_tailParts->at(i)));
        }
    }
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossSlimeEel::UpdateTail() -> void {
    float distance = ::System::Math::Abs(((this->_startPosition).Y - this->EntityPosition->get_Y()));
    float tailState = (1.0f - ::System::Math::Clamp((distance / 80.0f), 0.0f, 1.0f));
    this->_eelSpawner->SetTailState(tailState);
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossSlimeEel::InitRetreat() -> void {
    (this->_retreatCount = 0.0);
    (this->_moveSpeed = 0.0625f);
    this->_animator->Play_s(__S(980));
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossSlimeEel::UpdateRetreat() -> void {
    if (this->_isDead)
    {
        return;
    }
    (this->_retreatCount += static_cast<double>(::ProjectZ::Game1::DeltaTime));
    ::Microsoft::Xna::Framework::Vector2 direction = (this->_startPosition - this->EntityPosition->get_Position());
    if ((this->_retreatCount > 1500.0))
    {
        (this->_moveSpeed = ::ProjectZ::InGame::GameObjects::Base::AnimationHelper::MoveToTarget_f_f_f(this->_moveSpeed, 1.0f, (0.05f * ::ProjectZ::Game1::TimeMultiplier)));
    }
    float moveDistance = (this->_moveSpeed * ::ProjectZ::Game1::TimeMultiplier);
    if (((direction).Length() > moveDistance))
    {
        (direction).Normalize();
        this->EntityPosition->Offset((direction * moveDistance));
    }
    else
    {
        (this->_attackOut = false);
        this->EntityPosition->Set_Vector2(this->_startPosition);
        this->_aiComponent->ChangeState(__S(759), false);
    }
    this->UpdateTail();
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossSlimeEel::InitPulled() -> void {
    (this->_damageField->IsActive = false);
    (this->_attackOut = true);
    (this->_pullSound = 0.0f);
    this->_animator->Play_s(__S(976));
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossSlimeEel::UpdatePulled() -> void {
    if (this->_isDead)
    {
        return;
    }
    if ((!::ProjectZ::InGame::Map::MapManager::ObjLink->Hookshot->IsMoving))
    {
        this->FinishPull();
    }
    this->UpdateTail();
    (this->_pullSound += ::ProjectZ::Game1::DeltaTime);
    if ((this->_pullSound > 75.0f))
    {
        (this->_pullSound -= 75.0f);
        ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(981), true, 1.0f, 0.0f, false, 0.0f);
    }
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossSlimeEel::FinishPull() -> void {
    ::ProjectZ::InGame::Map::MapManager::ObjLink->Hookshot->get_HookshotPosition()->PositionChangedDict->Remove(::System::TypeOf<::ProjectZ::InGame::GameObjects::Bosses::BossSlimeEel>());
    this->_aiComponent->ChangeState(__S(972), false);
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossSlimeEel::InitAttack() -> void {
    this->SetAttackPosition(::ProjectZ::Game1::RandomNumber->Next(0, 4));
    {
        int32_t i = 0;
        for (; (i < this->_tailParts->get_Length()); (i++))
        {
            this->_tailParts->at(i)->SetActive(true);
        }
    }
    (this->_damageField->IsActive = true);
    (this->_sprite->IsVisible = true);
    this->_animator->Play_s(__S(236));
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossSlimeEel::SetAttackPosition(int32_t index_) -> void {
    (this->_moveDirection = ((index_ < 2) ? 1 : -1));
    ::Microsoft::Xna::Framework::Vector2 spawnPosition = ::Microsoft::Xna::Framework::Vector2(((this->_centerPosition).X + static_cast<float>((((index_ % 2) == 0) ? -32 : 32))), ((this->_centerPosition).Y + static_cast<float>(((index_ < 2) ? -56 : 56))));
    this->_animationComponent->set_MirroredV((index_ >= 2));
    this->_animationComponent->set_MirroredH((index_ >= 2));
    this->EntityPosition->Set_Vector2(spawnPosition);
    (this->_startPosition = spawnPosition);
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossSlimeEel::UpdateAttack() -> void {
    if (((!this->_attackSound) && (this->_animator->get_CurrentFrameIndex() == 3)))
    {
        (this->_attackSound = true);
        ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(947), true, 1.0f, 0.0f, false, 0.0f);
    }
    if ((!this->_animator->IsPlaying))
    {
        this->_aiComponent->ChangeState(__S(759), false);
    }
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossSlimeEel::InitHidden() -> void {
    (this->_sprite->IsVisible = false);
    this->_eelSpawner->SetTailIsMoving(true);
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossSlimeEel::EndHidden() -> void {
    (this->_attackSound = false);
    this->_aiComponent->ChangeState(__S(236), false);
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossSlimeEel::Draw(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch) -> void {
    if ((static_cast<::System::Object*>(this->_sprite->SpriteShader) != static_cast<::System::Object*>(nullptr)))
    {
        spriteBatch->End();
        ::ProjectZ::InGame::Map::ObjectManager::SpriteBatchBegin(spriteBatch, this->_sprite->SpriteShader);
    }
    if (this->_attackOut)
    {
        {
            int32_t i = 0;
            for (; (i < 5); (i++))
            {
                ::Microsoft::Xna::Framework::Vector2 centerPosition = ::Microsoft::Xna::Framework::Vector2(this->EntityPosition->get_X(), (this->EntityPosition->get_Y() + static_cast<float>(((14 + (i * 14)) * (-this->_moveDirection)))));
                ::Microsoft::Xna::Framework::Vector2 position = ::Microsoft::Xna::Framework::Vector2(((centerPosition).X - 8.0f), ((centerPosition).Y - 8.0f));
                this->_tailParts->at(i)->EntityPosition->Set_Vector2(centerPosition);
                if ((((this->_moveDirection == 1) && (((position).Y + 16.0f) < (this->_startPosition).Y)) || ((this->_moveDirection == -1) && ((position).Y > (this->_startPosition).Y))))
                {
                    continue;
                }
                ::ProjectZ::InGame::Graphics::DictAtlasEntry* sprite = this->_spriteTail;
                if ((i == 0))
                {
                    (sprite = ((::System::fmod_(::ProjectZ::Game1::TotalGameTime, 533.3333129882812) < 266.6666564941406) ? this->_spriteHeart0 : this->_spriteHeart1));
                }
                ::ProjectZ::InGame::Graphics::DrawHelper::DrawNormalized_SpriteBatch_DictAtlasEntry_Vector2_Color(spriteBatch, sprite, position, ::Microsoft::Xna::Framework::Color::get_White());
            }
        }
    }
    if (this->_isFullyOut)
    {
        {
            int32_t i = (this->_tailPositions->get_Length() - 1);
            for (; (i >= 0); (i--))
            {
                ::ProjectZ::InGame::Graphics::DictAtlasEntry* sprite = ((i == 2) ? this->_spriteTailEnd : this->_spriteTail);
                ::Microsoft::Xna::Framework::Vector2 position = ::Microsoft::Xna::Framework::Vector2(((this->_tailPositions->at(i)).X - 8.0f), ((this->_tailPositions->at(i)).Y - 8.0f));
                ::ProjectZ::InGame::Graphics::DrawHelper::DrawNormalized_SpriteBatch_DictAtlasEntry_Vector2_Color(spriteBatch, sprite, position, ::Microsoft::Xna::Framework::Color::get_White());
            }
        }
    }
    this->_sprite->Draw(spriteBatch);
    if ((static_cast<::System::Object*>(this->_sprite->SpriteShader) != static_cast<::System::Object*>(nullptr)))
    {
        spriteBatch->End();
        ::ProjectZ::InGame::Map::ObjectManager::SpriteBatchBegin(spriteBatch, static_cast<::ProjectZ::InGame::Graphics::SpriteShader*>(nullptr));
    }
    if (this->_explosionAnimator->IsPlaying)
    {
        this->_explosionAnimator->Draw(spriteBatch, this->EntityPosition->get_Position(), ::Microsoft::Xna::Framework::Color::get_White());
    }
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossSlimeEel::OnHitHeart(::ProjectZ::InGame::GameObjects::Base::GameObject* originObject, ::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::Things::HitType hitType, int32_t damage, bool pieceOfPower) -> ::ProjectZ::InGame::Things::Values_HitCollision {
    if (((!this->_attackOut) || ((hitType & ::ProjectZ::InGame::Things::HitType::Sword) == static_cast<::ProjectZ::InGame::Things::HitType>(0))))
    {
        return ::ProjectZ::InGame::Things::Values_HitCollision::None;
    }
    (damage = 1);
    bool wasAlive = (this->_aiDamageState->CurrentLives > 0);
    ::ProjectZ::InGame::Things::Values_HitCollision hitReturn = this->_aiDamageState->OnHit(originObject, direction, hitType, damage, false);
    if (((this->_aiDamageState->CurrentLives <= 0) && wasAlive))
    {
        ::ProjectZ::Game1::AudioManager->SetMusicFadeTransition(93, 2, 350.0f);
        ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(689), true, 1.0f, 0.0f, false, 0.0f);
        ::ProjectZ::Game1::GameManager->StartDialogPath(__S(982));
        this->_eelSpawner->ToDespawn();
        (this->_damageField->IsActive = false);
        (this->_hitComponent->IsActive = false);
        for (::ProjectZ::InGame::GameObjects::Bosses::BossSlimeEelTail* part : ::System::iter(*(this->_tailParts)))
        {
            if ((static_cast<::System::Object*>(part) != static_cast<::System::Object*>(nullptr)))
            {
                part->SetActive(false);
            }
        }
        ::ProjectZ::InGame::Map::MapManager::ObjLink->Hookshot->get_HookshotPosition()->PositionChangedDict->Remove(::System::TypeOf<::ProjectZ::InGame::GameObjects::Bosses::BossSlimeEel>());
        (this->_body->VelocityTarget = ::Microsoft::Xna::Framework::Vector2::get_Zero());
        (this->_isDead = true);
    }
    return hitReturn;
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossSlimeEel::OnHit(::ProjectZ::InGame::GameObjects::Base::GameObject* originObject, ::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::Things::HitType hitType, int32_t damage, bool pieceOfPower) -> ::ProjectZ::InGame::Things::Values_HitCollision {
    if ((((::System::String::op_Equality(this->_aiComponent->CurrentStateId, __S(236)) && (0 < this->_animator->get_CurrentFrameIndex())) && (this->_animator->get_CurrentFrameIndex() < 4)) && (hitType == ::ProjectZ::InGame::Things::HitType::Hookshot)))
    {
        (this->_hockshotPosition = ::ProjectZ::InGame::Map::MapManager::ObjLink->Hookshot->get_HookshotPosition()->get_Position());
        (this->_hookshotOffset = (this->EntityPosition->get_Position() - this->_hockshotPosition));
        if (((this->_aiDamageState->CurrentLives <= 4) && (::ProjectZ::Game1::RandomNumber->Next(0, 10) < 5)))
        {
            this->_aiComponent->ChangeState(__S(973), false);
        }
        else
        {
            ::ProjectZ::InGame::Map::MapManager::ObjLink->Hookshot->get_HookshotPosition()->AddPositionListener(::System::TypeOf<::ProjectZ::InGame::GameObjects::Bosses::BossSlimeEel>(), ([&]() { auto __t1 = this; return ::System::Delegate<void(::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition*)>::Method((intptr_t)370, __t1, [__t1](::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition* __a0) -> void { __t1->OnPositionChange(__a0); }); }()));
            this->_aiComponent->ChangeState(__S(971), false);
        }
        this->_eelSpawner->SetTailIsMoving(false);
        this->_eelSpawner->ChangeRotation();
        return ::ProjectZ::InGame::Things::Values_HitCollision::Blocking;
    }
    if (::System::String::op_Equality(this->_aiComponent->CurrentStateId, __S(236)))
    {
        return ::ProjectZ::InGame::Things::Values_HitCollision::RepellingParticle;
    }
    if (((!this->_isFullyOut) && (!this->_attackOut)))
    {
        return ::ProjectZ::InGame::Things::Values_HitCollision::None;
    }
    return ::ProjectZ::InGame::Things::Values_HitCollision::RepellingParticle;
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossSlimeEel::OnPositionChange(::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition* position) -> void {
    ::Microsoft::Xna::Framework::Vector2 newPosition = (position->get_Position() + this->_hookshotOffset);
    this->EntityPosition->Set_Vector2(newPosition);
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossSlimeEel::UpdateTailPositions() -> void {
    this->SavePosition();
    float indexCount = (static_cast<float>(this->_saveIndex) + (this->_saveCounter / this->_saveInterval));
    float timeDiff = (this->_saveCounter + (this->_saveInterval * 1000.0f));
    {
        int32_t i = 0;
        for (; (i < this->_tailPositions->get_Length()); (i++))
        {
            (indexCount -= this->_tailDistance->at(i));
            if ((indexCount < 0.0f))
            {
                (indexCount += static_cast<float>(this->_savedPosition->get_Length()));
            }
            (timeDiff -= (this->_tailDistance->at(i) * this->_saveInterval));
            int32_t index_ = static_cast<int32_t>(indexCount);
            (this->_tailPositions->at(i) = ::Microsoft::Xna::Framework::Vector2::Lerp(this->_savedPosition->at(index_), this->_savedPosition->at(((index_ + 1) % this->_savedPosition->get_Length())), (::System::fmod_(timeDiff, this->_saveInterval) / this->_saveInterval)));
        }
    }
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossSlimeEel::SavePosition() -> void {
    ::Microsoft::Xna::Framework::Vector2 position = (this->EntityPosition->get_Position() + (this->_body->VelocityTarget * (::ProjectZ::Game1::DeltaTime / 16.6667f)));
    (this->_saveCounter += ::ProjectZ::Game1::DeltaTime);
    float diff = ::System::fmod_(this->_saveCounter, this->_saveInterval);
    int32_t updateSteps = static_cast<int32_t>((this->_saveCounter / this->_saveInterval));
    (this->_saveIndex = ((this->_saveIndex + updateSteps) % this->_savedPosition->get_Length()));
    int32_t index_ = this->_saveIndex;
    float currentDirection = this->_moveRotation;
    while ((this->_saveCounter >= this->_saveInterval))
    {
        (this->_saveCounter -= this->_saveInterval);
        (index_--);
        if ((index_ < 0))
        {
            (index_ = (this->_savedPosition->get_Length() - 1));
        }
        ::Microsoft::Xna::Framework::Vector2 vecDir = ::Microsoft::Xna::Framework::Vector2(static_cast<float>(::System::Math::Sin(static_cast<double>(currentDirection))), static_cast<float>(::System::Math::Cos(static_cast<double>(currentDirection))));
        (this->_savedPosition->at(index_) = (position - (vecDir * (diff / 16.6667f))));
        (position = this->_savedPosition->at(index_));
        (diff = this->_saveInterval);
        (currentDirection -= ((static_cast<float>(this->_moveDirection) * 0.025f) * (this->_saveInterval / 16.6667f)));
    }
}

// ---- EnemyCheepCheep.cs
auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyCheepCheep::__ctor_0() -> ::ProjectZ::InGame::GameObjects::Enemies::EnemyCheepCheep* {
    this->_lives = ::ProjectZ::InGame::GameObjects::EnemyLives::CheepCheep;
    this->_dropIndex = 2;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_s(__S(1112));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyCheepCheep::__ctor_Map_i_i_i_b(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY, int32_t dir, bool canJump) -> ::ProjectZ::InGame::GameObjects::Enemies::EnemyCheepCheep* {
    this->_lives = ::ProjectZ::InGame::GameObjects::EnemyLives::CheepCheep;
    this->_dropIndex = 2;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->Tags = ::ProjectZ::InGame::Things::Values_GameObjectTag::Enemy);
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>((posX + 8)), static_cast<float>((posY + 16)), 0.0f));
    (this->ResetPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>((posX + 8)), static_cast<float>((posY + 16)), 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(-8, -16, 16, 16));
    (this->CanReset = true);
    (this->OnReset = ([&]() { auto __t1 = this; return ::System::Delegate<void()>::Method((intptr_t)617, __t1, [__t1]() -> void { __t1->Reset(); }); }()));
    (this->_dir = dir);
    (this->_canJump = canJump);
    (this->_movementSpeed = (canJump ? 0.75f : 0.5f));
    (this->_animator = ::ProjectZ::InGame::SaveLoad::AnimatorSaveLoad::LoadAnimator(__S(1113), false));
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite* sprite = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_CPosition(this->EntityPosition);
    ::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent* animationComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent>())->__ctor(this->_animator, sprite, ::Microsoft::Xna::Framework::Vector2(-8.0f, -16.0f));
    (this->_body = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent* { auto __t2 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent>())->__ctor(this->EntityPosition, -8, -12, 16, 10, 8); (__t2->MoveCollision = ([&]() { auto __t3 = this; return ::System::Delegate<void(::ProjectZ::InGame::Things::Values_BodyCollision)>::Method((intptr_t)618, __t3, [__t3](::ProjectZ::InGame::Things::Values_BodyCollision __a0) -> void { __t3->OnCollision(__a0); }); }())); (__t2->CollisionTypes = static_cast<::ProjectZ::InGame::Things::Values_CollisionTypes>(1048577)); (__t2->AvoidTypes = ::ProjectZ::InGame::Things::Values_CollisionTypes::NPCWall); (__t2->FieldRectangle = ::ProjectZ::Base::RectangleF::op_Implicit(map->GetField_i_i(posX, posY))); (__t2->DragAir = 0.8f); (__t2->Gravity2DWater = 0.0f); return __t2; }()));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateMoving = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0();
    if (this->_canJump)
    {
        stateMoving->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerRandomTime>())->__ctor(([&]() { auto __t4 = this; return ::System::Delegate<void()>::Method((intptr_t)619, __t4, [__t4]() -> void { __t4->ToMoving(); }); }()), 350, 1250)));
        stateMoving->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerRandomTime>())->__ctor(([&]() { auto __t5 = this; return ::System::Delegate<void()>::Method((intptr_t)620, __t5, [__t5]() -> void { __t5->ToJump(); }); }()), 750, 1250)));
    }
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* statePause = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0();
    statePause->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown>())->__ctor(700, static_cast<::System::Delegate<void(double)>*>(nullptr), ([&]() { auto __t6 = this; return ::System::Delegate<void()>::Method((intptr_t)619, __t6, [__t6]() -> void { __t6->ToMoving(); }); }()), true)));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateJumping = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0();
    stateJumping->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown>())->__ctor(1500, ([&]() { auto __t7 = this; return ::System::Delegate<void(double)>::Method((intptr_t)621, __t7, [__t7](double __a0) -> void { __t7->UpdateJump(__a0); }); }()), ([&]() { auto __t8 = this; return ::System::Delegate<void()>::Method((intptr_t)622, __t8, [__t8]() -> void { __t8->EndJump(); }); }()), true)));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateDead = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t9 = this; return ::System::Delegate<void()>::Method((intptr_t)623, __t9, [__t9]() -> void { __t9->UpdateDeath(); }); }()));
    (this->_aiComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AiComponent>())->__ctor());
    this->_aiComponent->States->Add(__S(709), stateMoving);
    this->_aiComponent->States->Add(__S(1114), statePause);
    this->_aiComponent->States->Add(__S(940), stateJumping);
    this->_aiComponent->States->Add(__S(945), stateDead);
    (this->_damageState = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiDamageState* { auto __t10 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiDamageState>())->__ctor(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this), this->_body, this->_aiComponent, sprite, this->_lives, this->_dropIndex, true, true, 396); (__t10->HitMultiplierX = 3.0f); (__t10->HitMultiplierY = 2.0f); (__t10->FlameOffset = ::Microsoft::Xna::Framework::Point(0, 2)); (__t10->OnBurn = ([&]() { auto __t11 = this; return ::System::Delegate<void()>::Method((intptr_t)624, __t11, [__t11]() -> void { __t11->OnBurn(); }); }())); return __t10; }()));
    this->ToMoving();
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* hittableBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, -8.0f, -14.0f, 0.0f, 16.0f, 12.0f, 8.0f, false);
    (this->_damageBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, -5.0f, -8.0f, 0.0f, 10.0f, 8.0f, 4.0f, false));
    (this->_headJumpBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, -6.0f, -16.0f, 0.0f, 12.0f, 6.0f, 8.0f, false));
    ([&]() { auto __t12 = ::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent::Index; auto __t13 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_damageField = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent>())->__ctor(this->_damageBox, ::ProjectZ::InGame::Things::HitType::Enemy, 2))); this->AddComponent(__t12, __t13); }());
    ([&]() { auto __t14 = ::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent::Index; auto __t15 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_hitComponent = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent* { auto __t17 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent>())->__ctor(hittableBox, ([&]() { auto __t16 = this; return ::System::Delegate<::ProjectZ::InGame::Things::Values_HitCollision(::ProjectZ::InGame::GameObjects::Base::GameObject*, ::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::Things::HitType, int32_t, bool)>::Method((intptr_t)625, __t16, [__t16](::ProjectZ::InGame::GameObjects::Base::GameObject* __a0, ::Microsoft::Xna::Framework::Vector2 __a1, ::ProjectZ::InGame::Things::HitType __a2, int32_t __a3, bool __a4) -> ::ProjectZ::InGame::Things::Values_HitCollision { return __t16->OnHit(__a0, __a1, __a2, __a3, __a4); }); }())); (__t17->BoomerangMultiplier = true); return __t17; }()))); this->AddComponent(__t14, __t15); }());
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_body));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::AiComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_aiComponent));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BaseAnimationComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(animationComponent));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent>())->__ctor_UpdateTemplate(([&]() { auto __t18 = this; return ::System::Delegate<void()>::Method((intptr_t)626, __t18, [__t18]() -> void { __t18->Update(); }); }()))));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawComponent>())->__ctor_BodyComponent_CSprite_i(this->_body, sprite, ::ProjectZ::InGame::Things::Values::LayerPlayer)));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyCheepCheep::Reset() -> void {
    this->_animator->Continue();
    (this->_damageField->IsActive = true);
    (this->_hitComponent->IsActive = true);
    this->_aiComponent->ChangeState(__S(709), false);
    this->_aiComponent->ChangeState(__S(709), false);
    this->ToMoving();
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyCheepCheep::OnBurn() -> void {
    this->_animator->Pause();
    (this->_damageField->IsActive = false);
    (this->_hitComponent->IsActive = false);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyCheepCheep::OnHit(::ProjectZ::InGame::GameObjects::Base::GameObject* originObject, ::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::Things::HitType hitType, int32_t damage, bool pieceOfPower) -> ::ProjectZ::InGame::Things::Values_HitCollision {
    (this->_body->IgnoresZ = false);
    return this->_damageState->OnHit(originObject, direction, hitType, damage, pieceOfPower);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyCheepCheep::Init() -> void {
    if ((((this->_dir % 2) != 0) && !::System::nullable_eq(::ProjectZ::InGame::Map::MapManager::ObjLink->NextMapPositionStart, ::System::Nullable<::Microsoft::Xna::Framework::Vector2>{})))
    {
        this->_animator->Play_s(::System::String::Concat(__S(1041), ::System::ToStr(((this->EntityPosition->get_X() > ((::ProjectZ::InGame::Map::MapManager::ObjLink->NextMapPositionStart).get_Value()).X) ? 0 : 2))));
    }
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyCheepCheep::ToMoving() -> void {
    this->_aiComponent->ChangeState(__S(709), false);
    (this->_body->VelocityTarget = (::ProjectZ::InGame::GameObjects::Base::AnimationHelper::DirectionOffset->at(this->_dir) * this->_movementSpeed));
    if (((this->_dir % 2) == 0))
    {
        this->_animator->Play_s(::System::String::Concat(__S(1041), ::System::ToStr(this->_dir)));
    }
    (this->_dir = ((this->_dir + 2) % 4));
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyCheepCheep::ToPausing() -> void {
    this->_aiComponent->ChangeState(__S(1114), false);
    (this->_body->VelocityTarget = ::Microsoft::Xna::Framework::Vector2::get_Zero());
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyCheepCheep::ToJump() -> void {
    (this->_body->IgnoresZ = true);
    (this->_body->VelocityTarget = ::Microsoft::Xna::Framework::Vector2::get_Zero());
    this->_aiComponent->ChangeState(__S(940), false);
    ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(1115), true, 1.0f, 0.0f, false, 0.0f);
    (this->_damageBox->OffsetY += 8.0f);
    ((this->_damageBox->Box).Height -= 8.0f);
    (this->_jumpStart = this->EntityPosition->get_Position());
    ::Microsoft::Xna::Framework::Point position = ::Microsoft::Xna::Framework::Point(static_cast<int32_t>((this->_jumpStart).X), static_cast<int32_t>((this->_jumpStart).Y));
    ::ProjectZ::InGame::GameObjects::Effects::ObjAnimator* splashAnimator = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Effects::ObjAnimator>())->__ctor_Map_i_i_i_i_i_s_s_b(this->_body->Owner->Map, (position).X, ((position).Y - 14), 0, 3, 1, __S(693), __S(96), true);
    this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(splashAnimator));
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyCheepCheep::Update() -> void {
    if ((((!this->_stomped) && ((this->_headJumpBox->Box).get_Bottom() >= (::ProjectZ::InGame::Map::MapManager::ObjLink->get_Body()->BodyBox->Box).get_Bottom())) && (this->_headJumpBox->Box).Intersects(::ProjectZ::InGame::Map::MapManager::ObjLink->get_Body()->BodyBox->Box)))
    {
        ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(1116), true, 1.0f, 0.0f, false, 0.0f);
        ((::ProjectZ::InGame::Map::MapManager::ObjLink->get_Body()->Velocity).Y = -1.0f);
        this->_aiComponent->ChangeState(__S(945), false);
        this->_animator->Play_s(::System::String::Concat(__S(1117), ::System::ToStr(this->_dir)));
        (this->_body->VelocityTarget = ::Microsoft::Xna::Framework::Vector2::get_Zero());
        (this->_body->IgnoresZ = false);
        (this->_body->Gravity2DWater = 0.05f);
        (this->_body->CollisionTypes = ::ProjectZ::InGame::Things::Values_CollisionTypes::None);
        (this->_damageField->IsActive = false);
        (this->_stomped = true);
    }
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyCheepCheep::UpdateJump(double time_) -> void {
    ::Microsoft::Xna::Framework::Vector2 newPosition = (this->_jumpStart - (::Microsoft::Xna::Framework::Vector2(0.0f, 64.0f) * ::System::MathF::Sin((static_cast<float>((time_ / 1500.0)) * 3.1415927f))));
    this->EntityPosition->Set_Vector2(newPosition);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyCheepCheep::EndJump() -> void {
    (this->_damageBox->OffsetY -= 8.0f);
    ((this->_damageBox->Box).Height += 8.0f);
    (this->_body->IgnoresZ = false);
    this->UpdateJump(1500.0);
    this->ToMoving();
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyCheepCheep::UpdateDeath() -> void {
    if (((this->_body->CurrentFieldState & ::ProjectZ::InGame::Map::MapStates_FieldStates::DeepWater) != static_cast<::ProjectZ::InGame::Map::MapStates_FieldStates>(0)))
    {
        (this->_body->CollisionTypes = ::ProjectZ::InGame::Things::Values_CollisionTypes::Normal);
    }
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyCheepCheep::OnCollision(::ProjectZ::InGame::Things::Values_BodyCollision direction) -> void {
    if ((::System::String::op_Equality(this->_aiComponent->CurrentStateId, __S(945)) && ((direction & ::ProjectZ::InGame::Things::Values_BodyCollision::Vertical) != static_cast<::ProjectZ::InGame::Things::Values_BodyCollision>(0))))
    {
        this->_damageState->OnHit(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(::ProjectZ::InGame::Map::MapManager::ObjLink), ::Microsoft::Xna::Framework::Vector2(0.0f, 1.0f), ::ProjectZ::InGame::Things::HitType::Sword1, 1, false);
        return;
    }
    if (((direction & ::ProjectZ::InGame::Things::Values_BodyCollision::Vertical) != static_cast<::ProjectZ::InGame::Things::Values_BodyCollision>(0)))
    {
        ((this->_body->Velocity).Y = 0.0f);
    }
    if (!::System::String::op_Equality(this->_aiComponent->CurrentStateId, __S(709)))
    {
        return;
    }
    if (this->_canJump)
    {
        this->ToMoving();
    }
    else
    {
        this->ToPausing();
    }
}

// ---- EnemyGoomba.cs
auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyGoomba::__ctor_0() -> ::ProjectZ::InGame::GameObjects::Enemies::EnemyGoomba* {
    this->_fadeTime = 75;
    this->_lives = ::ProjectZ::InGame::GameObjects::EnemyLives::Goomba;
    this->_dropIndex = 2;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_s(__S(1172));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyGoomba::__ctor_Map_i_i(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY) -> ::ProjectZ::InGame::GameObjects::Enemies::EnemyGoomba* {
    this->_fadeTime = 75;
    this->_lives = ::ProjectZ::InGame::GameObjects::EnemyLives::Goomba;
    this->_dropIndex = 2;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->Tags = ::ProjectZ::InGame::Things::Values_GameObjectTag::Enemy);
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>((posX + 8)), static_cast<float>((posY + 16)), 0.0f));
    (this->ResetPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>((posX + 8)), static_cast<float>((posY + 16)), 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(-8, -16, 16, 16));
    (this->CanReset = true);
    (this->OnReset = ([&]() { auto __t1 = this; return ::System::Delegate<void()>::Method((intptr_t)754, __t1, [__t1]() -> void { __t1->Reset(); }); }()));
    (this->_animator = ::ProjectZ::InGame::SaveLoad::AnimatorSaveLoad::LoadAnimator(__S(1173), false));
    this->_animator->Play_s(__S(232));
    (this->_sprite = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_CPosition(this->EntityPosition));
    ::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent* animationComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent>())->__ctor(this->_animator, this->_sprite, ::Microsoft::Xna::Framework::Vector2(-8.0f, static_cast<float>((this->Map->Is2dMap ? -14 : -16))));
    (this->_body = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent* { auto __t2 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent>())->__ctor(this->EntityPosition, -6, -12, 12, 12, 8); (__t2->MoveCollision = ([&]() { auto __t3 = this; return ::System::Delegate<void(::ProjectZ::InGame::Things::Values_BodyCollision)>::Method((intptr_t)755, __t3, [__t3](::ProjectZ::InGame::Things::Values_BodyCollision __a0) -> void { __t3->OnCollision(__a0); }); }())); (__t2->CollisionTypes = static_cast<::ProjectZ::InGame::Things::Values_CollisionTypes>(1048721)); (__t2->AvoidTypes = ::ProjectZ::InGame::Things::Values_CollisionTypes::Hole); (__t2->FieldRectangle = ::ProjectZ::Base::RectangleF::op_Implicit(map->GetField_i_i(posX, posY))); (__t2->Drag = 0.85f); (__t2->DragAir = 0.85f); (__t2->Gravity2D = 0.15f); return __t2; }()));
    int32_t dir = ((::ProjectZ::Game1::RandomNumber->Next(0, 2) * 2) - 1);
    ((this->_body->VelocityTarget).X = (static_cast<float>(dir) * 0.5f));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateWalking = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t5 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t4 = this; return ::System::Delegate<void()>::Method((intptr_t)756, __t4, [__t4]() -> void { __t4->UpdateWalking(); }); }())); (__t5->Init = ([&]() { auto __t6 = this; return ::System::Delegate<void()>::Method((intptr_t)757, __t6, [__t6]() -> void { __t6->InitWalking(); }); }())); return __t5; }());
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateDead = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0();
    stateDead->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown>())->__ctor((1000 - this->_fadeTime), static_cast<::System::Delegate<void(double)>*>(nullptr), ::System::Delegate<void()>::New({static_cast<::System::Object*>(this)}, [=, this]() -> void
        {
            this->_aiComponent->ChangeState(__S(1174), false);
            return;
        }), true)));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateFade = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t7 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0(); (__t7->Init = ([&]() { auto __t8 = this; return ::System::Delegate<void()>::Method((intptr_t)758, __t8, [__t8]() -> void { __t8->InitFade(); }); }())); return __t7; }());
    stateFade->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown>())->__ctor(this->_fadeTime, ([&]() { auto __t9 = this; return ::System::Delegate<void(double)>::Method((intptr_t)759, __t9, [__t9](double __a0) -> void { __t9->DespawnTick(__a0); }); }()), ([&]() { auto __t10 = this; return ::System::Delegate<void()>::Method((intptr_t)760, __t10, [__t10]() -> void { __t10->RemoveEntity(); }); }()), true)));
    (this->_aiComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AiComponent>())->__ctor());
    this->_aiComponent->States->Add(__S(1049), stateWalking);
    this->_aiComponent->States->Add(__S(945), stateDead);
    this->_aiComponent->States->Add(__S(1174), stateFade);
    (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiFallState>())->__ctor(this->_aiComponent, this->_body, ([&]() { auto __t11 = this; return ::System::Delegate<void()>::Method((intptr_t)761, __t11, [__t11]() -> void { __t11->OnHoleAbsorb(); }); }()), static_cast<::System::Delegate<void()>*>(nullptr), 600);
    this->_aiComponent->ChangeState(__S(1049), false);
    (this->_damageState = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiDamageState* { auto __t12 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiDamageState>())->__ctor(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this), this->_body, this->_aiComponent, this->_sprite, this->_lives, this->_dropIndex, true, true, 396); (__t12->OnBurn = ([&]() { auto __t13 = this; return ::System::Delegate<void()>::Method((intptr_t)762, __t13, [__t13]() -> void { __t13->OnBurn(); }); }())); (__t12->HitMultiplierY = 1.0f); return __t12; }()));
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* damageCollider = (this->Map->Is2dMap ? (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, -3.0f, -8.0f, 0.0f, 6.0f, 6.0f, 4.0f, false) : (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, -3.0f, -10.0f, 0.0f, 6.0f, 6.0f, 4.0f, false));
    ([&]() { auto __t14 = ::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent::Index; auto __t15 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_damageField = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent>())->__ctor(damageCollider, ::ProjectZ::InGame::Things::HitType::Enemy, 2))); this->AddComponent(__t14, __t15); }());
    ([&]() { auto __t16 = ::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent::Index; auto __t17 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_hitComponent = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent* { auto __t19 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent>())->__ctor(this->_body->BodyBox, ([&]() { auto __t18 = this; return ::System::Delegate<::ProjectZ::InGame::Things::Values_HitCollision(::ProjectZ::InGame::GameObjects::Base::GameObject*, ::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::Things::HitType, int32_t, bool)>::Method((intptr_t)763, __t18, [__t18](::ProjectZ::InGame::GameObjects::Base::GameObject* __a0, ::Microsoft::Xna::Framework::Vector2 __a1, ::ProjectZ::InGame::Things::HitType __a2, int32_t __a3, bool __a4) -> ::ProjectZ::InGame::Things::Values_HitCollision { return __t18->OnHit(__a0, __a1, __a2, __a3, __a4); }); }())); (__t19->BoomerangMultiplier = true); return __t19; }()))); this->AddComponent(__t16, __t17); }());
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_body));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::AiComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_aiComponent));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BaseAnimationComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(animationComponent));
    ([&]() { auto __t20 = ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent::Index; auto __t21 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_pushComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent>())->__ctor_CBox_PushableTemplate(this->_body->BodyBox, ([&]() { auto __t22 = this; return ::System::Delegate<bool(::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType)>::Method((intptr_t)764, __t22, [__t22](::Microsoft::Xna::Framework::Vector2 __a0, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType __a1) -> bool { return __t22->OnPush(__a0, __a1); }); }())))); this->AddComponent(__t20, __t21); }());
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawComponent>())->__ctor_BodyComponent_CSprite_i(this->_body, this->_sprite, ::ProjectZ::InGame::Things::Values::LayerPlayer)));
    if (this->Map->Is2dMap)
    {
        this->Map->Objects->RegisterAlwaysAnimateObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
    }
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyGoomba::Reset() -> void {
    this->_animator->Continue();
    (this->_damageField->IsActive = true);
    (this->_hitComponent->IsActive = true);
    (this->_pushComponent->IsActive = true);
    this->_animator->Play_s(__S(232));
    this->_aiComponent->ChangeState(__S(1049), false);
    this->_aiComponent->ChangeState(__S(1049), false);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyGoomba::OnBurn() -> void {
    this->_animator->Pause();
    (this->_damageField->IsActive = false);
    (this->_hitComponent->IsActive = false);
    (this->_pushComponent->IsActive = false);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyGoomba::InitWalking() -> void {
    int32_t randomDirection = int32_t{};
    if (this->Map->Is2dMap)
    {
        (randomDirection = (::ProjectZ::Game1::RandomNumber->Next(0, 2) * 2));
    }
    else
    {
        (randomDirection = ::ProjectZ::Game1::RandomNumber->Next(0, 4));
    }
    (this->_body->VelocityTarget = (::ProjectZ::InGame::GameObjects::Base::AnimationHelper::DirectionOffset->at(randomDirection) * 0.5f));
    if ((!this->Map->Is2dMap))
    {
        (this->_directionCounter = static_cast<float>(::ProjectZ::Game1::RandomNumber->Next(750, 1500)));
    }
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyGoomba::UpdateWalking() -> void {
    bool intersect = (this->_body->BodyBox->Box).Intersects(::ProjectZ::InGame::Map::MapManager::ObjLink->get_Body()->BodyBox->Box);
    bool squash2D = ((this->Map->Is2dMap && ((::ProjectZ::InGame::Map::MapManager::ObjLink->get_Body()->Velocity).Y > 0.0f)) && (::ProjectZ::InGame::Map::MapManager::ObjLink->EntityPosition->get_Y() < (this->EntityPosition->get_Y() - 10.0f)));
    bool squash3D = (((!this->Map->Is2dMap) && ((::ProjectZ::InGame::Map::MapManager::ObjLink->get_Body()->Velocity).Z < 0.0f)) && (::ProjectZ::InGame::Map::MapManager::ObjLink->EntityPosition->Z > (this->EntityPosition->Z + 4.0f)));
    if ((intersect && (squash2D || squash3D)))
    {
        this->JumpDeath();
    }
    if (this->Map->Is2dMap)
    {
        return;
    }
    (this->_directionCounter -= ::ProjectZ::Game1::DeltaTime);
    if ((this->_directionCounter < 0.0f))
    {
        this->_aiComponent->ChangeState(__S(1049), false);
    }
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyGoomba::InitFade() -> void {
    ::ProjectZ::InGame::GameObjects::Effects::ObjAnimator* animation = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Effects::ObjAnimator>())->__ctor_Map_i_i_i_i_i_s_s_b(this->Map, static_cast<int32_t>(this->EntityPosition->get_X()), (static_cast<int32_t>(this->EntityPosition->get_Y()) - 4), 0, 0, ::ProjectZ::InGame::Things::Values::LayerTop, __S(1056), __S(1175), true);
    this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(animation));
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyGoomba::DespawnTick(double time_) -> void {
    if ((time_ <= static_cast<double>(this->_fadeTime)))
    {
        (this->_sprite->Color = (::Microsoft::Xna::Framework::Color::get_White() * static_cast<float>((time_ / static_cast<double>(this->_fadeTime)))));
    }
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyGoomba::RemoveEntity() -> void {
    this->_damageState->NullifyDeathEffects(false);
    (this->_damageState->DropTableIndex = 6);
    this->_damageState->BaseOnDeath(false);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyGoomba::OnPush(::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType type) -> bool {
    if ((type == ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType::Impact))
    {
        (this->_body->Velocity = ::Microsoft::Xna::Framework::Vector3(((direction).X * 2.5f), ((direction).Y * 2.5f), (this->_body->Velocity).Z));
    }
    return true;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyGoomba::JumpDeath() -> void {
    ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(1116), true, 1.0f, 0.0f, false, 0.0f);
    if (this->Map->Is2dMap)
    {
        ((::ProjectZ::InGame::Map::MapManager::ObjLink->get_Body()->Velocity).Y = -1.0f);
    }
    else
    {
        ((::ProjectZ::InGame::Map::MapManager::ObjLink->get_Body()->Velocity).Z = 1.0f);
    }
    this->_animator->Play_s(__S(945));
    this->_aiComponent->ChangeState(__S(945), false);
    (this->_body->VelocityTarget = ::Microsoft::Xna::Framework::Vector2::get_Zero());
    (this->_damageField->IsActive = false);
    (this->_hitComponent->IsActive = false);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyGoomba::OnHoleAbsorb() -> void {
    (this->_animator->SpeedMultiplier = 3.0f);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyGoomba::OnCollision(::ProjectZ::InGame::Things::Values_BodyCollision direction) -> void {
    if (!::System::String::op_Equality(this->_aiComponent->CurrentStateId, __S(1049)))
    {
        return;
    }
    if ((this->Map->Is2dMap && ((direction & ::ProjectZ::InGame::Things::Values_BodyCollision::Horizontal) != static_cast<::ProjectZ::InGame::Things::Values_BodyCollision>(0))))
    {
        ((this->_body->VelocityTarget).X = (-(this->_body->VelocityTarget).X));
    }
    if (((!this->Map->Is2dMap) && ((direction & static_cast<::ProjectZ::InGame::Things::Values_BodyCollision>(96)) != static_cast<::ProjectZ::InGame::Things::Values_BodyCollision>(0))))
    {
        this->_aiComponent->ChangeState(__S(1049), false);
    }
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyGoomba::OnHit(::ProjectZ::InGame::GameObjects::Base::GameObject* gameObject, ::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::Things::HitType hitType, int32_t damage, bool pieceOfPower) -> ::ProjectZ::InGame::Things::Values_HitCollision {
    if (((hitType == ::ProjectZ::InGame::Things::HitType::MagicPowder) || (hitType == ::ProjectZ::InGame::Things::HitType::MagicRod)))
    {
        (this->_body->VelocityTarget = ::Microsoft::Xna::Framework::Vector2::get_Zero());
    }
    ::ProjectZ::InGame::Things::Values_HitCollision hit = this->_damageState->OnHit(gameObject, direction, hitType, damage, pieceOfPower);
    if ((this->_damageState->CurrentLives <= 0))
    {
        (this->_damageField->IsActive = false);
        (this->_hitComponent->IsActive = false);
        (this->_pushComponent->IsActive = false);
    }
    return hit;
}

// ---- EnemyOctorok.cs
auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyOctorok::__ctor_0() -> ::ProjectZ::InGame::GameObjects::Enemies::EnemyOctorok* {
    this->_shotOffset = ::System::Array<::Microsoft::Xna::Framework::Vector2>::Of({::Microsoft::Xna::Framework::Vector2(-8.0f, -1.0f), ::Microsoft::Xna::Framework::Vector2(0.0f, -6.0f), ::Microsoft::Xna::Framework::Vector2(8.0f, -1.0f), ::Microsoft::Xna::Framework::Vector2(0.0f, 11.0f)});
    this->_walkSpeed = 0.5f;
    this->_shotCooldown = 2000.0f;
    this->_lives = ::ProjectZ::InGame::GameObjects::EnemyLives::Octorok;
    this->_dropIndex = 2;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_s(__S(1238));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyOctorok::__ctor_Map_i_i(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY) -> ::ProjectZ::InGame::GameObjects::Enemies::EnemyOctorok* {
    this->_shotOffset = ::System::Array<::Microsoft::Xna::Framework::Vector2>::Of({::Microsoft::Xna::Framework::Vector2(-8.0f, -1.0f), ::Microsoft::Xna::Framework::Vector2(0.0f, -6.0f), ::Microsoft::Xna::Framework::Vector2(8.0f, -1.0f), ::Microsoft::Xna::Framework::Vector2(0.0f, 11.0f)});
    this->_walkSpeed = 0.5f;
    this->_shotCooldown = 2000.0f;
    this->_lives = ::ProjectZ::InGame::GameObjects::EnemyLives::Octorok;
    this->_dropIndex = 2;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    this->set_IsVisible(true);
    (this->Tags = ::ProjectZ::InGame::Things::Values_GameObjectTag::Enemy);
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>((posX + 8)), static_cast<float>((posY + 12)), 0.0f));
    (this->ResetPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>((posX + 8)), static_cast<float>((posY + 12)), 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(-8, -15, 16, 16));
    (this->CanReset = true);
    (this->OnReset = ([&]() { auto __t1 = this; return ::System::Delegate<void()>::Method((intptr_t)970, __t1, [__t1]() -> void { __t1->Reset(); }); }()));
    (this->_animator = ::ProjectZ::InGame::SaveLoad::AnimatorSaveLoad::LoadAnimator(__S(1239), false));
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite* sprite = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_CPosition(this->EntityPosition);
    ::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent* animationComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent>())->__ctor(this->_animator, sprite, ::Microsoft::Xna::Framework::Vector2(-8.0f, -15.0f));
    (this->_body = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent* { auto __t2 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent>())->__ctor(this->EntityPosition, -7, -12, 14, 12, 8); (__t2->MoveCollision = ([&]() { auto __t3 = this; return ::System::Delegate<void(::ProjectZ::InGame::Things::Values_BodyCollision)>::Method((intptr_t)971, __t3, [__t3](::ProjectZ::InGame::Things::Values_BodyCollision __a0) -> void { __t3->OnCollision(__a0); }); }())); (__t2->AbsorbPercentage = 0.85f); (__t2->CollisionTypes = static_cast<::ProjectZ::InGame::Things::Values_CollisionTypes>(1048601)); (__t2->AvoidTypes = static_cast<::ProjectZ::InGame::Things::Values_CollisionTypes>(130)); (__t2->FieldRectangle = ::ProjectZ::Base::RectangleF::op_Implicit(map->GetField_i_i(posX, posY))); (__t2->Bounciness = 0.25f); (__t2->Drag = 0.85f); return __t2; }()));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* walkingState = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t4 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0(); (__t4->Init = ([&]() { auto __t5 = this; return ::System::Delegate<void()>::Method((intptr_t)972, __t5, [__t5]() -> void { __t5->ToWalking(); }); }())); return __t4; }());
    walkingState->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerRandomTime>())->__ctor(::System::Delegate<void()>::New({static_cast<::System::Object*>(this)}, [=, this]() -> void
        {
            this->_aiComponent->ChangeState(__S(96), false);
            return;
        }), 750, 1000)));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* idleState = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t6 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0(); (__t6->Init = ([&]() { auto __t7 = this; return ::System::Delegate<void()>::Method((intptr_t)973, __t7, [__t7]() -> void { __t7->ToIdle(); }); }())); return __t6; }());
    idleState->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerRandomTime>())->__ctor(::System::Delegate<void()>::New({static_cast<::System::Object*>(this)}, [=, this]() -> void
        {
            this->_aiComponent->ChangeState(__S(1049), false);
            return;
        }), 250, 500)));
    (this->_aiComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AiComponent>())->__ctor());
    this->_aiComponent->States->Add(__S(1049), walkingState);
    this->_aiComponent->States->Add(__S(96), idleState);
    (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiFallState>())->__ctor(this->_aiComponent, this->_body, ([&]() { auto __t8 = this; return ::System::Delegate<void()>::Method((intptr_t)974, __t8, [__t8]() -> void { __t8->OnHoleAbsorb(); }); }()), static_cast<::System::Delegate<void()>*>(nullptr), 600);
    this->_aiComponent->ChangeState(__S(1049), false);
    (this->_damageState = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiDamageState* { auto __t9 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiDamageState>())->__ctor(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this), this->_body, this->_aiComponent, sprite, this->_lives, this->_dropIndex, true, true, 396); (__t9->OnBurn = ([&]() { auto __t10 = this; return ::System::Delegate<void()>::Method((intptr_t)975, __t10, [__t10]() -> void { __t10->OnBurn(); }); }())); return __t9; }()));
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* damageBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, -3.0f, -8.0f, 0.0f, 6.0f, 6.0f, 4.0f, false);
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* hittableBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, -7.0f, -15.0f, 0.0f, 14.0f, 15.0f, 8.0f, false);
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* pushableBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, -7.0f, -13.0f, 0.0f, 14.0f, 13.0f, 4.0f, false);
    ([&]() { auto __t11 = ::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent::Index; auto __t12 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_damageField = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent>())->__ctor(damageBox, ::ProjectZ::InGame::Things::HitType::Enemy, 2))); this->AddComponent(__t11, __t12); }());
    ([&]() { auto __t13 = ::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent::Index; auto __t14 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_hitComponent = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent* { auto __t16 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent>())->__ctor(hittableBox, ([&]() { auto __t15 = this; return ::System::Delegate<::ProjectZ::InGame::Things::Values_HitCollision(::ProjectZ::InGame::GameObjects::Base::GameObject*, ::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::Things::HitType, int32_t, bool)>::Method((intptr_t)976, __t15, [__t15](::ProjectZ::InGame::GameObjects::Base::GameObject* __a0, ::Microsoft::Xna::Framework::Vector2 __a1, ::ProjectZ::InGame::Things::HitType __a2, int32_t __a3, bool __a4) -> ::ProjectZ::InGame::Things::Values_HitCollision { return __t15->OnHit(__a0, __a1, __a2, __a3, __a4); }); }())); (__t16->BoomerangMultiplier = true); return __t16; }()))); this->AddComponent(__t13, __t14); }());
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_body));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::AiComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_aiComponent));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BaseAnimationComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(animationComponent));
    ([&]() { auto __t17 = ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent::Index; auto __t18 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_pushComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent>())->__ctor_CBox_PushableTemplate(pushableBox, ([&]() { auto __t19 = this; return ::System::Delegate<bool(::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType)>::Method((intptr_t)977, __t19, [__t19](::Microsoft::Xna::Framework::Vector2 __a0, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType __a1) -> bool { return __t19->OnPush(__a0, __a1); }); }())))); this->AddComponent(__t17, __t18); }());
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawComponent>())->__ctor_BodyComponent_CSprite_i(this->_body, sprite, ::ProjectZ::InGame::Things::Values::LayerPlayer)));
    ([&]() { auto __t20 = ::ProjectZ::InGame::GameObjects::Base::Components::DrawShadowComponent::Index; auto __t21 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::DrawShadowCSpriteComponent* { auto __t22 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DrawShadowCSpriteComponent>())->__ctor(sprite); (__t22->Height = ::System::Nullable<float>((float)(1.0f))); (__t22->Rotation = ::System::Nullable<float>((float)(0.1f))); return __t22; }())); this->AddComponent(__t20, __t21); }());
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent>())->__ctor_UpdateTemplate(([&]() { auto __t23 = this; return ::System::Delegate<void()>::Method((intptr_t)978, __t23, [__t23]() -> void { __t23->Update(); }); }()))));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyOctorok::Update() -> void {
    if ((this->_shotCooldown > 0.0f))
    {
        (this->_shotCooldown -= ::ProjectZ::Game1::DeltaTime);
    }
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyOctorok::Reset() -> void {
    this->_animator->Continue();
    (this->_damageField->IsActive = true);
    (this->_hitComponent->IsActive = true);
    (this->_pushComponent->IsActive = true);
    this->_aiComponent->ChangeState(__S(96), false);
    this->_aiComponent->ChangeState(__S(96), false);
    (this->_animator->SpeedMultiplier = 1.0f);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyOctorok::OnBurn() -> void {
    this->_animator->Pause();
    (this->_damageField->IsActive = false);
    (this->_hitComponent->IsActive = false);
    (this->_pushComponent->IsActive = false);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyOctorok::Init() -> void {
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::Init();
    if ((!this->get_IsActive()))
    {
        this->set_IsVisible(false);
        return;
    }
    (this->_direction = ::ProjectZ::Game1::RandomNumber->Next(0, 4));
    this->_animator->Play_s(::System::String::Concat(__S(1044), ::System::ToStr(this->_direction)));
    this->_aiComponent->ChangeState(((::ProjectZ::Game1::RandomNumber->Next(0, 2) == 0) ? __S(96) : __S(1049)), false);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyOctorok::ToIdle() -> void {
    this->_animator->Play_s(::System::String::Concat(__S(1132), ::System::ToStr(this->_direction)));
    (this->_body->VelocityTarget = ::Microsoft::Xna::Framework::Vector2(0.0f, 0.0f));
    ::Microsoft::Xna::Framework::Vector2 playerDirection = (::ProjectZ::InGame::Map::MapManager::ObjLink->get_Position() - this->EntityPosition->get_Position());
    if (((playerDirection).Length() < 80.0f))
    {
        if ((playerDirection != ::Microsoft::Xna::Framework::Vector2::get_Zero()))
        {
            (playerDirection).Normalize();
        }
        int32_t direction = ::ProjectZ::InGame::GameObjects::Base::AnimationHelper::GetDirection(playerDirection, 3.926991f);
        if (((direction == this->_direction) && (this->_shotCooldown <= 0.0f)))
        {
            (this->_shotCooldown = 2000.0f);
            ::ProjectZ::InGame::GameObjects::Enemies::EnemyOctorokShot* shot = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Enemies::EnemyOctorokShot>())->__ctor(this->Map, (this->EntityPosition->get_X() + (this->_shotOffset->at(this->_direction)).X), (this->EntityPosition->get_Y() + (this->_shotOffset->at(this->_direction)).Y), (::ProjectZ::InGame::GameObjects::Base::AnimationHelper::DirectionOffset->at(this->_direction) * 2.0f), this->_direction);
            this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(shot));
        }
    }
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyOctorok::ToWalking() -> void {
    (this->_direction = ::ProjectZ::Game1::RandomNumber->Next(0, 4));
    this->_animator->Play_s(::System::String::Concat(__S(1044), ::System::ToStr(this->_direction)));
    (this->_body->VelocityTarget = (::ProjectZ::InGame::GameObjects::Base::AnimationHelper::DirectionOffset->at(this->_direction) * this->_walkSpeed));
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyOctorok::OnPush(::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType type) -> bool {
    if ((type == ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType::Impact))
    {
        (this->_body->Velocity = ::Microsoft::Xna::Framework::Vector3(((direction).X * 2.5f), ((direction).Y * 2.5f), (this->_body->Velocity).Z));
    }
    return true;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyOctorok::OnCollision(::ProjectZ::InGame::Things::Values_BodyCollision direction) -> void {
    if (::System::String::op_Equality(this->_aiComponent->CurrentStateId, __S(1049)))
    {
        this->_aiComponent->ChangeState(__S(96), false);
    }
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyOctorok::OnHoleAbsorb() -> void {
    (this->_animator->SpeedMultiplier = 3.0f);
    this->_animator->Play_s(::System::String::Concat(__S(1044), ::System::ToStr(this->_direction)));
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyOctorok::OnHit(::ProjectZ::InGame::GameObjects::Base::GameObject* gameObject, ::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::Things::HitType hitType, int32_t damage, bool pieceOfPower) -> ::ProjectZ::InGame::Things::Values_HitCollision {
    ::ProjectZ::InGame::Things::Values_HitCollision hit = this->_damageState->OnHit(gameObject, direction, hitType, damage, pieceOfPower);
    if ((this->_damageState->CurrentLives <= 0))
    {
        (this->_damageField->IsActive = false);
        (this->_hitComponent->IsActive = false);
        (this->_pushComponent->IsActive = false);
    }
    return hit;
}

// ---- EnemySpinyBeetleRespawner.cs
auto ::ProjectZ::InGame::GameObjects::Things::EnemySpinyBeetleRespawner::__ctor(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY, int32_t type, ::ProjectZ::Base::RectangleF field) -> ::ProjectZ::InGame::GameObjects::Things::EnemySpinyBeetleRespawner* {
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>(posX), static_cast<float>(posY), 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(0, 0, 16, 16));
    (this->_posX = posX);
    (this->_posY = posY);
    (this->_type = type);
    (this->_field = field);
    (this->_objectField = this->Map->GetField_Vector2(::Microsoft::Xna::Framework::Vector2(static_cast<float>((posX + 8)), static_cast<float>((posY + 8)))));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent>())->__ctor_UpdateTemplate(([&]() { auto __t1 = this; return ::System::Delegate<void()>::Method((intptr_t)1416, __t1, [__t1]() -> void { __t1->Update(); }); }()))));
    this->Map->Objects->RegisterAlwaysAnimateObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Things::EnemySpinyBeetleRespawner::Update() -> void {
    if (::ProjectZ::InGame::Map::Camera::get_ClassicMode())
    {
        if (::ProjectZ::InGame::Map::MapManager::ObjLink->FieldTransition(this->_objectField))
        {
            this->SpawnBeetle();
        }
    }
    else
    {
        if ((!(this->_field).Contains_Vector2(::ProjectZ::InGame::Map::MapManager::ObjLink->get_CenterPosition())))
        {
            this->SpawnBeetle();
        }
    }
}

auto ::ProjectZ::InGame::GameObjects::Things::EnemySpinyBeetleRespawner::SpawnBeetle() -> void {
    this->Map->Objects->DeleteObjects->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
    if ((!::ProjectZ::InGame::Map::Camera::get_ClassicMode()))
    {
        ::ProjectZ::InGame::GameObjects::Effects::ObjAnimator* explosionAnimation = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Effects::ObjAnimator>())->__ctor_Map_i_i_i_s_s_b(this->Map, static_cast<int32_t>(this->EntityPosition->get_X()), static_cast<int32_t>(this->EntityPosition->get_Y()), ::ProjectZ::InGame::Things::Values::LayerTop, __S(688), __S(196), true);
        this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(explosionAnimation));
        ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(1080), true, 1.0f, 0.0f, false, 0.0f);
    }
    this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Enemies::EnemySpinyBeetle>())->__ctor_Map_i_i_i(this->Map, this->_posX, this->_posY, this->_type)));
}

// ---- EnemyStar.cs
auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyStar::__ctor_0() -> ::ProjectZ::InGame::GameObjects::Enemies::EnemyStar* {
    this->_lives = ::ProjectZ::InGame::GameObjects::EnemyLives::Star;
    this->_dropIndex = 2;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_s(__S(1302));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyStar::__ctor_Map_i_i(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY) -> ::ProjectZ::InGame::GameObjects::Enemies::EnemyStar* {
    this->_lives = ::ProjectZ::InGame::GameObjects::EnemyLives::Star;
    this->_dropIndex = 2;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->Tags = ::ProjectZ::InGame::Things::Values_GameObjectTag::Enemy);
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>((posX + 8)), static_cast<float>((posY + 16)), 0.0f));
    (this->ResetPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>((posX + 8)), static_cast<float>((posY + 16)), 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(-8, -16, 16, 16));
    (this->CanReset = true);
    (this->OnReset = ([&]() { auto __t1 = this; return ::System::Delegate<void()>::Method((intptr_t)1226, __t1, [__t1]() -> void { __t1->Reset(); }); }()));
    (this->_animator = ::ProjectZ::InGame::SaveLoad::AnimatorSaveLoad::LoadAnimator(__S(1303), false));
    this->_animator->Play_s(__S(96));
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite* sprite = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_CPosition(this->EntityPosition);
    ::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent* animationComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent>())->__ctor(this->_animator, sprite, ::Microsoft::Xna::Framework::Vector2::get_Zero());
    (this->_body = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent* { auto __t2 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent>())->__ctor(this->EntityPosition, -6, -11, 12, 10, 8); (__t2->FieldRectangle = ::ProjectZ::Base::RectangleF::op_Implicit(map->GetField_i_i(posX, posY))); (__t2->MoveCollision = ([&]() { auto __t3 = this; return ::System::Delegate<void(::ProjectZ::InGame::Things::Values_BodyCollision)>::Method((intptr_t)1227, __t3, [__t3](::ProjectZ::InGame::Things::Values_BodyCollision __a0) -> void { __t3->OnCollision(__a0); }); }())); (__t2->CollisionTypes = static_cast<::ProjectZ::InGame::Things::Values_CollisionTypes>(131)); return __t2; }()));
    (this->_body->VelocityTarget = (::Microsoft::Xna::Framework::Vector2(-1.0f, 1.0f) * 0.75f));
    (this->_aiComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AiComponent>())->__ctor());
    this->_aiComponent->States->Add(__S(96), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0());
    (this->_damageState = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiDamageState* { auto __t4 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiDamageState>())->__ctor(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this), this->_body, this->_aiComponent, sprite, this->_lives, this->_dropIndex, false, true, 396); (__t4->OnBurn = ([&]() { auto __t5 = this; return ::System::Delegate<void()>::Method((intptr_t)1228, __t5, [__t5]() -> void { __t5->OnBurn(); }); }())); return __t4; }()));
    this->_aiComponent->ChangeState(__S(96), false);
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* damageBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, -3.0f, -8.0f, 0.0f, 6.0f, 6.0f, 16.0f, false);
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* hittableBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, -7.0f, -14.0f, 0.0f, 14.0f, 13.0f, 8.0f, false);
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* pushableBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, -6.0f, -13.0f, 0.0f, 12.0f, 12.0f, 8.0f, false);
    ([&]() { auto __t6 = ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent::Index; auto __t7 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_pushComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent>())->__ctor_CBox_PushableTemplate(pushableBox, ([&]() { auto __t8 = this; return ::System::Delegate<bool(::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType)>::Method((intptr_t)1229, __t8, [__t8](::Microsoft::Xna::Framework::Vector2 __a0, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType __a1) -> bool { return __t8->OnPush(__a0, __a1); }); }())))); this->AddComponent(__t6, __t7); }());
    ([&]() { auto __t9 = ::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent::Index; auto __t10 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_hitComponent = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent* { auto __t12 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent>())->__ctor(hittableBox, ([&]() { auto __t11 = this; return ::System::Delegate<::ProjectZ::InGame::Things::Values_HitCollision(::ProjectZ::InGame::GameObjects::Base::GameObject*, ::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::Things::HitType, int32_t, bool)>::Method((intptr_t)1230, __t11, [__t11](::ProjectZ::InGame::GameObjects::Base::GameObject* __a0, ::Microsoft::Xna::Framework::Vector2 __a1, ::ProjectZ::InGame::Things::HitType __a2, int32_t __a3, bool __a4) -> ::ProjectZ::InGame::Things::Values_HitCollision { return __t11->OnHit(__a0, __a1, __a2, __a3, __a4); }); }())); (__t12->BoomerangMultiplier = true); return __t12; }()))); this->AddComponent(__t9, __t10); }());
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::AiComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_aiComponent));
    ([&]() { auto __t13 = ::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent::Index; auto __t14 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_damageField = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent>())->__ctor(damageBox, ::ProjectZ::InGame::Things::HitType::Enemy, 2))); this->AddComponent(__t13, __t14); }());
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_body));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BaseAnimationComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(animationComponent));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawComponent>())->__ctor_BodyComponent_CSprite_i(this->_body, sprite, ::ProjectZ::InGame::Things::Values::LayerPlayer)));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawShadowComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DrawShadowCSpriteComponent>())->__ctor(sprite)));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyStar::Reset() -> void {
    this->_animator->Continue();
    (this->_damageField->IsActive = true);
    (this->_hitComponent->IsActive = true);
    (this->_pushComponent->IsActive = true);
    this->_aiComponent->ChangeState(__S(96), false);
    this->_aiComponent->ChangeState(__S(96), false);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyStar::OnBurn() -> void {
    this->_animator->Pause();
    (this->_damageField->IsActive = false);
    (this->_hitComponent->IsActive = false);
    (this->_pushComponent->IsActive = false);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyStar::OnPush(::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType type) -> bool {
    if ((type == ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType::Impact))
    {
        (this->_body->Velocity = ::Microsoft::Xna::Framework::Vector3(((direction).X * 2.5f), ((direction).Y * 2.5f), (this->_body->Velocity).Z));
        int32_t dir = ::ProjectZ::InGame::GameObjects::Base::AnimationHelper::GetDirection(direction, 3.926991f);
        if (((dir % 2) == 0))
        {
            ((this->_body->VelocityTarget).X = (-(this->_body->VelocityTarget).X));
        }
        else
        {
            ((this->_body->VelocityTarget).Y = (-(this->_body->VelocityTarget).Y));
        }
    }
    return true;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyStar::OnCollision(::ProjectZ::InGame::Things::Values_BodyCollision collider) -> void {
    if (((collider & ::ProjectZ::InGame::Things::Values_BodyCollision::Horizontal) != static_cast<::ProjectZ::InGame::Things::Values_BodyCollision>(0)))
    {
        ((this->_body->VelocityTarget).X = (-(this->_body->VelocityTarget).X));
    }
    if (((collider & ::ProjectZ::InGame::Things::Values_BodyCollision::Vertical) != static_cast<::ProjectZ::InGame::Things::Values_BodyCollision>(0)))
    {
        ((this->_body->VelocityTarget).Y = (-(this->_body->VelocityTarget).Y));
    }
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyStar::OnHit(::ProjectZ::InGame::GameObjects::Base::GameObject* gameObject, ::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::Things::HitType hitType, int32_t damage, bool pieceOfPower) -> ::ProjectZ::InGame::Things::Values_HitCollision {
    ::ProjectZ::InGame::Things::Values_HitCollision hit = this->_damageState->OnHit(gameObject, direction, hitType, damage, pieceOfPower);
    if ((this->_damageState->CurrentLives <= 0))
    {
        (this->_damageField->IsActive = false);
        (this->_hitComponent->IsActive = false);
        (this->_pushComponent->IsActive = false);
    }
    return hit;
}

// ---- Obj2DMode.cs
auto ::ProjectZ::InGame::GameObjects::Identifiers::Obj2DMode::__ctor_0() -> ::ProjectZ::InGame::GameObjects::Identifiers::Obj2DMode* {
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_s(__S(2336));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Identifiers::Obj2DMode::__ctor_Map_i_i(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY) -> ::ProjectZ::InGame::GameObjects::Identifiers::Obj2DMode* {
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->IsDead = true);
    return this;
}

// ---- ObjCave.cs
auto ::ProjectZ::InGame::GameObjects::Identifiers::ObjCave::__ctor_0() -> ::ProjectZ::InGame::GameObjects::Identifiers::ObjCave* {
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_s(__S(2338));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Identifiers::ObjCave::__ctor_Map_i_i(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY) -> ::ProjectZ::InGame::GameObjects::Identifiers::ObjCave* {
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (map->IsCave = true);
    return this;
}

// ---- ObjDungeonEgg.cs
auto ::ProjectZ::InGame::GameObjects::Identifiers::ObjDungeonEgg::__ctor_0() -> ::ProjectZ::InGame::GameObjects::Identifiers::ObjDungeonEgg* {
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_s(__S(2337));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Identifiers::ObjDungeonEgg::__ctor_Map_i_i_s_b(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY, ::System::String* dungeonName, bool updatePosition) -> ::ProjectZ::InGame::GameObjects::Identifiers::ObjDungeonEgg* {
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    if ((!::System::String::IsNullOrEmpty(dungeonName)))
    {
        ::ProjectZ::Game1::GameManager->SetDungeonEgg(dungeonName);
    }
    if (::System::String::op_Equality(dungeonName, __S(2339)))
    {
        if (::ProjectZ::InGame::Map::Camera::get_ClassicMode())
        {
            ::ProjectZ::InGame::Map::MapManager::Camera->StartPan(::Microsoft::Xna::Framework::Vector2(112.0f, 212.0f), ::Microsoft::Xna::Framework::Vector2(112.0f, -16.0f), 9250.0f);
        }
        else
        {
            ::ProjectZ::InGame::Map::MapManager::Camera->StartOffset(::Microsoft::Xna::Framework::Vector2(0.0f, -32.0f), 8600.0f);
        }
    }
    return this;
}

// ---- MBossBallAndChain.cs
auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossBallAndChain::__ctor(::ProjectZ::InGame::Map::Map* map, ::ProjectZ::InGame::GameObjects::MidBoss::MBossBallAndChainSoldier* owner) -> ::ProjectZ::InGame::GameObjects::MidBoss::MBossBallAndChain* {
    this->_sourceRectangleLink = ::Microsoft::Xna::Framework::Rectangle(179, 181, 4, 4);
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f((owner->EntityPosition->get_X() - 5.0f), ((owner->EntityPosition->get_Y() - 8.0f) + 2.0f), 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(-8, -16, 16, 16));
    (this->_owner = owner);
    (this->_sprite = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_Texture2D_CPosition_Rectangle_Vector2(::ProjectZ::InGame::Graphics::Resources::SprMidBoss, this->EntityPosition, ::Microsoft::Xna::Framework::Rectangle(184, 175, 16, 16), ::Microsoft::Xna::Framework::Vector2(-8.0f, -16.0f)));
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* damageCollider = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, -6.0f, -14.0f, 0.0f, 12.0f, 12.0f, 8.0f, false);
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent>())->__ctor(damageCollider, ::ProjectZ::InGame::Things::HitType::Enemy, 4)));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent>())->__ctor(damageCollider, ([&]() { auto __t1 = this; return ::System::Delegate<::ProjectZ::InGame::Things::Values_HitCollision(::ProjectZ::InGame::GameObjects::Base::GameObject*, ::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::Things::HitType, int32_t, bool)>::Method((intptr_t)1716, __t1, [__t1](::ProjectZ::InGame::GameObjects::Base::GameObject* __a0, ::Microsoft::Xna::Framework::Vector2 __a1, ::ProjectZ::InGame::Things::HitType __a2, int32_t __a3, bool __a4) -> ::ProjectZ::InGame::Things::Values_HitCollision { return __t1->OnHit(__a0, __a1, __a2, __a3, __a4); }); }()))));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent>())->__ctor_CBox_PushableTemplate(damageCollider, ([&]() { auto __t2 = this; return ::System::Delegate<bool(::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType)>::Method((intptr_t)1717, __t2, [__t2](::Microsoft::Xna::Framework::Vector2 __a0, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType __a1) -> bool { return __t2->OnPush(__a0, __a1); }); }()))));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent>())->__ctor_DrawTemplate_i_CPosition(([&]() { auto __t3 = this; return ::System::Delegate<void(::Microsoft::Xna::Framework::Graphics::SpriteBatch*)>::Method((intptr_t)1718, __t3, [__t3](::Microsoft::Xna::Framework::Graphics::SpriteBatch* __a0) -> void { __t3->Draw(__a0); }); }()), ::ProjectZ::InGame::Things::Values::LayerBottom, this->EntityPosition)));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossBallAndChain::Activate() -> void {
    (this->_isActive = true);
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossBallAndChain::Deactivate() -> void {
    (this->_isActive = false);
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossBallAndChain::OnHit(::ProjectZ::InGame::GameObjects::Base::GameObject* gameObject, ::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::Things::HitType hitType, int32_t damage, bool pieceOfPower) -> ::ProjectZ::InGame::Things::Values_HitCollision {
    if ((!this->_isActive))
    {
        return ::ProjectZ::InGame::Things::Values_HitCollision::None;
    }
    this->_owner->BlockBall();
    return ::ProjectZ::InGame::Things::Values_HitCollision::RepellingParticle;
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossBallAndChain::OnPush(::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType type) -> bool {
    if ((!this->_isActive))
    {
        return false;
    }
    if ((type == ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType::Impact))
    {
        this->_owner->BlockBall();
    }
    return true;
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossBallAndChain::Draw(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch) -> void {
    ::Microsoft::Xna::Framework::Vector2 handPosition = ::Microsoft::Xna::Framework::Vector2((this->_owner->EntityPosition->get_X() - 5.0f), (this->_owner->EntityPosition->get_Y() - 15.0f));
    ::Microsoft::Xna::Framework::Vector2 direction = (::Microsoft::Xna::Framework::Vector2(this->EntityPosition->get_X(), (this->EntityPosition->get_Y() - 8.0f)) - handPosition);
    {
        int32_t i = 0;
        for (; (i < 3); (i++))
        {
            ::Microsoft::Xna::Framework::Vector2 linkPosition = ((handPosition + (direction * (static_cast<float>((i + 1)) / 4.0f))) - ::Microsoft::Xna::Framework::Vector2(2.0f, 2.0f));
            spriteBatch->Draw(::ProjectZ::InGame::Graphics::Resources::SprMidBoss, linkPosition, ::System::Nullable<::Microsoft::Xna::Framework::Rectangle>((::Microsoft::Xna::Framework::Rectangle)(this->_sourceRectangleLink)), ::Microsoft::Xna::Framework::Color::get_White());
        }
    }
    this->_sprite->Draw(spriteBatch);
}

// ---- MBossMasterStalfos.cs
auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossMasterStalfos::__ctor_0() -> ::ProjectZ::InGame::GameObjects::MidBoss::MBossMasterStalfos* {
    this->_positions = ::System::Array<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition*>::New(5);
    this->_sprites = ::System::Array<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite*>::New(5);
    this->_damageTime = ::System::Array<float>::Of({0.0f, 175.0f, 75.0f, 0.0f});
    this->_damageCounters = ::System::Array<float>::New(4);
    this->_partVelocity = ::System::Array<float>::New(4);
    this->_partOffset = ::System::Array<float>::Of({0.0f, 0.0f, 3.0f, 3.0f});
    this->_standCounters = ::System::Array<float>::New(4);
    this->_drawOrder = ::System::Array<int32_t>::Of({0, 1, 2, 4, 3});
    this->_partGravity = 0.15f;
    this->_lives = ::ProjectZ::InGame::GameObjects::EnemyLives::MStalfos;
    this->_livesMid = ::ProjectZ::InGame::GameObjects::EnemyLives::MStalfosMid;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_s(__S(2462));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossMasterStalfos::__ctor_Map_i_i_s_i(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY, ::System::String* saveKey, int32_t encounterNumber) -> ::ProjectZ::InGame::GameObjects::MidBoss::MBossMasterStalfos* {
    this->_positions = ::System::Array<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition*>::New(5);
    this->_sprites = ::System::Array<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite*>::New(5);
    this->_damageTime = ::System::Array<float>::Of({0.0f, 175.0f, 75.0f, 0.0f});
    this->_damageCounters = ::System::Array<float>::New(4);
    this->_partVelocity = ::System::Array<float>::New(4);
    this->_partOffset = ::System::Array<float>::Of({0.0f, 0.0f, 3.0f, 3.0f});
    this->_standCounters = ::System::Array<float>::New(4);
    this->_drawOrder = ::System::Array<int32_t>::Of({0, 1, 2, 4, 3});
    this->_partGravity = 0.15f;
    this->_lives = ::ProjectZ::InGame::GameObjects::EnemyLives::MStalfos;
    this->_livesMid = ::ProjectZ::InGame::GameObjects::EnemyLives::MStalfosMid;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    this->set_IsVisible(false);
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>((posX + 16)), static_cast<float>((posY + 32)), 100.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(-24, -38, 48, 38));
    (this->_saveKey = saveKey);
    (this->_encounterNumber = encounterNumber);
    (this->_animator = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::SheetAnimator>())->__ctor());
    ::ProjectZ::InGame::GameObjects::Base::SheetAnimation* aniStandLeft = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::SheetAnimation>())->__ctor(__S(2463), 0, ::System::Array<::ProjectZ::InGame::GameObjects::Base::AFrame*>::Of({(::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::AFrame>())->__ctor(16, ::System::Array<::ProjectZ::InGame::GameObjects::Base::ASprite*>::Of({(::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::ASprite>())->__ctor(-15, -16, false, false), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::ASprite>())->__ctor(-14, -32, false, true), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::ASprite>())->__ctor(-24, -24, false, false), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::ASprite>())->__ctor(8, -37, false, false), static_cast<::ProjectZ::InGame::GameObjects::Base::ASprite*>(nullptr)}))}));
    ::ProjectZ::InGame::GameObjects::Base::SheetAnimation* aniStandRight = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::SheetAnimation>())->__ctor(__S(2464), 0, ::System::Array<::ProjectZ::InGame::GameObjects::Base::AFrame*>::Of({(::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::AFrame>())->__ctor(16, ::System::Array<::ProjectZ::InGame::GameObjects::Base::ASprite*>::Of({(::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::ASprite>())->__ctor(-15, -16, false, false), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::ASprite>())->__ctor(-13, -32, false, false), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::ASprite>())->__ctor(-16, -24, false, false), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::ASprite>())->__ctor(8, -40, false, false), static_cast<::ProjectZ::InGame::GameObjects::Base::ASprite*>(nullptr)}))}));
    ::ProjectZ::InGame::GameObjects::Base::SheetAnimation* aniPreJumpLeft = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::SheetAnimation>())->__ctor(__S(2465), 0, ::System::Array<::ProjectZ::InGame::GameObjects::Base::AFrame*>::Of({(::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::AFrame>())->__ctor(16, ::System::Array<::ProjectZ::InGame::GameObjects::Base::ASprite*>::Of({(::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::ASprite>())->__ctor(-15, -16, false, false), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::ASprite>())->__ctor(-14, -30, false, true), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::ASprite>())->__ctor(-24, -22, false, false), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::ASprite>())->__ctor(8, -35, false, false), static_cast<::ProjectZ::InGame::GameObjects::Base::ASprite*>(nullptr)}))}));
    ::ProjectZ::InGame::GameObjects::Base::SheetAnimation* aniPreJumpRight = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::SheetAnimation>())->__ctor(__S(2466), 0, ::System::Array<::ProjectZ::InGame::GameObjects::Base::AFrame*>::Of({(::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::AFrame>())->__ctor(16, ::System::Array<::ProjectZ::InGame::GameObjects::Base::ASprite*>::Of({(::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::ASprite>())->__ctor(-15, -16, false, false), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::ASprite>())->__ctor(-13, -30, false, false), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::ASprite>())->__ctor(-16, -22, false, false), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::ASprite>())->__ctor(8, -38, false, false), static_cast<::ProjectZ::InGame::GameObjects::Base::ASprite*>(nullptr)}))}));
    ::ProjectZ::InGame::GameObjects::Base::SheetAnimation* aniWalkLeft = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::SheetAnimation>())->__ctor(__S(2467), -1, ::System::Array<::ProjectZ::InGame::GameObjects::Base::AFrame*>::Of({(::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::AFrame>())->__ctor(16, ::System::Array<::ProjectZ::InGame::GameObjects::Base::ASprite*>::Of({(::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::ASprite>())->__ctor(-15, -16, false, false), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::ASprite>())->__ctor(-14, -32, false, true), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::ASprite>())->__ctor(-24, -24, false, false), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::ASprite>())->__ctor(8, -37, false, false), static_cast<::ProjectZ::InGame::GameObjects::Base::ASprite*>(nullptr)})), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::AFrame>())->__ctor(16, ::System::Array<::ProjectZ::InGame::GameObjects::Base::ASprite*>::Of({(::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::ASprite>())->__ctor(-15, -16, false, true), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::ASprite>())->__ctor(-14, -32, false, true), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::ASprite>())->__ctor(-24, -24, false, false), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::ASprite>())->__ctor(8, -37, false, false), static_cast<::ProjectZ::InGame::GameObjects::Base::ASprite*>(nullptr)}))}));
    ::ProjectZ::InGame::GameObjects::Base::SheetAnimation* aniWalkRight = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::SheetAnimation>())->__ctor(__S(2468), -1, ::System::Array<::ProjectZ::InGame::GameObjects::Base::AFrame*>::Of({(::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::AFrame>())->__ctor(16, ::System::Array<::ProjectZ::InGame::GameObjects::Base::ASprite*>::Of({(::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::ASprite>())->__ctor(-15, -16, false, false), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::ASprite>())->__ctor(-13, -32, false, false), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::ASprite>())->__ctor(-16, -24, false, false), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::ASprite>())->__ctor(8, -40, false, false), static_cast<::ProjectZ::InGame::GameObjects::Base::ASprite*>(nullptr)})), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::AFrame>())->__ctor(16, ::System::Array<::ProjectZ::InGame::GameObjects::Base::ASprite*>::Of({(::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::ASprite>())->__ctor(-15, -16, false, true), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::ASprite>())->__ctor(-13, -32, false, false), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::ASprite>())->__ctor(-16, -24, false, false), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::ASprite>())->__ctor(8, -40, false, false), static_cast<::ProjectZ::InGame::GameObjects::Base::ASprite*>(nullptr)}))}));
    ::ProjectZ::InGame::GameObjects::Base::SheetAnimation* aniHitLeft = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::SheetAnimation>())->__ctor(__S(2469), 0, ::System::Array<::ProjectZ::InGame::GameObjects::Base::AFrame*>::Of({(::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::AFrame>())->__ctor(24, ::System::Array<::ProjectZ::InGame::GameObjects::Base::ASprite*>::Of({(::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::ASprite>())->__ctor(-15, -16, false, true), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::ASprite>())->__ctor(-14, -32, false, true), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::ASprite>())->__ctor(-24, -24, false, false), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::ASprite>())->__ctor(-16, -48, false, false), static_cast<::ProjectZ::InGame::GameObjects::Base::ASprite*>(nullptr)})), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::AFrame>())->__ctor(8, ::System::Array<::ProjectZ::InGame::GameObjects::Base::ASprite*>::Of({(::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::ASprite>())->__ctor(-15, -16, false, true), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::ASprite>())->__ctor(-14, -32, false, false), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::ASprite>())->__ctor(-24, -32, false, false), static_cast<::ProjectZ::InGame::GameObjects::Base::ASprite*>(nullptr), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::ASprite>())->__ctor(-24, -24, false, false)})), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::AFrame>())->__ctor(8, ::System::Array<::ProjectZ::InGame::GameObjects::Base::ASprite*>::Of({(::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::ASprite>())->__ctor(-15, -16, false, true), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::ASprite>())->__ctor(-14, -32, false, false), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::ASprite>())->__ctor(-24, -36, false, false), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::ASprite>())->__ctor(8, -8, true, false), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::ASprite>())->__ctor(-24, -24, false, false)})), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::AFrame>())->__ctor(40, ::System::Array<::ProjectZ::InGame::GameObjects::Base::ASprite*>::Of({(::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::ASprite>())->__ctor(-15, -16, false, true), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::ASprite>())->__ctor(-14, -32, false, false), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::ASprite>())->__ctor(-24, -36, false, false), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::ASprite>())->__ctor(8, -8, true, false), static_cast<::ProjectZ::InGame::GameObjects::Base::ASprite*>(nullptr)}))}));
    ::ProjectZ::InGame::GameObjects::Base::SheetAnimation* aniHitRight = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::SheetAnimation>())->__ctor(__S(2371), 0, ::System::Array<::ProjectZ::InGame::GameObjects::Base::AFrame*>::Of({(::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::AFrame>())->__ctor(24, ::System::Array<::ProjectZ::InGame::GameObjects::Base::ASprite*>::Of({(::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::ASprite>())->__ctor(-15, -16, false, false), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::ASprite>())->__ctor(-13, -32, false, false), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::ASprite>())->__ctor(-16, -24, false, false), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::ASprite>())->__ctor(1, -56, false, true), static_cast<::ProjectZ::InGame::GameObjects::Base::ASprite*>(nullptr)})), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::AFrame>())->__ctor(8, ::System::Array<::ProjectZ::InGame::GameObjects::Base::ASprite*>::Of({(::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::ASprite>())->__ctor(-15, -16, false, false), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::ASprite>())->__ctor(-14, -32, false, true), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::ASprite>())->__ctor(-24, -28, false, false), static_cast<::ProjectZ::InGame::GameObjects::Base::ASprite*>(nullptr), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::ASprite>())->__ctor(-8, -24, false, true)})), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::AFrame>())->__ctor(8, ::System::Array<::ProjectZ::InGame::GameObjects::Base::ASprite*>::Of({(::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::ASprite>())->__ctor(-15, -16, false, false), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::ASprite>())->__ctor(-14, -32, false, true), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::ASprite>())->__ctor(-24, -32, false, false), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::ASprite>())->__ctor(-15, -8, true, true), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::ASprite>())->__ctor(-8, -24, false, true)})), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::AFrame>())->__ctor(40, ::System::Array<::ProjectZ::InGame::GameObjects::Base::ASprite*>::Of({(::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::ASprite>())->__ctor(-15, -16, false, false), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::ASprite>())->__ctor(-14, -32, false, true), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::ASprite>())->__ctor(-24, -32, false, false), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::ASprite>())->__ctor(-15, -8, true, true), static_cast<::ProjectZ::InGame::GameObjects::Base::ASprite*>(nullptr)}))}));
    this->_animator->Animations->Add(aniStandLeft);
    this->_animator->Animations->Add(aniStandRight);
    this->_animator->Animations->Add(aniPreJumpLeft);
    this->_animator->Animations->Add(aniPreJumpRight);
    this->_animator->Animations->Add(aniWalkLeft);
    this->_animator->Animations->Add(aniWalkRight);
    this->_animator->Animations->Add(aniHitLeft);
    this->_animator->Animations->Add(aniHitRight);
    this->_animator->Play_s(__S(2470));
    {
        int32_t i = 0;
        for (; (i < this->_positions->get_Length()); (i++))
        {
            (this->_positions->at(i) = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(0.0f, 0.0f, 0.0f));
        }
    }
    (this->_sprites->at(0) = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_s_CPosition_Vector2(__S(2471), this->_positions->at(0), ::Microsoft::Xna::Framework::Vector2::get_Zero()));
    (this->_sprites->at(1) = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_s_CPosition_Vector2(__S(2472), this->_positions->at(1), ::Microsoft::Xna::Framework::Vector2::get_Zero()));
    (this->_sprites->at(2) = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_s_CPosition_Vector2(__S(2462), this->_positions->at(2), ::Microsoft::Xna::Framework::Vector2::get_Zero()));
    (this->_sprites->at(3) = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_s_CPosition_Vector2(__S(2473), this->_positions->at(3), ::Microsoft::Xna::Framework::Vector2::get_Zero()));
    (this->_sprites->at(4) = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_s_CPosition_Vector2(__S(2474), this->_positions->at(4), ::Microsoft::Xna::Framework::Vector2::get_Zero()));
    ::ProjectZ::InGame::GameObjects::Base::Components::AnimationSheetComponent* animationComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AnimationSheetComponent>())->__ctor(this->_animator);
    (this->_body = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent* { auto __t1 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent>())->__ctor(this->EntityPosition, -14, -16, 28, 16, 8); (__t1->FieldRectangle = ::ProjectZ::Base::RectangleF::op_Implicit(this->Map->GetField_i_i(posX, posY))); (__t1->FieldLocked = false); (__t1->IgnoreHoles = true); (__t1->Gravity = -0.125f); (__t1->IsActive = false); return __t1; }()));
    (this->_aiComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AiComponent>())->__ctor());
    this->_aiComponent->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((this->_damageCooldown = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerSwitch>())->__ctor(500))));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateHidden = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t2 = this; return ::System::Delegate<void()>::Method((intptr_t)1885, __t2, [__t2]() -> void { __t2->UpdateHidden(); }); }()));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* statePreFall = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0();
    statePreFall->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown>())->__ctor(500, static_cast<::System::Delegate<void(double)>*>(nullptr), ::System::Delegate<void()>::New({static_cast<::System::Object*>(this)}, [=, this]() -> void
        {
            this->_aiComponent->ChangeState(__S(1183), false);
            return;
        }), true)));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateFall = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t4 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t3 = this; return ::System::Delegate<void()>::Method((intptr_t)1886, __t3, [__t3]() -> void { __t3->UpdateFall(); }); }())); (__t4->Init = ([&]() { auto __t5 = this; return ::System::Delegate<void()>::Method((intptr_t)1887, __t5, [__t5]() -> void { __t5->InitFall(); }); }())); return __t4; }());
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* statePostFall = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0();
    statePostFall->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown>())->__ctor(500, static_cast<::System::Delegate<void(double)>*>(nullptr), ::System::Delegate<void()>::New({static_cast<::System::Object*>(this)}, [=, this]() -> void
        {
            this->_aiComponent->ChangeState(__S(96), false);
            return;
        }), true)));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateIdle = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t6 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0(); (__t6->Init = ([&]() { auto __t7 = this; return ::System::Delegate<void()>::Method((intptr_t)1888, __t7, [__t7]() -> void { __t7->InitIdle(); }); }())); return __t6; }());
    stateIdle->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown>())->__ctor(350, static_cast<::System::Delegate<void(double)>*>(nullptr), ([&]() { auto __t8 = this; return ::System::Delegate<void()>::Method((intptr_t)1889, __t8, [__t8]() -> void { __t8->EndIdle(); }); }()), true)));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateWalk = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t10 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t9 = this; return ::System::Delegate<void()>::Method((intptr_t)1890, __t9, [__t9]() -> void { __t9->UpdateWalking(); }); }())); (__t10->Init = ([&]() { auto __t11 = this; return ::System::Delegate<void()>::Method((intptr_t)1891, __t11, [__t11]() -> void { __t11->InitWalk(); }); }())); return __t10; }());
    stateWalk->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown>())->__ctor(1000, static_cast<::System::Delegate<void(double)>*>(nullptr), ([&]() { auto __t12 = this; return ::System::Delegate<void()>::Method((intptr_t)1892, __t12, [__t12]() -> void { __t12->EndWalking(); }); }()), true)));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* statePreDamaged = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t14 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t13 = this; return ::System::Delegate<void()>::Method((intptr_t)1893, __t13, [__t13]() -> void { __t13->UpdatePreDamaged(); }); }())); (__t14->Init = ([&]() { auto __t15 = this; return ::System::Delegate<void()>::Method((intptr_t)1894, __t15, [__t15]() -> void { __t15->InitPreDamageState(); }); }())); return __t14; }());
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateDamaged = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t17 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t16 = this; return ::System::Delegate<void()>::Method((intptr_t)1895, __t16, [__t16]() -> void { __t16->UpdateDamaged(); }); }())); (__t17->Init = ([&]() { auto __t18 = this; return ::System::Delegate<void()>::Method((intptr_t)1896, __t18, [__t18]() -> void { __t18->InitDamageState(); }); }())); return __t17; }());
    stateDamaged->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((this->_damagedCountdown = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown>())->__ctor(3000, static_cast<::System::Delegate<void(double)>*>(nullptr), ::System::Delegate<void()>::New({static_cast<::System::Object*>(this)}, [=, this]() -> void
        {
            this->_aiComponent->ChangeState(__S(803), false);
            return;
        }), true))));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateWobble = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0();
    stateWobble->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((this->_wobbleCountdown = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown>())->__ctor(750, ([&]() { auto __t19 = this; return ::System::Delegate<void(double)>::Method((intptr_t)1897, __t19, [__t19](double __a0) -> void { __t19->WobbleTick(__a0); }); }()), ([&]() { auto __t20 = this; return ::System::Delegate<void()>::Method((intptr_t)1898, __t20, [__t20]() -> void { __t20->WobbleEnd(); }); }()), true))));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateStandingUp = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t21 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0(); (__t21->Init = ([&]() { auto __t22 = this; return ::System::Delegate<void()>::Method((intptr_t)1899, __t22, [__t22]() -> void { __t22->InitStandingUp(); }); }())); return __t21; }());
    stateStandingUp->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((this->_standUpCountdown = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown>())->__ctor(750, ([&]() { auto __t23 = this; return ::System::Delegate<void(double)>::Method((intptr_t)1900, __t23, [__t23](double __a0) -> void { __t23->StandUpTick(__a0); }); }()), ([&]() { auto __t24 = this; return ::System::Delegate<void()>::Method((intptr_t)1901, __t24, [__t24]() -> void { __t24->StandUpEnd(); }); }()), true))));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* statePreJump = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t25 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0(); (__t25->Init = ([&]() { auto __t26 = this; return ::System::Delegate<void()>::Method((intptr_t)1902, __t26, [__t26]() -> void { __t26->InitPreJump(); }); }())); return __t25; }());
    statePreJump->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown>())->__ctor(500, static_cast<::System::Delegate<void(double)>*>(nullptr), ::System::Delegate<void()>::New({static_cast<::System::Object*>(this)}, [=, this]() -> void
        {
            this->_aiComponent->ChangeState(__S(1087), false);
            return;
        }), true)));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateJump = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t28 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t27 = this; return ::System::Delegate<void()>::Method((intptr_t)1903, __t27, [__t27]() -> void { __t27->UpdateJump(); }); }())); (__t28->Init = ([&]() { auto __t29 = this; return ::System::Delegate<void()>::Method((intptr_t)1904, __t29, [__t29]() -> void { __t29->InitJump(); }); }())); return __t28; }());
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* statePostJump = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t30 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0(); (__t30->Init = ([&]() { auto __t31 = this; return ::System::Delegate<void()>::Method((intptr_t)1905, __t31, [__t31]() -> void { __t31->InitPostJump(); }); }())); return __t30; }());
    statePostJump->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown>())->__ctor(300, static_cast<::System::Delegate<void(double)>*>(nullptr), ::System::Delegate<void()>::New({static_cast<::System::Object*>(this)}, [=, this]() -> void
        {
            this->_aiComponent->ChangeState(__S(96), false);
            return;
        }), true)));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateAttack = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t33 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t32 = this; return ::System::Delegate<void()>::Method((intptr_t)1906, __t32, [__t32]() -> void { __t32->UpdateAttack(); }); }())); (__t33->Init = ([&]() { auto __t34 = this; return ::System::Delegate<void()>::Method((intptr_t)1907, __t34, [__t34]() -> void { __t34->InitAttack(); }); }())); return __t33; }());
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* statePreFlee = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t35 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0(); (__t35->Init = ([&]() { auto __t36 = this; return ::System::Delegate<void()>::Method((intptr_t)1902, __t36, [__t36]() -> void { __t36->InitPreJump(); }); }())); return __t35; }());
    statePreFlee->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown>())->__ctor(250, static_cast<::System::Delegate<void(double)>*>(nullptr), ::System::Delegate<void()>::New({static_cast<::System::Object*>(this)}, [=, this]() -> void
        {
            this->_aiComponent->ChangeState(__S(1093), false);
            return;
        }), true)));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateFlee = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t37 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0(); (__t37->Init = ([&]() { auto __t38 = this; return ::System::Delegate<void()>::Method((intptr_t)1908, __t38, [__t38]() -> void { __t38->InitFlee(); }); }())); return __t37; }());
    stateFlee->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown>())->__ctor(400, ([&]() { auto __t39 = this; return ::System::Delegate<void(double)>::Method((intptr_t)1909, __t39, [__t39](double __a0) -> void { __t39->FleeTick(__a0); }); }()), ([&]() { auto __t40 = this; return ::System::Delegate<void()>::Method((intptr_t)1910, __t40, [__t40]() -> void { __t40->FleeEnd(); }); }()), true)));
    this->_aiComponent->States->Add(__S(759), stateHidden);
    this->_aiComponent->States->Add(__S(2475), statePreFall);
    this->_aiComponent->States->Add(__S(1183), stateFall);
    this->_aiComponent->States->Add(__S(2476), statePostFall);
    this->_aiComponent->States->Add(__S(96), stateIdle);
    this->_aiComponent->States->Add(__S(232), stateWalk);
    this->_aiComponent->States->Add(__S(2477), statePreDamaged);
    this->_aiComponent->States->Add(__S(729), stateDamaged);
    this->_aiComponent->States->Add(__S(803), stateWobble);
    this->_aiComponent->States->Add(__S(2478), stateStandingUp);
    this->_aiComponent->States->Add(__S(2412), statePreJump);
    this->_aiComponent->States->Add(__S(1087), stateJump);
    this->_aiComponent->States->Add(__S(2413), statePostJump);
    this->_aiComponent->States->Add(__S(236), stateAttack);
    this->_aiComponent->States->Add(__S(2479), statePreFlee);
    this->_aiComponent->States->Add(__S(1093), stateFlee);
    (this->_sprite = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_CPosition(this->EntityPosition));
    int32_t lives = (((this->_encounterNumber == 1) || (this->_encounterNumber == 2)) ? this->_livesMid : this->_lives);
    (this->_realLives = ((this->_encounterNumber == 3) ? 192 : 256));
    (this->_aiDamageState = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiDamageState* { auto __t41 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiDamageState>())->__ctor(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this), this->_body, this->_aiComponent, this->_sprite, lives, 0, false, false, 396); (__t41->BossHitSound = true); (__t41->HitMultiplierX = 3.0f); (__t41->HitMultiplierY = 3.0f); return __t41; }()));
    if ((this->_encounterNumber != 3))
    {
        (this->_aiDamageState->OnDeath = ([&]() { auto __t42 = this; return ::System::Delegate<void(bool)>::Method((intptr_t)1911, __t42, [__t42](bool __a0) -> void { __t42->OnDeath(__a0); }); }()));
    }
    else
    {
        this->_aiDamageState->AddBossDamageState(([&]() { auto __t43 = this; return ::System::Delegate<void()>::Method((intptr_t)1912, __t43, [__t43]() -> void { __t43->OnBossDeath(); }); }()));
    }
    if ((this->_encounterNumber == 1))
    {
        ::ProjectZ::Game1::GameManager->SaveManager->SetString(__S(447), __S(73));
    }
    (this->_aiDamageState->ExplosionOffsetY = 8);
    this->_aiComponent->ChangeState(__S(759), false);
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* damageCollider = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, -14.0f, -24.0f, 0.0f, 28.0f, 24.0f, 8.0f, false);
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* hittableBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, -12.0f, -26.0f, 0.0f, 24.0f, 24.0f, 8.0f, false);
    ([&]() { auto __t44 = ::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent::Index; auto __t45 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_damageField = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent>())->__ctor(damageCollider, ::ProjectZ::InGame::Things::HitType::Enemy, 4))); this->AddComponent(__t44, __t45); }());
    ([&]() { auto __t46 = ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent::Index; auto __t47 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_pushComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent>())->__ctor_CBox_PushableTemplate(damageCollider, ([&]() { auto __t48 = this; return ::System::Delegate<bool(::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType)>::Method((intptr_t)1913, __t48, [__t48](::Microsoft::Xna::Framework::Vector2 __a0, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType __a1) -> bool { return __t48->OnPush(__a0, __a1); }); }())))); this->AddComponent(__t46, __t47); }());
    ([&]() { auto __t49 = ::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent::Index; auto __t50 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_hitComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent>())->__ctor(hittableBox, ([&]() { auto __t51 = this; return ::System::Delegate<::ProjectZ::InGame::Things::Values_HitCollision(::ProjectZ::InGame::GameObjects::Base::GameObject*, ::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::Things::HitType, int32_t, bool)>::Method((intptr_t)1914, __t51, [__t51](::ProjectZ::InGame::GameObjects::Base::GameObject* __a0, ::Microsoft::Xna::Framework::Vector2 __a1, ::ProjectZ::InGame::Things::HitType __a2, int32_t __a3, bool __a4) -> ::ProjectZ::InGame::Things::Values_HitCollision { return __t51->OnHit(__a0, __a1, __a2, __a3, __a4); }); }())))); this->AddComponent(__t49, __t50); }());
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::AiComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_aiComponent));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_body));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BaseAnimationComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(animationComponent));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent>())->__ctor_DrawTemplate_i_CPosition(([&]() { auto __t52 = this; return ::System::Delegate<void(::Microsoft::Xna::Framework::Graphics::SpriteBatch*)>::Method((intptr_t)1915, __t52, [__t52](::Microsoft::Xna::Framework::Graphics::SpriteBatch* __a0) -> void { __t52->Draw(__a0); }); }()), ::ProjectZ::InGame::Things::Values::LayerPlayer, this->EntityPosition)));
    ([&]() { auto __t53 = ::ProjectZ::InGame::GameObjects::Base::Components::DrawShadowComponent::Index; auto __t54 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_shadowComponent = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::ShadowBodyDrawComponent* { auto __t55 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::ShadowBodyDrawComponent>())->__ctor(this->EntityPosition); (__t55->IsActive = false); (__t55->ShadowWidth = 22); (__t55->ShadowHeight = 6); return __t55; }()))); this->AddComponent(__t53, __t54); }());
    if ((!::System::String::IsNullOrEmpty(this->_saveKey)))
    {
        this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::KeyChangeListenerComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::KeyChangeListenerComponent>())->__ctor_KeyChangeTemplate(([&]() { auto __t56 = this; return ::System::Delegate<void()>::Method((intptr_t)1916, __t56, [__t56]() -> void { __t56->OnKeyChange(); }); }()))));
        ::System::String* encounterState = ::ProjectZ::Game1::GameManager->SaveManager->GetString_s(this->_saveKey);
        if ((::System::String::op_Equality(encounterState, __S(466)) && (this->_encounterNumber == 3)))
        {
            this->SpawnHookshot();
        }
    }
    (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Things::ObjSpriteShadow>())->__ctor_Map_GameObject_i_s(map, static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this), ::ProjectZ::InGame::Things::Values::LayerPlayer, __S(839));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossMasterStalfos::OnKeyChange() -> void {
    (this->_encounterState = ::ProjectZ::Game1::GameManager->SaveManager->GetString_s(this->_saveKey));
    if (::System::String::op_Equality(this->_encounterState, static_cast<::System::String*>(nullptr)))
    {
        (this->_encounterState = __S(7));
    }
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossMasterStalfos::InitFlee() -> void {
    ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(2437), true, 1.0f, 0.0f, false, 0.0f);
    (this->_body->IsActive = false);
    (this->_damageField->IsActive = false);
    this->_animator->Play_s(::System::String::Concat(__S(226), ::System::ToStr(this->_direction)));
    ::ProjectZ::Game1::AudioManager->SetMusicFadeTransition(-1, 2, 350.0f);
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossMasterStalfos::FleeTick(double counter) -> void {
    float state = (static_cast<float>((400.0 - counter)) / 400.0f);
    (this->EntityPosition->Z = (::System::MathF::Sin(((state * 3.1415927f) * 0.4f)) * 80.0f));
    (this->_transparency = ::System::MathF::Min(((1.0f - state) / 0.25f), 1.0f));
    (this->_shadowComponent->Transparency = (1.0f - state));
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossMasterStalfos::FleeEnd() -> void {
    if ((!::System::String::IsNullOrEmpty(this->_saveKey)))
    {
        ::ProjectZ::Game1::GameManager->SaveManager->SetString(this->_saveKey, ::System::Prim<int32_t>::ToString((this->_encounterNumber + 1)));
    }
    this->Map->Objects->DeleteObjects->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
    this->set_IsVisible(false);
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossMasterStalfos::UpdateHidden() -> void {
    if ((::System::String::op_Equality(this->_encounterState, ::System::Prim<int32_t>::ToString(this->_encounterNumber)) && (this->_body->FieldRectangle).Contains_Vector2(::ProjectZ::InGame::Map::MapManager::ObjLink->get_CenterPosition())))
    {
        ::ProjectZ::Game1::AudioManager->SetMusicFadeTransition(79, 2, 350.0f);
        this->_aiComponent->ChangeState(__S(2475), false);
    }
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossMasterStalfos::InitFall() -> void {
    ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(1040), true, 1.0f, 0.0f, false, 0.0f);
    this->_animator->Play_s(__S(2464));
    (this->_shadowComponent->IsActive = true);
    (this->_body->IsActive = true);
    this->set_IsVisible(true);
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossMasterStalfos::UpdateFall() -> void {
    (this->_transparency = ::System::MathF::Min(((100.0f - this->EntityPosition->Z) / 10.0f), 1.0f));
    if (this->_body->IsGrounded)
    {
        this->_animator->Play_s(__S(2466));
        this->_aiComponent->ChangeState(__S(2476), false);
    }
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossMasterStalfos::InitAttack() -> void {
    (this->_attackSound = false);
    (this->_body->VelocityTarget = ::Microsoft::Xna::Framework::Vector2::get_Zero());
    this->_animator->Play_s(::System::String::Concat(__S(1092), ::System::ToStr(this->_direction)));
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossMasterStalfos::UpdateAttack() -> void {
    if (((this->_animator->get_CurrentFrameIndex() == 1) || (this->_animator->get_CurrentFrameIndex() == 2)))
    {
        if ((!this->_attackSound))
        {
            (this->_attackSound = true);
            ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(2480), true, 1.0f, 0.0f, false, 0.0f);
        }
        ::ProjectZ::Base::Box damageBox = ::ProjectZ::Base::Box(((this->EntityPosition->get_X() - 16.0f) + static_cast<float>(((this->_direction == -1) ? -6 : 6))), (this->EntityPosition->get_Y() - 22.0f), 0.0f, 32.0f, 38.0f, 8.0f);
        if ((damageBox).Intersects(::ProjectZ::InGame::Map::MapManager::ObjLink->get_Body()->BodyBox->Box))
        {
            ::Microsoft::Xna::Framework::Vector2 direction = (::ProjectZ::InGame::Map::MapManager::ObjLink->get_Position() - this->EntityPosition->get_Position());
            if ((direction != ::Microsoft::Xna::Framework::Vector2::get_Zero()))
            {
                (direction).Normalize();
            }
            ::ProjectZ::InGame::Map::MapManager::ObjLink->HitPlayer_Vector2_HitType_i_b_d((direction * 2.5f), ::ProjectZ::InGame::Things::HitType::Boss, 4, false, 0.0);
        }
    }
    if ((!this->_animator->IsPlaying))
    {
        this->_aiComponent->ChangeState(__S(96), false);
    }
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossMasterStalfos::InitIdle() -> void {
    (this->_body->VelocityTarget = ::Microsoft::Xna::Framework::Vector2::get_Zero());
    ::Microsoft::Xna::Framework::Vector2 playerDirection = (::ProjectZ::InGame::Map::MapManager::ObjLink->get_Position() - this->EntityPosition->get_Position());
    (this->_direction = (((playerDirection).X < 0.0f) ? -1 : 1));
    this->_animator->Play_s(::System::String::Concat(__S(226), ::System::ToStr(this->_direction)));
    (this->_vulnerable = true);
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossMasterStalfos::EndIdle() -> void {
    if ((((this->_aiDamageState->CurrentLives - this->_realHits) <= 0) && (this->_encounterNumber != 3)))
    {
        this->OnDeath(false);
    }
    if (this->_flee)
    {
        ::ProjectZ::Game1::GameManager->StartDialogPath(__S(2481));
        this->_aiComponent->ChangeState(__S(2479), false);
        return;
    }
    if (((this->_encounterNumber > 0) && (!this->_shownIntroText)))
    {
        (this->_shownIntroText = true);
        ::ProjectZ::Game1::GameManager->StartDialogPath(((this->_encounterNumber == 3) ? __S(2482) : __S(2483)));
    }
    ::Microsoft::Xna::Framework::Vector2 playerDirection = (::ProjectZ::InGame::Map::MapManager::ObjLink->get_Position() - this->EntityPosition->get_Position());
    if ((((::System::Math::Abs((playerDirection).X) < 24.0f) && (0.0f < (playerDirection).Y)) && ((playerDirection).Y < 18.0f)))
    {
        this->_aiComponent->ChangeState(__S(236), false);
    }
    else
    {
        if ((((::System::Math::Abs((playerDirection).X) < 28.0f) && (0.0f < (playerDirection).Y)) && ((playerDirection).Y < 48.0f)))
        {
            this->_aiComponent->ChangeState(__S(232), false);
        }
        else
        {
            this->_aiComponent->ChangeState(__S(2412), false);
        }
    }
    (this->_vulnerable = false);
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossMasterStalfos::InitPreJump() -> void {
    ::Microsoft::Xna::Framework::Vector2 playerDirection = (::ProjectZ::InGame::Map::MapManager::ObjLink->get_Position() - this->EntityPosition->get_Position());
    (this->_direction = (((playerDirection).X < 0.0f) ? -1 : 1));
    this->_animator->Play_s(::System::String::Concat(__S(2412), ::System::ToStr(this->_direction)));
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossMasterStalfos::InitJump() -> void {
    ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(1115), true, 1.0f, 0.0f, false, 0.0f);
    this->_animator->Play_s(::System::String::Concat(__S(226), ::System::ToStr(this->_direction)));
    ::Microsoft::Xna::Framework::Vector2 playerDirection = (::ProjectZ::InGame::Map::MapManager::ObjLink->get_Position() - this->EntityPosition->get_Position());
    if ((playerDirection != ::Microsoft::Xna::Framework::Vector2::get_Zero()))
    {
        if (((playerDirection).Y < 0.0f))
        {
            ((playerDirection).Y *= 2.0f);
        }
        (playerDirection).Normalize();
        (this->_body->VelocityTarget = (playerDirection * 1.5f));
        ((this->_body->Velocity).Z = 3.0f);
    }
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossMasterStalfos::UpdateJump() -> void {
    if ((this->_body->IsGrounded && ((this->_body->Velocity).Z <= 0.0f)))
    {
        this->_aiComponent->ChangeState(__S(2413), false);
        (this->_body->VelocityTarget = ::Microsoft::Xna::Framework::Vector2::get_Zero());
    }
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossMasterStalfos::InitPostJump() -> void {
    this->_animator->Play_s(::System::String::Concat(__S(2412), ::System::ToStr(this->_direction)));
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossMasterStalfos::InitWalk() -> void {
    ::Microsoft::Xna::Framework::Vector2 playerDirection = (::ProjectZ::InGame::Map::MapManager::ObjLink->get_Position() - this->EntityPosition->get_Position());
    (this->_direction = (((playerDirection).X < 0.0f) ? -1 : 1));
    this->_animator->Play_s(::System::String::Concat(__S(232), ::System::ToStr(this->_direction)));
    if ((playerDirection != ::Microsoft::Xna::Framework::Vector2::get_Zero()))
    {
        (playerDirection).Normalize();
        (this->_body->VelocityTarget = (playerDirection * 0.5f));
    }
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossMasterStalfos::UpdateWalking() -> void {
    ::Microsoft::Xna::Framework::Vector2 playerDirection = (::ProjectZ::InGame::Map::MapManager::ObjLink->get_Position() - this->EntityPosition->get_Position());
    if ((((::System::Math::Abs((playerDirection).X) < 24.0f) && (0.0f < (playerDirection).Y)) && ((playerDirection).Y < 18.0f)))
    {
        this->_aiComponent->ChangeState(__S(236), false);
    }
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossMasterStalfos::EndWalking() -> void {
    this->_aiComponent->ChangeState(__S(96), false);
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossMasterStalfos::InitPreDamageState() -> void {
    (this->_body->Velocity = ::Microsoft::Xna::Framework::Vector3::get_Zero());
    (this->_body->VelocityTarget = ::Microsoft::Xna::Framework::Vector2::get_Zero());
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossMasterStalfos::UpdatePreDamaged() -> void {
    if (((this->_body->IsGrounded && (!this->_aiDamageState->IsInDamageState())) && ((this->_body->Velocity).Length() < 0.1f)))
    {
        this->_aiComponent->ChangeState(__S(729), false);
    }
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossMasterStalfos::InitDamageState() -> void {
    (this->_body->Velocity = ::Microsoft::Xna::Framework::Vector3::get_Zero());
    (this->_body->VelocityTarget = ::Microsoft::Xna::Framework::Vector2::get_Zero());
    (this->_damageField->IsActive = false);
    if ((!this->_swordShotHit))
    {
        ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(2484), true, 1.0f, 0.0f, false, 0.0f);
    }
    {
        int32_t i = 0;
        for (; (i < this->_partVelocity->get_Length()); (i++))
        {
            (this->_damageCounters->at(i) = this->_damageTime->at(i));
            (this->_partVelocity->at(i) = 0.0f);
        }
    }
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossMasterStalfos::UpdateDamaged() -> void {
    (this->_damageState = true);
    (this->_vulnerable = false);
    {
        int32_t i = 1;
        for (; (i < this->_partVelocity->get_Length()); (i++))
        {
            (this->_damageCounters->at(i) -= ::ProjectZ::Game1::DeltaTime);
            if ((this->_damageCounters->at(i) < 0.0f))
            {
                (this->_partVelocity->at(i) += (this->_partGravity * ::ProjectZ::Game1::TimeMultiplier));
                float velocityOffset = (this->_partVelocity->at(i) * ::ProjectZ::Game1::TimeMultiplier);
                if (((this->_positions->at(i)->Z - velocityOffset) > (static_cast<float>((this->_sprites->at(i)->SourceRectangle).Height) - this->_partOffset->at(i))))
                {
                    (this->_positions->at(i)->Z -= velocityOffset);
                }
                else
                {
                    (this->_positions->at(i)->Z = (static_cast<float>((this->_sprites->at(i)->SourceRectangle).Height) - this->_partOffset->at(i)));
                }
            }
        }
    }
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossMasterStalfos::WobbleTick(double counter) -> void {
    (this->_positions->at(1)->Z = (static_cast<float>(((this->_sprites->at(1)->SourceRectangle).Height + 1)) - ::System::MathF::Sin((1.5707964f + (3.1415927f * (((750.0f - static_cast<float>(counter)) / 1000.0f) * 15.0f))))));
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossMasterStalfos::WobbleEnd() -> void {
    this->_aiComponent->ChangeState(__S(2478), false);
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossMasterStalfos::InitStandingUp() -> void {
    {
        int32_t i = 0;
        for (; (i < this->_partVelocity->get_Length()); (i++))
        {
            (this->_standCounters->at(i) = this->_damageTime->at(i));
        }
    }
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossMasterStalfos::StandUpTick(double counter) -> void {
    {
        int32_t i = 0;
        for (; (i < this->_partVelocity->get_Length()); (i++))
        {
            (this->_standCounters->at(i) -= ::ProjectZ::Game1::DeltaTime);
            if ((this->_standCounters->at(i) < 0.0f))
            {
                float speed = (0.5f * ::ProjectZ::Game1::TimeMultiplier);
                if (((this->_positions->at(i)->Z + speed) < static_cast<float>((-(this->_animator->get_CurrentFrame()->Sprites->at(i)->Offset).Y))))
                {
                    (this->_positions->at(i)->Z += speed);
                }
                else
                {
                    (this->_positions->at(i)->Z = static_cast<float>((-(this->_animator->get_CurrentFrame()->Sprites->at(i)->Offset).Y)));
                }
            }
        }
    }
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossMasterStalfos::StandUpEnd() -> void {
    if ((this->_aiDamageState->CurrentLives > 0))
    {
        (this->_damageField->IsActive = true);
    }
    (this->_swordShotHit = false);
    (this->_aiDamageState->MoveBody = true);
    this->_damageCooldown->Reset();
    (this->_damageState = false);
    this->_aiComponent->ChangeState(__S(96), false);
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossMasterStalfos::OnDeath(bool pieceOfPower) -> void {
    (this->_flee = true);
    (this->_damageField->IsActive = false);
    (this->_hitComponent->IsActive = false);
    (this->_pushComponent->IsActive = false);
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossMasterStalfos::OnBossDeath() -> void {
    this->TryEarnAchievement();
    if ((!::System::String::IsNullOrEmpty(this->_saveKey)))
    {
        ::ProjectZ::Game1::GameManager->SaveManager->SetString(this->_saveKey, ::System::Prim<int32_t>::ToString((this->_encounterNumber + 1)));
    }
    ::ProjectZ::Game1::AudioManager->SetMusicFadeTransition(-1, 2, 350.0f);
    if ((this->_encounterNumber == 3))
    {
        this->SpawnHookshot();
    }
    else
    {
        this->SpawnSmallKey();
    }
    this->Map->Objects->DeleteObjects->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossMasterStalfos::TryEarnAchievement() -> void {
    if ((this->_encounterNumber == 3))
    {
        if (::System::String::op_Equality(::ProjectZ::Game1::GameManager->SaveManager->GetString_s_s(__S(447), __S(7)), __S(73)))
        {
            ::ProjectZ::InGame::SaveLoad::AchievementManager::Earn(66, true);
        }
        ::ProjectZ::Game1::GameManager->SaveManager->RemoveString(__S(447));
    }
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossMasterStalfos::SpawnHookshot() -> void {
    ::ProjectZ::InGame::GameObjects::Things::ObjItem* objItem = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Things::ObjItem>())->__ctor_Map_i_i_s_s_s_s_b(this->Map, (static_cast<int32_t>(this->EntityPosition->get_X()) - 8), (static_cast<int32_t>(this->EntityPosition->get_Y()) - 16), __S(691), __S(2485), __S(414), static_cast<::System::String*>(nullptr), false);
    this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(objItem));
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossMasterStalfos::SpawnSmallKey() -> void {
    ::System::String* saveKey = ::System::String::Concat(::System::String::Concat(this->_saveKey, __S(2486)), ::System::ToStr(this->_encounterNumber));
    ::ProjectZ::InGame::GameObjects::Things::ObjItem* objItem = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Things::ObjItem>())->__ctor_Map_i_i_s_s_s_s_b(this->Map, (static_cast<int32_t>(this->EntityPosition->get_X()) - 8), (static_cast<int32_t>(this->EntityPosition->get_Y()) - 16), __S(691), saveKey, __S(102), __S(401), false);
    this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(objItem));
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossMasterStalfos::Draw(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch) -> void {
    if ((static_cast<::System::Object*>(this->_sprite->SpriteShader) != static_cast<::System::Object*>(nullptr)))
    {
        spriteBatch->End();
        ::ProjectZ::InGame::Map::ObjectManager::SpriteBatchBegin(spriteBatch, this->_sprite->SpriteShader);
    }
    (this->_sprites->at(0)->IsVisible = (static_cast<float>(((this->_sprites->at(1)->SourceRectangle).Height + 2)) < this->_positions->at(1)->Z));
    {
        int32_t i = 0;
        for (; (i < this->_positions->get_Length()); (i++))
        {
            int32_t spriteIndex = this->_drawOrder->at(i);
            if ((static_cast<::System::Object*>(this->_animator->get_CurrentFrame()->Sprites->at(spriteIndex)) == static_cast<::System::Object*>(nullptr)))
            {
                continue;
            }
            this->_positions->at(spriteIndex)->set_X((this->EntityPosition->get_X() + static_cast<float>((this->_animator->get_CurrentFrame()->Sprites->at(spriteIndex)->Offset).X)));
            this->_positions->at(spriteIndex)->set_Y(this->EntityPosition->get_Y());
            if ((!this->_damageState))
            {
                (this->_positions->at(spriteIndex)->Z = (this->EntityPosition->Z - static_cast<float>((this->_animator->get_CurrentFrame()->Sprites->at(spriteIndex)->Offset).Y)));
                (this->_sprites->at(spriteIndex)->SpriteEffect = ((this->_animator->get_CurrentFrame()->Sprites->at(spriteIndex)->MirroredV ? static_cast<::Microsoft::Xna::Framework::Graphics::SpriteEffects>(2) : static_cast<::Microsoft::Xna::Framework::Graphics::SpriteEffects>(0)) | (this->_animator->get_CurrentFrame()->Sprites->at(spriteIndex)->MirroredH ? static_cast<::Microsoft::Xna::Framework::Graphics::SpriteEffects>(1) : static_cast<::Microsoft::Xna::Framework::Graphics::SpriteEffects>(0))));
            }
            (this->_sprites->at(spriteIndex)->Color = (::Microsoft::Xna::Framework::Color::get_White() * this->_transparency));
            this->_sprites->at(spriteIndex)->Draw(spriteBatch);
        }
    }
    if ((static_cast<::System::Object*>(this->_sprite->SpriteShader) != static_cast<::System::Object*>(nullptr)))
    {
        spriteBatch->End();
        ::ProjectZ::InGame::Map::ObjectManager::SpriteBatchBegin(spriteBatch, static_cast<::ProjectZ::InGame::Graphics::SpriteShader*>(nullptr));
    }
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossMasterStalfos::OnPush(::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType type) -> bool {
    if ((!this->_damageField->IsActive))
    {
        return false;
    }
    if ((type == ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType::Impact))
    {
        (this->_body->Velocity = ::Microsoft::Xna::Framework::Vector3((direction).X, (direction).Y, (this->_body->Velocity).Z));
    }
    return true;
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossMasterStalfos::PauseDownedState(float pauseTime) -> void {
    {
        auto __t2 = this->_aiComponent->CurrentStateId;
        if (::System::String::op_Equality(__t2, __S(729)))
        {
            {
                (this->_damagedCountdown->CurrentTime += static_cast<double>(pauseTime));
                goto __sw_end1;
            }
        }
        else if (::System::String::op_Equality(__t2, __S(803)))
        {
            {
                (this->_wobbleCountdown->CurrentTime = ::System::Math::Min((this->_wobbleCountdown->CurrentTime + static_cast<double>(pauseTime)), 750.0));
                goto __sw_end1;
            }
        }
        else if (::System::String::op_Equality(__t2, __S(2478)))
        {
            {
                (this->_standUpCountdown->CurrentTime += static_cast<double>(pauseTime));
                {
                    int32_t i = 0;
                    for (; (i < this->_standCounters->get_Length()); (i++))
                    {
                        (this->_standCounters->at(i) += pauseTime);
                    }
                }
                goto __sw_end1;
            }
        }
    }
    __sw_end1:;
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossMasterStalfos::OnHit(::ProjectZ::InGame::GameObjects::Base::GameObject* gameObject, ::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::Things::HitType hitType, int32_t damage, bool pieceOfPower) -> ::ProjectZ::InGame::Things::Values_HitCollision {
    std::function<::ProjectZ::InGame::Things::Values_HitCollision()> SimulateHitBug;
    std::function<::ProjectZ::InGame::Things::Values_HitCollision()> SimulateDeathBug;
    bool inDamageState = this->_aiDamageState->IsInDamageState();
    bool isBombArrow = ((hitType & ::ProjectZ::InGame::Things::HitType::BombArrow) == ::ProjectZ::InGame::Things::HitType::BombArrow);
    SimulateHitBug = [&]() -> ::ProjectZ::InGame::Things::Values_HitCollision
    {
        (this->_realHits++);
        this->_aiDamageState->OnHit(gameObject, direction, hitType, 0, pieceOfPower);
        this->_aiDamageState->SetDamageState(true);
        return ::ProjectZ::InGame::Things::Values_HitCollision::Blocking;
    };
    SimulateDeathBug = [&]() -> ::ProjectZ::InGame::Things::Values_HitCollision
    {
        if ((!this->_aiComponent->States->ContainsKey(__S(681))))
        {
            this->_aiDamageState->AddBossDamageState(([&]() { auto __t1 = this; return ::System::Delegate<void()>::Method((intptr_t)1912, __t1, [__t1]() -> void { __t1->OnBossDeath(); }); }()));
        }
        ::ProjectZ::InGame::Things::Values_HitCollision result = this->_aiDamageState->OnHit(gameObject, direction, hitType, 500, pieceOfPower);
        if ((this->_aiDamageState->CurrentLives <= 0))
        {
            (this->_damageField->IsActive = false);
            (this->_hitComponent->IsActive = false);
            (this->_pushComponent->IsActive = false);
        }
        return result;
    };
    if (((hitType == ::ProjectZ::InGame::Things::HitType::SwordShot) && (::System::String::op_Equality(this->_aiComponent->CurrentStateId, __S(729)) || ::System::String::op_Equality(this->_aiComponent->CurrentStateId, __S(803)))))
    {
        if ((this->_realLives > 0))
        {
            ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(686), true, 1.0f, 0.0f, false, 0.0f);
            (this->_realLives -= 1);
            (this->_shownIntroText = true);
            (this->_swordShotHit = true);
            (this->_aiDamageState->MoveBody = false);
            this->PauseDownedState(150.0f);
            return ((this->_realLives <= 0) ? SimulateDeathBug() : SimulateHitBug());
        }
        return SimulateDeathBug();
    }
    else
    {
        if ((hitType == ::ProjectZ::InGame::Things::HitType::SwordShot))
        {
            return ::ProjectZ::InGame::Things::Values_HitCollision::RepellingParticle;
        }
    }
    if (isBombArrow)
    {
        if ((::System::String::op_Equality(this->_aiComponent->CurrentStateId, __S(729)) || ::System::String::op_Equality(this->_aiComponent->CurrentStateId, __S(803))))
        {
            if ((this->_realLives > 0))
            {
                if ((this->_encounterNumber > 0))
                {
                    ::ProjectZ::Game1::GameManager->SaveManager->RemoveString(__S(447));
                }
                ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(686), true, 1.0f, 0.0f, false, 0.0f);
                (this->_realLives -= 64);
                (this->_shownIntroText = true);
                return ((this->_realLives <= 0) ? SimulateDeathBug() : SimulateHitBug());
            }
            return SimulateDeathBug();
        }
        return ::ProjectZ::InGame::Things::Values_HitCollision::RepellingParticle;
    }
    if (((this->_aiDamageState->CurrentLives <= 0) || inDamageState))
    {
        return ::ProjectZ::InGame::Things::Values_HitCollision::None;
    }
    if (((this->_vulnerable && !::System::String::op_Equality(this->_aiComponent->CurrentStateId, __S(2477))) || ((((((this->_damageCooldown->State && ((hitType & ::ProjectZ::InGame::Things::HitType::AnySword) != static_cast<::ProjectZ::InGame::Things::HitType>(0))) && !::System::String::op_Equality(this->_aiComponent->CurrentStateId, __S(2477))) && !::System::String::op_Equality(this->_aiComponent->CurrentStateId, __S(729))) && !::System::String::op_Equality(this->_aiComponent->CurrentStateId, __S(236))) && !::System::String::op_Equality(this->_aiComponent->CurrentStateId, __S(803))) && !::System::String::op_Equality(this->_aiComponent->CurrentStateId, __S(2478)))))
    {
        (this->_realLives -= 1);
        (this->_shownIntroText = true);
        this->_aiComponent->ChangeState(__S(2477), false);
        this->_aiDamageState->SetDamageState(false);
        ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(686), true, 1.0f, 0.0f, false, 0.0f);
        return ::ProjectZ::InGame::Things::Values_HitCollision::Repelling;
    }
    if (((this->_body->Velocity).Length() < 0.01f))
    {
        ((this->_body->Velocity).X = (direction).X);
        ((this->_body->Velocity).Y = (direction).Y);
    }
    if (((::System::String::op_Equality(this->_aiComponent->CurrentStateId, __S(729)) || ::System::String::op_Equality(this->_aiComponent->CurrentStateId, __S(803))) && ((hitType & ::ProjectZ::InGame::Things::HitType::Bomb) != static_cast<::ProjectZ::InGame::Things::HitType>(0))))
    {
        (this->_realLives -= 4);
        this->_aiDamageState->OnHit(gameObject, direction, hitType, damage, pieceOfPower);
        if (((this->_aiDamageState->CurrentLives - this->_realHits) <= 0))
        {
            this->OnDeath(false);
        }
    }
    if ((this->_realLives <= 0))
    {
        SimulateDeathBug();
    }
    return ::ProjectZ::InGame::Things::Values_HitCollision::RepellingParticle;
}

// ---- ObjDoorEgg.cs
auto ::ProjectZ::InGame::GameObjects::Things::ObjDoorEgg::__ctor_0() -> ::ProjectZ::InGame::GameObjects::Things::ObjDoorEgg* {
    this->_relicOffsets = ::System::Array<::Microsoft::Xna::Framework::Vector2>::New(8);
    this->_showInstrument = ::System::Array<bool>::New(8);
    this->_instrumentCounter = -500.0f;
    this->_drawInstruments = true;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_s(__S(1506));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjDoorEgg::__ctor_Map_i_i_s(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY, ::System::String* saveId) -> ::ProjectZ::InGame::GameObjects::Things::ObjDoorEgg* {
    this->_relicOffsets = ::System::Array<::Microsoft::Xna::Framework::Vector2>::New(8);
    this->_showInstrument = ::System::Array<bool>::New(8);
    this->_instrumentCounter = -500.0f;
    this->_drawInstruments = true;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>((posX + 8)), static_cast<float>((posY + 16)), 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(-8, -16, 16, 16));
    (this->_saveKey = saveId);
    if (((!::System::String::IsNullOrEmpty(this->_saveKey)) && ::System::String::op_Equality(::ProjectZ::Game1::GameManager->SaveManager->GetString_s(this->_saveKey), __S(73))))
    {
        (this->IsDead = true);
        return this;
    }
    (this->_doorSprite = ::ProjectZ::InGame::Graphics::Resources::GetSprite(__S(1506)));
    (this->_relicOffsets->at(7) = ::Microsoft::Xna::Framework::Vector2(-16.0f, -40.0f));
    (this->_relicOffsets->at(0) = ::Microsoft::Xna::Framework::Vector2(16.0f, -40.0f));
    (this->_relicOffsets->at(6) = ::Microsoft::Xna::Framework::Vector2(-40.0f, -15.0f));
    (this->_relicOffsets->at(1) = ::Microsoft::Xna::Framework::Vector2(40.0f, -15.0f));
    (this->_relicOffsets->at(5) = ::Microsoft::Xna::Framework::Vector2(-40.0f, 16.0f));
    (this->_relicOffsets->at(2) = ::Microsoft::Xna::Framework::Vector2(40.0f, 16.0f));
    (this->_relicOffsets->at(4) = ::Microsoft::Xna::Framework::Vector2(-16.0f, 48.0f));
    (this->_relicOffsets->at(3) = ::Microsoft::Xna::Framework::Vector2(16.0f, 48.0f));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::CollisionComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BoxCollisionComponent>())->__ctor((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f(this->EntityPosition, -8.0f, -16.0f, 16.0f, 16.0f, 8.0f), ::ProjectZ::InGame::Things::Values_CollisionTypes::Normal)));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::OcarinaListenerComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::OcarinaListenerComponent>())->__ctor_OcarinaPlayedTemplate(([&]() { auto __t1 = this; return ::System::Delegate<void(int32_t)>::Method((intptr_t)1512, __t1, [__t1](int32_t __a0) -> void { __t1->OnSongPlayed(__a0); }); }()))));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent>())->__ctor_UpdateTemplate(([&]() { auto __t2 = this; return ::System::Delegate<void()>::Method((intptr_t)1513, __t2, [__t2]() -> void { __t2->Update(); }); }()))));
    ([&]() { auto __t3 = ::ProjectZ::InGame::GameObjects::Base::Components::CarriableComponent::Index; auto __t4 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::CarriableComponent* { auto __t5 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::CarriableComponent>())->__ctor((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CRectangle>())->__ctor_CPosition_Rectangle_b(this->EntityPosition, ::Microsoft::Xna::Framework::Rectangle(-7, -15, 14, 14), false), static_cast<::System::Delegate<::Microsoft::Xna::Framework::Vector3()>*>(nullptr), static_cast<::System::Delegate<bool(::Microsoft::Xna::Framework::Vector3)>*>(nullptr), static_cast<::System::Delegate<void(::Microsoft::Xna::Framework::Vector2)>*>(nullptr)); (__t5->IsCollision = true); return __t5; }())); this->AddComponent(__t3, __t4); }());
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent>())->__ctor_DrawTemplate_i_CPosition(([&]() { auto __t6 = this; return ::System::Delegate<void(::Microsoft::Xna::Framework::Graphics::SpriteBatch*)>::Method((intptr_t)1514, __t6, [__t6](::Microsoft::Xna::Framework::Graphics::SpriteBatch* __a0) -> void { __t6->Draw(__a0); }); }()), ::ProjectZ::InGame::Things::Values::LayerBottom, this->EntityPosition)));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjDoorEgg::OnSongPlayed(int32_t songIndex) -> void {
    if (((songIndex != 0) || this->_isRunning))
    {
        return;
    }
    (this->_isRunning = true);
    (this->_linkOcarinaAnimation = false);
    (this->_instrumentCounter = 0.0f);
    (this->_playerInstrumentCount = 0);
    (this->_shownInstrument = 0);
    (this->_drawInstruments = true);
    (this->_shakeScreen = false);
    {
        int32_t i = 0;
        for (; (i < 8); (i++))
        {
            (this->_showInstrument->at(i) = false);
        }
    }
    {
        int32_t i = 0;
        for (; (i < 8); (i++))
        {
            ::System::String* itemName = ::System::String::Concat(__S(113), ::System::ToStr(i));
            ::ProjectZ::InGame::Things::GameItemCollected* item = ::ProjectZ::Game1::GameManager->GetItem(itemName);
            if ((static_cast<::System::Object*>(item) != static_cast<::System::Object*>(nullptr)))
            {
                (this->_playerInstrumentCount++);
            }
        }
    }
    (this->_songEnd = ((this->_playerInstrumentCount <= 2) ? 36000 : 41000));
    ::ProjectZ::InGame::Map::MapManager::ObjLink->FreezeAnimationState();
    ::ProjectZ::Game1::AudioManager->StopMusic_b(false);
    (::ProjectZ::Game1::AudioManager->MusicLocked = true);
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjDoorEgg::Update() -> void {
    if ((!this->_isRunning))
    {
        return;
    }
    ::ProjectZ::InGame::Map::MapManager::ObjLink->FreezePlayer();
    (::ProjectZ::Game1::GameManager->InGameOverlay->DisableInventoryToggle = true);
    (this->_instrumentCounter += ::ProjectZ::Game1::DeltaTime);
    if (((this->_instrumentCounter > static_cast<float>((this->_shownInstrument * 500))) && (this->_shownInstrument < 8)))
    {
        ::System::String* itemName = ::System::String::Concat(__S(113), ::System::ToStr(this->_shownInstrument));
        ::ProjectZ::InGame::Things::GameItemCollected* item = ::ProjectZ::Game1::GameManager->GetItem(itemName);
        if ((static_cast<::System::Object*>(item) != static_cast<::System::Object*>(nullptr)))
        {
            ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(1337), true, 1.0f, 0.0f, false, 0.0f);
        }
        (this->_showInstrument->at(this->_shownInstrument) = (static_cast<::System::Object*>(item) != static_cast<::System::Object*>(nullptr)));
        (this->_shownInstrument++);
    }
    if (((!this->_linkOcarinaAnimation) && (this->_instrumentCounter > 4000.0f)))
    {
        (this->_linkOcarinaAnimation = true);
        ::ProjectZ::InGame::Map::MapManager::ObjLink->StartOcarinaDuo();
        ::ProjectZ::Game1::AudioManager->SetMusic((62 + this->_playerInstrumentCount), 2, true);
        (::ProjectZ::Game1::AudioManager->MusicLocked = false);
    }
    if (((!this->_shakeScreen) && (this->_instrumentCounter > static_cast<float>(this->_songEnd))))
    {
        (this->_drawInstruments = false);
        if ((this->_playerInstrumentCount < 8))
        {
            (this->_isRunning = false);
            ::ProjectZ::InGame::Map::MapManager::ObjLink->StopOcarinaDuo();
            ::ProjectZ::Game1::AudioManager->SetMusic(-1, 2, true);
            return;
        }
        (this->_shakeScreen = true);
        if (::ProjectZ::InGame::Things::GameSettings::ScreenShake)
        {
            ::ProjectZ::Game1::GameManager->ShakeScreen(2500, 1.0f, 0.0f, 5.5f, 0.0f, 1, 1);
        }
        ::ProjectZ::InGame::Map::MapManager::ObjLink->FreezeAnimationState();
    }
    if ((this->_instrumentCounter > static_cast<float>((this->_songEnd + 2500))))
    {
        (this->_linkOcarinaAnimation = false);
        ::ProjectZ::InGame::Map::MapManager::ObjLink->StopOcarinaDuo();
        this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Things::ObjSmallStone>())->__ctor(this->Map, (static_cast<int32_t>(this->EntityPosition->get_X()) - 4), (static_cast<int32_t>(this->EntityPosition->get_Y()) - 20), static_cast<int32_t>(this->EntityPosition->Z), ::Microsoft::Xna::Framework::Vector3(-1.05f, 0.25f, 3.0f), true, 650)));
        this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Things::ObjSmallStone>())->__ctor(this->Map, (static_cast<int32_t>(this->EntityPosition->get_X()) - 4), (static_cast<int32_t>(this->EntityPosition->get_Y()) - 16), static_cast<int32_t>(this->EntityPosition->Z), ::Microsoft::Xna::Framework::Vector3(-1.25f, 0.75f, 3.0f), true, 650)));
        this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Things::ObjSmallStone>())->__ctor(this->Map, (static_cast<int32_t>(this->EntityPosition->get_X()) - 4), (static_cast<int32_t>(this->EntityPosition->get_Y()) - 12), static_cast<int32_t>(this->EntityPosition->Z), ::Microsoft::Xna::Framework::Vector3(-0.85f, 1.25f, 3.0f), true, 650)));
        this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Things::ObjSmallStone>())->__ctor(this->Map, (static_cast<int32_t>(this->EntityPosition->get_X()) - 0), (static_cast<int32_t>(this->EntityPosition->get_Y()) - 22), static_cast<int32_t>(this->EntityPosition->Z), ::Microsoft::Xna::Framework::Vector3(-0.3f, 0.05f, 3.0f), true, 650)));
        this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Things::ObjSmallStone>())->__ctor(this->Map, (static_cast<int32_t>(this->EntityPosition->get_X()) - 0), (static_cast<int32_t>(this->EntityPosition->get_Y()) - 12), static_cast<int32_t>(this->EntityPosition->Z), ::Microsoft::Xna::Framework::Vector3(0.35f, 1.45f, 3.0f), true, 650)));
        this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Things::ObjSmallStone>())->__ctor(this->Map, (static_cast<int32_t>(this->EntityPosition->get_X()) + 4), (static_cast<int32_t>(this->EntityPosition->get_Y()) - 20), static_cast<int32_t>(this->EntityPosition->Z), ::Microsoft::Xna::Framework::Vector3(1.0f, 0.25f, 3.0f), true, 650)));
        this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Things::ObjSmallStone>())->__ctor(this->Map, (static_cast<int32_t>(this->EntityPosition->get_X()) + 4), (static_cast<int32_t>(this->EntityPosition->get_Y()) - 16), static_cast<int32_t>(this->EntityPosition->Z), ::Microsoft::Xna::Framework::Vector3(1.25f, 0.75f, 3.0f), true, 650)));
        this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Things::ObjSmallStone>())->__ctor(this->Map, (static_cast<int32_t>(this->EntityPosition->get_X()) + 4), (static_cast<int32_t>(this->EntityPosition->get_Y()) - 12), static_cast<int32_t>(this->EntityPosition->Z), ::Microsoft::Xna::Framework::Vector3(0.9f, 1.25f, 3.0f), true, 650)));
        if ((!::System::String::IsNullOrEmpty(this->_saveKey)))
        {
            ::ProjectZ::Game1::GameManager->SaveManager->SetString(this->_saveKey, __S(73));
        }
        ::ProjectZ::Game1::GameManager->SaveManager->SetString(__S(1507), __S(1508));
        ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(1355), true, 1.0f, 0.0f, false, 0.0f);
        ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(333), true, 1.0f, 0.0f, false, 0.0f);
        this->Map->Objects->DeleteObjects->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
    }
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjDoorEgg::Draw(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch) -> void {
    ::ProjectZ::InGame::Graphics::DrawHelper::DrawNormalized_SpriteBatch_DictAtlasEntry_Vector2_Color(spriteBatch, this->_doorSprite, this->EntityPosition->get_Position(), ::Microsoft::Xna::Framework::Color::get_White());
    if (this->_drawInstruments)
    {
        {
            int32_t i = 0;
            for (; (i < 8); (i++))
            {
                if ((!this->_showInstrument->at(i)))
                {
                    continue;
                }
                int32_t length = 2000;
                float counterMod = ::System::fmod_(this->_instrumentCounter, static_cast<float>(length));
                if (((((this->_instrumentCounter < static_cast<float>((i * 500))) || ((static_cast<float>((i * 250)) < counterMod) && (counterMod < static_cast<float>(((i * 250) + 200))))) || ((::System::fmod_(((static_cast<float>(length) / 2.95f) + static_cast<float>((i * 250))), static_cast<float>(length)) < counterMod) && (counterMod < ::System::fmod_((((static_cast<float>(length) / 2.95f) + static_cast<float>((i * 250))) + 200.0f), static_cast<float>(length))))) || ((::System::fmod_((((static_cast<float>(length) / 2.95f) * 2.0f) + static_cast<float>((i * 250))), static_cast<float>(length)) < counterMod) && (counterMod < ::System::fmod_(((((static_cast<float>(length) / 2.95f) * 2.0f) + static_cast<float>((i * 250))) + 200.0f), static_cast<float>(length))))))
                {
                    continue;
                }
                ::System::String* itemName = ::System::String::Concat(__S(113), ::System::ToStr(i));
                ::ProjectZ::InGame::Things::GameItem* itemInstrument = ::ProjectZ::Game1::GameManager->ItemManager->get_Item(itemName);
                ::Microsoft::Xna::Framework::Vector2 position = (::Microsoft::Xna::Framework::Vector2((this->EntityPosition->get_X() - 8.0f), (this->EntityPosition->get_Y() - 8.0f)) + this->_relicOffsets->at(i));
                ::ProjectZ::InGame::Graphics::ItemDrawHelper::DrawItem(spriteBatch, itemInstrument, position, ::Microsoft::Xna::Framework::Color::get_White(), 1, true);
            }
        }
    }
}

// ---- ObjMusic.cs
auto ::ProjectZ::InGame::GameObjects::Things::ObjMusic::__ctor_0() -> ::ProjectZ::InGame::GameObjects::Things::ObjMusic* {
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_s(__S(1594));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjMusic::__ctor_Map_i_i_s(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY, ::System::String* title) -> ::ProjectZ::InGame::GameObjects::Things::ObjMusic* {
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->_title = title);
    int32_t songNr{};
    if (::System::Prim<int32_t>::TryParse(this->_title, songNr))
    {
        (this->Map->MapMusic->at(0) = this->GetProperMusicTrack(songNr));
    }
    if (((::System::String::op_Equality(this->_title, __S(1595)) && ::System::String::op_Equality(map->MapName, __S(1596))) && (!::ProjectZ::InGame::SaveLoad::AchievementManager::IsEarned(33))))
    {
        this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent>())->__ctor_UpdateTemplate(([&]() { auto __t1 = this; return ::System::Delegate<void()>::Method((intptr_t)1601, __t1, [__t1]() -> void { __t1->Update(); }); }()))));
    }
    else
    {
        (this->IsDead = true);
    }
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjMusic::GetProperMusicTrack(int32_t songNr) -> int32_t {
    if (::System::String::op_Equality(::ProjectZ::Game1::GameManager->SaveManager->GetString_s_s(__S(1597), __S(7)), __S(73)))
    {
        return 28;
    }
    if ((songNr == 61))
    {
        if (::System::String::op_Equality(::ProjectZ::Game1::GameManager->SaveManager->GetString_s_s(__S(1598), __S(7)), __S(73)))
        {
            return songNr;
        }
        else
        {
            return 37;
        }
    }
    int32_t dungeonClear = 23;
    int32_t dungeonIndex{};
    if (::ProjectZ::InGame::GameObjects::Things::ObjMusic::SongToDungeon->TryGetValue(songNr, dungeonIndex))
    {
        ::System::String* heartKey = ::System::String::Concat({__S(1560), ::System::ToStr(dungeonIndex), __S(1599)});
        ::System::String* instrumentKey = ::System::String::Concat({__S(113), ::System::ToStr((dungeonIndex - 1))});
        if ((::System::String::op_Equality(::ProjectZ::Game1::GameManager->SaveManager->GetString_s(heartKey), __S(73)) && (([&]() -> int32_t { auto __t1 = ([&]() -> ::System::Nullable<int32_t> { auto __t2 = ::ProjectZ::Game1::GameManager->GetItem(instrumentKey); return __t2 != nullptr ? (::System::Nullable<int32_t>)::System::Nullable<int32_t>(__t2->Count) : ::System::Nullable<int32_t>{}; }()); return __t1.HasValue ? (int32_t)__t1.Value : 0; }()) < 1)))
        {
            return dungeonClear;
        }
    }
    ::ProjectZ::Game1::AudioManager->SetMusic(-1, 2, true);
    return songNr;
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjMusic::Update() -> void {
    if (((::ProjectZ::Game1::AudioManager->GetCurrentMusic() != 63) || ::ProjectZ::InGame::SaveLoad::AchievementManager::IsEarned(33)))
    {
        (this->IsDead = true);
        this->RemoveComponent(::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent::Index);
        return;
    }
    (this->_counter += ::ProjectZ::Game1::DeltaTime);
    if ((this->_counter >= 155000.0f))
    {
        ::ProjectZ::InGame::SaveLoad::AchievementManager::Earn(33, true);
    }
}

// ---- ObjPhotoFlash.cs
auto ::ProjectZ::InGame::GameObjects::Things::ObjPhotoFlash::__ctor(::ProjectZ::InGame::Map::Map* map) -> ::ProjectZ::InGame::GameObjects::Things::ObjPhotoFlash* {
    this->_flashTime = 125.0f;
    this->_percentage = 1.0f;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->_rectangle = ::Microsoft::Xna::Framework::Rectangle(0, 0, (this->Map->get_MapWidth() * ::ProjectZ::InGame::Things::Values::TileSize), (this->Map->get_MapHeight() * ::ProjectZ::InGame::Things::Values::TileSize)));
    if (((map->get_MapWidth() >= 4) || (map->get_MapHeight() >= 4)))
    {
        (this->_fullScreen = true);
    }
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent>())->__ctor_UpdateTemplate(([&]() { auto __t1 = this; return ::System::Delegate<void()>::Method((intptr_t)1616, __t1, [__t1]() -> void { __t1->Update(); }); }()))));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent>())->__ctor_DrawTemplate_i_CPosition(([&]() { auto __t2 = this; return ::System::Delegate<void(::Microsoft::Xna::Framework::Graphics::SpriteBatch*)>::Method((intptr_t)1617, __t2, [__t2](::Microsoft::Xna::Framework::Graphics::SpriteBatch* __a0) -> void { __t2->Draw(__a0); }); }()), ::ProjectZ::InGame::Things::Values::LayerTop, (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(0.0f, 0.0f, 0.0f))));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::LightDrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::LightDrawComponent>())->__ctor_DrawTemplate(([&]() { auto __t3 = this; return ::System::Delegate<void(::Microsoft::Xna::Framework::Graphics::SpriteBatch*)>::Method((intptr_t)1618, __t3, [__t3](::Microsoft::Xna::Framework::Graphics::SpriteBatch* __a0) -> void { __t3->DrawLight(__a0); }); }()))));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjPhotoFlash::Init() -> void {
    ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(233), true, 1.0f, 0.0f, false, 0.0f);
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjPhotoFlash::Update() -> void {
    (this->_flashTime -= ::ProjectZ::Game1::DeltaTime);
    if ((this->_flashTime > 0.0f))
    {
        return;
    }
    (this->_percentage -= (::ProjectZ::Game1::TimeMultiplier * 0.075f));
    if ((this->_percentage < 0.0f))
    {
        this->Map->Objects->DeleteObjects->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
    }
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjPhotoFlash::Draw(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch) -> void {
    if (this->_fullScreen)
    {
        spriteBatch->Draw(::ProjectZ::InGame::Graphics::Resources::SprWhite, ::ProjectZ::InGame::Map::MapManager::Camera->GetGameView(), (::Microsoft::Xna::Framework::Color::get_White() * this->_percentage));
    }
    else
    {
        spriteBatch->Draw(::ProjectZ::InGame::Graphics::Resources::SprWhite, this->_rectangle, (::Microsoft::Xna::Framework::Color::get_White() * this->_percentage));
    }
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjPhotoFlash::DrawLight(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch) -> void {
    if (::ProjectZ::InGame::Things::GameSettings::ObjectLights)
    {
        if (this->_fullScreen)
        {
            spriteBatch->Draw(::ProjectZ::InGame::Graphics::Resources::SprWhite, ::ProjectZ::InGame::Map::MapManager::Camera->GetGameView(), (::Microsoft::Xna::Framework::Color::get_White() * this->_percentage));
        }
        else
        {
            spriteBatch->Draw(::ProjectZ::InGame::Graphics::Resources::SprWhite, this->_rectangle, (::Microsoft::Xna::Framework::Color::get_White() * this->_percentage));
        }
    }
}

// ---- ObjShadowDisabler.cs
auto ::ProjectZ::InGame::GameObjects::Things::ObjShadowDisabler::__ctor_0() -> ::ProjectZ::InGame::GameObjects::Things::ObjShadowDisabler* {
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_s(__S(1629));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjShadowDisabler::__ctor_Map_i_i(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY) -> ::ProjectZ::InGame::GameObjects::Things::ObjShadowDisabler* {
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->EditorColor = ::Microsoft::Xna::Framework::Color::get_Red());
    (this->Map->UseShadows = false);
    (this->IsDead = true);
    return this;
}

// ---- ObjSignpost.cs
auto ::ProjectZ::InGame::GameObjects::Things::ObjSignpost::__ctor_0() -> ::ProjectZ::InGame::GameObjects::Things::ObjSignpost* {
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_s(__S(1607));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjSignpost::__ctor_Map_i_i_s_s_Rectangle_i(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY, ::System::String* signText, ::System::String* spriteId, ::Microsoft::Xna::Framework::Rectangle interactionRectangle, int32_t direction) -> ::ProjectZ::InGame::GameObjects::Things::ObjSignpost* {
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->_signText = signText);
    (this->_direction = direction);
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>((posX + 8)), static_cast<float>((posY + 16)), 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(-8, -16, 16, 16));
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* interactBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_f_f_f_f_f_f(static_cast<float>((posX + (interactionRectangle).X)), static_cast<float>((posY + (interactionRectangle).Y)), 0.0f, static_cast<float>((interactionRectangle).Width), static_cast<float>((interactionRectangle).Height), 16.0f);
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::InteractComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::InteractComponent>())->__ctor(interactBox, ([&]() { auto __t1 = this; return ::System::Delegate<bool()>::Method((intptr_t)1650, __t1, [__t1]() -> bool { return __t1->OnInteract(); }); }()))));
    if (::System::String::IsNullOrEmpty(spriteId))
    {
        return this;
    }
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::CollisionComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BoxCollisionComponent>())->__ctor(interactBox, static_cast<::ProjectZ::InGame::Things::Values_CollisionTypes>(1025))));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DrawSpriteComponent>())->__ctor_s_CPosition_i(spriteId, this->EntityPosition, ::ProjectZ::InGame::Things::Values::LayerPlayer)));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawShadowComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DrawShadowSpriteComponent>())->__ctor_CSprite_s_CPosition_Nullablef_Nullablef(static_cast<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite*>(nullptr), spriteId, this->EntityPosition, ::System::Nullable<float>(), ::System::Nullable<float>())));
    ([&]() { auto __t2 = ::ProjectZ::InGame::GameObjects::Base::Components::CarriableComponent::Index; auto __t3 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::CarriableComponent* { auto __t4 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::CarriableComponent>())->__ctor((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CRectangle>())->__ctor_CPosition_Rectangle_b(this->EntityPosition, ::Microsoft::Xna::Framework::Rectangle(-7, -14, 14, 14), false), static_cast<::System::Delegate<::Microsoft::Xna::Framework::Vector3()>*>(nullptr), static_cast<::System::Delegate<bool(::Microsoft::Xna::Framework::Vector3)>*>(nullptr), static_cast<::System::Delegate<void(::Microsoft::Xna::Framework::Vector2)>*>(nullptr)); (__t4->IsCollision = true); return __t4; }())); this->AddComponent(__t2, __t3); }());
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjSignpost::TryEarnOwlStatueAchievement() -> void {
    ::System::String* index_ = this->_signText->Substring((this->_signText->get_Length() - 1));
    ::ProjectZ::Game1::GameManager->SaveManager->SetString(::System::String::Concat(__S(449), index_), __S(73));
    {
        int32_t i = 1;
        for (; (i <= 9); (i++))
        {
            bool interacted = ::System::String::op_Equality(::ProjectZ::Game1::GameManager->SaveManager->GetString_s_s(::System::String::Concat(__S(449), ::System::Prim<int32_t>::ToString(i)), __S(7)), __S(73));
            if ((!interacted))
            {
                return;
            }
        }
    }
    if ((!::ProjectZ::InGame::SaveLoad::AchievementManager::IsEarned(87)))
    {
        {
            int32_t i = 1;
            for (; (i <= 9); (i++))
            {
                ::ProjectZ::Game1::GameManager->SaveManager->RemoveString(::System::String::Concat(__S(449), ::System::Prim<int32_t>::ToString(i)));
            }
        }
        ::ProjectZ::InGame::SaveLoad::AchievementManager::Earn(87, true);
    }
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjSignpost::OnInteract() -> bool {
    if (((this->_direction >= 0) && (::ProjectZ::InGame::Map::MapManager::ObjLink->Direction != this->_direction)))
    {
        return false;
    }
    if (this->_signText->Contains(__S(1632)))
    {
        this->TryEarnOwlStatueAchievement();
    }
    ::ProjectZ::Game1::GameManager->StartDialogPath(this->_signText);
    return true;
}

// ---- ObjWaterfall.cs
auto ::ProjectZ::InGame::GameObjects::Things::ObjWaterfall::__ctor_0() -> ::ProjectZ::InGame::GameObjects::Things::ObjWaterfall* {
    this->_spawnObjects = ::System::Array2<::System::String*>::Of({{static_cast<::System::String*>(nullptr), static_cast<::System::String*>(nullptr), static_cast<::System::String*>(nullptr), static_cast<::System::String*>(nullptr), static_cast<::System::String*>(nullptr), static_cast<::System::String*>(nullptr), static_cast<::System::String*>(nullptr), __S(1667), static_cast<::System::String*>(nullptr)}, {static_cast<::System::String*>(nullptr), __S(1668), static_cast<::System::String*>(nullptr), static_cast<::System::String*>(nullptr), static_cast<::System::String*>(nullptr), static_cast<::System::String*>(nullptr), static_cast<::System::String*>(nullptr), __S(1667), __S(1667)}, {static_cast<::System::String*>(nullptr), __S(1668), static_cast<::System::String*>(nullptr), static_cast<::System::String*>(nullptr), static_cast<::System::String*>(nullptr), __S(1668), static_cast<::System::String*>(nullptr), __S(1667), __S(1667)}, {__S(1669), __S(1669), __S(1669), __S(1669), __S(1669), __S(1669), __S(1669), __S(1667), __S(1667)}, {static_cast<::System::String*>(nullptr), static_cast<::System::String*>(nullptr), __S(1668), __S(1668), __S(1668), static_cast<::System::String*>(nullptr), static_cast<::System::String*>(nullptr), __S(1669), __S(1667)}, {static_cast<::System::String*>(nullptr), static_cast<::System::String*>(nullptr), __S(1668), __S(1668), __S(1668), static_cast<::System::String*>(nullptr), static_cast<::System::String*>(nullptr), static_cast<::System::String*>(nullptr), static_cast<::System::String*>(nullptr)}, {static_cast<::System::String*>(nullptr), static_cast<::System::String*>(nullptr), __S(1668), __S(1668), __S(1668), static_cast<::System::String*>(nullptr), static_cast<::System::String*>(nullptr), static_cast<::System::String*>(nullptr), static_cast<::System::String*>(nullptr)}, {static_cast<::System::String*>(nullptr), static_cast<::System::String*>(nullptr), __S(1668), __S(1668), __S(1668), static_cast<::System::String*>(nullptr), static_cast<::System::String*>(nullptr), static_cast<::System::String*>(nullptr), static_cast<::System::String*>(nullptr)}, {static_cast<::System::String*>(nullptr), __S(1669), __S(1669), __S(1669), __S(1669), __S(1669), static_cast<::System::String*>(nullptr), static_cast<::System::String*>(nullptr), static_cast<::System::String*>(nullptr)}, {static_cast<::System::String*>(nullptr), __S(1669), __S(1669), __S(1669), __S(1669), __S(1669), static_cast<::System::String*>(nullptr), static_cast<::System::String*>(nullptr), static_cast<::System::String*>(nullptr)}, {static_cast<::System::String*>(nullptr), static_cast<::System::String*>(nullptr), __S(1669), __S(1669), __S(1669), __S(1669), static_cast<::System::String*>(nullptr), static_cast<::System::String*>(nullptr), static_cast<::System::String*>(nullptr)}});
    this->_stoneMap = ::System::Array2<::System::String*>::Of({{static_cast<::System::String*>(nullptr), static_cast<::System::String*>(nullptr), static_cast<::System::String*>(nullptr), static_cast<::System::String*>(nullptr), static_cast<::System::String*>(nullptr), static_cast<::System::String*>(nullptr), static_cast<::System::String*>(nullptr), static_cast<::System::String*>(nullptr), static_cast<::System::String*>(nullptr)}, {static_cast<::System::String*>(nullptr), static_cast<::System::String*>(nullptr), static_cast<::System::String*>(nullptr), static_cast<::System::String*>(nullptr), static_cast<::System::String*>(nullptr), static_cast<::System::String*>(nullptr), static_cast<::System::String*>(nullptr), static_cast<::System::String*>(nullptr), static_cast<::System::String*>(nullptr)}, {static_cast<::System::String*>(nullptr), static_cast<::System::String*>(nullptr), static_cast<::System::String*>(nullptr), static_cast<::System::String*>(nullptr), static_cast<::System::String*>(nullptr), static_cast<::System::String*>(nullptr), static_cast<::System::String*>(nullptr), static_cast<::System::String*>(nullptr), static_cast<::System::String*>(nullptr)}, {static_cast<::System::String*>(nullptr), __S(1670), static_cast<::System::String*>(nullptr), static_cast<::System::String*>(nullptr), __S(1670), __S(1670), static_cast<::System::String*>(nullptr), static_cast<::System::String*>(nullptr), static_cast<::System::String*>(nullptr)}, {static_cast<::System::String*>(nullptr), static_cast<::System::String*>(nullptr), static_cast<::System::String*>(nullptr), static_cast<::System::String*>(nullptr), static_cast<::System::String*>(nullptr), static_cast<::System::String*>(nullptr), static_cast<::System::String*>(nullptr), __S(1670), static_cast<::System::String*>(nullptr)}, {static_cast<::System::String*>(nullptr), static_cast<::System::String*>(nullptr), static_cast<::System::String*>(nullptr), static_cast<::System::String*>(nullptr), static_cast<::System::String*>(nullptr), static_cast<::System::String*>(nullptr), static_cast<::System::String*>(nullptr), static_cast<::System::String*>(nullptr), static_cast<::System::String*>(nullptr)}, {static_cast<::System::String*>(nullptr), static_cast<::System::String*>(nullptr), static_cast<::System::String*>(nullptr), static_cast<::System::String*>(nullptr), static_cast<::System::String*>(nullptr), static_cast<::System::String*>(nullptr), static_cast<::System::String*>(nullptr), static_cast<::System::String*>(nullptr), static_cast<::System::String*>(nullptr)}, {static_cast<::System::String*>(nullptr), static_cast<::System::String*>(nullptr), static_cast<::System::String*>(nullptr), static_cast<::System::String*>(nullptr), static_cast<::System::String*>(nullptr), static_cast<::System::String*>(nullptr), static_cast<::System::String*>(nullptr), static_cast<::System::String*>(nullptr), static_cast<::System::String*>(nullptr)}, {static_cast<::System::String*>(nullptr), static_cast<::System::String*>(nullptr), __S(1670), static_cast<::System::String*>(nullptr), __S(1670), static_cast<::System::String*>(nullptr), static_cast<::System::String*>(nullptr), static_cast<::System::String*>(nullptr), static_cast<::System::String*>(nullptr)}, {static_cast<::System::String*>(nullptr), static_cast<::System::String*>(nullptr), static_cast<::System::String*>(nullptr), static_cast<::System::String*>(nullptr), static_cast<::System::String*>(nullptr), __S(1670), static_cast<::System::String*>(nullptr), static_cast<::System::String*>(nullptr), static_cast<::System::String*>(nullptr)}, {static_cast<::System::String*>(nullptr), static_cast<::System::String*>(nullptr), static_cast<::System::String*>(nullptr), static_cast<::System::String*>(nullptr), static_cast<::System::String*>(nullptr), static_cast<::System::String*>(nullptr), static_cast<::System::String*>(nullptr), static_cast<::System::String*>(nullptr), static_cast<::System::String*>(nullptr)}});
    this->_waterObjects = ::System::gc_new<::System::Collections::Generic::List<::ProjectZ::InGame::GameObjects::Base::GameObject*>>();
    this->_despawnTime = ::System::Array2<int32_t>::Of({{0, 0, 0, 0, 0, 0, 0, 5, 0}, {0, 1, 0, 0, 0, 0, 0, 5, 5}, {0, 2, 0, 0, 0, 1, 0, 4, 5}, {3, 3, 3, 3, 3, 3, 3, 4, 4}, {0, 0, 5, 5, 5, 0, 0, 4, 4}, {0, 0, 6, 6, 6, 0, 0, 0, 0}, {0, 0, 7, 7, 7, 0, 0, 0, 0}, {0, 0, 8, 8, 8, 0, 0, 0, 0}, {0, 9, 9, 9, 9, 9, 0, 0, 0}, {0, 11, 11, 10, 10, 10, 0, 0, 0}, {0, 0, 11, 11, 11, 11, 0, 0, 0}});
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_s(__S(1671));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjWaterfall::__ctor_Map_i_i_s(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY, ::System::String* strKey) -> ::ProjectZ::InGame::GameObjects::Things::ObjWaterfall* {
    this->_spawnObjects = ::System::Array2<::System::String*>::Of({{static_cast<::System::String*>(nullptr), static_cast<::System::String*>(nullptr), static_cast<::System::String*>(nullptr), static_cast<::System::String*>(nullptr), static_cast<::System::String*>(nullptr), static_cast<::System::String*>(nullptr), static_cast<::System::String*>(nullptr), __S(1667), static_cast<::System::String*>(nullptr)}, {static_cast<::System::String*>(nullptr), __S(1668), static_cast<::System::String*>(nullptr), static_cast<::System::String*>(nullptr), static_cast<::System::String*>(nullptr), static_cast<::System::String*>(nullptr), static_cast<::System::String*>(nullptr), __S(1667), __S(1667)}, {static_cast<::System::String*>(nullptr), __S(1668), static_cast<::System::String*>(nullptr), static_cast<::System::String*>(nullptr), static_cast<::System::String*>(nullptr), __S(1668), static_cast<::System::String*>(nullptr), __S(1667), __S(1667)}, {__S(1669), __S(1669), __S(1669), __S(1669), __S(1669), __S(1669), __S(1669), __S(1667), __S(1667)}, {static_cast<::System::String*>(nullptr), static_cast<::System::String*>(nullptr), __S(1668), __S(1668), __S(1668), static_cast<::System::String*>(nullptr), static_cast<::System::String*>(nullptr), __S(1669), __S(1667)}, {static_cast<::System::String*>(nullptr), static_cast<::System::String*>(nullptr), __S(1668), __S(1668), __S(1668), static_cast<::System::String*>(nullptr), static_cast<::System::String*>(nullptr), static_cast<::System::String*>(nullptr), static_cast<::System::String*>(nullptr)}, {static_cast<::System::String*>(nullptr), static_cast<::System::String*>(nullptr), __S(1668), __S(1668), __S(1668), static_cast<::System::String*>(nullptr), static_cast<::System::String*>(nullptr), static_cast<::System::String*>(nullptr), static_cast<::System::String*>(nullptr)}, {static_cast<::System::String*>(nullptr), static_cast<::System::String*>(nullptr), __S(1668), __S(1668), __S(1668), static_cast<::System::String*>(nullptr), static_cast<::System::String*>(nullptr), static_cast<::System::String*>(nullptr), static_cast<::System::String*>(nullptr)}, {static_cast<::System::String*>(nullptr), __S(1669), __S(1669), __S(1669), __S(1669), __S(1669), static_cast<::System::String*>(nullptr), static_cast<::System::String*>(nullptr), static_cast<::System::String*>(nullptr)}, {static_cast<::System::String*>(nullptr), __S(1669), __S(1669), __S(1669), __S(1669), __S(1669), static_cast<::System::String*>(nullptr), static_cast<::System::String*>(nullptr), static_cast<::System::String*>(nullptr)}, {static_cast<::System::String*>(nullptr), static_cast<::System::String*>(nullptr), __S(1669), __S(1669), __S(1669), __S(1669), static_cast<::System::String*>(nullptr), static_cast<::System::String*>(nullptr), static_cast<::System::String*>(nullptr)}});
    this->_stoneMap = ::System::Array2<::System::String*>::Of({{static_cast<::System::String*>(nullptr), static_cast<::System::String*>(nullptr), static_cast<::System::String*>(nullptr), static_cast<::System::String*>(nullptr), static_cast<::System::String*>(nullptr), static_cast<::System::String*>(nullptr), static_cast<::System::String*>(nullptr), static_cast<::System::String*>(nullptr), static_cast<::System::String*>(nullptr)}, {static_cast<::System::String*>(nullptr), static_cast<::System::String*>(nullptr), static_cast<::System::String*>(nullptr), static_cast<::System::String*>(nullptr), static_cast<::System::String*>(nullptr), static_cast<::System::String*>(nullptr), static_cast<::System::String*>(nullptr), static_cast<::System::String*>(nullptr), static_cast<::System::String*>(nullptr)}, {static_cast<::System::String*>(nullptr), static_cast<::System::String*>(nullptr), static_cast<::System::String*>(nullptr), static_cast<::System::String*>(nullptr), static_cast<::System::String*>(nullptr), static_cast<::System::String*>(nullptr), static_cast<::System::String*>(nullptr), static_cast<::System::String*>(nullptr), static_cast<::System::String*>(nullptr)}, {static_cast<::System::String*>(nullptr), __S(1670), static_cast<::System::String*>(nullptr), static_cast<::System::String*>(nullptr), __S(1670), __S(1670), static_cast<::System::String*>(nullptr), static_cast<::System::String*>(nullptr), static_cast<::System::String*>(nullptr)}, {static_cast<::System::String*>(nullptr), static_cast<::System::String*>(nullptr), static_cast<::System::String*>(nullptr), static_cast<::System::String*>(nullptr), static_cast<::System::String*>(nullptr), static_cast<::System::String*>(nullptr), static_cast<::System::String*>(nullptr), __S(1670), static_cast<::System::String*>(nullptr)}, {static_cast<::System::String*>(nullptr), static_cast<::System::String*>(nullptr), static_cast<::System::String*>(nullptr), static_cast<::System::String*>(nullptr), static_cast<::System::String*>(nullptr), static_cast<::System::String*>(nullptr), static_cast<::System::String*>(nullptr), static_cast<::System::String*>(nullptr), static_cast<::System::String*>(nullptr)}, {static_cast<::System::String*>(nullptr), static_cast<::System::String*>(nullptr), static_cast<::System::String*>(nullptr), static_cast<::System::String*>(nullptr), static_cast<::System::String*>(nullptr), static_cast<::System::String*>(nullptr), static_cast<::System::String*>(nullptr), static_cast<::System::String*>(nullptr), static_cast<::System::String*>(nullptr)}, {static_cast<::System::String*>(nullptr), static_cast<::System::String*>(nullptr), static_cast<::System::String*>(nullptr), static_cast<::System::String*>(nullptr), static_cast<::System::String*>(nullptr), static_cast<::System::String*>(nullptr), static_cast<::System::String*>(nullptr), static_cast<::System::String*>(nullptr), static_cast<::System::String*>(nullptr)}, {static_cast<::System::String*>(nullptr), static_cast<::System::String*>(nullptr), __S(1670), static_cast<::System::String*>(nullptr), __S(1670), static_cast<::System::String*>(nullptr), static_cast<::System::String*>(nullptr), static_cast<::System::String*>(nullptr), static_cast<::System::String*>(nullptr)}, {static_cast<::System::String*>(nullptr), static_cast<::System::String*>(nullptr), static_cast<::System::String*>(nullptr), static_cast<::System::String*>(nullptr), static_cast<::System::String*>(nullptr), __S(1670), static_cast<::System::String*>(nullptr), static_cast<::System::String*>(nullptr), static_cast<::System::String*>(nullptr)}, {static_cast<::System::String*>(nullptr), static_cast<::System::String*>(nullptr), static_cast<::System::String*>(nullptr), static_cast<::System::String*>(nullptr), static_cast<::System::String*>(nullptr), static_cast<::System::String*>(nullptr), static_cast<::System::String*>(nullptr), static_cast<::System::String*>(nullptr), static_cast<::System::String*>(nullptr)}});
    this->_waterObjects = ::System::gc_new<::System::Collections::Generic::List<::ProjectZ::InGame::GameObjects::Base::GameObject*>>();
    this->_despawnTime = ::System::Array2<int32_t>::Of({{0, 0, 0, 0, 0, 0, 0, 5, 0}, {0, 1, 0, 0, 0, 0, 0, 5, 5}, {0, 2, 0, 0, 0, 1, 0, 4, 5}, {3, 3, 3, 3, 3, 3, 3, 4, 4}, {0, 0, 5, 5, 5, 0, 0, 4, 4}, {0, 0, 6, 6, 6, 0, 0, 0, 0}, {0, 0, 7, 7, 7, 0, 0, 0, 0}, {0, 0, 8, 8, 8, 0, 0, 0, 0}, {0, 9, 9, 9, 9, 9, 0, 0, 0}, {0, 11, 11, 10, 10, 10, 0, 0, 0}, {0, 0, 11, 11, 11, 11, 0, 0, 0}});
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->_strKey = strKey);
    (this->_position = ::Microsoft::Xna::Framework::Point(posX, posY));
    if (((!::System::String::IsNullOrEmpty(this->_strKey)) && ::System::String::op_Equality(::ProjectZ::Game1::GameManager->SaveManager->GetString_s(this->_strKey), __S(73))))
    {
        this->SpawnStones();
        (this->IsDead = true);
        return this;
    }
    this->SpawnObjects(::Microsoft::Xna::Framework::Vector2(static_cast<float>(posX), static_cast<float>(posY)));
    if ((!::System::String::IsNullOrEmpty(this->_strKey)))
    {
        this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::KeyChangeListenerComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::KeyChangeListenerComponent>())->__ctor_KeyChangeTemplate(([&]() { auto __t1 = this; return ::System::Delegate<void()>::Method((intptr_t)1682, __t1, [__t1]() -> void { __t1->KeyChanged(); }); }()))));
    }
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent>())->__ctor_UpdateTemplate(([&]() { auto __t2 = this; return ::System::Delegate<void()>::Method((intptr_t)1683, __t2, [__t2]() -> void { __t2->Update(); }); }()))));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjWaterfall::Update() -> void {
    (this->_wasUpdated = true);
    if ((!this->_isDespawning))
    {
        return;
    }
    ::ProjectZ::InGame::Map::MapManager::ObjLink->FreezePlayer();
    (::ProjectZ::Game1::GameManager->InGameOverlay->DisableInventoryToggle = true);
    (this->_despawnCounter += ::ProjectZ::Game1::DeltaTime);
    float timeStep = (this->_despawnCounter / 585.0f);
    this->DespawnObjects(timeStep);
    if ((timeStep > 12.0f))
    {
        ::ProjectZ::Game1::AudioManager->SetMusic(-1, 2, true);
        this->Map->Objects->DeleteObjects->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
    }
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjWaterfall::SpawnStones() -> void {
    {
        int32_t y = 0;
        for (; (y < this->_stoneMap->GetLength(0)); (y++))
        {
            {
                int32_t x = 0;
                for (; (x < this->_stoneMap->GetLength(1)); (x++))
                {
                    if (!::System::String::op_Equality(this->_stoneMap->at(y, x), static_cast<::System::String*>(nullptr)))
                    {
                        ::ProjectZ::InGame::GameObjects::Things::ObjStoneSpawner* objStones = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Things::ObjStoneSpawner>())->__ctor_Map_i_i(this->Map, ((this->_position).X + (x * 16)), ((this->_position).Y + (y * 16)));
                        this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(objStones));
                    }
                }
            }
        }
    }
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjWaterfall::SpawnObjects(::Microsoft::Xna::Framework::Vector2 spawnPosition) -> void {
    (this->_gameObjects = ::System::Array2<::ProjectZ::InGame::GameObjects::Base::GameObject*>::New(this->_spawnObjects->GetLength(1), this->_spawnObjects->GetLength(0)));
    {
        int32_t y = 0;
        for (; (y < this->_spawnObjects->GetLength(0)); (y++))
        {
            {
                int32_t x = 0;
                for (; (x < this->_spawnObjects->GetLength(1)); (x++))
                {
                    ::System::String* objName = this->_spawnObjects->at(y, x);
                    if (::System::String::op_Equality(objName, static_cast<::System::String*>(nullptr)))
                    {
                        continue;
                    }
                    ::System::Array<::System::Object*>* _objParameter = ::ProjectZ::InGame::SaveLoad::MapData::GetParameter(objName, static_cast<::System::Array<::System::String*>*>(nullptr));
                    if ((static_cast<::System::Object*>(_objParameter) != static_cast<::System::Object*>(nullptr)))
                    {
                        (_objParameter->at(1) = ::System::box<int32_t>((static_cast<int32_t>((spawnPosition).X) + (x * 16))));
                        (_objParameter->at(2) = ::System::box<int32_t>((static_cast<int32_t>((spawnPosition).Y) + (y * 16))));
                    }
                    ::ProjectZ::InGame::GameObjects::Base::GameObject* newObject = ::ProjectZ::InGame::Map::ObjectManager::GetGameObject(this->Map, objName, _objParameter);
                    this->Map->Objects->SpawnObject_GameObject(newObject);
                    (this->_gameObjects->at(x, y) = newObject);
                    if (::System::String::op_Equality(objName, __S(1669)))
                    {
                        ::ProjectZ::InGame::GameObjects::Things::ObjWaterDeep* objWater = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Things::ObjWaterDeep>())->__ctor_Map_i_i(this->Map, ((this->_position).X + (x * 16)), ((this->_position).Y + (y * 16)));
                        this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(objWater));
                        this->_waterObjects->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(objWater));
                    }
                    else
                    {
                        if (::System::String::op_Equality(objName, __S(1667)))
                        {
                            ::ProjectZ::InGame::GameObjects::Things::ObjWater* objWater = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Things::ObjWater>())->__ctor_Map_i_i_i(this->Map, ((this->_position).X + (x * 16)), ((this->_position).Y + (y * 16)), -2);
                            this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(objWater));
                            this->_waterObjects->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(objWater));
                        }
                    }
                }
            }
        }
    }
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjWaterfall::DespawnObjects(float timeStep) -> void {
    {
        int32_t y = 0;
        for (; (y < this->_gameObjects->GetLength(1)); (y++))
        {
            {
                int32_t x = 0;
                for (; (x < this->_gameObjects->GetLength(0)); (x++))
                {
                    if ((static_cast<::System::Object*>(this->_gameObjects->at(x, y)) == static_cast<::System::Object*>(nullptr)))
                    {
                        continue;
                    }
                    if (((static_cast<float>(this->_despawnTime->at(y, x)) - 0.5f) < timeStep))
                    {
                        ::ProjectZ::InGame::GameObjects::Things::ObjAnimatedTile* animatedTile = dynamic_cast<::ProjectZ::InGame::GameObjects::Things::ObjAnimatedTile*>(this->_gameObjects->at(x, y));
                        if (((static_cast<::System::Object*>(animatedTile) != static_cast<::System::Object*>(nullptr)) && ((static_cast<float>((animatedTile->Sprite->SourceRectangle).Height) * animatedTile->Sprite->Scale) == 16.0f)))
                        {
                            ((animatedTile->Sprite->SourceRectangle).Y += 8);
                            ((animatedTile->Sprite->SourceRectangle).Height = 8);
                            animatedTile->EntityPosition->Offset(::Microsoft::Xna::Framework::Vector2(0.0f, 8.0f));
                        }
                    }
                    if ((timeStep < static_cast<float>(this->_despawnTime->at(y, x))))
                    {
                        continue;
                    }
                    this->Map->Objects->DeleteObjects->Add(this->_gameObjects->at(x, y));
                    (this->_gameObjects->at(x, y) = static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(nullptr));
                    if (!::System::String::op_Equality(this->_stoneMap->at(y, x), static_cast<::System::String*>(nullptr)))
                    {
                        ::ProjectZ::InGame::GameObjects::Things::ObjStoneSpawner* objStoneSpawn = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Things::ObjStoneSpawner>())->__ctor_Map_i_i(this->Map, ((this->_position).X + (x * 16)), ((this->_position).Y + (y * 16)));
                        this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(objStoneSpawn));
                    }
                }
            }
        }
    }
    for (::ProjectZ::InGame::GameObjects::Base::GameObject* objWater : ::System::iter(*(this->_waterObjects)))
    {
        int32_t fieldX = (static_cast<int32_t>(objWater->EntityPosition->get_X()) / 16);
        int32_t fieldY = (static_cast<int32_t>(objWater->EntityPosition->get_Y()) / 16);
        ::ProjectZ::InGame::Map::MapStates_FieldStates currentState = this->Map->GetFieldState_i_i(fieldX, fieldY);
        if ((dynamic_cast<::ProjectZ::InGame::GameObjects::Things::ObjWater*>(objWater) != nullptr))
        {
            this->Map->SetFieldState(fieldX, fieldY, (currentState & static_cast<::ProjectZ::InGame::Map::MapStates_FieldStates>(-5)));
        }
        if ((dynamic_cast<::ProjectZ::InGame::GameObjects::Things::ObjWaterDeep*>(objWater) != nullptr))
        {
            this->Map->SetFieldState(fieldX, fieldY, (currentState & static_cast<::ProjectZ::InGame::Map::MapStates_FieldStates>(-9)));
        }
        this->Map->Objects->DeleteObjects->Add(objWater);
    }
    this->_waterObjects->Clear();
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjWaterfall::KeyChanged() -> void {
    if ((this->_isDespawning || !::System::String::op_Equality(::ProjectZ::Game1::GameManager->SaveManager->GetString_s(this->_strKey), __S(73))))
    {
        return;
    }
    ::ProjectZ::Game1::AudioManager->SetMusic(75, 2, true);
    (this->_isDespawning = true);
    if ((!this->_wasUpdated))
    {
        (this->_despawnCounter = 9999.0f);
    }
}

// ---- GameSequence.cs
auto ::ProjectZ::InGame::Overlay::Sequences::GameSequence::OnStart() -> void {
    (this->_sequenceCounter = 0.0);
}

auto ::ProjectZ::InGame::Overlay::Sequences::GameSequence::AddDrawable(::System::String* key, ::ProjectZ::InGame::Overlay::Sequences::SeqDrawable* drawable) -> void {
    this->Sprites->Add(drawable);
    this->SpriteDict->TryAdd(key, drawable);
}

auto ::ProjectZ::InGame::Overlay::Sequences::GameSequence::PlayAnimation(::System::String* key, ::System::String* animationId) -> void {
    ::ProjectZ::InGame::Overlay::Sequences::SeqDrawable* drawable{};
    this->SpriteDict->TryGetValue(key, drawable);
    if ((static_cast<::System::Object*>(drawable) == static_cast<::System::Object*>(nullptr)))
    {
        return;
    }
    ::ProjectZ::InGame::Overlay::Sequences::SeqAnimation* animator = ::System::cast<::ProjectZ::InGame::Overlay::Sequences::SeqAnimation>(drawable);
    if ((static_cast<::System::Object*>(animator) != static_cast<::System::Object*>(nullptr)))
    {
        animator->Animator->Play_s(animationId);
    }
}

auto ::ProjectZ::InGame::Overlay::Sequences::GameSequence::FinishAnimation(::System::String* key, int32_t stopFrameIndex) -> void {
    ::ProjectZ::InGame::Overlay::Sequences::SeqDrawable* drawable{};
    this->SpriteDict->TryGetValue(key, drawable);
    if ((static_cast<::System::Object*>(drawable) == static_cast<::System::Object*>(nullptr)))
    {
        return;
    }
    ::ProjectZ::InGame::Overlay::Sequences::SeqAnimation* animator = ::System::cast<::ProjectZ::InGame::Overlay::Sequences::SeqAnimation>(drawable);
    if ((static_cast<::System::Object*>(animator) != static_cast<::System::Object*>(nullptr)))
    {
        animator->Animator->FinishAnimation(stopFrameIndex);
    }
}

auto ::ProjectZ::InGame::Overlay::Sequences::GameSequence::SetPosition(::System::String* key, ::Microsoft::Xna::Framework::Vector2 newPosition) -> void {
    ::ProjectZ::InGame::Overlay::Sequences::SeqDrawable* drawable{};
    this->SpriteDict->TryGetValue(key, drawable);
    if ((static_cast<::System::Object*>(drawable) != static_cast<::System::Object*>(nullptr)))
    {
        (drawable->Position = newPosition);
    }
}

auto ::ProjectZ::InGame::Overlay::Sequences::GameSequence::StartPositionTransition(::System::String* drawableId, ::Microsoft::Xna::Framework::Vector2 positionOffset, float speed) -> void {
    ::ProjectZ::InGame::Overlay::Sequences::SeqDrawable* drawable{};
    this->SpriteDict->TryGetValue(drawableId, drawable);
    if ((static_cast<::System::Object*>(drawable) != static_cast<::System::Object*>(nullptr)))
    {
        (drawable->PositionStart = drawable->Position);
        (drawable->PositionEnd = (drawable->Position + positionOffset));
        (drawable->PositionTransitionCounter = 0.0f);
        ::Microsoft::Xna::Framework::Vector2 length = (drawable->PositionStart - drawable->PositionEnd);
        (drawable->PositionTransitionTime = ((((length).Length() / speed) / 60.0f) * 1000.0f));
        ::ProjectZ::Game1::GameManager->SaveManager->SetString(::System::String::Concat(drawableId, __S(221)), __S(73));
    }
}

auto ::ProjectZ::InGame::Overlay::Sequences::GameSequence::StartColorTransition(::System::String* drawableId, ::Microsoft::Xna::Framework::Color targetColor, int32_t time_) -> void {
    ::ProjectZ::InGame::Overlay::Sequences::SeqDrawable* drawable{};
    this->SpriteDict->TryGetValue(drawableId, drawable);
    if ((static_cast<::System::Object*>(drawable) != static_cast<::System::Object*>(nullptr)))
    {
        if ((time_ == 0))
        {
            (drawable->Color = targetColor);
            return;
        }
        (drawable->ColorStart = drawable->Color);
        (drawable->ColorEnd = targetColor);
        (drawable->ColorTransitionTime = static_cast<float>(time_));
        (drawable->ColorTransitionCounter = 0.0f);
    }
}

auto ::ProjectZ::InGame::Overlay::Sequences::GameSequence::Update() -> void {
    (this->_sequenceCounter += static_cast<double>(::ProjectZ::Game1::DeltaTime));
    {
        int32_t i = 0;
        for (; (i < this->Sprites->get_Count()); (i++))
        {
            ::ProjectZ::InGame::Overlay::Sequences::SeqDrawable* __t1{};
            ::ProjectZ::InGame::Overlay::Sequences::SeqAnimation* animator{};
            if ((((animator = dynamic_cast<::ProjectZ::InGame::Overlay::Sequences::SeqAnimation*>((__t1 = this->Sprites->get_Item(i)))) != nullptr)))
            {
                animator->Animator->Update();
            }
        }
    }
    for (::System::Collections::Generic::KeyValuePair<::System::String*, ::ProjectZ::InGame::Overlay::Sequences::SeqDrawable*> spriteEntry : ::System::iter(*(this->SpriteDict)))
    {
        ::ProjectZ::InGame::Overlay::Sequences::SeqDrawable* sprite = (spriteEntry).get_Value();
        if ((sprite->PositionTransitionTime != 0.0f))
        {
            (sprite->PositionTransitionCounter += ::ProjectZ::Game1::DeltaTime);
            if ((sprite->PositionTransitionCounter > sprite->PositionTransitionTime))
            {
                (sprite->PositionTransitionTime = 0.0f);
                (sprite->Position = sprite->PositionEnd);
                ::ProjectZ::Game1::GameManager->SaveManager->SetString(::System::String::Concat((spriteEntry).get_Key(), __S(221)), __S(7));
                continue;
            }
            float percentage = (sprite->PositionTransitionCounter / sprite->PositionTransitionTime);
            (sprite->Position = ::Microsoft::Xna::Framework::Vector2::Lerp(sprite->PositionStart, sprite->PositionEnd, percentage));
        }
        if ((sprite->ColorTransitionTime != 0.0f))
        {
            (sprite->ColorTransitionCounter += ::ProjectZ::Game1::DeltaTime);
            if ((sprite->ColorTransitionCounter > sprite->ColorTransitionTime))
            {
                (sprite->ColorTransitionTime = 0.0f);
                (sprite->Color = sprite->ColorEnd);
                continue;
            }
            float percentage = (sprite->ColorTransitionCounter / sprite->ColorTransitionTime);
            (sprite->Color = ::Microsoft::Xna::Framework::Color::Lerp(sprite->ColorStart, sprite->ColorEnd, percentage));
        }
    }
}

auto ::ProjectZ::InGame::Overlay::Sequences::GameSequence::UpdateRenderTarget() -> void {
    if ((((static_cast<::System::Object*>(this->_renderTarget) != static_cast<::System::Object*>(nullptr)) && ((this->_sequenceWidth * this->_scale) == this->_renderTarget->get_Width())) && ((this->_sequenceHeight * this->_scale) == this->_renderTarget->get_Height())))
    {
        return;
    }
    { auto __t1 = this->_renderTarget; if (__t1 != nullptr) { __t1->Dispose(); } };
    (this->_renderTarget = ::System::gc_new<::Microsoft::Xna::Framework::Graphics::RenderTarget2D>(::ProjectZ::Game1::Graphics->get_GraphicsDevice(), (this->_sequenceWidth * this->_scale), (this->_sequenceHeight * this->_scale)));
}

auto ::ProjectZ::InGame::Overlay::Sequences::GameSequence::DrawRT(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch) -> void {
    if (this->_useUiScale)
    {
        (this->_scale = (::ProjectZ::Game1::UiScale + ::ProjectZ::InGame::Things::GameSettings::SeqScaleAmplify));
    }
    this->UpdateRenderTarget();
    this->Sprites->Sort(::System::Delegate<int32_t(::ProjectZ::InGame::Overlay::Sequences::SeqDrawable*, ::ProjectZ::InGame::Overlay::Sequences::SeqDrawable*)>::New({}, [=](::ProjectZ::InGame::Overlay::Sequences::SeqDrawable* sprite0, ::ProjectZ::InGame::Overlay::Sequences::SeqDrawable* sprite1) -> int32_t
        {
            return (sprite0->Layer - sprite1->Layer);
        }));
    float cameraX = (::ProjectZ::InGame::Things::GameSettings::PixelSnapping ? (-::System::MathF::Round((this->_cameraPosition).X)) : (::System::MathF::Round(((-(this->_cameraPosition).X) * static_cast<float>(this->_scale))) / static_cast<float>(this->_scale)));
    float cameraY = (::ProjectZ::InGame::Things::GameSettings::PixelSnapping ? (-::System::MathF::Round((this->_cameraPosition).Y)) : (::System::MathF::Round(((-(this->_cameraPosition).Y) * static_cast<float>(this->_scale))) / static_cast<float>(this->_scale)));
    ::Microsoft::Xna::Framework::Matrix matrix = (::Microsoft::Xna::Framework::Matrix::CreateTranslation(::Microsoft::Xna::Framework::Vector3(cameraX, cameraY, 0.0f)) * ::Microsoft::Xna::Framework::Matrix::CreateScale(static_cast<float>(this->_scale)));
    spriteBatch->get_GraphicsDevice()->SetRenderTarget(this->_renderTarget);
    spriteBatch->get_GraphicsDevice()->Clear(::Microsoft::Xna::Framework::Color::get_Transparent());
    spriteBatch->Begin(static_cast<::Microsoft::Xna::Framework::Graphics::SpriteSortMode>(0), static_cast<::Microsoft::Xna::Framework::Graphics::BlendState*>(nullptr), ::Microsoft::Xna::Framework::Graphics::SamplerState::PointWrap, static_cast<::Microsoft::Xna::Framework::Graphics::DepthStencilState*>(nullptr), static_cast<::Microsoft::Xna::Framework::Graphics::RasterizerState*>(nullptr), static_cast<::Microsoft::Xna::Framework::Graphics::Effect*>(nullptr), ::System::Nullable<::Microsoft::Xna::Framework::Matrix>((::Microsoft::Xna::Framework::Matrix)(matrix)));
    {
        int32_t i = 0;
        for (; (i < this->Sprites->get_Count()); (i++))
        {
            if ((static_cast<::System::Object*>(this->Sprites->get_Item(i)->Shader) != static_cast<::System::Object*>(nullptr)))
            {
                spriteBatch->End();
                ::ProjectZ::InGame::Map::ObjectManager::SetSpriteShader(this->Sprites->get_Item(i)->Shader);
                spriteBatch->Begin(static_cast<::Microsoft::Xna::Framework::Graphics::SpriteSortMode>(0), static_cast<::Microsoft::Xna::Framework::Graphics::BlendState*>(nullptr), ::Microsoft::Xna::Framework::Graphics::SamplerState::PointWrap, static_cast<::Microsoft::Xna::Framework::Graphics::DepthStencilState*>(nullptr), static_cast<::Microsoft::Xna::Framework::Graphics::RasterizerState*>(nullptr), this->Sprites->get_Item(i)->Shader->Effect, ::System::Nullable<::Microsoft::Xna::Framework::Matrix>((::Microsoft::Xna::Framework::Matrix)(matrix)));
            }
            this->Sprites->get_Item(i)->Draw(spriteBatch);
            if ((static_cast<::System::Object*>(this->Sprites->get_Item(i)->Shader) != static_cast<::System::Object*>(nullptr)))
            {
                spriteBatch->End();
                spriteBatch->Begin(static_cast<::Microsoft::Xna::Framework::Graphics::SpriteSortMode>(0), static_cast<::Microsoft::Xna::Framework::Graphics::BlendState*>(nullptr), ::Microsoft::Xna::Framework::Graphics::SamplerState::PointWrap, static_cast<::Microsoft::Xna::Framework::Graphics::DepthStencilState*>(nullptr), static_cast<::Microsoft::Xna::Framework::Graphics::RasterizerState*>(nullptr), static_cast<::Microsoft::Xna::Framework::Graphics::Effect*>(nullptr), ::System::Nullable<::Microsoft::Xna::Framework::Matrix>((::Microsoft::Xna::Framework::Matrix)(matrix)));
            }
        }
    }
    this->DrawScaled(spriteBatch);
    spriteBatch->End();
    spriteBatch->get_GraphicsDevice()->SetRenderTarget(static_cast<::Microsoft::Xna::Framework::Graphics::RenderTarget2D*>(nullptr));
}

auto ::ProjectZ::InGame::Overlay::Sequences::GameSequence::Draw(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch, float transparency) -> void {
    ::Microsoft::Xna::Framework::Vector2 position = ::Microsoft::Xna::Framework::Vector2((static_cast<float>(((::ProjectZ::Game1::WindowWidth / 2) - (this->_renderTarget->get_Width() / 2))) + (::ProjectZ::InGame::Map::MapManager::Camera->ShakeOffsetX * static_cast<float>(this->_scale))), (static_cast<float>(((::ProjectZ::Game1::WindowHeight / 2) - (this->_renderTarget->get_Height() / 2))) + (::ProjectZ::InGame::Map::MapManager::Camera->ShakeOffsetY * static_cast<float>(this->_scale))));
    if (this->_textBoxOffset)
    {
        ((position).Y = ::System::Math::Min((position).Y, static_cast<float>((((::ProjectZ::Game1::GameManager->InGameOverlay->TextboxOverlay->DialogBoxTextBox).Y - this->_renderTarget->get_Height()) - (12 * this->_scale)))));
    }
    bool drawGrid = ((((this->_usePixelGrid && ::ProjectZ::InGame::Things::GameSettings::PixelSnapping) && ::ProjectZ::InGame::Things::GameSettings::PixelGrid) && (this->_scale >= 2)) && (static_cast<::System::Object*>(::ProjectZ::InGame::Graphics::Resources::PixelGrid) != static_cast<::System::Object*>(nullptr)));
    if ((!drawGrid))
    {
        spriteBatch->Draw(static_cast<::Microsoft::Xna::Framework::Graphics::Texture2D*>(this->_renderTarget), position, (::Microsoft::Xna::Framework::Color::get_White() * transparency));
        return;
    }
    { auto __t1 = ::ProjectZ::InGame::Graphics::Resources::PixelGrid->get_Parameters()->get_Item(__S(45)); if (__t1 != nullptr) { __t1->SetValue(::Microsoft::Xna::Framework::Vector2(static_cast<float>(this->_sequenceWidth), static_cast<float>(this->_sequenceHeight))); } };
    { auto __t2 = ::ProjectZ::InGame::Graphics::Resources::PixelGrid->get_Parameters()->get_Item(__S(46)); if (__t2 != nullptr) { __t2->SetValue(::ProjectZ::Game1::PixelGridAlpha); } };
    { auto __t3 = ::ProjectZ::InGame::Graphics::Resources::PixelGrid->get_Parameters()->get_Item(__S(47)); if (__t3 != nullptr) { __t3->SetValue(::Microsoft::Xna::Framework::Vector2::get_Zero()); } };
    spriteBatch->End();
    spriteBatch->Begin(static_cast<::Microsoft::Xna::Framework::Graphics::SpriteSortMode>(0), static_cast<::Microsoft::Xna::Framework::Graphics::BlendState*>(nullptr), ::Microsoft::Xna::Framework::Graphics::SamplerState::PointWrap, static_cast<::Microsoft::Xna::Framework::Graphics::DepthStencilState*>(nullptr), static_cast<::Microsoft::Xna::Framework::Graphics::RasterizerState*>(nullptr), ::ProjectZ::InGame::Graphics::Resources::PixelGrid, ::System::Nullable<::Microsoft::Xna::Framework::Matrix>((::Microsoft::Xna::Framework::Matrix)(::ProjectZ::Game1::get_GetMatrix())));
    spriteBatch->Draw(static_cast<::Microsoft::Xna::Framework::Graphics::Texture2D*>(this->_renderTarget), ::Microsoft::Xna::Framework::Vector2(::System::MathF::Round((position).X), ::System::MathF::Round((position).Y)), (::Microsoft::Xna::Framework::Color::get_White() * transparency));
    spriteBatch->End();
    spriteBatch->Begin(static_cast<::Microsoft::Xna::Framework::Graphics::SpriteSortMode>(0), static_cast<::Microsoft::Xna::Framework::Graphics::BlendState*>(nullptr), ::Microsoft::Xna::Framework::Graphics::SamplerState::PointWrap, static_cast<::Microsoft::Xna::Framework::Graphics::DepthStencilState*>(nullptr), static_cast<::Microsoft::Xna::Framework::Graphics::RasterizerState*>(nullptr), static_cast<::Microsoft::Xna::Framework::Graphics::Effect*>(nullptr), ::System::Nullable<::Microsoft::Xna::Framework::Matrix>((::Microsoft::Xna::Framework::Matrix)(::ProjectZ::Game1::get_GetMatrix())));
}

auto ::ProjectZ::InGame::Overlay::Sequences::GameSequence::DrawScaled(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch) -> void {
}

auto ::ProjectZ::InGame::Overlay::Sequences::SeqDrawable::Draw(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch) -> void {
}

auto ::ProjectZ::InGame::Overlay::Sequences::SeqColor::__ctor(::Microsoft::Xna::Framework::Rectangle rect, ::Microsoft::Xna::Framework::Color color, int32_t layer) -> ::ProjectZ::InGame::Overlay::Sequences::SeqColor* {
    this->::ProjectZ::InGame::Overlay::Sequences::SeqDrawable::__ctor();
    (this->Rect = rect);
    (this->Color = color);
    (this->Layer = layer);
    return this;
}

auto ::ProjectZ::InGame::Overlay::Sequences::SeqColor::Draw(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch) -> void {
    spriteBatch->Draw(::ProjectZ::InGame::Graphics::Resources::SprWhite, this->Rect, this->Color);
}

auto ::ProjectZ::InGame::Overlay::Sequences::SeqSprite::__ctor(::System::String* spriteId, ::Microsoft::Xna::Framework::Vector2 position, int32_t layer, bool isPhoto) -> ::ProjectZ::InGame::Overlay::Sequences::SeqSprite* {
    this->SpriteEffect = static_cast<::Microsoft::Xna::Framework::Graphics::SpriteEffects>(0);
    this->::ProjectZ::InGame::Overlay::Sequences::SeqDrawable::__ctor();
    if (isPhoto)
    {
        (this->Sprite = ::ProjectZ::InGame::Graphics::Resources::GetPhotoSprite(spriteId));
    }
    else
    {
        (this->Sprite = ::ProjectZ::InGame::Graphics::Resources::GetSprite(spriteId));
    }
    (this->Position = position);
    (this->Layer = layer);
    return this;
}

auto ::ProjectZ::InGame::Overlay::Sequences::SeqSprite::Draw(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch) -> void {
    ::Microsoft::Xna::Framework::Vector2 drawPosition = this->Position;
    if ((this->RoundPosition || ::ProjectZ::InGame::Things::GameSettings::PixelSnapping))
    {
        ((drawPosition).X = ::System::MathF::Round((drawPosition).X));
        ((drawPosition).Y = ::System::MathF::Round((drawPosition).Y));
    }
    if (((this->SpriteEffect & static_cast<::Microsoft::Xna::Framework::Graphics::SpriteEffects>(1)) != static_cast<::Microsoft::Xna::Framework::Graphics::SpriteEffects>(0)))
    {
        ((drawPosition).X += (static_cast<float>((-(this->Sprite->ScaledRectangle).Width)) + ((this->Sprite->Origin).X * this->Sprite->Scale)));
    }
    else
    {
        ((drawPosition).X -= ((this->Sprite->Origin).X * this->Sprite->Scale));
    }
    if (((this->SpriteEffect & static_cast<::Microsoft::Xna::Framework::Graphics::SpriteEffects>(2)) != static_cast<::Microsoft::Xna::Framework::Graphics::SpriteEffects>(0)))
    {
        ((drawPosition).Y += (static_cast<float>((-(this->Sprite->ScaledRectangle).Height)) + ((this->Sprite->Origin).Y * this->Sprite->Scale)));
    }
    else
    {
        ((drawPosition).Y -= ((this->Sprite->Origin).Y * this->Sprite->Scale));
    }
    if (::ProjectZ::InGame::Things::GameSettings::PixelSnapping)
    {
        ((drawPosition).X = ::System::MathF::Round((drawPosition).X));
        ((drawPosition).Y = ::System::MathF::Round((drawPosition).Y));
    }
    spriteBatch->Draw(this->Sprite->Texture, drawPosition, ::System::Nullable<::Microsoft::Xna::Framework::Rectangle>((::Microsoft::Xna::Framework::Rectangle)(this->Sprite->ScaledRectangle)), this->Color, 0.0f, ::Microsoft::Xna::Framework::Vector2::get_Zero(), ::Microsoft::Xna::Framework::Vector2(this->Sprite->Scale), this->SpriteEffect, 0.0f);
}

auto ::ProjectZ::InGame::Overlay::Sequences::SeqAnimation::__ctor(::System::String* animatorId, ::System::String* animationId, ::Microsoft::Xna::Framework::Vector2 position, int32_t layer) -> ::ProjectZ::InGame::Overlay::Sequences::SeqAnimation* {
    this->::ProjectZ::InGame::Overlay::Sequences::SeqDrawable::__ctor();
    (this->Animator = ::ProjectZ::InGame::SaveLoad::AnimatorSaveLoad::LoadAnimator(animatorId, false));
    this->Animator->Play_s(animationId);
    (this->Position = position);
    (this->Layer = layer);
    return this;
}

auto ::ProjectZ::InGame::Overlay::Sequences::SeqAnimation::Draw(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch) -> void {
    ::Microsoft::Xna::Framework::Vector2 drawPosition = this->Position;
    if ((this->RoundPosition || ::ProjectZ::InGame::Things::GameSettings::PixelSnapping))
    {
        ((drawPosition).X = ::System::MathF::Round((drawPosition).X));
        ((drawPosition).Y = ::System::MathF::Round((drawPosition).Y));
    }
    this->Animator->DrawBasic(spriteBatch, drawPosition, this->Color, 1.0f);
}

// ---- ControlOnScreenPage.cs
auto ::ProjectZ::InGame::Pages::ControlOnScreenPage::__ctor(int32_t width, int32_t height) -> ::ProjectZ::InGame::Pages::ControlOnScreenPage* {
    this->::ProjectZ::InGame::Interface::InterfacePage::__ctor();
    (this->EnableTooltips = true);
    int32_t buttonWidth = 320;
    int32_t buttonHeight = 15;
    int32_t sliderHeight = 10;
    (this->_controlSettingsList = ([&]() -> ::ProjectZ::InGame::Interface::InterfaceListLayout* { auto __t1 = (::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceListLayout>())->__ctor(); (__t1->Size = ::Microsoft::Xna::Framework::Point(width, (height - 12))); (__t1->Selectable = true); return __t1; }()));
    this->_controlSettingsList->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>((::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceLabel>())->__ctor_SpriteFont_s_Point_Point(::ProjectZ::InGame::Graphics::Resources::GameHeaderFont, __S(3309), ::Microsoft::Xna::Framework::Point(buttonWidth, static_cast<int32_t>((static_cast<double>(height) * ::ProjectZ::InGame::Things::Values::MenuHeaderSize))), ::Microsoft::Xna::Framework::Point(0, 0))));
    (this->_contentLayout = ([&]() -> ::ProjectZ::InGame::Interface::InterfaceListLayout* { auto __t2 = (::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceListLayout>())->__ctor(); (__t2->Size = ::Microsoft::Xna::Framework::Point(width, (static_cast<int32_t>((static_cast<double>(height) * ::ProjectZ::InGame::Things::Values::MenuContentSize)) - 12))); (__t2->Selectable = true); (__t2->ContentAlignment = ::ProjectZ::InGame::Interface::InterfaceElement_Gravities::Top); (__t2->Scrollable = true); return __t2; }()));
    (this->_sliderTouchControls = ([&]() -> ::ProjectZ::InGame::Interface::InterfaceSlider* { auto __t12 = ([&]() { auto __t3 = __S(3310); auto __t4 = buttonWidth; auto __t5 = sliderHeight; auto __t6 = ::Microsoft::Xna::Framework::Point(1, 2); auto __t7 = 0; auto __t8 = 100; auto __t9 = 1; auto __t10 = ::ProjectZ::InGame::Things::GameSettings::TouchGridSize; auto __t11 = ::System::Delegate<void(int32_t)>::New({}, [=](int32_t number) -> void
        {
            (::ProjectZ::InGame::Things::GameSettings::TouchGridSize = number);
            return;
        }); return (::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceSlider>())->__ctor_s_i_i_Point_i_i_i_i_BFunction(__t3, __t4, __t5, __t6, __t7, __t8, __t9, __t10, __t11); }()); (__t12->SetString = ::System::Delegate<::System::String*(int32_t)>::New({static_cast<::System::Object*>(this)}, [=, this](int32_t number) -> ::System::String*
        {
            return this->SetOnScreenControlsGridSize(number);
        })); return __t12; }()));
    this->_contentLayout->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(this->_sliderTouchControls));
    (this->_layoutButtons = ([&]() -> ::ProjectZ::InGame::Interface::InterfaceListLayout* { auto __t13 = (::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceListLayout>())->__ctor(); (__t13->Size = ::Microsoft::Xna::Framework::Point((buttonWidth + 10), (buttonHeight + 4))); (__t13->Selectable = true); (__t13->HorizontalMode = true); return __t13; }()));
    this->_layoutButtons->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(([&]() { auto __t14 = ::Microsoft::Xna::Framework::Point(((buttonWidth / 2) - 5), buttonHeight); auto __t15 = ::Microsoft::Xna::Framework::Point(5, 2); auto __t16 = __S(3311); auto __t17 = ::System::Delegate<void(::ProjectZ::InGame::Interface::InterfaceElement*)>::New({static_cast<::System::Object*>(this)}, [=, this](::ProjectZ::InGame::Interface::InterfaceElement* element) -> void
        {
            (this->_showTooltip = false);
            ::ProjectZ::InGame::Controls::VirtualController::BeginEditMode();
            return;
        }); return (::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceButton>())->__ctor_Point_Point_s_BFunction(__t14, __t15, __t16, __t17); }())));
    this->_layoutButtons->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>((::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceButton>())->__ctor_Point_Point_s_BFunction(::Microsoft::Xna::Framework::Point(((buttonWidth / 2) - 5), buttonHeight), ::Microsoft::Xna::Framework::Point(5, 2), __S(3312), ::System::Delegate<void(::ProjectZ::InGame::Interface::InterfaceElement*)>::New({}, [=](::ProjectZ::InGame::Interface::InterfaceElement* element) -> void
        {
            ::ProjectZ::InGame::Controls::VirtualController::ResetLayout();
            return;
        }))));
    this->_contentLayout->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(this->_layoutButtons));
    (this->_sliderTouchControls = ([&]() -> ::ProjectZ::InGame::Interface::InterfaceSlider* { auto __t27 = ([&]() { auto __t18 = __S(3313); auto __t19 = buttonWidth; auto __t20 = sliderHeight; auto __t21 = ::Microsoft::Xna::Framework::Point(1, 2); auto __t22 = 0; auto __t23 = 2; auto __t24 = 1; auto __t25 = ::ProjectZ::InGame::Things::GameSettings::TouchControls; auto __t26 = ::System::Delegate<void(int32_t)>::New({}, [=](int32_t number) -> void
        {
            (::ProjectZ::InGame::Things::GameSettings::TouchControls = number);
            return;
        }); return (::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceSlider>())->__ctor_s_i_i_Point_i_i_i_i_BFunction(__t18, __t19, __t20, __t21, __t22, __t23, __t24, __t25, __t26); }()); (__t27->SetString = ::System::Delegate<::System::String*(int32_t)>::New({static_cast<::System::Object*>(this)}, [=, this](int32_t number) -> ::System::String*
        {
            return this->SetOnScreenControlsVisibility(number);
        })); return __t27; }()));
    this->_contentLayout->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(this->_sliderTouchControls));
    (this->_sliderTouchMovement = ([&]() -> ::ProjectZ::InGame::Interface::InterfaceSlider* { auto __t37 = ([&]() { auto __t28 = __S(3314); auto __t29 = buttonWidth; auto __t30 = sliderHeight; auto __t31 = ::Microsoft::Xna::Framework::Point(1, 2); auto __t32 = 0; auto __t33 = 3; auto __t34 = 1; auto __t35 = ::ProjectZ::InGame::Things::GameSettings::TouchMovement; auto __t36 = ::System::Delegate<void(int32_t)>::New({}, [=](int32_t number) -> void
        {
            (::ProjectZ::InGame::Things::GameSettings::TouchMovement = number);
            return;
        }); return (::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceSlider>())->__ctor_s_i_i_Point_i_i_i_i_BFunction(__t28, __t29, __t30, __t31, __t32, __t33, __t34, __t35, __t36); }()); (__t37->SetString = ::System::Delegate<::System::String*(int32_t)>::New({static_cast<::System::Object*>(this)}, [=, this](int32_t number) -> ::System::String*
        {
            return this->TouchMovementSliderAdjustmentString(number);
        })); return __t37; }()));
    this->_contentLayout->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(this->_sliderTouchMovement));
    (this->_sliderTouchOpacity = ([&]() -> ::ProjectZ::InGame::Interface::InterfaceSlider* { auto __t47 = ([&]() { auto __t38 = __S(3315); auto __t39 = buttonWidth; auto __t40 = sliderHeight; auto __t41 = ::Microsoft::Xna::Framework::Point(1, 2); auto __t42 = 0; auto __t43 = 100; auto __t44 = 1; auto __t45 = ::ProjectZ::InGame::Things::GameSettings::TouchOpacity; auto __t46 = ::System::Delegate<void(int32_t)>::New({}, [=](int32_t number) -> void
        {
            (::ProjectZ::InGame::Things::GameSettings::TouchOpacity = number);
            return;
        }); return (::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceSlider>())->__ctor_s_i_i_Point_i_i_i_i_BFunction(__t38, __t39, __t40, __t41, __t42, __t43, __t44, __t45, __t46); }()); (__t47->SetString = ::System::Delegate<::System::String*(int32_t)>::New({static_cast<::System::Object*>(this)}, [=, this](int32_t number) -> ::System::String*
        {
            return this->FadeOpacitySliderAdjustmentString(number);
        })); return __t47; }()));
    this->_contentLayout->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(this->_sliderTouchOpacity));
    (this->_sliderShadowOpacity = ([&]() -> ::ProjectZ::InGame::Interface::InterfaceSlider* { auto __t57 = ([&]() { auto __t48 = __S(3316); auto __t49 = buttonWidth; auto __t50 = sliderHeight; auto __t51 = ::Microsoft::Xna::Framework::Point(1, 2); auto __t52 = 0; auto __t53 = 100; auto __t54 = 1; auto __t55 = ::ProjectZ::InGame::Things::GameSettings::ShadowOpacity; auto __t56 = ::System::Delegate<void(int32_t)>::New({}, [=](int32_t number) -> void
        {
            (::ProjectZ::InGame::Things::GameSettings::ShadowOpacity = number);
            return;
        }); return (::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceSlider>())->__ctor_s_i_i_Point_i_i_i_i_BFunction(__t48, __t49, __t50, __t51, __t52, __t53, __t54, __t55, __t56); }()); (__t57->SetString = ::System::Delegate<::System::String*(int32_t)>::New({static_cast<::System::Object*>(this)}, [=, this](int32_t number) -> ::System::String*
        {
            return this->FadeOpacitySliderAdjustmentString(number);
        })); return __t57; }()));
    this->_contentLayout->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(this->_sliderShadowOpacity));
    (this->_sliderTouchScale = ([&]() -> ::ProjectZ::InGame::Interface::InterfaceSlider* { auto __t67 = ([&]() { auto __t58 = __S(3317); auto __t59 = buttonWidth; auto __t60 = sliderHeight; auto __t61 = ::Microsoft::Xna::Framework::Point(1, 2); auto __t62 = 4; auto __t63 = 20; auto __t64 = 1; auto __t65 = ::ProjectZ::InGame::Things::GameSettings::TouchScaling; auto __t66 = ::System::Delegate<void(int32_t)>::New({}, [=](int32_t number) -> void
        {
            (::ProjectZ::InGame::Things::GameSettings::TouchScaling = number);
            return;
        }); return (::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceSlider>())->__ctor_s_i_i_Point_i_i_i_i_BFunction(__t58, __t59, __t60, __t61, __t62, __t63, __t64, __t65, __t66); }()); (__t67->SetString = ::System::Delegate<::System::String*(int32_t)>::New({static_cast<::System::Object*>(this)}, [=, this](int32_t number) -> ::System::String*
        {
            return this->OnScreenScaleSliderAdjustmentString(number);
        })); return __t67; }()));
    this->_contentLayout->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(this->_sliderTouchScale));
    (this->_toggleAnalogButtons = ([&]() { auto __t68 = ::Microsoft::Xna::Framework::Point(buttonWidth, buttonHeight); auto __t69 = ::Microsoft::Xna::Framework::Point(5, 2); auto __t70 = __S(3318); auto __t71 = ::ProjectZ::InGame::Things::GameSettings::TouchSticks; auto __t72 = ::System::Delegate<void(bool)>::New({}, [=](bool newState) -> void
        {
            (::ProjectZ::InGame::Things::GameSettings::TouchSticks = newState);
            ::ProjectZ::InGame::Controls::VirtualController::Initialize(::ProjectZ::Game1::WindowWidth, ::ProjectZ::Game1::WindowHeight, ::System::Nullable<bool>((bool)(true)));
            return;
        }); auto __t73 = ::System::Nullable<::Microsoft::Xna::Framework::Color>(); auto __t74 = ::System::Nullable<::Microsoft::Xna::Framework::Color>(); return ::ProjectZ::InGame::Interface::InterfaceToggle::GetToggleButton(__t68, __t69, __t70, __t71, __t72, __t73, __t74); }()));
    this->_contentLayout->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(this->_toggleAnalogButtons));
    (this->_bottomBar = ([&]() -> ::ProjectZ::InGame::Interface::InterfaceListLayout* { auto __t75 = (::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceListLayout>())->__ctor(); (__t75->Size = ::Microsoft::Xna::Framework::Point(width, static_cast<int32_t>((static_cast<double>(height) * ::ProjectZ::InGame::Things::Values::MenuFooterSize)))); (__t75->Selectable = true); (__t75->HorizontalMode = true); return __t75; }()));
    this->_bottomBar->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>((::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceButton>())->__ctor_Point_Point_s_BFunction(::Microsoft::Xna::Framework::Point(100, 18), ::Microsoft::Xna::Framework::Point(2, 4), __S(3197), ::System::Delegate<void(::ProjectZ::InGame::Interface::InterfaceElement*)>::New({}, [=](::ProjectZ::InGame::Interface::InterfaceElement* element) -> void
        {
            ::ProjectZ::Game1::UiPageManager->PopPage(static_cast<::System::Collections::Generic::Dictionary<::System::String*, ::System::Object*>*>(nullptr), ::ProjectZ::InGame::Pages::PageManager_TransitionAnimation::RightToLeft, ::ProjectZ::InGame::Pages::PageManager_TransitionAnimation::RightToLeft, false);
            return;
        }))));
    this->_controlSettingsList->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(this->_contentLayout));
    this->_controlSettingsList->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(this->_bottomBar));
    (this->PageLayout = static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(this->_controlSettingsList));
    return this;
}

auto ::ProjectZ::InGame::Pages::ControlOnScreenPage::SetOnScreenControlsSlider(int32_t value) -> void {
    this->_sliderTouchControls->SetValue(value);
}

auto ::ProjectZ::InGame::Pages::ControlOnScreenPage::Update(::ProjectZ::InGame::Controls::CButtons pressedButtons, ::Microsoft::Xna::Framework::GameTime* gameTime) -> void {
    if (::ProjectZ::InGame::Controls::VirtualController::get_EditMode())
    {
        ::ProjectZ::InGame::Controls::VirtualController::KeepEditModeAlive();
        if ((::ProjectZ::InGame::Controls::ControlHandler::ButtonPressed(::ProjectZ::InGame::Controls::ControlHandler::CancelButton, false) || ::ProjectZ::InGame::Controls::ControlHandler::ButtonPressed(::ProjectZ::InGame::Controls::CButtons::Select, false)))
        {
            ::ProjectZ::InGame::Controls::VirtualController::EndEditMode();
        }
        return;
    }
    this->::ProjectZ::InGame::Interface::InterfacePage::Update(pressedButtons, gameTime);
    if (::ProjectZ::InGame::Controls::ControlHandler::ButtonPressed(::ProjectZ::InGame::Controls::ControlHandler::CancelButton, false))
    {
        ::ProjectZ::Game1::UiPageManager->PopPage(static_cast<::System::Collections::Generic::Dictionary<::System::String*, ::System::Object*>*>(nullptr), ::ProjectZ::InGame::Pages::PageManager_TransitionAnimation::RightToLeft, ::ProjectZ::InGame::Pages::PageManager_TransitionAnimation::RightToLeft, false);
    }
    if (::ProjectZ::InGame::Controls::ControlHandler::ButtonPressed(::ProjectZ::InGame::Controls::CButtons::Y, false))
    {
        (this->_showTooltip = (!this->_showTooltip));
        if (this->_showTooltip)
        {
            ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(34), true, 1.0f, 0.0f, false, 0.0f);
        }
    }
    else
    {
        if (::ProjectZ::InGame::Controls::ControlHandler::AnyButtonPressed())
        {
            (this->_showTooltip = false);
        }
    }
}

auto ::ProjectZ::InGame::Pages::ControlOnScreenPage::OnLoad(::System::Collections::Generic::Dictionary<::System::String*, ::System::Object*>* intent) -> void {
    this->_bottomBar->Deselect(false);
    this->_bottomBar->Select(::ProjectZ::InGame::Interface::InterfaceElement_Directions::Left, false);
    this->_bottomBar->Deselect(false);
    this->PageLayout->Deselect(false);
    this->PageLayout->Select(::ProjectZ::InGame::Interface::InterfaceElement_Directions::Top, false);
}

auto ::ProjectZ::InGame::Pages::ControlOnScreenPage::SetOnScreenControlsGridSize(int32_t number) -> ::System::String* {
    return ::System::String::Concat(__S(61), ::System::Prim<int32_t>::ToString(number));
}

auto ::ProjectZ::InGame::Pages::ControlOnScreenPage::SetOnScreenControlsVisibility(int32_t number) -> ::System::String* {
    return ::System::String::Concat(__S(61), ::ProjectZ::Game1::LanguageManager->GetString(::System::String::Concat(__S(3319), ::System::Prim<int32_t>::ToString((number + 1))), __S(38), false, false));
}

auto ::ProjectZ::InGame::Pages::ControlOnScreenPage::FadeOpacitySliderAdjustmentString(int32_t number) -> ::System::String* {
    ::ProjectZ::InGame::Controls::VirtualController::Initialize(::ProjectZ::Game1::WindowWidth, ::ProjectZ::Game1::WindowHeight, ::System::Nullable<bool>((bool)(true)));
    return ::System::String::Concat(::System::String::Concat(__S(61), ::System::ToStr(number)), __S(3203));
}

auto ::ProjectZ::InGame::Pages::ControlOnScreenPage::OnScreenScaleSliderAdjustmentString(int32_t number) -> ::System::String* {
    ::ProjectZ::InGame::Controls::VirtualController::Initialize(::ProjectZ::Game1::WindowWidth, ::ProjectZ::Game1::WindowHeight, ::System::Nullable<bool>((bool)(true)));
    return ::System::String::Concat(::System::String::Concat(__S(61), ::System::ToStr((number * 5))), __S(3203));
}

auto ::ProjectZ::InGame::Pages::ControlOnScreenPage::TouchMovementSliderAdjustmentString(int32_t number) -> ::System::String* {
    ::ProjectZ::InGame::Controls::VirtualController::Initialize(::ProjectZ::Game1::WindowWidth, ::ProjectZ::Game1::WindowHeight, ::System::Nullable<bool>((bool)(true)));
    return ::System::String::Concat(__S(61), ::ProjectZ::Game1::LanguageManager->GetString(::System::String::Concat(__S(3320), ::System::Prim<int32_t>::ToString((number + 1))), __S(38), false, false));
}

auto ::ProjectZ::InGame::Pages::ControlOnScreenPage::Draw(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch, ::Microsoft::Xna::Framework::Vector2 position, float height, float alpha) -> void {
    if (::ProjectZ::InGame::Controls::VirtualController::get_EditMode())
    {
        ::ProjectZ::InGame::Interface::PageTooltip::Draw(spriteBatch, ::ProjectZ::Game1::LanguageManager->GetString(__S(3321), __S(38), false, false));
        return;
    }
    this->::ProjectZ::InGame::Interface::InterfacePage::Draw(spriteBatch, position, height, alpha);
    if (this->_showTooltip)
    {
        ::System::String* tooltipText = this->GetOptionToolip();
        ::ProjectZ::InGame::Interface::PageTooltip::Draw(spriteBatch, tooltipText);
    }
}

auto ::ProjectZ::InGame::Pages::ControlOnScreenPage::GetOptionToolip() -> ::System::String* {
    if ((this->_controlSettingsList->get_SelectionIndex() == 2))
    {
        return ::ProjectZ::Game1::LanguageManager->GetString(__S(3112), __S(38), false, false);
    }
    int32_t index_ = this->_contentLayout->get_SelectionIndex();
    ::System::String* tooltip = __S(3113);
    if ((index_ == 1))
    {
        (index_ = this->_layoutButtons->get_SelectionIndex());
        switch (index_)
        {
        case 0:
        {
            {
                (tooltip = ::ProjectZ::Game1::LanguageManager->GetString(__S(3322), __S(38), false, false));
                break;
            }
        }
        case 1:
        {
            {
                (tooltip = ::ProjectZ::Game1::LanguageManager->GetString(__S(3323), __S(38), false, false));
                break;
            }
        }
        }
    }
    else
    {
        switch (index_)
        {
        case 0:
        {
            {
                (tooltip = ::ProjectZ::Game1::LanguageManager->GetString(__S(3324), __S(38), false, false));
                break;
            }
        }
        case 2:
        {
            {
                (tooltip = ::ProjectZ::Game1::LanguageManager->GetString(__S(3325), __S(38), false, false));
                break;
            }
        }
        case 3:
        {
            {
                (tooltip = ::ProjectZ::Game1::LanguageManager->GetString(__S(3326), __S(38), false, false));
                break;
            }
        }
        case 4:
        {
            {
                (tooltip = ::ProjectZ::Game1::LanguageManager->GetString(__S(3327), __S(38), false, false));
                break;
            }
        }
        case 5:
        {
            {
                (tooltip = ::ProjectZ::Game1::LanguageManager->GetString(__S(3328), __S(38), false, false));
                break;
            }
        }
        case 6:
        {
            {
                (tooltip = ::ProjectZ::Game1::LanguageManager->GetString(__S(3329), __S(38), false, false));
                break;
            }
        }
        case 7:
        {
            {
                (tooltip = ::ProjectZ::Game1::LanguageManager->GetString(__S(3330), __S(38), false, false));
                break;
            }
        }
        }
    }
    return tooltip;
}

// ---- SettingsSaveLoad.cs
namespace dual { extern int g_heartScale; extern int g_hudPanel; extern int g_modernRupees; extern int g_textScale; }   // 3DS port (hand edit) [heartsize]

auto ::ProjectZ::InGame::SaveLoad::SettingsSaveLoad::LoadSettings() -> void {
    ::ProjectZ::InGame::SaveLoad::SaveManager* __t1{};
    ::ProjectZ::InGame::SaveLoad::SaveManager* saveManager{};
    if (((!(((__t1 = (::System::gc_alloc<::ProjectZ::InGame::SaveLoad::SaveManager>())->__ctor()) != nullptr) && ((saveManager = (__t1 = (::System::gc_alloc<::ProjectZ::InGame::SaveLoad::SaveManager>())->__ctor())), true))) || (!saveManager->LoadFile(::ProjectZ::InGame::SaveLoad::SettingsSaveLoad::get_SettingsFilePath()))))
    {
        return;
    }
    // [cn] English is only a fallback; ignore old language and dialect indices.
    (::ProjectZ::InGame::Things::GameSettings::MenuBorder = saveManager->GetInt_s_i(__S(3613), ::ProjectZ::InGame::Things::GameSettings::MenuBorder));
    (::ProjectZ::InGame::Things::GameSettings::ClassicSword = saveManager->GetBool(__S(3614), ::ProjectZ::InGame::Things::GameSettings::ClassicSword));
    (::ProjectZ::InGame::Things::GameSettings::StoreSavePos = saveManager->GetBool(__S(3615), ::ProjectZ::InGame::Things::GameSettings::StoreSavePos));
    (::ProjectZ::InGame::Things::GameSettings::LastSavePos = saveManager->GetInt_s_i(__S(3616), ::ProjectZ::InGame::Things::GameSettings::LastSavePos));
    (::ProjectZ::InGame::Things::GameSettings::Autosave = saveManager->GetBool(__S(3617), ::ProjectZ::InGame::Things::GameSettings::Autosave));
    (::ProjectZ::InGame::Things::GameSettings::SharedStorage = saveManager->GetBool(__S(3618), ::ProjectZ::InGame::Things::GameSettings::SharedStorage));
    (::ProjectZ::InGame::Things::GameSettings::ItemsOnRight = saveManager->GetBool(__S(3619), ::ProjectZ::InGame::Things::GameSettings::ItemsOnRight));
    (::ProjectZ::InGame::Things::GameSettings::HideAchievement = saveManager->GetBool(__S(3620), ::ProjectZ::InGame::Things::GameSettings::HideAchievement));
    (::ProjectZ::InGame::Things::GameSettings::StreamAssets = saveManager->GetBool(__S(3621), ::ProjectZ::InGame::Things::GameSettings::StreamAssets));
    (::ProjectZ::InGame::Things::GameSettings::ThreadMapLoad = saveManager->GetBool(__S(3622), ::ProjectZ::InGame::Things::GameSettings::ThreadMapLoad));
    (::ProjectZ::InGame::Things::GameSettings::MapTeleport = saveManager->GetInt_s_i(__S(3623), ::ProjectZ::InGame::Things::GameSettings::MapTeleport));
    (::ProjectZ::InGame::Things::GameSettings::VarWidthFont = saveManager->GetBool(__S(3624), ::ProjectZ::InGame::Things::GameSettings::VarWidthFont));
    (::ProjectZ::InGame::Things::GameSettings::NoHelperText = saveManager->GetBool(__S(3625), ::ProjectZ::InGame::Things::GameSettings::NoHelperText));
    (::ProjectZ::InGame::Things::GameSettings::DialogSkip = saveManager->GetBool(__S(3626), ::ProjectZ::InGame::Things::GameSettings::DialogSkip));
    (::ProjectZ::InGame::Things::GameSettings::Uncensored = saveManager->GetBool(__S(3627), ::ProjectZ::InGame::Things::GameSettings::Uncensored));
    (::ProjectZ::InGame::Things::GameSettings::Unmissables = saveManager->GetBool(__S(3628), ::ProjectZ::InGame::Things::GameSettings::Unmissables));
    (::ProjectZ::InGame::Things::GameSettings::PhotosColor = saveManager->GetBool(__S(3629), ::ProjectZ::InGame::Things::GameSettings::PhotosColor));
    (::ProjectZ::InGame::Things::GameSettings::NoAnimalDamage = saveManager->GetBool(__S(3630), ::ProjectZ::InGame::Things::GameSettings::NoAnimalDamage));
    (::ProjectZ::InGame::Things::GameSettings::CameraMode = saveManager->GetInt_s_i(__S(3631), ::ProjectZ::InGame::Things::GameSettings::CameraMode));
    (::ProjectZ::InGame::Things::GameSettings::ModernFogEnabled = saveManager->GetBool(__S(3632), ::ProjectZ::InGame::Things::GameSettings::ModernFogEnabled));
    (::ProjectZ::InGame::Things::GameSettings::ModernFogDungeon = saveManager->GetBool(__S(3633), ::ProjectZ::InGame::Things::GameSettings::ModernFogDungeon));
    (::ProjectZ::InGame::Things::GameSettings::ModernFogSharp = saveManager->GetFloat_s_f(__S(3634), ::ProjectZ::InGame::Things::GameSettings::ModernFogSharp));
    (::ProjectZ::InGame::Things::GameSettings::ModernFogOpacity = saveManager->GetFloat_s_f(__S(3635), ::ProjectZ::InGame::Things::GameSettings::ModernFogOpacity));
    (::ProjectZ::InGame::Things::GameSettings::ModernFogFade = saveManager->GetInt_s_i(__S(3636), ::ProjectZ::InGame::Things::GameSettings::ModernFogFade));
    (::ProjectZ::InGame::Things::GameSettings::ClassicBorder = saveManager->GetInt_s_i(__S(3637), ::ProjectZ::InGame::Things::GameSettings::ClassicBorder));
    (::ProjectZ::InGame::Things::GameSettings::ClassicAlpha = saveManager->GetFloat_s_f(__S(3638), ::ProjectZ::InGame::Things::GameSettings::ClassicAlpha));
    (::ProjectZ::InGame::Things::GameSettings::ClassicBias = saveManager->GetInt_s_i(__S(3639), ::ProjectZ::InGame::Things::GameSettings::ClassicBias));
    (::ProjectZ::InGame::Things::GameSettings::ClassicScrolling = saveManager->GetBool(__S(3640), ::ProjectZ::InGame::Things::GameSettings::ClassicScrolling));
    (::ProjectZ::InGame::Things::GameSettings::ClassicScaling = saveManager->GetBool(__S(3641), ::ProjectZ::InGame::Things::GameSettings::ClassicScaling));
    (::ProjectZ::InGame::Things::GameSettings::ClassicItemDrop = saveManager->GetBool(__S(3642), ::ProjectZ::InGame::Things::GameSettings::ClassicItemDrop));
    (::ProjectZ::InGame::Things::GameSettings::CameraLock = saveManager->GetBool(__S(3643), ::ProjectZ::InGame::Things::GameSettings::CameraLock));
    (::ProjectZ::InGame::Things::GameSettings::SmoothCamera = saveManager->GetBool(__S(3644), ::ProjectZ::InGame::Things::GameSettings::SmoothCamera));
    (::ProjectZ::InGame::Things::GameSettings::ClassicOverworld = saveManager->GetBool(__S(3219), ::ProjectZ::InGame::Things::GameSettings::ClassicOverworld));
    (::ProjectZ::InGame::Things::GameSettings::ClassicHouses = saveManager->GetBool(__S(3222), ::ProjectZ::InGame::Things::GameSettings::ClassicHouses));
    (::ProjectZ::InGame::Things::GameSettings::ClassicCaves = saveManager->GetBool(__S(3225), ::ProjectZ::InGame::Things::GameSettings::ClassicCaves));
    (::ProjectZ::InGame::Things::GameSettings::ClassicDungeons = saveManager->GetBool(__S(3228), ::ProjectZ::InGame::Things::GameSettings::ClassicDungeons));
    (::ProjectZ::InGame::Things::GameSettings::ClassicCastle = saveManager->GetBool(__S(3231), ::ProjectZ::InGame::Things::GameSettings::ClassicCastle));
    (::ProjectZ::InGame::Things::GameSettings::ClassicEgg = saveManager->GetBool(__S(3234), ::ProjectZ::InGame::Things::GameSettings::ClassicEgg));
    (::ProjectZ::InGame::Things::GameSettings::Classic2DMaps = saveManager->GetBool(__S(3237), ::ProjectZ::InGame::Things::GameSettings::Classic2DMaps));
    (::ProjectZ::InGame::Things::GameSettings::ClassicBosses = saveManager->GetBool(__S(3240), ::ProjectZ::InGame::Things::GameSettings::ClassicBosses));
    (::ProjectZ::InGame::Things::GameSettings::WindowWidth = saveManager->GetInt_s_i(__S(3645), ::ProjectZ::InGame::Things::GameSettings::WindowWidth));
    (::ProjectZ::InGame::Things::GameSettings::WindowHeight = saveManager->GetInt_s_i(__S(3646), ::ProjectZ::InGame::Things::GameSettings::WindowHeight));
    (::ProjectZ::InGame::Things::GameSettings::WindowPosX = saveManager->GetInt_s_i(__S(3647), ::ProjectZ::InGame::Things::GameSettings::WindowPosX));
    (::ProjectZ::InGame::Things::GameSettings::WindowPosY = saveManager->GetInt_s_i(__S(3648), ::ProjectZ::InGame::Things::GameSettings::WindowPosY));
    (::ProjectZ::InGame::Things::GameSettings::GameScale = saveManager->GetInt_s_i(__S(3649), ::ProjectZ::InGame::Things::GameSettings::GameScale));
#ifdef __3DS__
    // 3DS port (hand edit) [zoom15]: steps are 1x/2x/3x/Auto again (original numbering). Saves written
    // while the fractional step existed (PortZoomSteps == 1: 1x, 1.5/1.875x, 2x, 3x, Auto) move down:
    // the fractional step becomes 2x, 2x/3x/Auto (3/4/5) become 2/3/4.
    if (saveManager->GetInt_s_i(::System::String::New(u"PortZoomSteps"), 0) == 1 && ::ProjectZ::InGame::Things::GameSettings::GameScale >= 3)
        ::ProjectZ::InGame::Things::GameSettings::GameScale -= 1;
#endif
    (::ProjectZ::InGame::Things::GameSettings::UiScale = saveManager->GetInt_s_i(__S(3650), ::ProjectZ::InGame::Things::GameSettings::UiScale));
    (::ProjectZ::InGame::Things::GameSettings::ScreenMode = saveManager->GetInt_s_i(__S(3651), ::ProjectZ::InGame::Things::GameSettings::ScreenMode));
    (::ProjectZ::InGame::Things::GameSettings::VerticalSync = saveManager->GetBool(__S(3652), ::ProjectZ::InGame::Things::GameSettings::VerticalSync));
    (::ProjectZ::InGame::Things::GameSettings::DisableUiBlur = saveManager->GetBool(__S(3653), ::ProjectZ::InGame::Things::GameSettings::DisableUiBlur));
    (::ProjectZ::InGame::Things::GameSettings::DisableUiBlur = true); // 3DS port (hand edit): no UI blur (flat UI, saves RT passes)
    (::ProjectZ::InGame::Things::GameSettings::PixelSnapping = saveManager->GetBool(__S(3654), ::ProjectZ::InGame::Things::GameSettings::PixelSnapping));
    (::ProjectZ::InGame::Things::GameSettings::PixelGrid = saveManager->GetBool(__S(3655), ::ProjectZ::InGame::Things::GameSettings::PixelGrid));
    (::ProjectZ::InGame::Things::GameSettings::EpilepsySafe = saveManager->GetBool(__S(3656), ::ProjectZ::InGame::Things::GameSettings::EpilepsySafe));
    (::ProjectZ::InGame::Things::GameSettings::SeqScaleAmplify = saveManager->GetInt_s_i(__S(3657), ::ProjectZ::InGame::Things::GameSettings::SeqScaleAmplify));
    (::ProjectZ::InGame::Things::GameSettings::ColorCorrection = saveManager->GetBool(__S(3658), ::ProjectZ::InGame::Things::GameSettings::ColorCorrection));
    (::ProjectZ::InGame::Things::GameSettings::EnableShadows = saveManager->GetBool(__S(3659), ::ProjectZ::InGame::Things::GameSettings::EnableShadows));
    (::ProjectZ::InGame::Things::GameSettings::FogEffects = saveManager->GetBool(__S(3660), ::ProjectZ::InGame::Things::GameSettings::FogEffects));
    (::ProjectZ::InGame::Things::GameSettings::GlobalLights = saveManager->GetBool(__S(3661), ::ProjectZ::InGame::Things::GameSettings::GlobalLights));
    (::ProjectZ::InGame::Things::GameSettings::ObjectLights = saveManager->GetBool(__S(3662), ::ProjectZ::InGame::Things::GameSettings::ObjectLights));
    (::ProjectZ::InGame::Things::GameSettings::ScreenShake = saveManager->GetBool(__S(3663), ::ProjectZ::InGame::Things::GameSettings::ScreenShake));
    (::ProjectZ::InGame::Things::GameSettings::ExScreenShake = saveManager->GetBool(__S(3664), ::ProjectZ::InGame::Things::GameSettings::ExScreenShake));
    (::ProjectZ::InGame::Things::GameSettings::ClassicSprites = saveManager->GetBool(__S(3665), ::ProjectZ::InGame::Things::GameSettings::ClassicSprites));
    ::ProjectZ::InGame::Things::GameSettings::set_MusicVolume(saveManager->GetInt_s_i(__S(3666), ::ProjectZ::InGame::Things::GameSettings::get_MusicVolume()));
    ::ProjectZ::InGame::Things::GameSettings::set_EffectVolume(saveManager->GetInt_s_i(__S(3667), ::ProjectZ::InGame::Things::GameSettings::get_EffectVolume()));
    (::ProjectZ::InGame::Things::GameSettings::ClassicMusic = saveManager->GetBool(__S(3668), ::ProjectZ::InGame::Things::GameSettings::ClassicMusic));
    (::ProjectZ::InGame::Things::GameSettings::MuteInactive = saveManager->GetBool(__S(3669), ::ProjectZ::InGame::Things::GameSettings::MuteInactive));
    (::ProjectZ::InGame::Things::GameSettings::HeartBeep = saveManager->GetBool(__S(3670), ::ProjectZ::InGame::Things::GameSettings::HeartBeep));
    (::ProjectZ::InGame::Things::GameSettings::MutePowerups = saveManager->GetBool(__S(3671), ::ProjectZ::InGame::Things::GameSettings::MutePowerups));
    (::ProjectZ::InGame::Things::GameSettings::MuteAchievement = saveManager->GetBool(__S(3672), ::ProjectZ::InGame::Things::GameSettings::MuteAchievement));
    (::ProjectZ::InGame::Things::GameSettings::DeadZone = saveManager->GetFloat_s_f(__S(3673), ::ProjectZ::InGame::Things::GameSettings::DeadZone));
    (::ProjectZ::InGame::Things::GameSettings::Controller = saveManager->GetString_s_s(__S(657), ::ProjectZ::InGame::Things::GameSettings::Controller));
    (::ProjectZ::InGame::Things::GameSettings::TriggersScale = saveManager->GetBool(__S(3674), ::ProjectZ::InGame::Things::GameSettings::TriggersScale));
    (::ProjectZ::InGame::Things::GameSettings::SixButtons = saveManager->GetBool(__S(3675), ::ProjectZ::InGame::Things::GameSettings::SixButtons));
    (::ProjectZ::InGame::Things::GameSettings::SwapButtons = saveManager->GetBool(__S(3676), ::ProjectZ::InGame::Things::GameSettings::SwapButtons));
    (::ProjectZ::InGame::Things::GameSettings::OldMovement = saveManager->GetBool(__S(3677), ::ProjectZ::InGame::Things::GameSettings::OldMovement));
    (::ProjectZ::InGame::Things::GameSettings::DigitalAnalog = saveManager->GetBool(__S(3678), ::ProjectZ::InGame::Things::GameSettings::DigitalAnalog));
    (::ProjectZ::InGame::Things::GameSettings::TouchGridSize = saveManager->GetInt_s_i(__S(3679), ::ProjectZ::InGame::Things::GameSettings::TouchGridSize));
    (::ProjectZ::InGame::Things::GameSettings::TouchControls = saveManager->GetInt_s_i(__S(3680), ::ProjectZ::InGame::Things::GameSettings::TouchControls));
    (::ProjectZ::InGame::Things::GameSettings::TouchMovement = saveManager->GetInt_s_i(__S(3681), ::ProjectZ::InGame::Things::GameSettings::TouchMovement));
    (::ProjectZ::InGame::Things::GameSettings::TouchOpacity = saveManager->GetInt_s_i(__S(3682), ::ProjectZ::InGame::Things::GameSettings::TouchOpacity));
    (::ProjectZ::InGame::Things::GameSettings::ShadowOpacity = saveManager->GetInt_s_i(__S(3683), ::ProjectZ::InGame::Things::GameSettings::ShadowOpacity));
    (::ProjectZ::InGame::Things::GameSettings::TouchScaling = saveManager->GetInt_s_i(__S(3684), ::ProjectZ::InGame::Things::GameSettings::TouchScaling));
    (::ProjectZ::InGame::Things::GameSettings::TouchSticks = saveManager->GetBool(__S(3685), ::ProjectZ::InGame::Things::GameSettings::TouchSticks));
    ::ProjectZ::InGame::Things::GameSettings::TouchLayout->Clear();
    for (::System::String* key : ::System::iter(*(::ProjectZ::InGame::Controls::VirtualController::LayoutKeys)))
    {
        float x = saveManager->GetFloat_s_f(::System::String::Concat(::System::String::Concat(__S(3686), key), __S(623)), 0.0f);
        float y = saveManager->GetFloat_s_f(::System::String::Concat(::System::String::Concat(__S(3686), key), __S(624)), 0.0f);
        if (((x != 0.0f) || (y != 0.0f)))
        {
            ::ProjectZ::InGame::Things::GameSettings::TouchLayout->set_Item(key, ::Microsoft::Xna::Framework::Vector2(x, y));
        }
    }
    (::ProjectZ::InGame::Things::GameSettings::EnemyBonusHP = saveManager->GetInt_s_i(__S(3687), ::ProjectZ::InGame::Things::GameSettings::EnemyBonusHP));
    (::ProjectZ::InGame::Things::GameSettings::DamageFactor = saveManager->GetInt_s_i(__S(3688), ::ProjectZ::InGame::Things::GameSettings::DamageFactor));
    (::ProjectZ::InGame::Things::GameSettings::DmgCooldown = saveManager->GetInt_s_i(__S(3689), ::ProjectZ::InGame::Things::GameSettings::DmgCooldown));
    (::ProjectZ::InGame::Things::GameSettings::MoveSpeedAdded = saveManager->GetFloat_s_f(__S(3690), ::ProjectZ::InGame::Things::GameSettings::MoveSpeedAdded));
    (::ProjectZ::InGame::Things::GameSettings::NoHeartDrops = saveManager->GetBool(__S(3691), ::ProjectZ::InGame::Things::GameSettings::NoHeartDrops));
    (::ProjectZ::InGame::Things::GameSettings::NoDamageLaunch = saveManager->GetBool(__S(3692), ::ProjectZ::InGame::Things::GameSettings::NoDamageLaunch));
    (::ProjectZ::InGame::Things::GameSettings::MirrorReflects = saveManager->GetBool(__S(3693), ::ProjectZ::InGame::Things::GameSettings::MirrorReflects));
    (::ProjectZ::InGame::Things::GameSettings::SwGrabNormal = saveManager->GetBool(__S(3694), ::ProjectZ::InGame::Things::GameSettings::SwGrabNormal));
    (::ProjectZ::InGame::Things::GameSettings::SwGrabWorldItem = saveManager->GetBool(__S(3695), ::ProjectZ::InGame::Things::GameSettings::SwGrabWorldItem));
    (::ProjectZ::InGame::Things::GameSettings::SwGrabFairy = saveManager->GetBool(__S(3696), ::ProjectZ::InGame::Things::GameSettings::SwGrabFairy));
    (::ProjectZ::InGame::Things::GameSettings::SwGrabSmallKey = saveManager->GetBool(__S(3697), ::ProjectZ::InGame::Things::GameSettings::SwGrabSmallKey));
    (::ProjectZ::InGame::Things::GameSettings::SwBoomerang = saveManager->GetBool(__S(3698), ::ProjectZ::InGame::Things::GameSettings::SwBoomerang));
    (::ProjectZ::InGame::Things::GameSettings::SwSmackBombs = saveManager->GetBool(__S(3699), ::ProjectZ::InGame::Things::GameSettings::SwSmackBombs));
    (::ProjectZ::InGame::Things::GameSettings::SwMissileBlock = saveManager->GetBool(__S(3700), ::ProjectZ::InGame::Things::GameSettings::SwMissileBlock));
    (::ProjectZ::InGame::Things::GameSettings::SwBreakPots = saveManager->GetBool(__S(3701), ::ProjectZ::InGame::Things::GameSettings::SwBreakPots));
    (::ProjectZ::InGame::Things::GameSettings::SwBeamShrubs = saveManager->GetBool(__S(3702), ::ProjectZ::InGame::Things::GameSettings::SwBeamShrubs));
    (::ProjectZ::InGame::Things::GameSettings::ChInvincibility = saveManager->GetBool(__S(3703), ::ProjectZ::InGame::Things::GameSettings::ChInvincibility));
    (::ProjectZ::InGame::Things::GameSettings::ChInfinRupees = saveManager->GetBool(__S(3704), ::ProjectZ::InGame::Things::GameSettings::ChInfinRupees));
    (::ProjectZ::InGame::Things::GameSettings::ChInfinPowder = saveManager->GetBool(__S(3705), ::ProjectZ::InGame::Things::GameSettings::ChInfinPowder));
    (::ProjectZ::InGame::Things::GameSettings::ChInfinBombs = saveManager->GetBool(__S(3706), ::ProjectZ::InGame::Things::GameSettings::ChInfinBombs));
    (::ProjectZ::InGame::Things::GameSettings::ChInfinArrows = saveManager->GetBool(__S(3707), ::ProjectZ::InGame::Things::GameSettings::ChInfinArrows));
    (::ProjectZ::InGame::Things::GameSettings::ChNoClipping = saveManager->GetBool(__S(3708), ::ProjectZ::InGame::Things::GameSettings::ChNoClipping));
    (::ProjectZ::InGame::Things::GameSettings::ChOneHitKills = saveManager->GetBool(__S(3709), ::ProjectZ::InGame::Things::GameSettings::ChOneHitKills));
    (::ProjectZ::InGame::Things::GameSettings::ChGiveAllItems = saveManager->GetBool(__S(3710), ::ProjectZ::InGame::Things::GameSettings::ChGiveAllItems));
    ::ProjectZ::InGame::Controls::ControlHandler::LoadButtonMap(saveManager);
    ::ProjectZ::InGame::Controls::ControlHandler::SetControllerIndex();
    // 3DS port (hand edit) [heartsize]: size of the top-screen hearts (runtime/dual_screen.cpp).
    { int v = saveManager->GetInt_s_i(::System::String::New(u"PortHeartScale"), ::dual::g_heartScale); ::dual::g_heartScale = (v < 1) ? 1 : (v > 3 ? 3 : v); }
    if (saveManager->GetInt_s_i(::System::String::New(u"PortHudPanelDef0"), 0) == 0)
        ::dual::g_hudPanel = 0;   // 3DS port (hand edit) [hudpanel]: off by default
    else
        ::dual::g_hudPanel = saveManager->GetInt_s_i(::System::String::New(u"PortHudPanel"), ::dual::g_hudPanel) ? 1 : 0;   // 3DS port (hand edit) [hudpanel]
    ::dual::g_modernRupees = saveManager->GetInt_s_i(::System::String::New(u"PortModernRupees"), ::dual::g_modernRupees) ? 1 : 0;   // 3DS port (hand edit) [rupees]
    { int v = saveManager->GetInt_s_i(::System::String::New(u"PortTextScale"), ::dual::g_textScale); ::dual::g_textScale = (v < 1) ? 1 : (v > 2 ? 2 : v); }   // 3DS port (hand edit) [textsize]
#ifdef __3DS__ // [mods] no Mods page on 3DS: ignore saved modifier values
    ::ProjectZ::InGame::Things::GameSettings::EnemyBonusHP = 0;
    ::ProjectZ::InGame::Things::GameSettings::DamageFactor = 4;
    ::ProjectZ::InGame::Things::GameSettings::DmgCooldown = 16;
    ::ProjectZ::InGame::Things::GameSettings::MoveSpeedAdded = 0.0f;
    ::ProjectZ::InGame::Things::GameSettings::NoHeartDrops = false;
    ::ProjectZ::InGame::Things::GameSettings::NoDamageLaunch = false;
    ::ProjectZ::InGame::Things::GameSettings::MirrorReflects = false;
    ::ProjectZ::InGame::Things::GameSettings::SwGrabNormal = true;
    ::ProjectZ::InGame::Things::GameSettings::SwGrabWorldItem = false;
    ::ProjectZ::InGame::Things::GameSettings::SwGrabFairy = false;
    ::ProjectZ::InGame::Things::GameSettings::SwGrabSmallKey = false;
    ::ProjectZ::InGame::Things::GameSettings::SwBoomerang = false;
    ::ProjectZ::InGame::Things::GameSettings::SwSmackBombs = false;
    ::ProjectZ::InGame::Things::GameSettings::SwMissileBlock = false;
    ::ProjectZ::InGame::Things::GameSettings::SwBreakPots = false;
    ::ProjectZ::InGame::Things::GameSettings::SwBeamShrubs = false;
#endif
}

namespace dual { extern int g_heartScale; extern int g_hudPanel; extern int g_textScale; }   // 3DS port (hand edit) [heartsize]

auto ::ProjectZ::InGame::SaveLoad::SettingsSaveLoad::SaveSettings() -> void {
    ::ProjectZ::InGame::SaveLoad::SaveManager* saveManager = (::System::gc_alloc<::ProjectZ::InGame::SaveLoad::SaveManager>())->__ctor();
    saveManager->SetInt(::System::String::New(u"PortHeartScale"), ::dual::g_heartScale);   // 3DS port (hand edit) [heartsize]
    saveManager->SetInt(::System::String::New(u"PortHudPanel"), ::dual::g_hudPanel);   // 3DS port (hand edit) [hudpanel]
    saveManager->SetInt(::System::String::New(u"PortHudPanelDef0"), 1);
    saveManager->SetInt(::System::String::New(u"PortModernRupees"), ::dual::g_modernRupees);   // 3DS port (hand edit) [rupees]
    saveManager->SetInt(::System::String::New(u"PortTextScale"), ::dual::g_textScale);   // 3DS port (hand edit) [textsize]
    saveManager->SetInt(__S(3613), ::ProjectZ::InGame::Things::GameSettings::MenuBorder);
    saveManager->SetBool(__S(3614), ::ProjectZ::InGame::Things::GameSettings::ClassicSword);
    saveManager->SetBool(__S(3615), ::ProjectZ::InGame::Things::GameSettings::StoreSavePos);
    saveManager->SetInt(__S(3616), ::ProjectZ::InGame::Things::GameSettings::LastSavePos);
    saveManager->SetBool(__S(3617), ::ProjectZ::InGame::Things::GameSettings::Autosave);
    saveManager->SetBool(__S(3618), ::ProjectZ::InGame::Things::GameSettings::SharedStorage);
    saveManager->SetBool(__S(3619), ::ProjectZ::InGame::Things::GameSettings::ItemsOnRight);
    saveManager->SetBool(__S(3620), ::ProjectZ::InGame::Things::GameSettings::HideAchievement);
    saveManager->SetBool(__S(3621), ::ProjectZ::InGame::Things::GameSettings::StreamAssets);
    saveManager->SetBool(__S(3622), ::ProjectZ::InGame::Things::GameSettings::ThreadMapLoad);
    saveManager->SetInt(__S(3623), ::ProjectZ::InGame::Things::GameSettings::MapTeleport);
    saveManager->SetBool(__S(3624), ::ProjectZ::InGame::Things::GameSettings::VarWidthFont);
    saveManager->SetBool(__S(3625), ::ProjectZ::InGame::Things::GameSettings::NoHelperText);
    saveManager->SetBool(__S(3626), ::ProjectZ::InGame::Things::GameSettings::DialogSkip);
    saveManager->SetBool(__S(3627), ::ProjectZ::InGame::Things::GameSettings::Uncensored);
    saveManager->SetBool(__S(3628), ::ProjectZ::InGame::Things::GameSettings::Unmissables);
    saveManager->SetBool(__S(3629), ::ProjectZ::InGame::Things::GameSettings::PhotosColor);
    saveManager->SetBool(__S(3630), ::ProjectZ::InGame::Things::GameSettings::NoAnimalDamage);
    saveManager->SetInt(__S(3631), ::ProjectZ::InGame::Things::GameSettings::CameraMode);
    saveManager->SetBool(__S(3632), ::ProjectZ::InGame::Things::GameSettings::ModernFogEnabled);
    saveManager->SetBool(__S(3633), ::ProjectZ::InGame::Things::GameSettings::ModernFogDungeon);
    saveManager->SetFloat(__S(3634), ::ProjectZ::InGame::Things::GameSettings::ModernFogSharp);
    saveManager->SetFloat(__S(3635), ::ProjectZ::InGame::Things::GameSettings::ModernFogOpacity);
    saveManager->SetInt(__S(3636), ::ProjectZ::InGame::Things::GameSettings::ModernFogFade);
    saveManager->SetInt(__S(3637), ::ProjectZ::InGame::Things::GameSettings::ClassicBorder);
    saveManager->SetFloat(__S(3638), ::ProjectZ::InGame::Things::GameSettings::ClassicAlpha);
    saveManager->SetInt(__S(3639), ::ProjectZ::InGame::Things::GameSettings::ClassicBias);
    saveManager->SetBool(__S(3640), ::ProjectZ::InGame::Things::GameSettings::ClassicScrolling);
    saveManager->SetBool(__S(3641), ::ProjectZ::InGame::Things::GameSettings::ClassicScaling);
    saveManager->SetBool(__S(3642), ::ProjectZ::InGame::Things::GameSettings::ClassicItemDrop);
    saveManager->SetBool(__S(3643), ::ProjectZ::InGame::Things::GameSettings::CameraLock);
    saveManager->SetBool(__S(3644), ::ProjectZ::InGame::Things::GameSettings::SmoothCamera);
    saveManager->SetBool(__S(3219), ::ProjectZ::InGame::Things::GameSettings::ClassicOverworld);
    saveManager->SetBool(__S(3222), ::ProjectZ::InGame::Things::GameSettings::ClassicHouses);
    saveManager->SetBool(__S(3225), ::ProjectZ::InGame::Things::GameSettings::ClassicCaves);
    saveManager->SetBool(__S(3228), ::ProjectZ::InGame::Things::GameSettings::ClassicDungeons);
    saveManager->SetBool(__S(3231), ::ProjectZ::InGame::Things::GameSettings::ClassicCastle);
    saveManager->SetBool(__S(3234), ::ProjectZ::InGame::Things::GameSettings::ClassicEgg);
    saveManager->SetBool(__S(3237), ::ProjectZ::InGame::Things::GameSettings::Classic2DMaps);
    saveManager->SetBool(__S(3240), ::ProjectZ::InGame::Things::GameSettings::ClassicBosses);
    saveManager->SetInt(__S(3645), ::ProjectZ::InGame::Things::GameSettings::WindowWidth);
    saveManager->SetInt(__S(3646), ::ProjectZ::InGame::Things::GameSettings::WindowHeight);
    saveManager->SetInt(__S(3647), ::ProjectZ::InGame::Things::GameSettings::WindowPosX);
    saveManager->SetInt(__S(3648), ::ProjectZ::InGame::Things::GameSettings::WindowPosY);
    saveManager->SetInt(__S(3649), ::ProjectZ::InGame::Things::GameSettings::GameScale);
    saveManager->SetInt(::System::String::New(u"PortZoomSteps"), 2);   // 3DS port (hand edit) [zoom15]: original steps
    saveManager->SetInt(__S(3650), ::ProjectZ::InGame::Things::GameSettings::UiScale);
    saveManager->SetInt(__S(3651), ::ProjectZ::InGame::Things::GameSettings::ScreenMode);
    saveManager->SetBool(__S(3652), ::ProjectZ::InGame::Things::GameSettings::VerticalSync);
    saveManager->SetBool(__S(3653), ::ProjectZ::InGame::Things::GameSettings::DisableUiBlur);
    saveManager->SetBool(__S(3654), ::ProjectZ::InGame::Things::GameSettings::PixelSnapping);
    saveManager->SetBool(__S(3655), ::ProjectZ::InGame::Things::GameSettings::PixelGrid);
    saveManager->SetBool(__S(3656), ::ProjectZ::InGame::Things::GameSettings::EpilepsySafe);
    saveManager->SetInt(__S(3657), ::ProjectZ::InGame::Things::GameSettings::SeqScaleAmplify);
    saveManager->SetBool(__S(3658), ::ProjectZ::InGame::Things::GameSettings::ColorCorrection);
    saveManager->SetBool(__S(3659), ::ProjectZ::InGame::Things::GameSettings::EnableShadows);
    saveManager->SetBool(__S(3660), ::ProjectZ::InGame::Things::GameSettings::FogEffects);
    saveManager->SetBool(__S(3661), ::ProjectZ::InGame::Things::GameSettings::GlobalLights);
    saveManager->SetBool(__S(3662), ::ProjectZ::InGame::Things::GameSettings::ObjectLights);
    saveManager->SetBool(__S(3663), ::ProjectZ::InGame::Things::GameSettings::ScreenShake);
    saveManager->SetBool(__S(3664), ::ProjectZ::InGame::Things::GameSettings::ExScreenShake);
    saveManager->SetBool(__S(3665), ::ProjectZ::InGame::Things::GameSettings::ClassicSprites);
    saveManager->SetInt(__S(3666), ::ProjectZ::InGame::Things::GameSettings::get_MusicVolume());
    saveManager->SetInt(__S(3667), ::ProjectZ::InGame::Things::GameSettings::get_EffectVolume());
    saveManager->SetBool(__S(3668), ::ProjectZ::InGame::Things::GameSettings::ClassicMusic);
    saveManager->SetBool(__S(3669), ::ProjectZ::InGame::Things::GameSettings::MuteInactive);
    saveManager->SetBool(__S(3670), ::ProjectZ::InGame::Things::GameSettings::HeartBeep);
    saveManager->SetBool(__S(3671), ::ProjectZ::InGame::Things::GameSettings::MutePowerups);
    saveManager->SetBool(__S(3672), ::ProjectZ::InGame::Things::GameSettings::MuteAchievement);
    saveManager->SetFloat(__S(3673), ::ProjectZ::InGame::Things::GameSettings::DeadZone);
    saveManager->SetString(__S(657), ::ProjectZ::InGame::Things::GameSettings::Controller);
    saveManager->SetBool(__S(3674), ::ProjectZ::InGame::Things::GameSettings::TriggersScale);
    saveManager->SetBool(__S(3675), ::ProjectZ::InGame::Things::GameSettings::SixButtons);
    saveManager->SetBool(__S(3676), ::ProjectZ::InGame::Things::GameSettings::SwapButtons);
    saveManager->SetBool(__S(3677), ::ProjectZ::InGame::Things::GameSettings::OldMovement);
    saveManager->SetBool(__S(3678), ::ProjectZ::InGame::Things::GameSettings::DigitalAnalog);
    ::ProjectZ::InGame::Controls::ControlHandler::SaveButtonMaps(saveManager);
    saveManager->SetInt(__S(3679), ::ProjectZ::InGame::Things::GameSettings::TouchGridSize);
    saveManager->SetInt(__S(3680), ::ProjectZ::InGame::Things::GameSettings::TouchControls);
    saveManager->SetInt(__S(3681), ::ProjectZ::InGame::Things::GameSettings::TouchMovement);
    saveManager->SetInt(__S(3682), ::ProjectZ::InGame::Things::GameSettings::TouchOpacity);
    saveManager->SetInt(__S(3683), ::ProjectZ::InGame::Things::GameSettings::ShadowOpacity);
    saveManager->SetInt(__S(3684), ::ProjectZ::InGame::Things::GameSettings::TouchScaling);
    saveManager->SetBool(__S(3685), ::ProjectZ::InGame::Things::GameSettings::TouchSticks);
    for (::System::Collections::Generic::KeyValuePair<::System::String*, ::Microsoft::Xna::Framework::Vector2> entry : ::System::iter(*(::ProjectZ::InGame::Things::GameSettings::TouchLayout)))
    {
        saveManager->SetFloat(::System::String::Concat(::System::String::Concat(__S(3686), (entry).get_Key()), __S(623)), ((entry).get_Value()).X);
        saveManager->SetFloat(::System::String::Concat(::System::String::Concat(__S(3686), (entry).get_Key()), __S(624)), ((entry).get_Value()).Y);
    }
    saveManager->SetInt(__S(3687), ::ProjectZ::InGame::Things::GameSettings::EnemyBonusHP);
    saveManager->SetInt(__S(3688), ::ProjectZ::InGame::Things::GameSettings::DamageFactor);
    saveManager->SetInt(__S(3689), ::ProjectZ::InGame::Things::GameSettings::DmgCooldown);
    saveManager->SetFloat(__S(3690), ::ProjectZ::InGame::Things::GameSettings::MoveSpeedAdded);
    saveManager->SetBool(__S(3691), ::ProjectZ::InGame::Things::GameSettings::NoHeartDrops);
    saveManager->SetBool(__S(3692), ::ProjectZ::InGame::Things::GameSettings::NoDamageLaunch);
    saveManager->SetBool(__S(3693), ::ProjectZ::InGame::Things::GameSettings::MirrorReflects);
    saveManager->SetBool(__S(3694), ::ProjectZ::InGame::Things::GameSettings::SwGrabNormal);
    saveManager->SetBool(__S(3695), ::ProjectZ::InGame::Things::GameSettings::SwGrabWorldItem);
    saveManager->SetBool(__S(3696), ::ProjectZ::InGame::Things::GameSettings::SwGrabFairy);
    saveManager->SetBool(__S(3697), ::ProjectZ::InGame::Things::GameSettings::SwGrabSmallKey);
    saveManager->SetBool(__S(3698), ::ProjectZ::InGame::Things::GameSettings::SwBoomerang);
    saveManager->SetBool(__S(3699), ::ProjectZ::InGame::Things::GameSettings::SwSmackBombs);
    saveManager->SetBool(__S(3700), ::ProjectZ::InGame::Things::GameSettings::SwMissileBlock);
    saveManager->SetBool(__S(3701), ::ProjectZ::InGame::Things::GameSettings::SwBreakPots);
    saveManager->SetBool(__S(3702), ::ProjectZ::InGame::Things::GameSettings::SwBeamShrubs);
    saveManager->SetBool(__S(3703), ::ProjectZ::InGame::Things::GameSettings::ChInvincibility);
    saveManager->SetBool(__S(3704), ::ProjectZ::InGame::Things::GameSettings::ChInfinRupees);
    saveManager->SetBool(__S(3705), ::ProjectZ::InGame::Things::GameSettings::ChInfinPowder);
    saveManager->SetBool(__S(3706), ::ProjectZ::InGame::Things::GameSettings::ChInfinBombs);
    saveManager->SetBool(__S(3707), ::ProjectZ::InGame::Things::GameSettings::ChInfinArrows);
    saveManager->SetBool(__S(3708), ::ProjectZ::InGame::Things::GameSettings::ChNoClipping);
    saveManager->SetBool(__S(3709), ::ProjectZ::InGame::Things::GameSettings::ChOneHitKills);
    saveManager->SetBool(__S(3710), ::ProjectZ::InGame::Things::GameSettings::ChGiveAllItems);
    saveManager->Save_s_i(::ProjectZ::InGame::SaveLoad::SettingsSaveLoad::get_SettingsFilePath(), ::ProjectZ::InGame::Things::Values::SaveRetries);
}

auto ::ProjectZ::InGame::SaveLoad::SettingsSaveLoad::get_SettingsFilePath() -> ::System::String* {
    return ::ProjectZ::InGame::SaveLoad::SaveManager::GetSettingsFile();
}

