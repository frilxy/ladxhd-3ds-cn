// Generated. Do not edit.
#include "types_impl.h"
#include <cstdio>
#include "cn_terms.h"
#include <string>
#include <string_view>
#include <unordered_map>
#include <vector>
// ---- CDynamicEffectInstance.cs
auto ::GBSPlayer::CDynamicEffectInstance::__ctor(int32_t sampleRate) -> ::GBSPlayer::CDynamicEffectInstance* {
    this->_pcmQueue = ::System::gc_new<::System::Collections::Concurrent::ConcurrentQueue<::GBSPlayer::CDynamicEffectInstance_PcmChunk>>();
    (this->_instance = ::System::gc_new<::Microsoft::Xna::Framework::Audio::DynamicSoundEffectInstance>(sampleRate, static_cast<::Microsoft::Xna::Framework::Audio::AudioChannels>(1)));
    (this->_cachedPending = 0);
    (this->_cachedState = static_cast<::Microsoft::Xna::Framework::Audio::SoundState>(2));
    return this;
}

auto ::GBSPlayer::CDynamicEffectInstance::GetPendingBufferCount() -> int32_t {
    return this->_cachedPending;
}

auto ::GBSPlayer::CDynamicEffectInstance::Play() -> void {
    ::System::Threading::Volatile::Write(this->_cmdPlay, 1);
}

auto ::GBSPlayer::CDynamicEffectInstance::Pause() -> void {
    ::System::Threading::Volatile::Write(this->_cmdPause, 1);
}

auto ::GBSPlayer::CDynamicEffectInstance::Resume() -> void {
    ::System::Threading::Volatile::Write(this->_cmdResume, 1);
}

auto ::GBSPlayer::CDynamicEffectInstance::Stop() -> void {
    ::System::Threading::Volatile::Write(this->_cmdStop, 1);
}

auto ::GBSPlayer::CDynamicEffectInstance::SetVolume(float volume) -> void {
    (this->_volume = volume);
    ::System::Threading::Volatile::Write(this->_hasVolume, 1);
}

auto ::GBSPlayer::CDynamicEffectInstance::SubmitBuffer(::System::Array<uint8_t>* buffer, int32_t offset, int32_t count) -> void {
    if ((static_cast<::System::Object*>(buffer) == static_cast<::System::Object*>(nullptr)))
    {
        throw static_cast<::System::Exception*>(::System::gc_new<::System::ArgumentNullException>(__S(3776)));
    }
    if ((count <= 0))
    {
        return;
    }
    if ((static_cast<uint32_t>(offset) > static_cast<uint32_t>(buffer->get_Length())))
    {
        throw static_cast<::System::Exception*>(::System::gc_new<::System::ArgumentOutOfRangeException>(__S(1515)));
    }
    if (((offset + count) > buffer->get_Length()))
    {
        throw static_cast<::System::Exception*>(::System::gc_new<::System::ArgumentOutOfRangeException>(__S(3777)));
    }
    if ((::System::Threading::Volatile::Read(this->_isDisposed) == 1))
    {
        return;
    }
    this->_pcmQueue->Enqueue(::GBSPlayer::CDynamicEffectInstance_PcmChunk(buffer, offset, count));
    ::System::Threading::Interlocked::Increment(this->_queuedChunkCount);
}

auto ::GBSPlayer::CDynamicEffectInstance::Dispose() -> void {
    ::System::Threading::Volatile::Write(this->_cmdDispose, 1);
}

auto ::GBSPlayer::CDynamicEffectInstance::Pump(int32_t maxBuffersPerFrame, int32_t maxPending) -> void {
    if ((::System::Threading::Volatile::Read(this->_isDisposed) == 1))
    {
        return;
    }
    if ((::System::Threading::Interlocked::Exchange(this->_cmdDispose, 0) == 1))
    {
        {
            try
            {
                this->_instance->Stop();
            }
            catch (...)
            {
                {
                }
            }
        }
        this->DrainPcmQueue();
        this->_instance->Dispose();
        ::System::Threading::Volatile::Write(this->_isDisposed, 1);
        (this->_cachedPending = 0);
        (this->_cachedState = static_cast<::Microsoft::Xna::Framework::Audio::SoundState>(2));
        return;
    }
    if ((::System::Threading::Interlocked::Exchange(this->_cmdStop, 0) == 1))
    {
        this->_instance->Stop();
        this->DrainPcmQueue();
        (this->_cachedPending = 0);
        (this->_cachedState = static_cast<::Microsoft::Xna::Framework::Audio::SoundState>(2));
    }
    if ((::System::Threading::Interlocked::Exchange(this->_cmdPause, 0) == 1))
    {
        this->_instance->Pause();
    }
    if ((::System::Threading::Interlocked::Exchange(this->_cmdResume, 0) == 1))
    {
        if ((this->_instance->get_State() == static_cast<::Microsoft::Xna::Framework::Audio::SoundState>(1)))
        {
            this->_instance->Resume();
        }
    }
    if ((::System::Threading::Interlocked::Exchange(this->_hasVolume, 0) == 1))
    {
        this->_instance->set_Volume(this->_volume);
    }
    ::System::Threading::Interlocked::Exchange(this->_cmdPlay, 0);
    int32_t submitted = 0;
    ::GBSPlayer::CDynamicEffectInstance_PcmChunk chunk{};
    while ((((submitted < maxBuffersPerFrame) && (this->_instance->get_PendingBufferCount() < maxPending)) && this->_pcmQueue->TryDequeue(chunk)))
    {
        ::System::Threading::Interlocked::Decrement(this->_queuedChunkCount);
        this->_instance->SubmitBuffer((chunk).Buffer, (chunk).Offset, (chunk).Count);
        (submitted++);
    }
    if (((this->_instance->get_State() != static_cast<::Microsoft::Xna::Framework::Audio::SoundState>(0)) && (this->_instance->get_PendingBufferCount() > 0)))
    {
        this->_instance->Play();
    }
    (this->_cachedPending = this->_instance->get_PendingBufferCount());
    (this->_cachedState = this->_instance->get_State());
}

auto ::GBSPlayer::CDynamicEffectInstance::DrainPcmQueue() -> void {
    ::GBSPlayer::CDynamicEffectInstance_PcmChunk __t1{};
    while (this->_pcmQueue->TryDequeue(__t1))
    {
        if ((::System::Threading::Interlocked::Decrement(this->_queuedChunkCount) < 0))
        {
            ::System::Threading::Volatile::Write(this->_queuedChunkCount, 0);
        }
    }
    ::System::Threading::Volatile::Write(this->_queuedChunkCount, 0);
}

auto ::GBSPlayer::CDynamicEffectInstance::GetBufferedChunkCount() -> int32_t {
    return (::System::Threading::Volatile::Read(this->_queuedChunkCount) + this->_cachedPending);
}

auto ::GBSPlayer::CDynamicEffectInstance::ClearQueuedPcm() -> void {
    this->DrainPcmQueue();
}

auto ::GBSPlayer::CDynamicEffectInstance::get_State() -> ::Microsoft::Xna::Framework::Audio::SoundState {
    return this->_cachedState;
}

::GBSPlayer::CDynamicEffectInstance_PcmChunk::CDynamicEffectInstance_PcmChunk(::System::Array<uint8_t>* buffer, int32_t offset, int32_t count) {
    (this->Buffer = buffer);
    (this->Offset = offset);
    (this->Count = count);
}

// ---- AiFallState.cs
auto ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiFallState::__ctor(::ProjectZ::InGame::GameObjects::Base::Components::AiComponent* aiComponent, ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent* body, ::System::Delegate<void()>* onAbsorb, ::System::Delegate<void()>* onDeath, int32_t fallTime) -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiFallState* {
    (this->_aiComponent = aiComponent);
    (this->_body = body);
    (this->_body->HoleAbsorb = ([&]() { auto __t1 = this; return ::System::Delegate<void()>::Method((intptr_t)20, __t1, [__t1]() -> void { __t1->OnHoleAbsorb(); }); }()));
    (this->_onAbsorb = onAbsorb);
    (this->_onDeath = onDeath);
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* fallingState = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0();
    fallingState->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown>())->__ctor(fallTime, static_cast<::System::Delegate<void(double)>*>(nullptr), ([&]() { auto __t2 = this; return ::System::Delegate<void()>::Method((intptr_t)21, __t2, [__t2]() -> void { __t2->FallDeath(); }); }()), true)));
    this->_aiComponent->States->Add(__S(694), fallingState);
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiFallState::OnHoleAbsorb() -> void {
    if (::System::String::op_Equality(this->_aiComponent->CurrentStateId, __S(694)))
    {
        return;
    }
    this->_aiComponent->ChangeState(__S(694), false);
    (this->_body->VelocityTarget = ::Microsoft::Xna::Framework::Vector2::get_Zero());
    { auto __t1 = this->_onAbsorb; if (__t1 != nullptr) { __t1->Invoke(); } };
}

auto ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiFallState::FallDeath() -> void {
    this->_aiComponent->Owner->Map->Objects->DeleteObjects->Add(this->_aiComponent->Owner);
    ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(695), true, 1.0f, 0.0f, false, 0.0f);
    ::ProjectZ::InGame::GameObjects::Effects::ObjAnimator* fallAnimation = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Effects::ObjAnimator>())->__ctor_Map_i_i_i_s_s_b(this->_aiComponent->Owner->Map, 0, 0, ::ProjectZ::InGame::Things::Values::LayerBottom, __S(696), __S(96), true);
    fallAnimation->EntityPosition->Set_Vector2(::Microsoft::Xna::Framework::Vector2((((this->_body->Position->get_X() + this->_body->get_OffsetX()) + (this->_body->get_Width() / 2.0f)) - 5.0f), (((this->_body->Position->get_Y() + this->_body->get_OffsetY()) + (this->_body->get_Height() / 2.0f)) - 5.0f)));
    this->_aiComponent->Owner->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(fallAnimation));
    { auto __t1 = this->_onDeath; if (__t1 != nullptr) { __t1->Invoke(); } };
}

// ---- BodyDrawComponent.cs
auto ::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawComponent::__ctor_BodyComponent_DrawFunc_i(::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent* body, ::System::Delegate<void(::Microsoft::Xna::Framework::Graphics::SpriteBatch*)>* draw, int32_t layer) -> ::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawComponent* {
    this->WaterOutline = true;
    this->DeepWaterOutline = false;
    this->Grass = true;
    this->::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::__ctor_i_CPosition(layer, body->Position);
    (this->_body = body);
    (this->_draw = draw);
    (this->Draw = ([&]() { auto __t1 = this; return ::System::Delegate<void(::Microsoft::Xna::Framework::Graphics::SpriteBatch*)>::Method((intptr_t)26, __t1, [__t1](::Microsoft::Xna::Framework::Graphics::SpriteBatch* __a0) -> void { __t1->DrawFunction(__a0); }); }()));
    if ((::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawComponent::_sourceGrass == ::Microsoft::Xna::Framework::Rectangle::get_Empty()))
    {
        (::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawComponent::_sourceGrass = ::ProjectZ::InGame::Graphics::Resources::SourceRectangle(__S(699)));
    }
    if ((::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawComponent::_sourceWater == ::Microsoft::Xna::Framework::Rectangle::get_Empty()))
    {
        (::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawComponent::_sourceWater = ::ProjectZ::InGame::Graphics::Resources::SourceRectangle(__S(700)));
    }
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawComponent::__ctor_BodyComponent_CSprite_i(::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent* body, ::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite* sprite, int32_t layer) -> ::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawComponent* {
    this->::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawComponent::__ctor_BodyComponent_DrawFunc_i(body, ([&]() { auto __t1 = sprite; return ::System::Delegate<void(::Microsoft::Xna::Framework::Graphics::SpriteBatch*)>::Method((intptr_t)27, __t1, [__t1](::Microsoft::Xna::Framework::Graphics::SpriteBatch* __a0) -> void { __t1->Draw(__a0); }); }()), layer);
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawComponent::DrawFunction(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch) -> void {
    if ((!this->IsActive))
    {
        return;
    }
    bool isOnWater = ((::System::Obj_HasFlag(this->_body->CurrentFieldState, ::ProjectZ::InGame::Map::MapStates_FieldStates::Water) && this->WaterOutline) || (::System::Obj_HasFlag(this->_body->CurrentFieldState, ::ProjectZ::InGame::Map::MapStates_FieldStates::DeepWater) && this->DeepWaterOutline));
    if ((((this->_body->IsActive && isOnWater) && this->_body->IsGrounded) && (this->_body->Position->Z <= 0.0f)))
    {
        float rawWaterX = (((this->_body->Position->get_X() + this->_body->get_OffsetX()) + (this->_body->get_Width() / 2.0f)) - 6.0f);
        float rawWaterY = ((((this->_body->Position->get_Y() - this->_body->Position->Z) + this->_body->get_OffsetY()) + this->_body->get_Height()) + static_cast<float>(this->WaterOutlineOffsetY));
        float waterX = (::ProjectZ::InGame::Things::GameSettings::PixelSnapping ? ::System::MathF::Round(rawWaterX) : rawWaterX);
        float waterY = (::ProjectZ::InGame::Things::GameSettings::PixelSnapping ? ::System::MathF::Round(rawWaterY) : rawWaterY);
        spriteBatch->Draw(::ProjectZ::InGame::Graphics::Resources::get_SprObjects(), ::Microsoft::Xna::Framework::Vector2(waterX, (waterY - 6.0f)), ::System::Nullable<::Microsoft::Xna::Framework::Rectangle>((::Microsoft::Xna::Framework::Rectangle)(::Microsoft::Xna::Framework::Rectangle((::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawComponent::_sourceWater).X, ((::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawComponent::_sourceWater).Y + ((::System::fmod_(::ProjectZ::Game1::TotalGameTime, 133.0) > 66.0) ? 9 : 0)), (::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawComponent::_sourceWater).Width, ((::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawComponent::_sourceWater).Height / 2)))), ::Microsoft::Xna::Framework::Color::get_White());
        this->_draw->Invoke(spriteBatch);
        spriteBatch->Draw(::ProjectZ::InGame::Graphics::Resources::get_SprObjects(), ::Microsoft::Xna::Framework::Vector2(waterX, (waterY - 2.0f)), ::System::Nullable<::Microsoft::Xna::Framework::Rectangle>((::Microsoft::Xna::Framework::Rectangle)(::Microsoft::Xna::Framework::Rectangle((::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawComponent::_sourceWater).X, (((::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawComponent::_sourceWater).Y + ((::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawComponent::_sourceWater).Height / 2)) + ((::System::fmod_(::ProjectZ::Game1::TotalGameTime, 133.0) > 66.0) ? 9 : 0)), (::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawComponent::_sourceWater).Width, ((::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawComponent::_sourceWater).Height / 2)))), ::Microsoft::Xna::Framework::Color::get_White());
    }
    else
    {
        this->_draw->Invoke(spriteBatch);
    }
    if ((((this->_body->IsActive && this->Grass) && ::System::Obj_HasFlag(this->_body->CurrentFieldState, ::ProjectZ::InGame::Map::MapStates_FieldStates::Grass)) && (this->_body->Position->Z < 4.0f)))
    {
        bool flip = (::System::fmod_((this->_body->Position->get_X() + this->_body->Position->get_Y()), 8.0f) > 4.0f);
        float rawGrassX = ((this->_body->Position->get_X() + this->_body->get_OffsetX()) + (this->_body->get_Width() / 2.0f));
        float rawGrassY = (((this->_body->Position->get_Y() + this->_body->get_OffsetY()) + this->_body->get_Height()) - 8.0f);
        float grassX = (::ProjectZ::InGame::Things::GameSettings::PixelSnapping ? ::System::MathF::Round(rawGrassX) : rawGrassX);
        float grassY = (::ProjectZ::InGame::Things::GameSettings::PixelSnapping ? ::System::MathF::Round(rawGrassY) : rawGrassY);
        spriteBatch->Draw(::ProjectZ::InGame::Graphics::Resources::get_SprObjects(), ::Microsoft::Xna::Framework::Vector2((grassX - 8.0f), grassY), ::System::Nullable<::Microsoft::Xna::Framework::Rectangle>((::Microsoft::Xna::Framework::Rectangle)(::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawComponent::_sourceGrass)), ::Microsoft::Xna::Framework::Color::get_White(), 0.0f, ::Microsoft::Xna::Framework::Vector2::get_Zero(), ::Microsoft::Xna::Framework::Vector2::get_One(), ((!flip) ? static_cast<::Microsoft::Xna::Framework::Graphics::SpriteEffects>(1) : static_cast<::Microsoft::Xna::Framework::Graphics::SpriteEffects>(0)), 0.0f);
        spriteBatch->Draw(::ProjectZ::InGame::Graphics::Resources::get_SprObjects(), ::Microsoft::Xna::Framework::Vector2(grassX, grassY), ::System::Nullable<::Microsoft::Xna::Framework::Rectangle>((::Microsoft::Xna::Framework::Rectangle)(::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawComponent::_sourceGrass)), ::Microsoft::Xna::Framework::Color::get_White(), 0.0f, ::Microsoft::Xna::Framework::Vector2::get_Zero(), ::Microsoft::Xna::Framework::Vector2::get_One(), (flip ? static_cast<::Microsoft::Xna::Framework::Graphics::SpriteEffects>(1) : static_cast<::Microsoft::Xna::Framework::Graphics::SpriteEffects>(0)), 0.0f);
    }
}

// ---- BossEvilEagle.cs
auto ::ProjectZ::InGame::GameObjects::Bosses::BossEvilEagle::__ctor_0() -> ::ProjectZ::InGame::GameObjects::Bosses::BossEvilEagle* {
    this->_transparency = 0.0f;
    this->_lives = ::ProjectZ::InGame::GameObjects::EnemyLives::EvilEagle;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_s(__S(720));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossEvilEagle::__ctor_Map_i_i_s(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY, ::System::String* saveKey) -> ::ProjectZ::InGame::GameObjects::Bosses::BossEvilEagle* {
    this->_transparency = 0.0f;
    this->_lives = ::ProjectZ::InGame::GameObjects::EnemyLives::EvilEagle;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->Tags = ::ProjectZ::InGame::Things::Values_GameObjectTag::Enemy);
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>(posX), static_cast<float>(posY), 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(-32, -32, 64, 64));
    (this->_startPosition = this->EntityPosition->get_Position());
    (this->_saveKey = saveKey);
    if (((!::System::String::IsNullOrWhiteSpace(this->_saveKey)) && ::System::String::op_Equality(::ProjectZ::Game1::GameManager->SaveManager->GetString_s(this->_saveKey), __S(73))))
    {
        this->SpawnHeart();
        (this->IsDead = true);
        return this;
    }
    (this->_animator = ::ProjectZ::InGame::SaveLoad::AnimatorSaveLoad::LoadAnimator(__S(721), false));
    this->_animator->Play_s(__S(722));
    (this->_sprite = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite* { auto __t1 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_CPosition(this->EntityPosition); (__t1->Color = ::Microsoft::Xna::Framework::Color::get_Transparent()); return __t1; }()));
    ::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent* animationComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent>())->__ctor(this->_animator, this->_sprite, ::Microsoft::Xna::Framework::Vector2::get_Zero());
    (this->_body = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent* { auto __t2 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent>())->__ctor(this->EntityPosition, -8, -16, 16, 16, 8); (__t2->CollisionTypes = ::ProjectZ::InGame::Things::Values_CollisionTypes::None); (__t2->Bounciness = 0.25f); (__t2->FieldRectangle = ::ProjectZ::Base::RectangleF::op_Implicit(map->GetField_i_i(posX, posY))); (__t2->FieldLocked = false); (__t2->Drag = 1.0f); (__t2->DragAir = 1.0f); (__t2->IgnoresZ = true); (__t2->IsGrounded = false); return __t2; }()));
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* hittableRectangle = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f(this->EntityPosition, -8.0f, -16.0f, 16.0f, 16.0f, 8.0f);
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* damageCollider = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f(this->EntityPosition, -8.0f, -16.0f, 16.0f, 16.0f, 8.0f);
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateIdle = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t4 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t3 = this; return ::System::Delegate<void()>::Method((intptr_t)59, __t3, [__t3]() -> void { __t3->UpdateIdle(); }); }())); (__t4->Init = ([&]() { auto __t5 = this; return ::System::Delegate<void()>::Method((intptr_t)60, __t5, [__t5]() -> void { __t5->InitIdle(); }); }())); return __t4; }());
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateSpawnDelay = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0();
    stateSpawnDelay->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown>())->__ctor(750, static_cast<::System::Delegate<void(double)>*>(nullptr), ::System::Delegate<void()>::New({static_cast<::System::Object*>(this)}, [=, this]() -> void
        {
            this->_aiComponent->ChangeState(__S(723), false);
            return;
        }), true)));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateSpawning = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t7 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t6 = this; return ::System::Delegate<void()>::Method((intptr_t)61, __t6, [__t6]() -> void { __t6->UpdateSpawning(); }); }())); (__t7->Init = ([&]() { auto __t8 = this; return ::System::Delegate<void()>::Method((intptr_t)62, __t8, [__t8]() -> void { __t8->InitSpawning(); }); }())); return __t7; }());
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* statePreJump = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0();
    statePreJump->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown>())->__ctor(1000, static_cast<::System::Delegate<void(double)>*>(nullptr), ::System::Delegate<void()>::New({static_cast<::System::Object*>(this)}, [=, this]() -> void
        {
            this->_aiComponent->ChangeState(__S(724), false);
            return;
        }), true)));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateGrimSaddle = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t10 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t9 = this; return ::System::Delegate<void()>::Method((intptr_t)63, __t9, [__t9]() -> void { __t9->UpdateGrimSaddle(); }); }())); (__t10->Init = ([&]() { auto __t11 = this; return ::System::Delegate<void()>::Method((intptr_t)64, __t11, [__t11]() -> void { __t11->InitGrimSaddle(); }); }())); return __t10; }());
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateSaddled = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t12 = this; return ::System::Delegate<void()>::Method((intptr_t)65, __t12, [__t12]() -> void { __t12->UpdateSaddled(); }); }()));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateAttack = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t14 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t13 = this; return ::System::Delegate<void()>::Method((intptr_t)66, __t13, [__t13]() -> void { __t13->UpdateAttack(); }); }())); (__t14->Init = ([&]() { auto __t15 = this; return ::System::Delegate<void()>::Method((intptr_t)67, __t15, [__t15]() -> void { __t15->InitAttack(); }); }())); return __t14; }());
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateDamaged = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t16 = this; return ::System::Delegate<void()>::Method((intptr_t)68, __t16, [__t16]() -> void { __t16->UpdateDamaged(); }); }()));
    stateDamaged->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown>())->__ctor(350, static_cast<::System::Delegate<void(double)>*>(nullptr), ([&]() { auto __t17 = this; return ::System::Delegate<void()>::Method((intptr_t)69, __t17, [__t17]() -> void { __t17->FlyUp(); }); }()), true)));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateFlyUp = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t19 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t18 = this; return ::System::Delegate<void()>::Method((intptr_t)70, __t18, [__t18]() -> void { __t18->UpdateFlyUp(); }); }())); (__t19->Init = ([&]() { auto __t20 = this; return ::System::Delegate<void()>::Method((intptr_t)71, __t20, [__t20]() -> void { __t20->InitFlyUp(); }); }())); return __t19; }());
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateAttackEnter = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t22 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t21 = this; return ::System::Delegate<void()>::Method((intptr_t)72, __t21, [__t21]() -> void { __t21->UpdateWingAttackEnter(); }); }())); (__t22->Init = ([&]() { auto __t23 = this; return ::System::Delegate<void()>::Method((intptr_t)73, __t23, [__t23]() -> void { __t23->InitWingAttackEnter(); }); }())); return __t22; }());
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateFeatherAttack = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t25 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t24 = this; return ::System::Delegate<void()>::Method((intptr_t)74, __t24, [__t24]() -> void { __t24->UpdateWingAttack(); }); }())); (__t25->Init = ([&]() { auto __t26 = this; return ::System::Delegate<void()>::Method((intptr_t)75, __t26, [__t26]() -> void { __t26->InitWingAttack(); }); }())); return __t25; }());
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* statePreAttack = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t27 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0(); (__t27->Init = ([&]() { auto __t28 = this; return ::System::Delegate<void()>::Method((intptr_t)76, __t28, [__t28]() -> void { __t28->InitPreAttack(); }); }())); return __t27; }());
    statePreAttack->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown>())->__ctor(800, static_cast<::System::Delegate<void(double)>*>(nullptr), ::System::Delegate<void()>::New({static_cast<::System::Object*>(this)}, [=, this]() -> void
        {
            this->_aiComponent->ChangeState(__S(725), false);
            return;
        }), true)));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateGrab = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t30 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t29 = this; return ::System::Delegate<void()>::Method((intptr_t)77, __t29, [__t29]() -> void { __t29->UpdateAttackGrab(); }); }())); (__t30->Init = ([&]() { auto __t31 = this; return ::System::Delegate<void()>::Method((intptr_t)78, __t31, [__t31]() -> void { __t31->InitGrab(); }); }())); return __t30; }());
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateLeave = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t33 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t32 = this; return ::System::Delegate<void()>::Method((intptr_t)79, __t32, [__t32]() -> void { __t32->UpdateLeave(); }); }())); (__t33->Init = ([&]() { auto __t34 = this; return ::System::Delegate<void()>::Method((intptr_t)80, __t34, [__t34]() -> void { __t34->InitLeave(); }); }())); return __t33; }());
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateGone = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0();
    stateGone->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown>())->__ctor(100, static_cast<::System::Delegate<void(double)>*>(nullptr), ([&]() { auto __t35 = this; return ::System::Delegate<void()>::Method((intptr_t)81, __t35, [__t35]() -> void { __t35->ToAttack(); }); }()), true)));
    (this->_aiComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AiComponent>())->__ctor());
    this->_aiComponent->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerUpdate>())->__ctor(([&]() { auto __t36 = this; return ::System::Delegate<void()>::Method((intptr_t)82, __t36, [__t36]() -> void { __t36->UpdateVisibility(); }); }()))));
    this->_aiComponent->States->Add(__S(96), stateIdle);
    this->_aiComponent->States->Add(__S(726), stateSpawnDelay);
    this->_aiComponent->States->Add(__S(723), stateSpawning);
    this->_aiComponent->States->Add(__S(727), statePreJump);
    this->_aiComponent->States->Add(__S(724), stateGrimSaddle);
    this->_aiComponent->States->Add(__S(728), stateSaddled);
    this->_aiComponent->States->Add(__S(236), stateAttack);
    this->_aiComponent->States->Add(__S(729), stateDamaged);
    this->_aiComponent->States->Add(__S(730), stateFlyUp);
    this->_aiComponent->States->Add(__S(731), stateAttackEnter);
    this->_aiComponent->States->Add(__S(732), stateFeatherAttack);
    this->_aiComponent->States->Add(__S(710), statePreAttack);
    this->_aiComponent->States->Add(__S(725), stateGrab);
    this->_aiComponent->States->Add(__S(733), stateLeave);
    this->_aiComponent->States->Add(__S(734), stateGone);
    (this->_damageState = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiDamageState* { auto __t37 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiDamageState>())->__ctor(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this), this->_body, this->_aiComponent, this->_sprite, this->_lives, 0, false, false, 1320); (__t37->ExplosionOffsetY = 8); (__t37->PlayDeathSound = true); return __t37; }()));
    this->_damageState->AddBossDamageState(([&]() { auto __t38 = this; return ::System::Delegate<void()>::Method((intptr_t)83, __t38, [__t38]() -> void { __t38->OnDeath(); }); }()));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::AiComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_aiComponent));
    ([&]() { auto __t39 = ::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent::Index; auto __t40 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_damageField = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent* { auto __t41 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent>())->__ctor(damageCollider, ::ProjectZ::InGame::Things::HitType::Enemy, 8); (__t41->OnDamagedPlayer = ([&]() { auto __t42 = this; return ::System::Delegate<void()>::Method((intptr_t)84, __t42, [__t42]() -> void { __t42->OnDamagedPlayer(); }); }())); return __t41; }()))); this->AddComponent(__t39, __t40); }());
    ([&]() { auto __t43 = ::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent::Index; auto __t44 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_hittableComponent = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent* { auto __t46 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent>())->__ctor(hittableRectangle, ([&]() { auto __t45 = this; return ::System::Delegate<::ProjectZ::InGame::Things::Values_HitCollision(::ProjectZ::InGame::GameObjects::Base::GameObject*, ::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::Things::HitType, int32_t, bool)>::Method((intptr_t)85, __t45, [__t45](::ProjectZ::InGame::GameObjects::Base::GameObject* __a0, ::Microsoft::Xna::Framework::Vector2 __a1, ::ProjectZ::InGame::Things::HitType __a2, int32_t __a3, bool __a4) -> ::ProjectZ::InGame::Things::Values_HitCollision { return __t45->OnHit(__a0, __a1, __a2, __a3, __a4); }); }())); (__t46->BombMultiplier = true); (__t46->MagicRodMultiplier = true); return __t46; }()))); this->AddComponent(__t43, __t44); }());
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BaseAnimationComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(animationComponent));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_body));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DrawCSpriteComponent>())->__ctor(this->_sprite, ::ProjectZ::InGame::Things::Values::LayerPlayer)));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent>())->__ctor_UpdateTemplate(([&]() { auto __t47 = this; return ::System::Delegate<void()>::Method((intptr_t)86, __t47, [__t47]() -> void { __t47->GenericUpdate(); }); }()))));
    this->InitStartSequence();
    this->_aiComponent->ChangeState(__S(96), false);
    this->EntityPosition->Set_Vector2(::Microsoft::Xna::Framework::Vector2((this->EntityPosition->get_X() + 180.0f), 24.0f));
    this->Map->Objects->RegisterAlwaysAnimateObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossEvilEagle::OnDamagedPlayer() -> void {
    (this->DealtPlayerDamage = true);
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossEvilEagle::GenericUpdate() -> void {
    if (this->_disablePlayer)
    {
        ::ProjectZ::InGame::Map::MapManager::ObjLink->FreezePlayer();
        (::ProjectZ::InGame::Map::MapManager::ObjLink->get_Body()->Velocity = ::Microsoft::Xna::Framework::Vector3::get_Zero());
    }
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossEvilEagle::InitStartSequence() -> void {
    (this->_grimCreeper = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::MidBoss::MBossGrimCreeper>())->__ctor_Map_i_i_s(this->Map, (static_cast<int32_t>(this->EntityPosition->get_X()) - 32), (static_cast<int32_t>(this->EntityPosition->get_Y()) + 32), static_cast<::System::String*>(nullptr)));
    this->_grimCreeper->StartNightmareSequnece();
    this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this->_grimCreeper));
    (this->_creeperFly0 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::MidBoss::MBossGrimCreeperFly>())->__ctor(this->Map, this->_grimCreeper, ::Microsoft::Xna::Framework::Vector2((this->EntityPosition->get_X() - 41.0f), (this->EntityPosition->get_Y() + 32.0f)), ::Microsoft::Xna::Framework::Vector2(-24.0f, 12.0f)));
    this->_creeperFly0->StartSequenceMode();
    this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this->_creeperFly0));
    (this->_creeperFly1 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::MidBoss::MBossGrimCreeperFly>())->__ctor(this->Map, this->_grimCreeper, ::Microsoft::Xna::Framework::Vector2((this->EntityPosition->get_X() - 7.0f), (this->EntityPosition->get_Y() + 32.0f)), ::Microsoft::Xna::Framework::Vector2(-16.0f, -8.0f)));
    this->_creeperFly1->StartSequenceMode();
    this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this->_creeperFly1));
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossEvilEagle::UpdateVisibility() -> void {
    int32_t target = (((((((this->_startPosition).X - 144.0f) < this->EntityPosition->get_X()) && (this->EntityPosition->get_X() < ((this->_startPosition).X + 144.0f))) && (this->EntityPosition->get_Y() > -16.0f)) && (this->EntityPosition->get_Y() < 160.0f)) ? 1 : 0);
    (this->_transparency = ::ProjectZ::InGame::GameObjects::Base::AnimationHelper::MoveToTarget_f_f_f(this->_transparency, static_cast<float>(target), (0.175f * ::ProjectZ::Game1::TimeMultiplier)));
    (this->_sprite->Color = (::Microsoft::Xna::Framework::Color::get_White() * this->_transparency));
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossEvilEagle::InitIdle() -> void {
    (this->_body->Velocity = ::Microsoft::Xna::Framework::Vector3::get_Zero());
    (this->_body->VelocityTarget = ::Microsoft::Xna::Framework::Vector2::get_Zero());
    (this->_damageState->CurrentLives = this->_lives);
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossEvilEagle::UpdateIdle() -> void {
    if ((((!::ProjectZ::InGame::Map::MapManager::ObjLink->IsClimbing()) || (::ProjectZ::InGame::Map::MapManager::ObjLink->EntityPosition->get_Y() > 126.0f)) || ::ProjectZ::InGame::Map::MapManager::ObjLink->IsJumpingState()))
    {
        return;
    }
    if ((!this->_playedIntro))
    {
        (this->_disablePlayer = true);
        (::ProjectZ::InGame::Map::MapManager::ObjLink->DisableDirHack2D = true);
        ::ProjectZ::InGame::Map::MapManager::ObjLink->DisableInventory(true);
        ::ProjectZ::Game1::GameManager->StartDialogPath(__S(735));
        this->_aiComponent->ChangeState(__S(726), false);
    }
    else
    {
        this->ToAttack();
    }
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossEvilEagle::UpdateSaddled() -> void {
    if (((this->_body->Velocity).X > -3.0f))
    {
        ((this->_body->Velocity).X -= (0.15f * ::ProjectZ::Game1::TimeMultiplier));
    }
    if (((this->_body->Velocity).Y > -2.0f))
    {
        ((this->_body->Velocity).Y -= (0.01f * ::ProjectZ::Game1::TimeMultiplier));
    }
    if ((this->EntityPosition->get_X() < ((this->_startPosition).X - 23.0f)))
    {
        this->_animator->Play_s(__S(736));
    }
    if ((this->EntityPosition->get_X() < ((this->_startPosition).X - 180.0f)))
    {
        (this->_disablePlayer = false);
        (::ProjectZ::InGame::Map::MapManager::ObjLink->DisableDirHack2D = false);
        ::ProjectZ::InGame::Map::MapManager::ObjLink->DisableInventory(false);
        this->ToAttack();
    }
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossEvilEagle::SpawnHeart() -> void {
    this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Things::ObjItem>())->__ctor_Map_i_i_s_s_s_s_b(this->Map, (static_cast<int32_t>((this->_startPosition).X) - 8), static_cast<int32_t>((this->_startPosition).Y), static_cast<::System::String*>(nullptr), __S(737), __S(438), static_cast<::System::String*>(nullptr), false)));
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossEvilEagle::InitPreAttack() -> void {
    (this->_animator->SpeedMultiplier = 1.5f);
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossEvilEagle::InitGrab() -> void {
    this->_animator->Stop();
    this->_animator->Play_s(::System::String::Concat(__S(738), ::System::ToStr(this->_direction)));
    this->_animator->Stop();
    float distance = ::System::MathF::Abs((::ProjectZ::InGame::Map::MapManager::ObjLink->EntityPosition->get_X() - this->EntityPosition->get_X()));
    float mult = ::System::Math::Clamp(((distance / 40.0f) * 1.45f), 0.35f, 1.5f);
    ::Microsoft::Xna::Framework::Vector2 direction = ::Microsoft::Xna::Framework::Vector2((static_cast<float>(this->_direction) * mult), 1.45f);
    (direction).Normalize();
    (this->_body->VelocityTarget = (direction * 4.0f));
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossEvilEagle::UpdateAttackGrab() -> void {
    if ((this->EntityPosition->get_Y() > ((this->_startPosition).Y + 180.0f)))
    {
        this->ToAttack();
    }
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossEvilEagle::InitLeave() -> void {
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossEvilEagle::UpdateLeave() -> void {
    if (((this->_direction < 0) && ((this->_body->Velocity).X > -3.0f)))
    {
        ((this->_body->Velocity).X -= (0.15f * ::ProjectZ::Game1::TimeMultiplier));
    }
    if (((this->_direction > 0) && ((this->_body->Velocity).X < 3.0f)))
    {
        ((this->_body->Velocity).X += (0.15f * ::ProjectZ::Game1::TimeMultiplier));
    }
    if (((this->_body->Velocity).Y > -2.0f))
    {
        ((this->_body->Velocity).Y -= (0.015f * ::ProjectZ::Game1::TimeMultiplier));
    }
    if ((((this->_direction == -1) && (this->EntityPosition->get_X() < (this->_startPosition).X)) || ((this->_direction == 1) && (this->EntityPosition->get_X() > (this->_startPosition).X))))
    {
        this->_animator->Play_s(::System::String::Concat(__S(739), ::System::ToStr(this->_direction)));
    }
    if ((((this->_direction == -1) && (this->EntityPosition->get_X() < ((this->_startPosition).X - 160.0f))) || ((this->_direction == 1) && (this->EntityPosition->get_X() > ((this->_startPosition).X + 160.0f)))))
    {
        this->ToAttack();
    }
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossEvilEagle::InitWingAttackEnter() -> void {
    (this->_direction = ((::ProjectZ::InGame::Map::MapManager::ObjLink->EntityPosition->get_X() < (this->_startPosition).X) ? -1 : 1));
    this->_animator->Play_s(::System::String::Concat(__S(738), ::System::ToStr(this->_direction)));
    this->_animator->Stop();
    (this->_body->Velocity = ::Microsoft::Xna::Framework::Vector3::get_Zero());
    (this->_body->VelocityTarget = ::Microsoft::Xna::Framework::Vector2::get_Zero());
    (this->_wingCounter = 0.0f);
    (this->_wingStartPosition = ::Microsoft::Xna::Framework::Vector2(((this->_startPosition).X - static_cast<float>((this->_direction * 100))), ((this->_startPosition).Y - 24.0f)));
    (this->_wingEndPosition = ::Microsoft::Xna::Framework::Vector2(((this->_startPosition).X - static_cast<float>((this->_direction * 28))), ((this->_startPosition).Y + 8.0f)));
    this->EntityPosition->Set_Vector2(this->_wingStartPosition);
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossEvilEagle::UpdateWingAttackEnter() -> void {
    (this->_wingCounter += ::ProjectZ::Game1::DeltaTime);
    float percentage = (this->_wingCounter / 700.0f);
    if ((static_cast<double>(percentage) > 0.8))
    {
        this->_animator->Continue();
    }
    if ((percentage >= 1.0f))
    {
        this->EntityPosition->Set_Vector2(this->_wingEndPosition);
        if (this->_featherAttack)
        {
            this->_aiComponent->ChangeState(__S(732), false);
        }
        else
        {
            this->_aiComponent->ChangeState(__S(710), false);
        }
        (this->_featherAttack = false);
        return;
    }
    float lerpState = ::System::MathF::Sin(((percentage * 3.1415927f) / 2.0f));
    ::Microsoft::Xna::Framework::Vector2 newPosition = ::Microsoft::Xna::Framework::Vector2::Lerp(this->_wingStartPosition, this->_wingEndPosition, lerpState);
    this->EntityPosition->Set_Vector2(newPosition);
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossEvilEagle::InitWingAttack() -> void {
    (this->_wingCounter = 0.0f);
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossEvilEagle::UpdateWingAttack() -> void {
    (this->_wingCounter += ::ProjectZ::Game1::DeltaTime);
    if ((this->_wingCounter > 3025.0f))
    {
        this->_aiComponent->ChangeState(__S(733), false);
    }
    float offset = ((::System::MathF::Sin(((((this->_wingCounter / 1100.0f) * 3.1415927f) * 2.0f) + 1.5707964f)) * 4.0f) - 4.0f);
    ::Microsoft::Xna::Framework::Vector2 newPosition = ::Microsoft::Xna::Framework::Vector2((this->_wingEndPosition).X, ((this->_wingEndPosition).Y + offset));
    this->EntityPosition->Set_Vector2(newPosition);
    if ((::ProjectZ::InGame::Map::MapManager::ObjLink->EntityPosition->get_Y() < ((this->_startPosition).Y + 90.0f)))
    {
        ((::ProjectZ::InGame::Map::MapManager::ObjLink->get_Body()->AdditionalMovementVT).X = (static_cast<float>(this->_direction) * 1.1f));
    }
    else
    {
        ((::ProjectZ::InGame::Map::MapManager::ObjLink->get_Body()->AdditionalMovementVT).X = 0.0f);
    }
    (this->_featherCounter += ::ProjectZ::Game1::DeltaTime);
    if ((this->_featherCounter > 275.0f))
    {
        (this->_featherCounter = 0.0f);
        ::Microsoft::Xna::Framework::Vector2 startPosition = ::Microsoft::Xna::Framework::Vector2((this->EntityPosition->get_X() - static_cast<float>((this->_direction * 4))), (this->EntityPosition->get_Y() + 10.0f));
        ::Microsoft::Xna::Framework::Vector2 direction = (::ProjectZ::InGame::Map::MapManager::ObjLink->get_Position() - startPosition);
        if ((direction != ::Microsoft::Xna::Framework::Vector2::get_Zero()))
        {
            (direction).Normalize();
        }
        float radiants = ::System::MathF::Atan2((direction).Y, (direction).X);
        (radiants += (static_cast<float>((::ProjectZ::Game1::RandomNumber->Next(0, 11) - 5)) / 25.0f));
        ::Microsoft::Xna::Framework::Vector2 aimDirection = ::Microsoft::Xna::Framework::Vector2(::System::MathF::Cos(radiants), ::System::MathF::Sin(radiants));
        ::ProjectZ::InGame::GameObjects::Enemies::BossEvilEagleFeather* eagleFeather = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Enemies::BossEvilEagleFeather>())->__ctor(this->Map, this, startPosition, (aimDirection * 4.0f));
        this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(eagleFeather));
        ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(740), true, 1.0f, 0.0f, false, 0.0f);
    }
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossEvilEagle::UpdateDamaged() -> void {
    if ((!this->_damageState->IsInDamageState()))
    {
        this->_aiComponent->ChangeState(__S(730), false);
    }
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossEvilEagle::FlyUp() -> void {
    ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(741), true, 1.0f, 0.0f, false, 0.0f);
    this->_animator->Play_s(::System::String::Concat(__S(738), ::System::ToStr(this->_direction)));
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossEvilEagle::InitFlyUp() -> void {
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossEvilEagle::UpdateFlyUp() -> void {
    if (((this->_body->Velocity).Y > -2.0f))
    {
        ((this->_body->Velocity).Y -= (0.1f * ::ProjectZ::Game1::TimeMultiplier));
    }
    if ((this->EntityPosition->get_Y() < -48.0f))
    {
        this->ToAttack();
    }
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossEvilEagle::ToAttack() -> void {
    if ((::ProjectZ::InGame::Map::MapManager::ObjLink->EntityPosition->get_Y() > ((this->_startPosition).Y + 90.0f)))
    {
        this->_aiComponent->ChangeState(__S(96), false);
        return;
    }
    (this->_body->VelocityTarget = ::Microsoft::Xna::Framework::Vector2::get_Zero());
    (this->_damageField->IsActive = true);
    if ((((this->_damageState->CurrentLives == 4) || (this->_damageState->CurrentLives == 5)) || this->_featherAttack))
    {
        this->_aiComponent->ChangeState(__S(731), false);
    }
    else
    {
        this->_aiComponent->ChangeState(__S(236), false);
    }
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossEvilEagle::InitAttack() -> void {
    (this->_direction = ((::ProjectZ::Game1::RandomNumber->Next(0, 2) * 2) - 1));
    (this->_body->Velocity = ::Microsoft::Xna::Framework::Vector3::get_Zero());
    ((this->_body->VelocityTarget).X = (static_cast<float>(this->_direction) * 2.0f));
    int32_t randomHeight = (::ProjectZ::Game1::RandomNumber->Next(0, 28) * 2);
    this->EntityPosition->Set_Vector2(::Microsoft::Xna::Framework::Vector2(((this->_startPosition).X - static_cast<float>((this->_direction * 160))), static_cast<float>((static_cast<int32_t>(::ProjectZ::InGame::Map::MapManager::ObjLink->EntityPosition->get_Y()) - randomHeight))));
    this->_animator->Play_s(::System::String::Concat(__S(739), ::System::ToStr(this->_direction)));
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossEvilEagle::UpdateAttack() -> void {
    if (((this->EntityPosition->get_X() < ((this->_startPosition).X - 180.0f)) || (((this->_startPosition).X + 180.0f) < this->EntityPosition->get_X())))
    {
        this->_aiComponent->ChangeState(__S(734), false);
    }
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossEvilEagle::InitGrimSaddle() -> void {
    this->_grimCreeper->StartSaddleJump();
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossEvilEagle::UpdateGrimSaddle() -> void {
    if ((static_cast<::System::Object*>(this->_grimCreeper->Map) == static_cast<::System::Object*>(nullptr)))
    {
        this->_aiComponent->ChangeState(__S(728), false);
        this->_animator->Play_s(__S(742));
        (this->_animator->SpeedMultiplier = 0.5f);
    }
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossEvilEagle::InitSpawning() -> void {
    (this->_playedIntro = true);
    ((this->_body->VelocityTarget).X = -2.0f);
    (this->_spawnIndex = 0);
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossEvilEagle::UpdateSpawning() -> void {
    if ((this->_spawnIndex == 0))
    {
        if ((this->EntityPosition->get_X() < ((this->_startPosition).X - 180.0f)))
        {
            this->_animator->Play_s(__S(743));
            ((this->_body->VelocityTarget).X = 2.0f);
            this->EntityPosition->set_Y(static_cast<float>(this->EntityPosition->get_Y() + 20.0f));
            (this->_spawnIndex = 1);
        }
    }
    else
    {
        if ((this->_spawnIndex == 1))
        {
            if (((!this->_introSound) && (this->EntityPosition->get_X() > ((this->_startPosition).X - 130.0f))))
            {
                (this->_introSound = true);
                ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(744), true, 1.0f, 0.0f, false, 0.0f);
            }
            if ((this->EntityPosition->get_X() > ((this->_startPosition).X + 180.0f)))
            {
                (this->_introSound = false);
                this->_animator->Play_s(__S(722));
                ((this->_body->VelocityTarget).X = -2.0f);
                (this->_spawnIndex = 2);
                this->EntityPosition->set_Y(static_cast<float>(this->EntityPosition->get_Y() + 20.0f));
            }
        }
        else
        {
            if ((this->_spawnIndex == 2))
            {
                if (((!this->_introSound) && (this->EntityPosition->get_X() < ((this->_startPosition).X + 110.0f))))
                {
                    (this->_introSound = true);
                    ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(745), true, 1.0f, 0.0f, false, 0.0f);
                }
                if ((this->EntityPosition->get_X() < ((this->_startPosition).X + 40.0f)))
                {
                    ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(746), true, 1.0f, 0.0f, false, 0.0f);
                    this->_animator->Play_s(__S(747));
                    (this->_slowStart = this->EntityPosition->get_Position());
                    ((this->_body->VelocityTarget).X = 0.0f);
                    (this->_spawnIndex = 3);
                }
            }
            else
            {
                if ((this->_spawnIndex == 3))
                {
                    (this->_slowCounter += ::ProjectZ::Game1::DeltaTime);
                    if ((this->_slowCounter > 500.0f))
                    {
                        this->_aiComponent->ChangeState(__S(724), false);
                        (this->_slowCounter = 500.0f);
                        this->_creeperFly0->ToLeave();
                        this->_creeperFly1->ToLeave();
                    }
                    float percentage = ::System::MathF::Sin((((this->_slowCounter / 500.0f) * 3.1415927f) / 2.0f));
                    float newPositionX = ::Microsoft::Xna::Framework::MathHelper::Lerp((this->_slowStart).X, ((this->_startPosition).X + 6.0f), percentage);
                    this->EntityPosition->Set_Vector2(::Microsoft::Xna::Framework::Vector2(newPositionX, this->EntityPosition->get_Y()));
                }
            }
        }
    }
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossEvilEagle::OnHit(::ProjectZ::InGame::GameObjects::Base::GameObject* originObject, ::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::Things::HitType hitType, int32_t damage, bool pieceOfPower) -> ::ProjectZ::InGame::Things::Values_HitCollision {
    if (((this->_damageState->IsInDamageState() || ::System::String::op_Equality(this->_aiComponent->CurrentStateId, __S(730))) || ::System::String::op_Equality(this->_aiComponent->CurrentStateId, __S(729))))
    {
        return ::ProjectZ::InGame::Things::Values_HitCollision::None;
    }
    if ((hitType == ::ProjectZ::InGame::Things::HitType::Boomerang))
    {
        return ::ProjectZ::InGame::Things::Values_HitCollision::Blocking;
    }
    (this->_damageField->IsActive = false);
    this->_damageState->SetDamageState(true);
    (this->_damageState->CurrentLives -= damage);
    ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(686), true, 1.0f, 0.0f, false, 0.0f);
    if ((this->_damageState->CurrentLives <= 0))
    {
        (this->_body->IsActive = false);
        (this->_hittableComponent->IsActive = false);
        ::ProjectZ::Game1::AudioManager->StopAllMusic(20);
        ::ProjectZ::Game1::GameManager->StartDialogPath(__S(748));
        this->_damageState->OnDeathBoss(pieceOfPower);
        return ::ProjectZ::InGame::Things::Values_HitCollision::Enemy;
    }
    if ((::ProjectZ::Game1::RandomNumber->Next(0, 2) == 0))
    {
        (this->_featherAttack = true);
    }
    this->_aiComponent->ChangeState(__S(729), false);
    (this->_body->VelocityTarget = ::Microsoft::Xna::Framework::Vector2::get_Zero());
    return ::ProjectZ::InGame::Things::Values_HitCollision::Enemy;
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossEvilEagle::OnDeath() -> void {
    if ((!::System::String::IsNullOrEmpty(this->_saveKey)))
    {
        ::ProjectZ::Game1::GameManager->SaveManager->SetString(this->_saveKey, __S(73));
    }
    ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(717), true, 1.0f, 0.0f, false, 0.0f);
    this->SpawnHeart();
    if ((!this->DealtPlayerDamage))
    {
        ::ProjectZ::InGame::SaveLoad::AchievementManager::Earn(90, true);
    }
    this->Map->Objects->DeleteObjects->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
}

// ---- ObjGraveTrigger.cs
auto ::ProjectZ::InGame::GameObjects::Dungeon::ObjGraveTrigger::__ctor_0() -> ::ProjectZ::InGame::GameObjects::Dungeon::ObjGraveTrigger* {
    this->_correctDirection = ::System::Array<int32_t>::Of({3, 0, 1, 2, 1});
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_s(__S(1378));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Dungeon::ObjGraveTrigger::__ctor_Map_i_i_s(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY, ::System::String* triggerKey) -> ::ProjectZ::InGame::GameObjects::Dungeon::ObjGraveTrigger* {
    this->_correctDirection = ::System::Array<int32_t>::Of({3, 0, 1, 2, 1});
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->Tags = ::ProjectZ::InGame::Things::Values_GameObjectTag::Utility);
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>(posX), static_cast<float>(posY), 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(0, 0, 16, 16));
    (this->_triggerKey = triggerKey);
    if (::System::String::IsNullOrEmpty(this->_triggerKey))
    {
        (this->IsDead = true);
        return this;
    }
    ::ProjectZ::Game1::GameManager->SaveManager->SetString(this->_triggerKey, __S(7));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::KeyChangeListenerComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::KeyChangeListenerComponent>())->__ctor_KeyChangeTemplate(([&]() { auto __t1 = this; return ::System::Delegate<void()>::Method((intptr_t)1394, __t1, [__t1]() -> void { __t1->OnKeyChange(); }); }()))));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Dungeon::ObjGraveTrigger::OnKeyChange() -> void {
    bool reset = true;
    {
        int32_t i = 0;
        for (; (i < 5); (i++))
        {
            ::System::String* strKey = ::ProjectZ::Game1::GameManager->SaveManager->GetString_s(::System::String::Concat(::System::String::Concat(__S(1379), ::System::ToStr(i)), __S(1380)));
            if (((!::System::String::IsNullOrEmpty(strKey)) && !::System::String::op_Equality(strKey, __S(468))))
            {
                ::ProjectZ::InGame::Things::GameItemCollected* theInstrument = ::ProjectZ::Game1::GameManager->GetItem(__S(489));
                bool hasInstrument = ((static_cast<::System::Object*>(theInstrument) != static_cast<::System::Object*>(nullptr)) && (theInstrument->Count > 0));
                bool hasBowWow = ::System::String::op_Equality(::ProjectZ::Game1::GameManager->SaveManager->GetString_s_s(__S(1381), __S(7)), __S(73));
                bool hasMarin = ::System::String::op_Equality(::ProjectZ::Game1::GameManager->SaveManager->GetString_s_s(__S(1382), __S(7)), __S(73));
                bool hasGhost = ::System::String::op_Equality(::ProjectZ::Game1::GameManager->SaveManager->GetString_s_s(__S(1383), __S(7)), __S(73));
                bool hasRooster = ::System::String::op_Equality(::ProjectZ::Game1::GameManager->SaveManager->GetString_s_s(__S(1384), __S(7)), __S(73));
                bool hasFollower = (((hasBowWow || hasMarin) || hasGhost) || hasRooster);
                (reset = false);
                if (::System::String::op_Equality(::System::Prim<int32_t>::ToString(this->_correctDirection->at(i)), strKey))
                {
                    if ((this->CurrentState == i))
                    {
                        (this->CurrentState++);
                        if ((((this->CurrentState == 5) && (!hasFollower)) && hasInstrument))
                        {
                            ::ProjectZ::Game1::GameManager->SaveManager->SetString(this->_triggerKey, __S(73));
                            this->Map->Objects->DeleteObjects->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
                        }
                    }
                }
                else
                {
                    (this->CurrentState = 5);
                }
            }
        }
    }
    if (reset)
    {
        (this->CurrentState = 0);
    }
}

// ---- ObjDeathExplodeEffect.cs
auto ::ProjectZ::InGame::GameObjects::Effects::ObjDeathExplodeEffect::__ctor(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY, int32_t offsetX, int32_t offsetY, bool pieceofpower) -> ::ProjectZ::InGame::GameObjects::Effects::ObjDeathExplodeEffect* {
    this->light_source = true;
    this->light_red = 255;
    this->light_grn = 240;
    this->light_blu = 235;
    this->light_bright = 0.75f;
    this->light_size = 42;
    this->light_fade = 0.33f;
    this->::ProjectZ::InGame::GameObjects::Effects::ObjAnimator::__ctor_Map_i_i_i_i_i_s_s_b(map, posX, posY, offsetX, offsetY, ::ProjectZ::InGame::Things::Values::LayerTop, (pieceofpower ? __S(195) : __S(1407)), __S(196), true);
    ::System::String* modFile = ::System::IO::Path::Combine(::ProjectZ::InGame::Things::Values::get_PathLAHDMods(), __S(1408));
    ::ProjectZ::InGame::Things::ModFile::Parse(modFile, static_cast<::System::Object*>(this));
    this->ConfigureLight(this->light_source, this->light_red, this->light_grn, this->light_blu, this->light_bright, this->light_size, this->light_fade);
    return this;
}

// ---- EnemyAntiKirby.cs
auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyAntiKirby::__ctor_0() -> ::ProjectZ::InGame::GameObjects::Enemies::EnemyAntiKirby* {
    this->_lives = ::ProjectZ::InGame::GameObjects::EnemyLives::AntiKirby;
    this->_dropIndex = 8;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_s(__S(1031));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyAntiKirby::__ctor_Map_i_i(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY) -> ::ProjectZ::InGame::GameObjects::Enemies::EnemyAntiKirby* {
    this->_lives = ::ProjectZ::InGame::GameObjects::EnemyLives::AntiKirby;
    this->_dropIndex = 8;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->Tags = ::ProjectZ::InGame::Things::Values_GameObjectTag::Enemy);
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>((posX + 8)), static_cast<float>((posY + 16)), 0.0f));
    (this->ResetPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>((posX + 8)), static_cast<float>((posY + 16)), 0.0f));
    this->EntityPosition->AddPositionListener(::System::TypeOf<::ProjectZ::InGame::GameObjects::Enemies::EnemyLikeLike>(), ([&]() { auto __t1 = this; return ::System::Delegate<void(::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition*)>::Method((intptr_t)435, __t1, [__t1](::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition* __a0) -> void { __t1->UpdatePosition(__a0); }); }()));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(-8, -16, 16, 16));
    (this->CanReset = true);
    (this->OnReset = ([&]() { auto __t2 = this; return ::System::Delegate<void()>::Method((intptr_t)436, __t2, [__t2]() -> void { __t2->Reset(); }); }()));
    (this->_animator = ::ProjectZ::InGame::SaveLoad::AnimatorSaveLoad::LoadAnimator(__S(1032), false));
    this->_animator->Play_s(__S(890));
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite* sprite = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_CPosition(this->EntityPosition);
    ::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent* animationComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent>())->__ctor(this->_animator, sprite, ::Microsoft::Xna::Framework::Vector2::get_Zero());
    (this->_body = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent* { auto __t3 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent>())->__ctor(this->EntityPosition, -7, -12, 14, 12, 8); (__t3->CollisionTypes = static_cast<::ProjectZ::InGame::Things::Values_CollisionTypes>(1048721)); (__t3->AvoidTypes = ::ProjectZ::InGame::Things::Values_CollisionTypes::NPCWall); (__t3->FieldRectangle = ::ProjectZ::Base::RectangleF::op_Implicit(map->GetField_i_i(posX, posY))); (__t3->Drag = 0.85f); (__t3->Bounciness = 0.3f); (__t3->AbsorbPercentage = 0.8f); (__t3->Gravity = -0.125f); (__t3->MaxJumpHeight = 3.0f); return __t3; }()));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateIdle = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t5 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t4 = this; return ::System::Delegate<void()>::Method((intptr_t)437, __t4, [__t4]() -> void { __t4->UpdateIdle(); }); }())); (__t5->Init = ([&]() { auto __t6 = this; return ::System::Delegate<void()>::Method((intptr_t)438, __t6, [__t6]() -> void { __t6->InitIdle(); }); }())); return __t5; }());
    stateIdle->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerRandomTime>())->__ctor(([&]() { auto __t7 = this; return ::System::Delegate<void()>::Method((intptr_t)439, __t7, [__t7]() -> void { __t7->EndIdle(); }); }()), 500, 850)));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateMove = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t9 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t8 = this; return ::System::Delegate<void()>::Method((intptr_t)440, __t8, [__t8]() -> void { __t8->UpdateMoving(); }); }())); (__t9->Init = ([&]() { auto __t10 = this; return ::System::Delegate<void()>::Method((intptr_t)441, __t10, [__t10]() -> void { __t10->InitMoving(); }); }())); return __t9; }());
    stateMove->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerRandomTime>())->__ctor(([&]() { auto __t11 = this; return ::System::Delegate<void()>::Method((intptr_t)442, __t11, [__t11]() -> void { __t11->EndMove(); }); }()), 500, 850)));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateSuck = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t13 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t12 = this; return ::System::Delegate<void()>::Method((intptr_t)443, __t12, [__t12]() -> void { __t12->UpdateSuck(); }); }())); (__t13->Init = ([&]() { auto __t14 = this; return ::System::Delegate<void()>::Method((intptr_t)444, __t14, [__t14]() -> void { __t14->InitSuck(); }); }())); return __t13; }());
    stateSuck->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown>())->__ctor(4300, static_cast<::System::Delegate<void(double)>*>(nullptr), ([&]() { auto __t15 = this; return ::System::Delegate<void()>::Method((intptr_t)445, __t15, [__t15]() -> void { __t15->EndSuck(); }); }()), true)));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateTrap = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t17 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t16 = this; return ::System::Delegate<void()>::Method((intptr_t)446, __t16, [__t16]() -> void { __t16->UpdateTrap(); }); }())); (__t17->Init = ([&]() { auto __t18 = this; return ::System::Delegate<void()>::Method((intptr_t)447, __t18, [__t18]() -> void { __t18->InitTrap(); }); }())); return __t17; }());
    stateTrap->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown>())->__ctor(2000, static_cast<::System::Delegate<void(double)>*>(nullptr), ([&]() { auto __t19 = this; return ::System::Delegate<void()>::Method((intptr_t)448, __t19, [__t19]() -> void { __t19->EndTrap(); }); }()), true)));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateSpit = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t20 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0(); (__t20->Init = ([&]() { auto __t21 = this; return ::System::Delegate<void()>::Method((intptr_t)449, __t21, [__t21]() -> void { __t21->InitSpit(); }); }())); return __t20; }());
    stateSpit->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown>())->__ctor(250, static_cast<::System::Delegate<void(double)>*>(nullptr), ([&]() { auto __t22 = this; return ::System::Delegate<void()>::Method((intptr_t)450, __t22, [__t22]() -> void { __t22->EndSpit(); }); }()), true)));
    (this->_aiComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AiComponent>())->__ctor());
    this->_aiComponent->States->Add(__S(96), stateIdle);
    this->_aiComponent->States->Add(__S(833), stateMove);
    this->_aiComponent->States->Add(__S(1033), stateSuck);
    this->_aiComponent->States->Add(__S(1034), stateTrap);
    this->_aiComponent->States->Add(__S(1035), stateSpit);
    (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiFallState>())->__ctor(this->_aiComponent, this->_body, static_cast<::System::Delegate<void()>*>(nullptr), static_cast<::System::Delegate<void()>*>(nullptr), 600);
    (this->_damageState = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiDamageState* { auto __t23 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiDamageState>())->__ctor(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this), this->_body, this->_aiComponent, sprite, this->_lives, this->_dropIndex, true, false, 396); (__t23->HitMultiplierX = 2.5f); (__t23->HitMultiplierY = 2.5f); return __t23; }()));
    (this->_damageState->OnDeath = ([&]() { auto __t24 = this; return ::System::Delegate<void(bool)>::Method((intptr_t)451, __t24, [__t24](bool __a0) -> void { __t24->OnDeath(__a0); }); }()));
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* damageBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, -4.0f, -10.0f, 0.0f, 8.0f, 8.0f, 4.0f, false);
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* hittableBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, -7.0f, -13.0f, 0.0f, 14.0f, 13.0f, 8.0f, true);
    ([&]() { auto __t25 = ::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent::Index; auto __t26 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_hitComponent = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent* { auto __t28 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent>())->__ctor(hittableBox, ([&]() { auto __t27 = this; return ::System::Delegate<::ProjectZ::InGame::Things::Values_HitCollision(::ProjectZ::InGame::GameObjects::Base::GameObject*, ::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::Things::HitType, int32_t, bool)>::Method((intptr_t)452, __t27, [__t27](::ProjectZ::InGame::GameObjects::Base::GameObject* __a0, ::Microsoft::Xna::Framework::Vector2 __a1, ::ProjectZ::InGame::Things::HitType __a2, int32_t __a3, bool __a4) -> ::ProjectZ::InGame::Things::Values_HitCollision { return __t27->OnHit(__a0, __a1, __a2, __a3, __a4); }); }())); (__t28->BombMultiplier = true); (__t28->MagicRodMultiplier = true); return __t28; }()))); this->AddComponent(__t25, __t26); }());
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_body));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::AiComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_aiComponent));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent>())->__ctor_CBox_PushableTemplate(this->_body->BodyBox, ([&]() { auto __t29 = this; return ::System::Delegate<bool(::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType)>::Method((intptr_t)453, __t29, [__t29](::Microsoft::Xna::Framework::Vector2 __a0, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType __a1) -> bool { return __t29->OnPush(__a0, __a1); }); }()))));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BaseAnimationComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(animationComponent));
    ([&]() { auto __t30 = ::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent::Index; auto __t31 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_damageField = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent>())->__ctor(damageBox, ::ProjectZ::InGame::Things::HitType::Enemy, 4))); this->AddComponent(__t30, __t31); }());
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawComponent>())->__ctor_BodyComponent_CSprite_i(this->_body, sprite, ::ProjectZ::InGame::Things::Values::LayerPlayer)));
    ([&]() { auto __t32 = ::ProjectZ::InGame::GameObjects::Base::Components::DrawShadowComponent::Index; auto __t33 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawShadowComponent* { auto __t34 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawShadowComponent>())->__ctor(this->_body, sprite); (__t34->ShadowWidth = 10); return __t34; }())); this->AddComponent(__t32, __t33); }());
    (this->_suckParticles = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Effects::ObjAnimator>())->__ctor_Map_i_i_i_s_s_b(map, static_cast<int32_t>(this->EntityPosition->get_X()), static_cast<int32_t>(this->EntityPosition->get_Y()), ::ProjectZ::InGame::Things::Values::LayerPlayer, __S(1036), __S(0), false));
    this->_suckParticles->EntityPosition->SetParent(this->EntityPosition, ::Microsoft::Xna::Framework::Vector2::get_Zero(), false);
    map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this->_suckParticles));
    this->_aiComponent->ChangeState(__S(96), false);
    (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Things::ObjSpriteShadow>())->__ctor_Map_GameObject_i_s(map, static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this), ::ProjectZ::InGame::Things::Values::LayerPlayer, __S(839));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyAntiKirby::Reset() -> void {
    (this->_body->IgnoresZ = false);
    this->_animator->Play_s(__S(96));
    this->_aiComponent->ChangeState(__S(96), false);
    this->_aiComponent->ChangeState(__S(96), false);
    (this->_hitComponent->IsActive = true);
    (this->_damageField->IsActive = false);
    (this->_damageState->CurrentLives = ::ProjectZ::InGame::GameObjects::EnemyLives::AntiKirby);
    this->_suckParticles->Animator->Play_s(__S(759));
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyAntiKirby::InitSuck() -> void {
    (this->_damageField->IsActive = false);
    (this->_body->IgnoresZ = true);
    (this->_direction = ((this->EntityPosition->get_X() > ::ProjectZ::InGame::Map::MapManager::ObjLink->EntityPosition->get_X()) ? 0 : 1));
    this->_animator->Play_s(::System::String::Concat(__S(1037), ::System::ToStr(this->_direction)));
    (this->_suckParticles->AnimationComponent->SpriteOffset = ::Microsoft::Xna::Framework::Vector2(static_cast<float>(((this->_direction == 0) ? -15 : 15)), 2.0f));
    this->_suckParticles->Animator->Play_s(::System::String::Concat(__S(1037), ::System::ToStr(this->_direction)));
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyAntiKirby::UpdateSuck() -> void {
    if (::ProjectZ::InGame::Map::MapManager::ObjLink->IsDying())
    {
        return;
    }
    ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(1038), false, 0.75f, 0.0f, false, 100.0f);
    if ((this->EntityPosition->Z < 12.0f))
    {
        (this->EntityPosition->Z += (::ProjectZ::Game1::TimeMultiplier * 0.25f));
        if ((this->EntityPosition->Z > 12.0f))
        {
            (this->EntityPosition->Z = 12.0f);
        }
    }
    ::Microsoft::Xna::Framework::Vector2 playerDirection = (::Microsoft::Xna::Framework::Vector2(this->EntityPosition->get_X(), ((this->EntityPosition->get_Y() - this->EntityPosition->Z) + 4.0f)) - ::ProjectZ::InGame::Map::MapManager::ObjLink->get_Position());
    int32_t playerDir = ((this->EntityPosition->get_X() > ::ProjectZ::InGame::Map::MapManager::ObjLink->EntityPosition->get_X()) ? 0 : 1);
    if (((playerDirection).Length() < 4.0f))
    {
        this->ToTrap();
    }
    else
    {
        if ((((playerDirection).Length() < 48.0f) && (playerDir == this->_direction)))
        {
            (playerDirection).Normalize();
            ((::ProjectZ::InGame::Map::MapManager::ObjLink->get_Body()->Velocity).X = (0.5f * (playerDirection).X));
            ((::ProjectZ::InGame::Map::MapManager::ObjLink->get_Body()->Velocity).Y = (0.5f * (playerDirection).Y));
            (::ProjectZ::InGame::Map::MapManager::ObjLink->get_Body()->DisableVelocityTargetMultiplier = true);
        }
    }
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyAntiKirby::EndSuck() -> void {
    (this->_damageField->IsActive = true);
    (this->_body->IgnoresZ = false);
    this->_aiComponent->ChangeState(__S(96), false);
    this->StopSuckSound();
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyAntiKirby::StopSuckSound() -> void {
    ::ProjectZ::Game1::AudioManager->StopSoundEffect(__S(1038));
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyAntiKirby::ToTrap() -> void {
    ::ProjectZ::InGame::Map::MapManager::ObjLink->TrapPlayer(true);
    ::ProjectZ::InGame::Map::MapManager::ObjLink->SetPosition(this->EntityPosition->get_Position());
    this->_aiComponent->ChangeState(__S(1034), false);
    (this->_hasPlayerTrapped = true);
    this->StopSuckSound();
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyAntiKirby::InitTrap() -> void {
    (this->_bounceSound = false);
    (this->_body->IgnoresZ = false);
    this->_suckParticles->Animator->Play_s(__S(759));
    this->_animator->Play_s(::System::String::Concat(__S(1039), ::System::ToStr(this->_direction)));
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyAntiKirby::UpdateTrap() -> void {
    if ((((!this->_body->WasGrounded) && this->_body->IsGrounded) && (!this->_bounceSound)))
    {
        (this->_bounceSound = true);
        ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(194), true, 1.0f, 0.0f, false, 0.0f);
    }
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyAntiKirby::EndTrap() -> void {
    (this->_hasPlayerTrapped = false);
    ::ProjectZ::InGame::Map::MapManager::ObjLink->SetPosition(this->EntityPosition->get_Position());
    ::ProjectZ::InGame::Map::MapManager::ObjLink->FreeTrappedPlayer();
    (::ProjectZ::InGame::Map::MapManager::ObjLink->CurrentState = ::ProjectZ::InGame::GameObjects::ObjLink_State::Jumping);
    (::ProjectZ::InGame::Map::MapManager::ObjLink->get_Body()->Velocity = ::Microsoft::Xna::Framework::Vector3(((this->_direction == 0) ? -1.5f : 1.5f), 0.0f, 1.25f));
    this->_aiComponent->ChangeState(__S(1035), false);
    ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(1040), true, 1.0f, 0.0f, false, 0.0f);
    ::ProjectZ::Game1::GameManager->InflictDamage(2);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyAntiKirby::InitSpit() -> void {
    this->_animator->Play_s(::System::String::Concat(__S(1037), ::System::ToStr(this->_direction)));
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyAntiKirby::EndSpit() -> void {
    this->_aiComponent->ChangeState(__S(96), false);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyAntiKirby::InitIdle() -> void {
    this->_animator->Play_s(::System::String::Concat(__S(1041), ::System::ToStr(this->_direction)));
    this->_suckParticles->Animator->Play_s(__S(759));
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyAntiKirby::UpdateIdle() -> void {
    if (this->_body->IsGrounded)
    {
        ((this->_body->Velocity).Z = 0.9f);
    }
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyAntiKirby::EndIdle() -> void {
    this->_aiComponent->ChangeState(__S(833), false);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyAntiKirby::InitMoving() -> void {
    (this->_endMove = false);
    float rotation = (static_cast<float>(::ProjectZ::Game1::RandomNumber->Next(0, 628)) / 100.0f);
    ((this->_walkDirection).X = ::System::MathF::Sin(rotation));
    ((this->_walkDirection).Y = ::System::MathF::Cos(rotation));
    (this->_direction = (((this->_walkDirection).X < 0.0f) ? 0 : 1));
    this->_animator->Play_s(::System::String::Concat(__S(1041), ::System::ToStr(this->_direction)));
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyAntiKirby::UpdateMoving() -> void {
    if (this->_body->IsGrounded)
    {
        if (this->_endMove)
        {
            ::Microsoft::Xna::Framework::Vector2 playerDirection = (this->EntityPosition->get_Position() - ::ProjectZ::InGame::Map::MapManager::ObjLink->get_Position());
            int32_t playerDir = ((this->EntityPosition->get_X() > ::ProjectZ::InGame::Map::MapManager::ObjLink->EntityPosition->get_X()) ? 0 : 1);
            if ((((::System::Math::Abs((playerDirection).Y) < 32.0f) && (::System::Math::Abs((playerDirection).X) < 48.0f)) && (playerDir == this->_direction)))
            {
                this->_aiComponent->ChangeState(__S(1033), false);
            }
            else
            {
                this->_aiComponent->ChangeState(__S(96), false);
            }
        }
        else
        {
            (this->_body->Velocity = ::Microsoft::Xna::Framework::Vector3((this->_walkDirection).X, (this->_walkDirection).Y, 0.9f));
        }
    }
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyAntiKirby::EndMove() -> void {
    (this->_damageField->IsActive = true);
    (this->_endMove = true);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyAntiKirby::UpdatePosition(::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition* newPosition) -> void {
    if (this->_hasPlayerTrapped)
    {
        ::ProjectZ::InGame::Map::MapManager::ObjLink->SetPosition(newPosition->get_Position());
    }
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyAntiKirby::OnHit(::ProjectZ::InGame::GameObjects::Base::GameObject* gameObject, ::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::Things::HitType hitType, int32_t damage, bool pieceOfPower) -> ::ProjectZ::InGame::Things::Values_HitCollision {
    if (::System::String::op_Equality(this->_aiComponent->CurrentStateId, __S(833)))
    {
        this->_aiComponent->ChangeState(__S(96), false);
    }
    if (((((hitType == ::ProjectZ::InGame::Things::HitType::SwordShot) || (hitType == ::ProjectZ::InGame::Things::HitType::Bow)) || (hitType == ::ProjectZ::InGame::Things::HitType::Hookshot)) || (hitType == ::ProjectZ::InGame::Things::HitType::MagicPowder)))
    {
        (this->_damageState->PlayHitSound = false);
        (this->_damageState->HitMultiplierX = 0.0f);
        (this->_damageState->HitMultiplierY = 0.0f);
        (damage = 0);
    }
    else
    {
        if (((hitType & ::ProjectZ::InGame::Things::HitType::AnySword) != static_cast<::ProjectZ::InGame::Things::HitType>(0)))
        {
            (this->_damageState->PlayHitSound = true);
            (this->_damageState->HitMultiplierX = 5.0f);
            (this->_damageState->HitMultiplierY = 5.0f);
            (damage = 0);
        }
        else
        {
            (this->_damageState->PlayHitSound = true);
            (this->_damageState->HitMultiplierX = 0.0f);
            (this->_damageState->HitMultiplierY = 0.0f);
        }
    }
    if (((damage != 0) && this->_hasPlayerTrapped))
    {
        this->EndTrap();
    }
    return this->_damageState->OnHit(gameObject, direction, hitType, damage, pieceOfPower);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyAntiKirby::OnDeath(bool pieceOfPower) -> void {
    this->StopSuckSound();
    this->_damageState->BaseOnDeath(pieceOfPower);
    this->Map->Objects->DeleteObjects->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this->_suckParticles));
    if (this->_hasPlayerTrapped)
    {
        ::ProjectZ::InGame::Map::MapManager::ObjLink->FreeTrappedPlayer();
    }
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyAntiKirby::OnPush(::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType type) -> bool {
    if (this->_hasPlayerTrapped)
    {
        return false;
    }
    if ((type == ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType::Impact))
    {
        (this->_body->Velocity = ::Microsoft::Xna::Framework::Vector3((direction * 2.5f), (this->_body->Velocity).Z));
    }
    return true;
}

// ---- EnemyGiantBubble.cs
auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyGiantBubble::__ctor_0() -> ::ProjectZ::InGame::GameObjects::Enemies::EnemyGiantBubble* {
    this->light_source = true;
    this->light_red = 255;
    this->light_grn = 255;
    this->light_blu = 255;
    this->light_bright = 0.5f;
    this->light_size = 64;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_s(__S(1167));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyGiantBubble::__ctor_Map_i_i(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY) -> ::ProjectZ::InGame::GameObjects::Enemies::EnemyGiantBubble* {
    this->light_source = true;
    this->light_red = 255;
    this->light_grn = 255;
    this->light_blu = 255;
    this->light_bright = 0.5f;
    this->light_size = 64;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    ::System::String* modFile = ::System::IO::Path::Combine(::ProjectZ::InGame::Things::Values::get_PathLAHDMods(), __S(1168));
    ::ProjectZ::InGame::Things::ModFile::Parse(modFile, static_cast<::System::Object*>(this));
    (this->Tags = ::ProjectZ::InGame::Things::Values_GameObjectTag::Damage);
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>((posX + 16)), static_cast<float>((posY + 16)), 0.0f));
    (this->ResetPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>((posX + 16)), static_cast<float>((posY + 16)), 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(-32, -32, 64, 64));
    (this->CanReset = true);
    (this->_animator = ::ProjectZ::InGame::SaveLoad::AnimatorSaveLoad::LoadAnimator(__S(1169), false));
    this->_animator->Play_s(__S(96));
    (this->_sprite = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_CPosition(this->EntityPosition));
    ::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent* animationComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent>())->__ctor(this->_animator, this->_sprite, ::Microsoft::Xna::Framework::Vector2::get_Zero());
    (this->_body = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent* { auto __t1 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent>())->__ctor(this->EntityPosition, -10, -10, 20, 20, 8); (__t1->FieldRectangle = ::ProjectZ::Base::RectangleF::op_Implicit(map->GetField_i_i(posX, posY))); (__t1->MoveCollision = ([&]() { auto __t2 = this; return ::System::Delegate<void(::ProjectZ::InGame::Things::Values_BodyCollision)>::Method((intptr_t)736, __t2, [__t2](::ProjectZ::InGame::Things::Values_BodyCollision __a0) -> void { __t2->OnCollision(__a0); }); }())); (__t1->IgnoresZ = true); (__t1->CollisionTypes = static_cast<::ProjectZ::InGame::Things::Values_CollisionTypes>(1048705)); return __t1; }()));
    (this->_body->VelocityTarget = (::Microsoft::Xna::Framework::Vector2(static_cast<float>(((::ProjectZ::Game1::RandomNumber->Next(0, 2) * 2) - 1)), static_cast<float>(((::ProjectZ::Game1::RandomNumber->Next(0, 2) * 2) - 1))) * 0.7f));
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* damageBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, -9.0f, -9.0f, 0.0f, 18.0f, 18.0f, 8.0f, false);
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent>())->__ctor(damageBox, ::ProjectZ::InGame::Things::HitType::Enemy, 2)));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_body));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BaseAnimationComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(animationComponent));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent>())->__ctor_UpdateTemplate(([&]() { auto __t3 = this; return ::System::Delegate<void()>::Method((intptr_t)737, __t3, [__t3]() -> void { __t3->Update(); }); }()))));
    ([&]() { auto __t4 = ::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index; auto __t5 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawComponent* { auto __t6 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawComponent>())->__ctor_BodyComponent_CSprite_i(this->_body, this->_sprite, ::ProjectZ::InGame::Things::Values::LayerPlayer); (__t6->WaterOutline = false); return __t6; }())); this->AddComponent(__t4, __t5); }());
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawShadowComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DrawShadowCSpriteComponent>())->__ctor(this->_sprite)));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::LightDrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::LightDrawComponent>())->__ctor_DrawTemplate(([&]() { auto __t7 = this; return ::System::Delegate<void(::Microsoft::Xna::Framework::Graphics::SpriteBatch*)>::Method((intptr_t)738, __t7, [__t7](::Microsoft::Xna::Framework::Graphics::SpriteBatch* __a0) -> void { __t7->DrawLight(__a0); }); }()))));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyGiantBubble::OnCollision(::ProjectZ::InGame::Things::Values_BodyCollision collider) -> void {
    if (((collider & ::ProjectZ::InGame::Things::Values_BodyCollision::Horizontal) != static_cast<::ProjectZ::InGame::Things::Values_BodyCollision>(0)))
    {
        ((this->_body->VelocityTarget).X = (-(this->_body->VelocityTarget).X));
    }
    if (((collider & ::ProjectZ::InGame::Things::Values_BodyCollision::Vertical) != static_cast<::ProjectZ::InGame::Things::Values_BodyCollision>(0)))
    {
        ((this->_body->VelocityTarget).Y = (-(this->_body->VelocityTarget).Y));
    }
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyGiantBubble::Update() -> void {
    double animationFramePercentage = (this->_animator->get_FrameCounter() / static_cast<double>(this->_animator->get_CurrentFrame()->get_FrameTime()));
    bool state = (::System::fmod_(animationFramePercentage, 0.5) < 0.25);
    if (::ProjectZ::InGame::Things::GameSettings::EpilepsySafe)
    {
        double totalSeconds = (::ProjectZ::Game1::TotalGameTime * 0.001);
        if (((totalSeconds - this->_lastFlashTime) >= 0.5))
        {
            (this->_lastFlashTime = totalSeconds);
            (this->_flashState = (!this->_flashState));
        }
        (state = this->_flashState);
    }
    (this->_sprite->SpriteShader = (state ? ::ProjectZ::InGame::Graphics::Resources::DamageSpriteShader0 : static_cast<::ProjectZ::InGame::Graphics::SpriteShader*>(nullptr)));
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyGiantBubble::DrawLight(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch) -> void {
    if ((this->light_source && ::ProjectZ::InGame::Things::GameSettings::ObjectLights))
    {
        if ((static_cast<::System::Object*>(this->_sprite->SpriteShader) != static_cast<::System::Object*>(nullptr)))
        {
            ::ProjectZ::InGame::Graphics::DrawHelper::DrawLight(spriteBatch, ::Microsoft::Xna::Framework::Rectangle((static_cast<int32_t>(this->EntityPosition->get_X()) - (this->light_size / 2)), (static_cast<int32_t>(this->EntityPosition->get_Y()) - (this->light_size / 2)), this->light_size, this->light_size), (::Microsoft::Xna::Framework::Color(this->light_red, this->light_grn, this->light_blu) * this->light_bright));
        }
    }
}

// ---- EnemyMiniMoldorm.cs
auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyMiniMoldorm::__ctor(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY) -> ::ProjectZ::InGame::GameObjects::Enemies::EnemyMiniMoldorm* {
    this->_dir = 1;
    this->_lives = ::ProjectZ::InGame::GameObjects::EnemyLives::MiniMoldorm;
    this->_dropIndex = 4;
    this->_positionHistory = ::System::Array<::Microsoft::Xna::Framework::Vector2>::New(32);
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map_s(map, __S(1217));
    (this->Tags = ::ProjectZ::InGame::Things::Values_GameObjectTag::Enemy);
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>((posX + 8)), static_cast<float>(((posY + 8) + 7)), 0.0f));
    (this->ResetPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>((posX + 8)), static_cast<float>(((posY + 8) + 7)), 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(-20, -27, 40, 40));
    (this->CanReset = true);
    (this->OnReset = ([&]() { auto __t1 = this; return ::System::Delegate<void()>::Method((intptr_t)892, __t1, [__t1]() -> void { __t1->Reset(); }); }()));
    this->ResetTailHistory();
    (this->_spriteHead0 = ::ProjectZ::InGame::Graphics::Resources::GetSprite(__S(1217)));
    (this->_spriteHead1 = ::ProjectZ::InGame::Graphics::Resources::GetSprite(__S(1218)));
    (this->_spritePart0 = ::ProjectZ::InGame::Graphics::Resources::GetSprite(__S(1219)));
    (this->_spritePart1 = ::ProjectZ::InGame::Graphics::Resources::GetSprite(__S(1220)));
    (this->_sprite = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite* { auto __t2 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_s_CPosition_Vector2(__S(1217), this->EntityPosition, ::Microsoft::Xna::Framework::Vector2(0.0f, -7.0f)); (__t2->Center = ::Microsoft::Xna::Framework::Vector2(8.0f, 8.0f)); return __t2; }()));
    (this->_bodyComp = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent* { auto __t3 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent>())->__ctor(this->EntityPosition, -5, -12, 10, 10, 8); (__t3->MoveCollision = ([&]() { auto __t4 = this; return ::System::Delegate<void(::ProjectZ::InGame::Things::Values_BodyCollision)>::Method((intptr_t)893, __t4, [__t4](::ProjectZ::InGame::Things::Values_BodyCollision __a0) -> void { __t4->OnCollision(__a0); }); }())); (__t3->HoleAbsorb = ([&]() { auto __t5 = this; return ::System::Delegate<void()>::Method((intptr_t)894, __t5, [__t5]() -> void { __t5->OnHoleAbsorb(); }); }())); (__t3->AbsorbPercentage = 1.0f); (__t3->Gravity = -0.1f); (__t3->DragAir = 1.0f); (__t3->CollisionTypes = static_cast<::ProjectZ::InGame::Things::Values_CollisionTypes>(1048577)); (__t3->AvoidTypes = static_cast<::ProjectZ::InGame::Things::Values_CollisionTypes>(130)); (__t3->FieldRectangle = ::ProjectZ::Base::RectangleF::op_Implicit(map->GetField_i_i(posX, posY))); return __t3; }()));
    (this->_aiComp = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AiComponent>())->__ctor());
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateWalking = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t6 = this; return ::System::Delegate<void()>::Method((intptr_t)895, __t6, [__t6]() -> void { __t6->Update(); }); }()));
    this->_aiComp->States->Add(__S(1049), stateWalking);
    (this->_damageState = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiDamageState* { auto __t7 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiDamageState>())->__ctor(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this), this->_bodyComp, this->_aiComp, this->_sprite, this->_lives, this->_dropIndex, false, true, 396); (__t7->FlameOffset = ::Microsoft::Xna::Framework::Point(0, 3)); (__t7->UpdateLastStateFire = true); return __t7; }()));
    this->_aiComp->ChangeState(__S(1049), false);
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* damageBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f(this->EntityPosition, -2.0f, -9.0f, 4.0f, 4.0f, 4.0f);
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* hittableBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f(this->EntityPosition, -6.0f, -13.0f, 12.0f, 12.0f, 8.0f);
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::AiComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_aiComp));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_bodyComp));
    ([&]() { auto __t8 = ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent::Index; auto __t9 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_pushComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent>())->__ctor_CBox_PushableTemplate(this->_bodyComp->BodyBox, ([&]() { auto __t10 = this; return ::System::Delegate<bool(::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType)>::Method((intptr_t)896, __t10, [__t10](::Microsoft::Xna::Framework::Vector2 __a0, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType __a1) -> bool { return __t10->OnPush(__a0, __a1); }); }())))); this->AddComponent(__t8, __t9); }());
    ([&]() { auto __t11 = ::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent::Index; auto __t12 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_hitComponent = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent* { auto __t14 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent>())->__ctor(hittableBox, ([&]() { auto __t13 = this; return ::System::Delegate<::ProjectZ::InGame::Things::Values_HitCollision(::ProjectZ::InGame::GameObjects::Base::GameObject*, ::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::Things::HitType, int32_t, bool)>::Method((intptr_t)897, __t13, [__t13](::ProjectZ::InGame::GameObjects::Base::GameObject* __a0, ::Microsoft::Xna::Framework::Vector2 __a1, ::ProjectZ::InGame::Things::HitType __a2, int32_t __a3, bool __a4) -> ::ProjectZ::InGame::Things::Values_HitCollision { return __t13->OnHit(__a0, __a1, __a2, __a3, __a4); }); }())); (__t14->ArrowMultiplier = true); (__t14->BombMultiplier = true); (__t14->BoomerangMultiplier = true); return __t14; }()))); this->AddComponent(__t11, __t12); }());
    ([&]() { auto __t15 = ::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent::Index; auto __t16 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_damageField = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent>())->__ctor(damageBox, ::ProjectZ::InGame::Things::HitType::Enemy, 2))); this->AddComponent(__t15, __t16); }());
    (this->_bodyDrawComp = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawComponent>())->__ctor_BodyComponent_CSprite_i(this->_bodyComp, this->_sprite, ::ProjectZ::InGame::Things::Values::LayerPlayer));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent>())->__ctor_DrawTemplate_i_CPosition(([&]() { auto __t17 = this; return ::System::Delegate<void(::Microsoft::Xna::Framework::Graphics::SpriteBatch*)>::Method((intptr_t)898, __t17, [__t17](::Microsoft::Xna::Framework::Graphics::SpriteBatch* __a0) -> void { __t17->Draw(__a0); }); }()), ::ProjectZ::InGame::Things::Values::LayerPlayer, this->EntityPosition)));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyMiniMoldorm::Reset() -> void {
    this->_aiComp->ChangeState(__S(1049), false);
    (this->_damageState->CurrentLives = ::ProjectZ::InGame::GameObjects::EnemyLives::MiniMoldorm);
    this->ResetTailHistory();
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyMiniMoldorm::UpdateHeadSprite(::Microsoft::Xna::Framework::Vector2 direction) -> void {
    float modRotation = ::System::fmod_(::System::MathF::Abs(this->_direction), 1.5707964f);
    bool sprite = ((0.3926991f < modRotation) && (modRotation < 1.1780972f));
    (this->_sprite->SourceRectangle = (sprite ? this->_spriteHead1->ScaledRectangle : this->_spriteHead0->ScaledRectangle));
    int32_t dir = ::ProjectZ::InGame::GameObjects::Base::AnimationHelper::GetDirection(direction, 3.5342917f);
    (this->_sprite->Rotation = ((static_cast<float>(dir) * 3.1415927f) / 2.0f));
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyMiniMoldorm::Update() -> void {
    if (((this->_hideTail && (::System::Math::Abs((this->_bodyComp->Velocity).X) < 0.075f)) && (::System::Math::Abs((this->_bodyComp->Velocity).Y) < 0.075f)))
    {
        ::Microsoft::Xna::Framework::Vector2 headPos = ::Microsoft::Xna::Framework::Vector2(this->EntityPosition->get_X(), (this->EntityPosition->get_Y() - 7.0f));
        {
            int32_t i = 0;
            for (; (i < 32); (i++))
            {
                (this->_positionHistory->at(i) = headPos);
            }
        }
        (this->_historyAccumulator = 0.0f);
        (this->_hideTail = false);
    }
    (this->_changeDirCount -= ::ProjectZ::Game1::DeltaTime);
    if ((this->_changeDirCount < 0.0f))
    {
        this->ChangeDirection();
    }
    (this->_direction += ((static_cast<float>(this->_dir) * 0.09817477f) * ::ProjectZ::Game1::TimeMultiplier));
    if ((this->_direction < 0.0f))
    {
        (this->_direction += 6.2831855f);
    }
    ::Microsoft::Xna::Framework::Vector2 vecDirection = ::Microsoft::Xna::Framework::Vector2(static_cast<float>(::System::Math::Sin(static_cast<double>(this->_direction))), static_cast<float>(::System::Math::Cos(static_cast<double>(this->_direction))));
    (this->_bodyComp->VelocityTarget = vecDirection);
    if (::System::String::op_Equality(this->_aiComp->CurrentStateId, __S(679)))
    {
        (this->_damageField->IsActive = false);
        (this->_bodyComp->VelocityTarget = ::Microsoft::Xna::Framework::Vector2::get_Zero());
    }
    (this->_directionChangeMultiplier = ::ProjectZ::InGame::GameObjects::Base::AnimationHelper::MoveToTarget_f_f_f(this->_directionChangeMultiplier, 1.0f, (0.025f * ::ProjectZ::Game1::TimeMultiplier)));
    this->UpdateHeadSprite(vecDirection);
    this->UpdateTailPositions();
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyMiniMoldorm::Draw(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch) -> void {
    if ((static_cast<::System::Object*>(this->_sprite->SpriteShader) != static_cast<::System::Object*>(nullptr)))
    {
        spriteBatch->End();
        ::ProjectZ::InGame::Map::ObjectManager::SpriteBatchBegin(spriteBatch, this->_sprite->SpriteShader);
    }
    if ((!this->_hideTail))
    {
        ::Microsoft::Xna::Framework::Rectangle partTwoRectangle = this->_spritePart1->ScaledRectangle;
        ::Microsoft::Xna::Framework::Vector2 posTwo = (this->_tailTwoPosition - ::Microsoft::Xna::Framework::Vector2((static_cast<float>((partTwoRectangle).Width) / 2.0f), (static_cast<float>((partTwoRectangle).Height) / 2.0f)));
        spriteBatch->Draw(::ProjectZ::InGame::Graphics::Resources::SprEnemies, posTwo, ::System::Nullable<::Microsoft::Xna::Framework::Rectangle>((::Microsoft::Xna::Framework::Rectangle)(partTwoRectangle)), ::Microsoft::Xna::Framework::Color::get_White());
        ::Microsoft::Xna::Framework::Rectangle partOneRectangle = this->_spritePart0->ScaledRectangle;
        ::Microsoft::Xna::Framework::Vector2 posOne = (this->_tailOnePosition - ::Microsoft::Xna::Framework::Vector2((static_cast<float>((partOneRectangle).Width) / 2.0f), (static_cast<float>((partOneRectangle).Height) / 2.0f)));
        spriteBatch->Draw(::ProjectZ::InGame::Graphics::Resources::SprEnemies, posOne, ::System::Nullable<::Microsoft::Xna::Framework::Rectangle>((::Microsoft::Xna::Framework::Rectangle)(partOneRectangle)), ::Microsoft::Xna::Framework::Color::get_White());
    }
    this->_bodyDrawComp->Draw->Invoke(spriteBatch);
    if ((static_cast<::System::Object*>(this->_sprite->SpriteShader) != static_cast<::System::Object*>(nullptr)))
    {
        spriteBatch->End();
        ::ProjectZ::InGame::Map::ObjectManager::SpriteBatchBegin(spriteBatch, static_cast<::ProjectZ::InGame::Graphics::SpriteShader*>(nullptr));
    }
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyMiniMoldorm::ResetTailHistory() -> void {
    ::Microsoft::Xna::Framework::Vector2 headPos = ::Microsoft::Xna::Framework::Vector2(this->EntityPosition->get_X(), (this->EntityPosition->get_Y() - 7.0f));
    {
        int32_t i = 0;
        for (; (i < 32); (i++))
        {
            (this->_positionHistory->at(i) = headPos);
        }
    }
    (this->_historyIndex = 0);
    (this->_historyAccumulator = 0.0f);
    (this->_tailOnePosition = headPos);
    (this->_tailTwoPosition = headPos);
    (this->_hideTail = true);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyMiniMoldorm::UpdateTailPositions() -> void {
    (this->_historyAccumulator += ::ProjectZ::Game1::DeltaTime);
    while ((this->_historyAccumulator >= 16.666666f))
    {
        (this->_historyAccumulator -= 16.666666f);
        (this->_historyIndex = ((this->_historyIndex + 1) & 31));
        (this->_positionHistory->at(this->_historyIndex) = ::Microsoft::Xna::Framework::Vector2(this->EntityPosition->get_X(), (this->EntityPosition->get_Y() - 7.0f)));
    }
    float t = (this->_historyAccumulator / 16.666666f);
    (this->_tailOnePosition = ::Microsoft::Xna::Framework::Vector2::Lerp(this->_positionHistory->at(((this->_historyIndex - 9) & 31)), this->_positionHistory->at(((this->_historyIndex - 8) & 31)), t));
    (this->_tailTwoPosition = ::Microsoft::Xna::Framework::Vector2::Lerp(this->_positionHistory->at(((this->_historyIndex - 16) & 31)), this->_positionHistory->at(((this->_historyIndex - 15) & 31)), t));
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyMiniMoldorm::OnCollision(::ProjectZ::InGame::Things::Values_BodyCollision collision) -> void {
    if ((::ProjectZ::Game1::RandomNumber->Next(0, 2) == 0))
    {
        (this->_dir = (-this->_dir));
    }
    if (((collision & ::ProjectZ::InGame::Things::Values_BodyCollision::Horizontal) != static_cast<::ProjectZ::InGame::Things::Values_BodyCollision>(0)))
    {
        (this->_direction = static_cast<float>(::System::Math::Atan2(static_cast<double>(((-(this->_bodyComp->VelocityTarget).X) * this->_directionChangeMultiplier)), static_cast<double>((this->_bodyComp->VelocityTarget).Y))));
    }
    else
    {
        if (((collision & ::ProjectZ::InGame::Things::Values_BodyCollision::Vertical) != static_cast<::ProjectZ::InGame::Things::Values_BodyCollision>(0)))
        {
            (this->_direction = static_cast<float>(::System::Math::Atan2(static_cast<double>((this->_bodyComp->VelocityTarget).X), static_cast<double>(((-(this->_bodyComp->VelocityTarget).Y) * this->_directionChangeMultiplier)))));
        }
    }
    (this->_directionChangeMultiplier *= 0.5f);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyMiniMoldorm::OnPush(::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType type) -> bool {
    if ((type == ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType::Impact))
    {
        (this->_bodyComp->Velocity = ::Microsoft::Xna::Framework::Vector3(((direction).X * 2.5f), ((direction).Y * 2.5f), (this->_bodyComp->Velocity).Z));
        (this->_hideTail = true);
    }
    return true;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyMiniMoldorm::ChangeDirection() -> void {
    (this->_changeDirCount = static_cast<float>(::ProjectZ::Game1::RandomNumber->Next(267, 783)));
    (this->_dir = ((::ProjectZ::Game1::RandomNumber->Next(0, 2) == 0) ? 1 : -1));
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyMiniMoldorm::OnHoleAbsorb() -> void {
    (this->_tailOnePosition = ::Microsoft::Xna::Framework::Vector2::Lerp(this->_tailOnePosition, ::Microsoft::Xna::Framework::Vector2(this->EntityPosition->get_X(), (this->EntityPosition->get_Y() - 7.0f)), (0.15f * ::ProjectZ::Game1::TimeMultiplier)));
    (this->_tailTwoPosition = ::Microsoft::Xna::Framework::Vector2::Lerp(this->_tailTwoPosition, this->_tailOnePosition, (0.15f * ::ProjectZ::Game1::TimeMultiplier)));
    if ((((::Microsoft::Xna::Framework::Vector2(this->EntityPosition->get_X(), (this->EntityPosition->get_Y() - 7.0f)) - this->_tailTwoPosition)).Length() > 2.0f))
    {
        return;
    }
    this->Map->Objects->DeleteObjects->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
    ::ProjectZ::InGame::GameObjects::Effects::ObjAnimator* fallAnimation = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Effects::ObjAnimator>())->__ctor_Map_i_i_i_s_s_b(this->Map, (static_cast<int32_t>(this->EntityPosition->get_X()) - 5), ((static_cast<int32_t>(this->EntityPosition->get_Y()) - 5) - 7), ::ProjectZ::InGame::Things::Values::LayerBottom, __S(696), __S(96), true);
    this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(fallAnimation));
    ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(695), true, 1.0f, 0.0f, false, 0.0f);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyMiniMoldorm::OnHit(::ProjectZ::InGame::GameObjects::Base::GameObject* gameObject, ::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::Things::HitType hitType, int32_t damage, bool pieceOfPower) -> ::ProjectZ::InGame::Things::Values_HitCollision {
    ::ProjectZ::InGame::Things::Values_HitCollision hit = this->_damageState->OnHit(gameObject, direction, hitType, damage, pieceOfPower);
    if ((hit != ::ProjectZ::InGame::Things::Values_HitCollision::None))
    {
        (this->_hideTail = true);
    }
    if ((this->_damageState->CurrentLives <= 0))
    {
        (this->_damageField->IsActive = false);
        (this->_hitComponent->IsActive = false);
        (this->_pushComponent->IsActive = false);
    }
    return hit;
}

// ---- EnemyRaven.cs
auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyRaven::__ctor_0() -> ::ProjectZ::InGame::GameObjects::Enemies::EnemyRaven* {
    this->_fadeOutTime = 750.0f;
    this->_lives = ::ProjectZ::InGame::GameObjects::EnemyLives::Raven;
    this->_dropIndex = 2;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_s(__S(1267));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyRaven::__ctor_Map_i_i(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY) -> ::ProjectZ::InGame::GameObjects::Enemies::EnemyRaven* {
    this->_fadeOutTime = 750.0f;
    this->_lives = ::ProjectZ::InGame::GameObjects::EnemyLives::Raven;
    this->_dropIndex = 2;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->Tags = ::ProjectZ::InGame::Things::Values_GameObjectTag::Enemy);
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>((posX + 8)), static_cast<float>((posY + 12)), 0.0f));
    (this->ResetPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>((posX + 8)), static_cast<float>((posY + 12)), 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(-8, -32, 16, 32));
    (this->CanReset = false);
    (this->_activationBox = ::ProjectZ::Base::Box(static_cast<float>(((posX + 8) - 20)), static_cast<float>((posY - 32)), 0.0f, 40.0f, 90.0f, 16.0f));
    (this->_animator = ::ProjectZ::InGame::SaveLoad::AnimatorSaveLoad::LoadAnimator(__S(1268), false));
    (this->_sprite = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_CPosition(this->EntityPosition));
    ::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent* animationComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent>())->__ctor(this->_animator, this->_sprite, ::Microsoft::Xna::Framework::Vector2(-7.0f, -16.0f));
    (this->_body = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent* { auto __t1 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent>())->__ctor(this->EntityPosition, -6, -14, 12, 14, 8); (__t1->FieldRectangle = ::ProjectZ::Base::RectangleF::op_Implicit(map->GetField_i_i(posX, posY))); (__t1->FieldLocked = false); (__t1->CollisionTypes = ::ProjectZ::InGame::Things::Values_CollisionTypes::None); (__t1->IgnoreHoles = true); (__t1->IgnoresZ = true); return __t1; }()));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateIdle = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t2 = this; return ::System::Delegate<void()>::Method((intptr_t)1093, __t2, [__t2]() -> void { __t2->UpdateIdle(); }); }()));
    stateIdle->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown>())->__ctor(1000, static_cast<::System::Delegate<void(double)>*>(nullptr), ([&]() { auto __t3 = this; return ::System::Delegate<void()>::Method((intptr_t)1094, __t3, [__t3]() -> void { __t3->StartWaiting(); }); }()), true)));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateWaiting = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t4 = this; return ::System::Delegate<void()>::Method((intptr_t)1095, __t4, [__t4]() -> void { __t4->UpdateWaiting(); }); }()));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateStart = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t5 = this; return ::System::Delegate<void()>::Method((intptr_t)1096, __t5, [__t5]() -> void { __t5->UpdateStart(); }); }()));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateFlying = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t6 = this; return ::System::Delegate<void()>::Method((intptr_t)1097, __t6, [__t6]() -> void { __t6->UpdateFlying(); }); }()));
    stateFlying->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((this->_followTimer = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerTimer>())->__ctor(1000))));
    (this->_aiComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AiComponent>())->__ctor());
    this->_aiComponent->States->Add(__S(96), stateIdle);
    this->_aiComponent->States->Add(__S(708), stateWaiting);
    this->_aiComponent->States->Add(__S(970), stateStart);
    this->_aiComponent->States->Add(__S(885), stateFlying);
    (this->_damageState = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiDamageState>())->__ctor(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this), this->_body, this->_aiComponent, this->_sprite, this->_lives, this->_dropIndex, true, false, 396));
    this->_aiComponent->ChangeState(__S(96), false);
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* damageBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, -3.0f, -10.0f, 0.0f, 6.0f, 6.0f, 4.0f, true);
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* hittableBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, -8.0f, -16.0f, 0.0f, 16.0f, 16.0f, 8.0f, true);
    ([&]() { auto __t7 = ::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent::Index; auto __t8 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_damageField = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent* { auto __t9 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent>())->__ctor(damageBox, ::ProjectZ::InGame::Things::HitType::Enemy, 2); (__t9->IsActive = false); return __t9; }()))); this->AddComponent(__t7, __t8); }());
    ([&]() { auto __t10 = ::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent::Index; auto __t11 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_hitComponent = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent* { auto __t13 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent>())->__ctor(hittableBox, ([&]() { auto __t12 = this; return ::System::Delegate<::ProjectZ::InGame::Things::Values_HitCollision(::ProjectZ::InGame::GameObjects::Base::GameObject*, ::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::Things::HitType, int32_t, bool)>::Method((intptr_t)1098, __t12, [__t12](::ProjectZ::InGame::GameObjects::Base::GameObject* __a0, ::Microsoft::Xna::Framework::Vector2 __a1, ::ProjectZ::InGame::Things::HitType __a2, int32_t __a3, bool __a4) -> ::ProjectZ::InGame::Things::Values_HitCollision { return __t12->OnHit(__a0, __a1, __a2, __a3, __a4); }); }())); (__t13->BoomerangMultiplier = true); return __t13; }()))); this->AddComponent(__t10, __t11); }());
    ([&]() { auto __t14 = ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent::Index; auto __t15 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_pushComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent>())->__ctor_CBox_PushableTemplate(hittableBox, ([&]() { auto __t16 = this; return ::System::Delegate<bool(::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType)>::Method((intptr_t)1099, __t16, [__t16](::Microsoft::Xna::Framework::Vector2 __a0, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType __a1) -> bool { return __t16->OnPush(__a0, __a1); }); }())))); this->AddComponent(__t14, __t15); }());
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

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyRaven::UpdateIdle() -> void {
    (this->_dirIndex = ((::ProjectZ::InGame::Map::MapManager::ObjLink->get_PosX() < this->EntityPosition->get_X()) ? 0 : 1));
    this->_animator->Play_s(::System::String::Concat(__S(1041), ::System::ToStr(this->_dirIndex)));
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyRaven::StartWaiting() -> void {
    this->_aiComponent->ChangeState(__S(708), false);
    (this->_damageField->IsActive = true);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyRaven::UpdateWaiting() -> void {
    (this->_dirIndex = ((::ProjectZ::InGame::Map::MapManager::ObjLink->get_PosX() < this->EntityPosition->get_X()) ? 0 : 1));
    this->_animator->Play_s(::System::String::Concat(__S(1041), ::System::ToStr(this->_dirIndex)));
    if (((::ProjectZ::InGame::Map::MapManager::ObjLink->get_Body()->BodyBox->Box).Intersects(this->_activationBox) || this->_startAttack))
    {
        this->_aiComponent->ChangeState(__S(970), false);
    }
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyRaven::UpdateFlyingSound() -> void {
    (this->_flapCounter += ::ProjectZ::Game1::DeltaTime);
    if (((this->_lives > 0) && (this->_flapCounter > 430.0f)))
    {
        ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(1127), true, 1.0f, 0.0f, false, 0.0f);
        (this->_flapCounter = 0.0f);
    }
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyRaven::UpdateStart() -> void {
    this->_animator->Play_s(::System::String::Concat(__S(1128), ::System::ToStr(this->_dirIndex)));
    this->EntityPosition->Set_Vector3(::Microsoft::Xna::Framework::Vector3(this->EntityPosition->get_X(), this->EntityPosition->get_Y(), (this->EntityPosition->Z + (0.5f * ::ProjectZ::Game1::TimeMultiplier))));
    if ((this->EntityPosition->Z >= 15.0f))
    {
        (this->EntityPosition->Z = 15.0f);
        this->_aiComponent->ChangeState(__S(885), false);
        (this->_dirRadius = ::System::Math::Atan2(static_cast<double>((::ProjectZ::InGame::Map::MapManager::ObjLink->get_PosY() - this->EntityPosition->get_Y())), static_cast<double>((::ProjectZ::InGame::Map::MapManager::ObjLink->get_PosX() - this->EntityPosition->get_X()))));
    }
    this->UpdateFlyingSound();
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyRaven::UpdateFlying() -> void {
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
    (this->_dirIndex = (((velocity).X < 0.0f) ? 0 : 1));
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

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyRaven::OnPush(::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType type) -> bool {
    if ((type == ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType::Impact))
    {
        (this->_body->Velocity = ::Microsoft::Xna::Framework::Vector3((direction * 2.5f), (this->_body->Velocity).Z));
    }
    return true;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyRaven::FadeOutDelete() -> void {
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

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyRaven::OnHit(::ProjectZ::InGame::GameObjects::Base::GameObject* gameObject, ::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::Things::HitType hitType, int32_t damage, bool pieceOfPower) -> ::ProjectZ::InGame::Things::Values_HitCollision {
    if ((hitType == ::ProjectZ::InGame::Things::HitType::MagicPowder))
    {
        return ::ProjectZ::InGame::Things::Values_HitCollision::None;
    }
    (this->_startAttack = true);
    ::ProjectZ::InGame::Things::Values_HitCollision hit = this->_damageState->OnHit(gameObject, direction, hitType, damage, pieceOfPower);
    if ((this->_damageState->CurrentLives <= 0))
    {
        (this->_damageField->IsActive = false);
        (this->_hitComponent->IsActive = false);
        (this->_pushComponent->IsActive = false);
    }
    return hit;
}

// ---- EnemyVireball.cs
auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyVireball::__ctor(::ProjectZ::InGame::Map::Map* map, ::Microsoft::Xna::Framework::Vector2 position, ::Microsoft::Xna::Framework::Vector2 velocity) -> ::ProjectZ::InGame::GameObjects::Enemies::EnemyVireball* {
    this->_liveTime = 2500.0;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->Tags = ::ProjectZ::InGame::Things::Values_GameObjectTag::Enemy);
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f((position).X, (position).Y, 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(-5, -5, 10, 10));
    (this->CanReset = false);
    (this->OnReset = ([&]() { auto __t1 = this; return ::System::Delegate<void()>::Method((intptr_t)1276, __t1, [__t1]() -> void { __t1->Reset(); }); }()));
    ::ProjectZ::InGame::GameObjects::Base::Animator* animator = ::ProjectZ::InGame::SaveLoad::AnimatorSaveLoad::LoadAnimator(__S(1321), false);
    animator->Play_s(__S(96));
    (this->_sprite = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_CPosition(this->EntityPosition));
    ::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent* animationComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent>())->__ctor(animator, this->_sprite, ::Microsoft::Xna::Framework::Vector2::get_Zero());
    (this->_body = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent* { auto __t2 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent>())->__ctor(this->EntityPosition, -5, -5, 10, 10, 8); (__t2->FieldRectangle = ::ProjectZ::Base::RectangleF::op_Implicit(map->GetField_f_f((position).X, (position).Y))); (__t2->FieldLocked = false); (__t2->IgnoresZ = true); (__t2->IgnoreHoles = true); (__t2->CollisionTypes = ::ProjectZ::InGame::Things::Values_CollisionTypes::None); return __t2; }()));
    (this->_body->VelocityTarget = velocity);
    (this->_damageCollider = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, -3.0f, -3.0f, 0.0f, 6.0f, 6.0f, 4.0f, false));
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* hittableBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, -4.0f, -4.0f, 0.0f, 8.0f, 8.0f, 8.0f, false);
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_body));
    ([&]() { auto __t3 = ::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent::Index; auto __t4 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_damageField = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent>())->__ctor(this->_damageCollider, ::ProjectZ::InGame::Things::HitType::Enemy, 2))); this->AddComponent(__t3, __t4); }());
    ([&]() { auto __t5 = ::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent::Index; auto __t6 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_hitComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent>())->__ctor(hittableBox, ([&]() { auto __t7 = this; return ::System::Delegate<::ProjectZ::InGame::Things::Values_HitCollision(::ProjectZ::InGame::GameObjects::Base::GameObject*, ::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::Things::HitType, int32_t, bool)>::Method((intptr_t)1277, __t7, [__t7](::ProjectZ::InGame::GameObjects::Base::GameObject* __a0, ::Microsoft::Xna::Framework::Vector2 __a1, ::ProjectZ::InGame::Things::HitType __a2, int32_t __a3, bool __a4) -> ::ProjectZ::InGame::Things::Values_HitCollision { return __t7->OnHit(__a0, __a1, __a2, __a3, __a4); }); }())))); this->AddComponent(__t5, __t6); }());
    ([&]() { auto __t8 = ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent::Index; auto __t9 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_pushComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent>())->__ctor_CBox_PushableTemplate(this->_body->BodyBox, ([&]() { auto __t10 = this; return ::System::Delegate<bool(::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType)>::Method((intptr_t)1278, __t10, [__t10](::Microsoft::Xna::Framework::Vector2 __a0, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType __a1) -> bool { return __t10->OnPush(__a0, __a1); }); }())))); this->AddComponent(__t8, __t9); }());
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent>())->__ctor_UpdateTemplate(([&]() { auto __t11 = this; return ::System::Delegate<void()>::Method((intptr_t)1279, __t11, [__t11]() -> void { __t11->Update(); }); }()))));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BaseAnimationComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(animationComponent));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DrawCSpriteComponent>())->__ctor(this->_sprite, ::ProjectZ::InGame::Things::Values::LayerTop)));
    this->Map->Objects->RegisterAlwaysAnimateObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyVireball::Reset() -> void {
    (this->_sprite->IsVisible = false);
    (this->_damageField->IsActive = false);
    this->Map->Objects->DeleteObjects->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyVireball::Update() -> void {
    (this->_liveTime -= static_cast<double>(::ProjectZ::Game1::DeltaTime));
    if ((this->_liveTime <= 100.0))
    {
        (this->_sprite->Color = (::Microsoft::Xna::Framework::Color::get_White() * (static_cast<float>(this->_liveTime) / 100.0f)));
    }
    if ((this->_liveTime < 0.0))
    {
        this->Delete();
    }
    if (this->_reflected)
    {
        ::ProjectZ::InGame::Things::Values_HitCollision collision = this->Map->Objects->Hit_GameObject_Vector2_Box_HitType_i_b_b(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(::ProjectZ::InGame::Map::MapManager::ObjLink), this->EntityPosition->get_Position(), this->_damageCollider->Box, ::ProjectZ::InGame::Things::HitType::Bow, 2, false, false);
        if (((collision & ::ProjectZ::InGame::Things::Values_HitCollision::Enemy) != static_cast<::ProjectZ::InGame::Things::Values_HitCollision>(0)))
        {
            this->Map->Objects->DeleteObjects->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
        }
    }
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyVireball::OnHit(::ProjectZ::InGame::GameObjects::Base::GameObject* originObject, ::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::Things::HitType hitType, int32_t damage, bool pieceOfPower) -> ::ProjectZ::InGame::Things::Values_HitCollision {
    this->OnDeath(true);
    return ::ProjectZ::InGame::Things::Values_HitCollision::Enemy;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyVireball::OnPush(::Microsoft::Xna::Framework::Vector2 vecDirection, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType type) -> bool {
    if ((type == ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType::Impact))
    {
        if ((!this->_reflected))
        {
            int32_t direction = (::ProjectZ::InGame::GameObjects::Base::AnimationHelper::GetDirection(vecDirection, 3.926991f) + 2);
            if (::ProjectZ::InGame::Map::MapManager::ObjLink->Reflected(direction, static_cast<::System::Array<bool>*>(nullptr)))
            {
                this->Reflect(vecDirection);
                return false;
            }
            else
            {
                this->OnDeath(false);
            }
        }
    }
    return true;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyVireball::Reflect(::Microsoft::Xna::Framework::Vector2 shieldDirection) -> void {
    ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(1023), true, 1.0f, 0.0f, false, 0.0f);
    (this->_reflected = true);
    (this->_hitComponent->IsActive = false);
    (this->_damageField->IsActive = false);
    (this->_pushComponent->IsActive = false);
    (this->_liveTime = 2250.0);
    (shieldDirection).Normalize();
    ::Microsoft::Xna::Framework::Vector2 incoming = this->_body->VelocityTarget;
    ::Microsoft::Xna::Framework::Vector2 reflected = ((incoming - ((2.0f * ::Microsoft::Xna::Framework::Vector2::Dot(incoming, shieldDirection)) * shieldDirection)) * 1.75f);
    (this->_body->VelocityTarget = reflected);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyVireball::OnDeath(bool playSound) -> void {
    if (playSound)
    {
        ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(682), true, 1.0f, 0.0f, false, 0.0f);
    }
    ::ProjectZ::InGame::GameObjects::Effects::ObjAnimator* splashAnimator = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Effects::ObjAnimator>())->__ctor_Map_i_i_i_i_i_s_s_b(this->Map, 0, 0, 0, 0, ::ProjectZ::InGame::Things::Values::LayerTop, __S(688), __S(196), true);
    splashAnimator->EntityPosition->Set_Vector2((this->EntityPosition->get_Position() - ::Microsoft::Xna::Framework::Vector2(8.0f, 8.0f)));
    this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(splashAnimator));
    this->Delete();
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyVireball::Delete() -> void {
    this->Map->Objects->DeleteObjects->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
}

// ---- MBossDesertLanmolaSand.cs
auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossDesertLanmolaSand::__ctor(::ProjectZ::InGame::Map::Map* map, ::Microsoft::Xna::Framework::Vector2 position, bool mirrorH) -> ::ProjectZ::InGame::GameObjects::MidBoss::MBossDesertLanmolaSand* {
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f((position).X, (position).Y, 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(-8, -16, 16, 16));
    (this->CanReset = true);
    (this->OnReset = ([&]() { auto __t1 = this; return ::System::Delegate<void()>::Method((intptr_t)1771, __t1, [__t1]() -> void { __t1->Reset_0(); }); }()));
    (this->_animator = ::ProjectZ::InGame::SaveLoad::AnimatorSaveLoad::LoadAnimator(__S(2389), false));
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite* sprite = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_CPosition(this->EntityPosition);
    ::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent* animationComponent = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent* { auto __t2 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent>())->__ctor(this->_animator, sprite, ::Microsoft::Xna::Framework::Vector2(0.0f, 0.0f)); __t2->set_MirroredH(mirrorH); return __t2; }());
    this->_animator->Play_s(__S(2397));
    (this->_velocity = ::Microsoft::Xna::Framework::Vector3(-0.55f, 0.0f, 1.125f));
    if (mirrorH)
    {
        ((this->_velocity).X = (-(this->_velocity).X));
    }
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BaseAnimationComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(animationComponent));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent>())->__ctor_UpdateTemplate(([&]() { auto __t3 = this; return ::System::Delegate<void()>::Method((intptr_t)1772, __t3, [__t3]() -> void { __t3->Update(); }); }()))));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DrawCSpriteComponent>())->__ctor(sprite, ::ProjectZ::InGame::Things::Values::LayerPlayer)));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossDesertLanmolaSand::Reset_0() -> void {
    this->Map->Objects->DeleteObjects->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossDesertLanmolaSand::Update() -> void {
    this->EntityPosition->Set_Vector2((this->EntityPosition->get_Position() + (::Microsoft::Xna::Framework::Vector2((this->_velocity).X, (this->_velocity).Y) * ::ProjectZ::Game1::TimeMultiplier)));
    (this->EntityPosition->Z += ((this->_velocity).Z * ::ProjectZ::Game1::TimeMultiplier));
    ((this->_velocity).Z -= (::ProjectZ::Game1::TimeMultiplier * 0.1f));
    if ((this->EntityPosition->Z < 0.0f))
    {
        this->Map->Objects->DeleteObjects->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
        return;
    }
    if (((this->_velocity).Z < 0.0f))
    {
        this->_animator->Play_s(__S(2398));
    }
}

// ---- MBossHinox.cs
auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossHinox::__ctor_0() -> ::ProjectZ::InGame::GameObjects::MidBoss::MBossHinox* {
    this->_lives = ::ProjectZ::InGame::GameObjects::EnemyLives::Hinox;
    this->hinox_1_red = 248;
    this->hinox_1_grn = 120;
    this->hinox_1_blu = 8;
    this->hinox_2_red = 248;
    this->hinox_2_grn = 8;
    this->hinox_2_blu = 40;
    this->hinox_3_red = 24;
    this->hinox_3_grn = 128;
    this->hinox_3_blu = 248;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_s(__S(2442));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossHinox::__ctor_Map_i_i_s_i(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY, ::System::String* saveKey, int32_t color) -> ::ProjectZ::InGame::GameObjects::MidBoss::MBossHinox* {
    this->_lives = ::ProjectZ::InGame::GameObjects::EnemyLives::Hinox;
    this->hinox_1_red = 248;
    this->hinox_1_grn = 120;
    this->hinox_1_blu = 8;
    this->hinox_2_red = 248;
    this->hinox_2_grn = 8;
    this->hinox_2_blu = 40;
    this->hinox_3_red = 24;
    this->hinox_3_grn = 128;
    this->hinox_3_blu = 248;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    ::System::String* modFile = ::System::IO::Path::Combine(::ProjectZ::InGame::Things::Values::get_PathLAHDMods(), __S(2443));
    ::ProjectZ::InGame::Things::ModFile::Parse(modFile, static_cast<::System::Object*>(this));
    (this->_colors = ::System::Array<::Microsoft::Xna::Framework::Color>::Of({::Microsoft::Xna::Framework::Color(this->hinox_1_red, this->hinox_1_grn, this->hinox_1_blu), ::Microsoft::Xna::Framework::Color(this->hinox_2_red, this->hinox_2_grn, this->hinox_2_blu), ::Microsoft::Xna::Framework::Color(this->hinox_3_red, this->hinox_3_grn, this->hinox_3_blu)}));
    if (((!::System::String::IsNullOrEmpty(saveKey)) && ::System::String::op_Equality(::ProjectZ::Game1::GameManager->SaveManager->GetString_s(saveKey), __S(73))))
    {
        (this->IsDead = true);
        return this;
    }
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>((posX + 16)), static_cast<float>((posY + 32)), 0.0f));
    (this->ResetPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>((posX + 16)), static_cast<float>((posY + 32)), 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(-16, -32, 32, 32));
    (this->CanReset = false);
    if ((static_cast<::System::Object*>(map) != static_cast<::System::Object*>(nullptr)))
    {
        (this->_fieldRectangle = map->GetField_i_i(posX, posY));
    }
    (this->_saveKey = saveKey);
    (this->_animator = ::ProjectZ::InGame::SaveLoad::AnimatorSaveLoad::LoadAnimator(__S(2444), false));
    this->_animator->Play_s(__S(890));
    (color = ::Microsoft::Xna::Framework::MathHelper::Clamp(color, 0, (this->_colors->get_Length() - 1)));
    (this->_sprite = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite* { auto __t1 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_CPosition(this->EntityPosition); (__t1->SpriteShader = ::ProjectZ::InGame::Graphics::Resources::ColorShader); (__t1->Color = this->_colors->at(color)); return __t1; }()));
    ::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent* animationComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent>())->__ctor(this->_animator, this->_sprite, ::Microsoft::Xna::Framework::Vector2::get_Zero());
    (this->_body = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent* { auto __t2 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent>())->__ctor(this->EntityPosition, -14, -20, 28, 20, 8); (__t2->IgnoreHoles = true); (__t2->FieldRectangle = ::ProjectZ::Base::RectangleF::op_Implicit(this->Map->GetField_i_i(posX, posY))); return __t2; }()));
    (this->_aiComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AiComponent>())->__ctor());
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateIdle = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0();
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateWait = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t3 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0(); (__t3->Init = ([&]() { auto __t4 = this; return ::System::Delegate<void()>::Method((intptr_t)1852, __t4, [__t4]() -> void { __t4->InitWait(); }); }())); return __t3; }());
    stateWait->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerRandomTime>())->__ctor(([&]() { auto __t5 = this; return ::System::Delegate<void()>::Method((intptr_t)1853, __t5, [__t5]() -> void { __t5->WalkOrRun(); }); }()), 1000, 1500)));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateWalk = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t6 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0(); (__t6->Init = ([&]() { auto __t7 = this; return ::System::Delegate<void()>::Method((intptr_t)1854, __t7, [__t7]() -> void { __t7->InitWalking(); }); }())); return __t6; }());
    stateWalk->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerRandomTime>())->__ctor(([&]() { auto __t8 = this; return ::System::Delegate<void()>::Method((intptr_t)1855, __t8, [__t8]() -> void { __t8->EndWalking(); }); }()), 750, 1250)));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* statePreRun = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t10 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t9 = this; return ::System::Delegate<void()>::Method((intptr_t)1856, __t9, [__t9]() -> void { __t9->UpdatePreRun(); }); }())); (__t10->Init = ([&]() { auto __t11 = this; return ::System::Delegate<void()>::Method((intptr_t)1857, __t11, [__t11]() -> void { __t11->InitPreRun(); }); }())); return __t10; }());
    statePreRun->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown>())->__ctor(750, static_cast<::System::Delegate<void(double)>*>(nullptr), ::System::Delegate<void()>::New({static_cast<::System::Object*>(this)}, [=, this]() -> void
        {
            this->_aiComponent->ChangeState(__S(196), false);
            return;
        }), true)));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateRun = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t13 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t12 = this; return ::System::Delegate<void()>::Method((intptr_t)1858, __t12, [__t12]() -> void { __t12->UpdateRunning(); }); }())); (__t13->Init = ([&]() { auto __t14 = this; return ::System::Delegate<void()>::Method((intptr_t)1859, __t14, [__t14]() -> void { __t14->InitRun(); }); }())); return __t13; }());
    stateRun->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerRandomTime>())->__ctor(([&]() { auto __t15 = this; return ::System::Delegate<void()>::Method((intptr_t)1860, __t15, [__t15]() -> void { __t15->EndRun(); }); }()), 500, 750)));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateThrowLink = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0();
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateThrowBomb = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t16 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0(); (__t16->Init = ([&]() { auto __t17 = this; return ::System::Delegate<void()>::Method((intptr_t)1861, __t17, [__t17]() -> void { __t17->InitThrowBomb(); }); }())); return __t16; }());
    stateThrowBomb->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown>())->__ctor(250, static_cast<::System::Delegate<void(double)>*>(nullptr), ([&]() { auto __t18 = this; return ::System::Delegate<void()>::Method((intptr_t)1862, __t18, [__t18]() -> void { __t18->ThrowBomb(); }); }()), true)));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateThrownBomb = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t19 = this; return ::System::Delegate<void()>::Method((intptr_t)1863, __t19, [__t19]() -> void { __t19->UpdateThrownBomb(); }); }()));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateGrab = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t20 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0(); (__t20->Init = ([&]() { auto __t21 = this; return ::System::Delegate<void()>::Method((intptr_t)1864, __t21, [__t21]() -> void { __t21->InitGrab(); }); }())); return __t20; }());
    stateGrab->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown>())->__ctor(300, ([&]() { auto __t22 = this; return ::System::Delegate<void(double)>::Method((intptr_t)1865, __t22, [__t22](double __a0) -> void { __t22->GrabTick(__a0); }); }()), ::System::Delegate<void()>::New({static_cast<::System::Object*>(this)}, [=, this]() -> void
        {
            this->_aiComponent->ChangeState(__S(922), false);
            return;
        }), true)));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateGrabbed = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0();
    stateGrabbed->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown>())->__ctor(500, static_cast<::System::Delegate<void(double)>*>(nullptr), ::System::Delegate<void()>::New({static_cast<::System::Object*>(this)}, [=, this]() -> void
        {
            this->_aiComponent->ChangeState(__S(1235), false);
            return;
        }), true)));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateThrow = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t23 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0(); (__t23->Init = ([&]() { auto __t24 = this; return ::System::Delegate<void()>::Method((intptr_t)1866, __t24, [__t24]() -> void { __t24->InitThrow(); }); }())); return __t23; }());
    stateThrow->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown>())->__ctor(600, static_cast<::System::Delegate<void(double)>*>(nullptr), ::System::Delegate<void()>::New({static_cast<::System::Object*>(this)}, [=, this]() -> void
        {
            this->_aiComponent->ChangeState(__S(232), false);
            return;
        }), true)));
    this->_aiComponent->States->Add(__S(96), stateIdle);
    this->_aiComponent->States->Add(__S(1018), stateWait);
    this->_aiComponent->States->Add(__S(232), stateWalk);
    this->_aiComponent->States->Add(__S(2445), statePreRun);
    this->_aiComponent->States->Add(__S(196), stateRun);
    this->_aiComponent->States->Add(__S(2446), stateThrowLink);
    this->_aiComponent->States->Add(__S(2447), stateThrowBomb);
    this->_aiComponent->States->Add(__S(2448), stateThrownBomb);
    this->_aiComponent->States->Add(__S(2449), stateGrab);
    this->_aiComponent->States->Add(__S(922), stateGrabbed);
    this->_aiComponent->States->Add(__S(1235), stateThrow);
    (this->_aiDamageState = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiDamageState* { auto __t25 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiDamageState>())->__ctor(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this), this->_body, this->_aiComponent, this->_sprite, this->_lives, 0, true, false, 396); (__t25->BossHitSound = true); return __t25; }()));
    this->_aiDamageState->AddBossDamageState(([&]() { auto __t26 = this; return ::System::Delegate<void()>::Method((intptr_t)1867, __t26, [__t26]() -> void { __t26->OnDeath(); }); }()));
    this->_aiComponent->ChangeState(__S(96), false);
    (this->_grabBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, -20.0f, -20.0f, 0.0f, 40.0f, 24.0f, 8.0f, false));
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* damageCollider = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, -14.0f, -24.0f, 0.0f, 28.0f, 24.0f, 8.0f, false);
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* hittableBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, -14.0f, -28.0f, 0.0f, 28.0f, 28.0f, 8.0f, false);
    ([&]() { auto __t27 = ::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent::Index; auto __t28 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_damageField = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent>())->__ctor(damageCollider, ::ProjectZ::InGame::Things::HitType::Enemy, 4))); this->AddComponent(__t27, __t28); }());
    ([&]() { auto __t29 = ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent::Index; auto __t30 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_pushComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent>())->__ctor_CBox_PushableTemplate(this->_body->BodyBox, ([&]() { auto __t31 = this; return ::System::Delegate<bool(::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType)>::Method((intptr_t)1868, __t31, [__t31](::Microsoft::Xna::Framework::Vector2 __a0, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType __a1) -> bool { return __t31->OnPush(__a0, __a1); }); }())))); this->AddComponent(__t29, __t30); }());
    ([&]() { auto __t32 = ::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent::Index; auto __t33 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_hitComponent = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent* { auto __t35 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent>())->__ctor(hittableBox, ([&]() { auto __t34 = this; return ::System::Delegate<::ProjectZ::InGame::Things::Values_HitCollision(::ProjectZ::InGame::GameObjects::Base::GameObject*, ::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::Things::HitType, int32_t, bool)>::Method((intptr_t)1869, __t34, [__t34](::ProjectZ::InGame::GameObjects::Base::GameObject* __a0, ::Microsoft::Xna::Framework::Vector2 __a1, ::ProjectZ::InGame::Things::HitType __a2, int32_t __a3, bool __a4) -> ::ProjectZ::InGame::Things::Values_HitCollision { return __t34->OnHit(__a0, __a1, __a2, __a3, __a4); }); }())); (__t35->IsActive = false); (__t35->ArrowMultiplier = true); (__t35->BombMultiplier = true); (__t35->MagicRodMultiplier = true); return __t35; }()))); this->AddComponent(__t32, __t33); }());
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::AiComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_aiComponent));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_body));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BaseAnimationComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(animationComponent));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawComponent>())->__ctor_BodyComponent_CSprite_i(this->_body, this->_sprite, ::ProjectZ::InGame::Things::Values::LayerPlayer)));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawShadowComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DrawShadowCSpriteComponent>())->__ctor(this->_sprite)));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent>())->__ctor_UpdateTemplate(([&]() { auto __t36 = this; return ::System::Delegate<void()>::Method((intptr_t)1870, __t36, [__t36]() -> void { __t36->Update(); }); }()))));
    (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Things::ObjSpriteShadow>())->__ctor_Map_GameObject_i_s(map, static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this), ::ProjectZ::InGame::Things::Values::LayerPlayer, __S(839));
    this->Map->Objects->RegisterAlwaysAnimateObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossHinox::Update() -> void {
    if (this->_isDying)
    {
        return;
    }
    if (((!this->_initialized) && this->get__playerInField()))
    {
        if ((::ProjectZ::Game1::AudioManager->GetCurrentMusic() != 79))
        {
            ::ProjectZ::Game1::AudioManager->SetMusicFadeTransition(79, 2, 350.0f);
        }
        this->_aiComponent->ChangeState(__S(232), false);
        (this->_hitComponent->IsActive = true);
        (this->_initialized = true);
    }
    else
    {
        if ((this->_initialized && (!this->get__playerInField())))
        {
            ::ProjectZ::Game1::AudioManager->SetMusicFadeTransition(-1, 2, 350.0f);
            this->_animator->Play_s(__S(890));
            (this->_animator->SpeedMultiplier = 1.0f);
            this->_aiComponent->ChangeState(__S(96), false);
            (this->_aiDamageState->CurrentLives = this->_lives);
            (this->_body->VelocityTarget = ::Microsoft::Xna::Framework::Vector2::get_Zero());
            (this->_hitComponent->IsActive = false);
            (this->_initialized = false);
            if ((!::ProjectZ::InGame::Map::Camera::get_ClassicMode()))
            {
                ::ProjectZ::InGame::GameObjects::Effects::ObjAnimator* anim = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Effects::ObjAnimator>())->__ctor_Map_i_i_i_s_s_b(this->Map, static_cast<int32_t>(this->EntityPosition->get_X()), (static_cast<int32_t>(this->EntityPosition->get_Y()) - 16), ::ProjectZ::InGame::Things::Values::LayerTop, __S(195), __S(196), true);
                this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(anim));
                (anim->Animator->SpeedMultiplier = 1.75f);
                ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(1080), true, 1.0f, 0.0f, false, 0.0f);
                (this->_resetTimer = 200.0f);
                (this->_sprite->IsVisible = false);
            }
            else
            {
                this->EntityPosition->Set_CPosition(this->ResetPosition);
            }
        }
    }
    if ((this->_resetTimer > 0.0f))
    {
        (this->_resetTimer -= ::ProjectZ::Game1::DeltaTime);
        if ((this->_resetTimer <= 0.0f))
        {
            (this->_resetTimer = 0.0f);
            (this->_sprite->IsVisible = true);
            this->EntityPosition->Set_CPosition(this->ResetPosition);
        }
    }
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossHinox::InitGrab() -> void {
    ::ProjectZ::InGame::Map::MapManager::ObjLink->Stun(2000, false);
    ::ProjectZ::InGame::Map::MapManager::ObjLink->StartGrab();
    ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(947), true, 1.0f, 0.0f, false, 0.0f);
    (this->_body->VelocityTarget = ::Microsoft::Xna::Framework::Vector2::get_Zero());
    (this->_damageField->IsActive = false);
    if ((::ProjectZ::InGame::Map::MapManager::ObjLink->get_PosX() < this->EntityPosition->get_X()))
    {
        (this->_grabDirection = 1);
    }
    else
    {
        (this->_grabDirection = -1);
    }
    this->_animator->Pause();
    this->_animator->SetFrame(((this->_grabDirection == 1) ? 0 : 1));
    (this->_grabStartPosition = ::ProjectZ::InGame::Map::MapManager::ObjLink->EntityPosition->ToVector3());
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossHinox::GrabTick(double counter) -> void {
    float percentage = (1.0f - static_cast<float>((counter / 300.0)));
    ::Microsoft::Xna::Framework::Vector3 grabEndPosition = ::Microsoft::Xna::Framework::Vector3((this->EntityPosition->get_X() + static_cast<float>((16 * this->_grabDirection))), (this->EntityPosition->get_Y() + 1.0f), 26.0f);
    ::Microsoft::Xna::Framework::Vector3 newPosition = ::Microsoft::Xna::Framework::Vector3::Lerp(this->_grabStartPosition, grabEndPosition, percentage);
    ::ProjectZ::InGame::Map::MapManager::ObjLink->EntityPosition->Set_Vector3(newPosition);
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossHinox::InitThrow() -> void {
    ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(1040), true, 1.0f, 0.0f, false, 0.0f);
    ::Microsoft::Xna::Framework::Vector3 grabEndPosition = ::Microsoft::Xna::Framework::Vector3((this->EntityPosition->get_X() + static_cast<float>((16 * this->_grabDirection))), this->EntityPosition->get_Y(), 25.0f);
    ::ProjectZ::InGame::Map::MapManager::ObjLink->EntityPosition->Set_Vector3(grabEndPosition);
    ::ProjectZ::InGame::Map::MapManager::ObjLink->EndGrab();
    ::ProjectZ::InGame::Map::MapManager::ObjLink->StartThrow(::Microsoft::Xna::Framework::Vector3((-4.5f * static_cast<float>(this->_grabDirection)), 2.5f, 0.0f));
    ::ProjectZ::Game1::GameManager->InflictDamage(4);
    (this->_damageField->IsActive = true);
    this->_animator->SetFrame(((this->_grabDirection == 1) ? 1 : 0));
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossHinox::ContinueAnimation() -> void {
    this->_animator->Continue();
    (this->_animator->SpeedMultiplier = 1.0f);
    this->_animator->ResetFrameCounter();
    this->_animator->SetFrame(((this->_animator->get_CurrentFrameIndex() + 1) % this->_animator->get_CurrentAnimation()->Frames->get_Length()));
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossHinox::InitWait() -> void {
    this->_animator->Pause();
    (this->_body->VelocityTarget = ::Microsoft::Xna::Framework::Vector2::get_Zero());
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossHinox::WalkOrRun() -> void {
    int32_t random = ::ProjectZ::Game1::RandomNumber->Next(0, 2);
    this->_aiComponent->ChangeState(((random == 0) ? __S(2445) : __S(232)), false);
    this->_animator->Play_s(__S(890));
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossHinox::InitWalking() -> void {
    this->ContinueAnimation();
    int32_t direction = ::ProjectZ::Game1::RandomNumber->Next(0, 4);
    (this->_body->VelocityTarget = (::ProjectZ::InGame::GameObjects::Base::AnimationHelper::DirectionOffset->at(direction) * 0.5f));
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossHinox::EndWalking() -> void {
    this->_aiComponent->ChangeState(__S(1018), false);
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossHinox::InitPreRun() -> void {
    this->_animator->Continue();
    (this->_animator->SpeedMultiplier = 2.0f);
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossHinox::UpdatePreRun() -> void {
    ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(841), false, 1.0f, 0.0f, false, 0.0f);
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossHinox::InitRun() -> void {
    ::Microsoft::Xna::Framework::Vector2 direction = (::ProjectZ::InGame::Map::MapManager::ObjLink->get_Position() - this->EntityPosition->get_Position());
    if ((direction != ::Microsoft::Xna::Framework::Vector2::get_Zero()))
    {
        (direction).Normalize();
    }
    (this->_body->VelocityTarget = (direction * 1.5f));
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossHinox::UpdateRunning() -> void {
    if (((::ProjectZ::Game1::GameManager->CurrentHealth > 0) && ((this->_grabBox->Box).Rectangle()).Intersects(::ProjectZ::InGame::Map::MapManager::ObjLink->get_BodyRectangle())))
    {
        this->_aiComponent->ChangeState(__S(2449), false);
    }
    (this->_runParticleCount -= ::ProjectZ::Game1::DeltaTime);
    if ((this->_runParticleCount <= 0.0f))
    {
        (this->_runParticleCount = 133.0f);
        ::ProjectZ::InGame::GameObjects::Effects::ObjAnimator* animator = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Effects::ObjAnimator>())->__ctor_Map_i_i_i_i_i_s_s_b(this->Map, static_cast<int32_t>(this->EntityPosition->get_X()), static_cast<int32_t>((this->EntityPosition->get_Y() + 1.0f)), 0, (-1 - static_cast<int32_t>(this->EntityPosition->Z)), ::ProjectZ::InGame::Things::Values::LayerPlayer, __S(2450), __S(752), true);
        this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(animator));
    }
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossHinox::EndRun() -> void {
    this->_aiComponent->ChangeState(__S(1018), false);
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossHinox::InitThrowBomb() -> void {
    this->_animator->Pause();
    (this->_body->VelocityTarget = ::Microsoft::Xna::Framework::Vector2::get_Zero());
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossHinox::ThrowBomb() -> void {
    int32_t handOffset = ((this->_animator->get_CurrentFrameIndex() == 0) ? 8 : -8);
    ::Microsoft::Xna::Framework::Vector2 spawnPosition = ::Microsoft::Xna::Framework::Vector2((this->EntityPosition->get_X() + static_cast<float>(handOffset)), this->EntityPosition->get_Y());
    ::Microsoft::Xna::Framework::Vector2 throwDirection = (::ProjectZ::InGame::Map::MapManager::ObjLink->get_Position() - spawnPosition);
    float maxRange = 48.0f;
    float mult = 1.5f;
    if (((throwDirection).Length() > maxRange))
    {
        (throwDirection).Normalize();
        (throwDirection *= mult);
    }
    else
    {
        (throwDirection = ((throwDirection / maxRange) * mult));
    }
    ::ProjectZ::InGame::GameObjects::Things::ObjBomb* bomb = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Things::ObjBomb>())->__ctor(this->Map, 0.0f, 0.0f, false, true, 1200, 2.75f);
    bomb->EntityPosition->Set_Vector3(::Microsoft::Xna::Framework::Vector3((spawnPosition).X, (spawnPosition).Y, 20.0f));
    (bomb->Body->Velocity = ::Microsoft::Xna::Framework::Vector3((throwDirection).X, (throwDirection).Y, 1.0f));
    (bomb->Body->Gravity = -0.2f);
    (bomb->Body->Bounciness = 0.25f);
    (bomb->Body->DragAir = 1.0f);
    this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(bomb));
    (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Things::ObjSpriteShadow>())->__ctor_Map_GameObject_i_s(this->Map, static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(bomb), ::ProjectZ::InGame::Things::Values::LayerPlayer, __S(924));
    ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(1040), true, 1.0f, 0.0f, false, 0.0f);
    this->_animator->Play_s(::System::String::Concat(__S(899), ::System::ToStr(this->_animator->get_CurrentFrameIndex())));
    this->_aiComponent->ChangeState(__S(2448), false);
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossHinox::UpdateThrownBomb() -> void {
    if ((!this->_animator->IsPlaying))
    {
        this->WalkOrRun();
    }
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossHinox::OnDeath() -> void {
    if ((!::System::String::IsNullOrEmpty(this->_saveKey)))
    {
        ::ProjectZ::Game1::GameManager->SaveManager->SetString(this->_saveKey, __S(73));
    }
    ::ProjectZ::Game1::AudioManager->SetMusicFadeTransition(-1, 2, 350.0f);
    ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(717), true, 1.0f, 0.0f, false, 0.0f);
    ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(197), true, 1.0f, 0.0f, false, 0.0f);
    this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Dungeon::ObjDungeonFairy>())->__ctor_Map_i_i_i_s(this->Map, static_cast<int32_t>(this->EntityPosition->get_X()), static_cast<int32_t>(this->EntityPosition->get_Y()), 8, static_cast<::System::String*>(nullptr))));
    this->Map->Objects->DeleteObjects->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossHinox::OnPush(::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType type) -> bool {
    if ((type == ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType::Impact))
    {
        (this->_body->Velocity = ::Microsoft::Xna::Framework::Vector3((direction).X, (direction).Y, (this->_body->Velocity).Z));
    }
    return true;
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossHinox::OnHit(::ProjectZ::InGame::GameObjects::Base::GameObject* gameObject, ::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::Things::HitType hitType, int32_t damage, bool pieceOfPower) -> ::ProjectZ::InGame::Things::Values_HitCollision {
    if (::System::String::op_Equality(this->_aiComponent->CurrentStateId, __S(96)))
    {
        return ::ProjectZ::InGame::Things::Values_HitCollision::None;
    }
    if (::System::String::op_Equality(this->_aiComponent->CurrentStateId, __S(2447)))
    {
        this->ThrowBomb();
    }
    if (((!this->_aiDamageState->IsInDamageState()) && !::System::String::op_Equality(this->_aiComponent->CurrentStateId, __S(681))))
    {
        this->_aiComponent->ChangeState(__S(2447), false);
    }
    ::ProjectZ::InGame::Things::Values_HitCollision hitCollision = this->_aiDamageState->OnHit(gameObject, direction, hitType, damage, pieceOfPower);
    if ((this->_aiDamageState->CurrentLives <= 0))
    {
        (this->_isDying = true);
        (this->_damageField->IsActive = false);
        (this->_hitComponent->IsActive = false);
        (this->_pushComponent->IsActive = false);
        this->_animator->Stop();
        (this->_body->VelocityTarget = ::Microsoft::Xna::Framework::Vector2::get_Zero());
        ::ProjectZ::InGame::Map::MapManager::ObjLink->EndGrab();
    }
    return hitCollision;
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossHinox::get__playerInField() -> bool {
    return (this->_fieldRectangle).Contains(::ProjectZ::InGame::Map::MapManager::ObjLink->get_CenterPosition());
}

// ---- ObjManbo.cs
auto ::ProjectZ::InGame::GameObjects::NPCs::ObjManbo::__ctor_0() -> ::ProjectZ::InGame::GameObjects::NPCs::ObjManbo* {
    this->_fishAnimationDirection = -1;
    this->_songKeyframes = ::System::Array<::ProjectZ::InGame::GameObjects::NPCs::ObjManbo_AnimationKeyframe>::Of({::ProjectZ::InGame::GameObjects::NPCs::ObjManbo_AnimationKeyframe(0.0f, 0), ::ProjectZ::InGame::GameObjects::NPCs::ObjManbo_AnimationKeyframe(2.65f, 1), ::ProjectZ::InGame::GameObjects::NPCs::ObjManbo_AnimationKeyframe(3.35f, 2), ::ProjectZ::InGame::GameObjects::NPCs::ObjManbo_AnimationKeyframe(4.05f, 1), ::ProjectZ::InGame::GameObjects::NPCs::ObjManbo_AnimationKeyframe(4.55f, 0), ::ProjectZ::InGame::GameObjects::NPCs::ObjManbo_AnimationKeyframe(8.0f, 3), ::ProjectZ::InGame::GameObjects::NPCs::ObjManbo_AnimationKeyframe(13.35f, 3), ::ProjectZ::InGame::GameObjects::NPCs::ObjManbo_AnimationKeyframe(18.75f, 3), ::ProjectZ::InGame::GameObjects::NPCs::ObjManbo_AnimationKeyframe(22.75f, 3), ::ProjectZ::InGame::GameObjects::NPCs::ObjManbo_AnimationKeyframe(24.55f, 2), ::ProjectZ::InGame::GameObjects::NPCs::ObjManbo_AnimationKeyframe(25.25f, 1)});
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_s(__S(2185));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjManbo::__ctor_Map_i_i_s(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY, ::System::String* saveKey) -> ::ProjectZ::InGame::GameObjects::NPCs::ObjManbo* {
    this->_fishAnimationDirection = -1;
    this->_songKeyframes = ::System::Array<::ProjectZ::InGame::GameObjects::NPCs::ObjManbo_AnimationKeyframe>::Of({::ProjectZ::InGame::GameObjects::NPCs::ObjManbo_AnimationKeyframe(0.0f, 0), ::ProjectZ::InGame::GameObjects::NPCs::ObjManbo_AnimationKeyframe(2.65f, 1), ::ProjectZ::InGame::GameObjects::NPCs::ObjManbo_AnimationKeyframe(3.35f, 2), ::ProjectZ::InGame::GameObjects::NPCs::ObjManbo_AnimationKeyframe(4.05f, 1), ::ProjectZ::InGame::GameObjects::NPCs::ObjManbo_AnimationKeyframe(4.55f, 0), ::ProjectZ::InGame::GameObjects::NPCs::ObjManbo_AnimationKeyframe(8.0f, 3), ::ProjectZ::InGame::GameObjects::NPCs::ObjManbo_AnimationKeyframe(13.35f, 3), ::ProjectZ::InGame::GameObjects::NPCs::ObjManbo_AnimationKeyframe(18.75f, 3), ::ProjectZ::InGame::GameObjects::NPCs::ObjManbo_AnimationKeyframe(22.75f, 3), ::ProjectZ::InGame::GameObjects::NPCs::ObjManbo_AnimationKeyframe(24.55f, 2), ::ProjectZ::InGame::GameObjects::NPCs::ObjManbo_AnimationKeyframe(25.25f, 1)});
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>(posX), static_cast<float>(posY), 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(0, 0, 32, 48));
    (this->_startPosition = ::Microsoft::Xna::Framework::Vector2(static_cast<float>(posX), static_cast<float>(posY)));
    (this->_spriteTextbox = ::ProjectZ::InGame::Graphics::Resources::GetSprite(__S(2671)));
    (this->_animator = ::ProjectZ::InGame::SaveLoad::AnimatorSaveLoad::LoadAnimator(__S(2672), false));
    (this->_animatorEye = ::ProjectZ::InGame::SaveLoad::AnimatorSaveLoad::LoadAnimator(__S(2672), false));
    (this->_animatorMouth = ::ProjectZ::InGame::SaveLoad::AnimatorSaveLoad::LoadAnimator(__S(2672), false));
    this->_animator->Play_s(__S(2673));
    this->_animatorEye->Play_s(__S(769));
    this->_animatorMouth->Play_s(__S(2674));
    (this->_body = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent* { auto __t1 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent>())->__ctor(this->EntityPosition, 0, 12, 32, 24, 8); (__t1->IgnoresZ = true); return __t1; }()));
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* interactBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_f_f_f_f_f_f(static_cast<float>(posX), static_cast<float>(posY), 0.0f, 32.0f, 48.0f, 8.0f);
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::InteractComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::InteractComponent>())->__ctor(interactBox, ([&]() { auto __t2 = this; return ::System::Delegate<bool()>::Method((intptr_t)2148, __t2, [__t2]() -> bool { return __t2->OnInteract(); }); }()))));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_body));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::CollisionComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyCollisionComponent>())->__ctor(this->_body, ::ProjectZ::InGame::Things::Values_CollisionTypes::Normal)));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::KeyChangeListenerComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::KeyChangeListenerComponent>())->__ctor_KeyChangeTemplate(([&]() { auto __t3 = this; return ::System::Delegate<void()>::Method((intptr_t)2149, __t3, [__t3]() -> void { __t3->OnKeyChange(); }); }()))));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent>())->__ctor_UpdateTemplate(([&]() { auto __t4 = this; return ::System::Delegate<void()>::Method((intptr_t)2150, __t4, [__t4]() -> void { __t4->Update(); }); }()))));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent>())->__ctor_DrawTemplate_i_CPosition(([&]() { auto __t5 = this; return ::System::Delegate<void(::Microsoft::Xna::Framework::Graphics::SpriteBatch*)>::Method((intptr_t)2151, __t5, [__t5](::Microsoft::Xna::Framework::Graphics::SpriteBatch* __a0) -> void { __t5->Draw(__a0); }); }()), ::ProjectZ::InGame::Things::Values::LayerPlayer, this->EntityPosition)));
    (this->_leftFish = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::NPCs::ObjDancingFish>())->__ctor(map, ::Microsoft::Xna::Framework::Vector2(static_cast<float>((posX - 25)), static_cast<float>((posY + 70)))));
    (this->_rightFish = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::NPCs::ObjDancingFish>())->__ctor(map, ::Microsoft::Xna::Framework::Vector2(static_cast<float>((posX + 23)), static_cast<float>((posY + 70)))));
    map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this->_leftFish));
    map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this->_rightFish));
    if (!::System::String::op_Equality(::ProjectZ::Game1::GameManager->SaveManager->GetString_s(__S(2185)), __S(73)))
    {
        (this->_objPushDialog = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Things::ObjOnPushDialog>())->__ctor_Map_i_i_i_i_s(map, (posX - 24), (posY - 32), 32, 122, __S(2185)));
        map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this->_objPushDialog));
    }
    return this;
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjManbo::OnInteract() -> bool {
    ::ProjectZ::Game1::GameManager->StartDialogPath(__S(2185));
    return true;
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjManbo::OnKeyChange() -> void {
    ::System::String* startSing = ::ProjectZ::Game1::GameManager->SaveManager->GetString_s(__S(2675));
    if (((!this->_startedPlaying) && ::System::String::op_Equality(startSing, __S(73))))
    {
        ::ProjectZ::Game1::GameManager->SaveManager->SetString(__S(2675), __S(7));
        this->StartSong();
    }
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjManbo::StartSong() -> void {
    ::ProjectZ::Game1::AudioManager->SetMusic(47, 2, true);
    (this->_isPlaying = true);
    (this->_startedPlaying = true);
    this->_animator->Play_s(__S(1139));
    this->PlayFishAnimation(__S(901));
    if ((static_cast<::System::Object*>(this->_objPushDialog) != static_cast<::System::Object*>(nullptr)))
    {
        this->Map->Objects->DeleteObjects->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this->_objPushDialog));
        (this->_objPushDialog = static_cast<::ProjectZ::InGame::GameObjects::Things::ObjOnPushDialog*>(nullptr));
    }
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjManbo::Update() -> void {
    (this->_lastEyeIndex = this->_animatorEye->get_CurrentFrameIndex());
    this->_animator->Update();
    this->_animatorMouth->Update();
    this->_animatorEye->Update();
    if (((this->_animationIndex == 2) && (this->_songIndex > 6)))
    {
        this->PlayFishAnimation(__S(953));
    }
    if ((this->_animationIndex == 3))
    {
        if ((this->_lastEyeIndex < this->_animatorEye->get_CurrentFrameIndex()))
        {
            (this->_fishAnimationIndex += this->_fishAnimationDirection);
            if ((this->_fishAnimationIndex == 1))
            {
                this->PlayFishAnimation(__S(1001));
            }
            else
            {
                if ((this->_fishAnimationIndex == 2))
                {
                    this->PlayFishAnimation(__S(901));
                }
                else
                {
                    if ((this->_fishAnimationIndex == 3))
                    {
                        this->PlayFishAnimation(__S(1002));
                    }
                }
            }
        }
        if ((!this->_animatorEye->IsPlaying))
        {
            this->PlayAnimation(0);
        }
    }
    if (this->_isPlaying)
    {
        (::ProjectZ::Game1::GameManager->InGameOverlay->DisableInventoryToggle = true);
        ::ProjectZ::InGame::GameObjects::ObjLink* Link = ::ProjectZ::InGame::Map::MapManager::ObjLink;
        bool _linkInWater = ((Link->get_Body()->CurrentFieldState & ::ProjectZ::InGame::Map::MapStates_FieldStates::DeepWater) != static_cast<::ProjectZ::InGame::Map::MapStates_FieldStates>(0));
        Link->FreezePlayer();
        if ((_linkInWater && (Link->CurrentState != ::ProjectZ::InGame::GameObjects::ObjLink_State::PickingUp)))
        {
            (Link->CurrentState = ::ProjectZ::InGame::GameObjects::ObjLink_State::Swimming);
        }
        if (((Link->get_Position()).Y >= 86.0f))
        {
            Link->Update2DSwimming();
        }
        (this->_songCounter += ::ProjectZ::Game1::DeltaTime);
        if ((this->_songCounter >= ((this->_songKeyframes->at(this->_songIndex)).Time * 1000.0f)))
        {
            if ((this->_animationIndex == 2))
            {
                this->PlayFishAnimation(__S(96));
            }
            this->PlayAnimation((this->_songKeyframes->at(this->_songIndex)).Animation);
            (this->_songIndex++);
            if ((this->_songIndex >= this->_songKeyframes->get_Length()))
            {
                (this->_isPlaying = false);
                this->_animator->Play_s(__S(2673));
                ::ProjectZ::Game1::GameManager->StartDialogPath(__S(2676));
            }
        }
    }
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjManbo::PlayFishAnimation(::System::String* animationId) -> void {
    this->_leftFish->get_Animator()->Play_s(animationId);
    this->_rightFish->get_Animator()->Play_s(animationId);
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjManbo::PlayAnimation(int32_t animationIndex) -> void {
    (this->_animationIndex = animationIndex);
    switch (this->_animationIndex)
    {
    case 0:
    {
        this->_animator->Continue();
        this->_animatorEye->Play_s(__S(769));
        this->_animatorMouth->Play_s(__S(2677));
        break;
    }
    case 1:
    {
        this->_animator->Pause();
        this->_animatorEye->Play_s(__S(769));
        this->_animatorMouth->Play_s(__S(767));
        break;
    }
    case 2:
    {
        this->_animator->Continue();
        this->_animatorEye->Play_s(__S(2678));
        this->_animatorMouth->Play_s(__S(2677));
        break;
    }
    case 3:
    {
        (this->_lastEyeIndex = 1);
        (this->_fishAnimationDirection = (-this->_fishAnimationDirection));
        this->_animator->Pause();
        this->_animatorEye->Play_s(__S(2679));
        this->_animatorMouth->Play_s(__S(2677));
        break;
    }
    }
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjManbo::Draw(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch) -> void {
    this->_animator->Draw(spriteBatch, this->EntityPosition->get_Position(), ::Microsoft::Xna::Framework::Color::get_White());
    this->_animatorMouth->Draw(spriteBatch, ::Microsoft::Xna::Framework::Vector2(this->EntityPosition->get_X(), (this->EntityPosition->get_Y() + 17.0f)), ::Microsoft::Xna::Framework::Color::get_White());
    this->_animatorEye->Draw(spriteBatch, ::Microsoft::Xna::Framework::Vector2((this->EntityPosition->get_X() + 1.0f), (this->EntityPosition->get_Y() + 12.0f)), ::Microsoft::Xna::Framework::Color::get_White());
    if ((this->_animationIndex == 2))
    {
        ::ProjectZ::InGame::Graphics::DrawHelper::DrawNormalized_SpriteBatch_DictAtlasEntry_Vector2_Color(spriteBatch, this->_spriteTextbox, ::Microsoft::Xna::Framework::Vector2(((this->_startPosition).X - 24.0f), ((this->_startPosition).Y - 8.0f)), ::Microsoft::Xna::Framework::Color::get_White());
        if ((this->_songIndex > 6))
        {
            ::ProjectZ::InGame::Graphics::DrawHelper::DrawNormalized_SpriteBatch_DictAtlasEntry_Vector2_Color(spriteBatch, this->_spriteTextbox, ::Microsoft::Xna::Framework::Vector2(((this->_startPosition).X - 56.0f), ((this->_startPosition).Y + 42.0f)), ::Microsoft::Xna::Framework::Color::get_White());
            ::ProjectZ::InGame::Graphics::DrawHelper::DrawNormalized_SpriteBatch_DictAtlasEntry_Vector2_Color(spriteBatch, this->_spriteTextbox, ::Microsoft::Xna::Framework::Vector2(((this->_startPosition).X - 8.0f), ((this->_startPosition).Y + 42.0f)), ::Microsoft::Xna::Framework::Color::get_White());
        }
    }
}

::ProjectZ::InGame::GameObjects::NPCs::ObjManbo_AnimationKeyframe::ObjManbo_AnimationKeyframe(float time_, int32_t animation) {
    (this->Time = time_);
    (this->Animation = animation);
}

// ---- ObjAnimatedShiftedTile.cs
auto ::ProjectZ::InGame::GameObjects::Things::ObjAnimatedShiftedTile::__ctor(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY, ::Microsoft::Xna::Framework::Rectangle sourceRectangle, int32_t offsetX, int32_t offsetY, int32_t animationSpeed, int32_t spriteEffect) -> ::ProjectZ::InGame::GameObjects::Things::ObjAnimatedShiftedTile* {
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->SprEditorImage = ::ProjectZ::InGame::Graphics::Resources::get_SprObjects());
    (this->EditorIconSource = sourceRectangle);
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>(posX), static_cast<float>(posY), 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(0, 0, (sourceRectangle).Width, (sourceRectangle).Height));
    (this->_sourceRectangle = sourceRectangle);
    (this->_offsetX = offsetX);
    (this->_offsetY = offsetY);
    (this->_animationSpeed = animationSpeed);
    (this->_sprite = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite* { auto __t1 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_Texture2D_CPosition_Rectangle_Vector2(::ProjectZ::InGame::Graphics::Resources::get_SprObjects(), this->EntityPosition, sourceRectangle, ::Microsoft::Xna::Framework::Vector2::get_Zero()); (__t1->SpriteEffect = static_cast<::Microsoft::Xna::Framework::Graphics::SpriteEffects>(spriteEffect)); return __t1; }()));
    (this->_frames = ::System::Math::Min(((this->_sourceRectangle).Width / ::System::Math::Max(1, ::System::Math::Abs(offsetX))), ((this->_sourceRectangle).Height / ::System::Math::Max(1, ::System::Math::Abs(offsetY)))));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent>())->__ctor_UpdateTemplate(([&]() { auto __t2 = this; return ::System::Delegate<void()>::Method((intptr_t)1418, __t2, [__t2]() -> void { __t2->Update(); }); }()))));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DrawCSpriteComponent>())->__ctor(this->_sprite, ::ProjectZ::InGame::Things::Values::LayerBottom)));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjAnimatedShiftedTile::Update() -> void {
    int32_t currentFrame = ((static_cast<int32_t>(::ProjectZ::Game1::TotalGameTime) % (this->_frames * this->_animationSpeed)) / this->_animationSpeed);
    (this->_sprite->SourceRectangle = ::Microsoft::Xna::Framework::Rectangle(((this->_sourceRectangle).X + (this->_offsetX * currentFrame)), ((this->_sourceRectangle).Y + (this->_offsetY * currentFrame)), (this->_sourceRectangle).Width, (this->_sourceRectangle).Height));
}

// ---- ObjBoat.cs
auto ::ProjectZ::InGame::GameObjects::Things::ObjBoat::__ctor_0() -> ::ProjectZ::InGame::GameObjects::Things::ObjBoat* {
    this->_collidingObjects = ::System::gc_new<::System::Collections::Generic::List<::ProjectZ::InGame::GameObjects::Base::GameObject*>>();
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_s(__S(1427));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjBoat::__ctor_Map_i_i(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY) -> ::ProjectZ::InGame::GameObjects::Things::ObjBoat* {
    this->_collidingObjects = ::System::gc_new<::System::Collections::Generic::List<::ProjectZ::InGame::GameObjects::Base::GameObject*>>();
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>((posX + 20)), static_cast<float>((posY + 15)), 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(-20, -15, 40, 15));
    (this->_topPosition = this->EntityPosition->get_Position());
    (this->_bottomPosition = (this->_topPosition + ::Microsoft::Xna::Framework::Vector2(0.0f, 5.0f)));
    (this->_currentPosition = this->_topPosition);
    (this->_collisionBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f(this->EntityPosition, -16.0f, -14.0f, 32.0f, 14.0f, 16.0f));
    (this->_moveBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, this->_collisionBox->OffsetX, (this->_collisionBox->OffsetY - 8.0f), this->_collisionBox->OffsetZ, (this->_collisionBox->Box).Width, (this->_collisionBox->Box).Height, (this->_collisionBox->Box).Depth, false));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::KeyChangeListenerComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::KeyChangeListenerComponent>())->__ctor_KeyChangeTemplate(([&]() { auto __t1 = this; return ::System::Delegate<void()>::Method((intptr_t)1432, __t1, [__t1]() -> void { __t1->OnKeyChange(); }); }()))));
    ([&]() { auto __t2 = ::ProjectZ::InGame::GameObjects::Base::Components::CollisionComponent::Index; auto __t3 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::BoxCollisionComponent* { auto __t4 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BoxCollisionComponent>())->__ctor(this->_collisionBox, ::ProjectZ::InGame::Things::Values_CollisionTypes::Normal); (__t4->DirectionFlag = 8); return __t4; }())); this->AddComponent(__t2, __t3); }());
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent>())->__ctor_UpdateTemplate(([&]() { auto __t5 = this; return ::System::Delegate<void()>::Method((intptr_t)1433, __t5, [__t5]() -> void { __t5->Update(); }); }()))));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DrawSpriteComponent>())->__ctor_s_CPosition_i(__S(1427), this->EntityPosition, ::ProjectZ::InGame::Things::Values::LayerBottom)));
    (this->_objFisherman = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::NPCs::ObjFishermanBoat>())->__ctor(map, this, (posX + 1), (posY - 16), static_cast<::System::String*>(nullptr), __S(1428), __S(1429), ::Microsoft::Xna::Framework::Rectangle(0, 1, 14, 20)));
    map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this->_objFisherman));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjBoat::OnKeyChange() -> void {
    ::System::String* spawnKey = __S(1430);
    ::System::String* spawnNecklace = ::ProjectZ::Game1::GameManager->SaveManager->GetString_s(spawnKey);
    if (((!::System::String::IsNullOrEmpty(spawnNecklace)) && ::System::String::op_Equality(spawnNecklace, __S(73))))
    {
        ::Microsoft::Xna::Framework::Vector2 spawnPosition = ::Microsoft::Xna::Framework::Vector2((this->EntityPosition->get_X() - 48.0f), (this->EntityPosition->get_Y() - 16.0f));
        ::ProjectZ::Game1::GameManager->SaveManager->RemoveString(spawnKey);
        (this->_necklace = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Things::ObjItem>())->__ctor_Map_i_i_s_s_s_s_b(this->Map, static_cast<int32_t>((spawnPosition).X), static_cast<int32_t>((spawnPosition).Y), static_cast<::System::String*>(nullptr), static_cast<::System::String*>(nullptr), __S(508), static_cast<::System::String*>(nullptr), false));
        this->_necklace->SpawnBoatSequence();
        this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this->_necklace));
        ::ProjectZ::InGame::GameObjects::Effects::ObjAnimator* fallAnimation = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Effects::ObjAnimator>())->__ctor_Map_i_i_i_s_s_b(this->Map, static_cast<int32_t>(((spawnPosition).X + 8.0f)), static_cast<int32_t>(((spawnPosition).Y + 5.0f)), ::ProjectZ::InGame::Things::Values::LayerPlayer, __S(693), __S(96), true);
        this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(fallAnimation));
    }
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjBoat::Update() -> void {
    (this->_lastBox = this->_moveBox->Box);
    (this->_lastCollisionBox = this->_collisionBox->Box);
    this->UpdateMove();
    ::Microsoft::Xna::Framework::Vector2 moveDirection = (this->_newPosition - this->EntityPosition->get_Position());
    this->EntityPosition->Set_Vector2(this->_newPosition);
    this->MoveBodies(moveDirection);
    ::System::Nullable<int32_t> fishHook = ([&]() -> ::System::Nullable<int32_t> { auto __t1 = ::ProjectZ::Game1::GameManager->GetItem(__S(507)); return __t1 != nullptr ? (::System::Nullable<int32_t>)::System::Nullable<int32_t>(__t1->Count) : ::System::Nullable<int32_t>{}; }());
    ::System::Nullable<int32_t> necklace = ([&]() -> ::System::Nullable<int32_t> { auto __t2 = ::ProjectZ::Game1::GameManager->GetItem(__S(508)); return __t2 != nullptr ? (::System::Nullable<int32_t>)::System::Nullable<int32_t>(__t2->Count) : ::System::Nullable<int32_t>{}; }());
    ::System::Nullable<int32_t> mermaid = ([&]() -> ::System::Nullable<int32_t> { auto __t3 = ::ProjectZ::Game1::GameManager->GetItem(__S(509)); return __t3 != nullptr ? (::System::Nullable<int32_t>)::System::Nullable<int32_t>(__t3->Count) : ::System::Nullable<int32_t>{}; }());
    ::System::Nullable<int32_t> magnify = ([&]() -> ::System::Nullable<int32_t> { auto __t4 = ::ProjectZ::Game1::GameManager->GetItem(__S(436)); return __t4 != nullptr ? (::System::Nullable<int32_t>)::System::Nullable<int32_t>(__t4->Count) : ::System::Nullable<int32_t>{}; }());
    ::System::String* traded11 = ::ProjectZ::Game1::GameManager->SaveManager->GetString_s(__S(1429));
    if (((((((static_cast<::System::Object*>(this->_necklace) == static_cast<::System::Object*>(nullptr)) && !::System::nullable_eq(fishHook, ::System::Nullable<int32_t>((int32_t)(1)))) && !::System::nullable_eq(necklace, ::System::Nullable<int32_t>((int32_t)(1)))) && !::System::nullable_eq(mermaid, ::System::Nullable<int32_t>((int32_t)(1)))) && !::System::nullable_eq(magnify, ::System::Nullable<int32_t>((int32_t)(1)))) && ::System::String::op_Equality(traded11, __S(73))))
    {
        (this->_necklace = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Things::ObjItem>())->__ctor_Map_i_i_s_s_s_s_b(this->Map, 96, 40, static_cast<::System::String*>(nullptr), static_cast<::System::String*>(nullptr), __S(508), static_cast<::System::String*>(nullptr), false));
        this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this->_necklace));
    }
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjBoat::UpdateMove() -> void {
    bool wasStandingOnTop = this->_isStandingOnTop;
    (this->_isStandingOnTop = (::ProjectZ::InGame::Map::MapManager::ObjLink->IsGrounded() && (::ProjectZ::InGame::Map::MapManager::ObjLink->get_Body()->BodyBox->Box).Intersects(this->_moveBox->Box)));
    if ((this->_isStandingOnTop && (!wasStandingOnTop)))
    {
        (this->_velocity = 0.75f);
        (this->_offsetTime = -100.0f);
        (this->_offset = false);
        ((this->_currentPosition).Y += (this->_positionOffset).Y);
        (this->_positionOffset = ::Microsoft::Xna::Framework::Vector2::get_Zero());
    }
    if (((!this->_isStandingOnTop) && wasStandingOnTop))
    {
        (this->_velocity = 0.0f);
        (this->_offsetTime = -100.0f);
        (this->_offset = false);
        ((this->_currentPosition).Y += (this->_positionOffset).Y);
        (this->_positionOffset = ::Microsoft::Xna::Framework::Vector2::get_Zero());
    }
    float target = 0.25f;
    if ((this->_isStandingOnTop && ((this->_currentPosition).Y > ((this->_bottomPosition).Y - 2.0f))))
    {
        (target = 0.0125f);
    }
    if (((!this->_isStandingOnTop) && ((this->_currentPosition).Y < ((this->_topPosition).Y + 1.0f))))
    {
        (target = 0.05f);
    }
    (this->_velocity = ::ProjectZ::InGame::GameObjects::Base::AnimationHelper::MoveToTarget_f_f_f(this->_velocity, target, (0.05f * ::ProjectZ::Game1::TimeMultiplier)));
    if ((!this->_offset))
    {
        if (this->_isStandingOnTop)
        {
            ((this->_currentPosition).Y = ::ProjectZ::InGame::GameObjects::Base::AnimationHelper::MoveToTarget_f_f_f((this->_currentPosition).Y, (this->_bottomPosition).Y, (this->_velocity * ::ProjectZ::Game1::TimeMultiplier)));
        }
        else
        {
            ((this->_currentPosition).Y = ::ProjectZ::InGame::GameObjects::Base::AnimationHelper::MoveToTarget_f_f_f((this->_currentPosition).Y, (this->_topPosition).Y, (this->_velocity * ::ProjectZ::Game1::TimeMultiplier)));
        }
        if (((this->_currentPosition).Y == (this->_topPosition).Y))
        {
            (this->_offset = true);
            ((this->_currentPosition).Y += 1.0f);
        }
        if (((this->_currentPosition).Y == (this->_bottomPosition).Y))
        {
            (this->_offset = true);
            ((this->_currentPosition).Y -= 1.0f);
        }
    }
    if (this->_offset)
    {
        (this->_offsetTime += ::ProjectZ::Game1::DeltaTime);
        float offsetRadiant = (((this->_offsetTime / 1000.0f) * 3.1415927f) * 2.0f);
        bool goUp = (!this->_isStandingOnTop);
        if (goUp)
        {
            (offsetRadiant = (offsetRadiant + 3.1415927f));
        }
        if ((!::ProjectZ::Game1::GameManager->DialogIsRunning()))
        {
            this->_objFisherman->get_Animator()->Play_s(((::System::MathF::Sin(offsetRadiant) > 0.0f) ? __S(96) : __S(1070)));
        }
        ((this->_positionOffset).Y = ::Microsoft::Xna::Framework::MathHelper::Clamp((::System::MathF::Cos(offsetRadiant) * 1.1f), -1.0f, 1.0f));
    }
    else
    {
        if ((!::ProjectZ::Game1::GameManager->DialogIsRunning()))
        {
            this->_objFisherman->get_Animator()->Play_s((this->_isStandingOnTop ? __S(1070) : __S(96)));
        }
    }
    (this->_newPosition = (this->_currentPosition + this->_positionOffset));
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjBoat::MoveBodies(::Microsoft::Xna::Framework::Vector2 direction) -> void {
    this->_collidingObjects->Clear();
    this->Map->Objects->GetComponentList(this->_collidingObjects, static_cast<int32_t>((this->_lastBox).get_Left()), (static_cast<int32_t>((this->_lastBox).get_Back()) - 8), static_cast<int32_t>((this->_lastBox).Width), static_cast<int32_t>((this->_lastBox).Height), ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent::Mask);
    for (::ProjectZ::InGame::GameObjects::Base::GameObject* collidingObject : ::System::iter(*(this->_collidingObjects)))
    {
        ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent* body = ::System::cast<::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent>(collidingObject->Components->at(::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent::Index));
        if ((((body->BodyBox->Box).get_Front() <= (this->_lastCollisionBox).get_Back()) && (body->BodyBox->Box).Intersects(this->_lastBox)))
        {
            ::Microsoft::Xna::Framework::Vector2 offset = ::Microsoft::Xna::Framework::Vector2::get_Zero();
            if (body->IsGrounded)
            {
                ::Microsoft::Xna::Framework::Vector2 add = ::Microsoft::Xna::Framework::Vector2::get_Zero();
                if (((::System::Math::Abs((body->VelocityTarget).X) < 0.1f) && (::System::Math::Abs((body->Velocity).X) < 0.1f)))
                {
                    float distance = ((body->Position->get_X() + (direction).X) - this->EntityPosition->get_X());
                    float distanceNormal = (static_cast<float>(static_cast<int32_t>(::System::Math::Round(static_cast<double>((distance * ::ProjectZ::InGame::Map::MapManager::Camera->Scale)), static_cast<::System::MidpointRounding>(1)))) / ::ProjectZ::InGame::Map::MapManager::Camera->Scale);
                    float dir = (distanceNormal - distance);
                    if ((static_cast<double>(::System::Math::Abs(dir)) > 0.005))
                    {
                        ((add).X += dir);
                    }
                }
                (offset = (direction + add));
                if (((direction).Y != 0.0f))
                {
                    ((offset).Y = ((this->_collisionBox->Box).get_Back() - (body->BodyBox->Box).get_Front()));
                }
            }
            else
            {
                if ((body->BodyBox->Box).Intersects(this->_collisionBox->Box))
                {
                    if (((direction).Y < 0.0f))
                    {
                        ((offset).Y = (((this->_collisionBox->Box).get_Back() - (body->BodyBox->Box).get_Front()) - 0.05f));
                    }
                    else
                    {
                        if (((direction).Y > 0.0f))
                        {
                            ((offset).Y = (((this->_collisionBox->Box).get_Back() - (body->BodyBox->Box).get_Front()) + 0.05f));
                        }
                    }
                }
            }
            if ((offset != ::Microsoft::Xna::Framework::Vector2::get_Zero()))
            {
                ::ProjectZ::InGame::GameObjects::Base::Systems::SystemBody::MoveBody(body, offset, body->CollisionTypes, false, false, false);
                body->Position->NotifyListeners();
            }
        }
    }
}

// ---- ObjDialogBox.cs
auto ::ProjectZ::InGame::GameObjects::Things::ObjDialogBox::__ctor_0() -> ::ProjectZ::InGame::GameObjects::Things::ObjDialogBox* {
    this->_wasActive = false;
    this->_isActive = true;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_s(__S(1499));
    (this->EditorColor = ::Microsoft::Xna::Framework::Color::get_GreenYellow());
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjDialogBox::__ctor_Map_i_i_s(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY, ::System::String* dialogName) -> ::ProjectZ::InGame::GameObjects::Things::ObjDialogBox* {
    this->_wasActive = false;
    this->_isActive = true;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->_dialogName = dialogName);
    if (::System::String::IsNullOrEmpty(this->_dialogName))
    {
        (this->IsDead = true);
    }
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjDialogBox::Init() -> void {
    if ((this->_isActive && (!this->_wasActive)))
    {
        ::ProjectZ::Game1::GameManager->StartDialogPath(this->_dialogName);
        (this->_wasActive = true);
    }
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjDialogBox::get_IsActive() -> bool {
    return this->_isActive;
}

void ::ProjectZ::InGame::GameObjects::Things::ObjDialogBox::set_IsActive(bool value) {
    (this->_isActive = value);
    this->Init();
    (this->_wasActive = this->_isActive);
}

// ---- ObjEnemyTrigger.cs
auto ::ProjectZ::InGame::GameObjects::Things::ObjEnemyTrigger::__ctor_0() -> ::ProjectZ::InGame::GameObjects::Things::ObjEnemyTrigger* {
    this->EnemyTriggerList = ::System::gc_new<::System::Collections::Generic::List<::ProjectZ::InGame::GameObjects::Base::GameObject*>>();
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_s(__S(1511));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjEnemyTrigger::__ctor_Map_i_i_s_b(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY, ::System::String* triggerKey, bool respawn) -> ::ProjectZ::InGame::GameObjects::Things::ObjEnemyTrigger* {
    this->EnemyTriggerList = ::System::gc_new<::System::Collections::Generic::List<::ProjectZ::InGame::GameObjects::Base::GameObject*>>();
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>(posX), static_cast<float>(posY), 0.0f));
    (this->Tags = ::ProjectZ::InGame::Things::Values_GameObjectTag::Utility);
    if (::System::String::IsNullOrEmpty(triggerKey))
    {
        (this->IsDead = true);
        return this;
    }
    (this->_posX = posX);
    (this->_posY = posY);
    (this->_triggerKey = triggerKey);
    (this->_triggerField = map->GetField_i_i(posX, posY));
    (this->_respawn = respawn);
    (this->_findEnemies = true);
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent>())->__ctor_UpdateTemplate(([&]() { auto __t1 = this; return ::System::Delegate<void()>::Method((intptr_t)1517, __t1, [__t1]() -> void { __t1->Update(); }); }()))));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjEnemyTrigger::Update() -> void {
    if (this->_respawn)
    {
        (this->_recheckTimer += ::ProjectZ::Game1::DeltaTime);
        if ((this->_recheckTimer > 200.0f))
        {
            (this->_findEnemies = true);
            (this->_recheckTimer = 0.0f);
        }
    }
    if (this->_findEnemies)
    {
        this->Map->Objects->GetGameObjectsWithTag(this->EnemyTriggerList, ::ProjectZ::InGame::Things::Values_GameObjectTag::Enemy, (this->_triggerField).X, (this->_triggerField).Y, (this->_triggerField).Width, (this->_triggerField).Height);
        (this->_findEnemies = false);
    }
    (this->_enemiesAlive = false);
    for (::ProjectZ::InGame::GameObjects::Base::GameObject* gameObject : ::System::iter(*(this->EnemyTriggerList)))
    {
        if ((static_cast<::System::Object*>(gameObject->Map) != static_cast<::System::Object*>(nullptr)))
        {
            (this->_enemiesAlive = true);
        }
    }
    if (this->_enemiesAlive)
    {
        if ((this->_respawn && (this->_triggerField).Contains(::ProjectZ::InGame::Map::MapManager::ObjLink->get_CenterPosition())))
        {
            ::ProjectZ::Game1::GameManager->SaveManager->SetString(this->_triggerKey, __S(7));
        }
        return;
    }
    ::ProjectZ::Game1::GameManager->SaveManager->SetString(this->_triggerKey, __S(73));
    this->Map->Objects->DeleteObjects->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
    if (this->_respawn)
    {
        this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Things::ObjEnemyTrigger>())->__ctor_Map_i_i_s_b(this->Map, this->_posX, this->_posY, this->_triggerKey, this->_respawn)));
    }
}

// ---- ObjHitTrigger.cs
auto ::ProjectZ::InGame::GameObjects::Things::ObjHitTrigger::__ctor_0() -> ::ProjectZ::InGame::GameObjects::Things::ObjHitTrigger* {
    this->_faceShrineDoors = ::System::Array<::System::String*>::Of({__S(1533), __S(1534), __S(1535), __S(1536)});
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_s(__S(1537));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjHitTrigger::__ctor_Map_i_i_i_s_i_i_i_b_b(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY, int32_t hitType, ::System::String* strKey, int32_t width, int32_t height, int32_t activationTime, bool delete_, bool soundEffect) -> ::ProjectZ::InGame::GameObjects::Things::ObjHitTrigger* {
    this->_faceShrineDoors = ::System::Array<::System::String*>::Of({__S(1533), __S(1534), __S(1535), __S(1536)});
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(0, 0, width, height));
    (this->_hitType = static_cast<::ProjectZ::InGame::Things::HitType>(hitType));
    (this->_strKey = strKey);
    (this->_activationTime = activationTime);
    (this->_delete = delete_);
    (this->_soundEffect = soundEffect);
    (this->_activationCounter = static_cast<float>(this->_activationTime));
    if ((this->_activationCounter > 0.0f))
    {
        this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent>())->__ctor_UpdateTemplate(([&]() { auto __t1 = this; return ::System::Delegate<void()>::Method((intptr_t)1531, __t1, [__t1]() -> void { __t1->Update(); }); }()))));
    }
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* hitBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_f_f_f_f_f_f(static_cast<float>(posX), static_cast<float>(posY), 0.0f, static_cast<float>(width), static_cast<float>(height), 16.0f);
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent>())->__ctor(hitBox, ([&]() { auto __t2 = this; return ::System::Delegate<::ProjectZ::InGame::Things::Values_HitCollision(::ProjectZ::InGame::GameObjects::Base::GameObject*, ::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::Things::HitType, int32_t, bool)>::Method((intptr_t)1532, __t2, [__t2](::ProjectZ::InGame::GameObjects::Base::GameObject* __a0, ::Microsoft::Xna::Framework::Vector2 __a1, ::ProjectZ::InGame::Things::HitType __a2, int32_t __a3, bool __a4) -> ::ProjectZ::InGame::Things::Values_HitCollision { return __t2->OnHit(__a0, __a1, __a2, __a3, __a4); }); }()))));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjHitTrigger::Update() -> void {
    if ((!this->_wasActivated))
    {
        return;
    }
    (this->_activationCounter -= ::ProjectZ::Game1::DeltaTime);
    if ((this->_activationCounter <= 0.0f))
    {
        this->Activate();
    }
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjHitTrigger::IsFaceShrineDoor(::System::String* strKey) -> bool {
    for (::System::String* key : ::System::iter(*(this->_faceShrineDoors)))
    {
        if (::System::String::op_Equality(key, strKey))
        {
            return true;
        }
    }
    return false;
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjHitTrigger::IsObjectStatue(::ProjectZ::InGame::GameObjects::Base::GameObject* gameObject) -> bool {
    return ((gameObject->GetType() == ::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjStone>()) && ::System::cast<::ProjectZ::InGame::GameObjects::Things::ObjStone>(gameObject)->IsHeavy());
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjHitTrigger::OnHit(::ProjectZ::InGame::GameObjects::Base::GameObject* gameObject, ::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::Things::HitType hitType, int32_t damage, bool pieceOfPower) -> ::ProjectZ::InGame::Things::Values_HitCollision {
    if ((this->_wasActivated || (this->IsFaceShrineDoor(this->_strKey) && (!this->IsObjectStatue(gameObject)))))
    {
        return ::ProjectZ::InGame::Things::Values_HitCollision::None;
    }
    if ((hitType == this->_hitType))
    {
        if ((this->_activationCounter > 0.0f))
        {
            (this->_wasActivated = true);
        }
        else
        {
            this->Activate();
        }
    }
    return ::ProjectZ::InGame::Things::Values_HitCollision::None;
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjHitTrigger::Activate() -> void {
    ::ProjectZ::Game1::GameManager->SaveManager->SetString(this->_strKey, __S(73));
    if (this->_soundEffect)
    {
        ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(1197), true, 1.0f, 0.0f, false, 0.0f);
    }
    if (this->_delete)
    {
        this->Map->Objects->DeleteObjects->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
    }
    else
    {
        (this->_wasActivated = false);
        (this->_activationCounter = static_cast<float>(this->_activationTime));
    }
}

// ---- ObjLadder.cs
auto ::ProjectZ::InGame::GameObjects::Things::ObjLadder::__ctor(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY, bool isTop) -> ::ProjectZ::InGame::GameObjects::Things::ObjLadder* {
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    ::ProjectZ::InGame::Graphics::DictAtlasEntry* sprite = ::ProjectZ::InGame::Graphics::Resources::GetSprite((isTop ? __S(1571) : __S(1572)));
    (this->SprEditorImage = sprite->Texture);
    (this->EditorIconSource = sprite->ScaledRectangle);
    (this->EditorIconScale = sprite->Scale);
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>(posX), static_cast<float>(posY), 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(5, 0, 6, 16));
    (this->_isTop = isTop);
    if (isTop)
    {
        (this->_collisionRectangle = ::ProjectZ::Base::Box(static_cast<float>(posX), static_cast<float>(posY), 0.0f, 16.0f, 16.0f, 8.0f));
    }
    else
    {
        (this->_collisionRectangle = ::ProjectZ::Base::Box(static_cast<float>((posX + 4)), static_cast<float>(posY), 0.0f, 8.0f, 16.0f, 8.0f));
    }
    ([&]() { auto __t1 = ::ProjectZ::InGame::GameObjects::Base::Components::CollisionComponent::Index; auto __t2 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::CollisionComponent* { auto __t4 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::CollisionComponent>())->__ctor_CollisionTemplate(([&]() { auto __t3 = this; return ::System::Delegate<bool(::ProjectZ::Base::Box, int32_t, int32_t, ::ProjectZ::Base::Box&)>::Method((intptr_t)1565, __t3, [__t3](::ProjectZ::Base::Box __a0, int32_t __a1, int32_t __a2, ::ProjectZ::Base::Box& __a3) -> bool { return __t3->Collision(__a0, __a1, __a2, __a3); }); }())); (__t4->CollisionType = ((!isTop) ? ::ProjectZ::InGame::Things::Values_CollisionTypes::Ladder : static_cast<::ProjectZ::InGame::Things::Values_CollisionTypes>(96))); return __t4; }())); this->AddComponent(__t1, __t2); }());
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjLadder::Collision(::ProjectZ::Base::Box box, int32_t dir, int32_t level, ::ProjectZ::Base::Box& collidingBox) -> bool {
    if ((((!this->_isTop) || (dir == 3)) && (this->_collisionRectangle).Intersects(box)))
    {
        (collidingBox = this->_collisionRectangle);
        return true;
    }
    return false;
}

// ---- ObjLight.cs
auto ::ProjectZ::InGame::GameObjects::Things::ObjLight::__ctor_0() -> ::ProjectZ::InGame::GameObjects::Things::ObjLight* {
    this->light_source = true;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_s(__S(1581));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjLight::__ctor_Map_i_i_i_i_i_i_i_i(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY, int32_t size, int32_t colorR, int32_t colorG, int32_t colorB, int32_t colorA, int32_t layer) -> ::ProjectZ::InGame::GameObjects::Things::ObjLight* {
    this->light_source = true;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    ::System::String* modFile = ::System::IO::Path::Combine(::ProjectZ::InGame::Things::Values::get_PathLAHDMods(), __S(1582));
    ::ProjectZ::InGame::Things::ModFile::Parse(modFile, static_cast<::System::Object*>(this));
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>((posX + 8)), static_cast<float>((posY + 8)), 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(((-size) / 2), ((-size) / 2), size, size));
    (this->_drawRectangle = ::Microsoft::Xna::Framework::Rectangle(((posX + 8) - (size / 2)), ((posY + 8) - (size / 2)), size, size));
    (this->_lightColor = (::Microsoft::Xna::Framework::Color(colorR, colorG, colorB) * (static_cast<float>(colorA) / 255.0f)));
    (this->_baseColor = ::Microsoft::Xna::Framework::Color(colorR, colorG, colorB));
    ([&]() { auto __t1 = ::ProjectZ::InGame::GameObjects::Base::Components::LightDrawComponent::Index; auto __t2 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::LightDrawComponent* { auto __t4 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::LightDrawComponent>())->__ctor_DrawTemplate(([&]() { auto __t3 = this; return ::System::Delegate<void(::Microsoft::Xna::Framework::Graphics::SpriteBatch*)>::Method((intptr_t)1579, __t3, [__t3](::Microsoft::Xna::Framework::Graphics::SpriteBatch* __a0) -> void { __t3->DrawLight(__a0); }); }())); (__t4->Layer = layer); return __t4; }())); this->AddComponent(__t1, __t2); }());
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjLight::SetBrightness(float bright) -> void {
    (this->_lightColor = (this->_baseColor * bright));
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjLight::DrawLight(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch) -> void {
    if ((this->light_source && ::ProjectZ::InGame::Things::GameSettings::ObjectLights))
    {
        spriteBatch->Draw(::ProjectZ::InGame::Graphics::Resources::SprLight, this->_drawRectangle, this->_lightColor);
    }
}

// ---- ObjMoveStoneRespawner.cs
auto ::ProjectZ::InGame::GameObjects::Things::ObjMoveStoneRespawner::__ctor(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY, int32_t moveDirections, ::System::String* strKey, ::System::String* spriteId, ::Microsoft::Xna::Framework::Rectangle collisionRectangle, int32_t layer, int32_t type, bool freezePlayer, ::System::String* resetKey, bool fromSpawner) -> ::ProjectZ::InGame::GameObjects::Things::ObjMoveStoneRespawner* {
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>(posX), static_cast<float>(posY), 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(0, 0, 16, 16));
    (this->_moveDirections = moveDirections);
    (this->_strKey = strKey);
    (this->_spriteId = spriteId);
    (this->_collisionRectangle = collisionRectangle);
    (this->_layer = layer);
    (this->_type = type);
    (this->_freezePlayer = freezePlayer);
    (this->_resetKey = resetKey);
    (this->_respawnedStone = fromSpawner);
    (this->_lastFieldTime = this->Map->GetUpdateState_Vector2(this->EntityPosition->get_Position()));
    (this->_objectField = this->Map->GetField_Vector2(::Microsoft::Xna::Framework::Vector2(static_cast<float>((posX + 8)), static_cast<float>((posY + 8)))));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent>())->__ctor_UpdateTemplate(([&]() { auto __t1 = this; return ::System::Delegate<void()>::Method((intptr_t)1598, __t1, [__t1]() -> void { __t1->Update(); }); }()))));
    this->Map->Objects->RegisterAlwaysAnimateObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjMoveStoneRespawner::Update() -> void {
    if (this->_respawnedStone)
    {
        this->DeleteThis();
        return;
    }
    if (::ProjectZ::InGame::Map::Camera::get_ClassicMode())
    {
        if (::ProjectZ::InGame::Map::MapManager::ObjLink->FieldTransition(this->_objectField))
        {
            this->SpawnStone();
        }
    }
    else
    {
        int32_t updateState = this->Map->GetUpdateState_Vector2(this->EntityPosition->get_Position());
        if ((this->_lastFieldTime < updateState))
        {
            this->SpawnStone();
        }
    }
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjMoveStoneRespawner::DeleteThis() -> void {
    this->Map->Objects->DeleteObjects->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjMoveStoneRespawner::SpawnStone() -> void {
    this->Map->Objects->DeleteObjects->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
    this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Things::ObjMoveStone>())->__ctor(this->Map, static_cast<int32_t>(this->EntityPosition->get_X()), static_cast<int32_t>(this->EntityPosition->get_Y()), this->_moveDirections, this->_strKey, this->_spriteId, this->_collisionRectangle, this->_layer, this->_type, this->_freezePlayer, this->_resetKey)));
}

// ---- ObjOverworldTeleporter.cs
auto ::ProjectZ::InGame::GameObjects::Things::ObjOverworldTeleporter::__ctor(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY, int32_t teleporterId) -> ::ProjectZ::InGame::GameObjects::Things::ObjOverworldTeleporter* {
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->SprEditorImage = ::ProjectZ::InGame::Graphics::Resources::SprWhite);
    (this->EditorIconSource = ::Microsoft::Xna::Framework::Rectangle(0, 0, 16, 16));
    (this->EditorColor = (::Microsoft::Xna::Framework::Color::get_HotPink() * 0.75f));
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>(posX), static_cast<float>(posY), 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(0, 0, 16, 16));
    (this->_teleporterId = teleporterId);
    (this->_field = this->Map->GetField_i_i(posX, posY));
    ::ProjectZ::InGame::GameObjects::Base::Animator* animator = ::ProjectZ::InGame::SaveLoad::AnimatorSaveLoad::LoadAnimator(__S(1608), false);
    animator->Play_s(__S(96));
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite* sprite = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_CPosition(this->EntityPosition);
    ::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent* animationComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent>())->__ctor(animator, sprite, ::Microsoft::Xna::Framework::Vector2(8.0f, 8.0f));
    ::Microsoft::Xna::Framework::Rectangle collisionRectangle = ::Microsoft::Xna::Framework::Rectangle(posX, posY, 16, 16);
    (this->CollisionBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_f_f_f_f_f_f(static_cast<float>((posX + 1)), static_cast<float>((posY + 1)), 0.0f, 14.0f, 14.0f, 16.0f));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::ObjectCollisionComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::ObjectCollisionComponent>())->__ctor_Rectangle_ObjectCollisionTemplate(collisionRectangle, ([&]() { auto __t1 = this; return ::System::Delegate<void(::ProjectZ::InGame::GameObjects::Base::GameObject*)>::Method((intptr_t)1613, __t1, [__t1](::ProjectZ::InGame::GameObjects::Base::GameObject* __a0) -> void { __t1->OnCollision(__a0); }); }()))));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::CollisionComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BoxCollisionComponent>())->__ctor(this->CollisionBox, ::ProjectZ::InGame::Things::Values_CollisionTypes::Hole)));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BaseAnimationComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(animationComponent));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent>())->__ctor_UpdateTemplate(([&]() { auto __t2 = this; return ::System::Delegate<void()>::Method((intptr_t)1614, __t2, [__t2]() -> void { __t2->Update(); }); }()))));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DrawCSpriteComponent>())->__ctor(sprite, ::ProjectZ::InGame::Things::Values::LayerBottom)));
    ::ProjectZ::InGame::GameObjects::Things::ObjOverworldTeleporter::TeleporterDictionary->Clear();
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjOverworldTeleporter::Init() -> void {
    if (::System::String::op_Equality(::ProjectZ::Game1::GameManager->SaveManager->GetString_s(::System::String::Concat(__S(198), ::System::ToStr(this->_teleporterId))), __S(73)))
    {
        this->RegisterTeleporter();
    }
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjOverworldTeleporter::SetNextTeleporterPosition() -> void {
    int32_t minId = 2147483647;
    int32_t minBiggerId = 2147483647;
    for (::System::Collections::Generic::KeyValuePair<int32_t, ::ProjectZ::InGame::GameObjects::Things::ObjOverworldTeleporter*> teleporter : ::System::iter(*(::ProjectZ::InGame::GameObjects::Things::ObjOverworldTeleporter::TeleporterDictionary)))
    {
        if ((((teleporter).get_Key() > this->_teleporterId) && ((teleporter).get_Key() < minBiggerId)))
        {
            (minBiggerId = (teleporter).get_Key());
        }
        if ((((teleporter).get_Key() < minId) && ((teleporter).get_Key() >= 0)))
        {
            (minId = (teleporter).get_Key());
        }
    }
    if ((minBiggerId != 2147483647))
    {
        ::ProjectZ::InGame::GameObjects::Things::ObjOverworldTeleporter::TeleporterDictionary->get_Item(minBiggerId)->SetPosition();
    }
    else
    {
        if ((minId != 2147483647))
        {
            ::ProjectZ::InGame::GameObjects::Things::ObjOverworldTeleporter::TeleporterDictionary->get_Item(minId)->SetPosition();
        }
        else
        {
            this->SetPosition();
        }
    }
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjOverworldTeleporter::SetPosition() -> void {
    ::ProjectZ::InGame::Map::MapManager::ObjLink->StartWorldTelportation(::Microsoft::Xna::Framework::Vector2((this->EntityPosition->get_X() + 8.0f), (this->EntityPosition->get_Y() + 38.0f)));
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjOverworldTeleporter::Update() -> void {
    if (((!this->_registered) && (this->_field).Contains(::ProjectZ::InGame::Map::MapManager::ObjLink->get_CenterPosition())))
    {
        this->RegisterTeleporter();
        this->UnlockTeleporter();
    }
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjOverworldTeleporter::RegisterTeleporter() -> void {
    (this->_registered = true);
    if ((!::ProjectZ::InGame::GameObjects::Things::ObjOverworldTeleporter::TeleporterDictionary->ContainsKey(this->_teleporterId)))
    {
        ::ProjectZ::InGame::GameObjects::Things::ObjOverworldTeleporter::TeleporterDictionary->Add(this->_teleporterId, this);
    }
    if ((::ProjectZ::InGame::GameObjects::Things::ObjOverworldTeleporter::TeleporterDictionary->get_Keys()->get_Count() == 4))
    {
        ::ProjectZ::InGame::SaveLoad::AchievementManager::Earn(96, true);
    }
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjOverworldTeleporter::OnCollision(::ProjectZ::InGame::GameObjects::Base::GameObject* gameObject) -> void {
    if ((!this->_registered))
    {
        this->RegisterTeleporter();
        this->UnlockTeleporter();
    }
    (::ProjectZ::InGame::Map::MapManager::ObjLink->HoleTeleporterId = this->_teleporterId);
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjOverworldTeleporter::UnlockTeleporter() -> void {
    ::ProjectZ::Game1::GameManager->SaveManager->SetString(::System::String::Concat(__S(198), ::System::ToStr(this->_teleporterId)), __S(73));
}

// ---- ObjStone.cs
auto ::ProjectZ::InGame::GameObjects::Things::ObjStone::__ctor(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY, ::System::String* spriteId, ::System::String* spawnItem, ::System::String* pickupKey, ::System::String* dialogPath, bool isHeavy, bool potMessage, bool itemRespawns) -> ::ProjectZ::InGame::GameObjects::Things::ObjStone* {
    this->_offsetY = 3;
    this->_isAlive = true;
    this->NoRespawn = false;
    this->OnSpinyBeetle = false;
    this->FromObjSpawner = false;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map_s(map, spriteId);
    ::ProjectZ::InGame::Graphics::DictAtlasEntry* sprite = ::ProjectZ::InGame::Graphics::Resources::GetSprite(spriteId);
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>((posX + 8)), static_cast<float>(((posY + 16) - this->_offsetY)), 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(((-(sprite->SourceRectangle).Width) / 2), (this->_offsetY - ((sprite->SourceRectangle).Height * 2)), (sprite->SourceRectangle).Width, (((sprite->SourceRectangle).Height * 2) + 4)));
    (this->_spawnPosition = ::Microsoft::Xna::Framework::Point(posX, (posY + 2)));
    (this->_baseX = posX);
    (this->_baseY = posY);
    (this->_spriteId = spriteId);
    (this->_spawnItem = spawnItem);
    (this->_pickupKey = pickupKey);
    (this->_dialogPath = dialogPath);
    (this->_itemRespawns = itemRespawns);
    (this->_isPot = spriteId->StartsWith(__S(763)));
    (this->_isPot2D = ::System::String::op_Equality(spriteId, __S(1638)));
    (this->_isSkull = ::System::String::op_Equality(spriteId, __S(1293)));
    (this->_isHeavy = isHeavy);
    (this->_potMessage = potMessage);
    (this->_upperBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, -4.0f, static_cast<float>((-8 + this->_offsetY)), 0.0f, 8.0f, 8.0f, 4.0f, true));
    (this->_lowerBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, -4.0f, static_cast<float>((-8 + this->_offsetY)), 0.0f, 8.0f, 8.0f, 4.0f, false));
    (this->_damageBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, -7.0f, static_cast<float>((-14 + this->_offsetY)), 0.0f, 14.0f, 14.0f, 12.0f, true));
    int32_t height = (map->Is2dMap ? 15 : 15);
    int32_t heightOffset = (map->Is2dMap ? 0 : 2);
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* collisionBox = (this->_isHeavy ? (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, static_cast<float>(((-(sprite->SourceRectangle).Width) / 2)), static_cast<float>(((-height) + this->_offsetY)), 0.0f, static_cast<float>((sprite->SourceRectangle).Width), static_cast<float>((height - heightOffset)), 32.0f, true) : (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, static_cast<float>(((-(sprite->SourceRectangle).Width) / 2)), static_cast<float>(((-height) + this->_offsetY)), 0.0f, static_cast<float>((sprite->SourceRectangle).Width), static_cast<float>((height - heightOffset)), 12.0f, true));
    (this->_body = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent* { auto __t1 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent>())->__ctor(this->EntityPosition, -4, (-8 + this->_offsetY), 8, 8, 12); (__t1->CollisionTypes = ::ProjectZ::InGame::Things::Values_CollisionTypes::Normal); (__t1->MoveCollision = ([&]() { auto __t2 = this; return ::System::Delegate<void(::ProjectZ::InGame::Things::Values_BodyCollision)>::Method((intptr_t)1658, __t2, [__t2](::ProjectZ::InGame::Things::Values_BodyCollision __a0) -> void { __t2->OnCollision_BodyCollision(__a0); }); }())); (__t1->HoleAbsorb = ([&]() { auto __t3 = this; return ::System::Delegate<void()>::Method((intptr_t)1659, __t3, [__t3]() -> void { __t3->OnHoleAbsorb(); }); }())); (__t1->DragAir = 1.0f); (__t1->Gravity = -0.125f); (__t1->IgnoreHeight = true); return __t1; }()));
    (this->_sprite = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_s_CPosition_Vector2(spriteId, this->EntityPosition, ::Microsoft::Xna::Framework::Vector2(static_cast<float>(((-(sprite->SourceRectangle).Width) / 2)), static_cast<float>(((-(sprite->SourceRectangle).Height) + this->_offsetY)))));
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CRectangle* carryRect = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CRectangle>())->__ctor_CPosition_Rectangle_b(this->EntityPosition, ::Microsoft::Xna::Framework::Rectangle(((-(sprite->SourceRectangle).Width) / 2), (-14 + this->_offsetY), (sprite->SourceRectangle).Width, 14), false);
    if ((!::System::String::IsNullOrEmpty(this->_dialogPath)))
    {
        ([&]() { auto __t4 = ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent::Index; auto __t5 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent* { auto __t7 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent>())->__ctor_CBox_PushableTemplate(collisionBox, ([&]() { auto __t6 = this; return ::System::Delegate<bool(::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType)>::Method((intptr_t)1660, __t6, [__t6](::Microsoft::Xna::Framework::Vector2 __a0, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType __a1) -> bool { return __t6->OnPush(__a0, __a1); }); }())); (__t7->InertiaTime = 50); return __t7; }())); this->AddComponent(__t4, __t5); }());
    }
    ::ProjectZ::InGame::Things::Values_CollisionTypes collisionTypes = (this->_isHeavy ? ::ProjectZ::InGame::Things::Values_CollisionTypes::Normal : static_cast<::ProjectZ::InGame::Things::Values_CollisionTypes>(1025));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_body));
    ([&]() { auto __t8 = ::ProjectZ::InGame::GameObjects::Base::Components::CarriableComponent::Index; auto __t9 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_carriableComponent = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::CarriableComponent* { auto __t13 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::CarriableComponent>())->__ctor(carryRect, ([&]() { auto __t10 = this; return ::System::Delegate<::Microsoft::Xna::Framework::Vector3()>::Method((intptr_t)1661, __t10, [__t10]() -> ::Microsoft::Xna::Framework::Vector3 { return __t10->CarryInit(); }); }()), ([&]() { auto __t11 = this; return ::System::Delegate<bool(::Microsoft::Xna::Framework::Vector3)>::Method((intptr_t)1662, __t11, [__t11](::Microsoft::Xna::Framework::Vector3 __a0) -> bool { return __t11->CarryUpdate(__a0); }); }()), ([&]() { auto __t12 = this; return ::System::Delegate<void(::Microsoft::Xna::Framework::Vector2)>::Method((intptr_t)1663, __t12, [__t12](::Microsoft::Xna::Framework::Vector2 __a0) -> void { __t12->CarryThrow(__a0); }); }())); (__t13->IsHeavy = this->_isHeavy); (__t13->StartGrabbing = ([&]() { auto __t14 = this; return ::System::Delegate<void()>::Method((intptr_t)1664, __t14, [__t14]() -> void { __t14->StartGrabbing(); }); }())); return __t13; }()))); this->AddComponent(__t8, __t9); }());
    ([&]() { auto __t15 = ::ProjectZ::InGame::GameObjects::Base::Components::CollisionComponent::Index; auto __t16 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_collisionComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BoxCollisionComponent>())->__ctor(collisionBox, collisionTypes))); this->AddComponent(__t15, __t16); }());
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent>())->__ctor_UpdateTemplate(([&]() { auto __t17 = this; return ::System::Delegate<void()>::Method((intptr_t)1665, __t17, [__t17]() -> void { __t17->Update(); }); }()))));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DrawCSpriteComponent>())->__ctor(this->_sprite, ::ProjectZ::InGame::Things::Values::LayerPlayer)));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawShadowComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawShadowComponent>())->__ctor(this->_body, this->_sprite)));
    if (this->_isHeavy)
    {
        ([&]() { auto __t18 = ::ProjectZ::InGame::GameObjects::Base::Components::MovingSolidComponent::Index; auto __t19 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_solidComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::MovingSolidComponent>())->__ctor(collisionBox))); this->AddComponent(__t18, __t19); }());
    }
    if ((this->_isPot || this->_isSkull))
    {
        ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* hittableBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, -8.0f, -16.0f, 0.0f, 16.0f, 16.0f, 8.0f, false);
        ([&]() { auto __t20 = ::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent::Index; auto __t21 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_hitComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent>())->__ctor(collisionBox, ([&]() { auto __t22 = this; return ::System::Delegate<::ProjectZ::InGame::Things::Values_HitCollision(::ProjectZ::InGame::GameObjects::Base::GameObject*, ::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::Things::HitType, int32_t, bool)>::Method((intptr_t)1666, __t22, [__t22](::ProjectZ::InGame::GameObjects::Base::GameObject* __a0, ::Microsoft::Xna::Framework::Vector2 __a1, ::ProjectZ::InGame::Things::HitType __a2, int32_t __a3, bool __a4) -> ::ProjectZ::InGame::Things::Values_HitCollision { return __t22->OnHit(__a0, __a1, __a2, __a3, __a4); }); }())))); this->AddComponent(__t20, __t21); }());
    }
    if (this->_isPot2D)
    {
        (this->_carriableComponent->IsInstant = true);
    }
    (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Things::ObjSpriteShadow>())->__ctor_Map_GameObject_i_s(map, static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this), ::ProjectZ::InGame::Things::Values::LayerPlayer, __S(924));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjStone::MakeFlyingStone() -> bool {
    if (((!this->_isAlive) || (!this->_collisionComponent->IsActive)))
    {
        return false;
    }
    (this->_body->IgnoresZ = true);
    (this->_collisionComponent->IsActive = false);
    (this->_carriableComponent->IsActive = false);
    if ((static_cast<::System::Object*>(this->_solidComponent) != static_cast<::System::Object*>(nullptr)))
    {
        (this->_solidComponent->IsActive = false);
    }
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* damageBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, -6.0f, -13.0f, 0.0f, 12.0f, 20.0f, 8.0f, true);
    ([&]() { auto __t1 = ::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent::Index; auto __t2 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent* { auto __t3 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent>())->__ctor(damageBox, ::ProjectZ::InGame::Things::HitType::Enemy, 3); (__t3->OnDamage = ([&]() { auto __t4 = this; return ::System::Delegate<bool()>::Method((intptr_t)1667, __t4, [__t4]() -> bool { return __t4->DamagePlayer(); }); }())); return __t3; }())); this->AddComponent(__t1, __t2); }());
    (this->_damagePlayer = true);
    return true;
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjStone::IsHeavy() -> bool {
    return this->_isHeavy;
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjStone::DamagePlayer() -> bool {
    if (::ProjectZ::InGame::Map::MapManager::ObjLink->HitPlayer_Box_HitType_i_f_i_d_b_b(this->_damageBox->Box, ::ProjectZ::InGame::Things::HitType::Enemy, 2, 1.75f, -1, 0.0, false, false))
    {
        { auto __t1 = this->OnDamagedPlayer; if (__t1 != nullptr) { __t1->Invoke(); } };
        this->OnCollision_0();
        return true;
    }
    return false;
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjStone::ThrowStone(::Microsoft::Xna::Framework::Vector2 direction) -> void {
    (this->_thrown = true);
    (this->_body->VelocityTarget = direction);
    (this->_body->CollisionTypes = ::ProjectZ::InGame::Things::Values_CollisionTypes::None);
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjStone::LetGo() -> void {
    (this->_body->IgnoresZ = false);
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjStone::OnPush(::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType pushType) -> bool {
    if ((pushType == ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType::Impact))
    {
        return false;
    }
    if (((!::ProjectZ::InGame::Things::GameSettings::NoHelperText) && ::System::String::op_Equality(this->_dialogPath, __S(1013))))
    {
        ::ProjectZ::Game1::GameManager->StartDialogPath(this->_dialogPath);
    }
    return false;
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjStone::Update() -> void {
    if ((!this->_thrown))
    {
        return;
    }
    ::ProjectZ::InGame::Things::Values_CollisionTypes collisionType = (::ProjectZ::InGame::Map::Camera::get_ClassicMode() ? static_cast<::ProjectZ::InGame::Things::Values_CollisionTypes>(1048577) : ::ProjectZ::InGame::Things::Values_CollisionTypes::Normal);
    ::ProjectZ::Base::Box outBox = ::ProjectZ::Base::Box::Empty;
    if ((((!this->Map->Is2dMap) && this->Map->Objects->Collision_Box_Box_CollisionTypes_i_i_BoxR(this->_upperBox->Box, ::ProjectZ::Base::Box::Empty, collisionType, 0, this->_body->Level, outBox)) && this->Map->Objects->Collision_Box_Box_CollisionTypes_i_i_BoxR(this->_lowerBox->Box, ::ProjectZ::Base::Box::Empty, collisionType, 0, this->_body->Level, outBox)))
    {
        this->OnCollision_0();
    }
    if (this->_damagePlayer)
    {
        return;
    }
    int32_t damage = 2;
    ::ProjectZ::InGame::Things::Values_HitCollision hitCollision = this->Map->Objects->Hit_GameObject_Vector2_Box_HitType_i_b_b(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this), (this->_damageBox->Box).get_Center(), this->_damageBox->Box, ::ProjectZ::InGame::Things::HitType::ThrownObject, damage, false, true);
    if (((hitCollision != ::ProjectZ::InGame::Things::Values_HitCollision::None) && (hitCollision != ::ProjectZ::InGame::Things::Values_HitCollision::NoneBlocking)))
    {
        this->OnCollision_0();
    }
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjStone::SpawnItem() -> void {
    if (!::System::String::op_Equality(this->_spawnItem, static_cast<::System::String*>(nullptr)))
    {
        ::ProjectZ::InGame::GameObjects::Things::ObjItem* objItem = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Things::ObjItem>())->__ctor_Map_i_i_s_s_s_s_b(this->Map, (this->_spawnPosition).X, (this->_spawnPosition).Y, __S(691), this->_pickupKey, this->_spawnItem, __S(0), false);
        if ((!objItem->IsDead))
        {
            this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(objItem));
        }
        else
        {
            if (::System::String::op_Equality(this->_spawnItem, __S(473)))
            {
                ::ProjectZ::InGame::GameObjects::Dungeon::ObjDungeonFairy* objFairy = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Dungeon::ObjDungeonFairy>())->__ctor_Map_i_i_i_s(this->Map, static_cast<int32_t>(this->EntityPosition->get_X()), static_cast<int32_t>(this->EntityPosition->get_Y()), 0, static_cast<::System::String*>(nullptr));
                this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(objFairy));
            }
        }
    }
    else
    {
        if ((!::System::String::IsNullOrEmpty(this->_pickupKey)))
        {
            ::ProjectZ::Game1::GameManager->SaveManager->SetString(this->_pickupKey, __S(73));
        }
    }
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjStone::StartGrabbing() -> void {
    if (this->_isThrown)
    {
        (::ProjectZ::InGame::Map::MapManager::ObjLink->CurrentState = ::ProjectZ::InGame::GameObjects::ObjLink_State::Idle);
    }
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjStone::CarryInit() -> ::Microsoft::Xna::Framework::Vector3 {
    this->SpawnItem();
    (this->_collisionComponent->IsActive = false);
    (this->_body->IsActive = false);
    if ((static_cast<::System::Object*>(this->_solidComponent) != static_cast<::System::Object*>(nullptr)))
    {
        (this->_solidComponent->IsActive = false);
    }
    if ((!this->Map->Is2dMap))
    {
        (this->_body->CollisionTypes = ::ProjectZ::InGame::Things::Values_CollisionTypes::None);
    }
    return ::Microsoft::Xna::Framework::Vector3(this->EntityPosition->get_X(), (this->EntityPosition->get_Y() - static_cast<float>(this->_offsetY)), this->EntityPosition->Z);
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjStone::CarryUpdate(::Microsoft::Xna::Framework::Vector3 newPosition) -> bool {
    this->EntityPosition->set_X((newPosition).X);
    if ((!this->Map->Is2dMap))
    {
        this->EntityPosition->set_Y(((newPosition).Y - static_cast<float>(this->_offsetY)));
        (this->EntityPosition->Z = (newPosition).Z);
    }
    else
    {
        this->EntityPosition->set_Y((((newPosition).Y - static_cast<float>(this->_offsetY)) - (newPosition).Z));
        (this->EntityPosition->Z = 0.0f);
    }
    this->EntityPosition->NotifyListeners();
    return true;
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjStone::CarryThrow(::Microsoft::Xna::Framework::Vector2 velocity) -> void {
    (this->_thrown = true);
    (this->_isThrown = true);
    (this->_carriableComponent->Thrown = true);
    (this->_body->IsGrounded = false);
    (this->_body->IsActive = true);
    (this->_body->Velocity = (::Microsoft::Xna::Framework::Vector3((velocity).X, (velocity).Y, 0.0f) * 1.0f));
    (this->_body->Level = ::ProjectZ::InGame::Map::MapStates::GetLevel(::ProjectZ::InGame::Map::MapManager::ObjLink->get_Body()->CurrentFieldState));
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjStone::OnCollision_BodyCollision(::ProjectZ::InGame::Things::Values_BodyCollision direction) -> void {
    if ((((direction & ::ProjectZ::InGame::Things::Values_BodyCollision::Floor) != static_cast<::ProjectZ::InGame::Things::Values_BodyCollision>(0)) || (this->_thrown && this->Map->Is2dMap)))
    {
        this->OnCollision_0();
    }
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjStone::OnCollision_0() -> void {
    if ((!this->_isAlive))
    {
        return;
    }
    if (this->OnSpinyBeetle)
    {
        this->SpinyBeetle->set_ObjectDestroyed(true);
    }
    if (::System::Obj_HasFlag(this->_body->CurrentFieldState, ::ProjectZ::InGame::Map::MapStates_FieldStates::DeepWater))
    {
        ::ProjectZ::InGame::GameObjects::Effects::ObjAnimator* fallAnimation = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Effects::ObjAnimator>())->__ctor_Map_i_i_i_s_s_b(this->Map, static_cast<int32_t>(((this->_body->Position->get_X() + this->_body->get_OffsetX()) + (this->_body->get_Width() / 2.0f))), static_cast<int32_t>(((this->_body->Position->get_Y() + this->_body->get_OffsetY()) + (this->_body->get_Height() / 2.0f))), ::ProjectZ::InGame::Things::Values::LayerPlayer, __S(693), __S(96), true);
        this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(fallAnimation));
    }
    else
    {
        if (this->_potMessage)
        {
            ::ProjectZ::Game1::GameManager->StartDialogPath(__S(1639));
        }
        ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f((this->_isHeavy ? __S(927) : __S(1157)), true, 1.0f, 0.0f, false, 0.0f);
        this->SpawnParticles(this->EntityPosition->ToVector3());
        if (this->_isHeavy)
        {
            this->SpawnParticles(::Microsoft::Xna::Framework::Vector3(this->EntityPosition->get_X(), this->EntityPosition->get_Y(), (this->EntityPosition->Z + 12.0f)));
        }
    }
    if ((!this->NoRespawn))
    {
        this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Things::ObjStoneRespawner>())->__ctor(this->Map, this->_baseX, this->_baseY, this->_spriteId, this->_spawnItem, this->_pickupKey, this->_dialogPath, this->_isHeavy, this->_potMessage, this->FromObjSpawner, this->_itemRespawns)));
    }
    if ((this->OnSpinyBeetle && (::ProjectZ::Game1::RandomNumber->Next(0, 5) == 0)))
    {
        ::ProjectZ::InGame::GameObjects::Dungeon::ObjDungeonFairy* objFairy = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Dungeon::ObjDungeonFairy>())->__ctor_Map_i_i_i_s(this->Map, static_cast<int32_t>(this->EntityPosition->get_X()), static_cast<int32_t>(this->EntityPosition->get_Y()), 0, static_cast<::System::String*>(nullptr));
        this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(objFairy));
    }
    this->Map->Objects->DeleteObjects->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
    (this->_isAlive = false);
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjStone::OnHoleAbsorb() -> void {
    if ((!this->_isAlive))
    {
        return;
    }
    if ((!this->NoRespawn))
    {
        this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Things::ObjStoneRespawner>())->__ctor(this->Map, this->_baseX, this->_baseY, this->_spriteId, this->_spawnItem, this->_pickupKey, this->_dialogPath, this->_isHeavy, this->_potMessage, this->FromObjSpawner, this->_itemRespawns)));
    }
    this->Map->Objects->DeleteObjects->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
    ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(695), true, 1.0f, 0.0f, false, 0.0f);
    ::ProjectZ::InGame::GameObjects::Effects::ObjAnimator* fallAnimation = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Effects::ObjAnimator>())->__ctor_Map_i_i_i_s_s_b(this->Map, 0, 0, ::ProjectZ::InGame::Things::Values::LayerBottom, __S(696), __S(96), true);
    fallAnimation->EntityPosition->Set_Vector2(::Microsoft::Xna::Framework::Vector2((((this->_body->Position->get_X() + this->_body->get_OffsetX()) + (this->_body->get_Width() / 2.0f)) - 5.0f), (((this->_body->Position->get_Y() + this->_body->get_OffsetY()) + (this->_body->get_Height() / 2.0f)) - 5.0f)));
    this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(fallAnimation));
    (this->_isAlive = false);
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjStone::SpawnParticles(::Microsoft::Xna::Framework::Vector3 position) -> void {
    float diff = 200.0f;
    float mult = 0.125f;
    ::Microsoft::Xna::Framework::Vector3 bodyVelocity = ::Microsoft::Xna::Framework::Vector3(((this->_body->Velocity).X * mult), ((this->_body->Velocity).Y * mult), 1.25f);
    if (this->Map->Is2dMap)
    {
        if (((this->_body->VelocityCollision & ::ProjectZ::InGame::Things::Values_BodyCollision::Horizontal) != static_cast<::ProjectZ::InGame::Things::Values_BodyCollision>(0)))
        {
            ((bodyVelocity).X = ((-(bodyVelocity).X) * 0.5f));
        }
        if (((this->_body->VelocityCollision & ::ProjectZ::InGame::Things::Values_BodyCollision::Vertical) != static_cast<::ProjectZ::InGame::Things::Values_BodyCollision>(0)))
        {
            ((bodyVelocity).Y = ((-(bodyVelocity).Y) * 0.5f));
        }
    }
    int32_t rndMin = 50;
    int32_t rndMax = 75;
    ::Microsoft::Xna::Framework::Vector3 vector0 = ::Microsoft::Xna::Framework::Vector3{};
    ::Microsoft::Xna::Framework::Vector3 vector1 = ::Microsoft::Xna::Framework::Vector3{};
    ::Microsoft::Xna::Framework::Vector3 vector2 = ::Microsoft::Xna::Framework::Vector3{};
    ::Microsoft::Xna::Framework::Vector3 vector3 = ::Microsoft::Xna::Framework::Vector3{};
    if (this->Map->Is2dMap)
    {
        ((bodyVelocity).Y = 0.0f);
        ((bodyVelocity).Z = 0.0f);
        (rndMin = 55);
        (vector0 = ((::Microsoft::Xna::Framework::Vector3(-0.25f, -3.0f, 0.0f) * static_cast<float>(::ProjectZ::Game1::RandomNumber->Next(rndMin, rndMax))) / diff));
        (vector1 = ((::Microsoft::Xna::Framework::Vector3(-0.75f, -2.75f, 0.0f) * static_cast<float>(::ProjectZ::Game1::RandomNumber->Next(rndMin, rndMax))) / diff));
        (vector2 = ((::Microsoft::Xna::Framework::Vector3(0.25f, -3.0f, 0.0f) * static_cast<float>(::ProjectZ::Game1::RandomNumber->Next(rndMin, rndMax))) / diff));
        (vector3 = ((::Microsoft::Xna::Framework::Vector3(0.75f, -2.75f, 0.0f) * static_cast<float>(::ProjectZ::Game1::RandomNumber->Next(rndMin, rndMax))) / diff));
    }
    else
    {
        (vector0 = ((::Microsoft::Xna::Framework::Vector3(-1.0f, -1.0f, 0.0f) * static_cast<float>(::ProjectZ::Game1::RandomNumber->Next(rndMin, rndMax))) / diff));
        (vector1 = ((::Microsoft::Xna::Framework::Vector3(-1.0f, 0.0f, 0.0f) * static_cast<float>(::ProjectZ::Game1::RandomNumber->Next(rndMin, rndMax))) / diff));
        (vector2 = ((::Microsoft::Xna::Framework::Vector3(1.0f, -1.0f, 0.0f) * static_cast<float>(::ProjectZ::Game1::RandomNumber->Next(rndMin, rndMax))) / diff));
        (vector3 = ((::Microsoft::Xna::Framework::Vector3(1.0f, 0.0f, 0.0f) * static_cast<float>(::ProjectZ::Game1::RandomNumber->Next(rndMin, rndMax))) / diff));
    }
    (vector0 += bodyVelocity);
    (vector1 += bodyVelocity);
    (vector2 += bodyVelocity);
    (vector3 += bodyVelocity);
    ::ProjectZ::InGame::GameObjects::Things::ObjSmallStone* stone0 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Things::ObjSmallStone>())->__ctor(this->Map, (static_cast<int32_t>((position).X) - 2), ((static_cast<int32_t>((position).Y) - 13) + this->_offsetY), static_cast<int32_t>((position).Z), vector0, true, 0);
    ::ProjectZ::InGame::GameObjects::Things::ObjSmallStone* stone1 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Things::ObjSmallStone>())->__ctor(this->Map, (static_cast<int32_t>((position).X) - 1), ((static_cast<int32_t>((position).Y) - 8) + this->_offsetY), static_cast<int32_t>((position).Z), vector1, true, 0);
    ::ProjectZ::InGame::GameObjects::Things::ObjSmallStone* stone2 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Things::ObjSmallStone>())->__ctor(this->Map, (static_cast<int32_t>((position).X) + 3), ((static_cast<int32_t>((position).Y) - 13) + this->_offsetY), static_cast<int32_t>((position).Z), vector2, false, 0);
    ::ProjectZ::InGame::GameObjects::Things::ObjSmallStone* stone3 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Things::ObjSmallStone>())->__ctor(this->Map, (static_cast<int32_t>((position).X) + 2), ((static_cast<int32_t>((position).Y) - 8) + this->_offsetY), static_cast<int32_t>((position).Z), vector3, false, 0);
    this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(stone0));
    this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(stone1));
    this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(stone2));
    this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(stone3));
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjStone::OnHit(::ProjectZ::InGame::GameObjects::Base::GameObject* gameObject, ::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::Things::HitType hitType, int32_t damage, bool pieceOfPower) -> ::ProjectZ::InGame::Things::Values_HitCollision {
    if ((this->OnSpinyBeetle && ((hitType & ::ProjectZ::InGame::Things::HitType::Boomerang) != static_cast<::ProjectZ::InGame::Things::HitType>(0))))
    {
        return ::ProjectZ::InGame::Things::Values_HitCollision::Blocking;
    }
    else
    {
        if (((((this->_isSkull && this->OnSpinyBeetle) && ::ProjectZ::InGame::Things::GameSettings::SwBreakPots) && ((hitType & ::ProjectZ::InGame::Things::HitType::SwordShot) != static_cast<::ProjectZ::InGame::Things::HitType>(0))) && (static_cast<::System::Object*>(::ProjectZ::Game1::GameManager->GetItem(__S(407))) != static_cast<::System::Object*>(nullptr))))
        {
            this->OnCollision_0();
            this->SpawnItem();
            (this->IsDead = true);
            return ::ProjectZ::InGame::Things::Values_HitCollision::Blocking;
        }
        else
        {
            if ((::ProjectZ::InGame::Things::GameSettings::SwBreakPots && (((hitType & ::ProjectZ::InGame::Things::HitType::Sword2) != static_cast<::ProjectZ::InGame::Things::HitType>(0)) || ((static_cast<::System::Object*>(::ProjectZ::Game1::GameManager->GetItem(__S(407))) != static_cast<::System::Object*>(nullptr)) && (((hitType & ::ProjectZ::InGame::Things::HitType::SwordShot) != static_cast<::ProjectZ::InGame::Things::HitType>(0)) || ((hitType & ::ProjectZ::InGame::Things::HitType::PegasusBootsSword) != static_cast<::ProjectZ::InGame::Things::HitType>(0)))))))
            {
                this->OnCollision_0();
                this->SpawnItem();
                (this->IsDead = true);
                return ::ProjectZ::InGame::Things::Values_HitCollision::Enemy;
            }
        }
    }
    return ::ProjectZ::InGame::Things::Values_HitCollision::None;
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjStone::get_CollideComponent() -> ::ProjectZ::InGame::GameObjects::Base::Components::BoxCollisionComponent* {
    return this->_collisionComponent;
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjStone::get_Sprite() -> ::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite* {
    return this->_sprite;
}

// ---- MariaBeachSequence.cs
auto ::ProjectZ::InGame::Overlay::Sequences::MarinBeachSequence::__ctor() -> ::ProjectZ::InGame::Overlay::Sequences::MarinBeachSequence* {
    this->_seagulls = ::System::Array<::ProjectZ::InGame::Overlay::Sequences::MarinBeachSequence_Seagull>::New(2);
    this->_smallSeagulls = ::System::Array<::ProjectZ::InGame::Overlay::Sequences::MarinBeachSequence_Seagull>::New(5);
    this->beach_sequence_sky_red = 66;
    this->beach_sequence_sky_grn = 89;
    this->beach_sequence_sky_blu = 254;
    this->::ProjectZ::InGame::Overlay::Sequences::GameSequence::__ctor();
    ::System::String* modFile = ::System::IO::Path::Combine(::ProjectZ::InGame::Things::Values::get_PathLAHDMods(), __S(306));
    ::ProjectZ::InGame::Things::ModFile::Parse(modFile, static_cast<::System::Object*>(this));
    (this->_beachSkyColor = ::Microsoft::Xna::Framework::Color(this->beach_sequence_sky_red, this->beach_sequence_sky_grn, this->beach_sequence_sky_blu));
    (this->_sequenceWidth = 320);
    (this->_sequenceHeight = 176);
    (this->_usePixelGrid = true);
    return this;
}

auto ::ProjectZ::InGame::Overlay::Sequences::MarinBeachSequence::OnStart() -> void {
    this->Sprites->Clear();
    this->SpriteDict->Clear();
    int32_t top = 48;
    int32_t center = 160;
    this->Sprites->Add(static_cast<::ProjectZ::InGame::Overlay::Sequences::SeqDrawable*>((::System::gc_alloc<::ProjectZ::InGame::Overlay::Sequences::SeqColor>())->__ctor(::Microsoft::Xna::Framework::Rectangle(0, 0, this->_sequenceWidth, top), this->_beachSkyColor, 0)));
    this->Sprites->Add(static_cast<::ProjectZ::InGame::Overlay::Sequences::SeqDrawable*>((::System::gc_alloc<::ProjectZ::InGame::Overlay::Sequences::SeqSprite>())->__ctor(__S(307), ::Microsoft::Xna::Framework::Vector2(0.0f, static_cast<float>(top)), 0, false)));
    this->Sprites->Add(static_cast<::ProjectZ::InGame::Overlay::Sequences::SeqDrawable*>((::System::gc_alloc<::ProjectZ::InGame::Overlay::Sequences::SeqSprite>())->__ctor(__S(308), ::Microsoft::Xna::Framework::Vector2(56.0f, static_cast<float>((top + 32))), 2, false)));
    this->Sprites->Add(static_cast<::ProjectZ::InGame::Overlay::Sequences::SeqDrawable*>((::System::gc_alloc<::ProjectZ::InGame::Overlay::Sequences::SeqSprite>())->__ctor(__S(308), ::Microsoft::Xna::Framework::Vector2(208.0f, static_cast<float>((top + 32))), 2, false)));
    {
        int32_t i = 0;
        for (; (i < 20); (i++))
        {
            this->Sprites->Add(static_cast<::ProjectZ::InGame::Overlay::Sequences::SeqDrawable*>((::System::gc_alloc<::ProjectZ::InGame::Overlay::Sequences::SeqAnimation>())->__ctor(__S(309), __S(310), ::Microsoft::Xna::Framework::Vector2(static_cast<float>((i * 16)), static_cast<float>((top + 56))), 1)));
            this->Sprites->Add(static_cast<::ProjectZ::InGame::Overlay::Sequences::SeqDrawable*>((::System::gc_alloc<::ProjectZ::InGame::Overlay::Sequences::SeqAnimation>())->__ctor(__S(309), __S(311), ::Microsoft::Xna::Framework::Vector2(static_cast<float>((i * 16)), static_cast<float>((top + 72))), 1)));
        }
    }
    (this->_aniLink = ([&]() -> ::ProjectZ::InGame::Overlay::Sequences::SeqAnimation* { auto __t1 = (::System::gc_alloc<::ProjectZ::InGame::Overlay::Sequences::SeqAnimation>())->__ctor(__S(312), __S(313), ::Microsoft::Xna::Framework::Vector2(static_cast<float>((center - 14)), static_cast<float>((top + 92))), 1); (__t1->Shader = ::ProjectZ::InGame::Graphics::Resources::ColorShader); (__t1->Color = ::ProjectZ::Game1::GameManager->get_CloakColor()); return __t1; }()));
    this->AddDrawable(__S(314), static_cast<::ProjectZ::InGame::Overlay::Sequences::SeqDrawable*>(this->_aniLink));
    (this->_aniMarin = (::System::gc_alloc<::ProjectZ::InGame::Overlay::Sequences::SeqAnimation>())->__ctor(__S(315), __S(313), ::Microsoft::Xna::Framework::Vector2(static_cast<float>((center + 1)), static_cast<float>((top + 92))), 1));
    this->AddDrawable(__S(316), static_cast<::ProjectZ::InGame::Overlay::Sequences::SeqDrawable*>(this->_aniMarin));
    (this->_seagulls->at(0) = ([&]() -> ::ProjectZ::InGame::Overlay::Sequences::MarinBeachSequence_Seagull { auto __t2 = ::ProjectZ::InGame::Overlay::Sequences::MarinBeachSequence_Seagull{}; (__t2.Position = ::Microsoft::Xna::Framework::Vector2(static_cast<float>((center - 90)), static_cast<float>((top - 48)))); (__t2.Direction = ::Microsoft::Xna::Framework::Vector2(0.5f, 0.25f)); (__t2.GlideCounter = 1500.0f); return __t2; }()));
    (this->_seagulls->at(1) = ([&]() -> ::ProjectZ::InGame::Overlay::Sequences::MarinBeachSequence_Seagull { auto __t3 = ::ProjectZ::InGame::Overlay::Sequences::MarinBeachSequence_Seagull{}; (__t3.Position = ::Microsoft::Xna::Framework::Vector2(static_cast<float>((center + 64)), static_cast<float>(top))); (__t3.Direction = ::Microsoft::Xna::Framework::Vector2(-0.5f, 0.2f)); (__t3.GlideCounter = 2500.0f); return __t3; }()));
    this->Sprites->Add(static_cast<::ProjectZ::InGame::Overlay::Sequences::SeqDrawable*>(((this->_seagulls->at(0)).Animation = (::System::gc_alloc<::ProjectZ::InGame::Overlay::Sequences::SeqAnimation>())->__ctor(__S(317), __S(318), (this->_seagulls->at(0)).Position, 1))));
    this->Sprites->Add(static_cast<::ProjectZ::InGame::Overlay::Sequences::SeqDrawable*>(((this->_seagulls->at(1)).Animation = (::System::gc_alloc<::ProjectZ::InGame::Overlay::Sequences::SeqAnimation>())->__ctor(__S(317), __S(318), (this->_seagulls->at(1)).Position, 1))));
    (this->_seagullCenter = ::Microsoft::Xna::Framework::Vector2(static_cast<float>(center), static_cast<float>((top + 38))));
    {
        int32_t i = 0;
        for (; (i < this->_smallSeagulls->get_Length()); (i++))
        {
            int32_t posX = (::ProjectZ::Game1::RandomNumber->Next(0, 32) - 16);
            int32_t posY = ::ProjectZ::Game1::RandomNumber->Next(0, 12);
            (this->_smallSeagulls->at(i) = ([&]() -> ::ProjectZ::InGame::Overlay::Sequences::MarinBeachSequence_Seagull { auto __t4 = ::ProjectZ::InGame::Overlay::Sequences::MarinBeachSequence_Seagull{}; (__t4.Position = ::Microsoft::Xna::Framework::Vector2(((this->_seagullCenter).X + static_cast<float>(posX)), ((this->_seagullCenter).Y + static_cast<float>(posY)))); (__t4.Direction = ::Microsoft::Xna::Framework::Vector2(0.5f, 0.25f)); return __t4; }()));
            this->Sprites->Add(static_cast<::ProjectZ::InGame::Overlay::Sequences::SeqDrawable*>(((this->_smallSeagulls->at(i)).Animation = ([&]() -> ::ProjectZ::InGame::Overlay::Sequences::SeqAnimation* { auto __t5 = (::System::gc_alloc<::ProjectZ::InGame::Overlay::Sequences::SeqAnimation>())->__ctor(__S(319), __S(96), (this->_smallSeagulls->at(i)).Position, (i + 1)); (__t5->RoundPosition = true); return __t5; }()))));
            (this->_smallSeagulls->at(i)).Animation->Animator->SetTime(static_cast<double>(::ProjectZ::Game1::RandomNumber->Next(0, (this->_smallSeagulls->at(i)).Animation->Animator->get_CurrentFrame()->get_FrameTime())));
        }
    }
    ::ProjectZ::Game1::GameManager->SaveManager->SetString(__S(320), __S(7));
    ::ProjectZ::Game1::GameManager->StartDialogPath(__S(320));
    this->::ProjectZ::InGame::Overlay::Sequences::GameSequence::OnStart();
}

auto ::ProjectZ::InGame::Overlay::Sequences::MarinBeachSequence::Update() -> void {
    this->::ProjectZ::InGame::Overlay::Sequences::GameSequence::Update();
    this->UpdateSeagulls();
}

auto ::ProjectZ::InGame::Overlay::Sequences::MarinBeachSequence::UpdateSeagulls() -> void {
    (this->_birdSoundCounter -= ::ProjectZ::Game1::DeltaTime);
    if ((this->_birdSoundCounter < 0.0f))
    {
        (this->_birdSoundCounter += static_cast<float>(::ProjectZ::Game1::RandomNumber->Next(1000, 3500)));
        ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(284), true, 1.0f, 0.0f, false, 0.0f);
    }
    (this->_shoreSoundCounter -= ::ProjectZ::Game1::DeltaTime);
    if ((this->_shoreSoundCounter < 0.0f))
    {
        (this->_shoreSoundCounter += 3500.0f);
        ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(285), true, 1.0f, 0.0f, false, 0.0f);
    }
    {
        int32_t i = 0;
        for (; (i < this->_smallSeagulls->get_Length()); (i++))
        {
            ((this->_smallSeagulls->at(i)).GlideCounter -= ::ProjectZ::Game1::DeltaTime);
            if (((this->_smallSeagulls->at(i)).GlideCounter < 0.0f))
            {
                ((this->_smallSeagulls->at(i)).GlideCounter = static_cast<float>(::ProjectZ::Game1::RandomNumber->Next(500, 1250)));
                if ((::ProjectZ::Game1::RandomNumber->Next(0, 4) == 0))
                {
                    (((this->_smallSeagulls->at(i)).Direction).X *= 0.25f);
                    (((this->_smallSeagulls->at(i)).Direction).Y = 0.1f);
                    (this->_smallSeagulls->at(i)).Animation->Animator->Play_s(__S(318));
                }
                else
                {
                    ::Microsoft::Xna::Framework::Vector2 centerDirection = (this->_seagullCenter - (this->_smallSeagulls->at(i)).Position);
                    if ((centerDirection != ::Microsoft::Xna::Framework::Vector2::get_Zero()))
                    {
                        float distance = ::Microsoft::Xna::Framework::MathHelper::Clamp((1.0f - ((centerDirection).Length() / 48.0f)), 0.0f, 1.0f);
                        float radiant = (::System::MathF::Atan2((centerDirection).Y, (centerDirection).X) + ((3.1415927f - (static_cast<float>(::ProjectZ::Game1::RandomNumber->Next(0, 628)) / 100.0f)) * distance));
                        ((this->_smallSeagulls->at(i)).Direction = (::Microsoft::Xna::Framework::Vector2(::System::MathF::Cos(radiant), ::System::MathF::Sin(radiant)) * (static_cast<float>(::ProjectZ::Game1::RandomNumber->Next(8, 15)) / 100.0f)));
                    }
                    (this->_smallSeagulls->at(i)).Animation->Animator->Play_s(__S(96));
                }
            }
            (((this->_smallSeagulls->at(i)).Direction).X *= static_cast<float>(::System::Math::Pow(0.9900000095367432, static_cast<double>(::ProjectZ::Game1::TimeMultiplier))));
            ((this->_smallSeagulls->at(i)).Position += ((this->_smallSeagulls->at(i)).Direction * ::ProjectZ::Game1::TimeMultiplier));
            ((this->_smallSeagulls->at(i)).Animation->Position = (this->_smallSeagulls->at(i)).Position);
        }
    }
    {
        int32_t i = 0;
        for (; (i < this->_seagulls->get_Length()); (i++))
        {
            if (((this->_seagulls->at(i)).GlideCounter > 0.0f))
            {
                ((this->_seagulls->at(i)).GlideCounter -= ::ProjectZ::Game1::DeltaTime);
                if (((this->_seagulls->at(i)).GlideCounter <= 0.0f))
                {
                    (((this->_seagulls->at(i)).Direction).Y = (-((this->_seagulls->at(i)).Direction).Y));
                    (this->_seagulls->at(i)).Animation->Animator->Play_s(__S(96));
                }
            }
            ((this->_seagulls->at(i)).Position += ((this->_seagulls->at(i)).Direction * ::ProjectZ::Game1::TimeMultiplier));
            ((this->_seagulls->at(i)).Animation->Position = (this->_seagulls->at(i)).Position);
        }
    }
}

// ---- AchievementsPage.cs
auto ::ProjectZ::InGame::Pages::AchievementsPage::__ctor(int32_t width, int32_t height) -> ::ProjectZ::InGame::Pages::AchievementsPage* {
    this->_achievement = ::System::Array<::ProjectZ::InGame::Interface::InterfaceAchievement*>::New(::ProjectZ::InGame::SaveLoad::AchievementManager::Count);
    this->_images = ::System::Array<::Microsoft::Xna::Framework::Graphics::Texture2D*>::New(::ProjectZ::InGame::SaveLoad::AchievementManager::Count);
    this->_descriptions = ::System::Array2<::System::String*>::New(::ProjectZ::InGame::SaveLoad::AchievementManager::Count, 2);
    this->_repeatDelay = 500.0f;
    this->_repeatFrequency = 125.0f;
    this->::ProjectZ::InGame::Interface::InterfacePage::__ctor();
    int32_t itemWidth = 320;
    int32_t itemHeight = 50;
    ::Microsoft::Xna::Framework::Point saveButtonRec = ::Microsoft::Xna::Framework::Point(204, 32);
    this->AchievementsSetup();
    (this->_mainLayout = ([&]() -> ::ProjectZ::InGame::Interface::InterfaceListLayout* { auto __t1 = (::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceListLayout>())->__ctor(); (__t1->Size = ::Microsoft::Xna::Framework::Point(width, (height - 12))); (__t1->Selectable = true); return __t1; }()));
    int32_t headerHeight = static_cast<int32_t>((static_cast<double>(height) * ::ProjectZ::InGame::Things::Values::MenuHeaderSize));
    int32_t counterWidth = 90;
    ::ProjectZ::InGame::Interface::InterfaceListLayout* headerLayout = ([&]() -> ::ProjectZ::InGame::Interface::InterfaceListLayout* { auto __t2 = (::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceListLayout>())->__ctor(); (__t2->Size = ::Microsoft::Xna::Framework::Point(itemWidth, headerHeight)); (__t2->ContentAlignment = ::ProjectZ::InGame::Interface::InterfaceElement_Gravities::Left); (__t2->HorizontalMode = true); return __t2; }());
    headerLayout->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(([&]() -> ::ProjectZ::InGame::Interface::InterfaceLabel* { auto __t3 = (::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceLabel>())->__ctor_s_Point_Point(__S(0), ::Microsoft::Xna::Framework::Point(counterWidth, headerHeight), ::Microsoft::Xna::Framework::Point(0, 0)); (__t3->Translate = false); return __t3; }())));
    headerLayout->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>((::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceLabel>())->__ctor_SpriteFont_s_Point_Point(::ProjectZ::InGame::Graphics::Resources::GameHeaderFont, __S(3196), ::Microsoft::Xna::Framework::Point((itemWidth - (counterWidth * 2)), headerHeight), ::Microsoft::Xna::Framework::Point(0, 0))));
    (this->_counterLabel = ([&]() -> ::ProjectZ::InGame::Interface::InterfaceLabel* { auto __t4 = (::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceLabel>())->__ctor_s_Point_Point(__S(0), ::Microsoft::Xna::Framework::Point(counterWidth, headerHeight), ::Microsoft::Xna::Framework::Point(0, 11)); (__t4->Translate = false); __t4->set_TextScale(((::ProjectZ::Game1::UiScale > 2) ? 0.8f : 1.0f)); __t4->set_TextAlignment(static_cast<::ProjectZ::InGame::Interface::InterfaceElement_Gravities>(20)); return __t4; }()));
    headerLayout->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(this->_counterLabel));
    this->_mainLayout->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(headerLayout));
    (this->_contentLayout = ([&]() -> ::ProjectZ::InGame::Interface::InterfaceListLayout* { auto __t5 = (::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceListLayout>())->__ctor(); (__t5->Size = ::Microsoft::Xna::Framework::Point(width, (static_cast<int32_t>((static_cast<double>(height) * ::ProjectZ::InGame::Things::Values::MenuContentSize)) - 12))); (__t5->Selectable = true); (__t5->ContentAlignment = ::ProjectZ::InGame::Interface::InterfaceElement_Gravities::Top); (__t5->Scrollable = true); return __t5; }()));
    {
        int32_t i = 0;
        for (; (i < ::ProjectZ::InGame::SaveLoad::AchievementManager::Count); (i++))
        {
            this->_contentLayout->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>((this->_achievement->at(i) = (::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceAchievement>())->__ctor_Point_Point_Texture2D_s_s_b_b(::Microsoft::Xna::Framework::Point(itemWidth, itemHeight), ::Microsoft::Xna::Framework::Point(0, 3), this->_images->at(i), this->_descriptions->at(i, 0), this->_descriptions->at(i, 1), false, ::ProjectZ::InGame::SaveLoad::AchievementManager::IsEarned(i)))));
        }
    }
    (this->_bottomBar = ([&]() -> ::ProjectZ::InGame::Interface::InterfaceListLayout* { auto __t6 = (::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceListLayout>())->__ctor(); (__t6->Size = ::Microsoft::Xna::Framework::Point((saveButtonRec).X, static_cast<int32_t>((static_cast<double>(height) * ::ProjectZ::InGame::Things::Values::MenuFooterSize)))); (__t6->HorizontalMode = true); (__t6->Selectable = true); return __t6; }()));
    this->_bottomBar->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>((::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceButton>())->__ctor_Point_Point_s_BFunction(::Microsoft::Xna::Framework::Point(100, 18), ::Microsoft::Xna::Framework::Point(2, 0), __S(3197), ::System::Delegate<void(::ProjectZ::InGame::Interface::InterfaceElement*)>::New({}, [=](::ProjectZ::InGame::Interface::InterfaceElement* element) -> void
        {
            ::ProjectZ::Game1::UiPageManager->PopPage(static_cast<::System::Collections::Generic::Dictionary<::System::String*, ::System::Object*>*>(nullptr), ::ProjectZ::InGame::Pages::PageManager_TransitionAnimation::RightToLeft, ::ProjectZ::InGame::Pages::PageManager_TransitionAnimation::RightToLeft, false);
            return;
        }))));
    this->_bottomBar->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>((::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceButton>())->__ctor_Point_Point_s_BFunction(::Microsoft::Xna::Framework::Point(100, 18), ::Microsoft::Xna::Framework::Point(2, 0), __S(3198), ::System::Delegate<void(::ProjectZ::InGame::Interface::InterfaceElement*)>::New({}, [=](::ProjectZ::InGame::Interface::InterfaceElement* element) -> void
        {
            ::ProjectZ::Game1::UiPageManager->ChangePage_Type(::System::TypeOf<::ProjectZ::InGame::Pages::AchievementsResetPage>());
            return;
        }))));
    this->_mainLayout->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(this->_contentLayout));
    this->_mainLayout->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(this->_bottomBar));
    (this->PageLayout = static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(this->_mainLayout));
    this->UpdateCounter();
    return this;
}

auto ::ProjectZ::InGame::Pages::AchievementsPage::AchievementsSetup() -> void {
    bool forceEnglish = ::System::String::op_Equality(::ProjectZ::Game1::LanguageManager->CurrentLanguageCode, __S(56));
    {
        int32_t i = 0;
        for (; (i < ::ProjectZ::InGame::SaveLoad::AchievementManager::Count); (i++))
        {
            (this->_images->at(i) = ::ProjectZ::InGame::Graphics::Resources::GetTexture(::System::String::Concat(::System::String::Concat(__S(57), ::System::Prim<int32_t>::ToString(i)), __S(58))));
            (this->_descriptions->at(i, 0) = ::ProjectZ::Game1::LanguageManager->GetString(::System::String::Concat(__S(59), ::System::Prim<int32_t>::ToString(i)), __S(38), false, forceEnglish));
            (this->_descriptions->at(i, 1) = ::ProjectZ::Game1::LanguageManager->GetString(::System::String::Concat(__S(3199), ::System::Prim<int32_t>::ToString(i)), __S(38), false, false));
        }
    }
}

auto ::ProjectZ::InGame::Pages::AchievementsPage::RefreshStrings() -> void {
    this->AchievementsSetup();
    {
        int32_t i = 0;
        for (; (i < this->_achievement->get_Length()); (i++))
        {
            this->_achievement->at(i)->SetTitle(this->_descriptions->at(i, 0));
            this->_achievement->at(i)->SetDescription(this->_descriptions->at(i, 1));
        }
    }
}

auto ::ProjectZ::InGame::Pages::AchievementsPage::OnLoad(::System::Collections::Generic::Dictionary<::System::String*, ::System::Object*>* intent) -> void {
    this->RefreshAchievedStates();
    if ((!this->_firstLoad))
    {
        (this->_firstLoad = true);
        this->_bottomBar->Deselect(false);
        this->_bottomBar->Select(::ProjectZ::InGame::Interface::InterfaceElement_Directions::Left, false);
        this->_bottomBar->Deselect(false);
        this->PageLayout->Deselect(false);
        this->PageLayout->Select(::ProjectZ::InGame::Interface::InterfaceElement_Directions::Top, false);
    }
    this->UpdateCounter();
}

auto ::ProjectZ::InGame::Pages::AchievementsPage::OnReturn(::System::Collections::Generic::Dictionary<::System::String*, ::System::Object*>* intent) -> void {
    this->::ProjectZ::InGame::Interface::InterfacePage::OnReturn(intent);
    this->RefreshAchievedStates();
}

auto ::ProjectZ::InGame::Pages::AchievementsPage::RefreshAchievedStates() -> void {
    {
        int32_t i = 0;
        for (; (i < this->_achievement->get_Length()); (i++))
        {
            this->_achievement->at(i)->set_Achieved(::ProjectZ::InGame::SaveLoad::AchievementManager::IsEarned(i));
        }
    }
    this->UpdateCounter();
}

auto ::ProjectZ::InGame::Pages::AchievementsPage::UpdateCounter() -> void {
    int32_t earned = 0;
    {
        int32_t i = 0;
        for (; (i < ::ProjectZ::InGame::SaveLoad::AchievementManager::Count); (i++))
        {
            if (::ProjectZ::InGame::SaveLoad::AchievementManager::IsEarned(i))
            {
                (earned++);
            }
        }
    }
    ::System::String* earnedText = ::ProjectZ::Game1::LanguageManager->GetString(__S(60), __S(38), false, false);
    this->_counterLabel->SetText(::System::String::Concat(::System::String::Concat(::System::String::Concat(::System::String::Concat(earnedText, __S(61)), ::System::ToStr(earned)), __S(379)), ::System::ToStr(::ProjectZ::InGame::SaveLoad::AchievementManager::Count)));
}

auto ::ProjectZ::InGame::Pages::AchievementsPage::Update(::ProjectZ::InGame::Controls::CButtons pressedButtons, ::Microsoft::Xna::Framework::GameTime* gameTime) -> void {
    std::function<void()> ResetRepeat;
    this->::ProjectZ::InGame::Interface::InterfacePage::Update(pressedButtons, gameTime);
    this->_counterLabel->set_TextScale(((::ProjectZ::Game1::UiScale > 2) ? 0.8f : 1.0f));
    ResetRepeat = [&]() -> void
    {
        (this->_hasRepeat = false);
        (this->_repeatActive = false);
        (this->_repeatCounter = 0.0f);
        return;
    };
    if (::ProjectZ::InGame::Controls::ControlHandler::ButtonPressed(::ProjectZ::InGame::Controls::ControlHandler::CancelButton, false))
    {
        ::ProjectZ::Game1::UiPageManager->PopPage(static_cast<::System::Collections::Generic::Dictionary<::System::String*, ::System::Object*>*>(nullptr), ::ProjectZ::InGame::Pages::PageManager_TransitionAnimation::RightToLeft, ::ProjectZ::InGame::Pages::PageManager_TransitionAnimation::RightToLeft, false);
        return;
    }
    bool barFocused = (!this->_contentLayout->Selected);
    for (auto __t1 : ::System::iter(*(::ProjectZ::InGame::Pages::AchievementsPage::_scrollButtons)))
    {
        ::ProjectZ::InGame::Controls::CButtons button = __t1.Item1;
        int32_t step = __t1.Item2;
        {
            if ((barFocused && ((button == ::ProjectZ::InGame::Controls::CButtons::Left) || (button == ::ProjectZ::InGame::Controls::CButtons::Right))))
            {
                continue;
            }
            if (::ProjectZ::InGame::Controls::ControlHandler::ButtonPressed(button, false))
            {
                if (this->DoScroll(step))
                {
                    (this->_repeatButton = button);
                    (this->_repeatStep = step);
                    (this->_repeatCounter = 0.0f);
                    (this->_repeatActive = false);
                    (this->_hasRepeat = true);
                }
                else
                {
                    ResetRepeat();
                }
                return;
            }
        }
    }
    if ((barFocused && ((this->_repeatButton == ::ProjectZ::InGame::Controls::CButtons::Left) || (this->_repeatButton == ::ProjectZ::InGame::Controls::CButtons::Right))))
    {
        ResetRepeat();
        return;
    }
    if (((!this->_hasRepeat) || (!::ProjectZ::InGame::Controls::ControlHandler::ButtonDown(this->_repeatButton))))
    {
        ResetRepeat();
        return;
    }
    (this->_repeatCounter += ::ProjectZ::Game1::DeltaTime);
    if ((!this->_repeatActive))
    {
        if ((this->_repeatCounter >= this->_repeatDelay))
        {
            (this->_repeatActive = true);
            (this->_repeatCounter = 0.0f);
            if ((!this->DoScroll(this->_repeatStep)))
            {
                ResetRepeat();
            }
        }
    }
    else
    {
        if ((this->_repeatCounter >= this->_repeatFrequency))
        {
            (this->_repeatCounter -= this->_repeatFrequency);
            if ((!this->DoScroll(this->_repeatStep)))
            {
                ResetRepeat();
            }
        }
    }
}

auto ::ProjectZ::InGame::Pages::AchievementsPage::DoScroll(int32_t step) -> bool {
    int32_t dir = ((step < 0) ? -1 : 1);
    if (this->_contentLayout->Selected)
    {
        if ((this->_contentLayout->MoveSelection(step, true) != 0))
        {
            return true;
        }
        this->FocusBar();
        return false;
    }
    this->FocusContent(((dir > 0) ? ::ProjectZ::InGame::Interface::InterfaceElement_Directions::Top : ::ProjectZ::InGame::Interface::InterfaceElement_Directions::Down));
    return false;
}

auto ::ProjectZ::InGame::Pages::AchievementsPage::FocusBar() -> void {
    this->_contentLayout->Deselect(true);
    this->_mainLayout->SetSelectionIndex(this->_mainLayout->Elements->IndexOf(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(this->_bottomBar)));
    this->_bottomBar->Select(::ProjectZ::InGame::Interface::InterfaceElement_Directions::Top, true);
    ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(41), true, 1.0f, 0.0f, false, 0.0f);
}

auto ::ProjectZ::InGame::Pages::AchievementsPage::FocusContent(::ProjectZ::InGame::Interface::InterfaceElement_Directions edge) -> void {
    this->_bottomBar->Deselect(true);
    this->_mainLayout->SetSelectionIndex(this->_mainLayout->Elements->IndexOf(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(this->_contentLayout)));
    this->_contentLayout->Select(edge, true);
    ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(41), true, 1.0f, 0.0f, false, 0.0f);
}

// ---- ReduxSettingsPage.cs
auto ::ProjectZ::InGame::Pages::ReduxSettingsPage::__ctor(int32_t width, int32_t height, ::Microsoft::Xna::Framework::Content::ContentManager* content) -> ::ProjectZ::InGame::Pages::ReduxSettingsPage* {
    this->::ProjectZ::InGame::Interface::InterfacePage::__ctor();
    (this->_content = content);
    (this->EnableTooltips = true);
    int32_t buttonWidth = 320;
    int32_t buttonHeight = 14;
    int32_t sliderHeight = 12;
    (this->_reduxOptionsList = ([&]() -> ::ProjectZ::InGame::Interface::InterfaceListLayout* { auto __t1 = (::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceListLayout>())->__ctor(); (__t1->Size = ::Microsoft::Xna::Framework::Point(width, (height - 12))); (__t1->Selectable = true); return __t1; }()));
    this->_reduxOptionsList->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>((::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceLabel>())->__ctor_SpriteFont_s_Point_Point(::ProjectZ::InGame::Graphics::Resources::GameHeaderFont, __S(3427), ::Microsoft::Xna::Framework::Point(buttonWidth, static_cast<int32_t>((static_cast<double>(height) * ::ProjectZ::InGame::Things::Values::MenuHeaderSize))), ::Microsoft::Xna::Framework::Point(0, 0))));
    (this->_contentLayout = ([&]() -> ::ProjectZ::InGame::Interface::InterfaceListLayout* { auto __t2 = (::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceListLayout>())->__ctor(); (__t2->Size = ::Microsoft::Xna::Framework::Point(width, (static_cast<int32_t>((static_cast<double>(height) * ::ProjectZ::InGame::Things::Values::MenuContentSize)) - 12))); (__t2->Selectable = true); (__t2->ContentAlignment = ::ProjectZ::InGame::Interface::InterfaceElement_Gravities::Top); (__t2->Scrollable = false); return __t2; }()));
    (this->_sliderMapTeleporter = ([&]() -> ::ProjectZ::InGame::Interface::InterfaceSlider* { auto __t12 = ([&]() { auto __t3 = __S(3428); auto __t4 = buttonWidth; auto __t5 = sliderHeight; auto __t6 = ::Microsoft::Xna::Framework::Point(1, 2); auto __t7 = 0; auto __t8 = 3; auto __t9 = 1; auto __t10 = ::ProjectZ::InGame::Things::GameSettings::MapTeleport; auto __t11 = ::System::Delegate<void(int32_t)>::New({}, [=](int32_t number) -> void
        {
            (::ProjectZ::InGame::Things::GameSettings::MapTeleport = number);
            return;
        }); return (::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceSlider>())->__ctor_s_i_i_Point_i_i_i_i_BFunction(__t3, __t4, __t5, __t6, __t7, __t8, __t9, __t10, __t11); }()); (__t12->SetString = ::System::Delegate<::System::String*(int32_t)>::New({static_cast<::System::Object*>(this)}, [=, this](int32_t number) -> ::System::String*
        {
            return this->MapTeleportSliderAdjustment(number);
        })); return __t12; }()));
    this->_contentLayout->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(this->_sliderMapTeleporter));
    (this->_toggleVariableFont = ::ProjectZ::InGame::Interface::InterfaceToggle::GetToggleButton(::Microsoft::Xna::Framework::Point(buttonWidth, buttonHeight), ::Microsoft::Xna::Framework::Point(5, 2), __S(3429), ::ProjectZ::InGame::Things::GameSettings::VarWidthFont, ::System::Delegate<void(bool)>::New({static_cast<::System::Object*>(this)}, [=, this](bool newState) -> void
        {
            this->PressButtonDialogFontChange(newState);
            return;
        }), ::System::Nullable<::Microsoft::Xna::Framework::Color>(), ::System::Nullable<::Microsoft::Xna::Framework::Color>()));
    this->_contentLayout->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(this->_toggleVariableFont));
    (this->_toggleHelperText = ::ProjectZ::InGame::Interface::InterfaceToggle::GetToggleButton(::Microsoft::Xna::Framework::Point(buttonWidth, buttonHeight), ::Microsoft::Xna::Framework::Point(5, 2), __S(3430), ::ProjectZ::InGame::Things::GameSettings::NoHelperText, ::System::Delegate<void(bool)>::New({static_cast<::System::Object*>(this)}, [=, this](bool newState) -> void
        {
            this->PressButtonToggleHelpers(newState);
            return;
        }), ::System::Nullable<::Microsoft::Xna::Framework::Color>(), ::System::Nullable<::Microsoft::Xna::Framework::Color>()));
    this->_contentLayout->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(this->_toggleHelperText));
    (this->_toggleDialogSkip = ::ProjectZ::InGame::Interface::InterfaceToggle::GetToggleButton(::Microsoft::Xna::Framework::Point(buttonWidth, buttonHeight), ::Microsoft::Xna::Framework::Point(5, 2), __S(3431), ::ProjectZ::InGame::Things::GameSettings::DialogSkip, ::System::Delegate<void(bool)>::New({static_cast<::System::Object*>(this)}, [=, this](bool newState) -> void
        {
            this->PressButtonToggleDialogSkip(newState);
            return;
        }), ::System::Nullable<::Microsoft::Xna::Framework::Color>(), ::System::Nullable<::Microsoft::Xna::Framework::Color>()));
    this->_contentLayout->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(this->_toggleDialogSkip));
    (this->_toggleUncensored = ::ProjectZ::InGame::Interface::InterfaceToggle::GetToggleButton(::Microsoft::Xna::Framework::Point(buttonWidth, buttonHeight), ::Microsoft::Xna::Framework::Point(5, 2), __S(3432), ::ProjectZ::InGame::Things::GameSettings::Uncensored, ::System::Delegate<void(bool)>::New({static_cast<::System::Object*>(this)}, [=, this](bool newState) -> void
        {
            this->PressButtonToggleUncensored(newState);
            return;
        }), ::System::Nullable<::Microsoft::Xna::Framework::Color>(), ::System::Nullable<::Microsoft::Xna::Framework::Color>()));
    this->_contentLayout->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(this->_toggleUncensored));
    (this->_toggleUnmissables = ::ProjectZ::InGame::Interface::InterfaceToggle::GetToggleButton(::Microsoft::Xna::Framework::Point(buttonWidth, buttonHeight), ::Microsoft::Xna::Framework::Point(5, 2), __S(3433), ::ProjectZ::InGame::Things::GameSettings::Unmissables, ::System::Delegate<void(bool)>::New({static_cast<::System::Object*>(this)}, [=, this](bool newState) -> void
        {
            this->PressButtonToggleUnmissables(newState);
            return;
        }), ::System::Nullable<::Microsoft::Xna::Framework::Color>(), ::System::Nullable<::Microsoft::Xna::Framework::Color>()));
    this->_contentLayout->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(this->_toggleUnmissables));
    (this->_togglePhotosColor = ::ProjectZ::InGame::Interface::InterfaceToggle::GetToggleButton(::Microsoft::Xna::Framework::Point(buttonWidth, buttonHeight), ::Microsoft::Xna::Framework::Point(5, 2), __S(3434), ::ProjectZ::InGame::Things::GameSettings::PhotosColor, ::System::Delegate<void(bool)>::New({static_cast<::System::Object*>(this)}, [=, this](bool newState) -> void
        {
            this->PressButtonTogglePhotosColor(newState);
            return;
        }), ::System::Nullable<::Microsoft::Xna::Framework::Color>(), ::System::Nullable<::Microsoft::Xna::Framework::Color>()));
    this->_contentLayout->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(this->_togglePhotosColor));
    (this->_toggleAnimalDamage = ::ProjectZ::InGame::Interface::InterfaceToggle::GetToggleButton(::Microsoft::Xna::Framework::Point(buttonWidth, buttonHeight), ::Microsoft::Xna::Framework::Point(5, 2), __S(3435), ::ProjectZ::InGame::Things::GameSettings::NoAnimalDamage, ::System::Delegate<void(bool)>::New({static_cast<::System::Object*>(this)}, [=, this](bool newState) -> void
        {
            this->PressButtonNoAnimalDamage(newState);
            return;
        }), ::System::Nullable<::Microsoft::Xna::Framework::Color>(), ::System::Nullable<::Microsoft::Xna::Framework::Color>()));
    this->_contentLayout->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(this->_toggleAnimalDamage));
    (this->_bottomBar = ([&]() -> ::ProjectZ::InGame::Interface::InterfaceListLayout* { auto __t13 = (::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceListLayout>())->__ctor(); (__t13->Size = ::Microsoft::Xna::Framework::Point(width, static_cast<int32_t>((static_cast<double>(height) * ::ProjectZ::InGame::Things::Values::MenuFooterSize)))); (__t13->Selectable = true); (__t13->HorizontalMode = true); return __t13; }()));
    this->_bottomBar->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>((::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceButton>())->__ctor_Point_Point_s_BFunction(::Microsoft::Xna::Framework::Point(100, 18), ::Microsoft::Xna::Framework::Point(2, 4), __S(3197), ::System::Delegate<void(::ProjectZ::InGame::Interface::InterfaceElement*)>::New({}, [=](::ProjectZ::InGame::Interface::InterfaceElement* element) -> void
        {
            ::ProjectZ::Game1::UiPageManager->PopPage(static_cast<::System::Collections::Generic::Dictionary<::System::String*, ::System::Object*>*>(nullptr), ::ProjectZ::InGame::Pages::PageManager_TransitionAnimation::RightToLeft, ::ProjectZ::InGame::Pages::PageManager_TransitionAnimation::RightToLeft, false);
            return;
        }))));
    this->_reduxOptionsList->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(this->_contentLayout));
    this->_reduxOptionsList->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(this->_bottomBar));
    (this->PageLayout = static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(this->_reduxOptionsList));
    return this;
}

auto ::ProjectZ::InGame::Pages::ReduxSettingsPage::SetMapTeleportValue(int32_t value) -> void {
    this->_sliderMapTeleporter->SetValue(value);
}

auto ::ProjectZ::InGame::Pages::ReduxSettingsPage::SetVariableWidthFont(bool state) -> void {
    this->_toggleVariableFont->get_Toggle()->SetValue(state);
    this->PressButtonDialogFontChange(state);
}

auto ::ProjectZ::InGame::Pages::ReduxSettingsPage::SetDisableHelperText(bool state) -> void {
    this->_toggleHelperText->get_Toggle()->SetValue(state);
    this->PressButtonToggleHelpers(state);
}

auto ::ProjectZ::InGame::Pages::ReduxSettingsPage::SetEnableDialogSkip(bool state) -> void {
    this->_toggleDialogSkip->get_Toggle()->SetValue(state);
}

auto ::ProjectZ::InGame::Pages::ReduxSettingsPage::SetDisableCensorship(bool state) -> void {
    this->_toggleUncensored->get_Toggle()->SetValue(state);
    this->PressButtonToggleUncensored(state);
}

auto ::ProjectZ::InGame::Pages::ReduxSettingsPage::SetEnableUnmissables(bool state) -> void {
    this->_toggleUnmissables->get_Toggle()->SetValue(state);
}

auto ::ProjectZ::InGame::Pages::ReduxSettingsPage::SetColoredPhotographs(bool state) -> void {
    this->_togglePhotosColor->get_Toggle()->SetValue(state);
    this->PressButtonTogglePhotosColor(state);
}

auto ::ProjectZ::InGame::Pages::ReduxSettingsPage::SetNoAnimalDamage(bool state) -> void {
    this->_toggleAnimalDamage->get_Toggle()->SetValue(state);
}

auto ::ProjectZ::InGame::Pages::ReduxSettingsPage::Update(::ProjectZ::InGame::Controls::CButtons pressedButtons, ::Microsoft::Xna::Framework::GameTime* gameTime) -> void {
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

auto ::ProjectZ::InGame::Pages::ReduxSettingsPage::OnLoad(::System::Collections::Generic::Dictionary<::System::String*, ::System::Object*>* intent) -> void {
    this->_bottomBar->Deselect(false);
    this->_bottomBar->Select(::ProjectZ::InGame::Interface::InterfaceElement_Directions::Left, false);
    this->_bottomBar->Deselect(false);
    this->PageLayout->Deselect(false);
    this->PageLayout->Select(::ProjectZ::InGame::Interface::InterfaceElement_Directions::Top, false);
}

auto ::ProjectZ::InGame::Pages::ReduxSettingsPage::PressButtonDialogFontChange(bool newState) -> void {
    (::ProjectZ::InGame::Things::GameSettings::VarWidthFont = newState);
    ::ProjectZ::Game1::GameManager->InGameOverlay->TextboxOverlay->ResolutionChange();
    ::ProjectZ::Game1::UiPageManager->Reload(this->_content);
}

auto ::ProjectZ::InGame::Pages::ReduxSettingsPage::PressButtonToggleHelpers(bool newState) -> void {
    (::ProjectZ::InGame::Things::GameSettings::NoHelperText = newState);
    ::ProjectZ::Game1::GameManager->ItemManager->Load();
}

auto ::ProjectZ::InGame::Pages::ReduxSettingsPage::PressButtonToggleDialogSkip(bool newState) -> void {
    (::ProjectZ::InGame::Things::GameSettings::DialogSkip = newState);
}

auto ::ProjectZ::InGame::Pages::ReduxSettingsPage::PressButtonToggleUncensored(bool newState) -> void {
    (::ProjectZ::InGame::Things::GameSettings::Uncensored = newState);
    ::ProjectZ::Game1::GameManager->InGameOverlay->TextboxOverlay->ResolutionChange();
    ::ProjectZ::Game1::GameManager->ItemManager->Load();
}

auto ::ProjectZ::InGame::Pages::ReduxSettingsPage::PressButtonToggleUnmissables(bool newState) -> void {
    (::ProjectZ::InGame::Things::GameSettings::Unmissables = newState);
}

auto ::ProjectZ::InGame::Pages::ReduxSettingsPage::PressButtonTogglePhotosColor(bool newState) -> void {
    (::ProjectZ::InGame::Things::GameSettings::PhotosColor = newState);
    ::ProjectZ::InGame::Graphics::Resources::RefreshDynamicResources();
}

auto ::ProjectZ::InGame::Pages::ReduxSettingsPage::PressButtonNoAnimalDamage(bool newState) -> void {
    (::ProjectZ::InGame::Things::GameSettings::NoAnimalDamage = newState);
}

auto ::ProjectZ::InGame::Pages::ReduxSettingsPage::MapTeleportSliderAdjustment(int32_t number) -> ::System::String* {
    ::System::String* option = ([&]() -> ::System::String* {  auto __t1 = number; {  if ((__t1 == 1)) return __S(3436); } {  if ((__t1 == 2)) return __S(3437); } {  if ((__t1 == 3)) return __S(3438); } {  if (true) return __S(3439); } return ::System::switch_fail<::System::String*>(); }());
    return ::System::String::Concat(__S(363), ::ProjectZ::Game1::LanguageManager->GetString(option, __S(38), false, false));
}

auto ::ProjectZ::InGame::Pages::ReduxSettingsPage::Draw(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch, ::Microsoft::Xna::Framework::Vector2 position, float height, float alpha) -> void {
    this->::ProjectZ::InGame::Interface::InterfacePage::Draw(spriteBatch, position, height, alpha);
    if (this->_showTooltip)
    {
        ::System::String* tooltipText = this->GetOptionToolip();
        ::ProjectZ::InGame::Interface::PageTooltip::Draw(spriteBatch, tooltipText);
    }
}

auto ::ProjectZ::InGame::Pages::ReduxSettingsPage::GetOptionToolip() -> ::System::String* {
    if ((this->_reduxOptionsList->get_SelectionIndex() == 2))
    {
        return ::ProjectZ::Game1::LanguageManager->GetString(__S(3112), __S(38), false, false);
    }
    int32_t index_ = this->_contentLayout->get_SelectionIndex();
    ::System::String* tooltip = __S(3113);
    if ((index_ == 0))
    {
        (index_ = this->_sliderMapTeleporter->CurrentStep);
        switch (index_)
        {
        case 0:
        {
            {
                (tooltip = ::ProjectZ::Game1::LanguageManager->GetString(__S(3440), __S(38), false, false));
                break;
            }
        }
        case 1:
        {
            {
                (tooltip = ::ProjectZ::Game1::LanguageManager->GetString(__S(3441), __S(38), false, false));
                break;
            }
        }
        case 2:
        {
            {
                (tooltip = ::ProjectZ::Game1::LanguageManager->GetString(__S(3442), __S(38), false, false));
                break;
            }
        }
        case 3:
        {
            {
                (tooltip = ::ProjectZ::Game1::LanguageManager->GetString(__S(3443), __S(38), false, false));
                break;
            }
        }
        }
        return tooltip;
    }
    switch (index_)
    {
    case 1:
    {
        {
            (tooltip = ::ProjectZ::Game1::LanguageManager->GetString(__S(3444), __S(38), false, false));
            break;
        }
    }
    case 2:
    {
        {
            (tooltip = ::ProjectZ::Game1::LanguageManager->GetString(__S(3445), __S(38), false, false));
            break;
        }
    }
    case 3:
    {
        {
            (tooltip = ::ProjectZ::Game1::LanguageManager->GetString(__S(3446), __S(38), false, false));
            break;
        }
    }
    case 4:
    {
        {
            (tooltip = ::ProjectZ::Game1::LanguageManager->GetString(__S(3447), __S(38), false, false));
            break;
        }
    }
    case 5:
    {
        {
            (tooltip = ::ProjectZ::Game1::LanguageManager->GetString(__S(3448), __S(38), false, false));
            break;
        }
    }
    case 6:
    {
        {
            (tooltip = ::ProjectZ::Game1::LanguageManager->GetString(__S(3449), __S(38), false, false));
            break;
        }
    }
    case 7:
    {
        {
            (tooltip = ::ProjectZ::Game1::LanguageManager->GetString(__S(3450), __S(38), false, false));
            break;
        }
    }
    }
    return tooltip;
}

// ---- Language.cs
// [lazylang] 3DS port: the .lng files of a language other than English are read the
// first time that language's table is asked for (get_Strings), not at boot. English is
// always loaded: GetString falls back to it. Reading every language took ~1.6 s of the
// boot on the console. Keyed by the language's dictionary; paths kept as UTF-8.
namespace {
std::unordered_map<const void*, std::vector<std::string>>& __lazyLangFiles() { static std::unordered_map<const void*, std::vector<std::string>> m; return m; }
}

auto ::ProjectZ::InGame::Things::Language::Load() -> void {
    __lazyLangFiles().clear();
    ::System::Array<::System::String*>* baseFiles = ::System::Linq::Enumerable::ToArray<::System::String*>(static_cast<::System::Collections::Generic::IEnumerable<::System::String*>*>(::System::Linq::Enumerable::OrderBy<::System::String*, ::System::String*>(::ProjectZ::InGame::Things::GameFS::EnumerateFiles(::System::IO::Path::Combine(::ProjectZ::InGame::Things::Values::PathDataFolder, __S(372)), true, ::System::Delegate<bool(::System::String*)>::New({}, [=](::System::String* name) -> bool
        {
            return name->EndsWith(__S(558), static_cast<::System::StringComparison>(5));
        }), static_cast<::System::Delegate<bool(::System::String*)>*>(nullptr)), ::System::Delegate<::System::String*(::System::String*)>::New({}, [=](::System::String* f) -> ::System::String*
        {
            return ::System::IO::Path::GetFileName(f);
        }), static_cast<::System::Collections::Generic::IComparer<::System::String*>*>(::System::StringComparer::get_OrdinalIgnoreCase()))));
    ::System::Array<::System::String*>* modFiles = ::System::Linq::Enumerable::ToArray<::System::String*>(static_cast<::System::Collections::Generic::IEnumerable<::System::String*>*>(::System::Linq::Enumerable::OrderBy<::System::String*, ::System::String*>(::ProjectZ::InGame::Things::GameFS::EnumerateFiles(::ProjectZ::InGame::Things::Values::get_PathLanguageMods(), true, ::System::Delegate<bool(::System::String*)>::New({}, [=](::System::String* name) -> bool
        {
            return name->EndsWith(__S(558), static_cast<::System::StringComparison>(5));
        }), static_cast<::System::Delegate<bool(::System::String*)>*>(nullptr)), ::System::Delegate<::System::String*(::System::String*)>::New({}, [=](::System::String* f) -> ::System::String*
        {
            return ::System::IO::Path::GetFileName(f);
        }), static_cast<::System::Collections::Generic::IComparer<::System::String*>*>(::System::StringComparer::get_OrdinalIgnoreCase()))));
    auto languageStrings = ::System::gc_new<::System::Cell<::System::Collections::Generic::Dictionary<::System::String*, ::System::Collections::Generic::Dictionary<::System::String*, ::System::String*>*>*>>(([&]() -> ::System::Collections::Generic::Dictionary<::System::String*, ::System::Collections::Generic::Dictionary<::System::String*, ::System::String*>*>* { auto __t1 = ::System::gc_new<::System::Collections::Generic::Dictionary<::System::String*, ::System::Collections::Generic::Dictionary<::System::String*, ::System::String*>*>>(static_cast<::System::Collections::Generic::IEqualityComparer<::System::String*>*>(::System::StringComparer::get_OrdinalIgnoreCase())); __t1->set_Item(__S(557), ::System::gc_new<::System::Collections::Generic::Dictionary<::System::String*, ::System::String*>>(static_cast<::System::Collections::Generic::IEqualityComparer<::System::String*>*>(::System::StringComparer::get_OrdinalIgnoreCase()))); return __t1; }()));
    for (::System::String* file : ::System::iter(*(baseFiles)))
    {
        this->LoadLanguageEntry(languageStrings->v, file);
    }
    for (::System::String* file : ::System::iter(*(modFiles)))
    {
        this->LoadLanguageEntry(languageStrings->v, file);
    }
    this->set_LanguageCode(([&]() -> ::System::Collections::Generic::List<::System::String*>* { auto __t2 = ::System::gc_new<::System::Collections::Generic::List<::System::String*>>(); __t2->Add(__S(557)); return __t2; }()));
    this->get_LanguageCode()->AddRange(::System::Linq::Enumerable::Where<::System::String*>(static_cast<::System::Collections::Generic::IEnumerable<::System::String*>*>(languageStrings->v->get_Keys()), ::System::Delegate<bool(::System::String*)>::New({}, [=](::System::String* k) -> bool
        {
            return (!k->Equals(__S(557), static_cast<::System::StringComparison>(5)));
        })));
    (this->_languageStrings = ::System::Linq::Enumerable::ToArray<::System::Collections::Generic::Dictionary<::System::String*, ::System::String*>*>(::System::Linq::Enumerable::Select<::System::String*, ::System::Collections::Generic::Dictionary<::System::String*, ::System::String*>*>(static_cast<::System::Collections::Generic::IEnumerable<::System::String*>*>(this->get_LanguageCode()), ::System::Delegate<::System::Collections::Generic::Dictionary<::System::String*, ::System::String*>*(::System::String*)>::New({languageStrings}, [=](::System::String* k) -> ::System::Collections::Generic::Dictionary<::System::String*, ::System::String*>*
        {
            return languageStrings->v->get_Item(k);
        }))));
    // The localized port is fixed to the installed Chinese table. Keep English at
    // index 0 for GetString's fallback; old saved indices are not portable.
    this->CurrentLanguageIndex = 0;
    for (int i = 1; i < this->get_LanguageCode()->get_Count(); ++i) {
        if (this->get_LanguageCode()->get_Item(i)->Equals(__S(56), static_cast<::System::StringComparison>(5))) {
            this->CurrentLanguageIndex = i;
            break;
        }
    }
    this->CurrentLanguageCode = this->CurrentLanguageIndex != 0 ? __S(56) : __S(557);
}

auto ::ProjectZ::InGame::Things::Language::LoadLanguageEntry(::System::Collections::Generic::Dictionary<::System::String*, ::System::Collections::Generic::Dictionary<::System::String*, ::System::String*>*>* languageStrings, ::System::String* filePath) -> void {
    ::System::String* fileName = ::System::IO::Path::GetFileNameWithoutExtension(filePath);
    ::System::Array<::System::String*>* split = fileName->Split((char16_t)95, static_cast<::System::StringSplitOptions>(0));
    ::System::String* lngName = __S(0);
    if ((split->get_Length() == 1))
    {
        (lngName = split->at(0));
    }
    else
    {
        if ((split->get_Length() == 2))
        {
            (lngName = split->at(1));
        }
        else
        {
            return;
        }
    }
    ::System::Collections::Generic::Dictionary<::System::String*, ::System::String*>* dict{};
    if (((!languageStrings->TryGetValue(lngName, dict)) || (static_cast<::System::Object*>(dict) == static_cast<::System::Object*>(nullptr))))
    {
        (dict = ::System::gc_new<::System::Collections::Generic::Dictionary<::System::String*, ::System::String*>>(static_cast<::System::Collections::Generic::IEqualityComparer<::System::String*>*>(::System::StringComparer::get_OrdinalIgnoreCase())));
        languageStrings->set_Item(lngName, dict);
    }
    if ((((split->get_Length() == 1) || ((split->get_Length() == 2) && split->at(0)->Equals(__S(559), static_cast<::System::StringComparison>(5)))) || ((split->get_Length() == 2) && split->at(0)->Equals(__S(560), static_cast<::System::StringComparison>(5)))))
    {
        if (lngName->Equals(__S(557), static_cast<::System::StringComparison>(5))) this->LoadFile(dict, filePath);   // "eng"
        else __lazyLangFiles()[dict].push_back(filePath->utf8());   // [lazylang]
    }
}

auto ::ProjectZ::InGame::Things::Language::LoadFile(::System::Collections::Generic::Dictionary<::System::String*, ::System::String*>* dictionary, ::System::String* fileName) -> void {
    ::System::IO::Stream* stream = ::ProjectZ::InGame::Things::GameFS::OpenRead(fileName);
    ::System::Finally __dispose_stream([&]{ if (stream) stream->Dispose(); });
    ::System::IO::StreamReader* reader = ::System::gc_new<::System::IO::StreamReader>(stream);
    ::System::Finally __dispose_reader([&]{ if (reader) reader->Dispose(); });
    while ((!reader->get_EndOfStream()))
    {
        ::System::String* strLine = reader->ReadLine();
        if (::System::String::IsNullOrEmpty(strLine))
        {
            continue;
        }
        int32_t spacePosition = strLine->IndexOf((char16_t)32);
        if (((spacePosition < 0) || strLine->StartsWith(__S(365))))
        {
            continue;
        }
        ::System::String* strKey = strLine->Substring(0, spacePosition);
        if (((spacePosition + 1) >= strLine->get_Length()))
        {
            dictionary->set_Item(strKey, __S(0));
            continue;
        }
        ::System::String* strValue = strLine->Substring((spacePosition + 1));
        dictionary->set_Item(strKey, strValue);
    }
}

namespace {
// Keep the HD translation and mods intact. Amend only the known PC control
// clauses for these keys; other language entries, story lines and tags stay intact.
::System::String* applyDualScreenControls(::System::String* key, ::System::String* value, bool chinese) {
    if (!value) return value;
    struct Clause { const char16_t* key; const char16_t* original; const char16_t* replacement; };
    static constexpr Clause zh[] = {
        {u"dmap", u"按下[START]键查看地图画面吧！", u"用[SELECT]切到下屏的地图页吧！"},
        {u"heartMeter", u"按下[START]键打开道具画面\\n\\n就可以确认了喔！", u"用[SELECT]切到下屏的旅程页\\n\\n就可以确认了喔！"},
        {u"npc05_2", u"可以先后按下[START]和[SELECT]键\\n\\n来打开地图。", u"可以用[SELECT]切到下屏的地图页。"},
        {u"book1_1", u"按下[START]键即可在道具画面\\n\\n查看持有的道具。", u"用[SELECT]切到下屏的道具页，\\n\\n就能查看持有的道具。"},
        {u"book1_1", u"在道具画面中可以把喜欢的道具\\n\\n设置在按键上。", u"把道具拖到下屏的按键上，\\n\\n就能装备到对应的按键。"},
        {u"book2_1", u"先后按下[START]和[SELECT]键就能在地图画面\\n\\n查看岛上的地图。", u"用[SELECT]切到下屏的地图页，\\n\\n就能查看岛上的地图。"},
        {u"book2_1", u"按下[CONFIRM]键可以看到\\n\\n更多信息和回顾冒险历程。", u"点一下去过的地点，\\n\\n就能在下屏看到地名。"},
    };
    static constexpr Clause en[] = {
        {u"dmap", u"Press the [START] Button to look at it!", u"Use [SELECT] to cycle to Map on the touch screen!"},
        {u"heartMeter", u"Press [START] to open the Subscreen to see.", u"Use [SELECT] to cycle to Journey on the touch screen."},
        {u"goldLeaf", u"Press [START] to see how many you've collected!", u"Use [SELECT] to cycle to Journey and check how many you have!"},
        {u"npc05_2", u"press [START] then [SELECT] to look at the island map", u"use [SELECT] to cycle to Map on the touch screen"},
        {u"book1_1", u"You can select your favorite item for the four face Buttons or L and R Buttons on the Sub-Screen.", u"Use [SELECT] to cycle to Items. Drag an item onto a touch-screen button to equip it."},
        {u"book2_1", u"You can see an island map by pressing the [START] then [SELECT] Buttons.", u"Use [SELECT] to cycle to Map on the touch screen."},
        {u"book2_1", u"Move the cursor and press the [CONFIRM] Button to get more information about an area, or to replay the message you got there", u"Tap a visited place to see its name"},
    };
    auto replace = [&](const auto& clauses) {
        for (const auto& c : clauses) {
            if (key->s != c.key) continue;
            std::u16string_view original(c.original);
            auto pos = value->s.find(original);
            if (pos == std::u16string::npos) continue;
            auto text = value->s;
            text.replace(pos, original.size(), c.replacement);
            value = ::System::String::New(std::move(text));
        }
    };
    if (chinese) replace(zh);
    else replace(en);
    return value;
}
} // namespace

auto ::ProjectZ::InGame::Things::Language::GetString(::System::String* strKey, ::System::String* defaultString, bool skipReplaceTag, bool forceEnglish) -> ::System::String* {
    if (::System::String::op_Equality(strKey, static_cast<::System::String*>(nullptr)))
    {
        return __S(561);
    }
    ::System::String* value{};
    if (!forceEnglish && this->get_Strings()->TryGetValue(strKey, value))
    {
        if (this->CurrentLanguageCode) {
            const auto& code = this->CurrentLanguageCode->s;
            if (code == u"chn" || code == u"eng") value = applyDualScreenControls(strKey, value, code == u"chn");
            if (code == u"chn") {
                if (strKey->s.compare(0, 10, u"map_level_") == 0) value = ::cn::levelName(value);
                value = ::cn::terms(value);
            }
        }
        if ((!skipReplaceTag))
        {
            (value = ::ProjectZ::Game1::LanguageManager->ReplacePlaceholderTag(value));
        }
        return value;
    }
    if (this->_languageStrings->at(0)->TryGetValue(strKey, value))
    {
        value = applyDualScreenControls(strKey, value, false);
        if ((!skipReplaceTag))
        {
            (value = ::ProjectZ::Game1::LanguageManager->ReplacePlaceholderTag(value));
        }
        return value;
    }
    if ((!skipReplaceTag))
    {
        (defaultString = ::ProjectZ::Game1::LanguageManager->ReplacePlaceholderTag(defaultString));
    }
    return defaultString;
}

auto ::ProjectZ::InGame::Things::Language::ToggleLanguage() -> void {
    // The English table is still available for missing keys, not as a selectable language.
}

auto ::ProjectZ::InGame::Things::Language::ReplacePlaceholderTag(::System::String* inputString) -> ::System::String* {
    bool swap = ::ProjectZ::InGame::Things::GameSettings::SwapButtons;
    ::System::String* Confirm = ::ProjectZ::InGame::Controls::ControlHandler::ControllerLabels->at(::ProjectZ::InGame::Controls::ControlHandler::ControllerIndex, (swap ? 1 : 0));
    ::System::String* Cancel = ::ProjectZ::InGame::Controls::ControlHandler::ControllerLabels->at(::ProjectZ::InGame::Controls::ControlHandler::ControllerIndex, (swap ? 0 : 1));
    ::System::String* Select = ::ProjectZ::InGame::Controls::ControlHandler::ControllerLabels->at(::ProjectZ::InGame::Controls::ControlHandler::ControllerIndex, 8);
    ::System::String* Start = ::ProjectZ::InGame::Controls::ControlHandler::ControllerLabels->at(::ProjectZ::InGame::Controls::ControlHandler::ControllerIndex, 9);
    ::System::String* X = ::ProjectZ::InGame::Controls::ControlHandler::ControllerLabels->at(::ProjectZ::InGame::Controls::ControlHandler::ControllerIndex, 2);
    ::System::String* Y = ::ProjectZ::InGame::Controls::ControlHandler::ControllerLabels->at(::ProjectZ::InGame::Controls::ControlHandler::ControllerIndex, 3);
    (inputString = inputString->Replace(__S(562), ::ProjectZ::Game1::GameManager->get_SaveName()));
    (inputString = inputString->Replace(__S(563), __S(564)));
    (inputString = inputString->Replace(__S(565), __S(566)));
    (inputString = inputString->Replace(__S(567), __S(568)));
    (inputString = inputString->Replace(__S(569), __S(570)));
    (inputString = inputString->Replace(__S(571), __S(572)));
    (inputString = inputString->Replace(__S(573), __S(574)));
    (inputString = inputString->Replace(__S(575), __S(576)));
    (inputString = inputString->Replace(__S(577), __S(578)));
    (inputString = inputString->Replace(__S(579), __S(580)));
    (inputString = inputString->Replace(__S(581), __S(582)));
    (inputString = inputString->Replace(__S(583), __S(584)));
    (inputString = inputString->Replace(__S(585), __S(586)));
    (inputString = inputString->Replace(__S(587), __S(588)));
    (inputString = inputString->Replace(__S(589), __S(590)));
    (inputString = inputString->Replace(__S(591), __S(592)));
    (inputString = inputString->Replace(__S(593), __S(594)));
    (inputString = inputString->Replace(__S(595), __S(596)));
    (inputString = inputString->Replace(__S(597), __S(598)));
    (inputString = inputString->Replace(__S(599), __S(600)));
    (inputString = inputString->Replace(__S(601), __S(602)));
    (inputString = inputString->Replace(__S(603), __S(604)));
    (inputString = inputString->Replace(__S(605), __S(606)));
    (inputString = inputString->Replace(__S(607), Confirm));
    (inputString = inputString->Replace(__S(608), Cancel));
    (inputString = inputString->Replace(__S(609), Start));
    (inputString = inputString->Replace(__S(610), Select));
    (inputString = inputString->Replace(__S(611), X));
    (inputString = inputString->Replace(__S(612), Y));
    return inputString;
}

auto ::ProjectZ::InGame::Things::Language::get_Strings() -> ::System::Collections::Generic::Dictionary<::System::String*, ::System::String*>* {
    auto* dict = this->_languageStrings->at(this->CurrentLanguageIndex);
    auto& lazy = __lazyLangFiles();
    if (!lazy.empty()) {   // [lazylang] first use of this language: read its files now
        auto it = lazy.find(dict);
        if (it != lazy.end()) {
            std::vector<std::string> files = std::move(it->second);
            lazy.erase(it);
            const int64_t t0 = ::System::gc::nowUs();
            for (const std::string& f : files) this->LoadFile(dict, ::System::String::FromUtf8(f));
            char l[96]; std::snprintf(l, sizeof l, "[lazylang] %d files in %d ms", (int)files.size(), (int)((::System::gc::nowUs() - t0) / 1000));
            ::System::gc::memLogLine(l);
        }
    }
    return dict;
}

