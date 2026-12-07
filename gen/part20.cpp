// Generated. Do not edit.
#include "types_impl.h"
#include "cn_font.h"
#include <algorithm>
#include <cmath>
// ---- Cartridge.cs
auto ::GBSPlayer::Cartridge::Init() -> void {
    (this->SelectedRomBank = ((uint8_t)1));
    (this->Version = this->ROM->at(3));
    (this->TrackCount = this->ROM->at(4));
    (this->FirstSong = this->ROM->at(5));
    (this->LoadAddress = static_cast<uint16_t>(((static_cast<int32_t>(this->ROM->at(7)) << 8) | static_cast<int32_t>(this->ROM->at(6)))));
    (this->InitAddress = static_cast<uint16_t>(((static_cast<int32_t>(this->ROM->at(9)) << 8) | static_cast<int32_t>(this->ROM->at(8)))));
    (this->PlayAddress = static_cast<uint16_t>(((static_cast<int32_t>(this->ROM->at(11)) << 8) | static_cast<int32_t>(this->ROM->at(10)))));
    (this->StackPointer = static_cast<uint16_t>(((static_cast<int32_t>(this->ROM->at(13)) << 8) | static_cast<int32_t>(this->ROM->at(12)))));
    (this->TimeModulo = this->ROM->at(14));
    (this->TimeControl = this->ROM->at(15));
    ::System::Array<char16_t>* charArray = ::System::Array<char16_t>::New(32);
    {
        int32_t i = 0;
        for (; (i < 32); (i++))
        {
            (charArray->at(i) = static_cast<char16_t>(this->ROM->at((16 + i))));
        }
    }
    (this->Title = ::System::gc_new<::System::String>(charArray));
    {
        int32_t i = 0;
        for (; (i < 32); (i++))
        {
            (charArray->at(i) = static_cast<char16_t>(this->ROM->at((48 + i))));
        }
    }
    (this->Author = ::System::gc_new<::System::String>(charArray));
    {
        int32_t i = 0;
        for (; (i < 32); (i++))
        {
            (charArray->at(i) = static_cast<char16_t>(this->ROM->at((80 + i))));
        }
    }
    (this->Copyright = ::System::gc_new<::System::String>(charArray));
    (this->RomOffset = static_cast<uint16_t>((static_cast<int32_t>(this->LoadAddress) - 112)));
}

auto ::GBSPlayer::Cartridge::get_Item(int32_t index_) -> uint8_t {
    if ((index_ < 16384))
    {
        if (((index_ - static_cast<int32_t>(this->RomOffset)) >= 0))
        {
            return this->ROM->at((index_ - static_cast<int32_t>(this->RomOffset)));
        }
    }
    else
    {
        if ((index_ < 32768))
        {
            int32_t romIndex = (((static_cast<int32_t>(this->SelectedRomBank) * 16384) + (index_ - 16384)) - static_cast<int32_t>(this->RomOffset));
            if ((romIndex < this->ROM->get_Length()))
            {
                return this->ROM->at(romIndex);
            }
        }
    }
    return ((uint8_t)0);
}

void ::GBSPlayer::Cartridge::set_Item(int32_t index_, uint8_t value) {
    if ((index_ < 8192))
    {
    }
    else
    {
        if ((index_ < 16384))
        {
            (this->SelectedRomBank = value);
        }
        else
        {
            if ((index_ < 24576))
            {
            }
            else
            {
            }
        }
    }
}

// ---- Animation.cs
auto ::ProjectZ::InGame::GameObjects::Base::Animation::__ctor(::System::String* id) -> ::ProjectZ::InGame::GameObjects::Base::Animation* {
    this->Frames = ::System::Array<::ProjectZ::InGame::GameObjects::Base::Frame*>::New(0);
    this->AnimationLeft = 0;
    this->AnimationRight = 0;
    this->AnimationTop = 0;
    this->AnimationBottom = 0;
    this->AnimationWidth = 0;
    this->AnimationHeight = 0;
    (this->Id = id->ToLower());
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Base::Frame::get_FrameTime() -> int32_t {
    return static_cast<int32_t>(::System::Math::Round(static_cast<double>((static_cast<float>((this->get_FrameTimeFps() * 1000)) / 60.0f))));
}

void ::ProjectZ::InGame::GameObjects::Base::Frame::set_FrameTime(int32_t value) {
    ([&]() { auto __v = static_cast<int32_t>(::System::Math::Round(static_cast<double>((static_cast<float>((value * 60)) / 1000.0f)))); this->set_FrameTimeFps(__v); return __v; }());
}

// ---- SheetAnimation.cs
auto ::ProjectZ::InGame::GameObjects::Base::SheetAnimation::__ctor(::System::String* id, int32_t loopCount, ::System::Array<::ProjectZ::InGame::GameObjects::Base::AFrame*>* frames) -> ::ProjectZ::InGame::GameObjects::Base::SheetAnimation* {
    this->Frames = ::System::Array<::ProjectZ::InGame::GameObjects::Base::AFrame*>::New(0);
    (this->Id = id);
    (this->LoopCount = loopCount);
    (this->Frames = frames);
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Base::AFrame::__ctor(int32_t frameTimeFps, ::System::Array<::ProjectZ::InGame::GameObjects::Base::ASprite*>* sprites) -> ::ProjectZ::InGame::GameObjects::Base::AFrame* {
    this->set_FrameTimeFps(frameTimeFps);
    (this->Sprites = sprites);
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Base::AFrame::get_FrameTime() -> int32_t {
    return static_cast<int32_t>(::System::Math::Round(static_cast<double>((static_cast<float>((this->get_FrameTimeFps() * 1000)) / 60.0f))));
}

void ::ProjectZ::InGame::GameObjects::Base::AFrame::set_FrameTime(int32_t value) {
    ([&]() { auto __v = static_cast<int32_t>(::System::Math::Round(static_cast<double>((static_cast<float>((value * 60)) / 1000.0f)))); this->set_FrameTimeFps(__v); return __v; }());
}

auto ::ProjectZ::InGame::GameObjects::Base::ASprite::__ctor(int32_t offsetX, int32_t offsetY, bool mirroredV, bool mirroredH) -> ::ProjectZ::InGame::GameObjects::Base::ASprite* {
    (this->Offset = ::Microsoft::Xna::Framework::Point(offsetX, offsetY));
    (this->MirroredV = mirroredV);
    (this->MirroredH = mirroredH);
    return this;
}

// ---- CRectangle.cs
auto ::ProjectZ::InGame::GameObjects::Base::CObjects::CRectangle::__ctor_Rectangle(::Microsoft::Xna::Framework::Rectangle rectangle) -> ::ProjectZ::InGame::GameObjects::Base::CObjects::CRectangle* {
    (this->Rectangle = ::ProjectZ::Base::RectangleF::op_Implicit(rectangle));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Base::CObjects::CRectangle::__ctor_RectangleF(::ProjectZ::Base::RectangleF rectangle) -> ::ProjectZ::InGame::GameObjects::Base::CObjects::CRectangle* {
    (this->Rectangle = rectangle);
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Base::CObjects::CRectangle::__ctor_CPosition_Rectangle_b(::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition* position, ::Microsoft::Xna::Framework::Rectangle offsetSize, bool moveZ) -> ::ProjectZ::InGame::GameObjects::Base::CObjects::CRectangle* {
    (this->OffsetSize = offsetSize);
    position->AddPositionListener(::System::TypeOf<::ProjectZ::InGame::GameObjects::Base::CObjects::CRectangle>(), ([&]() { auto __t1 = this; return ::System::Delegate<void(::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition*)>::Method((intptr_t)6, __t1, [__t1](::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition* __a0) -> void { __t1->UpdateRectangle(__a0); }); }()));
    this->UpdateRectangle(position);
    (this->MoveZ = moveZ);
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Base::CObjects::CRectangle::UpdateRectangle(::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition* position) -> void {
    (this->Rectangle = ::ProjectZ::Base::RectangleF((position->get_X() + static_cast<float>((this->OffsetSize).X)), ((position->get_Y() + static_cast<float>((this->OffsetSize).Y)) + (this->MoveZ ? (-position->Z) : 0.0f)), static_cast<float>((this->OffsetSize).Width), static_cast<float>((this->OffsetSize).Height)));
}

// ---- AiStunnedState.cs
auto ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiStunnedState::__ctor(::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent* bodyComponent, ::ProjectZ::InGame::GameObjects::Base::Components::AiComponent* aiComponent, ::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent* animationComponent, int32_t stunTime, int32_t shakeTime) -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiStunnedState* {
    this->ShakeOffset = 2.0f;
    this->SilentStateChange = true;
    this->StunKnockbackSpeed = 4.0f;
    this->Active = false;
    (this->_aiComponent = aiComponent);
    (this->_animationComponent = animationComponent);
    (this->_aiComponent->StunnedState = this);
    (this->_shakeTime = shakeTime);
    (this->_body = bodyComponent);
    (this->_spriteOffsetX = (animationComponent->SpriteOffset).X);
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateStunned = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0();
    stateStunned->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((this->_stunCountdown = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown>())->__ctor(stunTime, static_cast<::System::Delegate<void(double)>*>(nullptr), ::System::Delegate<void()>::New({static_cast<::System::Object*>(this)}, [=, this]() -> void
        {
            this->_aiComponent->ChangeState(__S(697), false);
            return;
        }), true))));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateShake = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0();
    stateShake->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((this->_shakeCountdown = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown>())->__ctor(this->_shakeTime, ([&]() { auto __t1 = this; return ::System::Delegate<void(double)>::Method((intptr_t)22, __t1, [__t1](double __a0) -> void { __t1->ShakeTick(__a0); }); }()), ([&]() { auto __t2 = this; return ::System::Delegate<void()>::Method((intptr_t)23, __t2, [__t2]() -> void { __t2->ShakeEnd(); }); }()), true))));
    aiComponent->States->Add(__S(698), stateStunned);
    aiComponent->States->Add(__S(697), stateShake);
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiStunnedState::StartStun() -> void {
    (this->Active = true);
    if ((!::System::String::op_Equality(this->_aiComponent->CurrentStateId, __S(698)) && !::System::String::op_Equality(this->_aiComponent->CurrentStateId, __S(697))))
    {
        (this->_oldState = this->_aiComponent->CurrentStateId);
        (this->_spriteOffsetX = (this->_animationComponent->SpriteOffset).X);
        if ((static_cast<::System::Object*>(this->_body) != static_cast<::System::Object*>(nullptr)))
        {
            (this->_defaultBodyBox = this->_body->BodyBox);
            (this->_hasBodyState = true);
        }
    }
    ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(682), true, 1.0f, 0.0f, false, 0.0f);
    this->_aiComponent->ChangeState(__S(698), false);
    { auto __t1 = this->OnStun; if (__t1 != nullptr) { __t1->Invoke(); } };
}

auto ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiStunnedState::IsStunned() -> bool {
    return (::System::String::op_Equality(this->_aiComponent->CurrentStateId, __S(698)) || ::System::String::op_Equality(this->_aiComponent->CurrentStateId, __S(697)));
}

auto ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiStunnedState::ResetStun() -> void {
    if ((!this->IsStunned()))
    {
        return;
    }
    if (::System::String::op_Equality(this->_aiComponent->CurrentStateId, __S(697)))
    {
        this->_shakeCountdown->Stop();
        ((this->_animationComponent->SpriteOffset).X = this->_spriteOffsetX);
        this->_animationComponent->UpdateSprite();
        this->_aiComponent->ChangeState(__S(698), true);
    }
    this->_stunCountdown->Restart();
    (this->Active = true);
}

auto ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiStunnedState::PauseStun() -> void {
    if (::System::String::op_Equality(this->_aiComponent->CurrentStateId, __S(698)))
    {
        this->_stunCountdown->Stop();
    }
    else
    {
        if (::System::String::op_Equality(this->_aiComponent->CurrentStateId, __S(697)))
        {
            this->_shakeCountdown->Stop();
        }
    }
}

auto ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiStunnedState::ResumeStun() -> void {
    if (::System::String::op_Equality(this->_aiComponent->CurrentStateId, __S(698)))
    {
        this->_stunCountdown->Start();
    }
    else
    {
        if (::System::String::op_Equality(this->_aiComponent->CurrentStateId, __S(697)))
        {
            this->_shakeCountdown->Start();
        }
    }
}

auto ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiStunnedState::ShakeTick(double counter) -> void {
    ((this->_animationComponent->SpriteOffset).X = (this->_spriteOffsetX + (this->ShakeOffset * ::System::MathF::Sin((3.1415927f * (((static_cast<float>(this->_shakeTime) - static_cast<float>(counter)) / 1000.0f) * 15.0f))))));
    this->_animationComponent->UpdateSprite();
}

auto ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiStunnedState::ShakeEnd() -> void {
    (this->Active = false);
    ((this->_animationComponent->SpriteOffset).X = this->_spriteOffsetX);
    this->_aiComponent->ChangeState((!::System::String::op_Equality(this->ReturnState, static_cast<::System::String*>(nullptr)) ? this->ReturnState : this->_oldState), this->SilentStateChange);
    { auto __t1 = this->OnStunRelease; if (__t1 != nullptr) { __t1->Invoke(); } };
}

auto ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiStunnedState::EndStun() -> void {
    (this->Active = false);
    this->_stunCountdown->Stop();
    this->_shakeCountdown->Stop();
    ((this->_animationComponent->SpriteOffset).X = this->_spriteOffsetX);
    this->_animationComponent->UpdateSprite();
    { auto __t1 = this->OnStunRelease; if (__t1 != nullptr) { __t1->Invoke(); } };
    this->ResetBodyState();
}

auto ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiStunnedState::ResetBodyState() -> void {
    if (((static_cast<::System::Object*>(this->_body) == static_cast<::System::Object*>(nullptr)) || (!this->_hasBodyState)))
    {
        return;
    }
    (this->_body->BodyBox = this->_defaultBodyBox);
    (this->_body->Level = ::ProjectZ::InGame::Map::MapStates::GetLevel(this->_body->CurrentFieldState));
    (this->_hasBodyState = false);
}

auto ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiStunnedState::HitStun(::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent* body, ::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent* damageField, ::Microsoft::Xna::Framework::Vector2 direction) -> ::ProjectZ::InGame::Things::Values_HitCollision {
    if ((static_cast<::System::Object*>(body) != static_cast<::System::Object*>(nullptr)))
    {
        (body->VelocityTarget = ::Microsoft::Xna::Framework::Vector2::get_Zero());
        ((body->Velocity).X += ((direction).X * this->StunKnockbackSpeed));
        ((body->Velocity).Y += ((direction).Y * this->StunKnockbackSpeed));
    }
    if ((static_cast<::System::Object*>(damageField) != static_cast<::System::Object*>(nullptr)))
    {
        (damageField->IsActive = false);
    }
    this->_animationComponent->Animator->Pause();
    this->StartStun();
    return ::ProjectZ::InGame::Things::Values_HitCollision::Enemy;
}

// ---- BossAnglerBlob.cs
auto ::ProjectZ::InGame::GameObjects::Bosses::BossAnglerBlob::__ctor(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY) -> ::ProjectZ::InGame::GameObjects::Bosses::BossAnglerBlob* {
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>(posX), static_cast<float>(posY), 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(-2, -2, 5, 5));
    (this->_body = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent* { auto __t1 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent>())->__ctor(this->EntityPosition, -2, 1, 5, 2, 8); (__t1->CollisionTypes = ::ProjectZ::InGame::Things::Values_CollisionTypes::None); (__t1->DeepWaterOffset = -6); (__t1->IgnoresZ = true); (__t1->FieldRectangle = ::ProjectZ::Base::RectangleF::op_Implicit(map->GetField_i_i(posX, posY))); (__t1->FieldLocked = false); (__t1->SplashEffect = false); return __t1; }()));
    ((this->_body->VelocityTarget).Y = -0.65f);
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite* sprite = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_Texture2D_CPosition_Rectangle_Vector2(::ProjectZ::InGame::Graphics::Resources::SprNightmares, this->EntityPosition, ::Microsoft::Xna::Framework::Rectangle(37, 101, 5, 5), ::Microsoft::Xna::Framework::Vector2(-2.0f, -2.0f));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent>())->__ctor_UpdateTemplate(([&]() { auto __t2 = this; return ::System::Delegate<void()>::Method((intptr_t)36, __t2, [__t2]() -> void { __t2->Update(); }); }()))));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_body));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DrawCSpriteComponent>())->__ctor(sprite, ::ProjectZ::InGame::Things::Values::LayerPlayer)));
    this->Map->Objects->RegisterAlwaysAnimateObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossAnglerBlob::Update() -> void {
    (this->_counter += ::ProjectZ::Game1::DeltaTime);
    ((this->_body->VelocityTarget).X = (::System::MathF::Sin((this->_counter / 75.0f)) * 0.15f));
    if ((this->_init && (!::System::Obj_HasFlag(this->_body->CurrentFieldState, ::ProjectZ::InGame::Map::MapStates_FieldStates::DeepWater))))
    {
        this->Map->Objects->DeleteObjects->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
    }
    (this->_init = true);
}

// ---- BossFinalBossBat.cs
auto ::ProjectZ::InGame::GameObjects::Bosses::BossFinalBossBat::__ctor(::ProjectZ::InGame::Map::Map* map, ::ProjectZ::InGame::GameObjects::Bosses::BossFinalBoss* owner, int32_t posX, int32_t posY) -> ::ProjectZ::InGame::GameObjects::Bosses::BossFinalBossBat* {
    this->light_source = true;
    this->light_red = 255;
    this->light_grn = 200;
    this->light_blu = 100;
    this->light_bright = 0.95f;
    this->light_size = 70;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    ::System::String* modFile = ::System::IO::Path::Combine(::ProjectZ::InGame::Things::Values::get_PathLAHDMods(), __S(881));
    ::ProjectZ::InGame::Things::ModFile::Parse(modFile, static_cast<::System::Object*>(this));
    (this->Tags = ::ProjectZ::InGame::Things::Values_GameObjectTag::Enemy);
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>(posX), static_cast<float>(posY), 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(-8, -8, 16, 16));
    (this->_owner = owner);
    (this->_animator = ::ProjectZ::InGame::SaveLoad::AnimatorSaveLoad::LoadAnimator(__S(882), false));
    (this->_sprite = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_CPosition(this->EntityPosition));
    ::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent* animatorComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent>())->__ctor(this->_animator, this->_sprite, ::Microsoft::Xna::Framework::Vector2::get_Zero());
    (this->_body = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent* { auto __t1 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent>())->__ctor(this->EntityPosition, -5, -4, 10, 8, 8); (__t1->IgnoresZ = true); (__t1->IgnoreHoles = true); (__t1->CollisionTypes = ::ProjectZ::InGame::Things::Values_CollisionTypes::None); return __t1; }()));
    (this->_aiComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AiComponent>())->__ctor());
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateIdle = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t2 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0(); (__t2->Init = ([&]() { auto __t3 = this; return ::System::Delegate<void()>::Method((intptr_t)211, __t3, [__t3]() -> void { __t3->InitIdle(); }); }())); return __t2; }());
    stateIdle->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown>())->__ctor(400, static_cast<::System::Delegate<void(double)>*>(nullptr), ::System::Delegate<void()>::New({static_cast<::System::Object*>(this)}, [=, this]() -> void
        {
            this->_aiComponent->ChangeState(__S(883), false);
            return;
        }), true)));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateFire = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t4 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0(); (__t4->Init = ([&]() { auto __t5 = this; return ::System::Delegate<void()>::Method((intptr_t)212, __t5, [__t5]() -> void { __t5->InitFire(); }); }())); return __t4; }());
    stateFire->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown>())->__ctor(400, static_cast<::System::Delegate<void(double)>*>(nullptr), ::System::Delegate<void()>::New({static_cast<::System::Object*>(this)}, [=, this]() -> void
        {
            this->_aiComponent->ChangeState(__S(884), false);
            return;
        }), true)));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateBat = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t6 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0(); (__t6->Init = ([&]() { auto __t7 = this; return ::System::Delegate<void()>::Method((intptr_t)213, __t7, [__t7]() -> void { __t7->InitBat(); }); }())); return __t6; }());
    stateBat->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown>())->__ctor(550, static_cast<::System::Delegate<void(double)>*>(nullptr), ::System::Delegate<void()>::New({static_cast<::System::Object*>(this)}, [=, this]() -> void
        {
            this->_aiComponent->ChangeState(__S(885), false);
            return;
        }), true)));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateFlying = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t8 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0(); (__t8->Init = ([&]() { auto __t9 = this; return ::System::Delegate<void()>::Method((intptr_t)214, __t9, [__t9]() -> void { __t9->InitFlying(); }); }())); return __t8; }());
    stateFlying->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown>())->__ctor(2000, ([&]() { auto __t10 = this; return ::System::Delegate<void(double)>::Method((intptr_t)215, __t10, [__t10](double __a0) -> void { __t10->FadeOut(__a0); }); }()), ([&]() { auto __t11 = this; return ::System::Delegate<void()>::Method((intptr_t)216, __t11, [__t11]() -> void { __t11->Despawn(); }); }()), true)));
    this->_aiComponent->States->Add(__S(96), stateIdle);
    this->_aiComponent->States->Add(__S(883), stateFire);
    this->_aiComponent->States->Add(__S(884), stateBat);
    this->_aiComponent->States->Add(__S(885), stateFlying);
    this->_aiComponent->ChangeState(__S(96), false);
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* damageCollider = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, -5.0f, -4.0f, 0.0f, 10.0f, 8.0f, 8.0f, false);
    ([&]() { auto __t12 = ::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent::Index; auto __t13 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent* { auto __t14 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent>())->__ctor(damageCollider, ::ProjectZ::InGame::Things::HitType::Enemy, 2); (__t14->OnDamagedPlayer = ([&]() { auto __t15 = this; return ::System::Delegate<void()>::Method((intptr_t)217, __t15, [__t15]() -> void { __t15->OnDamagedPlayer(); }); }())); return __t14; }())); this->AddComponent(__t12, __t13); }());
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::AiComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_aiComponent));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_body));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent>())->__ctor_UpdateTemplate(([&]() { auto __t16 = this; return ::System::Delegate<void()>::Method((intptr_t)218, __t16, [__t16]() -> void { __t16->Update(); }); }()))));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BaseAnimationComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(animatorComponent));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DrawCSpriteComponent>())->__ctor(this->_sprite, ::ProjectZ::InGame::Things::Values::LayerTop)));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::LightDrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::LightDrawComponent>())->__ctor_DrawTemplate(([&]() { auto __t17 = this; return ::System::Delegate<void(::Microsoft::Xna::Framework::Graphics::SpriteBatch*)>::Method((intptr_t)219, __t17, [__t17](::Microsoft::Xna::Framework::Graphics::SpriteBatch* __a0) -> void { __t17->DrawLight(__a0); }); }()))));
    this->Map->Objects->RegisterAlwaysAnimateObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossFinalBossBat::OnDamagedPlayer() -> void {
    (this->_owner->DealtPlayerDamage = true);
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossFinalBossBat::Update() -> void {
    (this->_sprite->SpriteShader = ((::System::fmod_(::ProjectZ::Game1::TotalGameTime, 132.0) < 66.0) ? ::ProjectZ::InGame::Graphics::Resources::DamageSpriteShader0 : static_cast<::ProjectZ::InGame::Graphics::SpriteShader*>(nullptr)));
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossFinalBossBat::InitIdle() -> void {
    this->_animator->Play_s(__S(96));
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossFinalBossBat::InitFire() -> void {
    this->_animator->Play_s(__S(883));
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossFinalBossBat::InitBat() -> void {
    this->_animator->Play_s(__S(884));
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossFinalBossBat::InitFlying() -> void {
    ::Microsoft::Xna::Framework::Vector2 playerDirection = (::ProjectZ::InGame::Map::MapManager::ObjLink->get_Position() - this->EntityPosition->get_Position());
    if ((playerDirection != ::Microsoft::Xna::Framework::Vector2::get_Zero()))
    {
        (playerDirection).Normalize();
    }
    (this->_body->VelocityTarget = (playerDirection * 1.75f));
    ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(886), true, 1.0f, 0.0f, false, 0.0f);
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossFinalBossBat::FadeOut(double time_) -> void {
    float percentage = ::Microsoft::Xna::Framework::MathHelper::Clamp((static_cast<float>(time_) / 75.0f), 0.0f, 1.0f);
    (this->_sprite->Color = (::Microsoft::Xna::Framework::Color::get_White() * percentage));
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossFinalBossBat::Despawn() -> void {
    this->Map->Objects->DeleteObjects->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossFinalBossBat::DrawLight(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch) -> void {
    if ((this->light_source && ::ProjectZ::InGame::Things::GameSettings::ObjectLights))
    {
        ::Microsoft::Xna::Framework::Color _lightColor = ::Microsoft::Xna::Framework::Color(this->light_red, this->light_grn, this->light_blu);
        ::Microsoft::Xna::Framework::Rectangle _lightRectangle = ::Microsoft::Xna::Framework::Rectangle((static_cast<int32_t>(this->EntityPosition->get_X()) - (this->light_size / 2)), (static_cast<int32_t>(this->EntityPosition->get_Y()) - (this->light_size / 2)), this->light_size, this->light_size);
        spriteBatch->Draw(::ProjectZ::InGame::Graphics::Resources::SprLight, _lightRectangle, (_lightColor * this->light_bright));
    }
}

// ---- BossMoldormTail.cs
auto ::ProjectZ::InGame::GameObjects::Bosses::BossMoldormTail::__ctor(::ProjectZ::InGame::Map::Map* map, ::ProjectZ::InGame::GameObjects::Bosses::BossMoldorm* nightmare) -> ::ProjectZ::InGame::GameObjects::Bosses::BossMoldormTail* {
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->Tags = ::ProjectZ::InGame::Things::Values_GameObjectTag::Enemy);
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(nightmare->EntityPosition->get_X(), nightmare->EntityPosition->get_Y(), 0.0f));
    ::ProjectZ::InGame::GameObjects::Base::Animator* animator = ::ProjectZ::InGame::SaveLoad::AnimatorSaveLoad::LoadAnimator(__S(962), false);
    animator->Play_s(__S(96));
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite* sprite = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_CPosition(this->EntityPosition);
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* hittableBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f(this->EntityPosition, -6.0f, -6.0f, 12.0f, 12.0f, 8.0f);
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent>())->__ctor(hittableBox, ([&]() { auto __t1 = nightmare; return ::System::Delegate<::ProjectZ::InGame::Things::Values_HitCollision(::ProjectZ::InGame::GameObjects::Base::GameObject*, ::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::Things::HitType, int32_t, bool)>::Method((intptr_t)342, __t1, [__t1](::ProjectZ::InGame::GameObjects::Base::GameObject* __a0, ::Microsoft::Xna::Framework::Vector2 __a1, ::ProjectZ::InGame::Things::HitType __a2, int32_t __a3, bool __a4) -> ::ProjectZ::InGame::Things::Values_HitCollision { return __t1->OnHitTail(__a0, __a1, __a2, __a3, __a4); }); }()))));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BaseAnimationComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent>())->__ctor(animator, sprite, ::Microsoft::Xna::Framework::Vector2(-8.0f, -8.0f))));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DrawCSpriteComponent>())->__ctor(sprite, ::ProjectZ::InGame::Things::Values::LayerBottom)));
    ([&]() { auto __t2 = ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent::Index; auto __t3 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent* { auto __t5 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent>())->__ctor_CBox_PushableTemplate((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f(this->EntityPosition, -6.0f, -6.0f, 12.0f, 12.0f, 8.0f), ([&]() { auto __t4 = this; return ::System::Delegate<bool(::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType)>::Method((intptr_t)343, __t4, [__t4](::Microsoft::Xna::Framework::Vector2 __a0, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType __a1) -> bool { return __t4->OnPush(__a0, __a1); }); }())); (__t5->RepelMultiplier = 2.15f); return __t5; }())); this->AddComponent(__t2, __t3); }());
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossMoldormTail::OnPush(::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType type) -> bool {
    return true;
}

// ---- BossSlimeEyeHalf.cs
auto ::ProjectZ::InGame::GameObjects::Bosses::BossSlimeEyeHalf::__ctor(::ProjectZ::InGame::Map::Map* map, ::Microsoft::Xna::Framework::Vector2 position, ::System::String* animationName, ::System::String* saveKey) -> ::ProjectZ::InGame::GameObjects::Bosses::BossSlimeEyeHalf* {
    this->_lives = ::ProjectZ::InGame::GameObjects::EnemyLives::SlimeEyeHalf;
    this->_jumpHeight = 100;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->Tags = ::ProjectZ::InGame::Things::Values_GameObjectTag::Enemy);
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f((position).X, (position).Y, 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(-16, -32, 32, 32));
    (this->_saveKey = saveKey);
    (this->_halfKey = ::System::String::Concat(this->_saveKey, __S(1003)));
    ::ProjectZ::Game1::GameManager->SaveManager->SetString(this->_halfKey, __S(7));
    (this->_animator = ::ProjectZ::InGame::SaveLoad::AnimatorSaveLoad::LoadAnimator(__S(994), false));
    this->_animator->Play_s(animationName);
    (this->_sprite = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_CPosition(this->EntityPosition));
    ::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent* animationComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent>())->__ctor(this->_animator, this->_sprite, ::Microsoft::Xna::Framework::Vector2::get_Zero());
    (this->_fieldRectangle = map->GetField_i_i_i(static_cast<int32_t>((position).X), static_cast<int32_t>((position).Y), 16));
    (this->_body = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent* { auto __t1 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent>())->__ctor(this->EntityPosition, -12, -24, 24, 22, 8); (__t1->FieldRectangle = ::ProjectZ::Base::RectangleF::op_Implicit(map->GetField_f_f((position).X, (position).Y))); (__t1->FieldLocked = false); (__t1->Bounciness = 0.25f); (__t1->Gravity = -0.15f); (__t1->Drag = 0.85f); (__t1->DragAir = 0.98f); (__t1->IgnoreHeight = true); return __t1; }()));
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* hittableRectangle = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, -14.0f, -24.0f, 0.0f, 28.0f, 22.0f, 8.0f, true);
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* damageCollider = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f(this->EntityPosition, -14.0f, -24.0f, 28.0f, 22.0f, 8.0f);
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateInit = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0();
    stateInit->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown>())->__ctor(50, static_cast<::System::Delegate<void(double)>*>(nullptr), ([&]() { auto __t2 = this; return ::System::Delegate<void()>::Method((intptr_t)387, __t2, [__t2]() -> void { __t2->InitJump(); }); }()), true)));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateWaiting = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t3 = this; return ::System::Delegate<void()>::Method((intptr_t)388, __t3, [__t3]() -> void { __t3->UpdateWaiting(); }); }()));
    stateWaiting->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerRandomTime>())->__ctor(([&]() { auto __t4 = this; return ::System::Delegate<void()>::Method((intptr_t)389, __t4, [__t4]() -> void { __t4->ToJumping(); }); }()), 750, 1250)));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateJumping = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t5 = this; return ::System::Delegate<void()>::Method((intptr_t)390, __t5, [__t5]() -> void { __t5->UpdateJumping(); }); }()));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateHighJumping = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0();
    stateHighJumping->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown>())->__ctor(300, ([&]() { auto __t6 = this; return ::System::Delegate<void(double)>::Method((intptr_t)391, __t6, [__t6](double __a0) -> void { __t6->UpdateHighJump(__a0); }); }()), ::System::Delegate<void()>::New({static_cast<::System::Object*>(this)}, [=, this]() -> void
        {
            this->UpdateHighJump(0.0);
            return;
        }), true)));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateHighJumpingWait = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0();
    stateHighJumpingWait->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerRandomTime>())->__ctor(([&]() { auto __t7 = this; return ::System::Delegate<void()>::Method((intptr_t)392, __t7, [__t7]() -> void { __t7->EndHighjump(); }); }()), 500, 1000)));
    (this->_aiComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AiComponent>())->__ctor());
    this->_aiComponent->States->Add(__S(755), stateInit);
    this->_aiComponent->States->Add(__S(708), stateWaiting);
    this->_aiComponent->States->Add(__S(940), stateJumping);
    this->_aiComponent->States->Add(__S(1004), stateHighJumping);
    this->_aiComponent->States->Add(__S(1005), stateHighJumpingWait);
    (this->_damageState = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiDamageState* { auto __t8 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiDamageState>())->__ctor(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this), this->_body, this->_aiComponent, this->_sprite, this->_lives, 0, false, true, 396); (__t8->BossHitSound = true); return __t8; }()));
    this->_damageState->AddBossDamageState(([&]() { auto __t9 = this; return ::System::Delegate<void()>::Method((intptr_t)393, __t9, [__t9]() -> void { __t9->OnDeath(); }); }()));
    this->_aiComponent->ChangeState(__S(755), false);
    (this->_pushableComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent>())->__ctor_CBox_PushableTemplate(this->_body->BodyBox, ([&]() { auto __t10 = this; return ::System::Delegate<bool(::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType)>::Method((intptr_t)394, __t10, [__t10](::Microsoft::Xna::Framework::Vector2 __a0, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType __a1) -> bool { return __t10->OnPush(__a0, __a1); }); }())));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_pushableComponent));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::AiComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_aiComponent));
    ([&]() { auto __t11 = ::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent::Index; auto __t12 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_damageComponent = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent* { auto __t13 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent>())->__ctor(damageCollider, ::ProjectZ::InGame::Things::HitType::Enemy, 4); (__t13->OnDamagedPlayer = ([&]() { auto __t14 = this; return ::System::Delegate<void()>::Method((intptr_t)395, __t14, [__t14]() -> void { __t14->OnDamagedPlayer(); }); }())); return __t13; }()))); this->AddComponent(__t11, __t12); }());
    ([&]() { auto __t15 = ::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent::Index; auto __t16 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_hitComponent = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent* { auto __t18 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent>())->__ctor(hittableRectangle, ([&]() { auto __t17 = this; return ::System::Delegate<::ProjectZ::InGame::Things::Values_HitCollision(::ProjectZ::InGame::GameObjects::Base::GameObject*, ::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::Things::HitType, int32_t, bool)>::Method((intptr_t)396, __t17, [__t17](::ProjectZ::InGame::GameObjects::Base::GameObject* __a0, ::Microsoft::Xna::Framework::Vector2 __a1, ::ProjectZ::InGame::Things::HitType __a2, int32_t __a3, bool __a4) -> ::ProjectZ::InGame::Things::Values_HitCollision { return __t17->OnHit(__a0, __a1, __a2, __a3, __a4); }); }())); (__t18->MagicRodMultiplier = true); return __t18; }()))); this->AddComponent(__t15, __t16); }());
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_body));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BaseAnimationComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(animationComponent));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawComponent>())->__ctor_BodyComponent_CSprite_i(this->_body, this->_sprite, ::ProjectZ::InGame::Things::Values::LayerPlayer)));
    ([&]() { auto __t19 = ::ProjectZ::InGame::GameObjects::Base::Components::DrawShadowComponent::Index; auto __t20 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_shadowComponent = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawShadowComponent* { auto __t21 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawShadowComponent>())->__ctor(this->_body, this->_sprite); (__t21->ShadowWidth = 26); (__t21->ShadowHeight = 8); (__t21->OffsetY = -2); (__t21->Height = ::System::Nullable<float>((float)((this->Map->ShadowHeight * 1.25f)))); return __t21; }()))); this->AddComponent(__t19, __t20); }());
    this->_damageState->SetDamageState(true);
    (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Things::ObjSpriteShadow>())->__ctor_Map_GameObject_i_s(map, static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this), ::ProjectZ::InGame::Things::Values::LayerPlayer, __S(839));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossSlimeEyeHalf::OnDamagedPlayer() -> void {
    if ((!::System::String::IsNullOrEmpty(this->_saveKey)))
    {
        ::ProjectZ::Game1::GameManager->SaveManager->SetString(::System::String::Concat(this->_saveKey, __S(993)), __S(73));
    }
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossSlimeEyeHalf::InitJump() -> void {
    this->_aiComponent->ChangeState(__S(940), false);
    ::Microsoft::Xna::Framework::Vector2 direction = (this->EntityPosition->get_Position() - ::ProjectZ::InGame::Map::MapManager::ObjLink->get_Position());
    if ((direction != ::Microsoft::Xna::Framework::Vector2::get_Zero()))
    {
        (direction).Normalize();
    }
    (this->_body->Velocity = ::Microsoft::Xna::Framework::Vector3((direction * 1.5f), 2.5f));
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossSlimeEyeHalf::UpdateWaiting() -> void {
    if ((this->_wasHit && ((this->_body->Velocity).Length() < 0.25f)))
    {
        this->ToHighjump();
    }
    this->UpdateAnimation();
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossSlimeEyeHalf::ToJumping() -> void {
    if (this->_wasHit)
    {
        return;
    }
    this->_aiComponent->ChangeState(__S(940), false);
    ::Microsoft::Xna::Framework::Vector2 direction = (::ProjectZ::InGame::Map::MapManager::ObjLink->get_Position() - this->EntityPosition->get_Position());
    float radius = float{};
    bool toPlayer = false;
    if (((::ProjectZ::Game1::RandomNumber->Next(0, 4) < 3) && (!this->_doubleJump)))
    {
        (radius = (((static_cast<float>(::ProjectZ::Game1::RandomNumber->Next(0, 100)) / 100.0f) * 3.1415927f) * 2.0f));
    }
    else
    {
        (toPlayer = true);
        (this->_doubleJump = false);
        (radius = ::System::MathF::Atan2((direction).Y, (direction).X));
    }
    (this->_doubleJump = (::ProjectZ::Game1::RandomNumber->Next(0, 2) == 0));
    float speed = (static_cast<float>(::ProjectZ::Game1::RandomNumber->Next((toPlayer ? 100 : 150), (toPlayer ? 200 : 250))) / 100.0f);
    ::Microsoft::Xna::Framework::Vector2 jumpDirection = (::Microsoft::Xna::Framework::Vector2(::System::MathF::Cos(radius), ::System::MathF::Sin(radius)) * speed);
    (this->_body->Velocity = ::Microsoft::Xna::Framework::Vector3((jumpDirection).X, (jumpDirection).Y, 2.0f));
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossSlimeEyeHalf::UpdateJumping() -> void {
    (this->_sprite->Color = (::Microsoft::Xna::Framework::Color::get_White() * ::System::MathF::Min(((static_cast<float>(this->_jumpHeight) - this->EntityPosition->Z) / 15.0f), 1.0f)));
    if (this->_body->IsGrounded)
    {
        (this->_body->Velocity = ::Microsoft::Xna::Framework::Vector3::get_Zero());
        this->_aiComponent->ChangeState(__S(708), false);
        (this->_pushableComponent->IsActive = true);
        if (this->_highJump)
        {
            (this->_wasHit = false);
            (this->_highJump = false);
            ::ProjectZ::InGame::Map::MapManager::ObjLink->GroundStun(1250);
            ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(1006), true, 1.0f, 0.0f, false, 0.0f);
            if (::ProjectZ::InGame::Things::GameSettings::ScreenShake)
            {
                ::ProjectZ::Game1::GameManager->ShakeScreen(500, 0.0f, 2.0f, 0.0f, 12.5f, 1, 1);
            }
        }
    }
    this->UpdateAnimation();
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossSlimeEyeHalf::ToHighjump() -> void {
    this->_aiComponent->ChangeState(__S(1004), false);
    (this->_body->Velocity = ::Microsoft::Xna::Framework::Vector3::get_Zero());
    (this->_body->IgnoresZ = true);
    (this->_highJump = true);
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossSlimeEyeHalf::UpdateHighJump(double time_) -> void {
    (this->EntityPosition->Z = ((1.0f - ::System::MathF::Sin((((static_cast<float>(time_) / 300.0f) * 3.1415927f) / 2.0f))) * static_cast<float>(this->_jumpHeight)));
    (this->_sprite->Color = (::Microsoft::Xna::Framework::Color::get_White() * ::System::MathF::Min((static_cast<float>(time_) / 50.0f), 1.0f)));
    (this->_shadowComponent->Transparency = ::System::MathF::Min((static_cast<float>(time_) / 50.0f), 1.0f));
    if ((time_ == 0.0))
    {
        this->_aiComponent->ChangeState(__S(1005), false);
    }
    this->UpdateAnimation();
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossSlimeEyeHalf::EndHighjump() -> void {
    this->_aiComponent->ChangeState(__S(940), false);
    ::Microsoft::Xna::Framework::Vector2 newPosition = ::ProjectZ::InGame::Map::MapManager::ObjLink->get_Position();
    ((newPosition).X = ::Microsoft::Xna::Framework::MathHelper::Clamp((newPosition).X, (static_cast<float>((this->_fieldRectangle).X) + (this->_body->get_Width() / 2.0f)), (static_cast<float>((this->_fieldRectangle).get_Right()) - (this->_body->get_Width() / 2.0f))));
    ((newPosition).Y = ::Microsoft::Xna::Framework::MathHelper::Clamp(((newPosition).Y + 8.0f), (static_cast<float>((this->_fieldRectangle).Y) - this->_body->get_OffsetY()), ((static_cast<float>((this->_fieldRectangle).get_Bottom()) - this->_body->get_OffsetY()) - this->_body->get_Height())));
    this->EntityPosition->Set_Vector2(newPosition);
    ((this->_body->Velocity).Z = 0.0f);
    (this->_body->IgnoresZ = false);
    (this->_shadowComponent->Transparency = 1.0f);
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossSlimeEyeHalf::UpdateAnimation() -> void {
    this->_animator->Play_s((this->_body->IsGrounded ? __S(1007) : __S(1008)));
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossSlimeEyeHalf::OnDeath() -> void {
    if ((!::System::String::IsNullOrEmpty(this->_saveKey)))
    {
        ::System::String* key = ::ProjectZ::Game1::GameManager->SaveManager->GetString_s(this->_halfKey);
        if (!::System::String::op_Equality(key, __S(73)))
        {
            ::ProjectZ::Game1::GameManager->SaveManager->SetString(this->_halfKey, __S(73));
        }
        else
        {
            ::ProjectZ::Game1::GameManager->SaveManager->SetString(this->_saveKey, __S(73));
            ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(717), true, 1.0f, 0.0f, false, 0.0f);
            ::ProjectZ::Game1::AudioManager->StopAllMusic(20);
            this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Things::ObjItem>())->__ctor_Map_i_i_s_s_s_s_b(this->Map, (static_cast<int32_t>(this->EntityPosition->get_X()) - 8), (static_cast<int32_t>(this->EntityPosition->get_Y()) - 24), __S(691), __S(1009), __S(438), static_cast<::System::String*>(nullptr), false)));
            if (!::System::String::op_Equality(::ProjectZ::Game1::GameManager->SaveManager->GetString_s_s(::System::String::Concat(this->_saveKey, __S(993)), __S(7)), __S(73)))
            {
                ::ProjectZ::InGame::SaveLoad::AchievementManager::Earn(37, true);
            }
        }
    }
    this->Map->Objects->DeleteObjects->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossSlimeEyeHalf::OnHit(::ProjectZ::InGame::GameObjects::Base::GameObject* gameObject, ::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::Things::HitType hitType, int32_t damage, bool pieceOfPower) -> ::ProjectZ::InGame::Things::Values_HitCollision {
    if ((((hitType & ::ProjectZ::InGame::Things::HitType::Sword) == static_cast<::ProjectZ::InGame::Things::HitType>(0)) || this->_damageState->IsInDamageState()))
    {
        return ::ProjectZ::InGame::Things::Values_HitCollision::None;
    }
    this->_damageState->OnHit(gameObject, direction, hitType, damage, pieceOfPower);
    ((this->_body->Velocity).X = ((direction).X * 5.0f));
    ((this->_body->Velocity).Y = ((direction).Y * 5.0f));
    (this->_wasHit = true);
    if ((this->_damageState->CurrentLives <= 0))
    {
        (this->_hitComponent->IsActive = false);
        (this->_pushableComponent->IsActive = false);
        (this->_damageComponent->IsActive = false);
    }
    return ::ProjectZ::InGame::Things::Values_HitCollision::Enemy;
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossSlimeEyeHalf::OnPush(::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType type) -> bool {
    if ((type != ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType::Impact))
    {
        return false;
    }
    (this->_wasHit = true);
    ((this->_body->Velocity).X = ((direction).X * 1.5f));
    ((this->_body->Velocity).Y = ((direction).Y * 1.5f));
    return true;
}

// ---- ObjDungeonSixEntry.cs
auto ::ProjectZ::InGame::GameObjects::Dungeon::ObjDungeonSixEntry::__ctor_0() -> ::ProjectZ::InGame::GameObjects::Dungeon::ObjDungeonSixEntry* {
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_s(__S(1369));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Dungeon::ObjDungeonSixEntry::__ctor_Map_i_i_s(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY, ::System::String* strKey) -> ::ProjectZ::InGame::GameObjects::Dungeon::ObjDungeonSixEntry* {
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    if (((!::System::String::IsNullOrEmpty(strKey)) && ::System::String::op_Equality(::ProjectZ::Game1::GameManager->SaveManager->GetString_s(strKey), __S(73))))
    {
        (this->_isOpen = true);
    }
    (this->_strKey = strKey);
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>(posX), static_cast<float>(posY), 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(0, 0, 80, 64));
    (this->_sprite = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite* { auto __t1 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_s_CPosition_Vector2(__S(1369), this->EntityPosition, ::Microsoft::Xna::Framework::Vector2::get_Zero()); (__t1->IsVisible = this->_isOpen); return __t1; }()));
    if ((!this->_isOpen))
    {
        this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::KeyChangeListenerComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::KeyChangeListenerComponent>())->__ctor_KeyChangeTemplate(([&]() { auto __t2 = this; return ::System::Delegate<void()>::Method((intptr_t)1385, __t2, [__t2]() -> void { __t2->OnKeyChange(); }); }()))));
        this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent>())->__ctor_UpdateTemplate(([&]() { auto __t3 = this; return ::System::Delegate<void()>::Method((intptr_t)1386, __t3, [__t3]() -> void { __t3->Update(); }); }()))));
    }
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DrawCSpriteComponent>())->__ctor(this->_sprite, ::ProjectZ::InGame::Things::Values::LayerBottom)));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Dungeon::ObjDungeonSixEntry::Update() -> void {
    if ((!this->_init))
    {
        (this->_init = true);
        (this->_objectList = this->Map->Objects->GetObjects(static_cast<int32_t>(this->EntityPosition->get_X()), (static_cast<int32_t>(this->EntityPosition->get_Y()) + 16), 80, 48));
        this->SetObjectState(false);
    }
    if ((!this->_opening))
    {
        return;
    }
    ::ProjectZ::InGame::Map::MapManager::ObjLink->FreezePlayer();
    (::ProjectZ::Game1::GameManager->InGameOverlay->DisableInventoryToggle = true);
    (this->_openCounter += ::ProjectZ::Game1::DeltaTime);
    if (this->_spawnParticles)
    {
        (this->_particleCounter += ::ProjectZ::Game1::DeltaTime);
        if ((this->_particleCounter > 75.0f))
        {
            (this->_particleCounter -= 75.0f);
            int32_t posX = (static_cast<int32_t>(this->EntityPosition->get_X()) + ::ProjectZ::Game1::RandomNumber->Next(0, 64));
            int32_t posY = (((static_cast<int32_t>(this->EntityPosition->get_Y()) + (this->_sprite->SourceRectangle).Height) - 12) + ::ProjectZ::Game1::RandomNumber->Next(0, 8));
            this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Effects::ObjAnimator>())->__ctor_Map_i_i_i_s_s_b(this->Map, posX, posY, ::ProjectZ::InGame::Things::Values::LayerPlayer, __S(688), __S(196), true)));
        }
    }
    if ((this->_openCounter > 2000.0f))
    {
        (this->_openCounter -= 750.0f);
        (this->_spawnParticles = true);
        if (((this->_sprite->SourceRectangle).Height < 64))
        {
            this->EntityPosition->Set_Vector2(::Microsoft::Xna::Framework::Vector2(this->EntityPosition->get_X(), (this->EntityPosition->get_Y() - 8.0f)));
            ((this->_sprite->SourceRectangle).Height += 8);
            ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(1080), true, 1.0f, 0.0f, false, 0.0f);
            if (((this->_sprite->SourceRectangle).Height == 64))
            {
                (this->_spawnParticles = false);
                ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(1343), true, 1.0f, 0.0f, false, 0.0f);
            }
        }
        else
        {
            (this->_opening = false);
            (this->_isOpen = true);
            ::ProjectZ::Game1::AudioManager->SetMusic(-1, 2, true);
        }
    }
}

auto ::ProjectZ::InGame::GameObjects::Dungeon::ObjDungeonSixEntry::SetObjectState(bool isActive) -> void {
    {
        int32_t i = 0;
        for (; (i < this->_objectList->get_Count()); (i++))
        {
            this->_objectList->get_Item(i)->set_IsActive(isActive);
        }
    }
}

auto ::ProjectZ::InGame::GameObjects::Dungeon::ObjDungeonSixEntry::Open() -> void {
    if ((this->_opening || this->_isOpen))
    {
        return;
    }
    ::ProjectZ::Game1::AudioManager->StopMusic_b(false);
    this->SetObjectState(true);
    (this->_opening = true);
    (this->_sprite->IsVisible = true);
    ((this->_sprite->SourceRectangle).Height = 32);
    this->EntityPosition->Set_Vector2(::Microsoft::Xna::Framework::Vector2(this->EntityPosition->get_X(), (this->EntityPosition->get_Y() + 32.0f)));
    if (::ProjectZ::InGame::Things::GameSettings::ScreenShake)
    {
        ::ProjectZ::Game1::GameManager->ShakeScreen(4250, 2.0f, 1.0f, 5.0f, 2.25f, 1, 1);
    }
}

auto ::ProjectZ::InGame::GameObjects::Dungeon::ObjDungeonSixEntry::OnKeyChange() -> void {
    if (((!::System::String::IsNullOrEmpty(this->_strKey)) && ::System::String::op_Equality(::ProjectZ::Game1::GameManager->SaveManager->GetString_s(this->_strKey), __S(73))))
    {
        this->Open();
    }
}

// ---- EnemyAntiFairy.cs
auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyAntiFairy::__ctor_0() -> ::ProjectZ::InGame::GameObjects::Enemies::EnemyAntiFairy* {
    this->_lives = ::ProjectZ::InGame::GameObjects::EnemyLives::AntiFairy;
    this->_dropIndex = 7;
    this->light_source = true;
    this->light_red = 255;
    this->light_grn = 255;
    this->light_blu = 255;
    this->light_bright = 1.0f;
    this->light_size = 120;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_s(__S(1028));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyAntiFairy::__ctor_Map_i_i(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY) -> ::ProjectZ::InGame::GameObjects::Enemies::EnemyAntiFairy* {
    this->_lives = ::ProjectZ::InGame::GameObjects::EnemyLives::AntiFairy;
    this->_dropIndex = 7;
    this->light_source = true;
    this->light_red = 255;
    this->light_grn = 255;
    this->light_blu = 255;
    this->light_bright = 1.0f;
    this->light_size = 120;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    ::System::String* modFile = ::System::IO::Path::Combine(::ProjectZ::InGame::Things::Values::get_PathLAHDMods(), __S(1029));
    ::ProjectZ::InGame::Things::ModFile::Parse(modFile, static_cast<::System::Object*>(this));
    (this->Tags = ::ProjectZ::InGame::Things::Values_GameObjectTag::Damage);
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>((posX + 8)), static_cast<float>((posY + 8)), 0.0f));
    (this->ResetPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>((posX + 8)), static_cast<float>((posY + 8)), 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(-32, -32, 64, 64));
    (this->CanReset = true);
    (this->OnReset = ([&]() { auto __t1 = this; return ::System::Delegate<void()>::Method((intptr_t)428, __t1, [__t1]() -> void { __t1->Reset(); }); }()));
    (this->_animator = ::ProjectZ::InGame::SaveLoad::AnimatorSaveLoad::LoadAnimator(__S(1030), false));
    this->_animator->Play_s(__S(96));
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite* sprite = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_CPosition(this->EntityPosition);
    ::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent* animationComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent>())->__ctor(this->_animator, sprite, ::Microsoft::Xna::Framework::Vector2(-8.0f, -8.0f));
    (this->_body = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent* { auto __t2 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent>())->__ctor(this->EntityPosition, -6, -6, 12, 12, 8); (__t2->IgnoreHeight = true); (__t2->IgnoreHoles = true); (__t2->FieldRectangle = ::ProjectZ::Base::RectangleF::op_Implicit(map->GetField_i_i(posX, posY))); (__t2->MoveCollision = ([&]() { auto __t3 = this; return ::System::Delegate<void(::ProjectZ::InGame::Things::Values_BodyCollision)>::Method((intptr_t)429, __t3, [__t3](::ProjectZ::InGame::Things::Values_BodyCollision __a0) -> void { __t3->OnCollision(__a0); }); }())); (__t2->CollisionTypes = static_cast<::ProjectZ::InGame::Things::Values_CollisionTypes>(131)); return __t2; }()));
    (this->_body->VelocityTarget = (::Microsoft::Xna::Framework::Vector2(-1.0f, 1.0f) * 0.75f));
    (this->_aiComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AiComponent>())->__ctor());
    this->_aiComponent->States->Add(__S(96), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0());
    this->_aiComponent->ChangeState(__S(96), false);
    (this->_aiDamageState = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiDamageState* { auto __t4 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiDamageState>())->__ctor(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this), this->_body, this->_aiComponent, sprite, this->_lives, this->_dropIndex, false, true, 396); (__t4->IgnoreZeroDamage = true); (__t4->FlameOffset = ::Microsoft::Xna::Framework::Point(0, 2)); (__t4->OnDeath = ([&]() { auto __t5 = this; return ::System::Delegate<void(bool)>::Method((intptr_t)430, __t5, [__t5](bool __a0) -> void { __t5->OnDeath(__a0); }); }())); (__t4->OnBurn = ([&]() { auto __t6 = this; return ::System::Delegate<void()>::Method((intptr_t)431, __t6, [__t6]() -> void { __t6->OnBurn(); }); }())); (__t4->SpawnPowerups = false); return __t4; }()));
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* damageBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, -2.0f, -2.0f, 0.0f, 4.0f, 4.0f, 4.0f, false);
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* hittableBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, -8.0f, -8.0f, 0.0f, 16.0f, 16.0f, 8.0f, false);
    ([&]() { auto __t7 = ::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent::Index; auto __t8 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_hitComponent = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent* { auto __t10 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent>())->__ctor(hittableBox, ([&]() { auto __t9 = this; return ::System::Delegate<::ProjectZ::InGame::Things::Values_HitCollision(::ProjectZ::InGame::GameObjects::Base::GameObject*, ::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::Things::HitType, int32_t, bool)>::Method((intptr_t)432, __t9, [__t9](::ProjectZ::InGame::GameObjects::Base::GameObject* __a0, ::Microsoft::Xna::Framework::Vector2 __a1, ::ProjectZ::InGame::Things::HitType __a2, int32_t __a3, bool __a4) -> ::ProjectZ::InGame::Things::Values_HitCollision { return __t9->OnHit(__a0, __a1, __a2, __a3, __a4); }); }())); (__t10->BoomerangMultiplier = true); return __t10; }()))); this->AddComponent(__t7, __t8); }());
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::AiComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_aiComponent));
    ([&]() { auto __t11 = ::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent::Index; auto __t12 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_damageField = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent>())->__ctor(damageBox, ::ProjectZ::InGame::Things::HitType::Enemy, 2))); this->AddComponent(__t11, __t12); }());
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_body));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BaseAnimationComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(animationComponent));
    ([&]() { auto __t13 = ::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index; auto __t14 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawComponent* { auto __t15 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawComponent>())->__ctor_BodyComponent_CSprite_i(this->_body, sprite, ::ProjectZ::InGame::Things::Values::LayerPlayer); (__t15->WaterOutline = false); return __t15; }())); this->AddComponent(__t13, __t14); }());
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawShadowComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DrawShadowCSpriteComponent>())->__ctor(sprite)));
    ([&]() { auto __t16 = ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent::Index; auto __t17 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_pushComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent>())->__ctor_CBox_PushableTemplate(hittableBox, ([&]() { auto __t18 = this; return ::System::Delegate<bool(::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType)>::Method((intptr_t)433, __t18, [__t18](::Microsoft::Xna::Framework::Vector2 __a0, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType __a1) -> bool { return __t18->OnPush(__a0, __a1); }); }())))); this->AddComponent(__t16, __t17); }());
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::LightDrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::LightDrawComponent>())->__ctor_DrawTemplate(([&]() { auto __t19 = this; return ::System::Delegate<void(::Microsoft::Xna::Framework::Graphics::SpriteBatch*)>::Method((intptr_t)434, __t19, [__t19](::Microsoft::Xna::Framework::Graphics::SpriteBatch* __a0) -> void { __t19->DrawLight(__a0); }); }()))));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyAntiFairy::Reset() -> void {
    this->_animator->Continue();
    this->_aiComponent->ChangeState(__S(96), false);
    this->_aiComponent->ChangeState(__S(96), false);
    (this->_damageField->IsActive = true);
    (this->_hitComponent->IsActive = true);
    (this->_body->VelocityTarget = (::Microsoft::Xna::Framework::Vector2(-1.0f, 1.0f) * 0.75f));
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyAntiFairy::OnBurn() -> void {
    this->_animator->Pause();
    (this->_damageField->IsActive = false);
    (this->_hitComponent->IsActive = false);
    (this->_pushComponent->IsActive = false);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyAntiFairy::OnPush(::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType type) -> bool {
    this->OnCollision((((::ProjectZ::InGame::Map::MapManager::ObjLink->Direction % 2) == 0) ? ::ProjectZ::InGame::Things::Values_BodyCollision::Horizontal : ::ProjectZ::InGame::Things::Values_BodyCollision::Vertical));
    return true;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyAntiFairy::OnHit(::ProjectZ::InGame::GameObjects::Base::GameObject* originObject, ::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::Things::HitType hitType, int32_t damage, bool pieceOfPower) -> ::ProjectZ::InGame::Things::Values_HitCollision {
    if (((hitType == ::ProjectZ::InGame::Things::HitType::Boomerang) || (hitType == ::ProjectZ::InGame::Things::HitType::MagicPowder)))
    {
        return this->_aiDamageState->OnHit(originObject, direction, hitType, damage, pieceOfPower);
    }
    return ::ProjectZ::InGame::Things::Values_HitCollision::Blocking;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyAntiFairy::OnCollision(::ProjectZ::InGame::Things::Values_BodyCollision collider) -> void {
    if (((collider & ::ProjectZ::InGame::Things::Values_BodyCollision::Horizontal) != static_cast<::ProjectZ::InGame::Things::Values_BodyCollision>(0)))
    {
        ((this->_body->VelocityTarget).X = (-(this->_body->VelocityTarget).X));
    }
    if (((collider & ::ProjectZ::InGame::Things::Values_BodyCollision::Vertical) != static_cast<::ProjectZ::InGame::Things::Values_BodyCollision>(0)))
    {
        ((this->_body->VelocityTarget).Y = (-(this->_body->VelocityTarget).Y));
    }
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyAntiFairy::DrawLight(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch) -> void {
    if ((this->_lastEpSafe != ::ProjectZ::InGame::Things::GameSettings::EpilepsySafe))
    {
        if (::ProjectZ::InGame::Things::GameSettings::EpilepsySafe)
        {
            (this->_animator->SpeedMultiplier = 0.25f);
        }
        else
        {
            (this->_animator->SpeedMultiplier = 1.0f);
        }
        (this->_lastEpSafe = ::ProjectZ::InGame::Things::GameSettings::EpilepsySafe);
    }
    if ((this->light_source && ::ProjectZ::InGame::Things::GameSettings::ObjectLights))
    {
        ::Microsoft::Xna::Framework::Rectangle _lightRectangle = ::Microsoft::Xna::Framework::Rectangle((static_cast<int32_t>(this->EntityPosition->get_X()) - (this->light_size / 2)), (static_cast<int32_t>(this->EntityPosition->get_Y()) - (this->light_size / 2)), this->light_size, this->light_size);
        ::ProjectZ::InGame::Graphics::DrawHelper::DrawLight(spriteBatch, _lightRectangle, (::Microsoft::Xna::Framework::Color(this->light_red, this->light_grn, this->light_blu) * this->light_bright));
    }
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyAntiFairy::OnDeath(bool pieceOfPower) -> void {
    if ((::ProjectZ::Game1::RandomNumber->Next(0, 100) < 50))
    {
        this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Dungeon::ObjDungeonFairy>())->__ctor_Map_i_i_i_s(this->Map, static_cast<int32_t>(this->EntityPosition->get_X()), (static_cast<int32_t>(this->EntityPosition->get_Y()) + 4), 0, static_cast<::System::String*>(nullptr))));
    }
    this->_aiDamageState->BaseOnDeath(pieceOfPower);
}

// ---- EnemyCrow.cs
auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyCrow::__ctor_0() -> ::ProjectZ::InGame::GameObjects::Enemies::EnemyCrow* {
    this->_fadeOutTime = 750.0f;
    this->_lives = ::ProjectZ::InGame::GameObjects::EnemyLives::Crow;
    this->_dropIndex = 2;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_s(__S(1124));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyCrow::__ctor_Map_i_i_b(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY, bool goldLeaf) -> ::ProjectZ::InGame::GameObjects::Enemies::EnemyCrow* {
    this->_fadeOutTime = 750.0f;
    this->_lives = ::ProjectZ::InGame::GameObjects::EnemyLives::Crow;
    this->_dropIndex = 2;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->Tags = ::ProjectZ::InGame::Things::Values_GameObjectTag::Enemy);
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>((posX + 8)), static_cast<float>((posY + 12)), 0.0f));
    (this->ResetPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>((posX + 8)), static_cast<float>((posY + 12)), 0.0f));
    (this->CanReset = false);
    (this->_goldLeaf = goldLeaf);
    if (this->_goldLeaf)
    {
        (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(-8, -32, 16, 48));
    }
    else
    {
        (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(-8, -32, 16, 36));
    }
    if ((this->_goldLeaf && ::System::String::op_Equality(::ProjectZ::Game1::GameManager->SaveManager->GetString_s(__S(1125)), __S(73))))
    {
        (this->IsDead = true);
        return this;
    }
    (this->_activationBox = ::ProjectZ::Base::Box(static_cast<float>((posX - 10)), static_cast<float>((posY - 32)), 0.0f, 36.0f, 80.0f, 16.0f));
    (this->_animator = ::ProjectZ::InGame::SaveLoad::AnimatorSaveLoad::LoadAnimator(__S(1126), false));
    (this->_sprite = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_CPosition(this->EntityPosition));
    ::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent* animationComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent>())->__ctor(this->_animator, this->_sprite, ::Microsoft::Xna::Framework::Vector2(-7.0f, -16.0f));
    (this->_body = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent* { auto __t1 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent>())->__ctor(this->EntityPosition, -6, -14, 12, 14, 8); (__t1->FieldRectangle = ::ProjectZ::Base::RectangleF::op_Implicit(map->GetField_i_i(posX, posY))); (__t1->FieldLocked = false); (__t1->CollisionTypes = ::ProjectZ::InGame::Things::Values_CollisionTypes::None); (__t1->IgnoreHoles = true); (__t1->IgnoresZ = true); return __t1; }()));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateIdle = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t2 = this; return ::System::Delegate<void()>::Method((intptr_t)633, __t2, [__t2]() -> void { __t2->UpdateIdle(); }); }()));
    stateIdle->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown>())->__ctor(1000, static_cast<::System::Delegate<void(double)>*>(nullptr), ([&]() { auto __t3 = this; return ::System::Delegate<void()>::Method((intptr_t)634, __t3, [__t3]() -> void { __t3->StartWaiting(); }); }()), true)));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateWaiting = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t4 = this; return ::System::Delegate<void()>::Method((intptr_t)635, __t4, [__t4]() -> void { __t4->UpdateWaiting(); }); }()));
    stateWaiting->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerRandomTime>())->__ctor(([&]() { auto __t5 = this; return ::System::Delegate<void()>::Method((intptr_t)636, __t5, [__t5]() -> void { __t5->UpdateLookDirection(); }); }()), 250, 750)));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateStart = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t7 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t6 = this; return ::System::Delegate<void()>::Method((intptr_t)637, __t6, [__t6]() -> void { __t6->UpdateStart(); }); }())); (__t7->Init = ([&]() { auto __t8 = this; return ::System::Delegate<void()>::Method((intptr_t)638, __t8, [__t8]() -> void { __t8->InitStart(); }); }())); return __t7; }());
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateFlying = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t9 = this; return ::System::Delegate<void()>::Method((intptr_t)639, __t9, [__t9]() -> void { __t9->UpdateFlying(); }); }()));
    stateFlying->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((this->_followTimer = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerTimer>())->__ctor(1000))));
    (this->_aiComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AiComponent>())->__ctor());
    this->_aiComponent->States->Add(__S(708), stateWaiting);
    this->_aiComponent->States->Add(__S(970), stateStart);
    this->_aiComponent->States->Add(__S(885), stateFlying);
    this->_aiComponent->ChangeState(__S(708), false);
    (this->_damageState = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiDamageState>())->__ctor(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this), this->_body, this->_aiComponent, this->_sprite, this->_lives, this->_dropIndex, true, false, 396));
    (this->_damageCollider = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, -3.0f, -10.0f, 0.0f, 6.0f, 6.0f, 4.0f, true));
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* hittableBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, -8.0f, -32.0f, 0.0f, 16.0f, static_cast<float>((this->_goldLeaf ? 48 : 36)), 8.0f, false);
    (this->_hittableBoxFly = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, -8.0f, -16.0f, 0.0f, 16.0f, 16.0f, 8.0f, true));
    if (this->_goldLeaf)
    {
        (this->_damageState->OnDeath = ([&]() { auto __t10 = this; return ::System::Delegate<void(bool)>::Method((intptr_t)640, __t10, [__t10](bool __a0) -> void { __t10->OnDeath(__a0); }); }()));
        (this->_damageState->DropTableIndex = 0);
        (this->_damageState->SpawnPowerups = false);
        (this->_damageState->IsActive = false);
        ([&]() { auto __t11 = ::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent::Index; auto __t12 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_hitComponent = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent* { auto __t14 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent>())->__ctor(hittableBox, ([&]() { auto __t13 = this; return ::System::Delegate<::ProjectZ::InGame::Things::Values_HitCollision(::ProjectZ::InGame::GameObjects::Base::GameObject*, ::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::Things::HitType, int32_t, bool)>::Method((intptr_t)641, __t13, [__t13](::ProjectZ::InGame::GameObjects::Base::GameObject* __a0, ::Microsoft::Xna::Framework::Vector2 __a1, ::ProjectZ::InGame::Things::HitType __a2, int32_t __a3, bool __a4) -> ::ProjectZ::InGame::Things::Values_HitCollision { return __t13->OnHit(__a0, __a1, __a2, __a3, __a4); }); }())); (__t14->BoomerangMultiplier = true); return __t14; }()))); this->AddComponent(__t11, __t12); }());
    }
    else
    {
        ([&]() { auto __t15 = ::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent::Index; auto __t16 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_hitComponent = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent* { auto __t18 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent>())->__ctor(this->_hittableBoxFly, ([&]() { auto __t17 = this; return ::System::Delegate<::ProjectZ::InGame::Things::Values_HitCollision(::ProjectZ::InGame::GameObjects::Base::GameObject*, ::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::Things::HitType, int32_t, bool)>::Method((intptr_t)641, __t17, [__t17](::ProjectZ::InGame::GameObjects::Base::GameObject* __a0, ::Microsoft::Xna::Framework::Vector2 __a1, ::ProjectZ::InGame::Things::HitType __a2, int32_t __a3, bool __a4) -> ::ProjectZ::InGame::Things::Values_HitCollision { return __t17->OnHit(__a0, __a1, __a2, __a3, __a4); }); }())); (__t18->BoomerangMultiplier = true); return __t18; }()))); this->AddComponent(__t15, __t16); }());
    }
    ([&]() { auto __t19 = ::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent::Index; auto __t20 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_damageField = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent>())->__ctor(this->_damageCollider, ::ProjectZ::InGame::Things::HitType::Enemy, 4))); this->AddComponent(__t19, __t20); }());
    ([&]() { auto __t21 = ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent::Index; auto __t22 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_pushComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent>())->__ctor_CBox_PushableTemplate(this->_damageCollider, ([&]() { auto __t23 = this; return ::System::Delegate<bool(::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType)>::Method((intptr_t)642, __t23, [__t23](::Microsoft::Xna::Framework::Vector2 __a0, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType __a1) -> bool { return __t23->OnPush(__a0, __a1); }); }())))); this->AddComponent(__t21, __t22); }());
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_body));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::AiComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_aiComponent));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BaseAnimationComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(animationComponent));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawComponent>())->__ctor_BodyComponent_CSprite_i(this->_body, this->_sprite, ::ProjectZ::InGame::Things::Values::LayerTop)));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawShadowComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawShadowComponent>())->__ctor(this->_body, this->_sprite)));
    ::ProjectZ::InGame::GameObjects::Things::ObjSpriteShadow* spriteShadow = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Things::ObjSpriteShadow>())->__ctor_Map_GameObject_i_s(map, static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this), ::ProjectZ::InGame::Things::Values::LayerPlayer, __S(924));
    this->Map->Objects->RegisterAlwaysAnimateObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
    this->Map->Objects->RegisterAlwaysAnimateObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(spriteShadow));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyCrow::InitStart() -> void {
    if (this->_goldLeaf)
    {
        (this->_hitComponent->HittableBox = this->_hittableBoxFly);
    }
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyCrow::UpdateIdle() -> void {
    (this->_dirIndex = ((::ProjectZ::InGame::Map::MapManager::ObjLink->get_PosX() < this->EntityPosition->get_X()) ? 0 : 1));
    this->_animator->Play_s(::System::String::Concat(__S(1041), ::System::ToStr(this->_dirIndex)));
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyCrow::StartWaiting() -> void {
    this->_aiComponent->ChangeState(__S(708), false);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyCrow::UpdateWaiting() -> void {
    if (((!this->_goldLeaf) && ((::ProjectZ::InGame::Map::MapManager::ObjLink->get_Body()->BodyBox->Box).Intersects(this->_activationBox) || this->_startAttack)))
    {
        this->_aiComponent->ChangeState(__S(970), false);
    }
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyCrow::UpdateFlyingSound() -> void {
    (this->_flapCounter += ::ProjectZ::Game1::DeltaTime);
    if (((this->_lives > 0) && (this->_flapCounter > 430.0f)))
    {
        ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(1127), true, 1.0f, 0.0f, false, 0.0f);
        (this->_flapCounter = 0.0f);
    }
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyCrow::UpdateStart() -> void {
    this->_animator->Play_s(::System::String::Concat(__S(1128), ::System::ToStr(this->_dirIndex)));
    this->EntityPosition->Set_Vector3(::Microsoft::Xna::Framework::Vector3(this->EntityPosition->get_X(), this->EntityPosition->get_Y(), (this->EntityPosition->Z + (0.5f * ::ProjectZ::Game1::TimeMultiplier))));
    if ((this->EntityPosition->Z >= 15.0f))
    {
        (this->EntityPosition->Z = 15.0f);
        this->_aiComponent->ChangeState(__S(885), false);
        (this->_damageState->IsActive = true);
        (this->_dirRadius = ::System::Math::Atan2(static_cast<double>((::ProjectZ::InGame::Map::MapManager::ObjLink->get_PosY() - this->EntityPosition->get_Y())), static_cast<double>((::ProjectZ::InGame::Map::MapManager::ObjLink->get_PosX() - this->EntityPosition->get_X()))));
    }
    this->UpdateFlyingSound();
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyCrow::UpdateFlying() -> void {
    ::Microsoft::Xna::Framework::Vector2 direction = (::ProjectZ::InGame::Map::MapManager::ObjLink->get_Position() - ::Microsoft::Xna::Framework::Vector2(this->EntityPosition->get_X(), (this->EntityPosition->get_Y() - this->EntityPosition->Z)));
    double directionRadius = ::System::Math::Atan2(static_cast<double>((direction).Y), static_cast<double>((direction).X));
    float distance = (direction).Length();
    if ((distance < 80.0f))
    {
        float followSpeed = 0.02f;
        if (((directionRadius < (this->_dirRadius - static_cast<double>(followSpeed))) || this->_followTimer->State))
        {
            (this->_dirRadius -= static_cast<double>((followSpeed * ::ProjectZ::Game1::TimeMultiplier)));
        }
        else
        {
            if ((directionRadius > (this->_dirRadius + static_cast<double>(followSpeed))))
            {
                (this->_dirRadius += static_cast<double>((followSpeed * ::ProjectZ::Game1::TimeMultiplier)));
            }
        }
    }
    ::Microsoft::Xna::Framework::Vector2 velocity = ::Microsoft::Xna::Framework::Vector2(static_cast<float>(::System::Math::Cos(this->_dirRadius)), static_cast<float>(::System::Math::Sin(this->_dirRadius)));
    (this->_body->VelocityTarget = (velocity * 1.25f));
    (this->_dirIndex = (((velocity).X < 0.0f) ? -1 : 1));
    this->_animator->Play_s(::System::String::Concat(__S(1128), ::System::ToStr(this->_dirIndex)));
    if ((distance < 85.0f))
    {
        this->UpdateFlyingSound();
    }
    if ((distance > 100.0f))
    {
        this->FadeOutDelete();
    }
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyCrow::OnPush(::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType type) -> bool {
    if (::System::String::op_Equality(this->_aiComponent->CurrentStateId, __S(708)))
    {
        return false;
    }
    if ((type == ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType::Impact))
    {
        (this->_body->Velocity = ::Microsoft::Xna::Framework::Vector3(((direction).X * 2.5f), ((direction).Y * 2.5f), (this->_body->Velocity).Z));
    }
    return true;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyCrow::FadeOutDelete() -> void {
    (this->_fadeOutTime -= ::ProjectZ::Game1::DeltaTime);
    if ((this->_fadeOutTime < 0.0f))
    {
        this->Map->Objects->DeleteObjects->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
    }
    else
    {
        (this->_sprite->Color = (::Microsoft::Xna::Framework::Color::get_White() * ::Microsoft::Xna::Framework::MathHelper::Clamp((this->_fadeOutTime / 100.0f), 0.0f, 1.0f)));
    }
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyCrow::OnHit(::ProjectZ::InGame::GameObjects::Base::GameObject* gameObject, ::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::Things::HitType hitType, int32_t damage, bool pieceOfPower) -> ::ProjectZ::InGame::Things::Values_HitCollision {
    if (((this->_goldLeaf && ((damage >= 2) || (this->_damageState->CurrentLives <= 1))) && ((hitType & ::ProjectZ::InGame::Things::HitType::Sword) != static_cast<::ProjectZ::InGame::Things::HitType>(0))))
    {
        (this->_damageState->MoveBody = false);
    }
    if ((hitType == ::ProjectZ::InGame::Things::HitType::MagicPowder))
    {
        return ::ProjectZ::InGame::Things::Values_HitCollision::None;
    }
    if ((::System::String::op_Equality(this->_aiComponent->CurrentStateId, __S(708)) && ((hitType == ::ProjectZ::InGame::Things::HitType::Bomb) || (hitType == ::ProjectZ::InGame::Things::HitType::ThrownObject))))
    {
        this->_aiComponent->ChangeState(__S(970), false);
        return ::ProjectZ::InGame::Things::Values_HitCollision::None;
    }
    (this->_startAttack = true);
    ::ProjectZ::InGame::Things::Values_HitCollision hit = this->_damageState->OnHit(gameObject, direction, hitType, damage, pieceOfPower);
    if ((this->_damageState->CurrentLives <= 0))
    {
        if (this->_goldLeaf)
        {
            (this->_body->Velocity = ::Microsoft::Xna::Framework::Vector3::get_Zero());
            (this->_body->VelocityTarget = ::Microsoft::Xna::Framework::Vector2::get_Zero());
        }
        (this->_damageField->IsActive = false);
        (this->_hitComponent->IsActive = false);
        (this->_pushComponent->IsActive = false);
    }
    return hit;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyCrow::OnDeath(bool pieceofpower) -> void {
    ::Microsoft::Xna::Framework::Vector2 playerDirection = (::ProjectZ::InGame::Map::MapManager::ObjLink->get_Position() - this->EntityPosition->get_Position());
    if ((playerDirection != ::Microsoft::Xna::Framework::Vector2::get_Zero()))
    {
        (playerDirection).Normalize();
    }
    (playerDirection *= 1.25f);
    ::ProjectZ::InGame::GameObjects::Things::ObjItem* objLeaf = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Things::ObjItem>())->__ctor_Map_i_i_s_s_s_s_b(this->Map, 0, 0, static_cast<::System::String*>(nullptr), __S(1125), __S(118), static_cast<::System::String*>(nullptr), true);
    objLeaf->EntityPosition->Set_Vector3(::Microsoft::Xna::Framework::Vector3(this->EntityPosition->get_X(), this->EntityPosition->get_Y(), this->EntityPosition->Z));
    objLeaf->SetVelocity(::Microsoft::Xna::Framework::Vector3((playerDirection).X, (playerDirection).Y, 1.5f));
    (objLeaf->Collectable = false);
    this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(objLeaf));
    this->_damageState->BaseOnDeath(pieceofpower);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyCrow::UpdateLookDirection() -> void {
    ::Microsoft::Xna::Framework::Vector2 playerDirection = (::ProjectZ::InGame::Map::MapManager::ObjLink->get_Position() - this->EntityPosition->get_Position());
    if (((playerDirection).Length() > 96.0f))
    {
        return;
    }
    (this->_dirIndex = ((::ProjectZ::InGame::Map::MapManager::ObjLink->get_PosX() < (this->EntityPosition->get_X() - static_cast<float>((this->_dirIndex * 4)))) ? -1 : 1));
    this->_animator->Play_s(::System::String::Concat(__S(1041), ::System::ToStr(this->_dirIndex)));
}

// ---- EnemyMoblin.cs
auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyMoblin::__ctor_0() -> ::ProjectZ::InGame::GameObjects::Enemies::EnemyMoblin* {
    this->_shotOffset = ::System::Array<::Microsoft::Xna::Framework::Vector2>::Of({::Microsoft::Xna::Framework::Vector2(-8.0f, -3.0f), ::Microsoft::Xna::Framework::Vector2(0.0f, -3.0f), ::Microsoft::Xna::Framework::Vector2(8.0f, -3.0f), ::Microsoft::Xna::Framework::Vector2(0.0f, 2.0f)});
    this->_moveSpeed = 0.5f;
    this->_lives = ::ProjectZ::InGame::GameObjects::EnemyLives::Moblin;
    this->_dropIndex = 4;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_s(__S(1221));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyMoblin::__ctor_Map_i_i(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY) -> ::ProjectZ::InGame::GameObjects::Enemies::EnemyMoblin* {
    this->_shotOffset = ::System::Array<::Microsoft::Xna::Framework::Vector2>::Of({::Microsoft::Xna::Framework::Vector2(-8.0f, -3.0f), ::Microsoft::Xna::Framework::Vector2(0.0f, -3.0f), ::Microsoft::Xna::Framework::Vector2(8.0f, -3.0f), ::Microsoft::Xna::Framework::Vector2(0.0f, 2.0f)});
    this->_moveSpeed = 0.5f;
    this->_lives = ::ProjectZ::InGame::GameObjects::EnemyLives::Moblin;
    this->_dropIndex = 4;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->Tags = ::ProjectZ::InGame::Things::Values_GameObjectTag::Enemy);
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>((posX + 8)), static_cast<float>((posY + 16)), 0.0f));
    (this->ResetPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>((posX + 8)), static_cast<float>((posY + 16)), 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(-8, -16, 16, 16));
    (this->CanReset = true);
    (this->OnReset = ([&]() { auto __t1 = this; return ::System::Delegate<void()>::Method((intptr_t)899, __t1, [__t1]() -> void { __t1->Reset(); }); }()));
    (this->_animator = ::ProjectZ::InGame::SaveLoad::AnimatorSaveLoad::LoadAnimator(__S(1222), false));
    this->_animator->Play_s(__S(1131));
    (this->_spearCooldown = 2000.0f);
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite* sprite = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_CPosition(this->EntityPosition);
    ::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent* animationComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent>())->__ctor(this->_animator, sprite, ::Microsoft::Xna::Framework::Vector2(-8.0f, -16.0f));
    (this->_body = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent* { auto __t2 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent>())->__ctor(this->EntityPosition, -6, -10, 12, 10, 8); (__t2->MoveCollision = ([&]() { auto __t3 = this; return ::System::Delegate<void(::ProjectZ::InGame::Things::Values_BodyCollision)>::Method((intptr_t)900, __t3, [__t3](::ProjectZ::InGame::Things::Values_BodyCollision __a0) -> void { __t3->OnCollision(__a0); }); }())); (__t2->CollisionTypes = static_cast<::ProjectZ::InGame::Things::Values_CollisionTypes>(1048593)); (__t2->AvoidTypes = static_cast<::ProjectZ::InGame::Things::Values_CollisionTypes>(130)); (__t2->FieldRectangle = ::ProjectZ::Base::RectangleF::op_Implicit(map->GetField_i_i(posX, posY))); (__t2->Bounciness = 0.25f); (__t2->Drag = 0.85f); return __t2; }()));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateInit = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0();
    stateInit->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerRandomTime>())->__ctor(::System::Delegate<void()>::New({static_cast<::System::Object*>(this)}, [=, this]() -> void
        {
            this->_aiComponent->ChangeState(__S(1049), false);
            return;
        }), 0, 500)));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateIdle = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t4 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0(); (__t4->Init = ([&]() { auto __t5 = this; return ::System::Delegate<void()>::Method((intptr_t)901, __t5, [__t5]() -> void { __t5->InitIdle(); }); }())); return __t4; }());
    stateIdle->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerRandomTime>())->__ctor(::System::Delegate<void()>::New({static_cast<::System::Object*>(this)}, [=, this]() -> void
        {
            this->_aiComponent->ChangeState(__S(1049), false);
            return;
        }), 300, 500)));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateWalking = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t6 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0(); (__t6->Init = ([&]() { auto __t7 = this; return ::System::Delegate<void()>::Method((intptr_t)902, __t7, [__t7]() -> void { __t7->InitWalking(); }); }())); return __t6; }());
    stateWalking->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerRandomTime>())->__ctor(::System::Delegate<void()>::New({static_cast<::System::Object*>(this)}, [=, this]() -> void
        {
            this->_aiComponent->ChangeState(__S(96), false);
            return;
        }), 550, 850)));
    (this->_aiComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AiComponent>())->__ctor());
    this->_aiComponent->States->Add(__S(755), stateInit);
    this->_aiComponent->States->Add(__S(96), stateIdle);
    this->_aiComponent->States->Add(__S(1049), stateWalking);
    (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiFallState>())->__ctor(this->_aiComponent, this->_body, ([&]() { auto __t8 = this; return ::System::Delegate<void()>::Method((intptr_t)903, __t8, [__t8]() -> void { __t8->OnHoleAbsorb(); }); }()), static_cast<::System::Delegate<void()>*>(nullptr), 600);
    (this->_damageState = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiDamageState* { auto __t9 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiDamageState>())->__ctor(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this), this->_body, this->_aiComponent, sprite, this->_lives, this->_dropIndex, true, true, 396); (__t9->OnBurn = ([&]() { auto __t10 = this; return ::System::Delegate<void()>::Method((intptr_t)904, __t10, [__t10]() -> void { __t10->OnBurn(); }); }())); return __t9; }()));
    this->_aiComponent->ChangeState(__S(96), false);
    (this->_direction = ::ProjectZ::Game1::RandomNumber->Next(0, 4));
    this->_animator->Play_s(__S(96));
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* damageBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, -3.0f, -8.0f, 0.0f, 6.0f, 6.0f, 4.0f, false);
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* hittableBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, -7.0f, -15.0f, 0.0f, 14.0f, 15.0f, 8.0f, false);
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* pushableBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, -7.0f, -11.0f, 0.0f, 14.0f, 11.0f, 4.0f, false);
    ([&]() { auto __t11 = ::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent::Index; auto __t12 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_damageField = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent>())->__ctor(damageBox, ::ProjectZ::InGame::Things::HitType::Enemy, 2))); this->AddComponent(__t11, __t12); }());
    ([&]() { auto __t13 = ::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent::Index; auto __t14 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_hitComponent = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent* { auto __t16 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent>())->__ctor(hittableBox, ([&]() { auto __t15 = this; return ::System::Delegate<::ProjectZ::InGame::Things::Values_HitCollision(::ProjectZ::InGame::GameObjects::Base::GameObject*, ::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::Things::HitType, int32_t, bool)>::Method((intptr_t)905, __t15, [__t15](::ProjectZ::InGame::GameObjects::Base::GameObject* __a0, ::Microsoft::Xna::Framework::Vector2 __a1, ::ProjectZ::InGame::Things::HitType __a2, int32_t __a3, bool __a4) -> ::ProjectZ::InGame::Things::Values_HitCollision { return __t15->OnHit(__a0, __a1, __a2, __a3, __a4); }); }())); (__t16->ArrowMultiplier = true); (__t16->BombMultiplier = true); (__t16->BoomerangMultiplier = true); return __t16; }()))); this->AddComponent(__t13, __t14); }());
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_body));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::AiComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_aiComponent));
    ([&]() { auto __t17 = ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent::Index; auto __t18 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_pushComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent>())->__ctor_CBox_PushableTemplate(pushableBox, ([&]() { auto __t19 = this; return ::System::Delegate<bool(::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType)>::Method((intptr_t)906, __t19, [__t19](::Microsoft::Xna::Framework::Vector2 __a0, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType __a1) -> bool { return __t19->OnPush(__a0, __a1); }); }())))); this->AddComponent(__t17, __t18); }());
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BaseAnimationComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(animationComponent));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawComponent>())->__ctor_BodyComponent_CSprite_i(this->_body, sprite, ::ProjectZ::InGame::Things::Values::LayerPlayer)));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawShadowComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DrawShadowCSpriteComponent>())->__ctor(sprite)));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent>())->__ctor_UpdateTemplate(([&]() { auto __t20 = this; return ::System::Delegate<void()>::Method((intptr_t)907, __t20, [__t20]() -> void { __t20->Update(); }); }()))));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyMoblin::Reset() -> void {
    this->_animator->Continue();
    (this->_damageField->IsActive = true);
    (this->_hitComponent->IsActive = true);
    (this->_pushComponent->IsActive = true);
    (this->_direction = ::ProjectZ::Game1::RandomNumber->Next(0, 4));
    this->_aiComponent->ChangeState(__S(96), false);
    this->_aiComponent->ChangeState(__S(96), false);
    this->_animator->Play_s(__S(96));
    (this->_damageState->CurrentLives = ::ProjectZ::InGame::GameObjects::EnemyLives::Moblin);
    (this->_animator->SpeedMultiplier = 1.0f);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyMoblin::Update() -> void {
    if ((this->_spearCooldown > 0.0f))
    {
        (this->_spearCooldown -= ::ProjectZ::Game1::DeltaTime);
    }
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyMoblin::OnBurn() -> void {
    this->_animator->Pause();
    (this->_damageField->IsActive = false);
    (this->_hitComponent->IsActive = false);
    (this->_pushComponent->IsActive = false);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyMoblin::InitIdle() -> void {
    this->_animator->Play_s(::System::String::Concat(__S(1132), ::System::ToStr(this->_direction)));
    (this->_body->VelocityTarget = ::Microsoft::Xna::Framework::Vector2::get_Zero());
    this->ThrowSpear();
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyMoblin::InitWalking() -> void {
    this->ChangeDirection();
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyMoblin::ChangeDirection() -> void {
    (this->_direction = ::ProjectZ::Game1::RandomNumber->Next(0, 4));
    this->_animator->Play_s(::System::String::Concat(__S(1044), ::System::ToStr(this->_direction)));
    (this->_body->VelocityTarget = (::ProjectZ::InGame::GameObjects::Base::AnimationHelper::DirectionOffset->at(this->_direction) * this->_moveSpeed));
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyMoblin::ThrowSpear() -> void {
    if ((this->_spearCooldown > 0.0f))
    {
        return;
    }
    if (((::ProjectZ::Game1::RandomNumber->Next(0, 2) == 0) || (!(this->_body->FieldRectangle).Contains_Vector2(::ProjectZ::InGame::Map::MapManager::ObjLink->get_CenterPosition()))))
    {
        return;
    }
    ::Microsoft::Xna::Framework::Vector2 playerDistance = (::ProjectZ::InGame::Map::MapManager::ObjLink->get_Position() - this->EntityPosition->get_Position());
    if (((playerDistance).Length() < 160.0f))
    {
        if ((playerDistance != ::Microsoft::Xna::Framework::Vector2::get_Zero()))
        {
            (playerDistance).Normalize();
        }
        int32_t direction = ::ProjectZ::InGame::GameObjects::Base::AnimationHelper::GetDirection(playerDistance, 3.926991f);
        if ((direction == this->_direction))
        {
            float boxX = ((this->EntityPosition->get_X() + (this->_shotOffset->at(this->_direction)).X) - 4.0f);
            float boxY = ((this->EntityPosition->get_Y() + (this->_shotOffset->at(this->_direction)).Y) - 4.0f);
            ::ProjectZ::Base::Box colBox = ::ProjectZ::Base::Box(boxX, boxY, 0.0f, 8.0f, 8.0f, 8.0f);
            ::ProjectZ::Base::Box refBox = ::ProjectZ::Base::Box::Empty;
            if ((!this->Map->Objects->Collision_Box_Box_CollisionTypes_i_i_BoxR(colBox, ::ProjectZ::Base::Box::Empty, ::ProjectZ::InGame::Things::Values_CollisionTypes::Normal, 0, this->_body->Level, refBox)))
            {
                float x = (this->EntityPosition->get_X() + (this->_shotOffset->at(this->_direction)).X);
                float y = (this->EntityPosition->get_Y() + (this->_shotOffset->at(this->_direction)).Y);
                ::Microsoft::Xna::Framework::Vector2 v = (::ProjectZ::InGame::GameObjects::Base::AnimationHelper::DirectionOffset->at(this->_direction) * 2.0f);
                ::Microsoft::Xna::Framework::Vector3 position = ::Microsoft::Xna::Framework::Vector3(x, y, 3.0f);
                ::ProjectZ::InGame::GameObjects::Enemies::EnemySpear* shot = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Enemies::EnemySpear>())->__ctor(this->Map, position, v, this->_direction);
                this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(shot));
                (this->_spearCooldown = 2000.0f);
            }
        }
    }
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyMoblin::OnPush(::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType type) -> bool {
    if ((type == ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType::Impact))
    {
        (this->_body->Velocity = ::Microsoft::Xna::Framework::Vector3(((direction).X * 2.5f), ((direction).Y * 2.5f), (this->_body->Velocity).Z));
    }
    return true;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyMoblin::OnCollision(::ProjectZ::InGame::Things::Values_BodyCollision direction) -> void {
    if (!::System::String::op_Equality(this->_aiComponent->CurrentStateId, __S(1049)))
    {
        return;
    }
    this->_aiComponent->ChangeState(__S(96), false);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyMoblin::OnHoleAbsorb() -> void {
    (this->_animator->SpeedMultiplier = 3.0f);
    this->_animator->Play_s(::System::String::Concat(__S(1044), ::System::ToStr(this->_direction)));
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyMoblin::OnHit(::ProjectZ::InGame::GameObjects::Base::GameObject* gameObject, ::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::Things::HitType hitType, int32_t damage, bool pieceOfPower) -> ::ProjectZ::InGame::Things::Values_HitCollision {
    ::ProjectZ::InGame::Things::Values_HitCollision hit = this->_damageState->OnHit(gameObject, direction, hitType, damage, pieceOfPower);
    if ((this->_damageState->CurrentLives <= 0))
    {
        (this->_damageField->IsActive = false);
        (this->_hitComponent->IsActive = false);
        (this->_pushComponent->IsActive = false);
    }
    return hit;
}

// ---- EnemyRiverZora.cs
auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyRiverZora::__ctor_0() -> ::ProjectZ::InGame::GameObjects::Enemies::EnemyRiverZora* {
    this->_lives = ::ProjectZ::InGame::GameObjects::EnemyLives::RiverZora;
    this->_dropIndex = 2;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_s(__S(1271));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyRiverZora::__ctor_Map_i_i_b_i_i(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY, bool stationary, int32_t altPosX, int32_t altPosY) -> ::ProjectZ::InGame::GameObjects::Enemies::EnemyRiverZora* {
    this->_lives = ::ProjectZ::InGame::GameObjects::EnemyLives::RiverZora;
    this->_dropIndex = 2;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->Tags = ::ProjectZ::InGame::Things::Values_GameObjectTag::Enemy);
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>((posX + 8)), static_cast<float>(((posY - 2) + 8)), 0.0f));
    (this->ResetPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>((posX + 8)), static_cast<float>(((posY - 2) + 8)), 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(-8, -8, 16, 16));
    (this->CanReset = true);
    (this->OnReset = ([&]() { auto __t1 = this; return ::System::Delegate<void()>::Method((intptr_t)1114, __t1, [__t1]() -> void { __t1->Reset(); }); }()));
    (this->_initialPosition = ::Microsoft::Xna::Framework::Vector2(this->EntityPosition->get_X(), this->EntityPosition->get_Y()));
    (this->_alternativePosition = (((altPosX != 0) && (altPosY != 0)) ? ::Microsoft::Xna::Framework::Vector2(static_cast<float>((altPosX + 8)), static_cast<float>(((altPosY - 2) + 8))) : ::Microsoft::Xna::Framework::Vector2::get_Zero()));
    (this->_fieldPosition = map->GetField_i_i((posX + 8), ((posY - 2) + 8)));
    (this->_stationary = stationary);
    (this->_animator = ::ProjectZ::InGame::SaveLoad::AnimatorSaveLoad::LoadAnimator(__S(1272), false));
    this->_animator->Play_s(__S(96));
    (this->_playSplash = false);
    (this->_sprite = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_CPosition(this->EntityPosition));
    ::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent* animationComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent>())->__ctor(this->_animator, this->_sprite, ::Microsoft::Xna::Framework::Vector2(-8.0f, -8.0f));
    (this->_body = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent* { auto __t2 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent>())->__ctor(this->EntityPosition, -6, -5, 12, 10, 8); (__t2->FieldRectangle = ::ProjectZ::Base::RectangleF::op_Implicit(map->GetField_i_i(posX, posY))); (__t2->DragWater = 0.9f); return __t2; }()));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateWaiting = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0();
    stateWaiting->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerRandomTime>())->__ctor(::System::Delegate<void()>::New({static_cast<::System::Object*>(this)}, [=, this]() -> void
        {
            this->_aiComponent->ChangeState(__S(1273), false);
            return;
        }), 3500, 4500)));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* statePositioning = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t3 = this; return ::System::Delegate<void()>::Method((intptr_t)1115, __t3, [__t3]() -> void { __t3->UpdatePositioning(); }); }()));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateSpawning = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t4 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0(); (__t4->Init = ([&]() { auto __t5 = this; return ::System::Delegate<void()>::Method((intptr_t)1116, __t5, [__t5]() -> void { __t5->InitSpawning(); }); }())); return __t4; }());
    stateSpawning->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown>())->__ctor(2000, static_cast<::System::Delegate<void(double)>*>(nullptr), ([&]() { auto __t6 = this; return ::System::Delegate<void()>::Method((intptr_t)1117, __t6, [__t6]() -> void { __t6->ToIdle(); }); }()), true)));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateIdle = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t7 = this; return ::System::Delegate<void()>::Method((intptr_t)1118, __t7, [__t7]() -> void { __t7->UpdateIdle(); }); }()));
    stateIdle->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerRandomTime>())->__ctor(([&]() { auto __t8 = this; return ::System::Delegate<void()>::Method((intptr_t)1119, __t8, [__t8]() -> void { __t8->ToAttacking(); }); }()), 500, 1000)));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateAttacking = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t9 = this; return ::System::Delegate<void()>::Method((intptr_t)1120, __t9, [__t9]() -> void { __t9->UpdateAttacking(); }); }()));
    stateAttacking->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown>())->__ctor(600, static_cast<::System::Delegate<void(double)>*>(nullptr), ([&]() { auto __t10 = this; return ::System::Delegate<void()>::Method((intptr_t)1121, __t10, [__t10]() -> void { __t10->ToDespawning(); }); }()), true)));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateDespawning = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t11 = this; return ::System::Delegate<void()>::Method((intptr_t)1122, __t11, [__t11]() -> void { __t11->UpdateDespawning(); }); }()));
    stateDespawning->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown>())->__ctor(500, static_cast<::System::Delegate<void(double)>*>(nullptr), ([&]() { auto __t12 = this; return ::System::Delegate<void()>::Method((intptr_t)1123, __t12, [__t12]() -> void { __t12->ToWait(); }); }()), true)));
    (this->_aiComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AiComponent>())->__ctor());
    this->_aiComponent->States->Add(__S(708), stateWaiting);
    this->_aiComponent->States->Add(__S(1273), statePositioning);
    this->_aiComponent->States->Add(__S(723), stateSpawning);
    this->_aiComponent->States->Add(__S(96), stateIdle);
    this->_aiComponent->States->Add(__S(1090), stateAttacking);
    this->_aiComponent->States->Add(__S(1027), stateDespawning);
    (this->_damageState = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiDamageState* { auto __t13 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiDamageState>())->__ctor(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this), this->_body, this->_aiComponent, this->_sprite, this->_lives, this->_dropIndex, true, true, 396); (__t13->HitMultiplierX = 1.5f); (__t13->HitMultiplierY = 1.5f); (__t13->FlameOffset = ::Microsoft::Xna::Framework::Point(0, 2)); return __t13; }()));
    this->ToWait();
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_body));
    ([&]() { auto __t14 = ::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent::Index; auto __t15 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent* { auto __t17 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent>())->__ctor(this->_body->BodyBox, ([&]() { auto __t16 = this->_damageState; return ::System::Delegate<::ProjectZ::InGame::Things::Values_HitCollision(::ProjectZ::InGame::GameObjects::Base::GameObject*, ::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::Things::HitType, int32_t, bool)>::Method((intptr_t)514, __t16, [__t16](::ProjectZ::InGame::GameObjects::Base::GameObject* __a0, ::Microsoft::Xna::Framework::Vector2 __a1, ::ProjectZ::InGame::Things::HitType __a2, int32_t __a3, bool __a4) -> ::ProjectZ::InGame::Things::Values_HitCollision { return __t16->OnHit(__a0, __a1, __a2, __a3, __a4); }); }())); (__t17->BoomerangMultiplier = true); return __t17; }())); this->AddComponent(__t14, __t15); }());
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BaseAnimationComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(animationComponent));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::AiComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_aiComponent));
    ([&]() { auto __t18 = ::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index; auto __t19 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawComponent* { auto __t20 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawComponent>())->__ctor_BodyComponent_CSprite_i(this->_body, this->_sprite, ::ProjectZ::InGame::Things::Values::LayerPlayer); (__t20->WaterOutline = false); return __t20; }())); this->AddComponent(__t18, __t19); }());
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyRiverZora::Reset() -> void {
    (this->_playSplash = false);
    this->ToWait();
    (this->_playSplash = true);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyRiverZora::ToWait() -> void {
    this->_aiComponent->ChangeState(__S(708), false);
    (this->_floatCount = 0.0f);
    ((this->_sprite->DrawOffset).Y = -8.0f);
    (this->_sprite->IsVisible = false);
    (this->_body->IsGrounded = false);
    (this->_damageState->IsActive = false);
    if (this->_playSplash)
    {
        ::ProjectZ::InGame::GameObjects::Effects::ObjAnimator* splashAnimator = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Effects::ObjAnimator>())->__ctor_Map_i_i_i_i_i_s_s_b(this->Map, 0, 0, 0, 3, ::ProjectZ::InGame::Things::Values::LayerPlayer, __S(702), __S(96), true);
        splashAnimator->EntityPosition->Set_Vector2(::Microsoft::Xna::Framework::Vector2(((this->_body->Position->get_X() + this->_body->get_OffsetX()) + (this->_body->get_Width() / 2.0f)), ((((this->_body->Position->get_Y() + this->_body->get_OffsetY()) + this->_body->get_Height()) - this->_body->Position->Z) - 3.0f)));
        this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(splashAnimator));
    }
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyRiverZora::UpdatePositioning() -> void {
    if (this->_stationary)
    {
        ::Microsoft::Xna::Framework::Vector2 newPosition = this->_initialPosition;
        if ((this->_alternativePosition != ::Microsoft::Xna::Framework::Vector2::get_Zero()))
        {
            (newPosition = ((::ProjectZ::Game1::RandomNumber->Next(0, 2) == 0) ? this->_initialPosition : this->_alternativePosition));
        }
        this->EntityPosition->Set_Vector2(newPosition);
        this->_aiComponent->ChangeState(__S(723), false);
        return;
    }
    {
        int32_t i = 0;
        for (; (i < 25); (i++))
        {
            ::Microsoft::Xna::Framework::Vector2 newPosition = ::Microsoft::Xna::Framework::Vector2(static_cast<float>((((this->_fieldPosition).X + (::ProjectZ::Game1::RandomNumber->Next(0, 10) * 16)) + 8)), static_cast<float>(((((this->_fieldPosition).Y + (::ProjectZ::Game1::RandomNumber->Next(0, 8) * 16)) + 8) - 2)));
            ::ProjectZ::InGame::Map::MapStates_FieldStates fieldState = this->Map->GetFieldState_Vector2(newPosition);
            if (((fieldState & ::ProjectZ::InGame::Map::MapStates_FieldStates::DeepWater) != static_cast<::ProjectZ::InGame::Map::MapStates_FieldStates>(0)))
            {
                this->EntityPosition->Set_Vector2(newPosition);
                this->_aiComponent->ChangeState(__S(723), false);
                return;
            }
        }
    }
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyRiverZora::InitSpawning() -> void {
    (this->_playSplash = true);
    (this->_sprite->IsVisible = true);
    this->_animator->Play_s(__S(752));
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyRiverZora::ToIdle() -> void {
    this->_aiComponent->ChangeState(__S(96), false);
    this->_animator->Play_s(__S(96));
    (this->_damageState->IsActive = true);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyRiverZora::UpdateIdle() -> void {
    this->UpdateOffset();
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyRiverZora::ToAttacking() -> void {
    if ((!::ProjectZ::InGame::Map::Camera::get_ClassicMode()))
    {
        ::Microsoft::Xna::Framework::Vector2 distance = (this->EntityPosition->get_Position() - ::ProjectZ::InGame::Map::MapManager::ObjLink->get_Position());
        if (((distance).Length() > 144.0f))
        {
            this->ToDespawning();
            return;
        }
    }
    this->_aiComponent->ChangeState(__S(1090), false);
    this->_animator->Play_s(__S(236));
    this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Enemies::EnemyFireball>())->__ctor(this->Map, static_cast<int32_t>(this->EntityPosition->get_X()), static_cast<int32_t>(this->EntityPosition->get_Y()), 1.5f, true, 0.0)));
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyRiverZora::UpdateAttacking() -> void {
    this->UpdateOffset();
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyRiverZora::ToDespawning() -> void {
    this->_aiComponent->ChangeState(__S(1027), false);
    this->_animator->Play_s(__S(96));
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyRiverZora::UpdateDespawning() -> void {
    this->UpdateOffset();
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyRiverZora::UpdateOffset() -> void {
    (this->_floatCount += ::ProjectZ::Game1::DeltaTime);
    ((this->_sprite->DrawOffset).Y = (-8.0f - static_cast<float>(::System::Math::Sin(static_cast<double>((this->_floatCount / 200.0f))))));
}

// ---- EnemyVacuumRespawner.cs
auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyVacuumRespawner::__ctor(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY, ::System::String* roomName, ::System::String* entryId, bool isPusher, ::ProjectZ::Base::RectangleF field) -> ::ProjectZ::InGame::GameObjects::Enemies::EnemyVacuumRespawner* {
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>(posX), static_cast<float>(posY), 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(0, 0, 16, 16));
    (this->_roomName = roomName);
    (this->_entryId = entryId);
    (this->_isPusher = isPusher);
    (this->_field = field);
    (this->_objectField = this->Map->GetField_Vector2(::Microsoft::Xna::Framework::Vector2(static_cast<float>((posX + 8)), static_cast<float>((posY + 8)))));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent>())->__ctor_UpdateTemplate(([&]() { auto __t1 = this; return ::System::Delegate<void()>::Method((intptr_t)1257, __t1, [__t1]() -> void { __t1->Update(); }); }()))));
    this->Map->Objects->RegisterAlwaysAnimateObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyVacuumRespawner::Update() -> void {
    if (::ProjectZ::InGame::Map::Camera::get_ClassicMode())
    {
        if (::ProjectZ::InGame::Map::MapManager::ObjLink->FieldTransition(this->_objectField))
        {
            this->SpawnVacuum();
        }
    }
    else
    {
        if ((!(this->_field).Contains_Vector2(::ProjectZ::InGame::Map::MapManager::ObjLink->get_CenterPosition())))
        {
            this->SpawnVacuum();
        }
    }
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyVacuumRespawner::SpawnVacuum() -> void {
    this->Map->Objects->DeleteObjects->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
    if ((!::ProjectZ::InGame::Map::Camera::get_ClassicMode()))
    {
        ::ProjectZ::InGame::GameObjects::Effects::ObjAnimator* anim = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Effects::ObjAnimator>())->__ctor_Map_i_i_i_s_s_b(this->Map, static_cast<int32_t>(this->EntityPosition->get_X()), static_cast<int32_t>(this->EntityPosition->get_Y()), ::ProjectZ::InGame::Things::Values::LayerTop, __S(688), __S(196), true);
        this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(anim));
        ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(1080), true, 1.0f, 0.0f, false, 0.0f);
    }
    this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Enemies::EnemyVacuum>())->__ctor_Map_i_i_s_s_b(this->Map, static_cast<int32_t>(this->EntityPosition->get_X()), static_cast<int32_t>(this->EntityPosition->get_Y()), this->_roomName, this->_entryId, this->_isPusher)));
}

// ---- EnemyZombie.cs
auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyZombie::__ctor_0() -> ::ProjectZ::InGame::GameObjects::Enemies::EnemyZombie* {
    this->_lives = ::ProjectZ::InGame::GameObjects::EnemyLives::Zombie;
    this->_dropIndex = 2;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_s(__S(1329));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyZombie::__ctor_Map_i_i(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY) -> ::ProjectZ::InGame::GameObjects::Enemies::EnemyZombie* {
    this->_lives = ::ProjectZ::InGame::GameObjects::EnemyLives::Zombie;
    this->_dropIndex = 2;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->Tags = ::ProjectZ::InGame::Things::Values_GameObjectTag::Enemy);
    (this->BowWowImmune = true);
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>((posX + 8)), static_cast<float>((posY + 16)), 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(-8, -16, 16, 16));
    (this->CanReset = true);
    (this->OnReset = ([&]() { auto __t1 = this; return ::System::Delegate<void()>::Method((intptr_t)1316, __t1, [__t1]() -> void { __t1->Reset(); }); }()));
    (this->_animator = ::ProjectZ::InGame::SaveLoad::AnimatorSaveLoad::LoadAnimator(__S(1330), false));
    (this->_sprite = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_CPosition(this->EntityPosition));
    ::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent* animationComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent>())->__ctor(this->_animator, this->_sprite, ::Microsoft::Xna::Framework::Vector2(-8.0f, -16.0f));
    (this->_body = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent* { auto __t2 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent>())->__ctor(this->EntityPosition, -6, -10, 12, 10, 8); (__t2->CollisionTypes = static_cast<::ProjectZ::InGame::Things::Values_CollisionTypes>(1048577)); (__t2->AvoidTypes = static_cast<::ProjectZ::InGame::Things::Values_CollisionTypes>(130)); (__t2->FieldRectangle = ::ProjectZ::Base::RectangleF::op_Implicit(map->GetField_i_i(posX, posY))); (__t2->MoveCollision = ([&]() { auto __t3 = this; return ::System::Delegate<void(::ProjectZ::InGame::Things::Values_BodyCollision)>::Method((intptr_t)1317, __t3, [__t3](::ProjectZ::InGame::Things::Values_BodyCollision __a0) -> void { __t3->OnCollision(__a0); }); }())); (__t2->HoleAbsorb = ([&]() { auto __t4 = this; return ::System::Delegate<void()>::Method((intptr_t)1318, __t4, [__t4]() -> void { __t4->OnHoleAbsorb(); }); }())); (__t2->Drag = 0.8f); return __t2; }()));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateSpawn = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t6 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t5 = this; return ::System::Delegate<void()>::Method((intptr_t)1319, __t5, [__t5]() -> void { __t5->UpdateSpawn(); }); }())); (__t6->Init = ([&]() { auto __t7 = this; return ::System::Delegate<void()>::Method((intptr_t)1320, __t7, [__t7]() -> void { __t7->InitSpawn(); }); }())); return __t6; }());
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* walkingState = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t8 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0(); (__t8->Init = ([&]() { auto __t9 = this; return ::System::Delegate<void()>::Method((intptr_t)1321, __t9, [__t9]() -> void { __t9->InitWalking(); }); }())); return __t8; }());
    walkingState->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerRandomTime>())->__ctor(::System::Delegate<void()>::New({static_cast<::System::Object*>(this)}, [=, this]() -> void
        {
            this->_aiComponent->ChangeState(__S(758), false);
            return;
        }), 1000, 4000)));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateDespawn = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t11 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t10 = this; return ::System::Delegate<void()>::Method((intptr_t)1322, __t10, [__t10]() -> void { __t10->UpdateDespawning(); }); }())); (__t11->Init = ([&]() { auto __t12 = this; return ::System::Delegate<void()>::Method((intptr_t)1323, __t12, [__t12]() -> void { __t12->InitDespawning(); }); }())); return __t11; }());
    (this->_aiComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AiComponent>())->__ctor());
    this->_aiComponent->States->Add(__S(752), stateSpawn);
    this->_aiComponent->States->Add(__S(1049), walkingState);
    this->_aiComponent->States->Add(__S(758), stateDespawn);
    (this->_damageState = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiDamageState* { auto __t13 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiDamageState>())->__ctor(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this), this->_body, this->_aiComponent, this->_sprite, this->_lives, this->_dropIndex, true, true, 396); (__t13->OnBurn = ([&]() { auto __t14 = this; return ::System::Delegate<void()>::Method((intptr_t)1324, __t14, [__t14]() -> void { __t14->OnBurn(); }); }())); return __t13; }()));
    (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiFallState>())->__ctor(this->_aiComponent, this->_body, ([&]() { auto __t15 = this; return ::System::Delegate<void()>::Method((intptr_t)1318, __t15, [__t15]() -> void { __t15->OnHoleAbsorb(); }); }()), static_cast<::System::Delegate<void()>*>(nullptr), 600);
    this->_aiComponent->ChangeState(__S(752), false);
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* damageBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, -3.0f, -8.0f, 0.0f, 6.0f, 6.0f, 4.0f, false);
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* hittableBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, -6.0f, -15.0f, 0.0f, 12.0f, 15.0f, 8.0f, false);
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* pushableBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, -6.0f, -13.0f, 0.0f, 12.0f, 13.0f, 8.0f, false);
    ([&]() { auto __t16 = ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent::Index; auto __t17 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_pushComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent>())->__ctor_CBox_PushableTemplate(pushableBox, ([&]() { auto __t18 = this; return ::System::Delegate<bool(::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType)>::Method((intptr_t)1325, __t18, [__t18](::Microsoft::Xna::Framework::Vector2 __a0, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType __a1) -> bool { return __t18->OnPush(__a0, __a1); }); }())))); this->AddComponent(__t16, __t17); }());
    ([&]() { auto __t19 = ::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent::Index; auto __t20 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_damageField = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent>())->__ctor(damageBox, ::ProjectZ::InGame::Things::HitType::Enemy, 2))); this->AddComponent(__t19, __t20); }());
    ([&]() { auto __t21 = ::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent::Index; auto __t22 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_hitComponent = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent* { auto __t24 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent>())->__ctor(hittableBox, ([&]() { auto __t23 = this; return ::System::Delegate<::ProjectZ::InGame::Things::Values_HitCollision(::ProjectZ::InGame::GameObjects::Base::GameObject*, ::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::Things::HitType, int32_t, bool)>::Method((intptr_t)1326, __t23, [__t23](::ProjectZ::InGame::GameObjects::Base::GameObject* __a0, ::Microsoft::Xna::Framework::Vector2 __a1, ::ProjectZ::InGame::Things::HitType __a2, int32_t __a3, bool __a4) -> ::ProjectZ::InGame::Things::Values_HitCollision { return __t23->OnHit(__a0, __a1, __a2, __a3, __a4); }); }())); (__t24->BoomerangMultiplier = true); return __t24; }()))); this->AddComponent(__t21, __t22); }());
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_body));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::AiComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_aiComponent));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BaseAnimationComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(animationComponent));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawComponent>())->__ctor_BodyComponent_CSprite_i(this->_body, this->_sprite, ::ProjectZ::InGame::Things::Values::LayerPlayer)));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawShadowComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DrawShadowCSpriteComponent>())->__ctor(this->_sprite)));
    (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Things::ObjSpriteShadow>())->__ctor_Map_GameObject_i_s(map, static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this), ::ProjectZ::InGame::Things::Values::LayerPlayer, __S(924));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyZombie::Reset() -> void {
    (this->_sprite->IsVisible = false);
    (this->_damageField->IsActive = false);
    this->Map->Objects->DeleteObjects->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyZombie::OnBurn() -> void {
    this->_animator->Pause();
    (this->_damageField->IsActive = false);
    this->set_IsActive(false);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyZombie::InitSpawn() -> void {
    this->_animator->Play_s(__S(752));
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyZombie::UpdateSpawn() -> void {
    if ((!this->_animator->IsPlaying))
    {
        this->_aiComponent->ChangeState(__S(1049), false);
    }
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyZombie::InitWalking() -> void {
    if ((this->_animator->get_CurrentFrameIndex() > 0))
    {
        (this->_damageState->IsActive = true);
    }
    (this->_damageField->IsActive = true);
    this->_animator->Play_s(__S(232));
    ::Microsoft::Xna::Framework::Vector2 walkDirection = (::ProjectZ::InGame::Map::MapManager::ObjLink->get_Position() - this->EntityPosition->get_Position());
    if ((walkDirection != ::Microsoft::Xna::Framework::Vector2::get_Zero()))
    {
        (walkDirection).Normalize();
    }
    (this->_body->VelocityTarget = ((walkDirection * static_cast<float>(::ProjectZ::Game1::RandomNumber->Next(50, 80))) / 100.0f));
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyZombie::InitDespawning() -> void {
    this->_animator->Play_s(__S(758));
    (this->_body->Velocity = ::Microsoft::Xna::Framework::Vector3::get_Zero());
    (this->_body->VelocityTarget = ::Microsoft::Xna::Framework::Vector2::get_Zero());
    (this->_damageField->IsActive = false);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyZombie::UpdateDespawning() -> void {
    if ((this->_animator->get_CurrentFrameIndex() > 0))
    {
        (this->_damageState->IsActive = false);
    }
    if ((!this->_animator->IsPlaying))
    {
        this->Map->Objects->DeleteObjects->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
    }
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyZombie::OnPush(::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType type) -> bool {
    if (::System::String::op_Equality(this->_aiComponent->CurrentStateId, __S(758)))
    {
        return false;
    }
    if ((type == ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType::Impact))
    {
        (this->_body->Velocity = ::Microsoft::Xna::Framework::Vector3(((direction).X * 2.5f), ((direction).Y * 2.5f), (this->_body->Velocity).Z));
    }
    return true;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyZombie::OnCollision(::ProjectZ::InGame::Things::Values_BodyCollision direction) -> void {
    if (::System::String::op_Equality(this->_aiComponent->CurrentStateId, __S(1049)))
    {
        if (((((direction & ::ProjectZ::InGame::Things::Values_BodyCollision::Horizontal) != static_cast<::ProjectZ::InGame::Things::Values_BodyCollision>(0)) && (::System::Math::Abs((this->_body->VelocityTarget).X) > (::System::Math::Abs((this->_body->VelocityTarget).Y) * 3.0f))) || (((direction & ::ProjectZ::InGame::Things::Values_BodyCollision::Vertical) != static_cast<::ProjectZ::InGame::Things::Values_BodyCollision>(0)) && (::System::Math::Abs((this->_body->VelocityTarget).Y) > (::System::Math::Abs((this->_body->VelocityTarget).X) * 3.0f)))))
        {
            this->_aiComponent->ChangeState(__S(758), false);
        }
    }
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyZombie::OnHoleAbsorb() -> void {
    (this->_animator->SpeedMultiplier = 2.0f);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyZombie::OnHit(::ProjectZ::InGame::GameObjects::Base::GameObject* gameObject, ::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::Things::HitType hitType, int32_t damage, bool pieceOfPower) -> ::ProjectZ::InGame::Things::Values_HitCollision {
    ::ProjectZ::InGame::Things::Values_HitCollision hit = this->_damageState->OnHit(gameObject, direction, hitType, damage, pieceOfPower);
    if ((this->_damageState->CurrentLives <= 0))
    {
        (this->_damageField->IsActive = false);
        (this->_hitComponent->IsActive = false);
        (this->_pushComponent->IsActive = false);
    }
    return hit;
}

// ---- MBossStoneHinoxStone.cs
auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossStoneHinoxStone::__ctor(::ProjectZ::InGame::Map::Map* map, ::ProjectZ::InGame::GameObjects::MidBoss::MBossStoneHinox* owner, ::Microsoft::Xna::Framework::Vector3 position, ::Microsoft::Xna::Framework::Vector3 direction, int32_t centerX) -> ::ProjectZ::InGame::GameObjects::MidBoss::MBossStoneHinoxStone* {
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->Tags = ::ProjectZ::InGame::Things::Values_GameObjectTag::Enemy);
    (this->_owner = owner);
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f((position).X, (position).Y, (position).Z));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(-8, -32, 16, 32));
    (this->_centerX = centerX);
    (this->_spawnY = static_cast<int32_t>((this->EntityPosition->get_Position()).Y));
    (this->_sprite = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_s_CPosition_Vector2(__S(2510), this->EntityPosition, ::Microsoft::Xna::Framework::Vector2(-8.0f, -16.0f)));
    (this->_body = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent* { auto __t1 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent>())->__ctor(this->EntityPosition, -6, -12, 12, 12, 8); (__t1->FieldRectangle = owner->get_Body()->FieldRectangle); (__t1->FieldLocked = false); (__t1->MoveCollision = ([&]() { auto __t2 = this; return ::System::Delegate<void(::ProjectZ::InGame::Things::Values_BodyCollision)>::Method((intptr_t)1974, __t2, [__t2](::ProjectZ::InGame::Things::Values_BodyCollision __a0) -> void { __t2->MoveCollision(__a0); }); }())); (__t1->CollisionTypes = ::ProjectZ::InGame::Things::Values_CollisionTypes::None); (__t1->Gravity = -0.1f); (__t1->DragAir = 1.0f); (__t1->Bounciness = 0.85f); return __t1; }()));
    (this->_body->Velocity = direction);
    (this->_sprite->SpriteEffect = static_cast<::Microsoft::Xna::Framework::Graphics::SpriteEffects>(::ProjectZ::Game1::RandomNumber->Next(0, 4)));
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* hitBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, -7.0f, -14.0f, 0.0f, 14.0f, 14.0f, 8.0f, true);
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent>())->__ctor(hitBox, ::ProjectZ::InGame::Things::HitType::Enemy, 2)));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent>())->__ctor(hitBox, ([&]() { auto __t3 = this; return ::System::Delegate<::ProjectZ::InGame::Things::Values_HitCollision(::ProjectZ::InGame::GameObjects::Base::GameObject*, ::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::Things::HitType, int32_t, bool)>::Method((intptr_t)1975, __t3, [__t3](::ProjectZ::InGame::GameObjects::Base::GameObject* __a0, ::Microsoft::Xna::Framework::Vector2 __a1, ::ProjectZ::InGame::Things::HitType __a2, int32_t __a3, bool __a4) -> ::ProjectZ::InGame::Things::Values_HitCollision { return __t3->OnHit(__a0, __a1, __a2, __a3, __a4); }); }()))));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_body));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DrawCSpriteComponent>())->__ctor(this->_sprite, ::ProjectZ::InGame::Things::Values::LayerPlayer)));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawShadowComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DrawShadowSpriteComponent>())->__ctor_CSprite_Texture2D_CPosition_Rectangle_Vector2_i_i(this->_sprite, ::ProjectZ::InGame::Graphics::Resources::SprShadow, this->EntityPosition, ::Microsoft::Xna::Framework::Rectangle(0, 0, 65, 66), ::Microsoft::Xna::Framework::Vector2(-6.0f, -6.0f), 12, 6)));
    (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Things::ObjSpriteShadow>())->__ctor_Map_GameObject_i_s(map, static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this), ::ProjectZ::InGame::Things::Values::LayerPlayer, __S(924));
    this->Map->Objects->RegisterAlwaysAnimateObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossStoneHinoxStone::MoveCollision(::ProjectZ::InGame::Things::Values_BodyCollision collisionType) -> void {
    (this->_collisionCount++);
    if (((collisionType & ::ProjectZ::InGame::Things::Values_BodyCollision::Floor) != static_cast<::ProjectZ::InGame::Things::Values_BodyCollision>(0)))
    {
        ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(841), true, 1.0f, 0.0f, false, 0.0f);
    }
    if (((this->_collisionCount > 3) || (this->EntityPosition->get_Y() > static_cast<float>(((this->_spawnY + ::ProjectZ::InGame::Things::Values::FieldHeight) - 32)))))
    {
        this->_owner->HinoxStones->Remove(this);
        this->Map->Objects->DeleteObjects->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
        return;
    }
    ((this->_body->Velocity).X = (-1.0f + (static_cast<float>(::ProjectZ::Game1::RandomNumber->Next(0, 100)) / 50.0f)));
    if ((::System::MathF::Abs((this->EntityPosition->get_X() - static_cast<float>(this->_centerX))) > 64.0f))
    {
        ((this->_body->Velocity).X = static_cast<float>(::System::MathF::Sign((static_cast<float>(this->_centerX) - this->EntityPosition->get_X()))));
    }
    ((this->_body->Velocity).Z = (static_cast<float>(::ProjectZ::Game1::RandomNumber->Next(75, 125)) / 50.0f));
    (this->_sprite->SpriteEffect ^= static_cast<::Microsoft::Xna::Framework::Graphics::SpriteEffects>(1));
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossStoneHinoxStone::DestroyStone() -> void {
    ::ProjectZ::InGame::GameObjects::Effects::ObjAnimator* explosionAnimation = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Effects::ObjAnimator>())->__ctor_Map_i_i_i_s_s_b(this->Map, (static_cast<int32_t>(this->EntityPosition->get_X()) - 8), (static_cast<int32_t>(this->EntityPosition->get_Y()) - 26), ::ProjectZ::InGame::Things::Values::LayerTop, __S(688), __S(196), true);
    this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(explosionAnimation));
    this->Map->Objects->DeleteObjects->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
    this->_owner->HinoxStones->Remove(this);
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossStoneHinoxStone::OnHit(::ProjectZ::InGame::GameObjects::Base::GameObject* gameObject, ::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::Things::HitType hitType, int32_t damage, bool pieceOfPower) -> ::ProjectZ::InGame::Things::Values_HitCollision {
    return ::ProjectZ::InGame::Things::Values_HitCollision::RepellingParticle;
}

// ---- ObjBat.cs
auto ::ProjectZ::InGame::GameObjects::NPCs::ObjBat::__ctor_0() -> ::ProjectZ::InGame::GameObjects::NPCs::ObjBat* {
    this->_thunderTop = ::Microsoft::Xna::Framework::Rectangle(444, 118, 14, 16);
    this->_thunderBottom = ::Microsoft::Xna::Framework::Rectangle(476, 107, 32, 32);
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_s(__S(2527));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjBat::__ctor_Map_i_i_s(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY, ::System::String* strKey) -> ::ProjectZ::InGame::GameObjects::NPCs::ObjBat* {
    this->_thunderTop = ::Microsoft::Xna::Framework::Rectangle(444, 118, 14, 16);
    this->_thunderBottom = ::Microsoft::Xna::Framework::Rectangle(476, 107, 32, 32);
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>((posX + 8)), static_cast<float>((posY + 8)), 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(-8, -8, 16, 16));
    (this->_strKey = strKey);
    if (((!::System::String::IsNullOrEmpty(this->_strKey)) && ::System::String::op_Equality(::ProjectZ::Game1::GameManager->SaveManager->GetString_s(this->_strKey), __S(73))))
    {
        (this->IsDead = true);
        return this;
    }
    (this->_animator = ::ProjectZ::InGame::SaveLoad::AnimatorSaveLoad::LoadAnimator(__S(2528), false));
    this->_animator->Play_s(__S(752));
    (this->_spawnPosition = ::Microsoft::Xna::Framework::Vector2(static_cast<float>((posX + 8)), static_cast<float>((posY + 8))));
    (this->_goalPosition = ::Microsoft::Xna::Framework::Vector2((this->_spawnPosition).X, ((this->_spawnPosition).Y - 35.0f)));
    (this->_sprite = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite* { auto __t1 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_CPosition(this->EntityPosition); (__t1->IsVisible = false); return __t1; }()));
    ::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent* animationComponent = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent* { auto __t2 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent>())->__ctor(this->_animator, this->_sprite, ::Microsoft::Xna::Framework::Vector2::get_Zero()); (__t2->UpdateWithOpenDialog = true); return __t2; }());
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateIdle = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0();
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateSpawning = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t4 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t3 = this; return ::System::Delegate<void()>::Method((intptr_t)1991, __t3, [__t3]() -> void { __t3->UpdateLockPlayer(); }); }())); (__t4->Init = ([&]() { auto __t5 = this; return ::System::Delegate<void()>::Method((intptr_t)1992, __t5, [__t5]() -> void { __t5->InitSpawn(); }); }())); return __t4; }());
    stateSpawning->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown>())->__ctor(2500, ([&]() { auto __t6 = this; return ::System::Delegate<void(double)>::Method((intptr_t)1993, __t6, [__t6](double __a0) -> void { __t6->TickSpawn(__a0); }); }()), ::System::Delegate<void()>::New({static_cast<::System::Object*>(this)}, [=, this]() -> void
        {
            this->TickSpawn(0.0);
            return;
        }), true)));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateWaiting = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t7 = this; return ::System::Delegate<void()>::Method((intptr_t)1991, __t7, [__t7]() -> void { __t7->UpdateLockPlayer(); }); }()));
    stateWaiting->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown>())->__ctor(1500, static_cast<::System::Delegate<void(double)>*>(nullptr), ([&]() { auto __t8 = this; return ::System::Delegate<void()>::Method((intptr_t)1994, __t8, [__t8]() -> void { __t8->ToBat(); }); }()), true)));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateBat = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t9 = this; return ::System::Delegate<void()>::Method((intptr_t)1991, __t9, [__t9]() -> void { __t9->UpdateLockPlayer(); }); }()));
    stateBat->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown>())->__ctor(1300, static_cast<::System::Delegate<void(double)>*>(nullptr), ([&]() { auto __t10 = this; return ::System::Delegate<void()>::Method((intptr_t)1995, __t10, [__t10]() -> void { __t10->StartDialog(); }); }()), true)));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateThunder = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t11 = this; return ::System::Delegate<void()>::Method((intptr_t)1996, __t11, [__t11]() -> void { __t11->UpdateThunder(); }); }()));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* statePreDespawn = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t12 = this; return ::System::Delegate<void()>::Method((intptr_t)1991, __t12, [__t12]() -> void { __t12->UpdateLockPlayer(); }); }()));
    statePreDespawn->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown>())->__ctor(125, static_cast<::System::Delegate<void(double)>*>(nullptr), ::System::Delegate<void()>::New({static_cast<::System::Object*>(this)}, [=, this]() -> void
        {
            this->_aiComponent->ChangeState(__S(758), false);
            return;
        }), true)));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateDespawn = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t13 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0(); (__t13->Init = ([&]() { auto __t14 = this; return ::System::Delegate<void()>::Method((intptr_t)1997, __t14, [__t14]() -> void { __t14->InitDespawn(); }); }())); return __t13; }());
    stateDespawn->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown>())->__ctor(750, ([&]() { auto __t15 = this; return ::System::Delegate<void(double)>::Method((intptr_t)1998, __t15, [__t15](double __a0) -> void { __t15->TickDespawn(__a0); }); }()), ::System::Delegate<void()>::New({static_cast<::System::Object*>(this)}, [=, this]() -> void
        {
            this->TickDespawn(0.0);
            return;
        }), true)));
    (this->_aiComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AiComponent>())->__ctor());
    this->_aiComponent->States->Add(__S(96), stateIdle);
    this->_aiComponent->States->Add(__S(723), stateSpawning);
    this->_aiComponent->States->Add(__S(708), stateWaiting);
    this->_aiComponent->States->Add(__S(884), stateBat);
    this->_aiComponent->States->Add(__S(2529), stateThunder);
    this->_aiComponent->States->Add(__S(1244), statePreDespawn);
    this->_aiComponent->States->Add(__S(758), stateDespawn);
    this->_aiComponent->ChangeState(__S(96), false);
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* hitBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, -8.0f, -8.0f, 0.0f, 16.0f, 16.0f, 8.0f, false);
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent>())->__ctor(hitBox, ([&]() { auto __t16 = this; return ::System::Delegate<::ProjectZ::InGame::Things::Values_HitCollision(::ProjectZ::InGame::GameObjects::Base::GameObject*, ::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::Things::HitType, int32_t, bool)>::Method((intptr_t)1999, __t16, [__t16](::ProjectZ::InGame::GameObjects::Base::GameObject* __a0, ::Microsoft::Xna::Framework::Vector2 __a1, ::ProjectZ::InGame::Things::HitType __a2, int32_t __a3, bool __a4) -> ::ProjectZ::InGame::Things::Values_HitCollision { return __t16->OnHit(__a0, __a1, __a2, __a3, __a4); }); }()))));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BaseAnimationComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(animationComponent));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::AiComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_aiComponent));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent>())->__ctor_DrawTemplate_i_CPosition(([&]() { auto __t17 = this; return ::System::Delegate<void(::Microsoft::Xna::Framework::Graphics::SpriteBatch*)>::Method((intptr_t)2000, __t17, [__t17](::Microsoft::Xna::Framework::Graphics::SpriteBatch* __a0) -> void { __t17->Draw(__a0); }); }()), ::ProjectZ::InGame::Things::Values::LayerPlayer, this->EntityPosition)));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::KeyChangeListenerComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::KeyChangeListenerComponent>())->__ctor_KeyChangeTemplate(([&]() { auto __t18 = this; return ::System::Delegate<void()>::Method((intptr_t)2001, __t18, [__t18]() -> void { __t18->OnKeyChange(); }); }()))));
    ::ProjectZ::Game1::GameManager->SaveManager->SetString(__S(2530), __S(7));
    (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Things::ObjSpriteShadow>())->__ctor_Map_GameObject_i_s(map, static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this), ::ProjectZ::InGame::Things::Values::LayerPlayer, __S(924));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjBat::OnKeyChange() -> void {
    ::System::String* thunderState = ::ProjectZ::Game1::GameManager->SaveManager->GetString_s(__S(2530));
    if ((::System::String::op_Equality(this->_aiComponent->CurrentStateId, __S(884)) && ::System::String::op_Equality(thunderState, __S(73))))
    {
        this->ToThunder();
    }
    else
    {
        if ((::System::String::op_Equality(this->_aiComponent->CurrentStateId, __S(2529)) && ::System::String::op_Equality(thunderState, __S(7))))
        {
            this->EndThunder();
        }
    }
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjBat::OnHit(::ProjectZ::InGame::GameObjects::Base::GameObject* gameObject, ::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::Things::HitType hitType, int32_t damage, bool pieceOfPower) -> ::ProjectZ::InGame::Things::Values_HitCollision {
    if ((::System::String::op_Equality(this->_aiComponent->CurrentStateId, __S(96)) && (hitType == ::ProjectZ::InGame::Things::HitType::MagicPowder)))
    {
        this->_aiComponent->ChangeState(__S(723), false);
        return ::ProjectZ::InGame::Things::Values_HitCollision::Enemy;
    }
    return ::ProjectZ::InGame::Things::Values_HitCollision::None;
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjBat::InitSpawn() -> void {
    ::ProjectZ::InGame::SaveLoad::SaveGameSaveLoad::FillSaveState_GameManager(::ProjectZ::Game1::GameManager);
    ::ProjectZ::Game1::GameManager->SaveManager->EnableHistory();
    if ((!::System::String::IsNullOrEmpty(this->_strKey)))
    {
        ::ProjectZ::Game1::GameManager->SaveManager->SetString(this->_strKey, __S(73));
    }
    ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(913), true, 1.0f, 0.0f, false, 0.0f);
    (this->_sprite->IsVisible = true);
    ::ProjectZ::InGame::GameObjects::Effects::ObjAnimator* objAnimation = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Effects::ObjAnimator>())->__ctor_Map_i_i_i_s_s_b(this->Map, (static_cast<int32_t>((this->_spawnPosition).X) - 8), (static_cast<int32_t>((this->_spawnPosition).Y) - 8), ::ProjectZ::InGame::Things::Values::LayerBottom, __S(688), __S(196), true);
    this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(objAnimation));
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjBat::TickSpawn(double time_) -> void {
    if ((time_ > 0.0))
    {
        float amount = static_cast<float>((time_ / 2500.0));
        ::Microsoft::Xna::Framework::Vector2 newPosition = ::Microsoft::Xna::Framework::Vector2::Lerp(this->_goalPosition, this->_spawnPosition, amount);
        ((newPosition).X -= (::System::MathF::Sin((((amount * 2.0f) * 3.1415927f) * 4.5f)) * 1.5f));
        this->EntityPosition->Set_Vector2(newPosition);
    }
    else
    {
        this->EntityPosition->Set_Vector2(this->_goalPosition);
        this->_aiComponent->ChangeState(__S(708), false);
    }
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjBat::UpdateLockPlayer() -> void {
    ::ProjectZ::InGame::Map::MapManager::ObjLink->LockPlayer();
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjBat::ToBat() -> void {
    this->_aiComponent->ChangeState(__S(884), false);
    this->_animator->Play_s(__S(884));
    ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(333), true, 1.0f, 0.0f, false, 0.0f);
    ::ProjectZ::InGame::GameObjects::Effects::ObjAnimator* objAnimation = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Effects::ObjAnimator>())->__ctor_Map_i_i_i_s_s_b(this->Map, static_cast<int32_t>(this->EntityPosition->get_X()), static_cast<int32_t>(this->EntityPosition->get_Y()), ::ProjectZ::InGame::Things::Values::LayerTop, __S(2351), __S(196), true);
    this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(objAnimation));
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjBat::StartDialog() -> void {
    ::ProjectZ::Game1::GameManager->StartDialogPath(__S(2209));
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjBat::ToThunder() -> void {
    this->_aiComponent->ChangeState(__S(2529), false);
    this->_animator->Play_s(__S(236));
    (this->_showThunder = true);
    ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(2531), true, 1.0f, 0.0f, false, 0.0f);
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjBat::UpdateThunder() -> void {
    if (this->_showThunder)
    {
        (this->_punishCount += ::ProjectZ::Game1::DeltaTime);
        if ((!::ProjectZ::InGame::Things::GameSettings::EpilepsySafe))
        {
            (::ProjectZ::Game1::GameManager->UseShockEffect = (::System::fmod_(this->_punishCount, 100.0f) < 50.0f));
        }
    }
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjBat::EndThunder() -> void {
    this->_aiComponent->ChangeState(__S(1244), false);
    this->_animator->Play_s(__S(884));
    (this->_showThunder = false);
    (::ProjectZ::Game1::GameManager->UseShockEffect = false);
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjBat::InitDespawn() -> void {
    ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(1649), true, 1.0f, 0.0f, false, 0.0f);
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjBat::TickDespawn(double state) -> void {
    if ((state > 0.0))
    {
        float amount = static_cast<float>((state / 750.0));
        ::Microsoft::Xna::Framework::Vector2 newPosition = ::Microsoft::Xna::Framework::Vector2::Lerp(::Microsoft::Xna::Framework::Vector2((this->_goalPosition).X, ((this->_goalPosition).Y - 32.0f)), this->_goalPosition, ::System::MathF::Sin((amount * 1.5707964f)));
        this->EntityPosition->Set_Vector2(newPosition);
        (this->_sprite->Color = (::Microsoft::Xna::Framework::Color::get_White() * static_cast<float>(::System::Math::Clamp((static_cast<double>(amount) / 0.25), 0.0, 1.0))));
    }
    else
    {
        this->Map->Objects->DeleteObjects->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
    }
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjBat::Draw(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch) -> void {
    this->_sprite->Draw(spriteBatch);
    if ((!this->_showThunder))
    {
        return;
    }
    int32_t offsetY = 3;
    bool animationOffset = (::System::fmod_(this->_punishCount, 133.0f) < 66.0f);
    if ((this->_punishCount > 0.0f))
    {
        spriteBatch->Draw(::ProjectZ::InGame::Graphics::Resources::SprNpCs, ::Microsoft::Xna::Framework::Vector2((this->EntityPosition->get_X() - 7.0f), (this->EntityPosition->get_Y() + static_cast<float>(offsetY))), ::System::Nullable<::Microsoft::Xna::Framework::Rectangle>((::Microsoft::Xna::Framework::Rectangle)(::Microsoft::Xna::Framework::Rectangle(((this->_thunderTop).X + (animationOffset ? ((this->_thunderTop).Width + 1) : 0)), (this->_thunderTop).Y, (this->_thunderTop).Width, (this->_thunderTop).Height))), ::Microsoft::Xna::Framework::Color::get_White());
    }
    if ((this->_punishCount > 66.0f))
    {
        spriteBatch->Draw(::ProjectZ::InGame::Graphics::Resources::SprNpCs, ::Microsoft::Xna::Framework::Vector2((this->EntityPosition->get_X() - 7.0f), ((this->EntityPosition->get_Y() + static_cast<float>(offsetY)) + 16.0f)), ::System::Nullable<::Microsoft::Xna::Framework::Rectangle>((::Microsoft::Xna::Framework::Rectangle)(::Microsoft::Xna::Framework::Rectangle(((this->_thunderTop).X + (animationOffset ? ((this->_thunderTop).Width + 1) : 0)), (this->_thunderTop).Y, (this->_thunderTop).Width, (this->_thunderTop).Height))), ::Microsoft::Xna::Framework::Color::get_White());
    }
    if ((this->_punishCount > 133.0f))
    {
        spriteBatch->Draw(::ProjectZ::InGame::Graphics::Resources::SprNpCs, ::Microsoft::Xna::Framework::Vector2((this->EntityPosition->get_X() - 16.0f), ((this->EntityPosition->get_Y() + static_cast<float>(offsetY)) + 32.0f)), ::System::Nullable<::Microsoft::Xna::Framework::Rectangle>((::Microsoft::Xna::Framework::Rectangle)(::Microsoft::Xna::Framework::Rectangle(((this->_thunderBottom).X + (animationOffset ? ((this->_thunderBottom).Width + 1) : 0)), (this->_thunderBottom).Y, (this->_thunderBottom).Width, (this->_thunderBottom).Height))), ::Microsoft::Xna::Framework::Color::get_White());
    }
}

// ---- ObjMamu.cs
auto ::ProjectZ::InGame::GameObjects::NPCs::ObjMamu::__ctor_0() -> ::ProjectZ::InGame::GameObjects::NPCs::ObjMamu* {
    this->_lamps = ::System::gc_new<::System::Collections::Generic::List<::ProjectZ::InGame::GameObjects::Things::ObjLamp*>>();
    this->_spotLights = ::System::gc_new<::System::Collections::Generic::List<::ProjectZ::InGame::GameObjects::Things::ObjLight*>>();
    this->_songKeyframes = ::System::Array<::ProjectZ::InGame::GameObjects::NPCs::ObjMamu_AnimationKeyframe>::Of({::ProjectZ::InGame::GameObjects::NPCs::ObjMamu_AnimationKeyframe(0.0f, __S(96), __S(96), __S(1002)), ::ProjectZ::InGame::GameObjects::NPCs::ObjMamu_AnimationKeyframe(0.9f, __S(1002), __S(96), __S(1002)), ::ProjectZ::InGame::GameObjects::NPCs::ObjMamu_AnimationKeyframe(1.85f, __S(1002), __S(1002), __S(1002)), ::ProjectZ::InGame::GameObjects::NPCs::ObjMamu_AnimationKeyframe(3.2f, __S(1002), __S(1002), __S(2665)), ::ProjectZ::InGame::GameObjects::NPCs::ObjMamu_AnimationKeyframe(3.75f, __S(96), __S(96), __S(1001)), ::ProjectZ::InGame::GameObjects::NPCs::ObjMamu_AnimationKeyframe(4.2f, __S(96), __S(96), __S(2666)), ::ProjectZ::InGame::GameObjects::NPCs::ObjMamu_AnimationKeyframe(4.7f, __S(1001), __S(96), __S(1002)), ::ProjectZ::InGame::GameObjects::NPCs::ObjMamu_AnimationKeyframe(5.15f, __S(96), __S(96), __S(2665)), ::ProjectZ::InGame::GameObjects::NPCs::ObjMamu_AnimationKeyframe(5.65f, __S(1002), __S(1001), __S(1001)), ::ProjectZ::InGame::GameObjects::NPCs::ObjMamu_AnimationKeyframe(6.1f, __S(96), __S(96), __S(2666)), ::ProjectZ::InGame::GameObjects::NPCs::ObjMamu_AnimationKeyframe(6.55f, __S(1001), __S(1002), __S(1002)), ::ProjectZ::InGame::GameObjects::NPCs::ObjMamu_AnimationKeyframe(7.0f, __S(96), __S(96), __S(2665)), ::ProjectZ::InGame::GameObjects::NPCs::ObjMamu_AnimationKeyframe(7.5f, __S(1002), __S(1001), __S(1001)), ::ProjectZ::InGame::GameObjects::NPCs::ObjMamu_AnimationKeyframe(8.0f, __S(96), __S(96), __S(2666)), ::ProjectZ::InGame::GameObjects::NPCs::ObjMamu_AnimationKeyframe(8.45f, __S(1001), __S(1002), __S(1002)), ::ProjectZ::InGame::GameObjects::NPCs::ObjMamu_AnimationKeyframe(8.9f, __S(96), __S(96), __S(2665)), ::ProjectZ::InGame::GameObjects::NPCs::ObjMamu_AnimationKeyframe(9.4f, __S(1002), __S(1001), __S(1001)), ::ProjectZ::InGame::GameObjects::NPCs::ObjMamu_AnimationKeyframe(9.85f, __S(96), __S(96), __S(2666)), ::ProjectZ::InGame::GameObjects::NPCs::ObjMamu_AnimationKeyframe(10.3f, __S(1001), __S(1002), __S(1002)), ::ProjectZ::InGame::GameObjects::NPCs::ObjMamu_AnimationKeyframe(10.8f, __S(96), __S(96), __S(2665)), ::ProjectZ::InGame::GameObjects::NPCs::ObjMamu_AnimationKeyframe(11.25f, __S(1002), __S(1001), __S(1001)), ::ProjectZ::InGame::GameObjects::NPCs::ObjMamu_AnimationKeyframe(11.7f, __S(96), __S(96), __S(2666)), ::ProjectZ::InGame::GameObjects::NPCs::ObjMamu_AnimationKeyframe(12.2f, __S(1001), __S(1002), __S(1002)), ::ProjectZ::InGame::GameObjects::NPCs::ObjMamu_AnimationKeyframe(12.65f, __S(96), __S(96), __S(1002)), ::ProjectZ::InGame::GameObjects::NPCs::ObjMamu_AnimationKeyframe(13.1f, __S(1002), __S(1001), __S(1002)), ::ProjectZ::InGame::GameObjects::NPCs::ObjMamu_AnimationKeyframe(13.6f, __S(1002), __S(96), __S(1002)), ::ProjectZ::InGame::GameObjects::NPCs::ObjMamu_AnimationKeyframe(14.1f, __S(1002), __S(1002), __S(1002)), ::ProjectZ::InGame::GameObjects::NPCs::ObjMamu_AnimationKeyframe(14.1f, __S(1002), __S(1002), __S(1002)), ::ProjectZ::InGame::GameObjects::NPCs::ObjMamu_AnimationKeyframe(14.5f, __S(1002), __S(1002), __S(2666)), ::ProjectZ::InGame::GameObjects::NPCs::ObjMamu_AnimationKeyframe(15.0f, __S(96), __S(96), __S(1002)), ::ProjectZ::InGame::GameObjects::NPCs::ObjMamu_AnimationKeyframe(15.45f, __S(96), __S(96), __S(2665)), ::ProjectZ::InGame::GameObjects::NPCs::ObjMamu_AnimationKeyframe(15.95f, __S(1002), __S(96), __S(1001)), ::ProjectZ::InGame::GameObjects::NPCs::ObjMamu_AnimationKeyframe(16.4f, __S(96), __S(96), __S(2666)), ::ProjectZ::InGame::GameObjects::NPCs::ObjMamu_AnimationKeyframe(16.85f, __S(1001), __S(1002), __S(1002)), ::ProjectZ::InGame::GameObjects::NPCs::ObjMamu_AnimationKeyframe(17.35f, __S(96), __S(96), __S(2665)), ::ProjectZ::InGame::GameObjects::NPCs::ObjMamu_AnimationKeyframe(17.8f, __S(1002), __S(1001), __S(1001)), ::ProjectZ::InGame::GameObjects::NPCs::ObjMamu_AnimationKeyframe(18.3f, __S(96), __S(96), __S(2666)), ::ProjectZ::InGame::GameObjects::NPCs::ObjMamu_AnimationKeyframe(18.75f, __S(1001), __S(1002), __S(1002)), ::ProjectZ::InGame::GameObjects::NPCs::ObjMamu_AnimationKeyframe(19.3f, __S(96), __S(96), __S(2665)), ::ProjectZ::InGame::GameObjects::NPCs::ObjMamu_AnimationKeyframe(19.7f, __S(1002), __S(1001), __S(1001)), ::ProjectZ::InGame::GameObjects::NPCs::ObjMamu_AnimationKeyframe(20.15f, __S(96), __S(96), __S(2666)), ::ProjectZ::InGame::GameObjects::NPCs::ObjMamu_AnimationKeyframe(20.6f, __S(1001), __S(1002), __S(1002)), ::ProjectZ::InGame::GameObjects::NPCs::ObjMamu_AnimationKeyframe(21.1f, __S(96), __S(96), __S(2665)), ::ProjectZ::InGame::GameObjects::NPCs::ObjMamu_AnimationKeyframe(21.55f, __S(1002), __S(1001), __S(1001)), ::ProjectZ::InGame::GameObjects::NPCs::ObjMamu_AnimationKeyframe(22.0f, __S(96), __S(96), __S(2666)), ::ProjectZ::InGame::GameObjects::NPCs::ObjMamu_AnimationKeyframe(22.5f, __S(1001), __S(1002), __S(1002)), ::ProjectZ::InGame::GameObjects::NPCs::ObjMamu_AnimationKeyframe(22.95f, __S(96), __S(96), __S(2665)), ::ProjectZ::InGame::GameObjects::NPCs::ObjMamu_AnimationKeyframe(23.4f, __S(1002), __S(1001), __S(1001)), ::ProjectZ::InGame::GameObjects::NPCs::ObjMamu_AnimationKeyframe(23.9f, __S(96), __S(96), __S(1001)), ::ProjectZ::InGame::GameObjects::NPCs::ObjMamu_AnimationKeyframe(24.4f, __S(1001), __S(1002), __S(1001)), ::ProjectZ::InGame::GameObjects::NPCs::ObjMamu_AnimationKeyframe(24.85f, __S(1001), __S(96), __S(1001)), ::ProjectZ::InGame::GameObjects::NPCs::ObjMamu_AnimationKeyframe(25.3f, __S(1001), __S(1001), __S(1001)), ::ProjectZ::InGame::GameObjects::NPCs::ObjMamu_AnimationKeyframe(26.3f, __S(96), __S(96), __S(96))});
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_s(__S(2184));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjMamu::__ctor_Map_i_i_s(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY, ::System::String* saveKey) -> ::ProjectZ::InGame::GameObjects::NPCs::ObjMamu* {
    this->_lamps = ::System::gc_new<::System::Collections::Generic::List<::ProjectZ::InGame::GameObjects::Things::ObjLamp*>>();
    this->_spotLights = ::System::gc_new<::System::Collections::Generic::List<::ProjectZ::InGame::GameObjects::Things::ObjLight*>>();
    this->_songKeyframes = ::System::Array<::ProjectZ::InGame::GameObjects::NPCs::ObjMamu_AnimationKeyframe>::Of({::ProjectZ::InGame::GameObjects::NPCs::ObjMamu_AnimationKeyframe(0.0f, __S(96), __S(96), __S(1002)), ::ProjectZ::InGame::GameObjects::NPCs::ObjMamu_AnimationKeyframe(0.9f, __S(1002), __S(96), __S(1002)), ::ProjectZ::InGame::GameObjects::NPCs::ObjMamu_AnimationKeyframe(1.85f, __S(1002), __S(1002), __S(1002)), ::ProjectZ::InGame::GameObjects::NPCs::ObjMamu_AnimationKeyframe(3.2f, __S(1002), __S(1002), __S(2665)), ::ProjectZ::InGame::GameObjects::NPCs::ObjMamu_AnimationKeyframe(3.75f, __S(96), __S(96), __S(1001)), ::ProjectZ::InGame::GameObjects::NPCs::ObjMamu_AnimationKeyframe(4.2f, __S(96), __S(96), __S(2666)), ::ProjectZ::InGame::GameObjects::NPCs::ObjMamu_AnimationKeyframe(4.7f, __S(1001), __S(96), __S(1002)), ::ProjectZ::InGame::GameObjects::NPCs::ObjMamu_AnimationKeyframe(5.15f, __S(96), __S(96), __S(2665)), ::ProjectZ::InGame::GameObjects::NPCs::ObjMamu_AnimationKeyframe(5.65f, __S(1002), __S(1001), __S(1001)), ::ProjectZ::InGame::GameObjects::NPCs::ObjMamu_AnimationKeyframe(6.1f, __S(96), __S(96), __S(2666)), ::ProjectZ::InGame::GameObjects::NPCs::ObjMamu_AnimationKeyframe(6.55f, __S(1001), __S(1002), __S(1002)), ::ProjectZ::InGame::GameObjects::NPCs::ObjMamu_AnimationKeyframe(7.0f, __S(96), __S(96), __S(2665)), ::ProjectZ::InGame::GameObjects::NPCs::ObjMamu_AnimationKeyframe(7.5f, __S(1002), __S(1001), __S(1001)), ::ProjectZ::InGame::GameObjects::NPCs::ObjMamu_AnimationKeyframe(8.0f, __S(96), __S(96), __S(2666)), ::ProjectZ::InGame::GameObjects::NPCs::ObjMamu_AnimationKeyframe(8.45f, __S(1001), __S(1002), __S(1002)), ::ProjectZ::InGame::GameObjects::NPCs::ObjMamu_AnimationKeyframe(8.9f, __S(96), __S(96), __S(2665)), ::ProjectZ::InGame::GameObjects::NPCs::ObjMamu_AnimationKeyframe(9.4f, __S(1002), __S(1001), __S(1001)), ::ProjectZ::InGame::GameObjects::NPCs::ObjMamu_AnimationKeyframe(9.85f, __S(96), __S(96), __S(2666)), ::ProjectZ::InGame::GameObjects::NPCs::ObjMamu_AnimationKeyframe(10.3f, __S(1001), __S(1002), __S(1002)), ::ProjectZ::InGame::GameObjects::NPCs::ObjMamu_AnimationKeyframe(10.8f, __S(96), __S(96), __S(2665)), ::ProjectZ::InGame::GameObjects::NPCs::ObjMamu_AnimationKeyframe(11.25f, __S(1002), __S(1001), __S(1001)), ::ProjectZ::InGame::GameObjects::NPCs::ObjMamu_AnimationKeyframe(11.7f, __S(96), __S(96), __S(2666)), ::ProjectZ::InGame::GameObjects::NPCs::ObjMamu_AnimationKeyframe(12.2f, __S(1001), __S(1002), __S(1002)), ::ProjectZ::InGame::GameObjects::NPCs::ObjMamu_AnimationKeyframe(12.65f, __S(96), __S(96), __S(1002)), ::ProjectZ::InGame::GameObjects::NPCs::ObjMamu_AnimationKeyframe(13.1f, __S(1002), __S(1001), __S(1002)), ::ProjectZ::InGame::GameObjects::NPCs::ObjMamu_AnimationKeyframe(13.6f, __S(1002), __S(96), __S(1002)), ::ProjectZ::InGame::GameObjects::NPCs::ObjMamu_AnimationKeyframe(14.1f, __S(1002), __S(1002), __S(1002)), ::ProjectZ::InGame::GameObjects::NPCs::ObjMamu_AnimationKeyframe(14.1f, __S(1002), __S(1002), __S(1002)), ::ProjectZ::InGame::GameObjects::NPCs::ObjMamu_AnimationKeyframe(14.5f, __S(1002), __S(1002), __S(2666)), ::ProjectZ::InGame::GameObjects::NPCs::ObjMamu_AnimationKeyframe(15.0f, __S(96), __S(96), __S(1002)), ::ProjectZ::InGame::GameObjects::NPCs::ObjMamu_AnimationKeyframe(15.45f, __S(96), __S(96), __S(2665)), ::ProjectZ::InGame::GameObjects::NPCs::ObjMamu_AnimationKeyframe(15.95f, __S(1002), __S(96), __S(1001)), ::ProjectZ::InGame::GameObjects::NPCs::ObjMamu_AnimationKeyframe(16.4f, __S(96), __S(96), __S(2666)), ::ProjectZ::InGame::GameObjects::NPCs::ObjMamu_AnimationKeyframe(16.85f, __S(1001), __S(1002), __S(1002)), ::ProjectZ::InGame::GameObjects::NPCs::ObjMamu_AnimationKeyframe(17.35f, __S(96), __S(96), __S(2665)), ::ProjectZ::InGame::GameObjects::NPCs::ObjMamu_AnimationKeyframe(17.8f, __S(1002), __S(1001), __S(1001)), ::ProjectZ::InGame::GameObjects::NPCs::ObjMamu_AnimationKeyframe(18.3f, __S(96), __S(96), __S(2666)), ::ProjectZ::InGame::GameObjects::NPCs::ObjMamu_AnimationKeyframe(18.75f, __S(1001), __S(1002), __S(1002)), ::ProjectZ::InGame::GameObjects::NPCs::ObjMamu_AnimationKeyframe(19.3f, __S(96), __S(96), __S(2665)), ::ProjectZ::InGame::GameObjects::NPCs::ObjMamu_AnimationKeyframe(19.7f, __S(1002), __S(1001), __S(1001)), ::ProjectZ::InGame::GameObjects::NPCs::ObjMamu_AnimationKeyframe(20.15f, __S(96), __S(96), __S(2666)), ::ProjectZ::InGame::GameObjects::NPCs::ObjMamu_AnimationKeyframe(20.6f, __S(1001), __S(1002), __S(1002)), ::ProjectZ::InGame::GameObjects::NPCs::ObjMamu_AnimationKeyframe(21.1f, __S(96), __S(96), __S(2665)), ::ProjectZ::InGame::GameObjects::NPCs::ObjMamu_AnimationKeyframe(21.55f, __S(1002), __S(1001), __S(1001)), ::ProjectZ::InGame::GameObjects::NPCs::ObjMamu_AnimationKeyframe(22.0f, __S(96), __S(96), __S(2666)), ::ProjectZ::InGame::GameObjects::NPCs::ObjMamu_AnimationKeyframe(22.5f, __S(1001), __S(1002), __S(1002)), ::ProjectZ::InGame::GameObjects::NPCs::ObjMamu_AnimationKeyframe(22.95f, __S(96), __S(96), __S(2665)), ::ProjectZ::InGame::GameObjects::NPCs::ObjMamu_AnimationKeyframe(23.4f, __S(1002), __S(1001), __S(1001)), ::ProjectZ::InGame::GameObjects::NPCs::ObjMamu_AnimationKeyframe(23.9f, __S(96), __S(96), __S(1001)), ::ProjectZ::InGame::GameObjects::NPCs::ObjMamu_AnimationKeyframe(24.4f, __S(1001), __S(1002), __S(1001)), ::ProjectZ::InGame::GameObjects::NPCs::ObjMamu_AnimationKeyframe(24.85f, __S(1001), __S(96), __S(1001)), ::ProjectZ::InGame::GameObjects::NPCs::ObjMamu_AnimationKeyframe(25.3f, __S(1001), __S(1001), __S(1001)), ::ProjectZ::InGame::GameObjects::NPCs::ObjMamu_AnimationKeyframe(26.3f, __S(96), __S(96), __S(96))});
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->_saveKey = saveKey);
    if (((!::System::String::IsNullOrEmpty(this->_saveKey)) && ::System::String::op_Equality(::ProjectZ::Game1::GameManager->SaveManager->GetString_s(this->_saveKey), __S(73))))
    {
        (this->IsDead = true);
        return this;
    }
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>((posX + 16)), static_cast<float>((posY + 32)), 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(-16, -32, 32, 32));
    (this->_interactRectangle = ::Microsoft::Xna::Framework::Rectangle(((posX + 16) - 12), (posY + 16), 24, 32));
    (this->_animator = ::ProjectZ::InGame::SaveLoad::AnimatorSaveLoad::LoadAnimator(__S(2667), false));
    this->_animator->Play_s(__S(96));
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite* sprite = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_CPosition(this->EntityPosition);
    ::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent* animationComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent>())->__ctor(this->_animator, sprite, ::Microsoft::Xna::Framework::Vector2::get_Zero());
    (this->_body = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent>())->__ctor(this->EntityPosition, -16, -32, 32, 32, 8));
    (this->_bodyDrawComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawComponent>())->__ctor_BodyComponent_CSprite_i(this->_body, sprite, 1));
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* interactBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_f_f_f_f_f_f(static_cast<float>((posX + 2)), static_cast<float>((posY + 16)), 0.0f, 28.0f, 16.0f, 8.0f);
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::InteractComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::InteractComponent>())->__ctor(interactBox, ([&]() { auto __t1 = this; return ::System::Delegate<bool()>::Method((intptr_t)2144, __t1, [__t1]() -> bool { return __t1->OnInteract(); }); }()))));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_body));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::CollisionComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyCollisionComponent>())->__ctor(this->_body, static_cast<::ProjectZ::InGame::Things::Values_CollisionTypes>(262145))));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BaseAnimationComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(animationComponent));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent>())->__ctor_UpdateTemplate(([&]() { auto __t2 = this; return ::System::Delegate<void()>::Method((intptr_t)2145, __t2, [__t2]() -> void { __t2->Update(); }); }()))));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent>())->__ctor_DrawTemplate_i_CPosition(([&]() { auto __t3 = this; return ::System::Delegate<void(::Microsoft::Xna::Framework::Graphics::SpriteBatch*)>::Method((intptr_t)2146, __t3, [__t3](::Microsoft::Xna::Framework::Graphics::SpriteBatch* __a0) -> void { __t3->Draw(__a0); }); }()), ::ProjectZ::InGame::Things::Values::LayerPlayer, this->EntityPosition)));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawShadowComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DrawShadowCSpriteComponent>())->__ctor(sprite)));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::KeyChangeListenerComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::KeyChangeListenerComponent>())->__ctor_KeyChangeTemplate(([&]() { auto __t4 = this; return ::System::Delegate<void()>::Method((intptr_t)2147, __t4, [__t4]() -> void { __t4->OnKeyChange(); }); }()))));
    (this->_leftFrog = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::NPCs::ObjPersonNew>())->__ctor_Map_i_i_s_s_s_s_Rectangle_b_i(map, (posX - 32), (posY + 42), static_cast<::System::String*>(nullptr), __S(2668), static_cast<::System::String*>(nullptr), __S(96), ::Microsoft::Xna::Framework::Rectangle(0, 0, 14, 12), false, 32));
    map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this->_leftFrog));
    (this->_rightFrog = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::NPCs::ObjPersonNew>())->__ctor_Map_i_i_s_s_s_s_Rectangle_b_i(map, (posX + 48), (posY + 42), static_cast<::System::String*>(nullptr), __S(2668), static_cast<::System::String*>(nullptr), __S(96), ::Microsoft::Xna::Framework::Rectangle(0, 0, 14, 12), false, 32));
    map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this->_rightFrog));
    (this->_blacker = ([&]() -> ::ProjectZ::InGame::GameObjects::Dungeon::ObjDungeonBlacker* { auto __t5 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Dungeon::ObjDungeonBlacker>())->__ctor_Map_i_i_i_i_i_i(this->Map, 0, 0, 255, 230, 200, 125); (__t5->IsDead = false); return __t5; }()));
    this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this->_blacker));
    ::System::Collections::Generic::List<::ProjectZ::InGame::GameObjects::Base::GameObject*>* gameObjects = ::System::gc_new<::System::Collections::Generic::List<::ProjectZ::InGame::GameObjects::Base::GameObject*>>();
    this->Map->Objects->GetGameObjectsWithTag(gameObjects, ::ProjectZ::InGame::Things::Values_GameObjectTag::Lamp, (static_cast<int32_t>(this->EntityPosition->get_X()) - 64), (static_cast<int32_t>(this->EntityPosition->get_Y()) - 64), 256, 256);
    for (::ProjectZ::InGame::GameObjects::Base::GameObject* obj : ::System::iter(*(gameObjects)))
    {
        ::ProjectZ::InGame::GameObjects::Things::ObjLamp* lamp{};
        if ((((lamp = dynamic_cast<::ProjectZ::InGame::GameObjects::Things::ObjLamp*>(obj)) != nullptr)))
        {
            this->_lamps->Add(lamp);
        }
    }
    this->_spotLights->Add((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Things::ObjLight>())->__ctor_Map_i_i_i_i_i_i_i_i(map, (posX + 8), (posY + 6), 54, 255, 255, 240, 0, ::ProjectZ::InGame::Things::Values::LayerPlayer));
    this->_spotLights->Add((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Things::ObjLight>())->__ctor_Map_i_i_i_i_i_i_i_i(map, (posX - 32), (posY + 40), 36, 255, 255, 240, 0, ::ProjectZ::InGame::Things::Values::LayerPlayer));
    this->_spotLights->Add((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Things::ObjLight>())->__ctor_Map_i_i_i_i_i_i_i_i(map, (posX + 48), (posY + 40), 36, 255, 255, 240, 0, ::ProjectZ::InGame::Things::Values::LayerPlayer));
    for (::ProjectZ::InGame::GameObjects::Things::ObjLight* spotLight : ::System::iter(*(this->_spotLights)))
    {
        this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(spotLight));
    }
    return this;
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjMamu::OnInteract() -> bool {
    ::ProjectZ::Game1::GameManager->StartDialogPath(__S(2184));
    return true;
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjMamu::OnKeyChange() -> void {
    ::System::String* startSing = ::ProjectZ::Game1::GameManager->SaveManager->GetString_s(__S(2669));
    if (((!this->_startedPlaying) && ::System::String::op_Equality(startSing, __S(73))))
    {
        (this->_startDelay = 2500.0f);
        ::ProjectZ::Game1::GameManager->SaveManager->RemoveString(__S(2669));
    }
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjMamu::StartSong() -> void {
    ::ProjectZ::Game1::AudioManager->SetMusic(52, 2, true);
    (this->_isPlaying = true);
    (this->_startedPlaying = true);
    (this->_drawDarkness = true);
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjMamu::Update() -> void {
    if (((!this->_startedPlaying) && ::ProjectZ::InGame::Map::MapManager::ObjLink->IsGrounded()))
    {
        bool colliding = (::ProjectZ::InGame::Map::MapManager::ObjLink->get_BodyRectangle()).Intersects(::ProjectZ::Base::RectangleF::op_Implicit(this->_interactRectangle));
        if (((!this->_wasColliding) && colliding))
        {
            ::ProjectZ::Game1::GameManager->StartDialogPath(__S(2184));
        }
        (this->_wasColliding = colliding);
    }
    if ((this->_startDelay != 0.0f))
    {
        (this->_startDelay -= ::ProjectZ::Game1::DeltaTime);
        if ((this->_startDelay <= 0.0f))
        {
            (this->_startDelay = 0.0f);
            (this->_darkOpacity = 1.0f);
            this->StartSong();
        }
        (this->_darkOpacity = (1.0f - (this->_startDelay / 2500.0f)));
        ::ProjectZ::InGame::Map::MapManager::ObjLink->FreezePlayer();
        (::ProjectZ::Game1::GameManager->InGameOverlay->DisableInventoryToggle = true);
    }
    if (this->_fadingOut)
    {
        (this->_darkOpacity -= (::ProjectZ::Game1::DeltaTime / 1500.0f));
        if ((this->_darkOpacity <= 0.0f))
        {
            (this->_darkOpacity = 0.0f);
            (this->_fadingOut = false);
        }
    }
    if ((::ProjectZ::InGame::Things::GameSettings::GlobalLights && (this->_darkOpacity > 0.0f)))
    {
        float lightOpacityA = (1.0f - (this->_darkOpacity * 0.95f));
        for (::ProjectZ::InGame::GameObjects::Things::ObjLamp* lamp : ::System::iter(*(this->_lamps)))
        {
            lamp->SetBrightness(lightOpacityA);
        }
        float lightOpacityB = (1.0f - (this->_darkOpacity * 0.45f));
        this->_blacker->SetBrightness(lightOpacityB);
        for (::ProjectZ::InGame::GameObjects::Things::ObjLight* spotLight : ::System::iter(*(this->_spotLights)))
        {
            spotLight->SetBrightness(this->_darkOpacity);
        }
    }
    if ((!this->_isPlaying))
    {
        return;
    }
    ::ProjectZ::InGame::Map::MapManager::ObjLink->FreezePlayer();
    (::ProjectZ::Game1::GameManager->InGameOverlay->DisableInventoryToggle = true);
    (this->_songCounter += ::ProjectZ::Game1::DeltaTime);
    if ((this->_songCounter >= ((this->_songKeyframes->at(this->_songIndex)).Time * 1000.0f)))
    {
        this->_leftFrog->get_Animator()->Play_s((this->_songKeyframes->at(this->_songIndex)).Left);
        this->_animator->Play_s((this->_songKeyframes->at(this->_songIndex)).Middle);
        this->_rightFrog->get_Animator()->Play_s((this->_songKeyframes->at(this->_songIndex)).Right);
        (this->_songIndex++);
        if ((this->_songIndex >= this->_songKeyframes->get_Length()))
        {
            (this->_isPlaying = false);
            (this->_drawDarkness = false);
            (this->_fadingOut = true);
            ::ProjectZ::Game1::GameManager->StartDialogPath(__S(2670));
        }
    }
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjMamu::Draw(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch) -> void {
    this->_bodyDrawComponent->Draw->Invoke(spriteBatch);
    if (::ProjectZ::InGame::Things::GameSettings::GlobalLights)
    {
        return;
    }
    if ((this->_drawDarkness || (this->_darkOpacity > 0.0f)))
    {
        ::Microsoft::Xna::Framework::Color color = (::Microsoft::Xna::Framework::Color::get_White() * (this->_drawDarkness ? 1.0f : this->_darkOpacity));
        spriteBatch->Draw(::ProjectZ::InGame::Graphics::Resources::SprMamuLight, ::Microsoft::Xna::Framework::Vector2(16.0f, 16.0f), color);
    }
}

::ProjectZ::InGame::GameObjects::NPCs::ObjMamu_AnimationKeyframe::ObjMamu_AnimationKeyframe(float time_, ::System::String* left, ::System::String* right, ::System::String* middle) {
    (this->Time = time_);
    (this->Left = left);
    (this->Right = right);
    (this->Middle = middle);
}

// ---- ObjButtonPush.cs
auto ::ProjectZ::InGame::GameObjects::Things::ObjButtonPush::__ctor(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY, ::System::String* strKey, int32_t activeValue, int32_t pushDirection, int32_t buttonWidth, int32_t buttonHeight) -> ::ProjectZ::InGame::GameObjects::Things::ObjButtonPush* {
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->SprEditorImage = ::ProjectZ::InGame::Graphics::Resources::SprWhite);
    (this->EditorIconSource = ::Microsoft::Xna::Framework::Rectangle(0, 0, 16, 16));
    (this->EditorColor = (::Microsoft::Xna::Framework::Color::get_Blue() * 0.5f));
    (this->_pushDirection = pushDirection);
    (this->_strKey = strKey);
    (this->_activeValue = activeValue);
    (this->_collisionBox = ::ProjectZ::Base::Box(static_cast<float>(posX), static_cast<float>(posY), 0.0f, static_cast<float>(buttonWidth), static_cast<float>(buttonHeight), 32.0f));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent>())->__ctor_UpdateTemplate(([&]() { auto __t1 = this; return ::System::Delegate<void()>::Method((intptr_t)1471, __t1, [__t1]() -> void { __t1->Update(); }); }()))));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjButtonPush::Update() -> void {
    int32_t currentValue = 0;
    if ((!::System::String::IsNullOrEmpty(this->_strKey)))
    {
        ::System::String* value = ::ProjectZ::Game1::GameManager->SaveManager->GetString_s(this->_strKey);
        ::System::Prim<int32_t>::TryParse(value, currentValue);
    }
    if (((currentValue == this->_activeValue) && (this->_collisionBox).Intersects(::ProjectZ::InGame::Map::MapManager::ObjLink->get_Body()->BodyBox->Box)))
    {
        ::ProjectZ::InGame::GameObjects::ObjLink* Link = ::ProjectZ::InGame::Map::MapManager::ObjLink;
        ::Microsoft::Xna::Framework::Vector2 velocity = ::ProjectZ::InGame::GameObjects::Base::AnimationHelper::DirectionOffset->at(this->_pushDirection);
        (Link->get_Body()->VelocityTarget = velocity);
        Link->LinkWalking(true);
        (Link->DisableInput = true);
    }
}

// ---- ObjCameraFieldMStalfos.cs
auto ::ProjectZ::InGame::GameObjects::Things::ObjCameraFieldMStalfos::__ctor_0() -> ::ProjectZ::InGame::GameObjects::Things::ObjCameraFieldMStalfos* {
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_s(__S(1448));
    (this->EditorColor = (::Microsoft::Xna::Framework::Color::get_Blue() * 1.0f));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjCameraFieldMStalfos::__ctor_Map_i_i_s_i(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY, ::System::String* strKey, int32_t encounterNumber) -> ::ProjectZ::InGame::GameObjects::Things::ObjCameraFieldMStalfos* {
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>(posX), static_cast<float>(posY), 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(0, 0, 16, 16));
    (this->_bossKey = strKey);
    (this->_fieldRectangle = map->GetField_i_i(posX, posY));
    (this->_encounterNumber = encounterNumber);
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent>())->__ctor_UpdateTemplate(([&]() { auto __t1 = this; return ::System::Delegate<void()>::Method((intptr_t)1477, __t1, [__t1]() -> void { __t1->Update(); }); }()))));
    this->Map->Objects->RegisterAlwaysAnimateObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjCameraFieldMStalfos::Update() -> void {
    if (((::ProjectZ::InGame::Things::GameSettings::CameraMode != 2) || (!::ProjectZ::InGame::Things::GameSettings::ClassicBosses)))
    {
        return;
    }
    ::System::String* bossKeyValue = ::ProjectZ::Game1::GameManager->SaveManager->GetString_s_s(this->_bossKey, __S(7));
    int32_t bossKeyInteger{};
    ::System::Prim<int32_t>::TryParse(bossKeyValue, bossKeyInteger);
    if ((bossKeyInteger > this->_encounterNumber))
    {
        ::ProjectZ::InGame::Map::MapManager::Camera->QueueClassicReset(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
        return;
    }
    if ((((bossKeyInteger == this->_encounterNumber) && (!this->_initialized)) && this->get__playerInField()))
    {
        (this->_initialized = true);
        ::ProjectZ::InGame::Map::MapManager::Camera->ForceClassicCamera(true);
    }
    else
    {
        if ((this->_initialized && (!this->get__playerInField())))
        {
            (this->_initialized = false);
            ::ProjectZ::InGame::Map::MapManager::Camera->ForceClassicCamera(false);
        }
    }
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjCameraFieldMStalfos::get__playerInField() -> bool {
    return (this->_fieldRectangle).Contains(::ProjectZ::InGame::Map::MapManager::ObjLink->get_CenterPosition());
}

// ---- ObjColliderOneWay.cs
auto ::ProjectZ::InGame::GameObjects::Things::ObjColliderOneWay::__ctor(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY, ::Microsoft::Xna::Framework::Rectangle collisionRectangle, ::ProjectZ::InGame::Things::Values_CollisionTypes type, int32_t direction, bool isPusher) -> ::ProjectZ::InGame::GameObjects::Things::ObjColliderOneWay* {
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->SprEditorImage = ::ProjectZ::InGame::Graphics::Resources::SprWhite);
    (this->EditorIconSource = ::Microsoft::Xna::Framework::Rectangle(0, 0, (collisionRectangle).Width, (collisionRectangle).Height));
    (this->EditorColor = ::Microsoft::Xna::Framework::Color::get_DeepPink());
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>(posX), static_cast<float>(posY), 0.0f));
    (this->EntitySize = collisionRectangle);
    (this->_collisionBox = ::ProjectZ::Base::Box(static_cast<float>((posX + (collisionRectangle).X)), static_cast<float>((posY + (collisionRectangle).Y)), 0.0f, static_cast<float>((collisionRectangle).Width), static_cast<float>((collisionRectangle).Height), 3.25f));
    (this->_solidBox = ::ProjectZ::Base::Box(static_cast<float>(posX), static_cast<float>(posY), 0.0f, 16.0f, 16.0f, 3.25f));
    (this->_direction = direction);
    (this->_isPusher = isPusher);
    ([&]() { auto __t1 = ::ProjectZ::InGame::GameObjects::Base::Components::CollisionComponent::Index; auto __t2 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::CollisionComponent* { auto __t4 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::CollisionComponent>())->__ctor_CollisionTemplate(([&]() { auto __t3 = this; return ::System::Delegate<bool(::ProjectZ::Base::Box, int32_t, int32_t, ::ProjectZ::Base::Box&)>::Method((intptr_t)1499, __t3, [__t3](::ProjectZ::Base::Box __a0, int32_t __a1, int32_t __a2, ::ProjectZ::Base::Box& __a3) -> bool { return __t3->CollisionCheck(__a0, __a1, __a2, __a3); }); }())); (__t4->CollisionType = type); return __t4; }())); this->AddComponent(__t1, __t2); }());
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjColliderOneWay::ClipAllowed(::ProjectZ::InGame::GameObjects::ObjLink* link) -> bool {
    return (link->JumpedFromGround2D || ((this->_collisionBox).Y < (link->LastGroundY2D - 0.1f)));
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjColliderOneWay::CollisionCheck(::ProjectZ::Base::Box box, int32_t dir, int32_t level, ::ProjectZ::Base::Box& collidingBox) -> bool {
    ::ProjectZ::InGame::GameObjects::ObjLink* Link = ::ProjectZ::InGame::Map::MapManager::ObjLink;
    ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent* Body = Link->get_Body();
    if ((((box).Width != (Body->BodyBox->Box).Width) || ((box).Height != (Body->BodyBox->Box).Height)))
    {
        return false;
    }
    bool horizontalDir = ((dir % 2) == 0);
    bool belowSurface = (Link->EntityPosition->get_Y() > (this->_collisionBox).Y);
    bool withinClipDepth = ((Link->EntityPosition->get_Y() - (this->_collisionBox).Y) <= 4.0f);
    bool isLinkFalling = ((Body->Velocity).Y > 0.0f);
    bool boxesIntersect = (this->_solidBox).Intersects(box);
    if (((((((this->_isPusher && Link->Is2DMode) && horizontalDir) && belowSurface) && withinClipDepth) && isLinkFalling) && boxesIntersect))
    {
        if ((!this->ClipAllowed(Link)))
        {
            (collidingBox = this->_solidBox);
            return true;
        }
        Link->SetPosition(::Microsoft::Xna::Framework::Vector2(Link->EntityPosition->get_X(), ((this->_collisionBox).Y - 1.0f)));
        if ((Link->CurrentState == ::ProjectZ::InGame::GameObjects::ObjLink_State::Jumping))
        {
            Link->Animation->Play_s(::System::String::Concat(__S(1044), ::System::ToStr(Link->Direction)));
        }
        return false;
    }
    if (((dir != this->_direction) || (!(this->_collisionBox).Intersects(box))))
    {
        return false;
    }
    if (this->_isPusher)
    {
        if ((((!Link->Is2DMode) || (Link->EntityPosition->get_Y() <= (this->_collisionBox).Y)) || ((Body->Velocity).Y <= 0.0f)))
        {
            (collidingBox = this->_collisionBox);
            return true;
        }
        if ((!this->ClipAllowed(Link)))
        {
            return false;
        }
        if ((::System::Math::Abs((Link->EntityPosition->get_Y() - (this->_collisionBox).Y)) > 0.1f))
        {
            Link->SetPosition(::Microsoft::Xna::Framework::Vector2(Link->EntityPosition->get_X(), ((this->_collisionBox).Y - 1.0f)));
        }
        if ((Link->CurrentState == ::ProjectZ::InGame::GameObjects::ObjLink_State::Jumping))
        {
            Link->Animation->Play_s(::System::String::Concat(__S(1044), ::System::ToStr(Link->Direction)));
        }
    }
    (collidingBox = this->_collisionBox);
    return true;
}

// ---- ObjFieldBarrier.cs
auto ::ProjectZ::InGame::GameObjects::Things::ObjFieldBarrier::__ctor(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY, ::ProjectZ::InGame::Things::Values_CollisionTypes type, ::Microsoft::Xna::Framework::Rectangle rectangle) -> ::ProjectZ::InGame::GameObjects::Things::ObjFieldBarrier* {
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    ((this->Position).X = posX);
    ((this->Position).Y = posY);
    (this->Width = (rectangle).Width);
    (this->Height = (rectangle).Height);
    (this->EditorIconSource = ::Microsoft::Xna::Framework::Rectangle(0, 0, this->Width, this->Height));
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>((this->Position).X), static_cast<float>((this->Position).Y), 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(0, 0, this->Width, this->Height));
    (this->Rect = rectangle);
    (this->CollisionBox = ::ProjectZ::Base::Box(static_cast<float>(((this->Position).X + (rectangle).X)), static_cast<float>(((this->Position).Y + (rectangle).Y)), 0.0f, static_cast<float>(this->Width), static_cast<float>(this->Height), 16.0f));
    ([&]() { auto __t1 = ::ProjectZ::InGame::GameObjects::Base::Components::CollisionComponent::Index; auto __t2 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::CollisionComponent* { auto __t4 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::CollisionComponent>())->__ctor_CollisionTemplate(([&]() { auto __t3 = this; return ::System::Delegate<bool(::ProjectZ::Base::Box, int32_t, int32_t, ::ProjectZ::Base::Box&)>::Method((intptr_t)1518, __t3, [__t3](::ProjectZ::Base::Box __a0, int32_t __a1, int32_t __a2, ::ProjectZ::Base::Box& __a3) -> bool { return __t3->DetectCollision(__a0, __a1, __a2, __a3); }); }())); (__t4->CollisionType = type); return __t4; }())); this->AddComponent(__t1, __t2); }());
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjFieldBarrier::SetPosition(int32_t posX, int32_t posY) -> void {
    ((this->Position).X = posX);
    ((this->Position).Y = posY);
    this->EntityPosition->Set_Vector2(::Microsoft::Xna::Framework::Vector2(static_cast<float>((this->Position).X), static_cast<float>((this->Position).Y)));
    (this->CollisionBox = ::ProjectZ::Base::Box(static_cast<float>((this->Position).X), static_cast<float>((this->Position).Y), 0.0f, static_cast<float>(this->Width), static_cast<float>(this->Height), 16.0f));
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjFieldBarrier::DetectCollision(::ProjectZ::Base::Box box, int32_t dir, int32_t level, ::ProjectZ::Base::Box& collidingBox) -> bool {
    if ((!(this->CollisionBox).Intersects(box)))
    {
        return false;
    }
    (collidingBox = this->CollisionBox);
    return true;
}

// ---- ObjFloor.cs
auto ::ProjectZ::InGame::GameObjects::Things::ObjFloor::__ctor_0() -> ::ProjectZ::InGame::GameObjects::Things::ObjFloor* {
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_s(__S(1531));
    (this->EditorColor = (::Microsoft::Xna::Framework::Color::get_YellowGreen() * 0.65f));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjFloor::__ctor_Map_i_i_i(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY, int32_t depth) -> ::ProjectZ::InGame::GameObjects::Things::ObjFloor* {
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>(posX), static_cast<float>(posY), 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(0, 0, 16, 16));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::CollisionComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BoxCollisionComponent>())->__ctor((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_f_f_f_f_f_f(static_cast<float>(posX), static_cast<float>(posY), static_cast<float>((-10 + depth)), 16.0f, 16.0f, 10.0f), ::ProjectZ::InGame::Things::Values_CollisionTypes::Normal)));
    return this;
}

// ---- ObjHookshot.cs
auto ::ProjectZ::InGame::GameObjects::Things::ObjHookshot::__ctor() -> ::ProjectZ::InGame::GameObjects::Things::ObjHookshot* {
    this->_itemList = ::System::gc_new<::System::Collections::Generic::List<::ProjectZ::InGame::GameObjects::Base::GameObject*>>();
    this->_damage = 2;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_0();
    (this->_hookshotPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(0.0f, 0.0f, 0.0f));
    this->_hookshotPosition->AddPositionListener(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjHookshot>(), ([&]() { auto __t1 = this; return ::System::Delegate<void(::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition*)>::Method((intptr_t)1536, __t1, [__t1](::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition* __a0) -> void { __t1->UpdateItemPosition(__a0); }); }()));
    this->_hookshotPosition->AddPositionListener(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjHookshot>(), ([&]() { auto __t2 = this; return ::System::Delegate<void(::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition*)>::Method((intptr_t)1537, __t2, [__t2](::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition* __a0) -> void { __t2->UpdateFairyPosition(__a0); }); }()));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(-10, -10, 20, 20));
    (this->_damageBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->_hookshotPosition, -3.0f, -3.0f, 0.0f, 6.0f, 6.0f, 8.0f, true));
    (this->_body = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent* { auto __t3 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent>())->__ctor(this->_hookshotPosition, -2, -2, 4, 4, 8); (__t3->CollisionTypes = static_cast<::ProjectZ::InGame::Things::Values_CollisionTypes>(5242881)); (__t3->CollisionTypesIgnore = ::ProjectZ::InGame::Things::Values_CollisionTypes::Switch); (__t3->IgnoresZ = true); (__t3->IgnoreHoles = true); (__t3->IgnoreInsideCollision = false); (__t3->MoveCollision = ([&]() { auto __t4 = this; return ::System::Delegate<void(::ProjectZ::InGame::Things::Values_BodyCollision)>::Method((intptr_t)1538, __t4, [__t4](::ProjectZ::InGame::Things::Values_BodyCollision __a0) -> void { __t4->OnCollision(__a0); }); }())); return __t3; }()));
    (this->_spriteChain = ::ProjectZ::InGame::Graphics::Resources::GetSprite(__S(1539)));
    (this->_spriteHook = ::ProjectZ::InGame::Graphics::Resources::GetSprite(__S(1540)));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_body));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent>())->__ctor_UpdateTemplate(([&]() { auto __t5 = this; return ::System::Delegate<void()>::Method((intptr_t)1539, __t5, [__t5]() -> void { __t5->Update(); }); }()))));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent>())->__ctor_DrawTemplate_i_CPosition(([&]() { auto __t6 = this; return ::System::Delegate<void(::Microsoft::Xna::Framework::Graphics::SpriteBatch*)>::Method((intptr_t)1540, __t6, [__t6](::Microsoft::Xna::Framework::Graphics::SpriteBatch* __a0) -> void { __t6->Draw(__a0); }); }()), ::ProjectZ::InGame::Things::Values::LayerPlayer, this->_hookshotPosition)));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjHookshot::Reset() -> void {
    (this->IsMoving = false);
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjHookshot::Start(::ProjectZ::InGame::Map::Map* map, ::Microsoft::Xna::Framework::Vector3 position, ::Microsoft::Xna::Framework::Vector2 direction) -> void {
    (this->Map = map);
    this->_hookshotPosition->Set_Vector3(position);
    (this->_startPositionOffset = (::Microsoft::Xna::Framework::Vector2((position).X, (position).Y) - ::ProjectZ::InGame::Map::MapManager::ObjLink->get_Position()));
    (this->_body->VelocityTarget = (direction * 3.0f));
    (this->_body->CollisionTypes = static_cast<::ProjectZ::InGame::Things::Values_CollisionTypes>(1025));
    (this->_body->Level = ::ProjectZ::InGame::Map::MapStates::GetLevel(::ProjectZ::InGame::Map::MapManager::ObjLink->get_Body()->CurrentFieldState));
    (this->_direction = direction);
    (this->_comingBack = false);
    (this->_pullingPlayer = false);
    (this->_item = static_cast<::ProjectZ::InGame::GameObjects::Things::ObjItem*>(nullptr));
    (this->IsMoving = true);
    (this->_pokeParticleSpawned = false);
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjHookshot::Update() -> void {
    (this->_soundCounter += ::ProjectZ::Game1::DeltaTime);
    if ((this->_soundCounter > 65.0f))
    {
        (this->_soundCounter -= 65.0f);
        ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(1541), true, 1.0f, 0.0f, false, 0.0f);
    }
    if (this->_pullingPlayer)
    {
        if ((!::ProjectZ::InGame::Map::MapManager::ObjLink->UpdateHookshotPull()))
        {
            this->Despawn();
        }
        return;
    }
    ::Microsoft::Xna::Framework::Vector2 direction = ((::ProjectZ::InGame::Map::MapManager::ObjLink->get_Position() + this->_startPositionOffset) - this->_hookshotPosition->get_Position());
    float distance = (direction).Length();
    (this->_hookshotPosition->Z = ::ProjectZ::InGame::Map::MapManager::ObjLink->EntityPosition->Z);
    if ((!this->_comingBack))
    {
        if (((!::ProjectZ::InGame::Map::Camera::get_ClassicMode()) && (!(::ProjectZ::InGame::Map::MapManager::Camera->GetGameView()).Contains(this->_hookshotPosition->get_Position()))))
        {
            this->Repell();
            this->ComeBack();
            return;
        }
        if ((::ProjectZ::InGame::Map::Camera::get_ClassicMode() && (!(::ProjectZ::InGame::Map::MapManager::ObjLink->CurrentField).Contains(this->_hookshotPosition->get_Position()))))
        {
            this->Repell();
            this->ComeBack();
            return;
        }
        if ((distance > 120.0f))
        {
            this->ComeBack();
        }
    }
    else
    {
        if ((direction != ::Microsoft::Xna::Framework::Vector2::get_Zero()))
        {
            (direction).Normalize();
        }
        (this->_body->VelocityTarget = (direction * 3.0f));
        if ((distance < 2.0f))
        {
            this->Despawn();
        }
    }
    this->CollectItem();
    if ((!this->_comingBack))
    {
        ::ProjectZ::InGame::Things::Values_HitCollision collision = this->Map->Objects->Hit_GameObject_Vector2_Box_HitType_i_b_b(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this), this->_hookshotPosition->get_Position(), this->_damageBox->Box, ::ProjectZ::InGame::Things::HitType::Hookshot, this->_damage, false, false);
        if (((collision & static_cast<::ProjectZ::InGame::Things::Values_HitCollision>(27)) != static_cast<::ProjectZ::InGame::Things::Values_HitCollision>(0)))
        {
            if ((((collision & ::ProjectZ::InGame::Things::Values_HitCollision::RepellingParticle) != static_cast<::ProjectZ::InGame::Things::Values_HitCollision>(0)) && (!this->_pokeParticleSpawned)))
            {
                this->Repell();
            }
            this->ComeBack();
        }
    }
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjHookshot::Draw(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch) -> void {
    ::Microsoft::Xna::Framework::Vector3 handPosition = ::ProjectZ::InGame::Map::MapManager::ObjLink->EntityPosition->ToVector3();
    ((handPosition).X += (this->_startPositionOffset).X);
    ((handPosition).Y += (this->_startPositionOffset).Y);
    ::Microsoft::Xna::Framework::Vector3 direction = (this->_hookshotPosition->ToVector3() - handPosition);
    {
        int32_t i = 0;
        for (; (i < 3); (i++))
        {
            ::Microsoft::Xna::Framework::Vector2 rawPosition = ((::Microsoft::Xna::Framework::Vector2(((handPosition).X - 2.0f), (((handPosition).Y - 2.0f) - ::ProjectZ::InGame::Map::MapManager::ObjLink->EntityPosition->Z)) + (::Microsoft::Xna::Framework::Vector2((direction).X, (direction).Y) * ((static_cast<float>(i) + 0.75f) / 4.0f))) + ::Microsoft::Xna::Framework::Vector2(0.0f, ((-(direction).Z) * ((static_cast<float>(i) + 0.75f) / 4.0f))));
            ::Microsoft::Xna::Framework::Vector2 chainPosition = (::ProjectZ::InGame::Things::GameSettings::PixelSnapping ? ::Microsoft::Xna::Framework::Vector2(::System::MathF::Round((rawPosition).X), ::System::MathF::Round((rawPosition).Y)) : rawPosition);
            spriteBatch->Draw(this->_spriteChain->Texture, chainPosition, ::System::Nullable<::Microsoft::Xna::Framework::Rectangle>((::Microsoft::Xna::Framework::Rectangle)(this->_spriteChain->SourceRectangle)), (::Microsoft::Xna::Framework::Color::get_White() * 0.5f));
        }
    }
    ::Microsoft::Xna::Framework::Vector2 rawHookPosition = ::Microsoft::Xna::Framework::Vector2((this->_hookshotPosition->get_X() - 7.0f), ((this->_hookshotPosition->get_Y() - 7.0f) - this->_hookshotPosition->Z));
    ::Microsoft::Xna::Framework::Vector2 hookPosition = (::ProjectZ::InGame::Things::GameSettings::PixelSnapping ? ::Microsoft::Xna::Framework::Vector2(::System::MathF::Round((rawHookPosition).X), ::System::MathF::Round((rawHookPosition).Y)) : rawHookPosition);
    spriteBatch->Draw(this->_spriteHook->Texture, hookPosition, ::System::Nullable<::Microsoft::Xna::Framework::Rectangle>((::Microsoft::Xna::Framework::Rectangle)(this->_spriteHook->SourceRectangle)), ::Microsoft::Xna::Framework::Color::get_White());
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjHookshot::Despawn() -> void {
    (this->IsMoving = false);
    if ((static_cast<::System::Object*>(this->Map) != static_cast<::System::Object*>(nullptr)))
    {
        this->Map->Objects->DeleteObjects->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
    }
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjHookshot::CollectItem() -> void {
    if ((static_cast<::System::Object*>(this->Map) == static_cast<::System::Object*>(nullptr)))
    {
        return;
    }
    if (((static_cast<::System::Object*>(this->_item) != static_cast<::System::Object*>(nullptr)) && (!this->_item->Collected)))
    {
        return;
    }
    (this->_item = static_cast<::ProjectZ::InGame::GameObjects::Things::ObjItem*>(nullptr));
    this->_itemList->Clear();
    this->Map->Objects->GetComponentList(this->_itemList, static_cast<int32_t>((this->_damageBox->Box).X), static_cast<int32_t>((this->_damageBox->Box).Y), static_cast<int32_t>((this->_damageBox->Box).Width), static_cast<int32_t>((this->_damageBox->Box).Height), ::ProjectZ::InGame::GameObjects::Base::Components::CollisionComponent::Mask);
    for (::ProjectZ::InGame::GameObjects::Base::GameObject* gameObject : ::System::iter(*(this->_itemList)))
    {
        ::ProjectZ::Base::Box collidingBox = ::ProjectZ::Base::Box::Empty;
        ::ProjectZ::InGame::GameObjects::Base::Components::CollisionComponent* collisionObject = dynamic_cast<::ProjectZ::InGame::GameObjects::Base::Components::CollisionComponent*>(gameObject->Components->at(::ProjectZ::InGame::GameObjects::Base::Components::CollisionComponent::Index));
        if ((((collisionObject->CollisionType & ::ProjectZ::InGame::Things::Values_CollisionTypes::Item) != static_cast<::ProjectZ::InGame::Things::Values_CollisionTypes>(0)) && collisionObject->Collision->Invoke(this->_damageBox->Box, 0, 0, collidingBox)))
        {
            ::ProjectZ::InGame::GameObjects::Things::ObjItem* newItem{};
            if ((((newItem = dynamic_cast<::ProjectZ::InGame::GameObjects::Things::ObjItem*>(collisionObject->Owner)) != nullptr)))
            {
                bool isInstrument = newItem->_itemName->Contains(__S(113));
                bool isSwordLevel2 = ::System::String::op_Equality(newItem->_itemName, __S(407));
                if (((((newItem->get_IsActive() && (!newItem->Collected)) && (!newItem->_isFlying)) && (!isInstrument)) && (!isSwordLevel2)))
                {
                    (this->_item = newItem);
                    this->_item->InitCollection();
                    this->ComeBack();
                }
            }
            else
            {
                if ((collisionObject->Owner->GetType() == ::System::TypeOf<::ProjectZ::InGame::GameObjects::Dungeon::ObjDungeonFairy>()))
                {
                    (this->_fairy = dynamic_cast<::ProjectZ::InGame::GameObjects::Dungeon::ObjDungeonFairy*>(collisionObject->Owner));
                    this->_fairy->RemoveCooldown();
                    this->ComeBack();
                }
            }
        }
    }
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjHookshot::UpdateItemPosition(::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition* position) -> void {
    { auto __t1 = this->_item; if (__t1 != nullptr) { __t1->EntityPosition->Set_Vector3(::Microsoft::Xna::Framework::Vector3(position->get_X(), (position->get_Y() + 4.0f), (position->Z + 0.1f))); } };
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjHookshot::UpdateFairyPosition(::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition* position) -> void {
    { auto __t1 = this->_fairy; if (__t1 != nullptr) { __t1->EntityPosition->Set_Vector3(::Microsoft::Xna::Framework::Vector3(position->get_X(), (position->get_Y() + 4.0f), position->Z)); } };
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjHookshot::ComeBack() -> void {
    (this->_comingBack = true);
    (this->_body->CollisionTypes = ::ProjectZ::InGame::Things::Values_CollisionTypes::None);
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjHookshot::OnCollision(::ProjectZ::InGame::Things::Values_BodyCollision collision) -> void {
    ::ProjectZ::Base::Box collidingBox = ::ProjectZ::Base::Box::Empty;
    ::ProjectZ::Base::Box box = this->_body->BodyBox->Box;
    ((box).X += (this->_direction).X);
    ((box).Y += (this->_direction).Y);
    if (this->Map->Objects->Collision_Box_Box_CollisionTypes_i_i_BoxR(box, ::ProjectZ::Base::Box::Empty, ::ProjectZ::InGame::Things::Values_CollisionTypes::Hookshot, 0, this->_body->Level, collidingBox))
    {
        (this->_body->VelocityTarget = ::Microsoft::Xna::Framework::Vector2::get_Zero());
        (this->_pullingPlayer = true);
        ::ProjectZ::InGame::Map::MapManager::ObjLink->StartHookshotPull();
    }
    else
    {
        this->Repell();
        this->ComeBack();
    }
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjHookshot::Repell() -> void {
    (this->_pokeParticleSpawned = true);
    ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(238), true, 1.0f, 0.0f, false, 0.0f);
    ::ProjectZ::InGame::GameObjects::Effects::ObjSparkingEffect* animation = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Effects::ObjSparkingEffect>())->__ctor(this->Map, 0, 0, 0, 0);
    animation->EntityPosition->Set_Vector2(this->_hookshotPosition->get_Position());
    this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(animation));
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjHookshot::ForceComeback() -> void {
    this->ComeBack();
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjHookshot::get_HookshotPosition() -> ::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition* {
    return this->_hookshotPosition;
}

// ---- ObjPullLever.cs
auto ::ProjectZ::InGame::GameObjects::Things::ObjPullLever::__ctor_0() -> ::ProjectZ::InGame::GameObjects::Things::ObjPullLever* {
    this->_length = 4.0f;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_s(__S(1619));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjPullLever::__ctor_Map_i_i_f_s(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY, float retractingSpeed, ::System::String* openStrKey) -> ::ProjectZ::InGame::GameObjects::Things::ObjPullLever* {
    this->_length = 4.0f;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->_startPosition = ::Microsoft::Xna::Framework::Point((posX + 8), posY));
    (this->_position = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>((posX + 8)), ((static_cast<float>(posY) + this->_length) + 16.0f), 0.0f));
    (this->RetractingSpeed = retractingSpeed);
    (this->_openStrKey = openStrKey);
    (::ProjectZ::InGame::GameObjects::Things::ObjPullLever::LeverState = 1.0f);
    (this->_field = map->GetField_i_i_i(posX, posY, 12));
    (this->_dictLever = ::ProjectZ::InGame::Graphics::Resources::GetSprite(__S(1619)));
    (this->_dictLeverTop = ::ProjectZ::InGame::Graphics::Resources::GetSprite(__S(1620)));
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* collisionBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->_position, -2.0f, -56.0f, 0.0f, 4.0f, 54.0f, 8.0f, false);
    if ((!::System::String::IsNullOrEmpty(this->_openStrKey)))
    {
        this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::KeyChangeListenerComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::KeyChangeListenerComponent>())->__ctor_KeyChangeTemplate(([&]() { auto __t1 = this; return ::System::Delegate<void()>::Method((intptr_t)1630, __t1, [__t1]() -> void { __t1->OnKeyChange(); }); }()))));
    }
    ([&]() { auto __t2 = ::ProjectZ::InGame::GameObjects::Base::Components::CarriableComponent::Index; auto __t3 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::CarriableComponent* { auto __t4 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::CarriableComponent>())->__ctor((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CRectangle>())->__ctor_CPosition_Rectangle_b(this->_position, ::Microsoft::Xna::Framework::Rectangle(-3, -4, 6, 2), false), static_cast<::System::Delegate<::Microsoft::Xna::Framework::Vector3()>*>(nullptr), static_cast<::System::Delegate<bool(::Microsoft::Xna::Framework::Vector3)>*>(nullptr), static_cast<::System::Delegate<void(::Microsoft::Xna::Framework::Vector2)>*>(nullptr)); (__t4->IsStruggle = true); (__t4->StartGrabbing = ([&]() { auto __t5 = this; return ::System::Delegate<void()>::Method((intptr_t)1631, __t5, [__t5]() -> void { __t5->StartGrabbing(); }); }())); (__t4->Pull = ([&]() { auto __t6 = this; return ::System::Delegate<bool(::Microsoft::Xna::Framework::Vector2)>::Method((intptr_t)1632, __t6, [__t6](::Microsoft::Xna::Framework::Vector2 __a0) -> bool { return __t6->OnPull(__a0); }); }())); (__t4->IsCollision = true); return __t4; }())); this->AddComponent(__t2, __t3); }());
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::CollisionComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BoxCollisionComponent>())->__ctor(collisionBox, ::ProjectZ::InGame::Things::Values_CollisionTypes::Normal)));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent>())->__ctor_UpdateTemplate(([&]() { auto __t7 = this; return ::System::Delegate<void()>::Method((intptr_t)1633, __t7, [__t7]() -> void { __t7->Update(); }); }()))));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent>())->__ctor_DrawTemplate_i_CPosition(([&]() { auto __t8 = this; return ::System::Delegate<void(::Microsoft::Xna::Framework::Graphics::SpriteBatch*)>::Method((intptr_t)1634, __t8, [__t8](::Microsoft::Xna::Framework::Graphics::SpriteBatch* __a0) -> void { __t8->Draw(__a0); }); }()), ::ProjectZ::InGame::Things::Values::LayerBottom, this->_position)));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjPullLever::OnKeyChange() -> void {
    ::System::String* openState = ::ProjectZ::Game1::GameManager->SaveManager->GetString_s_s(this->_openStrKey, __S(7));
    if (::System::String::op_Equality(openState, __S(73)))
    {
        (this->_isOpening = true);
        ::ProjectZ::Game1::GameManager->SaveManager->SetString(this->_openStrKey, __S(7));
    }
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjPullLever::StartGrabbing() -> void {
    if ((::ProjectZ::InGame::Map::MapManager::ObjLink->Direction != 1))
    {
        (::ProjectZ::InGame::Map::MapManager::ObjLink->CurrentState = ::ProjectZ::InGame::GameObjects::ObjLink_State::Idle);
        return;
    }
    this->UpdatePlayerPosition();
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjPullLever::OnPull(::Microsoft::Xna::Framework::Vector2 direction) -> bool {
    if ((::ProjectZ::InGame::Map::MapManager::ObjLink->Direction != 1))
    {
        return false;
    }
    (this->_isGrabbed = true);
    if (((direction).Y < 0.0f))
    {
        return true;
    }
    else
    {
        (direction = ::Microsoft::Xna::Framework::Vector2(0.0f, (direction).Y));
    }
    if (((!this->_wasPulled) && ((direction).Y > 0.0f)))
    {
        ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(1590), true, 1.0f, 0.0f, false, 0.0f);
    }
    (this->_wasPulled = ((direction).Y > 0.0f));
    this->_position->Move((direction * 0.24f));
    (this->_length = ((this->_position->get_Y() - 16.0f) - static_cast<float>((this->_startPosition).Y)));
    if ((this->_length > 47.0f))
    {
        (this->_length = 47.0f);
        this->_position->Set_Vector2(::Microsoft::Xna::Framework::Vector2(static_cast<float>((this->_startPosition).X), (static_cast<float>(((this->_startPosition).Y + 16)) + this->_length)));
    }
    this->UpdateLeverState((((direction).Y * 0.25f) * ::ProjectZ::Game1::TimeMultiplier));
    this->UpdatePlayerPosition();
    if ((this->_length == 47.0f))
    {
        return false;
    }
    return true;
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjPullLever::UpdatePlayerPosition() -> void {
    ::ProjectZ::InGame::Map::MapManager::ObjLink->EntityPosition->Set_Vector2(::Microsoft::Xna::Framework::Vector2(this->_position->get_X(), ((this->_position->get_Y() + (::ProjectZ::InGame::Map::MapManager::ObjLink->get_BodyRectangle()).Height) - 2.0f)));
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjPullLever::UpdateLeverState(float offset) -> void {
    (::ProjectZ::InGame::GameObjects::Things::ObjPullLever::LeverState += (offset / 43.0f));
    (::ProjectZ::InGame::GameObjects::Things::ObjPullLever::LeverState = ::System::Math::Clamp(::ProjectZ::InGame::GameObjects::Things::ObjPullLever::LeverState, 0.0f, 1.0f));
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjPullLever::Update() -> void {
    bool insideRoom = (this->_field).Contains(::ProjectZ::InGame::Map::MapManager::ObjLink->get_CenterPosition());
    if (insideRoom)
    {
        (this->_isOpening = false);
    }
    if (this->_isOpening)
    {
        this->UpdateLeverState((0.25f * ::ProjectZ::Game1::TimeMultiplier));
    }
    else
    {
        if (((!this->_isGrabbed) && insideRoom))
        {
            this->UpdateLeverState(((-this->RetractingSpeed) * ::ProjectZ::Game1::TimeMultiplier));
        }
    }
    if ((!this->_isGrabbed))
    {
        this->_position->Move(::Microsoft::Xna::Framework::Vector2(0.0f, (-this->RetractingSpeed)));
        if ((this->_position->get_Y() < static_cast<float>((((this->_startPosition).Y + 16) + 4))))
        {
            this->_position->Set_Vector2(::Microsoft::Xna::Framework::Vector2(static_cast<float>((this->_startPosition).X), static_cast<float>((((this->_startPosition).Y + 16) + 4))));
        }
        (this->_length = ((this->_position->get_Y() - 16.0f) - static_cast<float>((this->_startPosition).Y)));
    }
    (this->_isGrabbed = false);
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjPullLever::Draw(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch) -> void {
    spriteBatch->Draw(this->_dictLeverTop->Texture, ::Microsoft::Xna::Framework::Rectangle(((this->_startPosition).X - 2), (this->_startPosition).Y, 4, (static_cast<int32_t>(this->_length) + 1)), ::System::Nullable<::Microsoft::Xna::Framework::Rectangle>((::Microsoft::Xna::Framework::Rectangle)(this->_dictLeverTop->ScaledRectangle)), ::Microsoft::Xna::Framework::Color::get_White());
    spriteBatch->Draw(this->_dictLever->Texture, ::Microsoft::Xna::Framework::Vector2((this->_position->get_X() - 8.0f), (this->_position->get_Y() - 16.0f)), ::System::Nullable<::Microsoft::Xna::Framework::Rectangle>((::Microsoft::Xna::Framework::Rectangle)(this->_dictLever->ScaledRectangle)), ::Microsoft::Xna::Framework::Color::get_White());
}

// ---- ObjWindfish.cs
auto ::ProjectZ::InGame::GameObjects::Things::ObjWindfish::__ctor_0() -> ::ProjectZ::InGame::GameObjects::Things::ObjWindfish* {
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_s(__S(1675));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjWindfish::__ctor_Map_i_i_s(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY, ::System::String* spawnKey) -> ::ProjectZ::InGame::GameObjects::Things::ObjWindfish* {
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->_spawnKey = spawnKey);
    (this->_spawnPosition = ::Microsoft::Xna::Framework::Vector2(static_cast<float>(posX), static_cast<float>(posY)));
    (this->_sprite = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite* { auto __t3 = ([&]() { auto __t1 = __S(1676); auto __t2 = (this->_drawPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>(posX), static_cast<float>(posY), 0.0f)); return (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_s_CPosition(__t1, __t2); }()); (__t3->Color = ::Microsoft::Xna::Framework::Color::get_Transparent()); (__t3->SpriteShader = ::ProjectZ::InGame::Graphics::Resources::WindFishShader); return __t3; }()));
    if ((!::System::String::IsNullOrEmpty(this->_spawnKey)))
    {
        this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::KeyChangeListenerComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::KeyChangeListenerComponent>())->__ctor_KeyChangeTemplate(([&]() { auto __t4 = this; return ::System::Delegate<void()>::Method((intptr_t)1691, __t4, [__t4]() -> void { __t4->OnKeyChange(); }); }()))));
    }
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent>())->__ctor_UpdateTemplate(([&]() { auto __t5 = this; return ::System::Delegate<void()>::Method((intptr_t)1692, __t5, [__t5]() -> void { __t5->Update(); }); }()))));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DrawCSpriteComponent>())->__ctor(this->_sprite, ::ProjectZ::InGame::Things::Values::LayerBackground)));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjWindfish::OnKeyChange() -> void {
    if (((!this->_isVisible) && ::System::String::op_Equality(::ProjectZ::Game1::GameManager->SaveManager->GetString_s(this->_spawnKey), __S(73))))
    {
        ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(1677), true, 1.0f, 0.0f, false, 0.0f);
        (this->_isVisible = true);
    }
    if ((this->_isVisible && ::System::String::op_Equality(::ProjectZ::Game1::GameManager->SaveManager->GetString_s(this->_spawnKey), __S(7))))
    {
        ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(1677), true, 1.0f, 0.0f, false, 0.0f);
        (this->_isVisible = false);
    }
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjWindfish::Update() -> void {
    (this->_hoverCounter += ::ProjectZ::Game1::DeltaTime);
    this->_drawPosition->set_Y(((this->_spawnPosition).Y + (::System::MathF::Sin((((this->_hoverCounter / 2000.0f) * 3.1415927f) * 2.0f)) * 2.0f)));
    if ((this->_isVisible && (this->_wobbleCounter < 3500.0)))
    {
        this->UpdateFadeAnimation(1);
    }
    if (((!this->_isVisible) && (this->_wobbleCounter > 0.0)))
    {
        this->UpdateFadeAnimation(-1);
    }
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjWindfish::UpdateFadeAnimation(int32_t dir) -> void {
    (this->_wobbleTime += static_cast<double>((::ProjectZ::Game1::DeltaTime / 125.0f)));
    (this->_wobbleCounter += static_cast<double>((::ProjectZ::Game1::DeltaTime * static_cast<float>(dir))));
    if ((this->_wobbleCounter < 0.0))
    {
        (this->_wobbleCounter = 0.0);
    }
    if ((this->_wobbleCounter > 3500.0))
    {
        (this->_wobbleCounter = 3500.0);
    }
    float offset = (0.05f - (0.05f * ::Microsoft::Xna::Framework::MathHelper::Clamp((static_cast<float>((this->_wobbleCounter - 2850.0)) / 650.0f), 0.0f, 1.0f)));
    float period = (25.0f - (5.0f * ::Microsoft::Xna::Framework::MathHelper::Clamp((static_cast<float>((this->_wobbleCounter - 1500.0)) / 2000.0f), 0.0f, 1.0f)));
    ::ProjectZ::InGame::Graphics::Resources::WindFishShader->FloatParameter->set_Item(__S(47), offset);
    ::ProjectZ::InGame::Graphics::Resources::WindFishShader->FloatParameter->set_Item(__S(1678), period);
    ::ProjectZ::InGame::Graphics::Resources::WindFishShader->FloatParameter->set_Item(__S(1679), static_cast<float>(this->_wobbleTime));
    float fadePercentage = (static_cast<float>(this->_wobbleCounter) / 3000.0f);
    (this->_sprite->Color = (::Microsoft::Xna::Framework::Color::get_White() * fadePercentage));
}

// ---- InterfaceButton.cs
auto ::ProjectZ::InGame::Interface::InterfaceButton::__ctor_0() -> ::ProjectZ::InGame::Interface::InterfaceButton* {
    this->custom_button_color_red = 40;
    this->custom_button_color_grn = 64;
    this->custom_button_color_blu = 128;
    this->custom_button_select_red = 90;
    this->custom_button_select_grn = 110;
    this->custom_button_select_blu = 170;
    this->custom_button_color_disabled_red = 100;
    this->custom_button_color_disabled_grn = 100;
    this->custom_button_color_disabled_blu = 100;
    this->custom_button_select_disabled_red = 150;
    this->custom_button_select_disabled_grn = 150;
    this->custom_button_select_disabled_blu = 150;
    this->::ProjectZ::InGame::Interface::InterfaceElement::__ctor();
    ::System::String* modFile = ::System::IO::Path::Combine(::ProjectZ::InGame::Things::Values::get_PathLAHDMods(), __S(3106));
    ::ProjectZ::InGame::Things::ModFile::Parse(modFile, static_cast<::System::Object*>(this));
    (this->Color = ::Microsoft::Xna::Framework::Color(this->custom_button_color_red, this->custom_button_color_grn, this->custom_button_color_blu));
    (this->SelectionColor = ::Microsoft::Xna::Framework::Color(this->custom_button_select_red, this->custom_button_select_grn, this->custom_button_select_blu));
    (this->Backup_Color = this->Color);
    (this->Backup_SelectionColor = this->SelectionColor);
    (this->Backup_Color_Disabled = ::Microsoft::Xna::Framework::Color(this->custom_button_color_disabled_red, this->custom_button_color_disabled_grn, this->custom_button_color_disabled_blu));
    (this->Backup_SelectionColor_Disabled = ::Microsoft::Xna::Framework::Color(this->custom_button_select_disabled_red, this->custom_button_select_disabled_grn, this->custom_button_select_disabled_blu));
    (this->Selectable = true);
    return this;
}

auto ::ProjectZ::InGame::Interface::InterfaceButton::__ctor_Point_Point_InterfaceElement_BFunction(::Microsoft::Xna::Framework::Point size, ::Microsoft::Xna::Framework::Point margin, ::ProjectZ::InGame::Interface::InterfaceElement* insideElement, ::System::Delegate<void(::ProjectZ::InGame::Interface::InterfaceElement*)>* clickFunction) -> ::ProjectZ::InGame::Interface::InterfaceButton* {
    this->::ProjectZ::InGame::Interface::InterfaceButton::__ctor_0();
    (this->Size = size);
    (this->Margin = margin);
    (this->InsideElement = insideElement);
    (this->ClickFunction = clickFunction);
    return this;
}

auto ::ProjectZ::InGame::Interface::InterfaceButton::__ctor_Point_Point_s_BFunction(::Microsoft::Xna::Framework::Point size, ::Microsoft::Xna::Framework::Point margin, ::System::String* text, ::System::Delegate<void(::ProjectZ::InGame::Interface::InterfaceElement*)>* clickFunction) -> ::ProjectZ::InGame::Interface::InterfaceButton* {
    this->::ProjectZ::InGame::Interface::InterfaceButton::__ctor_0();
    (this->Size = size);
    (this->Margin = margin);
    (this->InsideLabel = (::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceLabel>())->__ctor_s_Point_Point(text, size, ::Microsoft::Xna::Framework::Point::get_Zero()));
    (this->InsideElement = static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(this->InsideLabel));
    (this->ClickFunction = clickFunction);
    return this;
}

auto ::ProjectZ::InGame::Interface::InterfaceButton::__ctor_Point_Point_s_s_BFunction(::Microsoft::Xna::Framework::Point size, ::Microsoft::Xna::Framework::Point margin, ::System::String* labelKey, ::System::String* gameSetting, ::System::Delegate<void(::ProjectZ::InGame::Interface::InterfaceElement*)>* clickFunction) -> ::ProjectZ::InGame::Interface::InterfaceButton* {
    this->::ProjectZ::InGame::Interface::InterfaceButton::__ctor_0();
    (this->Size = size);
    (this->Margin = margin);
    (this->InsideLabel = (::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceLabel>())->__ctor_s_Point_Point(__S(0), size, ::Microsoft::Xna::Framework::Point::get_Zero()));
    (this->LabelKey = labelKey);
    (this->InsideElement = static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(this->InsideLabel));
    (this->ClickFunction = clickFunction);
    (this->GameSetting = gameSetting);
    return this;
}

auto ::ProjectZ::InGame::Interface::InterfaceButton::Select(::ProjectZ::InGame::Interface::InterfaceElement_Directions direction, bool animate) -> void {
    { auto __t1 = this->InsideElement; if (__t1 != nullptr) { __t1->Select(direction, animate); } };
    this->::ProjectZ::InGame::Interface::InterfaceElement::Select(direction, animate);
}

auto ::ProjectZ::InGame::Interface::InterfaceButton::Deselect(bool animate) -> void {
    { auto __t1 = this->InsideElement; if (__t1 != nullptr) { __t1->Deselect(animate); } };
    this->::ProjectZ::InGame::Interface::InterfaceElement::Deselect(animate);
}

auto ::ProjectZ::InGame::Interface::InterfaceButton::PressedButton(::ProjectZ::InGame::Controls::CButtons pressedButton) -> ::ProjectZ::InGame::Interface::InterfaceElement_InputEventReturn {
    ::ProjectZ::InGame::Interface::InterfacePage* currentPage = ::ProjectZ::Game1::UiPageManager->GetCurrentPage();
    ::System::String* buttonText = ([&]() -> ::System::String* { auto __t1 = this->InsideLabel; return __t1 != nullptr ? (::System::String*)__t1->get_Text() : static_cast<::System::String*>(nullptr); }());
    if (((static_cast<::System::Object*>(currentPage) != static_cast<::System::Object*>(nullptr)) && (currentPage->GetType() == ::System::TypeOf<::ProjectZ::InGame::Pages::MainMenuPage>())))
    {
        if (((pressedButton == ::ProjectZ::InGame::Controls::CButtons::Start) && (::System::String::op_Equality(buttonText, __S(3107)) || ::System::String::op_Equality(buttonText, __S(3108)))))
        {
            return ::ProjectZ::InGame::Interface::InterfaceElement_InputEventReturn::Nothing;
        }
        if (((pressedButton != ::ProjectZ::InGame::Controls::CButtons::Start) && (pressedButton != ::ProjectZ::InGame::Controls::ControlHandler::ConfirmButton)))
        {
            return ::ProjectZ::InGame::Interface::InterfaceElement_InputEventReturn::Nothing;
        }
    }
    else
    {
        if ((pressedButton != ::ProjectZ::InGame::Controls::ControlHandler::ConfirmButton))
        {
            return ::ProjectZ::InGame::Interface::InterfaceElement_InputEventReturn::Nothing;
        }
    }
    if ((this->ClickFunction != static_cast<::System::Delegate<void(::ProjectZ::InGame::Interface::InterfaceElement*)>*>(nullptr)))
    {
        if ((!::System::String::op_Equality(buttonText, __S(629)) && !::System::String::op_Equality(buttonText, __S(3109))))
        {
            ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(39), true, 1.0f, 0.0f, false, 0.0f);
        }
        this->ClickFunction->Invoke(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(this));
        return ::ProjectZ::InGame::Interface::InterfaceElement_InputEventReturn::Something;
    }
    return ::ProjectZ::InGame::Interface::InterfaceElement_InputEventReturn::Nothing;
}

auto ::ProjectZ::InGame::Interface::InterfaceButton::Draw(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch, ::Microsoft::Xna::Framework::Vector2 drawPosition, float scale, float transparency) -> void {
    this->::ProjectZ::InGame::Interface::InterfaceElement::Draw(spriteBatch, drawPosition, scale, transparency);
    { auto __t1 = this->InsideElement; if (__t1 != nullptr) { __t1->Draw(spriteBatch, drawPosition, scale, transparency); } };
}

// ---- AchievementOverlay.cs
namespace {
constexpr int kToastPrefixPx = 10;
constexpr int kToastTitlePx = kToastPrefixPx;
constexpr int kToastHeight = 26;
constexpr int kToastIconSize = 18;
constexpr int kToastTextX = 27;
constexpr int kToastRightPad = 5;

bool achievementToastEnabled() {
    return !::ProjectZ::InGame::Things::GameSettings::HideAchievement;
}

bool achievementDialogVisible() {
    const auto* game = ::ProjectZ::Game1::GameManager;
    const auto* overlay = game ? game->InGameOverlay : nullptr;
    const auto* dialog = overlay ? overlay->TextboxOverlay : nullptr;
    // IsOpen catches the first frame; opacity also covers the close animation.
    return dialog && (dialog->IsOpen || dialog->_currentOpacity > 0.0f);
}
}

auto ::ProjectZ::InGame::Overlay::AchievementOverlay::__ctor() -> ::ProjectZ::InGame::Overlay::AchievementOverlay* {
    this->_state = ::ProjectZ::InGame::Overlay::AchievementOverlay_ToastState::Idle;
    this->_prefixText = __S(0);
    this->_titleText = __S(0);
    this->custom_toast_show = true;
    this->custom_toast_offsetx = 0;
    this->custom_toast_offsety = 0;
    this->custom_toast_margin = 16;
    this->custom_toast_slidetime = 350.0f;
    this->custom_toast_holdtime = 3500.0f;
    this->custom_toast_red = 40;
    this->custom_toast_grn = 64;
    this->custom_toast_blu = 128;
    this->custom_toast_alpha = 0.85f;
    this->custom_title_red = 255;
    this->custom_title_grn = 255;
    this->custom_title_blu = 70;
    ::System::String* modFile = ::System::IO::Path::Combine(::ProjectZ::InGame::Things::Values::get_PathLAHDMods(), __S(53));
    ::ProjectZ::InGame::Things::ModFile::Parse(modFile, static_cast<::System::Object*>(this));
    (this->_backgroundColor = (::Microsoft::Xna::Framework::Color(this->custom_toast_red, this->custom_toast_grn, this->custom_toast_blu) * this->custom_toast_alpha));
    (this->_titleColor = ::Microsoft::Xna::Framework::Color(this->custom_title_red, this->custom_title_grn, this->custom_title_blu));
    return this;
}

auto ::ProjectZ::InGame::Overlay::AchievementOverlay::Push(int32_t index_) -> void {
    {
        ::System::Lock __lock2(::ProjectZ::InGame::Overlay::AchievementOverlay::_pending);
        {
            ::ProjectZ::InGame::Overlay::AchievementOverlay::_pending->Enqueue(index_);
        }
    }
}

auto ::ProjectZ::InGame::Overlay::AchievementOverlay::TryStartNext() -> bool {
    int32_t index_ = int32_t{};
    {
        ::System::Lock __lock2(::ProjectZ::InGame::Overlay::AchievementOverlay::_pending);
        {
            if ((::ProjectZ::InGame::Overlay::AchievementOverlay::_pending->get_Count() == 0))
            {
                return false;
            }
            (index_ = ::ProjectZ::InGame::Overlay::AchievementOverlay::_pending->Dequeue());
        }
    }
    auto* language = ::ProjectZ::Game1::LanguageManager;
    auto* id = ::System::ToStr(index_);
    this->_icon = ::ProjectZ::InGame::Graphics::Resources::GetTexture(::System::String::Concat(::System::String::Concat(__S(57), id), __S(58)));
    this->_titleText = language->GetString(::System::String::Concat(__S(59), id), __S(38), false, false);
    const bool chinese = ::System::String::op_Equality(language->CurrentLanguageCode, __S(56));
    this->_prefixText = chinese ? ::System::String::New(u"成就解锁：")
        : ::System::String::Concat(language->GetString(__S(60), __S(38), false, false), __S(61));
    this->_prefixWidth = static_cast<int>(::cn::measure(this->_prefixText, kToastPrefixPx).X);
    this->_titleBudget = -1;
    this->_state = AchievementOverlay_ToastState::SlideIn;
    this->_counter = 0.0f;
    return true;
}

void ::ProjectZ::InGame::Overlay::AchievementOverlay::FitTitle(int width) {
    if (this->_titleBudget == width) return;
    this->_titleBudget = width;
    this->_visibleTitle = this->_titleText;
    this->_titleWidth = static_cast<int>(::cn::measure(this->_titleText, kToastTitlePx).X);
    if (this->_titleWidth <= width) return;

    constexpr char16_t ellipsis = u'…';
    const int ellipsisWidth = static_cast<int>(::cn::advance(ellipsis, kToastTitlePx));
    if (width < ellipsisWidth) {
        this->_visibleTitle = __S(0);
        this->_titleWidth = 0;
        return;
    }
    const auto& source = this->_titleText->s;
    size_t end = 0;
    int used = 0;
    while (end < source.size()) {
        size_t next = end + 1;
        char16_t ch = source[end];
        if (ch >= 0xd800 && ch <= 0xdbff && next < source.size() && source[next] >= 0xdc00 && source[next] <= 0xdfff) {
            ++next;
            ch = u'\ufffd';
        }
        const int advance = static_cast<int>(::cn::advance(ch, kToastTitlePx));
        if (used + advance + ellipsisWidth > width) break;
        used += advance;
        end = next;
    }
    while (end > 0 && (source[end - 1] == u' ' || source[end - 1] == u'　')) {
        used -= static_cast<int>(::cn::advance(source[--end], kToastTitlePx));
    }
    this->_visibleTitle = ::System::String::New(source.substr(0, end) + ellipsis);
    this->_titleWidth = used + ellipsisWidth;
}

void ::ProjectZ::InGame::Overlay::AchievementOverlay::Update() {
    using State = AchievementOverlay_ToastState;
    // The option cancels both the active banner and any unseen notifications.
    // Achievement recording and the separate sound option remain independent.
    if (!this->custom_toast_show || !achievementToastEnabled()) {
        this->_state = State::Idle;
        this->_counter = 0.0f;
        ::System::Lock lock(_pending);
        _pending->Clear();
        return;
    }
    // Do not consume the queue or animation/hold time while a dialog is shown.
    if (achievementDialogVisible() || ::ProjectZ::Base::UI::UiManager::HideOverlay) return;
    if (this->_state == State::Idle && !this->TryStartNext()) return;

    this->_counter += ::ProjectZ::Game1::DeltaTime;
    const float slideTime = std::max(1.0f, this->custom_toast_slidetime);
    float progress = 1.0f;
    switch (this->_state) {
        case State::SlideIn:
            if (this->_counter >= slideTime) { this->_state = State::Hold; this->_counter = 0.0f; }
            else progress = std::clamp(this->_counter / slideTime, 0.0f, 1.0f);
            break;
        case State::Hold:
            if (this->_counter >= this->custom_toast_holdtime) { this->_state = State::SlideOut; this->_counter = 0.0f; }
            break;
        case State::SlideOut:
            if (this->_counter >= slideTime) { this->_state = State::Idle; this->_counter = 0.0f; return; }
            progress = 1.0f - std::clamp(this->_counter / slideTime, 0.0f, 1.0f);
            break;
        case State::Idle:
            return;
    }
    const int width = ::ProjectZ::Game1::WindowWidth;
    const int height = ::ProjectZ::Game1::WindowHeight;
    const int inset = std::clamp<int>(this->custom_toast_margin, 0, 24);
    if (width < kToastTextX + kToastRightPad + this->_prefixWidth || height < kToastHeight) {
        this->_boxRect = {};
        return;
    }
    const int xInset = width >= kToastTextX + kToastRightPad + this->_prefixWidth + inset ? inset : 0;
    this->FitTitle(std::clamp(width - xInset - kToastTextX - kToastRightPad - this->_prefixWidth, 0, 190));
    const int boxWidth = kToastTextX + this->_prefixWidth + this->_titleWidth + kToastRightPad;
    const int x = static_cast<int>(std::clamp<int64_t>(static_cast<int64_t>(width) - boxWidth - xInset + this->custom_toast_offsetx, 0, width - boxWidth));
    const int y = static_cast<int>(std::clamp<int64_t>(static_cast<int64_t>(height) - kToastHeight - inset + this->custom_toast_offsety, 0, height - kToastHeight));
    this->_alpha = std::sin(1.5707964f * progress);
    this->_boxRect = {x, height - static_cast<int>((height - y) * this->_alpha), boxWidth, kToastHeight};
}

void ::ProjectZ::InGame::Overlay::AchievementOverlay::Draw(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch) {
    using namespace ::Microsoft::Xna::Framework;
    if (this->_state == AchievementOverlay_ToastState::Idle || !this->custom_toast_show || !achievementToastEnabled()
        || achievementDialogVisible() || ::ProjectZ::Base::UI::UiManager::HideOverlay || this->_boxRect.Width <= 0 || this->_alpha <= 0.0f) return;

    // Draw the background in the same gated pass as the icon and text. A separate
    // UiManager rectangle could still show on the frame in which dialogue starts.
    const auto& box = this->_boxRect;
    auto* white = ::ProjectZ::InGame::Graphics::Resources::SprWhite;
    if (white) spriteBatch->Draw(white, box, this->_backgroundColor * this->_alpha);
    if (this->_icon) {
        spriteBatch->Draw(this->_icon, Rectangle(box.X + 4, box.Y + 4, kToastIconSize, kToastIconSize), Color::get_White() * this->_alpha);
    }
    const float x = static_cast<float>(box.X + kToastTextX);
    ::cn::draw(spriteBatch, this->_prefixText, Vector2(x, static_cast<float>(box.Y + (kToastHeight - kToastPrefixPx) / 2)),
               Color::get_White() * this->_alpha, kToastPrefixPx);
    ::cn::draw(spriteBatch, this->_visibleTitle, Vector2(x + this->_prefixWidth, static_cast<float>(box.Y + (kToastHeight - kToastTitlePx) / 2)),
               this->_titleColor * this->_alpha, kToastTitlePx);
}

// ---- CastleSequence.cs
auto ::ProjectZ::InGame::Overlay::Sequences::CastleSequence::__ctor() -> ::ProjectZ::InGame::Overlay::Sequences::CastleSequence* {
    this->::ProjectZ::InGame::Overlay::Sequences::GameSequence::__ctor();
    (this->_sequenceWidth = 160);
    (this->_sequenceHeight = 144);
    (this->_usePixelGrid = true);
    return this;
}

auto ::ProjectZ::InGame::Overlay::Sequences::CastleSequence::OnStart() -> void {
    this->Sprites->Clear();
    this->SpriteDict->Clear();
    ::Microsoft::Xna::Framework::Vector2 position = ::Microsoft::Xna::Framework::Vector2::get_Zero();
    this->Sprites->Add(static_cast<::ProjectZ::InGame::Overlay::Sequences::SeqDrawable*>((::System::gc_alloc<::ProjectZ::InGame::Overlay::Sequences::SeqSprite>())->__ctor(__S(241), position, 0, false)));
    ([&]() { auto __t1 = __S(242); auto __t2 = static_cast<::ProjectZ::InGame::Overlay::Sequences::SeqDrawable*>(([&]() -> ::ProjectZ::InGame::Overlay::Sequences::SeqAnimation* { auto __t3 = (::System::gc_alloc<::ProjectZ::InGame::Overlay::Sequences::SeqAnimation>())->__ctor(__S(243), __S(226), ::Microsoft::Xna::Framework::Vector2(((position).X - 24.0f), ((position).Y + 155.0f)), 1); (__t3->Shader = ::ProjectZ::InGame::Graphics::Resources::ColorShader); (__t3->Color = ::ProjectZ::Game1::GameManager->get_CloakColor()); return __t3; }())); this->AddDrawable(__t1, __t2); }());
    this->AddDrawable(__S(244), static_cast<::ProjectZ::InGame::Overlay::Sequences::SeqDrawable*>((::System::gc_alloc<::ProjectZ::InGame::Overlay::Sequences::SeqAnimation>())->__ctor(__S(245), __S(246), ::Microsoft::Xna::Framework::Vector2(((position).X + 91.0f), ((position).Y + 119.0f)), 1)));
    this->AddDrawable(__S(247), static_cast<::ProjectZ::InGame::Overlay::Sequences::SeqDrawable*>((::System::gc_alloc<::ProjectZ::InGame::Overlay::Sequences::SeqAnimation>())->__ctor(__S(248), __S(232), ::Microsoft::Xna::Framework::Vector2(((position).X + 176.0f), ((position).Y + 145.0f)), 2)));
    this->AddDrawable(__S(249), static_cast<::ProjectZ::InGame::Overlay::Sequences::SeqDrawable*>((::System::gc_alloc<::ProjectZ::InGame::Overlay::Sequences::SeqColor>())->__ctor(::Microsoft::Xna::Framework::Rectangle(static_cast<int32_t>((position).X), static_cast<int32_t>((position).Y), 160, 144), ::Microsoft::Xna::Framework::Color::get_Transparent(), 3)));
    ::ProjectZ::Game1::GameManager->StartDialogPath(__S(250));
    this->::ProjectZ::InGame::Overlay::Sequences::GameSequence::OnStart();
}

// ---- GravestoneSequence.cs
auto ::ProjectZ::InGame::Overlay::Sequences::GravestoneSequence::__ctor() -> ::ProjectZ::InGame::Overlay::Sequences::GravestoneSequence* {
    this->::ProjectZ::InGame::Overlay::Sequences::GameSequence::__ctor();
    (this->_sequenceWidth = 160);
    (this->_sequenceHeight = 144);
    (this->_usePixelGrid = true);
    return this;
}

auto ::ProjectZ::InGame::Overlay::Sequences::GravestoneSequence::OnStart() -> void {
    this->Sprites->Clear();
    this->SpriteDict->Clear();
    ::Microsoft::Xna::Framework::Vector2 position = ::Microsoft::Xna::Framework::Vector2::get_Zero();
    this->Sprites->Add(static_cast<::ProjectZ::InGame::Overlay::Sequences::SeqDrawable*>((::System::gc_alloc<::ProjectZ::InGame::Overlay::Sequences::SeqSprite>())->__ctor(__S(296), position, 0, false)));
    ([&]() { auto __t1 = __S(297); auto __t2 = static_cast<::ProjectZ::InGame::Overlay::Sequences::SeqDrawable*>(([&]() -> ::ProjectZ::InGame::Overlay::Sequences::SeqAnimation* { auto __t3 = (::System::gc_alloc<::ProjectZ::InGame::Overlay::Sequences::SeqAnimation>())->__ctor(__S(298), __S(299), ::Microsoft::Xna::Framework::Vector2(((position).X + 75.0f), ((position).Y + 101.0f)), 1); (__t3->Shader = ::ProjectZ::InGame::Graphics::Resources::ColorShader); (__t3->Color = ::ProjectZ::Game1::GameManager->get_CloakColor()); return __t3; }())); this->AddDrawable(__t1, __t2); }());
    this->AddDrawable(__S(300), static_cast<::ProjectZ::InGame::Overlay::Sequences::SeqDrawable*>((::System::gc_alloc<::ProjectZ::InGame::Overlay::Sequences::SeqAnimation>())->__ctor(__S(245), __S(246), ::Microsoft::Xna::Framework::Vector2(((position).X + 173.0f), ((position).Y + 102.0f)), 1)));
    this->AddDrawable(__S(301), static_cast<::ProjectZ::InGame::Overlay::Sequences::SeqDrawable*>((::System::gc_alloc<::ProjectZ::InGame::Overlay::Sequences::SeqColor>())->__ctor(::Microsoft::Xna::Framework::Rectangle(static_cast<int32_t>((position).X), static_cast<int32_t>((position).Y), 160, 144), ::Microsoft::Xna::Framework::Color::get_Transparent(), 2)));
    ([&]() { auto __t4 = __S(302); auto __t5 = static_cast<::ProjectZ::InGame::Overlay::Sequences::SeqDrawable*>(([&]() -> ::ProjectZ::InGame::Overlay::Sequences::SeqSprite* { auto __t6 = (::System::gc_alloc<::ProjectZ::InGame::Overlay::Sequences::SeqSprite>())->__ctor(__S(303), position, 1, true); (__t6->Color = ::Microsoft::Xna::Framework::Color::get_Transparent()); return __t6; }())); this->AddDrawable(__t4, __t5); }());
    ::ProjectZ::Game1::GameManager->StartDialogPath(__S(304));
    this->::ProjectZ::InGame::Overlay::Sequences::GameSequence::OnStart();
}

// ---- PaintingSequence.cs
auto ::ProjectZ::InGame::Overlay::Sequences::PaintingSequence::__ctor() -> ::ProjectZ::InGame::Overlay::Sequences::PaintingSequence* {
    this->closeTimer = 1000.0f;
    this->::ProjectZ::InGame::Overlay::Sequences::GameSequence::__ctor();
    (this->_sequenceWidth = 160);
    (this->_sequenceHeight = 144);
    (this->_usePixelGrid = true);
    (this->_textBoxOffset = false);
    this->Sprites->Add(static_cast<::ProjectZ::InGame::Overlay::Sequences::SeqDrawable*>((::System::gc_alloc<::ProjectZ::InGame::Overlay::Sequences::SeqSprite>())->__ctor(__S(326), ::Microsoft::Xna::Framework::Vector2(0.0f, 0.0f), 0, false)));
    return this;
}

auto ::ProjectZ::InGame::Overlay::Sequences::PaintingSequence::Update() -> void {
    this->::ProjectZ::InGame::Overlay::Sequences::GameSequence::Update();
    (this->closeTimer -= ::ProjectZ::Game1::DeltaTime);
    if ((::ProjectZ::InGame::Controls::ControlHandler::ButtonPressed(::ProjectZ::InGame::Controls::CButtons::Start, false) || (((!::ProjectZ::Game1::GameManager->DialogIsRunning()) && (this->closeTimer <= 0.0f)) && (::ProjectZ::InGame::Controls::ControlHandler::ButtonPressed(::ProjectZ::InGame::Controls::ControlHandler::CancelButton, false) || ::ProjectZ::InGame::Controls::ControlHandler::ButtonPressed(::ProjectZ::InGame::Controls::ControlHandler::ConfirmButton, false)))))
    {
        (this->closeTimer = 1000.0f);
        ::ProjectZ::Game1::GameManager->InGameOverlay->CloseOverlay();
    }
}

// ---- PictureSequence.cs
auto ::ProjectZ::InGame::Overlay::Sequences::PictureSequence::__ctor() -> ::ProjectZ::InGame::Overlay::Sequences::PictureSequence* {
    this->closeTimer = 1000.0f;
    this->::ProjectZ::InGame::Overlay::Sequences::GameSequence::__ctor();
    (this->_sequenceWidth = 103);
    (this->_sequenceHeight = 128);
    (this->_usePixelGrid = true);
    this->Sprites->Add(static_cast<::ProjectZ::InGame::Overlay::Sequences::SeqDrawable*>((::System::gc_alloc<::ProjectZ::InGame::Overlay::Sequences::SeqSprite>())->__ctor(__S(328), ::Microsoft::Xna::Framework::Vector2(0.0f, 0.0f), 0, false)));
    return this;
}

auto ::ProjectZ::InGame::Overlay::Sequences::PictureSequence::Update() -> void {
    this->::ProjectZ::InGame::Overlay::Sequences::GameSequence::Update();
    (this->closeTimer -= ::ProjectZ::Game1::DeltaTime);
    if ((::ProjectZ::InGame::Controls::ControlHandler::ButtonPressed(::ProjectZ::InGame::Controls::CButtons::Start, false) || (((!::ProjectZ::Game1::GameManager->DialogIsRunning()) && (this->closeTimer <= 0.0f)) && (::ProjectZ::InGame::Controls::ControlHandler::ButtonPressed(::ProjectZ::InGame::Controls::ControlHandler::CancelButton, false) || ::ProjectZ::InGame::Controls::ControlHandler::ButtonPressed(::ProjectZ::InGame::Controls::ControlHandler::ConfirmButton, false)))))
    {
        (this->closeTimer = 1000.0f);
        ::ProjectZ::Game1::GameManager->InGameOverlay->CloseOverlay();
        ::ProjectZ::Game1::GameManager->StartDialogPath(__S(329));
    }
}

// ---- CopyConfirmationPage.cs
auto ::ProjectZ::InGame::Pages::CopyConfirmationPage::__ctor(int32_t width, int32_t height) -> ::ProjectZ::InGame::Pages::CopyConfirmationPage* {
    this->::ProjectZ::InGame::Interface::InterfacePage::__ctor();
    {
        (this->_confirmLayout = ([&]() -> ::ProjectZ::InGame::Interface::InterfaceListLayout* { auto __t1 = (::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceListLayout>())->__ctor(); (__t1->Size = ::Microsoft::Xna::Framework::Point(width, height)); (__t1->Selectable = true); return __t1; }()));
        this->_confirmLayout->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(([&]() -> ::ProjectZ::InGame::Interface::InterfaceButton* { auto __t2 = (::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceButton>())->__ctor_Point_Point_s_BFunction(::Microsoft::Xna::Framework::Point(170, 36), ::Microsoft::Xna::Framework::Point(5, 5), __S(3123), static_cast<::System::Delegate<void(::ProjectZ::InGame::Interface::InterfaceElement*)>*>(nullptr)); (__t2->Selectable = false); return __t2; }())));
        ::ProjectZ::InGame::Interface::InterfaceListLayout* yesNoLayout = ([&]() -> ::ProjectZ::InGame::Interface::InterfaceListLayout* { auto __t3 = (::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceListLayout>())->__ctor(); (__t3->Size = ::Microsoft::Xna::Framework::Point(200, 30)); (__t3->HorizontalMode = true); (__t3->Selectable = true); return __t3; }());
        yesNoLayout->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>((::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceButton>())->__ctor_Point_Point_s_BFunction(::Microsoft::Xna::Framework::Point(82, 26), ::Microsoft::Xna::Framework::Point(3, 0), __S(3124), ::System::Delegate<void(::ProjectZ::InGame::Interface::InterfaceElement*)>::New({static_cast<::System::Object*>(this)}, [=, this](::ProjectZ::InGame::Interface::InterfaceElement* element) -> void
            {
                this->OnClickDeleteYes();
                return;
            }))));
        yesNoLayout->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>((::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceButton>())->__ctor_Point_Point_s_BFunction(::Microsoft::Xna::Framework::Point(82, 26), ::Microsoft::Xna::Framework::Point(3, 0), __S(3125), ::System::Delegate<void(::ProjectZ::InGame::Interface::InterfaceElement*)>::New({static_cast<::System::Object*>(this)}, [=, this](::ProjectZ::InGame::Interface::InterfaceElement* element) -> void
            {
                this->OnClickDeleteNo();
                return;
            }))));
        this->_confirmLayout->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(yesNoLayout));
    }
    (this->PageLayout = static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(this->_confirmLayout));
    return this;
}

auto ::ProjectZ::InGame::Pages::CopyConfirmationPage::OnLoad(::System::Collections::Generic::Dictionary<::System::String*, ::System::Object*>* intent) -> void {
    this->::ProjectZ::InGame::Interface::InterfacePage::OnLoad(intent);
    this->_confirmLayout->Deselect(false);
    this->_confirmLayout->Select(::ProjectZ::InGame::Interface::InterfaceElement_Directions::Right, false);
}

auto ::ProjectZ::InGame::Pages::CopyConfirmationPage::Update(::ProjectZ::InGame::Controls::CButtons pressedButtons, ::Microsoft::Xna::Framework::GameTime* gameTime) -> void {
    this->::ProjectZ::InGame::Interface::InterfacePage::Update(pressedButtons, gameTime);
    if (::ProjectZ::InGame::Controls::ControlHandler::ButtonPressed(::ProjectZ::InGame::Controls::ControlHandler::CancelButton, false))
    {
        this->Abort();
    }
}

auto ::ProjectZ::InGame::Pages::CopyConfirmationPage::OnClickDeleteYes() -> void {
    ::System::Collections::Generic::Dictionary<::System::String*, ::System::Object*>* intent = ::System::gc_new<::System::Collections::Generic::Dictionary<::System::String*, ::System::Object*>>();
    intent->Add(__S(3126), ::System::box<bool>(true));
    ::ProjectZ::Game1::UiPageManager->PopPage(intent, ::ProjectZ::InGame::Pages::PageManager_TransitionAnimation::Fade, ::ProjectZ::InGame::Pages::PageManager_TransitionAnimation::Fade, false);
}

auto ::ProjectZ::InGame::Pages::CopyConfirmationPage::OnClickDeleteNo() -> void {
    this->Abort();
}

auto ::ProjectZ::InGame::Pages::CopyConfirmationPage::Abort() -> void {
    ::System::Collections::Generic::Dictionary<::System::String*, ::System::Object*>* intent = ::System::gc_new<::System::Collections::Generic::Dictionary<::System::String*, ::System::Object*>>();
    intent->Add(__S(3126), ::System::box<bool>(false));
    ::ProjectZ::Game1::UiPageManager->PopPage(intent, ::ProjectZ::InGame::Pages::PageManager_TransitionAnimation::Fade, ::ProjectZ::InGame::Pages::PageManager_TransitionAnimation::Fade, false);
}

// ---- PageManager.cs
auto ::ProjectZ::InGame::Pages::PageManager::Load(::Microsoft::Xna::Framework::Content::ContentManager* content) -> void {
    ::System::String* modFile = ::System::IO::Path::Combine(::ProjectZ::InGame::Things::Values::get_PathLAHDMods(), __S(3194));
    ::ProjectZ::InGame::Things::ModFile::Parse(modFile, static_cast<::System::Object*>(this));
    ::System::String* modFileB = ::System::IO::Path::Combine(::ProjectZ::InGame::Things::Values::get_PathLAHDMods(), __S(3195));
    ::ProjectZ::InGame::Things::ModFile::ParseStatic(modFileB, ::System::TypeOf<::ProjectZ::InGame::Interface::InterfaceElement>());
    (::ProjectZ::InGame::Interface::InterfaceElement::MainTextColor = ::Microsoft::Xna::Framework::Color(::ProjectZ::InGame::Interface::InterfaceElement::label_text_color_red, ::ProjectZ::InGame::Interface::InterfaceElement::label_text_color_grn, ::ProjectZ::InGame::Interface::InterfaceElement::label_text_color_blu));
    (this->_width = (::ProjectZ::InGame::Things::Values::MinWidth - 32));
    (this->_height = (::ProjectZ::InGame::Things::Values::get_MinHeight() - (::ProjectZ::Game1::get_PlatformPresentation()->get_UseCompactMenus() ? 16 : 32)));
    this->AddPage(static_cast<::ProjectZ::InGame::Interface::InterfacePage*>((::System::gc_alloc<::ProjectZ::InGame::Pages::MainMenuPage>())->__ctor(this->_width, this->_height)));
    this->AddPage(static_cast<::ProjectZ::InGame::Interface::InterfacePage*>((::System::gc_alloc<::ProjectZ::InGame::Pages::CopyPage>())->__ctor(this->_width, this->_height)));
    this->AddPage(static_cast<::ProjectZ::InGame::Interface::InterfacePage*>((::System::gc_alloc<::ProjectZ::InGame::Pages::CopyConfirmationPage>())->__ctor(this->_width, this->_height)));
    this->AddPage(static_cast<::ProjectZ::InGame::Interface::InterfacePage*>((::System::gc_alloc<::ProjectZ::InGame::Pages::DeleteSaveSlotPage>())->__ctor(this->_width, this->_height)));
    this->AddPage(static_cast<::ProjectZ::InGame::Interface::InterfacePage*>((::System::gc_alloc<::ProjectZ::InGame::Pages::NewGamePage>())->__ctor(this->_width, this->_height)));
    this->AddPage(static_cast<::ProjectZ::InGame::Interface::InterfacePage*>((::System::gc_alloc<::ProjectZ::InGame::Pages::SettingsPage>())->__ctor(this->_width, this->_height)));
    this->AddPage(static_cast<::ProjectZ::InGame::Interface::InterfacePage*>((::System::gc_alloc<::ProjectZ::InGame::Pages::GameSettingsPage>())->__ctor(this->_width, this->_height, content)));
    this->AddPage(static_cast<::ProjectZ::InGame::Interface::InterfacePage*>((::System::gc_alloc<::ProjectZ::InGame::Pages::VideoSettingsPage>())->__ctor(this->_width, this->_height)));
    this->AddPage(static_cast<::ProjectZ::InGame::Interface::InterfacePage*>((::System::gc_alloc<::ProjectZ::InGame::Pages::GraphicsSettingsPage>())->__ctor(this->_width, this->_height)));
    this->AddPage(static_cast<::ProjectZ::InGame::Interface::InterfacePage*>((::System::gc_alloc<::ProjectZ::InGame::Pages::AudioSettingsPage>())->__ctor(this->_width, this->_height)));
    this->AddPage(static_cast<::ProjectZ::InGame::Interface::InterfacePage*>((::System::gc_alloc<::ProjectZ::InGame::Pages::ControlSettingsPage>())->__ctor(this->_width, this->_height)));
    this->AddPage(static_cast<::ProjectZ::InGame::Interface::InterfacePage*>((::System::gc_alloc<::ProjectZ::InGame::Pages::ControlMappingPage>())->__ctor(this->_width, this->_height)));
    this->AddPage(static_cast<::ProjectZ::InGame::Interface::InterfacePage*>((::System::gc_alloc<::ProjectZ::InGame::Pages::ControlOnScreenPage>())->__ctor(this->_width, this->_height)));
    this->AddPage(static_cast<::ProjectZ::InGame::Interface::InterfacePage*>((::System::gc_alloc<::ProjectZ::InGame::Pages::CameraSettingsPage>())->__ctor(this->_width, this->_height)));
    this->AddPage(static_cast<::ProjectZ::InGame::Interface::InterfacePage*>((::System::gc_alloc<::ProjectZ::InGame::Pages::CameraCustomPage>())->__ctor(this->_width, this->_height)));
    this->AddPage(static_cast<::ProjectZ::InGame::Interface::InterfacePage*>((::System::gc_alloc<::ProjectZ::InGame::Pages::ReduxSettingsPage>())->__ctor(this->_width, this->_height, content)));
    this->AddPage(static_cast<::ProjectZ::InGame::Interface::InterfacePage*>((::System::gc_alloc<::ProjectZ::InGame::Pages::ModifierSettingsPage>())->__ctor(this->_width, this->_height)));
    this->AddPage(static_cast<::ProjectZ::InGame::Interface::InterfacePage*>((::System::gc_alloc<::ProjectZ::InGame::Pages::SwordInteractPage>())->__ctor(this->_width, this->_height)));
    this->AddPage(static_cast<::ProjectZ::InGame::Interface::InterfacePage*>((::System::gc_alloc<::ProjectZ::InGame::Pages::PresetOptionsPage>())->__ctor(this->_width, this->_height)));
    this->AddPage(static_cast<::ProjectZ::InGame::Interface::InterfacePage*>((::System::gc_alloc<::ProjectZ::InGame::Pages::CheatsSettingsPage>())->__ctor(this->_width, this->_height)));
    this->AddPage(static_cast<::ProjectZ::InGame::Interface::InterfacePage*>((::System::gc_alloc<::ProjectZ::InGame::Pages::AchievementsPage>())->__ctor(this->_width, this->_height)));
    this->AddPage(static_cast<::ProjectZ::InGame::Interface::InterfacePage*>((::System::gc_alloc<::ProjectZ::InGame::Pages::AchievementsResetPage>())->__ctor(this->_width, this->_height)));
    this->AddPage(static_cast<::ProjectZ::InGame::Interface::InterfacePage*>((::System::gc_alloc<::ProjectZ::InGame::Pages::GameMenuPage>())->__ctor(this->_width, this->_height)));
    this->AddPage(static_cast<::ProjectZ::InGame::Interface::InterfacePage*>((::System::gc_alloc<::ProjectZ::InGame::Pages::QuitGamePage>())->__ctor(this->_width, this->_height)));
    this->AddPage(static_cast<::ProjectZ::InGame::Interface::InterfacePage*>((::System::gc_alloc<::ProjectZ::InGame::Pages::GameOverPage>())->__ctor(this->_width, this->_height)));
    this->AddPage(static_cast<::ProjectZ::InGame::Interface::InterfacePage*>((::System::gc_alloc<::ProjectZ::InGame::Pages::ExitGamePage>())->__ctor(this->_width, this->_height)));
}

auto ::ProjectZ::InGame::Pages::PageManager::Reload(::Microsoft::Xna::Framework::Content::ContentManager* content) -> void {
    ::System::Collections::Generic::List<::System::Type*>* pageTypes = ::System::gc_new<::System::Collections::Generic::List<::System::Type*>>(this->PageStack->get_Count());
    for (::System::Type* t : ::System::iter(*(this->PageStack)))
    {
        pageTypes->Add(t);
    }
    this->PageStack->Clear();
    this->InsideElement->Clear();
    this->Load(content);
    {
        int32_t i = 0;
        for (; (i < pageTypes->get_Count()); (i++))
        {
            ::System::Type* pageType = pageTypes->get_Item(i);
            this->PageStack->Add(pageType);
            this->InsideElement->get_Item(pageType)->OnLoad(static_cast<::System::Collections::Generic::Dictionary<::System::String*, ::System::Object*>*>(nullptr));
        }
    }
}

auto ::ProjectZ::InGame::Pages::PageManager::OnResize(int32_t newWidth, int32_t newHeight) -> void {
    ::ProjectZ::InGame::Interface::InterfacePage* page = this->GetCurrentPage();
    if ((!((page == nullptr))))
    {
        page->OnResize_i_i(newWidth, newHeight);
    }
    if ((this->menu_scale_override > 0.0f))
    {
        (this->_menuScale = this->menu_scale_override);
    }
    else
    {
        (this->_menuScale = static_cast<float>(::ProjectZ::Game1::UiScale));
    }
    float pageWidth = (((static_cast<float>((::ProjectZ::Game1::WindowWidth / 2)) - ((static_cast<float>(this->_width) * this->_menuScale) / 2.0f)) / this->_menuScale) * this->_menuScale);
    float pageHeight = (((static_cast<float>((::ProjectZ::Game1::WindowHeight / 2)) - ((static_cast<float>(this->_height) * this->_menuScale) / 2.0f)) / this->_menuScale) * this->_menuScale);
    (this->_menuPosition = ::Microsoft::Xna::Framework::Vector2(pageWidth, pageHeight));
}

auto ::ProjectZ::InGame::Pages::PageManager::Update(::Microsoft::Xna::Framework::GameTime* gameTime) -> void {
    if (this->_isTransitioning)
    {
        (this->_transitionCount += static_cast<double>(::ProjectZ::Game1::DeltaTime));
        if ((this->_transitionCount >= static_cast<double>(this->_transitionTime)))
        {
            (this->_transitionCount = 0.0);
            (this->_isTransitioning = false);
            if ((this->_transitionDirection == 1))
            {
                if ((this->PageStack->get_Count() > 0))
                {
                    this->PageStack->RemoveAt(0);
                }
            }
            (this->_currentPage = 0);
            if ((this->PageStack->get_Count() > 0))
            {
                (this->_showTooltipButton = this->InsideElement->get_Item(this->PageStack->get_Item(0))->EnableTooltips);
            }
            else
            {
                (this->_showTooltipButton = false);
            }
        }
    }
    if (((!this->_isTransitioning) && (this->PageStack->get_Count() > this->_currentPage)))
    {
        this->InsideElement->get_Item(this->PageStack->get_Item(this->_currentPage))->Update(::ProjectZ::InGame::Controls::ControlHandler::GetPressedButtons(), gameTime);
    }
}

auto ::ProjectZ::InGame::Pages::PageManager::Draw(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch) -> void {
    (this->_transitionState = (static_cast<float>((::System::Math::Sin((((this->_transitionCount / static_cast<double>(this->_transitionTime)) * 3.141592653589793) - 1.5707963267948966)) + 1.0)) / 2.0f));
    if ((this->PageStack->get_Count() > this->_currentPage))
    {
        int32_t directionX = ((this->_transitionOutAnimation == ::ProjectZ::InGame::Pages::PageManager_TransitionAnimation::RightToLeft) ? this->_transitionDirection : ((this->_transitionOutAnimation == ::ProjectZ::InGame::Pages::PageManager_TransitionAnimation::LeftToRight) ? (-this->_transitionDirection) : 0));
        int32_t directionY = ((this->_transitionOutAnimation == ::ProjectZ::InGame::Pages::PageManager_TransitionAnimation::TopToBottom) ? (-this->_transitionDirection) : ((this->_transitionOutAnimation == ::ProjectZ::InGame::Pages::PageManager_TransitionAnimation::BottomToTop) ? this->_transitionDirection : 0));
        ::Microsoft::Xna::Framework::Vector2 transitionOffset = ::Microsoft::Xna::Framework::Vector2(((((static_cast<float>(this->_width) * 0.65f) * this->_transitionState) * static_cast<float>(directionX)) * this->_menuScale), ((((static_cast<float>(this->_height) * 0.65f) * this->_transitionState) * static_cast<float>(directionY)) * this->_menuScale));
        this->InsideElement->get_Item(this->PageStack->get_Item(this->_currentPage))->Draw(spriteBatch, (this->_menuPosition + transitionOffset), this->_menuScale, (1.0f - this->_transitionState));
    }
    if (((!this->_isTransitioning) || (this->PageStack->get_Count() <= this->_nextPage)))
    {
        return;
    }
    int32_t directionXNext = ((this->_transitionInAnimation == ::ProjectZ::InGame::Pages::PageManager_TransitionAnimation::RightToLeft) ? (-this->_transitionDirection) : ((this->_transitionInAnimation == ::ProjectZ::InGame::Pages::PageManager_TransitionAnimation::LeftToRight) ? this->_transitionDirection : 0));
    int32_t directionYNext = ((this->_transitionInAnimation == ::ProjectZ::InGame::Pages::PageManager_TransitionAnimation::TopToBottom) ? this->_transitionDirection : ((this->_transitionInAnimation == ::ProjectZ::InGame::Pages::PageManager_TransitionAnimation::BottomToTop) ? (-this->_transitionDirection) : 0));
    ::Microsoft::Xna::Framework::Vector2 transitionOffsetNext = ::Microsoft::Xna::Framework::Vector2(((((static_cast<float>(this->_width) * 0.65f) * (1.0f - this->_transitionState)) * static_cast<float>(directionXNext)) * this->_menuScale), ((((static_cast<float>(this->_height) * 0.65f) * (1.0f - this->_transitionState)) * static_cast<float>(directionYNext)) * this->_menuScale));
    this->InsideElement->get_Item(this->PageStack->get_Item(this->_nextPage))->Draw(spriteBatch, (this->_menuPosition + transitionOffsetNext), this->_menuScale, this->_transitionState);
}

auto ::ProjectZ::InGame::Pages::PageManager::AddPage(::ProjectZ::InGame::Interface::InterfacePage* element) -> void {
    this->InsideElement->Add(element->GetType(), element);
}

auto ::ProjectZ::InGame::Pages::PageManager::ChangePage_Type_Dictionaryso_TransitionAnimation_TransitionAnimation(::System::Type* nextPage, ::System::Collections::Generic::Dictionary<::System::String*, ::System::Object*>* intent, ::ProjectZ::InGame::Pages::PageManager_TransitionAnimation animationIn, ::ProjectZ::InGame::Pages::PageManager_TransitionAnimation animationOut) -> bool {
    if ((((!this->_isTransitioning) || (this->PageStack->get_Count() <= 0)) || (nextPage != this->PageStack->get_Item(0))))
    {
        this->PageStack->Insert(0, nextPage);
        (this->_transitionCount = 0.0);
        (this->_transitionState = 0.0f);
    }
    else
    {
        (this->_transitionCount = (static_cast<double>(this->_transitionTime) - this->_transitionCount));
    }
    (this->_isTransitioning = true);
    (this->_transitionDirection = -1);
    (this->_currentPage = 1);
    (this->_nextPage = 0);
    this->InsideElement->get_Item(nextPage)->OnLoad(intent);
    (this->_transitionInAnimation = animationIn);
    (this->_transitionOutAnimation = animationOut);
    (this->_transitionTime = ((this->_transitionInAnimation == ::ProjectZ::InGame::Pages::PageManager_TransitionAnimation::Fade) ? 125 : 200));
    return true;
}

auto ::ProjectZ::InGame::Pages::PageManager::GetPage(::System::Type* pageType) -> ::ProjectZ::InGame::Interface::InterfacePage* {
    return this->InsideElement->get_Item(pageType);
}

auto ::ProjectZ::InGame::Pages::PageManager::GetCurrentPage() -> ::ProjectZ::InGame::Interface::InterfacePage* {
    if ((this->PageStack->get_Count() <= 0))
    {
        return static_cast<::ProjectZ::InGame::Interface::InterfacePage*>(nullptr);
    }
    return this->InsideElement->get_Item(this->PageStack->get_Item(0));
}

auto ::ProjectZ::InGame::Pages::PageManager::ChangePage_Type(::System::Type* nextPage) -> bool {
    return this->ChangePage_Type_Dictionaryso_TransitionAnimation_TransitionAnimation(nextPage, static_cast<::System::Collections::Generic::Dictionary<::System::String*, ::System::Object*>*>(nullptr), ::ProjectZ::InGame::Pages::PageManager_TransitionAnimation::RightToLeft, ::ProjectZ::InGame::Pages::PageManager_TransitionAnimation::RightToLeft);
}

auto ::ProjectZ::InGame::Pages::PageManager::PopPage(::System::Collections::Generic::Dictionary<::System::String*, ::System::Object*>* intent, ::ProjectZ::InGame::Pages::PageManager_TransitionAnimation animationIn, ::ProjectZ::InGame::Pages::PageManager_TransitionAnimation animationOut, bool SkipSound) -> void {
    if ((this->PageStack->get_Count() <= 0))
    {
        return;
    }
    this->InsideElement->get_Item(this->PageStack->get_Item(0))->OnPop(intent);
    if ((!this->_isTransitioning))
    {
        (this->_transitionCount = 0.0);
        (this->_isTransitioning = true);
    }
    else
    {
        this->PageStack->RemoveAt(0);
        (this->_transitionCount = (static_cast<double>(this->_transitionTime) - this->_transitionCount));
    }
    (this->_transitionDirection = 1);
    (this->_currentPage = 0);
    (this->_nextPage = 1);
    if ((this->PageStack->get_Count() > 1))
    {
        this->InsideElement->get_Item(this->PageStack->get_Item(1))->OnReturn(intent);
    }
    (this->_transitionInAnimation = animationIn);
    (this->_transitionOutAnimation = animationOut);
    (this->_transitionTime = ((this->_transitionInAnimation == ::ProjectZ::InGame::Pages::PageManager_TransitionAnimation::Fade) ? 125 : 200));
    if ((!SkipSound))
    {
        ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(220), true, 1.0f, 0.0f, false, 0.0f);
    }
}

auto ::ProjectZ::InGame::Pages::PageManager::PopAllPages(::ProjectZ::InGame::Pages::PageManager_TransitionAnimation animationIn, ::ProjectZ::InGame::Pages::PageManager_TransitionAnimation animationOut) -> void {
    this->PopPage(static_cast<::System::Collections::Generic::Dictionary<::System::String*, ::System::Object*>*>(nullptr), animationIn, animationOut, true);
    if ((this->PageStack->get_Count() > 1))
    {
        {
            int32_t i = 0;
            for (; (i < this->PageStack->get_Count()); (i++))
            {
                this->InsideElement->get_Item(this->PageStack->get_Item(i))->OnPop(static_cast<::System::Collections::Generic::Dictionary<::System::String*, ::System::Object*>*>(nullptr));
            }
        }
        this->PageStack->RemoveRange(1, (this->PageStack->get_Count() - 1));
    }
}

auto ::ProjectZ::InGame::Pages::PageManager::PageHasTooltips() -> bool {
    return this->_showTooltipButton;
}

auto ::ProjectZ::InGame::Pages::PageManager::ClearStack() -> void {
    this->PageStack->Clear();
}

auto ::ProjectZ::InGame::Pages::PageManager::SaveMenuStack() -> void {
    (this->_savedMenuStack = ::System::gc_new<::System::Collections::Generic::List<::System::Type*>>(this->PageStack->get_Count()));
    for (::System::Type* t : ::System::iter(*(this->PageStack)))
    {
        if ((::System::ArrayBase::IndexOf<::System::Type*>(::ProjectZ::InGame::Pages::PageManager::_nonResumablePages, t) < 0))
        {
            this->_savedMenuStack->Add(t);
        }
    }
}

auto ::ProjectZ::InGame::Pages::PageManager::ClearSavedMenuStack() -> void {
    (this->_savedMenuStack = static_cast<::System::Collections::Generic::List<::System::Type*>*>(nullptr));
}

auto ::ProjectZ::InGame::Pages::PageManager::RestoreMenuStack(::System::Collections::Generic::Dictionary<::System::String*, ::System::Object*>* intent, ::ProjectZ::InGame::Pages::PageManager_TransitionAnimation animationIn, ::ProjectZ::InGame::Pages::PageManager_TransitionAnimation animationOut) -> bool {
    if (((static_cast<::System::Object*>(this->_savedMenuStack) == static_cast<::System::Object*>(nullptr)) || (this->_savedMenuStack->get_Count() == 0)))
    {
        return false;
    }
    this->PageStack->Clear();
    for (::System::Type* t : ::System::iter(*(this->_savedMenuStack)))
    {
        if (this->InsideElement->ContainsKey(t))
        {
            this->PageStack->Add(t);
        }
    }
    if ((this->PageStack->get_Count() == 0))
    {
        return false;
    }
    this->InsideElement->get_Item(this->PageStack->get_Item((this->PageStack->get_Count() - 1)))->OnLoad(intent);
    (this->_transitionCount = 0.0);
    (this->_transitionState = 0.0f);
    (this->_isTransitioning = true);
    (this->_transitionDirection = -1);
    (this->_currentPage = this->PageStack->get_Count());
    (this->_nextPage = 0);
    (this->_transitionInAnimation = animationIn);
    (this->_transitionOutAnimation = animationOut);
    (this->_transitionTime = ((this->_transitionInAnimation == ::ProjectZ::InGame::Pages::PageManager_TransitionAnimation::Fade) ? 125 : 200));
    return true;
}

auto ::ProjectZ::InGame::Pages::PageManager::get_MenuScale() -> float {
    return this->_menuScale;
}

// ---- AchievementManager.cs
auto ::ProjectZ::InGame::SaveLoad::AchievementManager::IsEarned(int32_t index_) -> bool {
    return (((index_ >= 0) && (index_ < ::ProjectZ::InGame::SaveLoad::AchievementManager::_earned->get_Length())) && ::ProjectZ::InGame::SaveLoad::AchievementManager::_earned->at(index_));
}

auto ::ProjectZ::InGame::SaveLoad::AchievementManager::SetEarned(int32_t index_, bool value) -> void {
    if (((index_ >= 0) && (index_ < ::ProjectZ::InGame::SaveLoad::AchievementManager::_earned->get_Length())))
    {
        (::ProjectZ::InGame::SaveLoad::AchievementManager::_earned->at(index_) = value);
    }
}

auto ::ProjectZ::InGame::SaveLoad::AchievementManager::Earn(int32_t index_, bool save) -> void {
    if ((((index_ < 0) || (index_ >= ::ProjectZ::InGame::SaveLoad::AchievementManager::_earned->get_Length())) || ::ProjectZ::InGame::SaveLoad::AchievementManager::_earned->at(index_)))
    {
        return;
    }
    (::ProjectZ::InGame::SaveLoad::AchievementManager::_earned->at(index_) = true);
    if (save)
    {
        ::ProjectZ::InGame::SaveLoad::AchievementManager::Save();
    }
    // 3DS port (hand edit) [muteach]: the HD lists "Mute Achievement Sound" but never reads it.
    if (!::ProjectZ::InGame::Things::GameSettings::MuteAchievement)
    ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(1463), true, 1.0f, 0.0f, false, 0.0f);
    if ((!::ProjectZ::InGame::Things::GameSettings::HideAchievement))
    {
        ::ProjectZ::InGame::Overlay::AchievementOverlay::Push(index_);
    }
}

auto ::ProjectZ::InGame::SaveLoad::AchievementManager::Reset() -> void {
    (::ProjectZ::InGame::SaveLoad::AchievementManager::_earned = ::System::Array<bool>::New(::ProjectZ::InGame::SaveLoad::AchievementManager::Count));
}

auto ::ProjectZ::InGame::SaveLoad::AchievementManager::GetFilePath() -> ::System::String* {
    return ::ProjectZ::Game1::get_UserDataPaths()->get_AchievementsFilePath();
}

auto ::ProjectZ::InGame::SaveLoad::AchievementManager::Save() -> void {
    {
        int32_t i = 0;
        for (; (i < ::ProjectZ::InGame::Things::Values::SaveRetries); (i++))
        {
            {
                try
                {
                    ::ProjectZ::InGame::SaveLoad::AchievementManager::SaveOnce();
                    ::ProjectZ::InGame::SaveLoad::AchievementManager::MirrorToShared();
                    return;
                }
                catch (::System::Exception* __ex)
                {
                    {
                    }
                }
            }
        }
    }
    ::System::Diagnostics::Debug::WriteLine(__S(3516));
}

auto ::ProjectZ::InGame::SaveLoad::AchievementManager::SaveOnce() -> void {
    ::System::String* filePath = ::ProjectZ::InGame::SaveLoad::AchievementManager::GetFilePath();
    ::System::String* dir = ::System::IO::Path::GetDirectoryName(filePath);
    if ((!::System::String::IsNullOrEmpty(dir)))
    {
        ::System::IO::Directory::CreateDirectory(dir);
    }
    ::System::String* tempPath = ::System::String::Concat(filePath, __S(3517));
    // [perf-update] Same lines as the original writer (StreamWriter wrote each
    // line followed by "\n"), handed to File::__replaceTextFile: skipped when the
    // file already holds them, otherwise written in the background.
    std::u16string __text;
    auto __emit = [&](::System::String* line) { if (line) __text += line->s; __text.push_back(u'\n'); };
                {
                    {
                        int32_t i = 0;
                        for (; (i < ::ProjectZ::InGame::SaveLoad::AchievementManager::_earned->get_Length()); (i++))
                        {
                            __emit(::System::String::Concat(::System::String::Concat(::System::String::Concat(__S(57), ::System::ToStr(i)), __S(363)), (::ProjectZ::InGame::SaveLoad::AchievementManager::_earned->at(i) ? __S(70) : __S(71))));
                        }
                    }
                }
    ::System::IO::File::__replaceTextFile(tempPath, filePath, __text);
}

auto ::ProjectZ::InGame::SaveLoad::AchievementManager::Load() -> bool {
    ::ProjectZ::InGame::SaveLoad::AchievementManager::Reset();
    ::System::Array<bool>* values = ::ProjectZ::InGame::SaveLoad::AchievementManager::ReadFile(::ProjectZ::InGame::SaveLoad::AchievementManager::GetFilePath(), ::ProjectZ::InGame::Things::Values::LoadRetries);
    if ((static_cast<::System::Object*>(values) == static_cast<::System::Object*>(nullptr)))
    {
        return false;
    }
    (::ProjectZ::InGame::SaveLoad::AchievementManager::_earned = values);
    return true;
}

auto ::ProjectZ::InGame::SaveLoad::AchievementManager::ReadFile(::System::String* filePath, int32_t retries) -> ::System::Array<bool>* {
    if ((::System::String::IsNullOrEmpty(filePath) || (!::System::IO::File::Exists(filePath))))
    {
        return static_cast<::System::Array<bool>*>(nullptr);
    }
    {
        int32_t attempt = 0;
        for (; (attempt < retries); (attempt++))
        {
            {
                try
                {
                    ::System::Array<bool>* result = ::System::Array<bool>::New(::ProjectZ::InGame::SaveLoad::AchievementManager::Count);
                    ::System::IO::FileStream* fs = ::System::IO::File::Open(filePath, static_cast<::System::IO::FileMode>(3), static_cast<::System::IO::FileAccess>(1), static_cast<::System::IO::FileShare>(1));
                    ::System::Finally __dispose_fs([&]{ if (fs) fs->Dispose(); });
                    ::System::IO::StreamReader* reader = ::System::gc_new<::System::IO::StreamReader>(static_cast<::System::IO::Stream*>(fs));
                    ::System::Finally __dispose_reader([&]{ if (reader) reader->Dispose(); });
                    while ((!reader->get_EndOfStream()))
                    {
                        ::System::String* line = reader->ReadLine();
                        if (::System::String::IsNullOrWhiteSpace(line))
                        {
                            continue;
                        }
                        ::System::Array<::System::String*>* parts = line->Split(::System::Array<char16_t>::Of({(char16_t)32}), 2, static_cast<::System::StringSplitOptions>(0));
                        if ((parts->get_Length() < 2))
                        {
                            continue;
                        }
                        ::System::String* key = parts->at(0);
                        if ((!key->StartsWith(__S(57), static_cast<::System::StringComparison>(4))))
                        {
                            continue;
                        }
                        int32_t index_{};
                        if ((!::System::Prim<int32_t>::TryParse(key->Substring(__S(57)->get_Length()), index_)))
                        {
                            continue;
                        }
                        bool value{};
                        if ((!::System::Prim<bool>::TryParse(parts->at(1), value)))
                        {
                            continue;
                        }
                        if (((index_ >= 0) && (index_ < result->get_Length())))
                        {
                            (result->at(index_) = value);
                        }
                    }
                    return result;
                }
                catch (...)
                {
                    {
                    }
                }
            }
        }
    }
    return static_cast<::System::Array<bool>*>(nullptr);
}

auto ::ProjectZ::InGame::SaveLoad::AchievementManager::SharedAvailable(::ProjectZ::ISharedSaveService*& sharedSaves) -> bool {
    (sharedSaves = ::ProjectZ::Game1::get_SharedSaveService());
    return (((::ProjectZ::InGame::Things::GameSettings::SharedStorage && (static_cast<::System::Object*>(sharedSaves) != static_cast<::System::Object*>(nullptr))) && sharedSaves->get_IsSupported()) && sharedSaves->get_HasAccess());
}

auto ::ProjectZ::InGame::SaveLoad::AchievementManager::GetSharedPath(::ProjectZ::ISharedSaveService* sharedSaves) -> ::System::String* {
    ::System::String* root = sharedSaves->get_SharedRootDirectory();
    return (::System::String::IsNullOrEmpty(root) ? static_cast<::System::String*>(nullptr) : ::System::IO::Path::Combine(root, __S(3518)));
}

auto ::ProjectZ::InGame::SaveLoad::AchievementManager::GetLegacySharedPath(::ProjectZ::ISharedSaveService* sharedSaves) -> ::System::String* {
    ::System::String* saveDir = sharedSaves->get_SharedSaveDirectory();
    return (::System::String::IsNullOrEmpty(saveDir) ? static_cast<::System::String*>(nullptr) : ::System::IO::Path::Combine(saveDir, __S(3518)));
}

auto ::ProjectZ::InGame::SaveLoad::AchievementManager::MirrorToShared() -> void {
    ::ProjectZ::ISharedSaveService* sharedSaves{};
    if ((!::ProjectZ::InGame::SaveLoad::AchievementManager::SharedAvailable(sharedSaves)))
    {
        return;
    }
    {
        try
        {
            ::System::String* root = sharedSaves->get_SharedRootDirectory();
            if (::System::String::IsNullOrEmpty(root))
            {
                return;
            }
            sharedSaves->EnsureDirectory(root);
            ::System::String* scoped = ::ProjectZ::InGame::SaveLoad::AchievementManager::GetFilePath();
            if ((!sharedSaves->FileExists(scoped)))
            {
                return;
            }
            sharedSaves->CopyFile(scoped, ::System::IO::Path::Combine(root, __S(3518)));
        }
        catch (...)
        {
            {
            }
        }
    }
}

auto ::ProjectZ::InGame::SaveLoad::AchievementManager::SyncWithShared() -> void {
    ::ProjectZ::ISharedSaveService* sharedSaves{};
    if ((!::ProjectZ::InGame::SaveLoad::AchievementManager::SharedAvailable(sharedSaves)))
    {
        return;
    }
    {
        try
        {
            bool changed = ::ProjectZ::InGame::SaveLoad::AchievementManager::Union(::ProjectZ::InGame::SaveLoad::AchievementManager::ReadFile(::ProjectZ::InGame::SaveLoad::AchievementManager::GetFilePath(), ::ProjectZ::InGame::Things::Values::LoadRetries));
            (changed |= ::ProjectZ::InGame::SaveLoad::AchievementManager::MergeShared(::ProjectZ::InGame::SaveLoad::AchievementManager::GetSharedPath(sharedSaves), sharedSaves));
            (changed |= ::ProjectZ::InGame::SaveLoad::AchievementManager::MergeShared(::ProjectZ::InGame::SaveLoad::AchievementManager::GetLegacySharedPath(sharedSaves), sharedSaves));
            ::ProjectZ::InGame::SaveLoad::AchievementManager::Save();
            if (changed)
            {
                ::System::Diagnostics::Debug::WriteLine(__S(3519));
            }
        }
        catch (...)
        {
            {
            }
        }
    }
}

auto ::ProjectZ::InGame::SaveLoad::AchievementManager::MergeShared(::System::String* sharedFile, ::ProjectZ::ISharedSaveService* sharedSaves) -> bool {
    if ((::System::String::IsNullOrEmpty(sharedFile) || (!sharedSaves->FileExists(sharedFile))))
    {
        return false;
    }
    ::System::String* staging = ::System::String::Concat(::ProjectZ::InGame::SaveLoad::AchievementManager::GetFilePath(), __S(3520));
    {
        ::System::Finally __finally([&] {
            {
                try
                {
                    if (::System::IO::File::Exists(staging))
                    {
                        ::System::IO::File::Delete(staging);
                    }
                }
                catch (...)
                {
                    {
                    }
                }
            }
        });
        try
        {
            ::System::String* dir = ::System::IO::Path::GetDirectoryName(staging);
            if ((!::System::String::IsNullOrEmpty(dir)))
            {
                ::System::IO::Directory::CreateDirectory(dir);
            }
            sharedSaves->CopyFile(sharedFile, staging);
            return ::ProjectZ::InGame::SaveLoad::AchievementManager::Union(::ProjectZ::InGame::SaveLoad::AchievementManager::ReadFile(staging, ::ProjectZ::InGame::Things::Values::LoadRetries));
        }
        catch (...)
        {
            {
                return false;
            }
        }
    }
}

auto ::ProjectZ::InGame::SaveLoad::AchievementManager::Union(::System::Array<bool>* other) -> bool {
    if ((static_cast<::System::Object*>(other) == static_cast<::System::Object*>(nullptr)))
    {
        return false;
    }
    bool changed = false;
    {
        int32_t i = 0;
        for (; ((i < ::ProjectZ::InGame::SaveLoad::AchievementManager::_earned->get_Length()) && (i < other->get_Length())); (i++))
        {
            if ((other->at(i) && (!::ProjectZ::InGame::SaveLoad::AchievementManager::_earned->at(i))))
            {
                (::ProjectZ::InGame::SaveLoad::AchievementManager::_earned->at(i) = true);
                (changed = true);
            }
        }
    }
    return changed;
}

auto ::ProjectZ::InGame::SaveLoad::AchievementManager::Delete() -> void {
    ::ProjectZ::InGame::SaveLoad::AchievementManager::Reset();
    {
        int32_t i = 0;
        for (; (i < ::ProjectZ::InGame::Things::Values::SaveRetries); (i++))
        {
            {
                try
                {
                    ::ProjectZ::InGame::SaveLoad::AchievementManager::DeleteOnce();
                    ::ProjectZ::InGame::SaveLoad::AchievementManager::DeleteShared();
                    return;
                }
                catch (::System::Exception* __ex)
                {
                    {
                    }
                }
            }
        }
    }
    ::System::Diagnostics::Debug::WriteLine(__S(3521));
}

auto ::ProjectZ::InGame::SaveLoad::AchievementManager::DeleteOnce() -> void {
    ::System::String* filePath = ::ProjectZ::InGame::SaveLoad::AchievementManager::GetFilePath();
    if (::System::IO::File::Exists(filePath))
    {
        ::System::IO::File::Delete(filePath);
    }
    ::System::String* tempPath = ::System::String::Concat(filePath, __S(3517));
    if (::System::IO::File::Exists(tempPath))
    {
        ::System::IO::File::Delete(tempPath);
    }
    ::System::String* stagingPath = ::System::String::Concat(filePath, __S(3520));
    if (::System::IO::File::Exists(stagingPath))
    {
        ::System::IO::File::Delete(stagingPath);
    }
}

auto ::ProjectZ::InGame::SaveLoad::AchievementManager::DeleteShared() -> void {
    ::ProjectZ::ISharedSaveService* sharedSaves{};
    if ((!::ProjectZ::InGame::SaveLoad::AchievementManager::SharedAvailable(sharedSaves)))
    {
        return;
    }
    {
        try
        {
            ::ProjectZ::InGame::SaveLoad::AchievementManager::DeleteSharedFile(::ProjectZ::InGame::SaveLoad::AchievementManager::GetSharedPath(sharedSaves), sharedSaves);
            ::ProjectZ::InGame::SaveLoad::AchievementManager::DeleteSharedFile(::ProjectZ::InGame::SaveLoad::AchievementManager::GetLegacySharedPath(sharedSaves), sharedSaves);
        }
        catch (...)
        {
            {
            }
        }
    }
}

auto ::ProjectZ::InGame::SaveLoad::AchievementManager::DeleteSharedFile(::System::String* shared, ::ProjectZ::ISharedSaveService* sharedSaves) -> void {
    if (::System::String::IsNullOrEmpty(shared))
    {
        return;
    }
    ::System::String* tmp = ::System::String::Concat(shared, __S(3517));
    if (sharedSaves->FileExists(shared))
    {
        sharedSaves->DeleteFile(shared);
    }
    if (sharedSaves->FileExists(tmp))
    {
        sharedSaves->DeleteFile(tmp);
    }
}

// ---- ItemDropTable.cs
auto ::ProjectZ::InGame::Things::ItemDropTable::GetItemDrop(int32_t index_, bool spawnPowerups) -> ::System::String* {
    ::System::String* __t1{};
    ::System::String* powerupDrop{};
    if (((spawnPowerups && (((powerupDrop = (__t1 = ::ProjectZ::InGame::Things::ItemDropTable::GetPowerupDrop())), true))) && !::System::String::op_Equality(powerupDrop, __S(0))))
    {
        return powerupDrop;
    }
    if ((index_ >= 14))
    {
        return ::ProjectZ::InGame::Things::ItemDropTable::GetRandomDrop(index_, spawnPowerups);
    }
    ::System::String* returnItem = __S(0);
    ::ProjectZ::InGame::Things::ItemDropTable_LootTable tableEntry = ::ProjectZ::InGame::Things::ItemDropTable::ItemDrops->at(index_);
    int32_t diceRoll = ::ProjectZ::Game1::RandomNumber->Next(0, 100);
    int32_t dropChance = (::ProjectZ::InGame::Map::MapManager::ObjLink->IsLowHealth ? (tableEntry).ChanceLowHealth : (tableEntry).ChanceNormal);
    if ((diceRoll < dropChance))
    {
        (returnItem = (tableEntry).ItemName);
    }
    if ((::ProjectZ::InGame::Things::GameSettings::NoHeartDrops && ::System::String::op_Equality(returnItem, __S(82))))
    {
        (returnItem = __S(0));
    }
    return returnItem;
}

auto ::ProjectZ::InGame::Things::ItemDropTable::GetRandomDrop(int32_t index_, bool spawnPowerups) -> ::System::String* {
    ::System::String* __t1{};
    ::System::String* powerupDrop{};
    if (((spawnPowerups && (((powerupDrop = (__t1 = ::ProjectZ::InGame::Things::ItemDropTable::GetPowerupDrop())), true))) && !::System::String::op_Equality(powerupDrop, __S(0))))
    {
        return powerupDrop;
    }
    ::System::String* returnItem = __S(0);
    int32_t diceRoll = ::ProjectZ::Game1::RandomNumber->Next(0, 100);
    int32_t dropChance = ((index_ == 14) ? (::ProjectZ::InGame::Map::MapManager::ObjLink->IsLowHealth ? 50 : 25) : 100);
    if ((diceRoll < dropChance))
    {
        int32_t randomItem = ((index_ == 14) ? ::ProjectZ::Game1::RandomNumber->Next(0, 8) : ::ProjectZ::Game1::RandomNumber->Next(0, 7));
        ::ProjectZ::InGame::Things::ItemDropTable_RandomTable tableEntry = ::ProjectZ::InGame::Things::ItemDropTable::RandomDrops->at(randomItem);
        (returnItem = (tableEntry).ItemName);
    }
    if ((::ProjectZ::InGame::Things::GameSettings::NoHeartDrops && ::System::String::op_Equality(returnItem, __S(82))))
    {
        (returnItem = __S(0));
    }
    return returnItem;
}

auto ::ProjectZ::InGame::Things::ItemDropTable::GetPowerupDrop() -> ::System::String* {
    int32_t acorn_killcount = ::ProjectZ::Game1::GameManager->GuardianAcornCount;
    int32_t pop_killcount = ::ProjectZ::Game1::GameManager->PieceOfPowerCount;
    bool _disableGuardianAcorn = ::ProjectZ::InGame::Map::MapManager::ObjLink->get_DisableGuardianAcorn();
    bool _disablePieceofPower = ::ProjectZ::InGame::Map::MapManager::ObjLink->get_DisablePieceOfPower();
    if (((acorn_killcount >= 12) && (!_disableGuardianAcorn)))
    {
        (::ProjectZ::Game1::GameManager->GuardianAcornCount = 0);
        if ((!::ProjectZ::InGame::Map::MapManager::ObjLink->get_HasPowerup()))
        {
            return __S(390);
        }
    }
    int32_t pop_threshold = ([&]() -> int32_t {  auto __t1 = ::ProjectZ::Game1::GameManager->MaxHearts; {  if ((__t1 <= 6)) return 30; } {  if ((__t1 <= 10)) return 35; } {  if (true) return 40; } return ::System::switch_fail<int32_t>(); }());
    if (((pop_killcount >= pop_threshold) && (!_disablePieceofPower)))
    {
        (::ProjectZ::Game1::GameManager->PieceOfPowerCount = 0);
        if ((!::ProjectZ::InGame::Map::MapManager::ObjLink->get_HasPowerup()))
        {
            return __S(391);
        }
    }
    return __S(0);
}

::ProjectZ::InGame::Things::ItemDropTable_LootTable::ItemDropTable_LootTable(::System::String* itemName, int32_t chanceA, int32_t chanceB) {
    (this->ItemName = itemName);
    (this->ChanceNormal = chanceA);
    (this->ChanceLowHealth = chanceB);
}

::ProjectZ::InGame::Things::ItemDropTable_RandomTable::ItemDropTable_RandomTable(::System::String* itemName) {
    (this->ItemName = itemName);
}

