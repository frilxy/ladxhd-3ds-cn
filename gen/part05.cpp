// Generated. Do not edit.
#include "types_impl.h"
#ifdef __3DS__
#include <3ds.h>
#include <atomic>
namespace plat { extern u64 g_statMusicTicks, g_statMusicThreadTicks; }   // frame profiler: GBS music time on the main thread / on the emulator thread
namespace System::gc { void memLogLine(const char*); }
namespace gbs3ds {
extern std::atomic<bool> threaded;
}
namespace {
// The GBS emulator costs ~2.6 ms of ARM11 time per 10 ms of music. On the main
// thread that is ~4.4 ms of every frame, so it runs on a native thread on
// another core instead. Rules that keep this safe with the single-threaded
// collector: the thread only runs Cpu->Update() (which allocates nothing: its
// PCM goes straight to the native output stream, see Sound.cs), always under _updateLock, the same
// lock every main-thread control call (StartTrack/Stop/Pause/...) already takes.
// Track changes (which do allocate) stay on the main thread, in Pump().
::Thread g_gbsThread = nullptr;
std::atomic<bool> g_gbsThreadExit{false};

void gbsThreadMain(void* arg) {
    auto* self = static_cast<::GBSPlayer::GbsPlayer*>(arg);
    while (!g_gbsThreadExit.load(std::memory_order_relaxed)) {
        {
            const u64 t0 = svcGetSystemTick();
            {
                ::System::Lock lock(self->_updateLock);
                if (self->GbsLoaded && self->Cpu->IsRunning) self->Cpu->Update();
            }
            plat::g_statMusicThreadTicks += svcGetSystemTick() - t0;
        }
        svcSleepThread(4 * 1000 * 1000LL);
    }
}

void gbsStartNativeThread(::GBSPlayer::GbsPlayer* self) {
    if (g_gbsThread) return;
    s32 prio = 0x30;
    svcGetThreadPriority(&prio, CUR_THREAD_HANDLE);
    // Core 2 (New 3DS, when the app is allowed there), else the system core,
    // which needs a CPU time budget from APT. If neither works the emulator
    // keeps running from Pump() on the main thread.
    int core = 2;
    if (plat::tune("nomusic")) { gbs3ds::threaded.store(false); ::System::gc::memLogLine("[music] tune: nomusic, GBS on main thread"); return; }
    g_gbsThread = threadCreate(gbsThreadMain, self, 64 * 1024, prio - 1, core, false);
    if (!g_gbsThread) {
        core = 1;
        APT_SetAppCpuTimeLimit(60);
        g_gbsThread = threadCreate(gbsThreadMain, self, 64 * 1024, prio - 1, core, false);
    }
    gbs3ds::threaded.store(g_gbsThread != nullptr);
    char b[96];
    if (g_gbsThread) std::snprintf(b, sizeof b, "[music] GBS emulator on a native thread, core %d", core);
    else std::snprintf(b, sizeof b, "[music] no native thread available: GBS emulator runs on the main thread");
    ::System::gc::memLogLine(b);
}
}
#endif
// ---- DoubleAverage.cs
auto ::ProjectZ::Base::DoubleAverage::__ctor(int32_t size) -> ::ProjectZ::Base::DoubleAverage* {
    (this->_timeCounts = ::System::Array<double>::New(size));
    return this;
}

auto ::ProjectZ::Base::DoubleAverage::AddValue(double value) -> void {
    (this->_timeCounts->at(this->_currentIndex) = value);
    (this->_currentIndex++);
    if ((this->_currentIndex >= this->_timeCounts->get_Length()))
    {
        (this->_currentIndex = 0);
    }
    (this->Average = ::System::Linq::Enumerable::Average(static_cast<::System::Collections::Generic::IEnumerable<double>*>(this->_timeCounts)));
}

// ---- GbsPlayer.cs
auto ::GBSPlayer::GbsPlayer::__ctor() -> ::GBSPlayer::GbsPlayer* {
    this->_pendingTrack = -1;
    this->_volume = 1.0f;
    this->_volumeMultiplier = 1.0f;
    this->_playbackSpeed = 1.0f;
    this->_updateLock = ::System::gc_new<::System::Object>();
    (this->SoundGenerator = (::System::gc_alloc<::GBSPlayer::Sound>())->__ctor());
    (this->Cartridge = (::System::gc_alloc<::GBSPlayer::Cartridge>())->__ctor());
    (this->Memory = (::System::gc_alloc<::GBSPlayer::GeneralMemory>())->__ctor(this->Cartridge, this->SoundGenerator));
    (this->Cpu = (::System::gc_alloc<::GBSPlayer::GameBoyCPU>())->__ctor(this->Memory, this->Cartridge, this->SoundGenerator));
    return this;
}

auto ::GBSPlayer::GbsPlayer::OnExit() -> void {
    (this->_exitThread = true);
#ifdef __3DS__
    if (g_gbsThread)
    {
        g_gbsThreadExit.store(true);
        threadJoin(g_gbsThread, 2000000000ULL);
        threadFree(g_gbsThread);
        g_gbsThread = nullptr;
        gbs3ds::threaded.store(false);
    }
#endif
    {
        try
        {
            if (((static_cast<::System::Object*>(this->_updateThread) != static_cast<::System::Object*>(nullptr)) && this->_updateThread->get_IsAlive()))
            {
                this->_updateThread->Join(1000);
            }
        }
        catch (...)
        {
            {
            }
        }
    }
}

auto ::GBSPlayer::GbsPlayer::LoadFile(::System::String* path) -> void {
    (path = ::ProjectZ::InGame::Things::GameFS::ToAssetPath(path));
    ::System::Array<uint8_t>* rom = ::ProjectZ::InGame::Things::GameFS::ReadAllBytes_s(path);
    {
        ::System::Lock __lock2(this->_updateLock);
        {
            (this->Cartridge->ROM = rom);
            this->Cartridge->Init();
            this->Cpu->Init();
            (this->GbsLoaded = true);
            (this->CurrentTrack = ((uint8_t)255));
        }
    }
}

auto ::GBSPlayer::GbsPlayer::ChangeTrack(int32_t offset) -> void {
    int32_t newTrack = (static_cast<int32_t>(this->CurrentTrack) + offset);
    while ((newTrack < 0))
    {
        (newTrack += static_cast<int32_t>(this->Cartridge->TrackCount));
    }
    (newTrack %= static_cast<int32_t>(this->Cartridge->TrackCount));
    this->StartTrack(static_cast<uint8_t>(newTrack));
}

auto ::GBSPlayer::GbsPlayer::RequestTrack(uint8_t trackNr) -> void {
    (this->_pendingTrack = static_cast<int32_t>(trackNr));
}

auto ::GBSPlayer::GbsPlayer::StartTrack(uint8_t trackNr) -> void {
    {
        ::System::Lock __lock2(this->_updateLock);
        {
            if ((!this->GbsLoaded))
            {
                return;
            }
            if ((static_cast<int32_t>(trackNr) == static_cast<int32_t>(this->CurrentTrack)))
            {
                return;
            }
            (this->CurrentTrack = trackNr);
            this->SoundGenerator->Stop();
            this->GbsInit(trackNr);
            this->SoundGenerator->SetStopTime(0.0f);
            (this->Cpu->IsRunning = false);
        }
    }
}

auto ::GBSPlayer::GbsPlayer::StartTrack_NoLock(uint8_t trackNr) -> void {
    (this->CurrentTrack = trackNr);
    this->SoundGenerator->Stop();
    this->GbsInit(trackNr);
    this->SoundGenerator->SetStopTime(0.0f);
    (this->Cpu->IsRunning = false);
}

auto ::GBSPlayer::GbsPlayer::GbsInit(uint8_t trackNumber) -> void {
    this->Cartridge->Init();
    this->Cpu->Init();
    this->SoundGenerator->Init();
    this->Cpu->SkipBootROM();
    this->Cpu->SetPlaybackSpeed(this->_playbackSpeed);
    (this->Cpu->reg_A = trackNumber);
    (this->Cpu->reg_PC = this->Cartridge->InitAddress);
    (this->Cpu->reg_SP = this->Cartridge->StackPointer);
    this->Memory->set_Item(static_cast<int32_t>((--this->Cpu->reg_SP)), static_cast<uint8_t>((static_cast<int32_t>(this->Cpu->IdleAddress) >> 8)));
    this->Memory->set_Item(static_cast<int32_t>((--this->Cpu->reg_SP)), static_cast<uint8_t>((static_cast<int32_t>(this->Cpu->IdleAddress) & 255)));
}

auto ::GBSPlayer::GbsPlayer::Pump() -> void {
    // Port: the runtime has no managed threads (Thread::Start skips
    // "GBSPlayer.UpdateThread"), so nothing ever ran the emulator and the music
    // was silent. Run one iteration of UpdateThread's body here, once per frame:
    // it emulates at most 3 chunks (30 ms of music) and stops when 10 are queued.
#ifdef __3DS__
    const u64 statT0 = svcGetSystemTick();
    const bool emulateHere = (!gbs3ds::threaded.load(std::memory_order_relaxed));
#else
    const bool emulateHere = true;
#endif
    if ((!this->_exitThread) && this->GbsLoaded)
    {
        int32_t req = this->_pendingTrack;
        if ((req >= 0))
        {
            (this->_pendingTrack = -1);
            uint8_t song = static_cast<uint8_t>(req);
            if ((static_cast<int32_t>(this->CurrentTrack) != static_cast<int32_t>(song)))
            {
                ::System::Lock __lock3(this->_updateLock);
                this->StartTrack_NoLock(song);
            }
        }
        if (emulateHere)
        {
            ::System::Lock __lock3(this->_updateLock);
            if (this->Cpu->IsRunning)
            {
                this->Cpu->Update();
            }
        }
    }
    this->SoundGenerator->Pump();
#ifdef __3DS__
    plat::g_statMusicTicks += svcGetSystemTick() - statT0;
#endif
}

auto ::GBSPlayer::GbsPlayer::Play() -> void {
    {
        ::System::Lock __lock2(this->_updateLock);
        {
            (this->Cpu->IsRunning = true);
        }
    }
}

auto ::GBSPlayer::GbsPlayer::Pause() -> void {
    {
        ::System::Lock __lock2(this->_updateLock);
        {
            this->SoundGenerator->Pause();
            (this->Cpu->IsRunning = false);
        }
    }
}

auto ::GBSPlayer::GbsPlayer::Resume() -> void {
    {
        ::System::Lock __lock2(this->_updateLock);
        {
            this->SoundGenerator->Resume();
            (this->Cpu->IsRunning = true);
        }
    }
}

auto ::GBSPlayer::GbsPlayer::Stop() -> void {
    {
        ::System::Lock __lock2(this->_updateLock);
        {
            this->SoundGenerator->Stop();
            (this->Cpu->IsRunning = false);
            (this->CurrentTrack = ((uint8_t)255));
        }
    }
}

auto ::GBSPlayer::GbsPlayer::SetPlaybackSpeed(float multiplier) -> void {
    if ((multiplier <= 0.0f))
    {
        (multiplier = 1.0f);
    }
    {
        ::System::Lock __lock2(this->_updateLock);
        {
            (this->_playbackSpeed = multiplier);
            this->Cpu->SetPlaybackSpeed(this->_playbackSpeed);
        }
    }
}

auto ::GBSPlayer::GbsPlayer::GetVolume() -> float {
    return this->_volume;
}

auto ::GBSPlayer::GbsPlayer::SetVolume(float volume) -> void {
    (this->_volume = volume);
    this->SoundGenerator->SetVolume((this->_volume * this->_volumeMultiplier));
}

auto ::GBSPlayer::GbsPlayer::GetVolumeMultiplier() -> float {
    return this->_volumeMultiplier;
}

auto ::GBSPlayer::GbsPlayer::SetVolumeMultiplier(float multiplier) -> void {
    (this->_volumeMultiplier = multiplier);
    this->SoundGenerator->SetVolume((this->_volume * this->_volumeMultiplier));
}

auto ::GBSPlayer::GbsPlayer::StartThread() -> void {
    if (((static_cast<::System::Object*>(this->_updateThread) != static_cast<::System::Object*>(nullptr)) && this->_updateThread->get_IsAlive()))
    {
        return;
    }
    (this->_exitThread = false);
#ifdef __3DS__
    gbsStartNativeThread(this);
#endif
    (this->_updateThread = ([&]() -> ::System::Threading::Thread* { auto __t2 = ::System::gc_new<::System::Threading::Thread>(([&]() { auto __t1 = this; return ::System::Delegate<void()>::Method((intptr_t)2822, __t1, [__t1]() -> void { __t1->UpdateThread(); }); }())); __t2->set_IsBackground(true); __t2->set_Name(__S(3778)); return __t2; }()));
    this->_updateThread->Start();
}

auto ::GBSPlayer::GbsPlayer::UpdateThread() -> void {
    while ((!this->_exitThread))
    {
        {
            ::System::Lock __lock3(this->_updateLock);
            {
                int32_t req = this->_pendingTrack;
                if ((req >= 0))
                {
                    (this->_pendingTrack = -1);
                    uint8_t song = static_cast<uint8_t>(req);
                    if ((static_cast<int32_t>(this->CurrentTrack) != static_cast<int32_t>(song)))
                    {
                        this->StartTrack_NoLock(song);
                    }
                }
                if (this->Cpu->IsRunning)
                {
                    this->Cpu->Update();
                }
            }
        }
        ::System::Threading::Thread::Sleep(5);
    }
}

// ---- AiTriggerRandomTime.cs
auto ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerRandomTime::__ctor(::System::Delegate<void()>* triggered, int32_t minTime, int32_t maxTime) -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerRandomTime* {
    this->IsRunning = true;
    this->ResetAfterEnd = true;
    this->::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger::__ctor();
    (this->Triggered = triggered);
    (this->MinTime = minTime);
    (this->MaxTime = maxTime);
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerRandomTime::OnInit() -> void {
    (this->IsRunning = true);
    (this->CurrentTime = static_cast<double>(::ProjectZ::Game1::RandomNumber->Next(this->MinTime, this->MaxTime)));
}

auto ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerRandomTime::Update() -> void {
    if ((!this->IsRunning))
    {
        return;
    }
    (this->CurrentTime -= static_cast<double>(::ProjectZ::Game1::DeltaTime));
    if ((this->CurrentTime > 0.0))
    {
        return;
    }
    this->Triggered->Invoke();
    if (this->ResetAfterEnd)
    {
        this->OnInit();
    }
    else
    {
        (this->IsRunning = false);
    }
}

// ---- BaseAnimationComponent.cs
auto ::ProjectZ::InGame::GameObjects::Base::Components::BaseAnimationComponent::UpdateAnimation() -> void {
}

// ---- BlurDrawComponent.cs
auto ::ProjectZ::InGame::GameObjects::Base::Components::BlurDrawComponent::__ctor_0() -> ::ProjectZ::InGame::GameObjects::Base::Components::BlurDrawComponent* {
    this->Layer = ::ProjectZ::InGame::Things::Values::LightLayer0;
    this->::ProjectZ::InGame::GameObjects::Base::Components::Component::__ctor();
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Base::Components::BlurDrawComponent::__ctor_DrawTemplate(::System::Delegate<void(::Microsoft::Xna::Framework::Graphics::SpriteBatch*)>* draw) -> ::ProjectZ::InGame::GameObjects::Base::Components::BlurDrawComponent* {
    this->Layer = ::ProjectZ::InGame::Things::Values::LightLayer0;
    this->::ProjectZ::InGame::GameObjects::Base::Components::Component::__ctor();
    (this->Draw = draw);
    return this;
}

// ---- CollisionComponent.cs
auto ::ProjectZ::InGame::GameObjects::Base::Components::CollisionComponent::__ctor_0() -> ::ProjectZ::InGame::GameObjects::Base::Components::CollisionComponent* {
    this->CollisionType = ::ProjectZ::InGame::Things::Values_CollisionTypes::Normal;
    this->::ProjectZ::InGame::GameObjects::Base::Components::Component::__ctor();
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Base::Components::CollisionComponent::__ctor_CollisionTemplate(::System::Delegate<bool(::ProjectZ::Base::Box, int32_t, int32_t, ::ProjectZ::Base::Box&)>* collision) -> ::ProjectZ::InGame::GameObjects::Base::Components::CollisionComponent* {
    this->CollisionType = ::ProjectZ::InGame::Things::Values_CollisionTypes::Normal;
    this->::ProjectZ::InGame::GameObjects::Base::Components::Component::__ctor();
    (this->Collision = collision);
    return this;
}

// ---- DrawCSpriteComponent.cs
auto ::ProjectZ::InGame::GameObjects::Base::Components::DrawCSpriteComponent::__ctor(::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite* sprite, int32_t layer) -> ::ProjectZ::InGame::GameObjects::Base::Components::DrawCSpriteComponent* {
    this->::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::__ctor_i_CPosition(layer, sprite->Position);
    (this->Sprite = sprite);
    (this->Draw = ([&]() { auto __t1 = this; return ::System::Delegate<void(::Microsoft::Xna::Framework::Graphics::SpriteBatch*)>::Method((intptr_t)31, __t1, [__t1](::Microsoft::Xna::Framework::Graphics::SpriteBatch* __a0) -> void { __t1->DrawFunction(__a0); }); }()));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Base::Components::DrawCSpriteComponent::DrawFunction(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch) -> void {
    if ((!this->IsActive))
    {
        return;
    }
    this->Sprite->Draw(spriteBatch);
}

// ---- DrawSpriteComponent.cs
auto ::ProjectZ::InGame::GameObjects::Base::Components::DrawSpriteComponent::__ctor_s_CPosition_i(::System::String* spriteId, ::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition* position, int32_t layer) -> ::ProjectZ::InGame::GameObjects::Base::Components::DrawSpriteComponent* {
    this->::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::__ctor_i_CPosition(layer, position);
    ::ProjectZ::InGame::Graphics::DictAtlasEntry* sprite = ::ProjectZ::InGame::Graphics::Resources::GetSprite(spriteId);
    (this->Sprite = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_DictAtlasEntry_CPosition(sprite, position));
    (this->Draw = ([&]() { auto __t1 = this; return ::System::Delegate<void(::Microsoft::Xna::Framework::Graphics::SpriteBatch*)>::Method((intptr_t)34, __t1, [__t1](::Microsoft::Xna::Framework::Graphics::SpriteBatch* __a0) -> void { __t1->DrawFunction(__a0); }); }()));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Base::Components::DrawSpriteComponent::__ctor_s_CPosition_Vector2_i(::System::String* spriteId, ::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition* position, ::Microsoft::Xna::Framework::Vector2 offset, int32_t layer) -> ::ProjectZ::InGame::GameObjects::Base::Components::DrawSpriteComponent* {
    this->::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::__ctor_i_CPosition(layer, position);
    (this->Sprite = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_s_CPosition_Vector2(spriteId, position, offset));
    (this->Draw = ([&]() { auto __t1 = this; return ::System::Delegate<void(::Microsoft::Xna::Framework::Graphics::SpriteBatch*)>::Method((intptr_t)34, __t1, [__t1](::Microsoft::Xna::Framework::Graphics::SpriteBatch* __a0) -> void { __t1->DrawFunction(__a0); }); }()));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Base::Components::DrawSpriteComponent::__ctor_Texture2D_CPosition_Rectangle_Vector2_i(::Microsoft::Xna::Framework::Graphics::Texture2D* sprite, ::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition* position, ::Microsoft::Xna::Framework::Rectangle sourceRectangle, ::Microsoft::Xna::Framework::Vector2 offset, int32_t layer) -> ::ProjectZ::InGame::GameObjects::Base::Components::DrawSpriteComponent* {
    this->::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::__ctor_i_CPosition(layer, position);
    (this->Sprite = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_Texture2D_CPosition_Rectangle_Vector2(sprite, position, sourceRectangle, offset));
    (this->Draw = ([&]() { auto __t1 = this; return ::System::Delegate<void(::Microsoft::Xna::Framework::Graphics::SpriteBatch*)>::Method((intptr_t)34, __t1, [__t1](::Microsoft::Xna::Framework::Graphics::SpriteBatch* __a0) -> void { __t1->DrawFunction(__a0); }); }()));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Base::Components::DrawSpriteComponent::DrawFunction(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch) -> void {
    if ((!this->IsActive))
    {
        return;
    }
    this->Sprite->Draw(spriteBatch);
}

// ---- BossAnglerBarrier.cs
auto ::ProjectZ::InGame::GameObjects::Bosses::BossAnglerBarrier::__ctor_0() -> ::ProjectZ::InGame::GameObjects::Bosses::BossAnglerBarrier* {
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_s(__S(704));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossAnglerBarrier::__ctor_Map_i_i_b(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY, bool pipe) -> ::ProjectZ::InGame::GameObjects::Bosses::BossAnglerBarrier* {
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>(posX), static_cast<float>(posY), 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(0, 0, 16, 16));
    (this->_posX = posX);
    (this->_posY = posY);
    ::ProjectZ::InGame::Graphics::DictAtlasEntry* sprite = (pipe ? ::ProjectZ::InGame::Graphics::Resources::GetSprite(__S(705)) : ::ProjectZ::InGame::Graphics::Resources::GetSprite(__S(704)));
    (this->_sprite = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_DictAtlasEntry_CPosition_Vector2(sprite, this->EntityPosition, ::Microsoft::Xna::Framework::Vector2::get_Zero()));
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* collisionBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_f_f_f_f_f_f(static_cast<float>(posX), static_cast<float>(posY), 0.0f, 16.0f, 16.0f, 16.0f);
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::CollisionComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BoxCollisionComponent>())->__ctor(collisionBox, ::ProjectZ::InGame::Things::Values_CollisionTypes::Normal)));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DrawCSpriteComponent>())->__ctor(this->_sprite, ::ProjectZ::InGame::Things::Values::LayerBottom)));
    this->Map->Objects->RegisterAlwaysAnimateObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossAnglerBarrier::get_PosX() -> int32_t {
    return this->_posX;
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossAnglerBarrier::get_PosY() -> int32_t {
    return this->_posY;
}

// ---- BossFacade.cs
auto ::ProjectZ::InGame::GameObjects::Bosses::BossFacade::__ctor_0() -> ::ProjectZ::InGame::GameObjects::Bosses::BossFacade* {
    this->_objPots = ::System::Array<::ProjectZ::InGame::GameObjects::Things::ObjStone*>::New(4);
    this->_potCounter = ::System::Array<float>::New(4);
    this->_potIsActive = ::System::Array<bool>::New(4);
    this->_potPositions = ::System::Array<::Microsoft::Xna::Framework::Vector2>::Of({::Microsoft::Xna::Framework::Vector2(-4.0f, -2.0f), ::Microsoft::Xna::Framework::Vector2(3.0f, 3.0f), ::Microsoft::Xna::Framework::Vector2(-4.0f, 3.0f), ::Microsoft::Xna::Framework::Vector2(3.0f, -2.0f)});
    this->_tilePositions = ::System::Array<::Microsoft::Xna::Framework::Vector2>::Of({::Microsoft::Xna::Framework::Vector2(-4.0f, -1.0f), ::Microsoft::Xna::Framework::Vector2(-4.0f, 0.0f), ::Microsoft::Xna::Framework::Vector2(-4.0f, 1.0f), ::Microsoft::Xna::Framework::Vector2(-4.0f, 2.0f), ::Microsoft::Xna::Framework::Vector2(3.0f, -1.0f), ::Microsoft::Xna::Framework::Vector2(3.0f, 0.0f), ::Microsoft::Xna::Framework::Vector2(3.0f, 1.0f), ::Microsoft::Xna::Framework::Vector2(3.0f, 2.0f), ::Microsoft::Xna::Framework::Vector2(-3.0f, -2.0f), ::Microsoft::Xna::Framework::Vector2(-2.0f, -2.0f), ::Microsoft::Xna::Framework::Vector2(-1.0f, -2.0f), ::Microsoft::Xna::Framework::Vector2(0.0f, -2.0f), ::Microsoft::Xna::Framework::Vector2(1.0f, -2.0f), ::Microsoft::Xna::Framework::Vector2(2.0f, -2.0f), ::Microsoft::Xna::Framework::Vector2(-3.0f, 3.0f), ::Microsoft::Xna::Framework::Vector2(-2.0f, 3.0f), ::Microsoft::Xna::Framework::Vector2(-1.0f, 3.0f), ::Microsoft::Xna::Framework::Vector2(0.0f, 3.0f), ::Microsoft::Xna::Framework::Vector2(1.0f, 3.0f), ::Microsoft::Xna::Framework::Vector2(2.0f, 3.0f)});
    this->_tileOrder = ::System::Array<int32_t>::Of({12, 16, 18, 15, 14, 19, 17, 13, 0, 2, 4, 6, 8, 10, 11, 9, 7, 5, 3, 1});
    this->_lives = ::ProjectZ::InGame::GameObjects::EnemyLives::Facade;
    this->_holeCounter = -3000.0f;
    this->_deathCount = -1000.0f;
    this->DealtPlayerDamage = false;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_s(__S(749));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossFacade::__ctor_Map_i_i_s_s(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY, ::System::String* saveKey, ::System::String* saveKeyHeart) -> ::ProjectZ::InGame::GameObjects::Bosses::BossFacade* {
    this->_objPots = ::System::Array<::ProjectZ::InGame::GameObjects::Things::ObjStone*>::New(4);
    this->_potCounter = ::System::Array<float>::New(4);
    this->_potIsActive = ::System::Array<bool>::New(4);
    this->_potPositions = ::System::Array<::Microsoft::Xna::Framework::Vector2>::Of({::Microsoft::Xna::Framework::Vector2(-4.0f, -2.0f), ::Microsoft::Xna::Framework::Vector2(3.0f, 3.0f), ::Microsoft::Xna::Framework::Vector2(-4.0f, 3.0f), ::Microsoft::Xna::Framework::Vector2(3.0f, -2.0f)});
    this->_tilePositions = ::System::Array<::Microsoft::Xna::Framework::Vector2>::Of({::Microsoft::Xna::Framework::Vector2(-4.0f, -1.0f), ::Microsoft::Xna::Framework::Vector2(-4.0f, 0.0f), ::Microsoft::Xna::Framework::Vector2(-4.0f, 1.0f), ::Microsoft::Xna::Framework::Vector2(-4.0f, 2.0f), ::Microsoft::Xna::Framework::Vector2(3.0f, -1.0f), ::Microsoft::Xna::Framework::Vector2(3.0f, 0.0f), ::Microsoft::Xna::Framework::Vector2(3.0f, 1.0f), ::Microsoft::Xna::Framework::Vector2(3.0f, 2.0f), ::Microsoft::Xna::Framework::Vector2(-3.0f, -2.0f), ::Microsoft::Xna::Framework::Vector2(-2.0f, -2.0f), ::Microsoft::Xna::Framework::Vector2(-1.0f, -2.0f), ::Microsoft::Xna::Framework::Vector2(0.0f, -2.0f), ::Microsoft::Xna::Framework::Vector2(1.0f, -2.0f), ::Microsoft::Xna::Framework::Vector2(2.0f, -2.0f), ::Microsoft::Xna::Framework::Vector2(-3.0f, 3.0f), ::Microsoft::Xna::Framework::Vector2(-2.0f, 3.0f), ::Microsoft::Xna::Framework::Vector2(-1.0f, 3.0f), ::Microsoft::Xna::Framework::Vector2(0.0f, 3.0f), ::Microsoft::Xna::Framework::Vector2(1.0f, 3.0f), ::Microsoft::Xna::Framework::Vector2(2.0f, 3.0f)});
    this->_tileOrder = ::System::Array<int32_t>::Of({12, 16, 18, 15, 14, 19, 17, 13, 0, 2, 4, 6, 8, 10, 11, 9, 7, 5, 3, 1});
    this->_lives = ::ProjectZ::InGame::GameObjects::EnemyLives::Facade;
    this->_holeCounter = -3000.0f;
    this->_deathCount = -1000.0f;
    this->DealtPlayerDamage = false;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->Tags = ::ProjectZ::InGame::Things::Values_GameObjectTag::Enemy);
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>((posX + 16)), static_cast<float>(posY), 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(-24, -6, 48, 40));
    (this->_sprite = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_CPosition(this->EntityPosition));
    (this->_saveKey = saveKey);
    (this->_saveKeyHeart = saveKeyHeart);
    (this->_tileString = ::System::String::Concat(saveKey, __S(750)));
    (this->_triggerField = ::ProjectZ::Base::RectangleF::op_Implicit(this->Map->GetField_i_i_i(posX, posY, 16)));
    this->SpawnTilesAndPots();
    if (((!::System::String::IsNullOrWhiteSpace(saveKey)) && ::System::String::op_Equality(::ProjectZ::Game1::GameManager->SaveManager->GetString_s(saveKey), __S(73))))
    {
        this->SpawnHeart();
        (this->IsDead = true);
        return this;
    }
    (this->_animatorEyes = ::ProjectZ::InGame::SaveLoad::AnimatorSaveLoad::LoadAnimator(__S(751), false));
    (this->_animatorMouth = ::ProjectZ::InGame::SaveLoad::AnimatorSaveLoad::LoadAnimator(__S(751), false));
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* hittableRectangle = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f(this->EntityPosition, -12.0f, 4.0f, 24.0f, 24.0f, 8.0f);
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* damageCollider = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f(this->EntityPosition, -12.0f, -12.0f, 24.0f, 24.0f, 8.0f);
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateInit = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t1 = this; return ::System::Delegate<void()>::Method((intptr_t)87, __t1, [__t1]() -> void { __t1->UpdateInit(); }); }()));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* statePre = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0();
    statePre->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown>())->__ctor(3500, static_cast<::System::Delegate<void(double)>*>(nullptr), ::System::Delegate<void()>::New({static_cast<::System::Object*>(this)}, [=, this]() -> void
        {
            this->_aiComponent->ChangeState(__S(752), false);
            return;
        }), true)));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateSpawn = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t2 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0(); (__t2->Init = ([&]() { auto __t3 = this; return ::System::Delegate<void()>::Method((intptr_t)88, __t3, [__t3]() -> void { __t3->InitSpawn(); }); }())); return __t2; }());
    stateSpawn->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown>())->__ctor(1000, static_cast<::System::Delegate<void(double)>*>(nullptr), ::System::Delegate<void()>::New({static_cast<::System::Object*>(this)}, [=, this]() -> void
        {
            this->_aiComponent->ChangeState(__S(753), false);
            return;
        }), true)));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* statePreBlink = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t4 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0(); (__t4->Init = ([&]() { auto __t5 = this; return ::System::Delegate<void()>::Method((intptr_t)89, __t5, [__t5]() -> void { __t5->InitPreBlink(); }); }())); return __t4; }());
    statePreBlink->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown>())->__ctor(1800, static_cast<::System::Delegate<void(double)>*>(nullptr), ::System::Delegate<void()>::New({static_cast<::System::Object*>(this)}, [=, this]() -> void
        {
            this->_aiComponent->ChangeState(__S(713), false);
            return;
        }), true)));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateBlink = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t7 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t6 = this; return ::System::Delegate<void()>::Method((intptr_t)90, __t6, [__t6]() -> void { __t6->UpdateBlink_0(); }); }())); (__t7->Init = ([&]() { auto __t8 = this; return ::System::Delegate<void()>::Method((intptr_t)91, __t8, [__t8]() -> void { __t8->InitBlink(); }); }())); return __t7; }());
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* statePostBlink = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t9 = this; return ::System::Delegate<void()>::Method((intptr_t)92, __t9, [__t9]() -> void { __t9->UpdatePostBlink(); }); }()));
    statePostBlink->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown>())->__ctor(1000, static_cast<::System::Delegate<void(double)>*>(nullptr), ([&]() { auto __t10 = this; return ::System::Delegate<void()>::Method((intptr_t)93, __t10, [__t10]() -> void { __t10->ToDialog(); }); }()), true)));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateDialog = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t11 = this; return ::System::Delegate<void()>::Method((intptr_t)94, __t11, [__t11]() -> void { __t11->UpdateDialog(); }); }()));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateIdle = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t12 = this; return ::System::Delegate<void()>::Method((intptr_t)95, __t12, [__t12]() -> void { __t12->UpdateIdle(); }); }()));
    stateIdle->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerRandomTime>())->__ctor(([&]() { auto __t13 = this; return ::System::Delegate<void()>::Method((intptr_t)96, __t13, [__t13]() -> void { __t13->BlinkAnimation(); }); }()), 1000, 2500)));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateDespawn = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0();
    stateDespawn->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown>())->__ctor(1150, ([&]() { auto __t14 = this; return ::System::Delegate<void(double)>::Method((intptr_t)97, __t14, [__t14](double __a0) -> void { __t14->DespawnTick(__a0); }); }()), ([&]() { auto __t15 = this; return ::System::Delegate<void()>::Method((intptr_t)98, __t15, [__t15]() -> void { __t15->EndDespawn(); }); }()), true)));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateHidden = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0();
    stateHidden->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown>())->__ctor(2750, static_cast<::System::Delegate<void(double)>*>(nullptr), ::System::Delegate<void()>::New({static_cast<::System::Object*>(this)}, [=, this]() -> void
        {
            this->_aiComponent->ChangeState(__S(754), false);
            return;
        }), true)));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateRespawn = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t17 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t16 = this; return ::System::Delegate<void()>::Method((intptr_t)99, __t16, [__t16]() -> void { __t16->UpdateRespawn(); }); }())); (__t17->Init = ([&]() { auto __t18 = this; return ::System::Delegate<void()>::Method((intptr_t)100, __t18, [__t18]() -> void { __t18->InitRespawn(); }); }())); return __t17; }());
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* statePreDeath = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0();
    statePreDeath->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown>())->__ctor(100, static_cast<::System::Delegate<void(double)>*>(nullptr), ::System::Delegate<void()>::New({static_cast<::System::Object*>(this)}, [=, this]() -> void
        {
            this->_damageState->OnDeathBoss(false);
            return;
        }), true)));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateDeath = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t19 = this; return ::System::Delegate<void()>::Method((intptr_t)101, __t19, [__t19]() -> void { __t19->UpdateDeath(); }); }()));
    stateDeath->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown>())->__ctor(2970, ([&]() { auto __t20 = this; return ::System::Delegate<void(double)>::Method((intptr_t)102, __t20, [__t20](double __a0) -> void { __t20->UpdateBlink_d(__a0); }); }()), ([&]() { auto __t21 = this; return ::System::Delegate<void()>::Method((intptr_t)103, __t21, [__t21]() -> void { __t21->DeathAnimationEnd(); }); }()), true)));
    (this->_aiComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AiComponent>())->__ctor());
    this->_aiComponent->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerUpdate>())->__ctor(([&]() { auto __t22 = this; return ::System::Delegate<void()>::Method((intptr_t)104, __t22, [__t22]() -> void { __t22->UpdateAnimations(); }); }()))));
    this->_aiComponent->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((this->_blinkTigger = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown>())->__ctor(528, ([&]() { auto __t23 = this; return ::System::Delegate<void(double)>::Method((intptr_t)105, __t23, [__t23](double __a0) -> void { __t23->BlinkTick(__a0); }); }()), static_cast<::System::Delegate<void()>*>(nullptr), true))));
    this->_aiComponent->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerUpdate>())->__ctor(([&]() { auto __t24 = this; return ::System::Delegate<void()>::Method((intptr_t)106, __t24, [__t24]() -> void { __t24->Update(); }); }()))));
    this->_aiComponent->States->Add(__S(755), stateInit);
    this->_aiComponent->States->Add(__S(756), statePre);
    this->_aiComponent->States->Add(__S(752), stateSpawn);
    this->_aiComponent->States->Add(__S(753), statePreBlink);
    this->_aiComponent->States->Add(__S(713), stateBlink);
    this->_aiComponent->States->Add(__S(757), statePostBlink);
    this->_aiComponent->States->Add(__S(559), stateDialog);
    this->_aiComponent->States->Add(__S(96), stateIdle);
    this->_aiComponent->States->Add(__S(758), stateDespawn);
    this->_aiComponent->States->Add(__S(759), stateHidden);
    this->_aiComponent->States->Add(__S(754), stateRespawn);
    this->_aiComponent->States->Add(__S(760), statePreDeath);
    this->_aiComponent->States->Add(__S(714), stateDeath);
    this->_aiComponent->ChangeState(__S(755), false);
    (this->_damageState = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiDamageState* { auto __t25 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiDamageState>())->__ctor(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this), static_cast<::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent*>(nullptr), this->_aiComponent, this->_sprite, this->_lives, 0, false, false, 528); (__t25->MoveBody = false); (__t25->HitMultiplierX = 0.0f); (__t25->HitMultiplierY = 0.0f); (__t25->BossHitSound = true); (__t25->PlayDeathSound = false); (__t25->DeathAnimation = false); (__t25->ExplosionOffsetY = 32); (__t25->OnLiveZeroed = ([&]() { auto __t26 = this; return ::System::Delegate<void()>::Method((intptr_t)107, __t26, [__t26]() -> void { __t26->StartDeathSequence(); }); }())); return __t25; }()));
    this->_damageState->AddBossDamageState(([&]() { auto __t27 = this; return ::System::Delegate<void()>::Method((intptr_t)103, __t27, [__t27]() -> void { __t27->DeathAnimationEnd(); }); }()));
    (this->_damageState->OnDeath = ::System::Delegate<void(bool)>::New({}, [=](bool pieceOfPower) -> void
        {
            return;
        }));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::AiComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_aiComponent));
    ([&]() { auto __t28 = ::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent::Index; auto __t29 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent* { auto __t31 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent>())->__ctor(hittableRectangle, ([&]() { auto __t30 = this; return ::System::Delegate<::ProjectZ::InGame::Things::Values_HitCollision(::ProjectZ::InGame::GameObjects::Base::GameObject*, ::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::Things::HitType, int32_t, bool)>::Method((intptr_t)108, __t30, [__t30](::ProjectZ::InGame::GameObjects::Base::GameObject* __a0, ::Microsoft::Xna::Framework::Vector2 __a1, ::ProjectZ::InGame::Things::HitType __a2, int32_t __a3, bool __a4) -> ::ProjectZ::InGame::Things::Values_HitCollision { return __t30->OnHit(__a0, __a1, __a2, __a3, __a4); }); }())); (__t31->BombMultiplier = true); return __t31; }())); this->AddComponent(__t28, __t29); }());
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent>())->__ctor_DrawTemplate_i_CPosition(([&]() { auto __t32 = this; return ::System::Delegate<void(::Microsoft::Xna::Framework::Graphics::SpriteBatch*)>::Method((intptr_t)109, __t32, [__t32](::Microsoft::Xna::Framework::Graphics::SpriteBatch* __a0) -> void { __t32->Draw(__a0); }); }()), ::ProjectZ::InGame::Things::Values::LayerBottom, this->EntityPosition)));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::KeyChangeListenerComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::KeyChangeListenerComponent>())->__ctor_KeyChangeTemplate(([&]() { auto __t33 = this; return ::System::Delegate<void()>::Method((intptr_t)110, __t33, [__t33]() -> void { __t33->OnKeyChange(); }); }()))));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent>())->__ctor_UpdateTemplate(([&]() { auto __t34 = this; return ::System::Delegate<void()>::Method((intptr_t)111, __t34, [__t34]() -> void { __t34->UpdateFall(); }); }()))));
    (this->_potCounter->at(0) = -600.0f);
    (this->_potCounter->at(1) = -300.0f);
    (this->_potCounter->at(2) = -300.0f);
    (this->_potCounter->at(3) = -300.0f);
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossFacade::UpdateFall() -> void {
    if (::ProjectZ::InGame::Map::MapManager::ObjLink->get_Body()->IsAbsorbed)
    {
        (this->DealtPlayerDamage = true);
    }
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossFacade::OnKeyChange() -> void {
    ::System::String* tileState = ::ProjectZ::Game1::GameManager->SaveManager->GetString_s(this->_tileString);
    if (::System::String::op_Equality(tileState, __S(761)))
    {
        {
            int32_t i = 0;
            for (; (i < this->_objPots->get_Length()); (i++))
            {
                if ((!this->_objPots->at(i)->MakeFlyingStone()))
                {
                    continue;
                }
                (this->_potIsActive->at(i) = true);
                break;
            }
        }
    }
    if (::System::String::op_Equality(tileState, __S(762)))
    {
        (this->_spawnHoles = true);
    }
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossFacade::Update() -> void {
    if (this->_shakeScreen)
    {
        ::ProjectZ::Game1::GameManager->ShakeScreenContinue(50, 1, 0, 0.55f, 0.0f);
    }
    {
        int32_t i = 0;
        for (; (i < this->_objPots->get_Length()); (i++))
        {
            if ((!this->_potIsActive->at(i)))
            {
                continue;
            }
            (this->_potCounter->at(i) += ::ProjectZ::Game1::DeltaTime);
            if ((this->_potCounter->at(i) > 0.0f))
            {
                (this->_objPots->at(i)->EntityPosition->Z += (0.25f * ::ProjectZ::Game1::TimeMultiplier));
            }
            if ((this->_objPots->at(i)->EntityPosition->Z > 12.0f))
            {
                (this->_objPots->at(i)->EntityPosition->Z = 12.0f);
                if ((this->_potCounter->at(i) > 1600.0f))
                {
                    (this->_potIsActive->at(i) = false);
                    this->ThrowPot(this->_objPots->at(i));
                    {
                        int32_t j = (i + 1);
                        for (; (j < this->_objPots->get_Length()); (j++))
                        {
                            if ((!this->_objPots->at(j)->MakeFlyingStone()))
                            {
                                continue;
                            }
                            (this->_potIsActive->at(j) = true);
                            break;
                        }
                    }
                }
            }
        }
    }
    if (this->_spawnHoles)
    {
        (this->_holeCounter -= ::ProjectZ::Game1::DeltaTime);
        if ((this->_holeCounter < 0.0f))
        {
            (this->_holeCounter = static_cast<float>(::ProjectZ::Game1::RandomNumber->Next(1600, 3500)));
            float posX = ((this->EntityPosition->get_X() - 40.0f) + static_cast<float>(::ProjectZ::Game1::RandomNumber->Next(0, 80)));
            float posY = ((this->EntityPosition->get_Y() - 8.0f) + static_cast<float>(::ProjectZ::Game1::RandomNumber->Next(0, 48)));
            ::ProjectZ::InGame::GameObjects::Bosses::BossFacadeHole* objHole = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Bosses::BossFacadeHole>())->__ctor(this->Map, ::Microsoft::Xna::Framework::Vector2(posX, posY));
            this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(objHole));
        }
    }
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossFacade::ThrowPot(::ProjectZ::InGame::GameObjects::Things::ObjStone* objPot) -> void {
    if ((this->_lives <= 0))
    {
        objPot->LetGo();
        return;
    }
    ::Microsoft::Xna::Framework::Vector2 playerDirection = (::ProjectZ::InGame::Map::MapManager::ObjLink->get_Position() - ::Microsoft::Xna::Framework::Vector2(objPot->EntityPosition->get_X(), ((objPot->EntityPosition->get_Y() - objPot->EntityPosition->Z) + 2.0f)));
    if ((playerDirection != ::Microsoft::Xna::Framework::Vector2::get_Zero()))
    {
        (playerDirection).Normalize();
    }
    objPot->ThrowStone((playerDirection * 2.0f));
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossFacade::SpawnTilesAndPots() -> void {
    {
        int32_t i = 0;
        for (; (i < this->_potPositions->get_Length()); (i++))
        {
            ::System::Array<::System::Object*>* parameter = ::ProjectZ::InGame::SaveLoad::MapData::GetParameter(__S(763), static_cast<::System::Array<::System::String*>*>(nullptr));
            (parameter->at(1) = ::System::box<int32_t>(static_cast<int32_t>((this->EntityPosition->get_X() + ((this->_potPositions->at(i)).X * static_cast<float>(::ProjectZ::InGame::Things::Values::TileSize))))));
            (parameter->at(2) = ::System::box<int32_t>(static_cast<int32_t>((this->EntityPosition->get_Y() + ((this->_potPositions->at(i)).Y * static_cast<float>(::ProjectZ::InGame::Things::Values::TileSize))))));
            (this->_objPots->at(i) = ::System::cast<::ProjectZ::InGame::GameObjects::Things::ObjStone>(::ProjectZ::InGame::Map::ObjectManager::GetGameObject(this->Map, __S(763), parameter)));
            (this->_objPots->at(i)->OnDamagedPlayer = ::System::Delegate<void()>::New({static_cast<::System::Object*>(this)}, [=, this]() -> void
                {
                    (this->DealtPlayerDamage = true);
                    return;
                }));
            this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this->_objPots->at(i)));
        }
    }
    ::ProjectZ::Game1::GameManager->SaveManager->SetString(this->_tileString, __S(7));
    {
        int32_t i = 0;
        for (; (i < this->_tilePositions->get_Length()); (i++))
        {
            int32_t posX = static_cast<int32_t>((this->EntityPosition->get_X() + ((this->_tilePositions->at(i)).X * static_cast<float>(::ProjectZ::InGame::Things::Values::TileSize))));
            int32_t posY = static_cast<int32_t>((this->EntityPosition->get_Y() + ((this->_tilePositions->at(i)).Y * static_cast<float>(::ProjectZ::InGame::Things::Values::TileSize))));
            ::ProjectZ::InGame::GameObjects::Enemies::EnemyFlyingTile* flyingTile = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Enemies::EnemyFlyingTile>())->__ctor_Map_i_i_s_i_i(this->Map, posX, posY, this->_tileString, (this->_tileOrder->at(i) + 1), 1);
            (flyingTile->OnHitPlayer = ::System::Delegate<void()>::New({static_cast<::System::Object*>(this)}, [=, this]() -> void
                {
                    (this->DealtPlayerDamage = true);
                    return;
                }));
            this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(flyingTile));
        }
    }
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossFacade::UpdateDeath() -> void {
    (this->_deathCount += ::ProjectZ::Game1::DeltaTime);
    if ((this->_deathCount < 100.0f))
    {
        return;
    }
    (this->_deathCount -= 100.0f);
    ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(685), true, 1.0f, 0.0f, false, 0.0f);
    int32_t posX = (((static_cast<int32_t>(this->EntityPosition->get_X()) + ::ProjectZ::Game1::RandomNumber->Next(0, 32)) - 8) - 16);
    int32_t posY = (((static_cast<int32_t>(this->EntityPosition->get_Y()) - static_cast<int32_t>(this->EntityPosition->Z)) + ::ProjectZ::Game1::RandomNumber->Next(0, 32)) - 8);
    this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Effects::ObjAnimator>())->__ctor_Map_i_i_i_s_s_b(this->Map, posX, posY, ::ProjectZ::InGame::Things::Values::LayerTop, __S(688), __S(196), true)));
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossFacade::UpdateBlink_d(double time_) -> void {
    int32_t blinkTime = 66;
    (this->_drawEffect = ((::System::fmod_(time_, static_cast<double>((blinkTime * 2))) < static_cast<double>(blinkTime)) ? ::ProjectZ::InGame::Graphics::Resources::DamageSpriteShader0 : static_cast<::ProjectZ::InGame::Graphics::SpriteShader*>(nullptr)));
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossFacade::UpdateInit() -> void {
    if ((this->_triggerField).Contains_Vector2(::ProjectZ::InGame::Map::MapManager::ObjLink->get_CenterPosition()))
    {
        ::ProjectZ::Game1::AudioManager->SetMusicFadeTransition(24, 2, 350.0f);
        this->_aiComponent->ChangeState(__S(756), false);
    }
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossFacade::BlinkTick(double time_) -> void {
    int32_t blinkTime = 66;
    (this->_drawEffect = ((::System::fmod_(time_, static_cast<double>((blinkTime * 2))) >= static_cast<double>(blinkTime)) ? ::ProjectZ::InGame::Graphics::Resources::DamageSpriteShader0 : static_cast<::ProjectZ::InGame::Graphics::SpriteShader*>(nullptr)));
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossFacade::DespawnTick(double counter) -> void {
    this->_animatorEyes->Play_s(((counter > 262.8571472167969) ? __S(764) : __S(765)));
    this->_animatorMouth->Play_s(((counter > 525.7142944335938) ? __S(766) : __S(767)));
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossFacade::EndDespawn() -> void {
    this->_aiComponent->ChangeState(__S(759), false);
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossFacade::InitSpawn() -> void {
    if (this->_introPlayed)
    {
        (this->_hittable = true);
    }
    this->_animatorEyes->Play_s(__S(765));
    this->_animatorMouth->Play_s(__S(767));
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossFacade::InitPreBlink() -> void {
    this->_animatorEyes->Play_s(__S(764));
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossFacade::InitBlink() -> void {
    (this->_blinkCount = 0);
    this->_animatorEyes->Play_s(__S(768));
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossFacade::UpdateBlink_0() -> void {
    if ((!this->_animatorEyes->IsPlaying))
    {
        (this->_blinkCount++);
        if ((this->_blinkCount >= 2))
        {
            this->_animatorEyes->Play_s(__S(764));
            this->_animatorMouth->Play_s(__S(766));
            this->_aiComponent->ChangeState(__S(757), false);
            return;
        }
        this->_animatorEyes->Play_s(__S(768));
    }
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossFacade::UpdatePostBlink() -> void {
    if ((!this->_animatorEyes->IsPlaying))
    {
        this->_animatorEyes->Play_s(__S(769));
    }
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossFacade::ToDialog() -> void {
    this->_aiComponent->ChangeState(__S(559), false);
    ::ProjectZ::Game1::GameManager->StartDialogPath(__S(770));
    (this->_introPlayed = true);
    (this->_hittable = true);
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossFacade::UpdateDialog() -> void {
    if ((!::ProjectZ::Game1::GameManager->InGameOverlay->TextboxOverlay->IsOpen))
    {
        ::ProjectZ::Game1::GameManager->SaveManager->SetString(this->_tileString, __S(73));
        (this->_shakeScreen = true);
        this->_aiComponent->ChangeState(__S(96), false);
    }
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossFacade::UpdateAnimations() -> void {
    this->_animatorEyes->Update();
    this->_animatorMouth->Update();
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossFacade::BlinkAnimation() -> void {
    this->_animatorEyes->Play_s(__S(771));
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossFacade::UpdateIdle() -> void {
    if ((!this->_animatorEyes->IsPlaying))
    {
        this->_animatorEyes->Play_s(__S(769));
    }
    if (this->_wasHit)
    {
        (this->_wasHit = false);
        this->ToDespawn();
    }
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossFacade::ToDespawn() -> void {
    (this->_hittable = false);
    this->_aiComponent->ChangeState(__S(758), false);
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossFacade::InitRespawn() -> void {
    this->_animatorEyes->Play_s(__S(772));
    this->_animatorMouth->Play_s(__S(773));
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossFacade::UpdateRespawn() -> void {
    if ((!this->_animatorEyes->IsPlaying))
    {
        (this->_hittable = true);
        this->_aiComponent->ChangeState(__S(96), false);
    }
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossFacade::IsVisible() -> bool {
    return ((!::System::String::op_Equality(this->_aiComponent->CurrentStateId, __S(755)) && !::System::String::op_Equality(this->_aiComponent->CurrentStateId, __S(756))) && !::System::String::op_Equality(this->_aiComponent->CurrentStateId, __S(759)));
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossFacade::Draw(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch) -> void {
    if ((!this->IsVisible()))
    {
        return;
    }
    ::ProjectZ::InGame::Graphics::SpriteShader* damageShader = this->_sprite->SpriteShader;
    if ((static_cast<::System::Object*>(damageShader) != static_cast<::System::Object*>(nullptr)))
    {
        spriteBatch->End();
        ::ProjectZ::InGame::Map::ObjectManager::SpriteBatchBegin(spriteBatch, damageShader);
    }
    this->_animatorEyes->Draw(spriteBatch, ::Microsoft::Xna::Framework::Vector2(this->EntityPosition->get_X(), this->EntityPosition->get_Y()), ::Microsoft::Xna::Framework::Color::get_White());
    this->_animatorMouth->Draw(spriteBatch, ::Microsoft::Xna::Framework::Vector2(this->EntityPosition->get_X(), (this->EntityPosition->get_Y() + 23.0f)), ::Microsoft::Xna::Framework::Color::get_White());
    if ((static_cast<::System::Object*>(damageShader) != static_cast<::System::Object*>(nullptr)))
    {
        spriteBatch->End();
        ::ProjectZ::InGame::Map::ObjectManager::SpriteBatchBegin(spriteBatch, static_cast<::ProjectZ::InGame::Graphics::SpriteShader*>(nullptr));
    }
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossFacade::OnHit(::ProjectZ::InGame::GameObjects::Base::GameObject* gameObject, ::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::Things::HitType hitType, int32_t damage, bool pieceOfPower) -> ::ProjectZ::InGame::Things::Values_HitCollision {
    if ((((!this->_hittable) || (!this->IsVisible())) || ((hitType & ::ProjectZ::InGame::Things::HitType::Bomb) == static_cast<::ProjectZ::InGame::Things::HitType>(0))))
    {
        return ::ProjectZ::InGame::Things::Values_HitCollision::None;
    }
    if ((this->_damageState->DamageTrigger->CurrentTime > 0.0))
    {
        return ::ProjectZ::InGame::Things::Values_HitCollision::None;
    }
    ::ProjectZ::InGame::Things::Values_HitCollision hitCollision = this->_damageState->OnHit(gameObject, direction, hitType, damage, false);
    if ((hitCollision != ::ProjectZ::InGame::Things::Values_HitCollision::None))
    {
        (this->_wasHit = true);
    }
    return hitCollision;
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossFacade::StartDeathSequence() -> void {
    (this->_spawnHoles = false);
    ::ProjectZ::Game1::GameManager->SaveManager->SetString(this->_tileString, __S(468));
    (this->_hittable = false);
    (this->_shakeScreen = false);
    ::ProjectZ::Game1::AudioManager->SetMusicFadeTransition(93, 2, 350.0f);
    ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(689), true, 1.0f, 0.0f, false, 0.0f);
    this->_aiComponent->ChangeState(__S(760), false);
    ::ProjectZ::Game1::GameManager->StartDialogPath(__S(774));
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossFacade::DeathAnimationEnd() -> void {
    if ((!::System::String::IsNullOrEmpty(this->_saveKey)))
    {
        ::ProjectZ::Game1::GameManager->SaveManager->SetString(this->_saveKey, __S(73));
    }
    ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(717), true, 1.0f, 0.0f, false, 0.0f);
    this->SpawnHeart();
    if ((!this->DealtPlayerDamage))
    {
        ::ProjectZ::InGame::SaveLoad::AchievementManager::Earn(79, true);
    }
    this->Map->Objects->DeleteObjects->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossFacade::SpawnHeart() -> void {
    this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Things::ObjItem>())->__ctor_Map_i_i_s_s_s_s_b(this->Map, (static_cast<int32_t>(this->EntityPosition->get_X()) - 8), (static_cast<int32_t>(this->EntityPosition->get_Y()) + 8), __S(691), __S(775), __S(438), static_cast<::System::String*>(nullptr), false)));
}

// ---- ObjDungeonSwitch.cs
auto ::ProjectZ::InGame::GameObjects::Dungeon::ObjDungeonSwitch::__ctor_0() -> ::ProjectZ::InGame::GameObjects::Dungeon::ObjDungeonSwitch* {
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_s(__S(1370));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Dungeon::ObjDungeonSwitch::__ctor_Map_i_i_s(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY, ::System::String* key) -> ::ProjectZ::InGame::GameObjects::Dungeon::ObjDungeonSwitch* {
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>(posX), static_cast<float>((posY + 16)), 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(0, -16, 16, 16));
    (this->_key = key);
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* hittableBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_f_f_f_f_f_f(static_cast<float>(posX), static_cast<float>(posY), 0.0f, 16.0f, 16.0f, 16.0f);
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* collisionBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_f_f_f_f_f_f(static_cast<float>((posX + 1)), static_cast<float>((posY + 4)), 0.0f, 14.0f, 12.0f, 16.0f);
    (this->_sprite = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_s_CPosition_Vector2(__S(1370), this->EntityPosition, ::Microsoft::Xna::Framework::Vector2(0.0f, -16.0f)));
    if ((!::System::String::IsNullOrEmpty(this->_key)))
    {
        this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent>())->__ctor(hittableBox, ([&]() { auto __t1 = this; return ::System::Delegate<::ProjectZ::InGame::Things::Values_HitCollision(::ProjectZ::InGame::GameObjects::Base::GameObject*, ::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::Things::HitType, int32_t, bool)>::Method((intptr_t)1387, __t1, [__t1](::ProjectZ::InGame::GameObjects::Base::GameObject* __a0, ::Microsoft::Xna::Framework::Vector2 __a1, ::ProjectZ::InGame::Things::HitType __a2, int32_t __a3, bool __a4) -> ::ProjectZ::InGame::Things::Values_HitCollision { return __t1->OnHit(__a0, __a1, __a2, __a3, __a4); }); }()))));
    }
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::CollisionComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BoxCollisionComponent>())->__ctor(collisionBox, static_cast<::ProjectZ::InGame::Things::Values_CollisionTypes>(16777217))));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent>())->__ctor_UpdateTemplate(([&]() { auto __t2 = this; return ::System::Delegate<void()>::Method((intptr_t)1388, __t2, [__t2]() -> void { __t2->Update(); }); }()))));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DrawCSpriteComponent>())->__ctor(this->_sprite, ::ProjectZ::InGame::Things::Values::LayerPlayer)));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Dungeon::ObjDungeonSwitch::Update() -> void {
    if ((this->_hitCooldown > 0.0f))
    {
        (this->_hitCooldown -= ::ProjectZ::Game1::DeltaTime);
    }
    if ((this->_colorCounter > 0.0f))
    {
        (this->_colorCounter -= ::ProjectZ::Game1::DeltaTime);
        (this->_sprite->SpriteShader = ::ProjectZ::InGame::Graphics::Resources::DamageSpriteShader0);
    }
    else
    {
        (this->_sprite->SpriteShader = static_cast<::ProjectZ::InGame::Graphics::SpriteShader*>(nullptr));
    }
}

auto ::ProjectZ::InGame::GameObjects::Dungeon::ObjDungeonSwitch::OnHit(::ProjectZ::InGame::GameObjects::Base::GameObject* gameObject, ::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::Things::HitType hitType, int32_t damage, bool pieceOfPower) -> ::ProjectZ::InGame::Things::Values_HitCollision {
    if ((this->_hitCooldown > 0.0f))
    {
        return ::ProjectZ::InGame::Things::Values_HitCollision::Blocking;
    }
    (this->_hitCooldown = 250.0f);
    (this->_colorCounter = 133.33334f);
    ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(682), true, 1.0f, 0.0f, false, 0.0f);
    ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(1116), true, 1.0f, 0.0f, false, 0.0f);
    ::System::String* lastState = ::ProjectZ::Game1::GameManager->SaveManager->GetString_s_s(this->_key, __S(7));
    ::ProjectZ::Game1::GameManager->SaveManager->SetString(this->_key, (::System::String::op_Equality(lastState, __S(7)) ? __S(73) : __S(7)));
    return ::ProjectZ::InGame::Things::Values_HitCollision::Blocking;
}

// ---- ObjPowerupSpark.cs
auto ::ProjectZ::InGame::GameObjects::Effects::ObjPowerupSparks::__ctor(::ProjectZ::InGame::Map::Map* map, ::Microsoft::Xna::Framework::Vector2 linkPosition) -> ::ProjectZ::InGame::GameObjects::Effects::ObjPowerupSparks* {
    this->_spread = 24;
    this->_moveSpeed = 1.25f;
    this->_sparks = ::System::Array<::ProjectZ::InGame::GameObjects::Effects::ObjSwordShotSpark*>::New(4);
    this->_arrived = ::System::Array<bool>::New(4);
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->_endPosition = (linkPosition + ::ProjectZ::InGame::GameObjects::Effects::ObjPowerupSparks::_convergeOffset));
    ::System::Array<::Microsoft::Xna::Framework::Vector2>* corners = ::System::Array<::Microsoft::Xna::Framework::Vector2>::Of({::Microsoft::Xna::Framework::Vector2(((this->_endPosition).X - static_cast<float>(this->_spread)), ((this->_endPosition).Y - static_cast<float>(this->_spread))), ::Microsoft::Xna::Framework::Vector2(((this->_endPosition).X + static_cast<float>(this->_spread)), ((this->_endPosition).Y - static_cast<float>(this->_spread))), ::Microsoft::Xna::Framework::Vector2(((this->_endPosition).X - static_cast<float>(this->_spread)), ((this->_endPosition).Y + static_cast<float>(this->_spread))), ::Microsoft::Xna::Framework::Vector2(((this->_endPosition).X + static_cast<float>(this->_spread)), ((this->_endPosition).Y + static_cast<float>(this->_spread)))});
    {
        int32_t i = 0;
        for (; (i < corners->get_Length()); (i++))
        {
            (this->_sparks->at(i) = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Effects::ObjSwordShotSpark>())->__ctor(map, static_cast<int32_t>((corners->at(i)).X), static_cast<int32_t>((corners->at(i)).Y), 0, 0));
            map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this->_sparks->at(i)));
            this->_sparks->at(i)->Animator->Pause();
        }
    }
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent>())->__ctor_UpdateTemplate(([&]() { auto __t1 = this; return ::System::Delegate<void()>::Method((intptr_t)1406, __t1, [__t1]() -> void { __t1->Update(); }); }()))));
    map->Objects->RegisterFreezePersistObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Effects::ObjPowerupSparks::Update() -> void {
    bool allArrived = true;
    {
        int32_t i = 0;
        for (; (i < this->_sparks->get_Length()); (i++))
        {
            if ((!this->_arrived->at(i)))
            {
                (this->_arrived->at(i) = this->MoveTowardsTarget(this->_sparks->at(i)));
            }
            (allArrived &= this->_arrived->at(i));
        }
    }
    if ((!allArrived))
    {
        return;
    }
    if ((!this->_playedRun))
    {
        (this->_playedRun = true);
        {
            int32_t i = 0;
            for (; (i < this->_sparks->get_Length()); (i++))
            {
                this->_sparks->at(i)->Animator->Play_s(__S(196));
            }
        }
    }
    bool stillPlaying = false;
    {
        int32_t i = 0;
        for (; (i < this->_sparks->get_Length()); (i++))
        {
            this->_sparks->at(i)->Animator->Update();
            (stillPlaying |= this->_sparks->at(i)->Animator->IsPlaying);
        }
    }
    if (stillPlaying)
    {
        return;
    }
    {
        int32_t i = 0;
        for (; (i < this->_sparks->get_Length()); (i++))
        {
            this->Map->Objects->DeleteObjects->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this->_sparks->at(i)));
        }
    }
    this->Map->Objects->DeleteObjects->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
}

auto ::ProjectZ::InGame::GameObjects::Effects::ObjPowerupSparks::MoveTowardsTarget(::ProjectZ::InGame::GameObjects::Effects::ObjSwordShotSpark* spark) -> bool {
    ::Microsoft::Xna::Framework::Vector2 direction = (this->_endPosition - spark->EntityPosition->get_Position());
    float distance = (direction).Length();
    float step = (this->_moveSpeed * ::ProjectZ::Game1::TimeMultiplier);
    if ((distance <= step))
    {
        spark->EntityPosition->Set_Vector2(this->_endPosition);
        return true;
    }
    (direction).Normalize();
    spark->EntityPosition->Set_Vector2((spark->EntityPosition->get_Position() + (direction * step)));
    return false;
}

// ---- EnemyBombiteRespawner.cs
auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyBombiteRespawner::__ctor(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY, ::ProjectZ::Base::RectangleF field, bool green) -> ::ProjectZ::InGame::GameObjects::Enemies::EnemyBombiteRespawner* {
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>(posX), static_cast<float>(posY), 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(0, 0, 16, 16));
    (this->_green = green);
    (this->_field = field);
    (this->_objectField = this->Map->GetField_Vector2(::Microsoft::Xna::Framework::Vector2(static_cast<float>((posX + 8)), static_cast<float>((posY + 8)))));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent>())->__ctor_UpdateTemplate(([&]() { auto __t1 = this; return ::System::Delegate<void()>::Method((intptr_t)548, __t1, [__t1]() -> void { __t1->Update(); }); }()))));
    this->Map->Objects->RegisterAlwaysAnimateObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyBombiteRespawner::Update() -> void {
    if (::ProjectZ::InGame::Map::Camera::get_ClassicMode())
    {
        if (::ProjectZ::InGame::Map::MapManager::ObjLink->FieldTransition(this->_objectField))
        {
            this->SpawnBombite();
        }
    }
    else
    {
        if ((!(this->_field).Contains_Vector2(::ProjectZ::InGame::Map::MapManager::ObjLink->get_CenterPosition())))
        {
            this->SpawnBombite();
        }
    }
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyBombiteRespawner::SpawnBombite() -> void {
    this->Map->Objects->DeleteObjects->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
    if ((!::ProjectZ::InGame::Map::Camera::get_ClassicMode()))
    {
        ::ProjectZ::InGame::GameObjects::Effects::ObjAnimator* anim = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Effects::ObjAnimator>())->__ctor_Map_i_i_i_s_s_b(this->Map, static_cast<int32_t>(this->EntityPosition->get_X()), static_cast<int32_t>(this->EntityPosition->get_Y()), ::ProjectZ::InGame::Things::Values::LayerTop, __S(688), __S(196), true);
        this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(anim));
        ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(1080), true, 1.0f, 0.0f, false, 0.0f);
    }
    if (this->_green)
    {
        this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Enemies::EnemyBombiteGreen>())->__ctor_Map_i_i(this->Map, static_cast<int32_t>(this->EntityPosition->get_X()), static_cast<int32_t>(this->EntityPosition->get_Y()))));
    }
    else
    {
        this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Enemies::EnemyBombite>())->__ctor_Map_i_i(this->Map, static_cast<int32_t>(this->EntityPosition->get_X()), static_cast<int32_t>(this->EntityPosition->get_Y()))));
    }
}

// ---- EnemyBuzzBlob.cs
auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyBuzzBlob::__ctor_0() -> ::ProjectZ::InGame::GameObjects::Enemies::EnemyBuzzBlob* {
    this->_moveSpeed = 0.33f;
    this->_lives = ::ProjectZ::InGame::GameObjects::EnemyLives::BuzzBlob;
    this->_dropIndex = 14;
    this->_offsetY = 1;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_s(__S(1094));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyBuzzBlob::__ctor_Map_i_i(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY) -> ::ProjectZ::InGame::GameObjects::Enemies::EnemyBuzzBlob* {
    this->_moveSpeed = 0.33f;
    this->_lives = ::ProjectZ::InGame::GameObjects::EnemyLives::BuzzBlob;
    this->_dropIndex = 14;
    this->_offsetY = 1;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->Tags = ::ProjectZ::InGame::Things::Values_GameObjectTag::Enemy);
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>((posX + 8)), static_cast<float>((posY + 16)), 0.0f));
    (this->ResetPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>((posX + 8)), static_cast<float>((posY + 16)), 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(-10, -16, 20, 20));
    (this->CanReset = true);
    (this->OnReset = ([&]() { auto __t1 = this; return ::System::Delegate<void()>::Method((intptr_t)573, __t1, [__t1]() -> void { __t1->Reset(); }); }()));
    (this->_animator = ::ProjectZ::InGame::SaveLoad::AnimatorSaveLoad::LoadAnimator(__S(1095), false));
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite* sprite = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_CPosition(this->EntityPosition);
    ::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent* animationComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent>())->__ctor(this->_animator, sprite, ::Microsoft::Xna::Framework::Vector2(-6.0f, -16.0f));
    (this->_body = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent* { auto __t2 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent>())->__ctor(this->EntityPosition, -4, -10, 8, 10, 8); (__t2->MoveCollision = ([&]() { auto __t3 = this; return ::System::Delegate<void(::ProjectZ::InGame::Things::Values_BodyCollision)>::Method((intptr_t)574, __t3, [__t3](::ProjectZ::InGame::Things::Values_BodyCollision __a0) -> void { __t3->OnMoveCollision(__a0); }); }())); (__t2->CollisionTypes = static_cast<::ProjectZ::InGame::Things::Values_CollisionTypes>(1048577)); (__t2->AvoidTypes = static_cast<::ProjectZ::InGame::Things::Values_CollisionTypes>(130)); (__t2->FieldRectangle = ::ProjectZ::Base::RectangleF::op_Implicit(map->GetField_i_i(posX, posY))); (__t2->IgnoreInsideCollision = false); (__t2->InsideCollisionEscape = 0.5f); return __t2; }()));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateWalking = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t4 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0(); (__t4->Init = ([&]() { auto __t5 = this; return ::System::Delegate<void()>::Method((intptr_t)575, __t5, [__t5]() -> void { __t5->InitWalking(); }); }())); return __t4; }());
    stateWalking->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerRandomTime>())->__ctor(::System::Delegate<void()>::New({static_cast<::System::Object*>(this)}, [=, this]() -> void
        {
            this->_aiComponent->ChangeState(__S(1049), false);
            return;
        }), 500, 1000)));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateShocking = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t6 = this; return ::System::Delegate<void()>::Method((intptr_t)576, __t6, [__t6]() -> void { __t6->UpdateShocking(); }); }()));
    stateShocking->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown>())->__ctor(550, static_cast<::System::Delegate<void(double)>*>(nullptr), ::System::Delegate<void()>::New({static_cast<::System::Object*>(this)}, [=, this]() -> void
        {
            this->_aiComponent->ChangeState(__S(1096), false);
            return;
        }), true)));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* statePostShock = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t7 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0(); (__t7->Init = ([&]() { auto __t8 = this; return ::System::Delegate<void()>::Method((intptr_t)577, __t8, [__t8]() -> void { __t8->InitPostShock(); }); }())); return __t7; }());
    statePostShock->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown>())->__ctor(350, static_cast<::System::Delegate<void(double)>*>(nullptr), ::System::Delegate<void()>::New({static_cast<::System::Object*>(this)}, [=, this]() -> void
        {
            this->_aiComponent->ChangeState(__S(1049), false);
            return;
        }), true)));
    (this->_aiComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AiComponent>())->__ctor());
    this->_aiComponent->States->Add(__S(1049), stateWalking);
    this->_aiComponent->States->Add(__S(1097), stateShocking);
    this->_aiComponent->States->Add(__S(1096), statePostShock);
    (this->_damageState = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiDamageState* { auto __t9 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiDamageState>())->__ctor(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this), this->_body, this->_aiComponent, sprite, this->_lives, this->_dropIndex, false, true, 396); (__t9->OnDeath = ([&]() { auto __t10 = this; return ::System::Delegate<void(bool)>::Method((intptr_t)578, __t10, [__t10](bool __a0) -> void { __t10->OnDeath(__a0); }); }())); (__t9->OnBurn = ([&]() { auto __t11 = this; return ::System::Delegate<void()>::Method((intptr_t)579, __t11, [__t11]() -> void { __t11->OnBurn(); }); }())); return __t9; }()));
    (this->_aiStunnedState = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiStunnedState* { auto __t12 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiStunnedState>())->__ctor(this->_body, this->_aiComponent, animationComponent, 3300, 900); (__t12->ShakeOffset = 1.0f); (__t12->SilentStateChange = false); (__t12->ReturnState = __S(1049)); (__t12->OnStun = ([&]() { auto __t13 = this; return ::System::Delegate<void()>::Method((intptr_t)580, __t13, [__t13]() -> void { __t13->OnStun(); }); }())); (__t12->OnStunRelease = ([&]() { auto __t14 = this; return ::System::Delegate<void()>::Method((intptr_t)581, __t14, [__t14]() -> void { __t14->OnStunRelease(); }); }())); return __t12; }()));
    (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiFallState>())->__ctor(this->_aiComponent, this->_body, ([&]() { auto __t15 = this; return ::System::Delegate<void()>::Method((intptr_t)582, __t15, [__t15]() -> void { __t15->OnHolePull(); }); }()), ([&]() { auto __t16 = this; return ::System::Delegate<void()>::Method((intptr_t)583, __t16, [__t16]() -> void { __t16->OnHoleDeath(); }); }()), 400);
    ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiDeepWaterState* { auto __t17 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiDeepWaterState>())->__ctor(this->_body); (__t17->FallTime = 50); return __t17; }());
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* interactionBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, -10.0f, -16.0f, 0.0f, 20.0f, 20.0f, 8.0f, false);
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* hittableBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, -6.0f, -14.0f, 0.0f, 12.0f, 14.0f, 8.0f, false);
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* damageBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, -2.0f, -10.0f, 0.0f, 4.0f, 8.0f, 4.0f, false);
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* pushableBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, -4.0f, -11.0f, 0.0f, 8.0f, 11.0f, 4.0f, false);
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::AiComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_aiComponent));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BaseAnimationComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(animationComponent));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_body));
    ([&]() { auto __t18 = ::ProjectZ::InGame::GameObjects::Base::Components::CarriableComponent::Index; auto __t19 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_carriableComponent = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::CarriableComponent* { auto __t23 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::CarriableComponent>())->__ctor((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CRectangle>())->__ctor_CPosition_Rectangle_b(this->EntityPosition, ::Microsoft::Xna::Framework::Rectangle(-6, -12, 12, 12), false), ([&]() { auto __t20 = this; return ::System::Delegate<::Microsoft::Xna::Framework::Vector3()>::Method((intptr_t)584, __t20, [__t20]() -> ::Microsoft::Xna::Framework::Vector3 { return __t20->CarryInit(); }); }()), ([&]() { auto __t21 = this; return ::System::Delegate<bool(::Microsoft::Xna::Framework::Vector3)>::Method((intptr_t)585, __t21, [__t21](::Microsoft::Xna::Framework::Vector3 __a0) -> bool { return __t21->CarryUpdate(__a0); }); }()), ([&]() { auto __t22 = this; return ::System::Delegate<void(::Microsoft::Xna::Framework::Vector2)>::Method((intptr_t)586, __t22, [__t22](::Microsoft::Xna::Framework::Vector2 __a0) -> void { __t22->CarryThrow(__a0); }); }())); (__t23->IsInstant = true); (__t23->StartGrabbing = ([&]() { auto __t24 = this; return ::System::Delegate<void()>::Method((intptr_t)587, __t24, [__t24]() -> void { __t24->StartGrabbing(); }); }())); (__t23->IsActive = false); return __t23; }()))); this->AddComponent(__t18, __t19); }());
    ([&]() { auto __t25 = ::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent::Index; auto __t26 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_damageField = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent>())->__ctor(damageBox, ::ProjectZ::InGame::Things::HitType::Enemy, 4))); this->AddComponent(__t25, __t26); }());
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawComponent>())->__ctor_BodyComponent_CSprite_i(this->_body, sprite, ::ProjectZ::InGame::Things::Values::LayerPlayer)));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawShadowComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DrawShadowCSpriteComponent>())->__ctor(sprite)));
    ([&]() { auto __t27 = ::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent::Index; auto __t28 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_hitComponent = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent* { auto __t30 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent>())->__ctor(hittableBox, ([&]() { auto __t29 = this; return ::System::Delegate<::ProjectZ::InGame::Things::Values_HitCollision(::ProjectZ::InGame::GameObjects::Base::GameObject*, ::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::Things::HitType, int32_t, bool)>::Method((intptr_t)588, __t29, [__t29](::ProjectZ::InGame::GameObjects::Base::GameObject* __a0, ::Microsoft::Xna::Framework::Vector2 __a1, ::ProjectZ::InGame::Things::HitType __a2, int32_t __a3, bool __a4) -> ::ProjectZ::InGame::Things::Values_HitCollision { return __t29->OnHit(__a0, __a1, __a2, __a3, __a4); }); }())); (__t30->StunHookshot = true); (__t30->ArrowMultiplier = true); (__t30->BombMultiplier = true); (__t30->BoomerangMultiplier = true); (__t30->ThrownMultiplier = true); return __t30; }()))); this->AddComponent(__t27, __t28); }());
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::InteractComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::InteractComponent>())->__ctor(interactionBox, ([&]() { auto __t31 = this; return ::System::Delegate<bool()>::Method((intptr_t)589, __t31, [__t31]() -> bool { return __t31->OnInteract(); }); }()))));
    ([&]() { auto __t32 = ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent::Index; auto __t33 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_pushComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent>())->__ctor_CBox_PushableTemplate(pushableBox, ([&]() { auto __t34 = this; return ::System::Delegate<bool(::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType)>::Method((intptr_t)590, __t34, [__t34](::Microsoft::Xna::Framework::Vector2 __a0, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType __a1) -> bool { return __t34->OnPush(__a0, __a1); }); }())))); this->AddComponent(__t32, __t33); }());
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent>())->__ctor_UpdateTemplate(([&]() { auto __t35 = this; return ::System::Delegate<void()>::Method((intptr_t)591, __t35, [__t35]() -> void { __t35->Update(); }); }()))));
    this->_aiComponent->ChangeState(__S(1049), false);
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyBuzzBlob::Reset() -> void {
    if (this->_carriableComponent->IsPickedUp)
    {
        return;
    }
    (this->_isCukeman = false);
    this->_animator->Play_s(__S(232));
    this->_aiComponent->ChangeState(__S(1049), false);
    this->_aiComponent->ChangeState(__S(1049), false);
    (this->_damageField->IsActive = true);
    (this->_hitComponent->IsActive = true);
    (this->_pushComponent->IsActive = true);
    (this->_damageState->CurrentLives = ::ProjectZ::InGame::GameObjects::EnemyLives::BuzzBlob);
    (::ProjectZ::Game1::GameManager->UseShockEffect = false);
    (this->_animator->SpeedMultiplier = 1.0f);
    (this->_isThrown = false);
    this->_aiStunnedState->EndStun();
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyBuzzBlob::OnStun() -> void {
    (this->_carriableComponent->IsActive = true);
    (this->_damageField->IsActive = false);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyBuzzBlob::OnStunRelease() -> void {
    (this->_carriableComponent->IsActive = false);
    (this->_damageField->IsActive = true);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyBuzzBlob::Update() -> void {
    if (this->_isThrown)
    {
        ::Microsoft::Xna::Framework::Vector3 pos = ::Microsoft::Xna::Framework::Vector3((this->EntityPosition->get_X() - 7.0f), (this->EntityPosition->get_Y() - 14.0f), this->EntityPosition->Z);
        ::Microsoft::Xna::Framework::Vector3 size = ::Microsoft::Xna::Framework::Vector3(14.0f, 14.0f, 8.0f);
        ::ProjectZ::Base::Box throwBox = ::ProjectZ::Base::Box(pos, size);
        if ((this->Map->Objects->Hit_GameObject_Vector2_Box_HitType_i_b_b(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this), (throwBox).get_Center(), throwBox, ::ProjectZ::InGame::Things::HitType::ThrownObject, 2, false, true) != static_cast<::ProjectZ::InGame::Things::Values_HitCollision>(0)))
        {
            ((this->_body->Velocity).X = ((-(this->_body->Velocity).X) * 0.5f));
            ((this->_body->Velocity).Y = ((-(this->_body->Velocity).Y) * 0.5f));
        }
    }
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyBuzzBlob::StartGrabbing() -> void {
    if (this->_isThrown)
    {
        (::ProjectZ::InGame::Map::MapManager::ObjLink->CurrentState = ::ProjectZ::InGame::GameObjects::ObjLink_State::Idle);
    }
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyBuzzBlob::CarryInit() -> ::Microsoft::Xna::Framework::Vector3 {
    (this->_body->IsActive = false);
    (this->_body->BodyBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f(this->EntityPosition, -4.0f, static_cast<float>((-8 + this->_offsetY)), 8.0f, 8.0f, 12.0f));
    return ::Microsoft::Xna::Framework::Vector3(this->EntityPosition->get_X(), (this->EntityPosition->get_Y() - static_cast<float>(this->_offsetY)), this->EntityPosition->Z);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyBuzzBlob::CarryUpdate(::Microsoft::Xna::Framework::Vector3 newPosition) -> bool {
    this->_aiStunnedState->ResetStun();
    this->EntityPosition->set_X((newPosition).X);
    this->EntityPosition->set_Y(((newPosition).Y - static_cast<float>(this->_offsetY)));
    (this->EntityPosition->Z = (newPosition).Z);
    this->EntityPosition->NotifyListeners();
    return true;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyBuzzBlob::CarryThrow(::Microsoft::Xna::Framework::Vector2 velocity) -> void {
    (this->_isThrown = true);
    (this->_carriableComponent->Thrown = true);
    (this->_body->IsGrounded = false);
    (this->_body->IsActive = true);
    (this->_body->Velocity = (::Microsoft::Xna::Framework::Vector3((velocity).X, (velocity).Y, 0.0f) * 2.0f));
    (this->_body->Level = ::ProjectZ::InGame::Map::MapStates::GetLevel(::ProjectZ::InGame::Map::MapManager::ObjLink->get_Body()->CurrentFieldState));
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyBuzzBlob::OnBurn() -> void {
    this->_animator->Pause();
    (this->_damageField->IsActive = false);
    (this->_hitComponent->IsActive = false);
    (this->_pushComponent->IsActive = false);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyBuzzBlob::OnDeath(bool pieceOfPower) -> void {
    (::ProjectZ::Game1::GameManager->UseShockEffect = false);
    this->_damageState->BaseOnDeath(pieceOfPower);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyBuzzBlob::UpdateShocking() -> void {
    (::ProjectZ::InGame::Map::MapManager::ObjLink->CanWalk = false);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyBuzzBlob::InitPostShock() -> void {
    (::ProjectZ::Game1::GameManager->UseShockEffect = false);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyBuzzBlob::InitWalking() -> void {
    this->_animator->Play_s((this->_isCukeman ? __S(1098) : __S(232)));
    if ((!this->_aiStunnedState->IsStunned()))
    {
        (this->_damageField->IsActive = true);
    }
    int32_t directionIndex = ::ProjectZ::Game1::RandomNumber->Next(0, 8);
    double radius = ((static_cast<double>(directionIndex) / 4.0) * 3.141592653589793);
    (this->_body->VelocityTarget = (::Microsoft::Xna::Framework::Vector2(static_cast<float>(::System::Math::Sin(radius)), static_cast<float>(::System::Math::Cos(radius))) * this->_moveSpeed));
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyBuzzBlob::OnHolePull() -> void {
    this->_animator->Play_s(__S(232));
    (this->_animator->SpeedMultiplier = 2.0f);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyBuzzBlob::OnHoleDeath() -> void {
    (::ProjectZ::Game1::GameManager->UseShockEffect = false);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyBuzzBlob::OnInteract() -> bool {
    if ((!this->_isCukeman))
    {
        return false;
    }
    ::ProjectZ::Game1::GameManager->StartDialogPath(__S(1098));
    return true;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyBuzzBlob::OnPush(::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType type) -> bool {
    if ((type == ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType::Impact))
    {
        (this->_body->Velocity = ::Microsoft::Xna::Framework::Vector3(((direction).X * 2.5f), ((direction).Y * 2.5f), (this->_body->Velocity).Z));
    }
    return true;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyBuzzBlob::StartShock() -> void {
    if (::System::String::op_Equality(this->_aiComponent->CurrentStateId, __S(1097)))
    {
        return;
    }
    ::ProjectZ::InGame::Map::MapManager::ObjLink->ShockPlayer(550);
    ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(1099), true, 1.0f, 0.0f, false, 0.0f);
    (this->_body->VelocityTarget = ::Microsoft::Xna::Framework::Vector2::get_Zero());
    this->_aiComponent->ChangeState(__S(1097), false);
    this->_animator->Play_s(__S(1100));
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyBuzzBlob::OnHit(::ProjectZ::InGame::GameObjects::Base::GameObject* gameObject, ::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::Things::HitType hitType, int32_t damage, bool pieceOfPower) -> ::ProjectZ::InGame::Things::Values_HitCollision {
    if (this->_damageState->IsInDamageState())
    {
        return ::ProjectZ::InGame::Things::Values_HitCollision::None;
    }
    if ((hitType == ::ProjectZ::InGame::Things::HitType::Hookshot))
    {
        return this->_damageState->OnHit(gameObject, direction, hitType, damage, pieceOfPower);
    }
    else
    {
        if ((hitType == ::ProjectZ::InGame::Things::HitType::MagicPowder))
        {
            (this->_isCukeman = true);
            this->_animator->Play_s(__S(1098));
            ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(682), true, 1.0f, 0.0f, false, 0.0f);
            ::ProjectZ::InGame::GameObjects::Effects::ObjAnimator* animator = static_cast<::ProjectZ::InGame::GameObjects::Effects::ObjAnimator*>(nullptr);
            this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>((animator = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Effects::ObjAnimator>())->__ctor_Map_i_i_i_s_s_b(this->Map, 0, 0, ::ProjectZ::InGame::Things::Values::LayerBottom, __S(688), __S(196), true))));
            animator->EntityPosition->Set_Vector2(::Microsoft::Xna::Framework::Vector2((this->EntityPosition->get_X() - 8.0f), (this->EntityPosition->get_Y() - 16.0f)));
            return ::ProjectZ::InGame::Things::Values_HitCollision::Enemy;
        }
        else
        {
            if (((!this->_aiStunnedState->IsStunned()) && (((hitType & ::ProjectZ::InGame::Things::HitType::Sword) != static_cast<::ProjectZ::InGame::Things::HitType>(0)) || (hitType == ::ProjectZ::InGame::Things::HitType::PegasusBootsSword))))
            {
                if ((this->_body->FieldRectangle).Contains_Vector2(::ProjectZ::InGame::Map::MapManager::ObjLink->get_CenterPosition()))
                {
                    this->StartShock();
                }
                return ::ProjectZ::InGame::Things::Values_HitCollision::Enemy;
            }
        }
    }
    return this->_damageState->OnHit(gameObject, direction, hitType, damage, pieceOfPower);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyBuzzBlob::OnMoveCollision(::ProjectZ::InGame::Things::Values_BodyCollision direction) -> void {
    if ((this->_isThrown && ((direction & ::ProjectZ::InGame::Things::Values_BodyCollision::Floor) != static_cast<::ProjectZ::InGame::Things::Values_BodyCollision>(0))))
    {
        (this->_isThrown = false);
        (this->_carriableComponent->Thrown = false);
        this->_aiStunnedState->ResetBodyState();
    }
}

// ---- EnemyMegaThwomp.cs
auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyMegaThwomp::__ctor_0() -> ::ProjectZ::InGame::GameObjects::Enemies::EnemyMegaThwomp* {
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_s(__S(1213));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyMegaThwomp::__ctor_Map_i_i(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY) -> ::ProjectZ::InGame::GameObjects::Enemies::EnemyMegaThwomp* {
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->Tags = ::ProjectZ::InGame::Things::Values_GameObjectTag::Enemy);
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>(posX), static_cast<float>(posY), 0.0f));
    (this->ResetPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>(posX), static_cast<float>(posY), 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(0, -1, 32, 32));
    (this->CanReset = true);
    (this->OnReset = ([&]() { auto __t1 = this; return ::System::Delegate<void()>::Method((intptr_t)888, __t1, [__t1]() -> void { __t1->Reset(); }); }()));
    (this->_animator = ::ProjectZ::InGame::SaveLoad::AnimatorSaveLoad::LoadAnimator(__S(1214), false));
    this->_animator->Play_s(__S(96));
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite* sprite = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_CPosition(this->EntityPosition);
    ::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent* animationComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent>())->__ctor(this->_animator, sprite, ::Microsoft::Xna::Framework::Vector2(0.0f, 0.0f));
    (this->_body = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent* { auto __t2 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent>())->__ctor(this->EntityPosition, 0, -1, 32, 32, 8); (__t2->MoveCollision = ([&]() { auto __t3 = this; return ::System::Delegate<void(::ProjectZ::InGame::Things::Values_BodyCollision)>::Method((intptr_t)889, __t3, [__t3](::ProjectZ::InGame::Things::Values_BodyCollision __a0) -> void { __t3->OnCollision(__a0); }); }())); (__t2->Gravity2D = 0.15f); (__t2->IsActive = false); return __t2; }()));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateIdle = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0();
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* statePreFalling = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0();
    statePreFalling->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown>())->__ctor(500, static_cast<::System::Delegate<void(double)>*>(nullptr), ([&]() { auto __t4 = this; return ::System::Delegate<void()>::Method((intptr_t)890, __t4, [__t4]() -> void { __t4->ToFalling(); }); }()), true)));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateFalling = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0();
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateFallen = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0();
    (this->_aiComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AiComponent>())->__ctor());
    this->_aiComponent->States->Add(__S(96), stateIdle);
    this->_aiComponent->States->Add(__S(1215), statePreFalling);
    this->_aiComponent->States->Add(__S(694), stateFalling);
    this->_aiComponent->States->Add(__S(1216), stateFallen);
    this->_aiComponent->ChangeState(__S(96), false);
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent>())->__ctor(this->_body->BodyBox, ([&]() { auto __t5 = this; return ::System::Delegate<::ProjectZ::InGame::Things::Values_HitCollision(::ProjectZ::InGame::GameObjects::Base::GameObject*, ::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::Things::HitType, int32_t, bool)>::Method((intptr_t)891, __t5, [__t5](::ProjectZ::InGame::GameObjects::Base::GameObject* __a0, ::Microsoft::Xna::Framework::Vector2 __a1, ::ProjectZ::InGame::Things::HitType __a2, int32_t __a3, bool __a4) -> ::ProjectZ::InGame::Things::Values_HitCollision { return __t5->OnHit(__a0, __a1, __a2, __a3, __a4); }); }()))));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_body));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::AiComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_aiComponent));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BaseAnimationComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(animationComponent));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::CollisionComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyCollisionComponent>())->__ctor(this->_body, ::ProjectZ::InGame::Things::Values_CollisionTypes::Normal)));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DrawCSpriteComponent>())->__ctor(sprite, ::ProjectZ::InGame::Things::Values::LayerBottom)));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyMegaThwomp::Reset() -> void {
    this->_aiComponent->ChangeState(__S(96), false);
    this->_animator->Play_s(__S(96));
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyMegaThwomp::ToPreFalling() -> void {
    this->_aiComponent->ChangeState(__S(1215), false);
    this->_animator->Play_s(__S(1092));
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyMegaThwomp::ToFalling() -> void {
    this->_aiComponent->ChangeState(__S(694), false);
    (this->_body->IsActive = true);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyMegaThwomp::OnHit(::ProjectZ::InGame::GameObjects::Base::GameObject* originObject, ::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::Things::HitType type, int32_t damage, bool pieceOfPower) -> ::ProjectZ::InGame::Things::Values_HitCollision {
    if (((type == ::ProjectZ::InGame::Things::HitType::PegasusBootsPush) && ::System::String::op_Equality(this->_aiComponent->CurrentStateId, __S(96))))
    {
        this->ToPreFalling();
    }
    return ::ProjectZ::InGame::Things::Values_HitCollision::None;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyMegaThwomp::OnCollision(::ProjectZ::InGame::Things::Values_BodyCollision collision) -> void {
    if (((collision & ::ProjectZ::InGame::Things::Values_BodyCollision::Bottom) != static_cast<::ProjectZ::InGame::Things::Values_BodyCollision>(0)))
    {
        (this->_body->IsActive = false);
        if (::ProjectZ::InGame::Things::GameSettings::ScreenShake)
        {
            ::ProjectZ::Game1::GameManager->ShakeScreen(750, 0.0f, 1.5f, 0.0f, 10.0f, 1, 1);
        }
        ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(333), true, 1.0f, 0.0f, false, 0.0f);
    }
}

// ---- EnemyMoblinSword.cs
auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyMoblinSword::__ctor_0() -> ::ProjectZ::InGame::GameObjects::Enemies::EnemyMoblinSword* {
    this->_attackRange = 50;
    this->_followRange = 65;
    this->_moblinCave = false;
    this->_isActive = true;
    this->_lives = ::ProjectZ::InGame::GameObjects::EnemyLives::MoblinSword;
    this->_dropIndex = 4;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_s(__S(1228));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyMoblinSword::__ctor_Map_i_i_b(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY, bool moblinCave) -> ::ProjectZ::InGame::GameObjects::Enemies::EnemyMoblinSword* {
    this->_attackRange = 50;
    this->_followRange = 65;
    this->_moblinCave = false;
    this->_isActive = true;
    this->_lives = ::ProjectZ::InGame::GameObjects::EnemyLives::MoblinSword;
    this->_dropIndex = 4;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->Tags = ::ProjectZ::InGame::Things::Values_GameObjectTag::Enemy);
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>((posX + 8)), static_cast<float>((posY + 16)), 0.0f));
    (this->ResetPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>((posX + 8)), static_cast<float>((posY + 16)), 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(-8, -16, 16, 16));
    (this->CanReset = true);
    (this->OnReset = ([&]() { auto __t1 = this; return ::System::Delegate<void()>::Method((intptr_t)936, __t1, [__t1]() -> void { __t1->Reset(); }); }()));
    (this->_moblinCave = moblinCave);
    (this->_animator = ::ProjectZ::InGame::SaveLoad::AnimatorSaveLoad::LoadAnimator(__S(1229), false));
    if ((!moblinCave))
    {
        this->_animator->Play_s(__S(1131));
    }
    (this->_sprite = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_CPosition(this->EntityPosition));
    ::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent* animationComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent>())->__ctor(this->_animator, this->_sprite, ::Microsoft::Xna::Framework::Vector2(-8.0f, -16.0f));
    (this->_fieldRectangle = map->GetField_i_i(posX, posY));
    (this->_body = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent* { auto __t2 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent>())->__ctor(this->EntityPosition, -7, -14, 14, 14, 8); (__t2->MoveCollision = ([&]() { auto __t3 = this; return ::System::Delegate<void(::ProjectZ::InGame::Things::Values_BodyCollision)>::Method((intptr_t)937, __t3, [__t3](::ProjectZ::InGame::Things::Values_BodyCollision __a0) -> void { __t3->OnCollision(__a0); }); }())); (__t2->CollisionTypes = static_cast<::ProjectZ::InGame::Things::Values_CollisionTypes>(1048593)); (__t2->AvoidTypes = static_cast<::ProjectZ::InGame::Things::Values_CollisionTypes>(130)); (__t2->FieldRectangle = ::ProjectZ::Base::RectangleF::op_Implicit(this->_fieldRectangle)); (__t2->Bounciness = 0.25f); (__t2->AbsorbPercentage = 0.75f); (__t2->Drag = 0.85f); return __t2; }()));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateIdle = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t4 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0(); (__t4->Init = ([&]() { auto __t5 = this; return ::System::Delegate<void()>::Method((intptr_t)938, __t5, [__t5]() -> void { __t5->InitIdle(); }); }())); return __t4; }());
    stateIdle->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerRandomTime>())->__ctor(([&]() { auto __t6 = this; return ::System::Delegate<void()>::Method((intptr_t)939, __t6, [__t6]() -> void { __t6->EndIdle(); }); }()), 300, 500)));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateWalk = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t7 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0(); (__t7->Init = ([&]() { auto __t8 = this; return ::System::Delegate<void()>::Method((intptr_t)940, __t8, [__t8]() -> void { __t8->InitWalking(); }); }())); return __t7; }());
    stateWalk->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerRandomTime>())->__ctor(::System::Delegate<void()>::New({static_cast<::System::Object*>(this)}, [=, this]() -> void
        {
            this->_aiComponent->ChangeState(__S(96), false);
            return;
        }), 550, 850)));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateAttack = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t9 = this; return ::System::Delegate<void()>::Method((intptr_t)941, __t9, [__t9]() -> void { __t9->UpdateAttack(); }); }()));
    (this->_aiComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AiComponent>())->__ctor());
    this->_aiComponent->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerUpdate>())->__ctor(([&]() { auto __t10 = this; return ::System::Delegate<void()>::Method((intptr_t)942, __t10, [__t10]() -> void { __t10->UpdateDamageTick(); }); }()))));
    this->_aiComponent->States->Add(__S(96), stateIdle);
    this->_aiComponent->States->Add(__S(1049), stateWalk);
    this->_aiComponent->States->Add(__S(236), stateAttack);
    (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiFallState>())->__ctor(this->_aiComponent, this->_body, ([&]() { auto __t11 = this; return ::System::Delegate<void()>::Method((intptr_t)943, __t11, [__t11]() -> void { __t11->OnHoleAbsorb(); }); }()), ([&]() { auto __t12 = this; return ::System::Delegate<void()>::Method((intptr_t)944, __t12, [__t12]() -> void { __t12->OnAbsorbDeath(); }); }()), 600);
    (this->_damageState = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiDamageState* { auto __t13 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiDamageState>())->__ctor(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this), this->_body, this->_aiComponent, this->_sprite, this->_lives, this->_dropIndex, true, true, 396); (__t13->OnDeath = ([&]() { auto __t14 = this; return ::System::Delegate<void(bool)>::Method((intptr_t)945, __t14, [__t14](bool __a0) -> void { __t14->OnDeath(__a0); }); }())); (__t13->OnBurn = ([&]() { auto __t15 = this; return ::System::Delegate<void()>::Method((intptr_t)946, __t15, [__t15]() -> void { __t15->OnBurn(); }); }())); return __t13; }()));
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* damageBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, -3.0f, -8.0f, 0.0f, 6.0f, 6.0f, 4.0f, false);
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* hittableBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, -3.0f, -12.0f, 0.0f, 6.0f, 8.0f, 8.0f, false);
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* pushableBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, -7.0f, -11.0f, 0.0f, 14.0f, 11.0f, 4.0f, false);
    ([&]() { auto __t16 = ::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent::Index; auto __t17 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_damageField = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent>())->__ctor(damageBox, ::ProjectZ::InGame::Things::HitType::Enemy, 2))); this->AddComponent(__t16, __t17); }());
    ([&]() { auto __t18 = ::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent::Index; auto __t19 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_hitComponent = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent* { auto __t21 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent>())->__ctor(hittableBox, ([&]() { auto __t20 = this; return ::System::Delegate<::ProjectZ::InGame::Things::Values_HitCollision(::ProjectZ::InGame::GameObjects::Base::GameObject*, ::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::Things::HitType, int32_t, bool)>::Method((intptr_t)947, __t20, [__t20](::ProjectZ::InGame::GameObjects::Base::GameObject* __a0, ::Microsoft::Xna::Framework::Vector2 __a1, ::ProjectZ::InGame::Things::HitType __a2, int32_t __a3, bool __a4) -> ::ProjectZ::InGame::Things::Values_HitCollision { return __t20->OnHit(__a0, __a1, __a2, __a3, __a4); }); }())); (__t21->ArrowMultiplier = true); (__t21->BombMultiplier = true); (__t21->BoomerangMultiplier = true); return __t21; }()))); this->AddComponent(__t18, __t19); }());
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_body));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::AiComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_aiComponent));
    ([&]() { auto __t22 = ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent::Index; auto __t23 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_pushComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent>())->__ctor_CBox_PushableTemplate(pushableBox, ([&]() { auto __t24 = this; return ::System::Delegate<bool(::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType)>::Method((intptr_t)948, __t24, [__t24](::Microsoft::Xna::Framework::Vector2 __a0, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType __a1) -> bool { return __t24->OnPush(__a0, __a1); }); }())))); this->AddComponent(__t22, __t23); }());
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BaseAnimationComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(animationComponent));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawComponent>())->__ctor_BodyComponent_CSprite_i(this->_body, this->_sprite, ::ProjectZ::InGame::Things::Values::LayerPlayer)));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawShadowComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DrawShadowCSpriteComponent>())->__ctor(this->_sprite)));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent>())->__ctor_UpdateTemplate(([&]() { auto __t25 = this; return ::System::Delegate<void()>::Method((intptr_t)949, __t25, [__t25]() -> void { __t25->Update(); }); }()))));
    (this->_sword = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Enemies::EnemyMoblinSwordSword>())->__ctor(this->Map, this));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyMoblinSword::Reset() -> void {
    this->_sword->get_Animator()->Continue();
    (this->_sword->get_DamageField()->IsActive = true);
    (this->_sword->get_HitComponent()->IsActive = true);
    (this->_sword->get_PushComponent()->IsActive = true);
    (this->_attackRange = 50);
    (this->_followRange = 65);
    (this->_statsResetTimer = 0.0f);
    this->InitIdle();
    this->_animator->Continue();
    (this->_damageField->IsActive = true);
    (this->_hitComponent->IsActive = true);
    (this->_pushComponent->IsActive = true);
    this->_aiComponent->ChangeState(__S(96), false);
    this->_aiComponent->ChangeState(__S(96), false);
    (this->_damageState->CurrentLives = this->_lives);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyMoblinSword::Update() -> void {
    if (::ProjectZ::InGame::Map::MapManager::ObjLink->IsPoking)
    {
        (this->_attackRange = 200);
        (this->_followRange = 200);
        this->_aiComponent->ChangeState(__S(236), false);
        (this->_statsResetTimer = 2000.0f);
    }
    if ((this->_statsResetTimer > 0.0f))
    {
        (this->_statsResetTimer -= ::ProjectZ::Game1::DeltaTime);
        if ((this->_statsResetTimer <= 0.0f))
        {
            (this->_statsResetTimer = 0.0f);
            (this->_attackRange = 50);
            (this->_followRange = 65);
        }
    }
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyMoblinSword::OnBurn() -> void {
    this->_animator->Pause();
    this->_sword->get_Animator()->Pause();
    (this->_sword->get_DamageField()->IsActive = false);
    (this->_sword->get_HitComponent()->IsActive = false);
    (this->_sword->get_PushComponent()->IsActive = false);
    (this->_damageField->IsActive = false);
    (this->_hitComponent->IsActive = false);
    (this->_pushComponent->IsActive = false);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyMoblinSword::InitAttack() -> bool {
    if (this->_moblinCave)
    {
        (this->_direction = 3);
    }
    ::Microsoft::Xna::Framework::Vector2 playerDirection = ::Microsoft::Xna::Framework::Vector2::get_Zero();
    if ((::ProjectZ::InGame::Map::MapManager::ObjLink->NextMapPositionEnd).HasValue)
    {
        (playerDirection = ((::ProjectZ::InGame::Map::MapManager::ObjLink->NextMapPositionEnd).get_Value() - this->EntityPosition->get_Position()));
    }
    if ((this->_moblinCave || ((playerDirection).Length() < static_cast<float>(this->_attackRange))))
    {
        this->_aiComponent->ChangeState(__S(236), false);
        this->UpdateDirection(playerDirection);
        return true;
    }
    return false;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyMoblinSword::Init() -> void {
    this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this->_sword));
    if ((!this->InitAttack()))
    {
        (this->_direction = ::ProjectZ::Game1::RandomNumber->Next(0, 4));
        this->_aiComponent->ChangeState(((::ProjectZ::Game1::RandomNumber->Next(0, 2) == 0) ? __S(1049) : __S(96)), false);
    }
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyMoblinSword::InitIdle() -> void {
    (this->_body->VelocityTarget = ::Microsoft::Xna::Framework::Vector2::get_Zero());
    if ((!this->InitAttack()))
    {
        this->_animator->Play_s(::System::String::Concat(__S(1132), ::System::ToStr(this->_direction)));
        this->_sword->get_Animator()->Play_s(::System::String::Concat(__S(1132), ::System::ToStr(this->_direction)));
    }
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyMoblinSword::EndIdle() -> void {
    ::Microsoft::Xna::Framework::Vector2 distance = (this->EntityPosition->get_Position() - ::ProjectZ::InGame::Map::MapManager::ObjLink->get_Position());
    if (((this->_fieldRectangle).Contains(::ProjectZ::InGame::Map::MapManager::ObjLink->get_CenterPosition()) && ((distance).Length() < static_cast<float>(this->_attackRange))))
    {
        this->_aiComponent->ChangeState(__S(236), false);
    }
    else
    {
        this->_aiComponent->ChangeState(__S(1049), false);
    }
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyMoblinSword::InitWalking() -> void {
    this->ChangeDirection();
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyMoblinSword::ChangeDirection() -> void {
    (this->_direction = ::ProjectZ::Game1::RandomNumber->Next(0, 4));
    this->_animator->Play_s(::System::String::Concat(__S(1044), ::System::ToStr(this->_direction)));
    this->_sword->get_Animator()->Play_s(::System::String::Concat(__S(1044), ::System::ToStr(this->_direction)));
    (this->_body->VelocityTarget = (::ProjectZ::InGame::GameObjects::Base::AnimationHelper::DirectionOffset->at(this->_direction) * 0.5f));
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyMoblinSword::UpdateDamageTick() -> void {
    (this->_sword->get_Sprite()->SpriteShader = this->_sprite->SpriteShader);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyMoblinSword::OnDeath(bool pieceOfPower) -> void {
    this->_damageState->BaseOnDeath(pieceOfPower);
    this->Map->Objects->DeleteObjects->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this->_sword));
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyMoblinSword::UpdateAttack() -> void {
    if (this->_moblinCave)
    {
        (this->_caveInitTimer += ::ProjectZ::Game1::DeltaTime);
        if ((this->_caveInitTimer < 500.0f))
        {
            (this->_body->VelocityTarget = ::Microsoft::Xna::Framework::Vector2::get_Zero());
            return;
        }
        else
        {
            (this->_moblinCave = false);
        }
    }
    ::Microsoft::Xna::Framework::Vector2 playerDirection = ((::ProjectZ::InGame::Map::MapManager::ObjLink->get_Position() + (::ProjectZ::InGame::GameObjects::Base::AnimationHelper::DirectionOffset->at(this->_direction) * 3.0f)) - this->EntityPosition->get_Position());
    if (((!(this->_fieldRectangle).Contains(::ProjectZ::InGame::Map::MapManager::ObjLink->get_CenterPosition())) || ((playerDirection).Length() > static_cast<float>(this->_followRange))))
    {
        (this->_attackRange = 50);
        (this->_followRange = 65);
        this->_aiComponent->ChangeState(__S(96), false);
        return;
    }
    if ((playerDirection != ::Microsoft::Xna::Framework::Vector2::get_Zero()))
    {
        (playerDirection).Normalize();
    }
    (this->_body->VelocityTarget = (playerDirection * 0.55f));
    this->UpdateDirection(playerDirection);
    (this->_animator->SpeedMultiplier = 2.0f);
    (this->_sword->get_Animator()->SpeedMultiplier = 2.0f);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyMoblinSword::UpdateDirection(::Microsoft::Xna::Framework::Vector2 direction) -> void {
    (this->_direction = ::ProjectZ::InGame::GameObjects::Base::AnimationHelper::GetDirection(direction, 3.926991f));
    this->_animator->Play_s(::System::String::Concat(__S(1044), ::System::ToStr(this->_direction)));
    this->_sword->get_Animator()->Play_s(::System::String::Concat(__S(1044), ::System::ToStr(this->_direction)));
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyMoblinSword::OnPush(::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType type) -> bool {
    if ((type == ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType::Impact))
    {
        (this->_body->Velocity = ::Microsoft::Xna::Framework::Vector3(((direction).X * 2.5f), ((direction).Y * 2.5f), (this->_body->Velocity).Z));
    }
    return true;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyMoblinSword::OnCollision(::ProjectZ::InGame::Things::Values_BodyCollision direction) -> void {
    if (!::System::String::op_Equality(this->_aiComponent->CurrentStateId, __S(1049)))
    {
        return;
    }
    this->_aiComponent->ChangeState(__S(96), false);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyMoblinSword::OnHoleAbsorb() -> void {
    this->_animator->Play_s(::System::String::Concat(__S(1044), ::System::ToStr(this->_direction)));
    this->_sword->get_Animator()->Play_s(::System::String::Concat(__S(1044), ::System::ToStr(this->_direction)));
    (this->_animator->SpeedMultiplier = 3.0f);
    (this->_sword->get_Animator()->SpeedMultiplier = 3.0f);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyMoblinSword::OnAbsorbDeath() -> void {
    this->Map->Objects->DeleteObjects->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this->_sword));
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyMoblinSword::OnHit(::ProjectZ::InGame::GameObjects::Base::GameObject* gameObject, ::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::Things::HitType hitType, int32_t damage, bool pieceOfPower) -> ::ProjectZ::InGame::Things::Values_HitCollision {
    ::ProjectZ::InGame::Things::Values_HitCollision hit = this->_damageState->OnHit(gameObject, direction, hitType, damage, pieceOfPower);
    if ((this->_damageState->CurrentLives <= 0))
    {
        (this->_damageField->IsActive = false);
        (this->_hitComponent->IsActive = false);
        (this->_pushComponent->IsActive = false);
    }
    return hit;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyMoblinSword::get_Body() -> ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent* {
    return this->_body;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyMoblinSword::get_Direction() -> int32_t {
    return this->_direction;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyMoblinSword::get_AiState() -> ::System::String* {
    return this->_aiComponent->CurrentStateId;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyMoblinSword::get_HittableBox() -> ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* {
    return this->_hitComponent->HittableBox;
}

void ::ProjectZ::InGame::GameObjects::Enemies::EnemyMoblinSword::set_HittableBox(::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* value) {
    (this->_hitComponent->HittableBox = value);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyMoblinSword::get_IsActive() -> bool {
    return this->_isActive;
}

void ::ProjectZ::InGame::GameObjects::Enemies::EnemyMoblinSword::set_IsActive(bool value) {
    (this->_isActive = value);
    this->_sword->set_IsActive(value);
}

// ---- EnemyStalfosOrange.cs
auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyStalfosOrange::__ctor_0() -> ::ProjectZ::InGame::GameObjects::Enemies::EnemyStalfosOrange* {
    this->_acceleration = 1.75f;
    this->_walkSpeed = 0.5f;
    this->_lives = ::ProjectZ::InGame::GameObjects::EnemyLives::StalfosOrange;
    this->_dropIndex = 4;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_s(__S(1300));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyStalfosOrange::__ctor_Map_i_i_b(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY, bool isBoneThrower) -> ::ProjectZ::InGame::GameObjects::Enemies::EnemyStalfosOrange* {
    this->_acceleration = 1.75f;
    this->_walkSpeed = 0.5f;
    this->_lives = ::ProjectZ::InGame::GameObjects::EnemyLives::StalfosOrange;
    this->_dropIndex = 4;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->Tags = ::ProjectZ::InGame::Things::Values_GameObjectTag::Enemy);
    (this->_isBoneThrower = isBoneThrower);
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>((posX + 8)), static_cast<float>((posY + 16)), 0.0f));
    (this->ResetPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>((posX + 8)), static_cast<float>((posY + 16)), 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(-8, -32, 16, 32));
    (this->CanReset = true);
    (this->OnReset = ([&]() { auto __t1 = this; return ::System::Delegate<void()>::Method((intptr_t)1219, __t1, [__t1]() -> void { __t1->Reset(); }); }()));
    (this->_animator = ::ProjectZ::InGame::SaveLoad::AnimatorSaveLoad::LoadAnimator(__S(1301), false));
    this->_animator->Play_s(__S(232));
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite* sprite = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_CPosition(this->EntityPosition);
    ::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent* animatorComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent>())->__ctor(this->_animator, sprite, ::Microsoft::Xna::Framework::Vector2(-8.0f, -16.0f));
    (this->_body = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent* { auto __t2 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent>())->__ctor(this->EntityPosition, -6, -10, 11, 10, 8); (__t2->MoveCollision = ([&]() { auto __t3 = this; return ::System::Delegate<void(::ProjectZ::InGame::Things::Values_BodyCollision)>::Method((intptr_t)1220, __t3, [__t3](::ProjectZ::InGame::Things::Values_BodyCollision __a0) -> void { __t3->OnCollision(__a0); }); }())); (__t2->Gravity = -0.1f); (__t2->FieldRectangle = ::ProjectZ::Base::RectangleF::op_Implicit(map->GetField_i_i(posX, posY))); (__t2->CollisionTypes = static_cast<::ProjectZ::InGame::Things::Values_CollisionTypes>(1048705)); (__t2->AvoidTypes = static_cast<::ProjectZ::InGame::Things::Values_CollisionTypes>(130)); return __t2; }()));
    (this->_aiComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AiComponent>())->__ctor());
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateWalking = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t4 = this; return ::System::Delegate<void()>::Method((intptr_t)1221, __t4, [__t4]() -> void { __t4->UpdateWalking(); }); }()));
    stateWalking->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((this->_jumpSwitch = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerTimer>())->__ctor(75))));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateJumping = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t5 = this; return ::System::Delegate<void()>::Method((intptr_t)1222, __t5, [__t5]() -> void { __t5->UpdateJumping(); }); }()));
    this->_aiComponent->States->Add(__S(1049), stateWalking);
    this->_aiComponent->States->Add(__S(940), stateJumping);
    (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiFallState>())->__ctor(this->_aiComponent, this->_body, static_cast<::System::Delegate<void()>*>(nullptr), static_cast<::System::Delegate<void()>*>(nullptr), 200);
    (this->_damageState = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiDamageState* { auto __t6 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiDamageState>())->__ctor(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this), this->_body, this->_aiComponent, sprite, this->_lives, this->_dropIndex, true, true, 396); (__t6->OnBurn = ([&]() { auto __t7 = this; return ::System::Delegate<void()>::Method((intptr_t)1223, __t7, [__t7]() -> void { __t7->OnBurn(); }); }())); return __t6; }()));
    this->_aiComponent->ChangeState(__S(1049), false);
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* damageBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, -3.0f, -8.0f, 0.0f, 6.0f, 6.0f, 4.0f, false);
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* hittableBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, -7.0f, -15.0f, 2.0f, 13.0f, 15.0f, 8.0f, true);
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* pushableBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, -6.0f, -14.0f, 2.0f, 12.0f, 14.0f, 4.0f, false);
    ([&]() { auto __t8 = ::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent::Index; auto __t9 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_damageField = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent>())->__ctor(damageBox, ::ProjectZ::InGame::Things::HitType::Enemy, 2))); this->AddComponent(__t8, __t9); }());
    ([&]() { auto __t10 = ::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent::Index; auto __t11 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_hitComponent = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent* { auto __t13 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent>())->__ctor(hittableBox, ([&]() { auto __t12 = this; return ::System::Delegate<::ProjectZ::InGame::Things::Values_HitCollision(::ProjectZ::InGame::GameObjects::Base::GameObject*, ::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::Things::HitType, int32_t, bool)>::Method((intptr_t)1224, __t12, [__t12](::ProjectZ::InGame::GameObjects::Base::GameObject* __a0, ::Microsoft::Xna::Framework::Vector2 __a1, ::ProjectZ::InGame::Things::HitType __a2, int32_t __a3, bool __a4) -> ::ProjectZ::InGame::Things::Values_HitCollision { return __t12->OnHit(__a0, __a1, __a2, __a3, __a4); }); }())); (__t13->ArrowMultiplier = true); (__t13->BombMultiplier = true); (__t13->BoomerangMultiplier = true); return __t13; }()))); this->AddComponent(__t10, __t11); }());
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::AiComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_aiComponent));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_body));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BaseAnimationComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(animatorComponent));
    ([&]() { auto __t14 = ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent::Index; auto __t15 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_pushComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent>())->__ctor_CBox_PushableTemplate(pushableBox, ([&]() { auto __t16 = this; return ::System::Delegate<bool(::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType)>::Method((intptr_t)1225, __t16, [__t16](::Microsoft::Xna::Framework::Vector2 __a0, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType __a1) -> bool { return __t16->OnPush(__a0, __a1); }); }())))); this->AddComponent(__t14, __t15); }());
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawComponent>())->__ctor_BodyComponent_CSprite_i(this->_body, sprite, ::ProjectZ::InGame::Things::Values::LayerPlayer)));
    ([&]() { auto __t17 = ::ProjectZ::InGame::GameObjects::Base::Components::DrawShadowComponent::Index; auto __t18 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawShadowComponent* { auto __t19 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawShadowComponent>())->__ctor(this->_body, sprite); (__t19->ShadowWidth = 10); return __t19; }())); this->AddComponent(__t17, __t18); }());
    (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Things::ObjSpriteShadow>())->__ctor_Map_GameObject_i_s(map, static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this), ::ProjectZ::InGame::Things::Values::LayerPlayer, __S(924));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyStalfosOrange::Reset() -> void {
    if (((this->get_IsActive() && this->WasSpawned) && (!this->IsDead)))
    {
        ::System::Collections::Generic::List<::ProjectZ::InGame::GameObjects::Base::GameObject*>* enemyTriggers = ::System::gc_new<::System::Collections::Generic::List<::ProjectZ::InGame::GameObjects::Base::GameObject*>>();
        ::ProjectZ::InGame::GameObjects::Enemies::EnemyGibdo* newGibdo = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Enemies::EnemyGibdo>())->__ctor_Map_i_i(this->Map, (static_cast<int32_t>(this->ResetPosition->get_X()) - 8), (static_cast<int32_t>(this->ResetPosition->get_Y()) - 16));
        this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(newGibdo));
        this->Map->Objects->GetGameObjectsWithTag(enemyTriggers, ::ProjectZ::InGame::Things::Values_GameObjectTag::Utility, static_cast<int32_t>((this->_body->FieldRectangle).X), static_cast<int32_t>((this->_body->FieldRectangle).Y), static_cast<int32_t>((this->_body->FieldRectangle).Width), static_cast<int32_t>((this->_body->FieldRectangle).Height));
        for (::ProjectZ::InGame::GameObjects::Base::GameObject* trigger : ::System::iter(*(enemyTriggers)))
        {
            ::ProjectZ::InGame::GameObjects::Things::ObjEnemyTrigger* etrig{};
            if ((((etrig = dynamic_cast<::ProjectZ::InGame::GameObjects::Things::ObjEnemyTrigger*>(trigger)) != nullptr)))
            {
                etrig->EnemyTriggerList->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(newGibdo));
                newGibdo->AddToEnemyTriggerGroup(etrig);
            }
        }
        this->Map->Objects->DeleteObjects->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
        return;
    }
    this->_animator->Continue();
    (this->_damageField->IsActive = true);
    (this->_hitComponent->IsActive = true);
    (this->_pushComponent->IsActive = true);
    this->_aiComponent->ChangeState(__S(1049), false);
    this->_aiComponent->ChangeState(__S(1049), false);
    (this->_damageState->CurrentLives = ::ProjectZ::InGame::GameObjects::EnemyLives::StalfosOrange);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyStalfosOrange::OnBurn() -> void {
    this->_animator->Pause();
    (this->_damageField->IsActive = false);
    (this->_hitComponent->IsActive = false);
    (this->_pushComponent->IsActive = false);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyStalfosOrange::UpdateWalking() -> void {
    this->_animator->Play_s(__S(232));
    if (this->_throwBone)
    {
        (this->_throwCounter -= ::ProjectZ::Game1::DeltaTime);
        if ((this->_throwCounter < 0.0f))
        {
            (this->_throwBone = false);
            this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Enemies::EnemyBone>())->__ctor(this->Map, static_cast<int32_t>(this->EntityPosition->get_X()), (static_cast<int32_t>(this->EntityPosition->get_Y()) - 8), 1.5f)));
        }
    }
    ::Microsoft::Xna::Framework::Vector2 distance = (this->EntityPosition->get_Position() - ::ProjectZ::InGame::Map::MapManager::ObjLink->get_Position());
    if ((this->_jumpSwitch->State && ((distance).Length() < 48.0f)))
    {
        {
            int32_t i = 0;
            for (; (i < 4); (i++))
            {
                if (::ProjectZ::InGame::Controls::ControlHandler::ButtonPressed(static_cast<::ProjectZ::InGame::Controls::CButtons>((16.0 * ::System::Math::Pow(2.0, static_cast<double>(i)))), false))
                {
                    this->ToJumping();
                    break;
                }
            }
        }
    }
    (this->_changeDirCount -= ::ProjectZ::Game1::DeltaTime);
    if ((this->_changeDirCount <= 0.0f))
    {
        this->ChangeDirection();
    }
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyStalfosOrange::ToJumping() -> void {
    ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(1115), true, 1.0f, 0.0f, false, 0.0f);
    this->_aiComponent->ChangeState(__S(940), false);
    ::Microsoft::Xna::Framework::Vector2 vecDirection = (this->EntityPosition->get_Position() - ::ProjectZ::InGame::Map::MapManager::ObjLink->get_Position());
    (vecDirection).Normalize();
    (this->_body->Velocity = ::Microsoft::Xna::Framework::Vector3(0.0f, 0.0f, this->_acceleration));
    (this->_body->VelocityTarget = ::Microsoft::Xna::Framework::Vector2((vecDirection).X, (vecDirection).Y));
    (this->_throwBone = this->_isBoneThrower);
    (this->_throwCounter = 300.0f);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyStalfosOrange::UpdateJumping() -> void {
    this->_animator->Play_s(__S(1087));
    if (this->_body->IsGrounded)
    {
        this->_aiComponent->ChangeState(__S(1049), false);
    }
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyStalfosOrange::ChangeDirection() -> void {
    (this->_changeDirCount = static_cast<float>(::ProjectZ::Game1::RandomNumber->Next(200, 600)));
    (this->_dir = ::ProjectZ::Game1::RandomNumber->Next(0, 4));
    (this->_body->VelocityTarget = (::ProjectZ::InGame::GameObjects::Base::AnimationHelper::DirectionOffset->at(this->_dir) * this->_walkSpeed));
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyStalfosOrange::OnPush(::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType type) -> bool {
    if ((type == ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType::Impact))
    {
        (this->_body->Velocity = ::Microsoft::Xna::Framework::Vector3(((direction).X * 2.5f), ((direction).Y * 2.5f), (this->_body->Velocity).Z));
    }
    return true;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyStalfosOrange::OnCollision(::ProjectZ::InGame::Things::Values_BodyCollision collision) -> void {
    if (::System::String::op_Equality(this->_aiComponent->CurrentStateId, __S(1049)))
    {
        this->ChangeDirection();
    }
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyStalfosOrange::OnHit(::ProjectZ::InGame::GameObjects::Base::GameObject* gameObject, ::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::Things::HitType hitType, int32_t damage, bool pieceOfPower) -> ::ProjectZ::InGame::Things::Values_HitCollision {
    if (((hitType == ::ProjectZ::InGame::Things::HitType::MagicRod) || (hitType == ::ProjectZ::InGame::Things::HitType::MagicPowder)))
    {
        return ::ProjectZ::InGame::Things::Values_HitCollision::Blocking;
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

// ---- MBossGiantBuzzBlob.cs
auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossGiantBuzzBlob::__ctor_0() -> ::ProjectZ::InGame::GameObjects::MidBoss::MBossGiantBuzzBlob* {
    this->_idleDelayCounter = 250.0f;
    this->_lives = ::ProjectZ::InGame::GameObjects::EnemyLives::GiantBuzzBlob;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_s(__S(2407));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossGiantBuzzBlob::__ctor_Map_i_i_s(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY, ::System::String* saveKey) -> ::ProjectZ::InGame::GameObjects::MidBoss::MBossGiantBuzzBlob* {
    this->_idleDelayCounter = 250.0f;
    this->_lives = ::ProjectZ::InGame::GameObjects::EnemyLives::GiantBuzzBlob;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>((posX + 16)), static_cast<float>((posY + 32)), 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(-16, -32, 32, 32));
    (this->_saveKey = saveKey);
    if (((!::System::String::IsNullOrEmpty(this->_saveKey)) && ::System::String::op_Equality(::ProjectZ::Game1::GameManager->SaveManager->GetString_s(this->_saveKey), __S(73))))
    {
        (this->IsDead = true);
        return this;
    }
    (this->_animator = ::ProjectZ::InGame::SaveLoad::AnimatorSaveLoad::LoadAnimator(__S(2408), false));
    this->_animator->Play_s(__S(2409));
    (this->_sprite = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_CPosition(this->EntityPosition));
    ::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent* animationComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent>())->__ctor(this->_animator, this->_sprite, ::Microsoft::Xna::Framework::Vector2::get_Zero());
    (this->_body = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent* { auto __t1 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent>())->__ctor(this->EntityPosition, -10, -16, 20, 16, 8); (__t1->IgnoreHoles = true); (__t1->Gravity = -0.095f); (__t1->FieldRectangle = ::ProjectZ::Base::RectangleF::op_Implicit(this->Map->GetField_i_i(posX, posY))); return __t1; }()));
    (this->_aiComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AiComponent>())->__ctor());
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateIdle = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t2 = this; return ::System::Delegate<void()>::Method((intptr_t)1781, __t2, [__t2]() -> void { __t2->UpdateIdle(); }); }()));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateIdleDelay = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t3 = this; return ::System::Delegate<void()>::Method((intptr_t)1782, __t3, [__t3]() -> void { __t3->UpdateIdleDelay(); }); }()));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateWalk = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t5 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t4 = this; return ::System::Delegate<void()>::Method((intptr_t)1783, __t4, [__t4]() -> void { __t4->UpdateWalk(); }); }())); (__t5->Init = ([&]() { auto __t6 = this; return ::System::Delegate<void()>::Method((intptr_t)1784, __t6, [__t6]() -> void { __t6->InitWalk(); }); }())); return __t5; }());
    stateWalk->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerRandomTime>())->__ctor(([&]() { auto __t7 = this; return ::System::Delegate<void()>::Method((intptr_t)1785, __t7, [__t7]() -> void { __t7->EndWalk(); }); }()), 300, 1000)));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateAttack = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t8 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0(); (__t8->Init = ([&]() { auto __t9 = this; return ::System::Delegate<void()>::Method((intptr_t)1786, __t9, [__t9]() -> void { __t9->InitAttack(); }); }())); return __t8; }());
    stateAttack->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown>())->__ctor(50, static_cast<::System::Delegate<void(double)>*>(nullptr), ([&]() { auto __t10 = this; return ::System::Delegate<void()>::Method((intptr_t)1787, __t10, [__t10]() -> void { __t10->EndAttack(); }); }()), true)));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* statePreSlime = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0();
    statePreSlime->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown>())->__ctor(600, static_cast<::System::Delegate<void(double)>*>(nullptr), ::System::Delegate<void()>::New({static_cast<::System::Object*>(this)}, [=, this]() -> void
        {
            this->_aiComponent->ChangeState(__S(2410), false);
            return;
        }), true)));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateToSlime = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t12 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t11 = this; return ::System::Delegate<void()>::Method((intptr_t)1788, __t11, [__t11]() -> void { __t11->UpdateToSlime(); }); }())); (__t12->Init = ([&]() { auto __t13 = this; return ::System::Delegate<void()>::Method((intptr_t)1789, __t13, [__t13]() -> void { __t13->InitToSlime(); }); }())); return __t12; }());
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateSlime = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t14 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0(); (__t14->Init = ([&]() { auto __t15 = this; return ::System::Delegate<void()>::Method((intptr_t)1790, __t15, [__t15]() -> void { __t15->InitSlime(); }); }())); return __t14; }());
    stateSlime->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown>())->__ctor(133, static_cast<::System::Delegate<void(double)>*>(nullptr), ([&]() { auto __t16 = this; return ::System::Delegate<void()>::Method((intptr_t)1791, __t16, [__t16]() -> void { __t16->EndSlime(); }); }()), true)));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* statePreJump = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t18 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t17 = this; return ::System::Delegate<void()>::Method((intptr_t)1792, __t17, [__t17]() -> void { __t17->UpdatePreJump(); }); }())); (__t18->Init = ([&]() { auto __t19 = this; return ::System::Delegate<void()>::Method((intptr_t)1793, __t19, [__t19]() -> void { __t19->InitPreJump(); }); }())); return __t18; }());
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateJump = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t21 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t20 = this; return ::System::Delegate<void()>::Method((intptr_t)1794, __t20, [__t20]() -> void { __t20->UpdateJump(); }); }())); (__t21->Init = ([&]() { auto __t22 = this; return ::System::Delegate<void()>::Method((intptr_t)1795, __t22, [__t22]() -> void { __t22->InitJump(); }); }())); return __t21; }());
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* statePostJump = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t24 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t23 = this; return ::System::Delegate<void()>::Method((intptr_t)1796, __t23, [__t23]() -> void { __t23->UpdatePostJump(); }); }())); (__t24->Init = ([&]() { auto __t25 = this; return ::System::Delegate<void()>::Method((intptr_t)1797, __t25, [__t25]() -> void { __t25->InitPostJump(); }); }())); return __t24; }());
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateEndSlime = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t27 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t26 = this; return ::System::Delegate<void()>::Method((intptr_t)1798, __t26, [__t26]() -> void { __t26->UpdateEndSlime(); }); }())); (__t27->Init = ([&]() { auto __t28 = this; return ::System::Delegate<void()>::Method((intptr_t)1799, __t28, [__t28]() -> void { __t28->InitEndSlime(); }); }())); return __t27; }());
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateDeath = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t29 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0(); (__t29->Init = ([&]() { auto __t30 = this; return ::System::Delegate<void()>::Method((intptr_t)1800, __t30, [__t30]() -> void { __t30->InitDeath(); }); }())); return __t29; }());
    this->_aiComponent->States->Add(__S(96), stateIdle);
    this->_aiComponent->States->Add(__S(931), stateIdleDelay);
    this->_aiComponent->States->Add(__S(232), stateWalk);
    this->_aiComponent->States->Add(__S(236), stateAttack);
    this->_aiComponent->States->Add(__S(2411), statePreSlime);
    this->_aiComponent->States->Add(__S(2410), stateToSlime);
    this->_aiComponent->States->Add(__S(843), stateSlime);
    this->_aiComponent->States->Add(__S(2412), statePreJump);
    this->_aiComponent->States->Add(__S(1087), stateJump);
    this->_aiComponent->States->Add(__S(2413), statePostJump);
    this->_aiComponent->States->Add(__S(2414), stateEndSlime);
    this->_aiComponent->States->Add(__S(714), stateDeath);
    (this->_aiDamageState = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiDamageState* { auto __t31 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiDamageState>())->__ctor(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this), this->_body, this->_aiComponent, this->_sprite, this->_lives, 0, false, false, 396); (__t31->HitMultiplierX = 1.0f); (__t31->HitMultiplierY = 1.0f); (__t31->ExplosionOffsetY = 4); (__t31->BossHitSound = true); return __t31; }()));
    this->_aiDamageState->AddBossDamageState(([&]() { auto __t32 = this; return ::System::Delegate<void()>::Method((intptr_t)1801, __t32, [__t32]() -> void { __t32->OnDeathAnimationEnd(); }); }()));
    (this->_aiDamageState->DamageSpriteShader = ::ProjectZ::InGame::Graphics::Resources::DamageSpriteShader1);
    this->_aiComponent->ChangeState(__S(96), false);
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* damageBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, -8.0f, -28.0f, 0.0f, 16.0f, 28.0f, 8.0f, false);
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* hittableBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, -8.0f, -28.0f, 0.0f, 16.0f, 28.0f, 8.0f, false);
    ([&]() { auto __t33 = ::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent::Index; auto __t34 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_damageField = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent>())->__ctor(damageBox, ::ProjectZ::InGame::Things::HitType::Enemy, 4))); this->AddComponent(__t33, __t34); }());
    ([&]() { auto __t35 = ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent::Index; auto __t36 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_pushComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent>())->__ctor_CBox_PushableTemplate(this->_body->BodyBox, ([&]() { auto __t37 = this; return ::System::Delegate<bool(::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType)>::Method((intptr_t)1802, __t37, [__t37](::Microsoft::Xna::Framework::Vector2 __a0, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType __a1) -> bool { return __t37->OnPush(__a0, __a1); }); }())))); this->AddComponent(__t35, __t36); }());
    ([&]() { auto __t38 = ::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent::Index; auto __t39 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_hitComponent = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent* { auto __t41 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent>())->__ctor(hittableBox, ([&]() { auto __t40 = this; return ::System::Delegate<::ProjectZ::InGame::Things::Values_HitCollision(::ProjectZ::InGame::GameObjects::Base::GameObject*, ::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::Things::HitType, int32_t, bool)>::Method((intptr_t)1803, __t40, [__t40](::ProjectZ::InGame::GameObjects::Base::GameObject* __a0, ::Microsoft::Xna::Framework::Vector2 __a1, ::ProjectZ::InGame::Things::HitType __a2, int32_t __a3, bool __a4) -> ::ProjectZ::InGame::Things::Values_HitCollision { return __t40->OnHit(__a0, __a1, __a2, __a3, __a4); }); }())); (__t41->IsActive = false); return __t41; }()))); this->AddComponent(__t38, __t39); }());
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::AiComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_aiComponent));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_body));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BaseAnimationComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(animationComponent));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawComponent>())->__ctor_BodyComponent_CSprite_i(this->_body, this->_sprite, ::ProjectZ::InGame::Things::Values::LayerPlayer)));
    ([&]() { auto __t42 = ::ProjectZ::InGame::GameObjects::Base::Components::DrawShadowComponent::Index; auto __t43 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawShadowComponent* { auto __t44 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawShadowComponent>())->__ctor(this->_body, this->_sprite); (__t44->ShadowWidth = 14); (__t44->ShadowHeight = 5); return __t44; }())); this->AddComponent(__t42, __t43); }());
    (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Things::ObjSpriteShadow>())->__ctor_Map_GameObject_i_s(map, static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this), ::ProjectZ::InGame::Things::Values::LayerPlayer, __S(839));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossGiantBuzzBlob::UpdateIdle() -> void {
    if ((this->_body->FieldRectangle).Contains_Vector2(::ProjectZ::InGame::Map::MapManager::ObjLink->get_CenterPosition()))
    {
        ::ProjectZ::Game1::GameManager->StartDialogPath(__S(2415));
        this->_aiComponent->ChangeState(__S(931), false);
        (this->_hitComponent->IsActive = true);
    }
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossGiantBuzzBlob::UpdateIdleDelay() -> void {
    if (::ProjectZ::Game1::GameManager->DialogIsRunning())
    {
        return;
    }
    (this->_idleDelayCounter -= ::ProjectZ::Game1::DeltaTime);
    if ((0.0f < this->_idleDelayCounter))
    {
        return;
    }
    this->_aiComponent->ChangeState(__S(2414), false);
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossGiantBuzzBlob::InitWalk() -> void {
    if (this->_toSlime)
    {
        return;
    }
    this->_animator->Play_s(__S(232));
    float rotation = (static_cast<float>(::ProjectZ::Game1::RandomNumber->Next(0, 628)) / 100.0f);
    ::Microsoft::Xna::Framework::Vector2 direction = ::Microsoft::Xna::Framework::Vector2(::System::MathF::Sin(rotation), ::System::MathF::Cos(rotation));
    (this->_body->VelocityTarget = (direction * 0.25f));
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossGiantBuzzBlob::UpdateWalk() -> void {
    ::ProjectZ::InGame::Things::GameItemCollected* powder = ::ProjectZ::Game1::GameManager->GetItem(__S(83));
    if ((((static_cast<::System::Object*>(powder) == static_cast<::System::Object*>(nullptr)) || (powder->Count <= 0)) && ((static_cast<::System::Object*>(this->_dungeonFairy) == static_cast<::System::Object*>(nullptr)) || (!this->_dungeonFairy->get_IsActive()))))
    {
        (this->_dungeonFairy = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Dungeon::ObjDungeonFairy>())->__ctor_Map_i_i_i_s(this->Map, static_cast<int32_t>(this->EntityPosition->get_X()), static_cast<int32_t>(this->EntityPosition->get_Y()), 32, __S(550)));
        this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this->_dungeonFairy));
    }
    if (((((!this->_toSlime) && this->_startAttack) && ((this->_animator->get_CurrentFrameIndex() % 2) == 0)) && (this->_animator->get_FrameCounter() >= 50.0)))
    {
        (this->_startAttack = false);
        this->_aiComponent->ChangeState(__S(236), false);
    }
    if ((this->_toSlime && ((this->_animator->get_CurrentFrameIndex() % 2) == 0)))
    {
        (this->_toSlime = false);
        (this->_jumpCounter = 0);
        this->_animator->Pause();
        this->_aiComponent->ChangeState(__S(2411), false);
    }
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossGiantBuzzBlob::EndWalk() -> void {
    if ((::ProjectZ::Game1::RandomNumber->Next(0, 3) == 0))
    {
        (this->_startAttack = true);
    }
    else
    {
        this->_aiComponent->ChangeState(__S(232), false);
    }
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossGiantBuzzBlob::InitAttack() -> void {
    (this->_body->VelocityTarget = ::Microsoft::Xna::Framework::Vector2::get_Zero());
    (this->_sprite->SpriteShader = ::ProjectZ::InGame::Graphics::Resources::DamageSpriteShader1);
    int32_t direction = ::ProjectZ::Game1::RandomNumber->Next(0, 2);
    ::Microsoft::Xna::Framework::Vector2 spawnOrigin = ::Microsoft::Xna::Framework::Vector2(this->EntityPosition->get_X(), (this->EntityPosition->get_Y() - 14.0f));
    {
        int32_t i = 0;
        for (; (i < 4); (i++))
        {
            float rotation = ((1.5707964f * static_cast<float>(i)) + ((static_cast<float>(direction) * 3.1415927f) / 4.0f));
            ::Microsoft::Xna::Framework::Vector2 offset = ::Microsoft::Xna::Framework::Vector2((-::System::MathF::Cos(rotation)), ::System::MathF::Sin(rotation));
            ::ProjectZ::InGame::GameObjects::MidBoss::MBossGiantBuzzBlobBuzz* objBuzz = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::MidBoss::MBossGiantBuzzBlobBuzz>())->__ctor(this->Map, ::Microsoft::Xna::Framework::Vector2(((spawnOrigin).X + ((offset).X * 20.0f)), ((spawnOrigin).Y + ((offset).Y * 20.0f))), offset, ::System::String::Concat(__S(2416), ::System::ToStr(direction)), (1.5707964f * static_cast<float>(i)), this->_body->FieldRectangle);
            this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(objBuzz));
        }
    }
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossGiantBuzzBlob::EndAttack() -> void {
    (this->_sprite->SpriteShader = static_cast<::ProjectZ::InGame::Graphics::SpriteShader*>(nullptr));
    this->_aiComponent->ChangeState(__S(232), false);
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossGiantBuzzBlob::InitEndSlime() -> void {
    (this->_attackable = false);
    (this->_wasHit = false);
    this->_animator->Play_s(__S(2417));
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossGiantBuzzBlob::UpdateEndSlime() -> void {
    if ((!this->_animator->IsPlaying))
    {
        this->_aiComponent->ChangeState(__S(232), false);
    }
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossGiantBuzzBlob::InitToSlime() -> void {
    (this->_attackable = true);
    this->_animator->Play_s(__S(843));
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossGiantBuzzBlob::UpdateToSlime() -> void {
    if ((!this->_animator->IsPlaying))
    {
        this->_aiComponent->ChangeState(__S(843), false);
    }
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossGiantBuzzBlob::InitSlime() -> void {
    this->_animator->Play_s(__S(2409));
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossGiantBuzzBlob::EndSlime() -> void {
    if (((this->_jumpCounter < 3) && ((!this->_wasHit) || (this->_jumpCounter == 0))))
    {
        this->_aiComponent->ChangeState(__S(2412), false);
    }
    else
    {
        this->_aiComponent->ChangeState(__S(2414), false);
    }
    (this->_jumpCounter++);
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossGiantBuzzBlob::InitPreJump() -> void {
    this->_animator->Play_s(__S(1087));
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossGiantBuzzBlob::UpdatePreJump() -> void {
    if ((!this->_animator->IsPlaying))
    {
        this->_aiComponent->ChangeState(__S(1087), false);
    }
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossGiantBuzzBlob::InitJump() -> void {
    this->_animator->Play_s(__S(1086));
    ((this->_body->Velocity).Z = 2.5f);
    ::Microsoft::Xna::Framework::Vector2 playerDirection = (::ProjectZ::InGame::Map::MapManager::ObjLink->get_Position() - this->EntityPosition->get_Position());
    if ((playerDirection != ::Microsoft::Xna::Framework::Vector2::get_Zero()))
    {
        (playerDirection).Normalize();
    }
    (this->_body->VelocityTarget = (playerDirection * 0.5f));
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossGiantBuzzBlob::UpdateJump() -> void {
    if (this->_body->IsGrounded)
    {
        this->_aiComponent->ChangeState(__S(2413), false);
    }
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossGiantBuzzBlob::InitPostJump() -> void {
    (this->_body->VelocityTarget = ::Microsoft::Xna::Framework::Vector2::get_Zero());
    this->_animator->Play_s(__S(1249));
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossGiantBuzzBlob::UpdatePostJump() -> void {
    if ((!this->_animator->IsPlaying))
    {
        this->_aiComponent->ChangeState(__S(843), false);
    }
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossGiantBuzzBlob::InitDeath() -> void {
    (this->_body->VelocityTarget = ::Microsoft::Xna::Framework::Vector2::get_Zero());
    if (this->_attackable)
    {
        this->_animator->Play_s(__S(1249));
    }
    else
    {
        this->_animator->Pause();
    }
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossGiantBuzzBlob::OnDeathAnimationEnd() -> void {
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

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossGiantBuzzBlob::OnPush(::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType type) -> bool {
    if ((type == ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType::Impact))
    {
        (this->_body->Velocity = ::Microsoft::Xna::Framework::Vector3((direction).X, (direction).Y, (this->_body->Velocity).Z));
    }
    return true;
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossGiantBuzzBlob::OnHit(::ProjectZ::InGame::GameObjects::Base::GameObject* gameObject, ::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::Things::HitType hitType, int32_t damage, bool pieceOfPower) -> ::ProjectZ::InGame::Things::Values_HitCollision {
    if (((this->_aiDamageState->CurrentLives <= 0) || this->_aiDamageState->IsInDamageState()))
    {
        return ::ProjectZ::InGame::Things::Values_HitCollision::None;
    }
    if (this->_attackable)
    {
        (this->_wasHit = true);
        ::ProjectZ::InGame::Things::Values_HitCollision damageState = this->_aiDamageState->OnHit(gameObject, direction, hitType, damage, false);
        if ((this->_aiDamageState->CurrentLives <= 0))
        {
            (this->_damageField->IsActive = false);
            (this->_hitComponent->IsActive = false);
            (this->_pushComponent->IsActive = false);
            this->_aiComponent->ChangeState(__S(714), false);
        }
        return damageState;
    }
    ((this->_body->Velocity).X = (direction).X);
    ((this->_body->Velocity).Y = (direction).Y);
    if (((!this->_swordMessage) && ((hitType & ::ProjectZ::InGame::Things::HitType::Sword) != static_cast<::ProjectZ::InGame::Things::HitType>(0))))
    {
        (this->_swordMessage = true);
        ::ProjectZ::Game1::GameManager->StartDialogPath(__S(2418));
    }
    if (((hitType == ::ProjectZ::InGame::Things::HitType::MagicPowder) && ::System::String::op_Equality(this->_aiComponent->CurrentStateId, __S(232))))
    {
        (this->_swordMessage = true);
        (this->_toSlime = true);
        (this->_body->VelocityTarget = ::Microsoft::Xna::Framework::Vector2::get_Zero());
        ::ProjectZ::InGame::Things::Values_HitCollision damageState = this->_aiDamageState->OnHit(gameObject, direction, hitType, damage, false);
        if ((this->_aiDamageState->CurrentLives <= 0))
        {
            (this->_damageField->IsActive = false);
            (this->_hitComponent->IsActive = false);
            (this->_pushComponent->IsActive = false);
            this->_aiComponent->ChangeState(__S(714), false);
        }
        return damageState;
    }
    return ::ProjectZ::InGame::Things::Values_HitCollision::Blocking;
}

// ---- ObjGhost.cs
auto ::ProjectZ::InGame::GameObjects::NPCs::ObjGhost::__ctor_0() -> ::ProjectZ::InGame::GameObjects::NPCs::ObjGhost* {
    this->::ProjectZ::InGame::GameObjects::Base::GameObjectFollower::__ctor_s(__S(513));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjGhost::__ctor_Map_i_i(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY) -> ::ProjectZ::InGame::GameObjects::NPCs::ObjGhost* {
    this->::ProjectZ::InGame::GameObjects::Base::GameObjectFollower::__ctor_Map(map);
    (this->FreezePersist = true);
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>((posX + 8)), static_cast<float>((posY + 16)), 14.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(-8, -32, 16, 32));
    ::System::String* ghostState = ::ProjectZ::Game1::GameManager->SaveManager->GetString_s(__S(2617));
    (this->_animator = ::ProjectZ::InGame::SaveLoad::AnimatorSaveLoad::LoadAnimator(__S(2618), false));
    (this->_sprite = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_CPosition(this->EntityPosition));
    (this->_sprite->Color = (::Microsoft::Xna::Framework::Color::get_White() * 0.75f));
    ::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent* animationComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent>())->__ctor(this->_animator, this->_sprite, ::Microsoft::Xna::Framework::Vector2::get_Zero());
    (this->_body = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent* { auto __t1 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent>())->__ctor(this->EntityPosition, -4, -10, 8, 10, 8); (__t1->IgnoreHoles = true); (__t1->IgnoresZ = true); (__t1->Gravity = -0.15f); (__t1->CollisionTypes = ::ProjectZ::InGame::Things::Values_CollisionTypes::None); return __t1; }()));
    (this->_aiComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AiComponent>())->__ctor());
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateFade = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t2 = this; return ::System::Delegate<void()>::Method((intptr_t)2117, __t2, [__t2]() -> void { __t2->UpdateFade(); }); }()));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateMove = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t3 = this; return ::System::Delegate<void()>::Method((intptr_t)2118, __t3, [__t3]() -> void { __t3->UpdateMoving(); }); }()));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateStartFollow = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t4 = this; return ::System::Delegate<void()>::Method((intptr_t)2119, __t4, [__t4]() -> void { __t4->UpdateFollowPlayer(); }); }()));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateFollow = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t5 = this; return ::System::Delegate<void()>::Method((intptr_t)2119, __t5, [__t5]() -> void { __t5->UpdateFollowPlayer(); }); }()));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateReturn = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t7 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t6 = this; return ::System::Delegate<void()>::Method((intptr_t)2118, __t6, [__t6]() -> void { __t6->UpdateMoving(); }); }())); (__t7->Init = ([&]() { auto __t8 = this; return ::System::Delegate<void()>::Method((intptr_t)2120, __t8, [__t8]() -> void { __t8->InitReturn(); }); }())); return __t7; }());
    this->_aiComponent->States->Add(__S(1174), stateFade);
    this->_aiComponent->States->Add(__S(833), stateMove);
    this->_aiComponent->States->Add(__S(2619), stateStartFollow);
    this->_aiComponent->States->Add(__S(907), stateStartFollow);
    this->_aiComponent->States->Add(__S(909), stateReturn);
    this->_aiComponent->ChangeState(__S(907), false);
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::KeyChangeListenerComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::KeyChangeListenerComponent>())->__ctor_KeyChangeTemplate(([&]() { auto __t9 = this; return ::System::Delegate<void()>::Method((intptr_t)2121, __t9, [__t9]() -> void { __t9->KeyChanged(); }); }()))));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_body));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::AiComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_aiComponent));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BaseAnimationComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(animationComponent));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawComponent>())->__ctor_BodyComponent_CSprite_i(this->_body, this->_sprite, ::ProjectZ::InGame::Things::Values::LayerPlayer)));
    ([&]() { auto __t10 = ::ProjectZ::InGame::GameObjects::Base::Components::DrawShadowComponent::Index; auto __t11 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_shadowComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawShadowComponent>())->__ctor(this->_body, this->_sprite))); this->AddComponent(__t10, __t11); }());
    return this;
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjGhost::Init() -> void {
    (this->_shadowComponent->IsActive = (!this->Map->Is2dMap));
    (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Things::ObjSpriteShadow>())->__ctor_Map_GameObject_i_s(this->Map, static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this), ::ProjectZ::InGame::Things::Values::LayerPlayer, __S(924));
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjGhost::SetPosition(::Microsoft::Xna::Framework::Vector2 position) -> void {
    (this->_lastDialogPosition = position);
    this->EntityPosition->Set_Vector2(position);
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjGhost::SetFacingDirection(int32_t direction) -> void {
    this->_animator->Play_s(::System::String::Concat(__S(1132), ::System::ToStr(direction)));
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjGhost::StartFollowing() -> void {
    float radiant = (static_cast<float>(::ProjectZ::Game1::RandomNumber->Next(0, 628)) / 100.0f);
    ::Microsoft::Xna::Framework::Vector2 offset = (::Microsoft::Xna::Framework::Vector2(::System::MathF::Sin(radiant), ::System::MathF::Cos(radiant)) * 48.0f);
    this->EntityPosition->Offset(offset);
    (this->_lastDialogPosition = this->EntityPosition->get_Position());
    (this->_fadingIn = true);
    (this->_fadeCounter = 0.0f);
    (this->_fadeTime = 500.0f);
    ::ProjectZ::Game1::GameManager->StartDialogPath(__S(2620));
    this->_aiComponent->ChangeState(__S(2619), false);
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjGhost::InitReturn() -> void {
    ::ProjectZ::InGame::GameObjects::Base::GameObject* graveStone = this->Map->Objects->GetObjectOfType((static_cast<int32_t>(::ProjectZ::InGame::Map::MapManager::ObjLink->EntityPosition->get_X()) - 32), (static_cast<int32_t>(::ProjectZ::InGame::Map::MapManager::ObjLink->EntityPosition->get_Y()) - 32), 64, 64, ::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjMoveStone>());
    if ((static_cast<::System::Object*>(graveStone) != static_cast<::System::Object*>(nullptr)))
    {
        (this->_targetPosition = ::Microsoft::Xna::Framework::Vector2((graveStone->EntityPosition->get_X() + 8.0f), graveStone->EntityPosition->get_Y()));
        (this->_moveSpeed = 0.5f);
    }
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjGhost::UpdateFollowPlayer() -> void {
    ::Microsoft::Xna::Framework::Vector2 playerDirection = (::ProjectZ::InGame::Map::MapManager::ObjLink->get_Position() - this->EntityPosition->get_Position());
    float playerDistance = (playerDirection).Length();
    if ((playerDirection != ::Microsoft::Xna::Framework::Vector2::get_Zero()))
    {
        (playerDirection).Normalize();
    }
    float movementSpeed = ::Microsoft::Xna::Framework::MathHelper::Clamp(((playerDistance - 16.0f) / 32.0f), 0.0f, 2.0f);
    (this->_followVelocity = ::ProjectZ::InGame::GameObjects::Base::AnimationHelper::MoveToTarget_Vector2_Vector2_f(this->_followVelocity, (playerDirection * movementSpeed), (0.1f * ::ProjectZ::Game1::DeltaTime)));
    (this->_body->VelocityTarget = this->_followVelocity);
    float targetPosZ = (14.0f + (::System::MathF::Sin((((static_cast<float>(::ProjectZ::Game1::TotalGameTime) / 1000.0f) * 3.1415927f) * 2.0f)) * 1.5f));
    (this->EntityPosition->Z = ::ProjectZ::InGame::GameObjects::Base::AnimationHelper::MoveToTarget_f_f_f(this->EntityPosition->Z, targetPosZ, (1.0f * ::ProjectZ::Game1::TimeMultiplier)));
    if (((this->_followVelocity).Length() > 0.1f))
    {
        this->UpdateAnimation(this->_followVelocity);
    }
    ::Microsoft::Xna::Framework::Vector2 dialogDistance = (this->_lastDialogPosition - this->EntityPosition->get_Position());
    if (((dialogDistance).Length() > 160.0f))
    {
        (this->_lastDialogPosition = this->EntityPosition->get_Position());
        ::ProjectZ::Game1::GameManager->StartDialogPath(__S(2621));
    }
    if (this->_fadingIn)
    {
        (this->_fadeCounter += ::ProjectZ::Game1::DeltaTime);
        if ((this->_fadeCounter >= this->_fadeTime))
        {
            (this->_fadeCounter = this->_fadeTime);
            (this->_fadingIn = false);
        }
        float percentage = (this->_fadeCounter / this->_fadeTime);
        (this->_sprite->Color = (::Microsoft::Xna::Framework::Color::get_White() * percentage));
        (this->_shadowComponent->Transparency = percentage);
    }
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjGhost::UpdateMoving() -> void {
    ::Microsoft::Xna::Framework::Vector2 targetDirection = (this->_targetPosition - this->EntityPosition->get_Position());
    if (((targetDirection).Length() > (this->_moveSpeed * ::ProjectZ::Game1::TimeMultiplier)))
    {
        (targetDirection).Normalize();
        (this->_body->VelocityTarget = (targetDirection * this->_moveSpeed));
        this->UpdateAnimation((targetDirection * this->_moveSpeed));
    }
    else
    {
        (this->_body->VelocityTarget = ::Microsoft::Xna::Framework::Vector2::get_Zero());
        this->EntityPosition->Set_Vector2(this->_targetPosition);
        if (this->_returning)
        {
            this->_animator->Play_s(__S(1002));
        }
    }
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjGhost::UpdateFade() -> void {
    if ((this->_fadeTime <= 0.0f))
    {
        return;
    }
    (this->_fadeCounter -= ::ProjectZ::Game1::DeltaTime);
    if ((this->_fadeCounter <= 0.0f))
    {
        ::ProjectZ::InGame::Map::Map* mapRef = static_cast<::ProjectZ::InGame::Map::Map*>(nullptr);
        if ((static_cast<::System::Object*>(this->Map) == static_cast<::System::Object*>(nullptr)))
        {
            (mapRef = ::ProjectZ::InGame::Map::MapManager::ObjLink->Map);
        }
        else
        {
            (mapRef = this->Map);
        }
        ::ProjectZ::InGame::Map::MapManager::ObjLink->Followers->Remove(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObjectFollower*>(this));
        mapRef->Objects->DeleteObjects->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
    }
    else
    {
        (this->EntityPosition->Z = ::ProjectZ::InGame::GameObjects::Base::AnimationHelper::MoveToTarget_f_f_f(this->EntityPosition->Z, 0.0f, (0.5f * ::ProjectZ::Game1::TimeMultiplier)));
        float percentage = (this->_fadeCounter / this->_fadeTime);
        (this->_sprite->Color = (::Microsoft::Xna::Framework::Color::get_White() * percentage));
        (this->_shadowComponent->Transparency = percentage);
    }
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjGhost::UpdateAnimation(::Microsoft::Xna::Framework::Vector2 direction) -> void {
    float dir = (::System::Math::Abs((direction).X) / ::System::Math::Abs((direction).Y));
    if ((((direction).Y >= 0.0f) || (dir > 0.75f)))
    {
        this->_animator->Play_s((((direction).X < 0.0f) ? __S(1001) : __S(1002)));
    }
    else
    {
        this->_animator->Play_s((((direction).X < 0.0f) ? __S(2622) : __S(2623)));
    }
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjGhost::KeyChanged() -> void {
    if ((!this->get_IsActive()))
    {
        return;
    }
    ::ProjectZ::InGame::SaveLoad::SaveManager* saveManager = ::ProjectZ::Game1::GameManager->SaveManager;
    ::System::String* followValue = saveManager->GetString_s(__S(2624));
    if ((!::System::String::IsNullOrEmpty(followValue)))
    {
        this->_aiComponent->ChangeState(__S(907), false);
        saveManager->RemoveString(__S(2624));
    }
    ::System::String* fadeValue = saveManager->GetString_s(__S(2625));
    if ((!::System::String::IsNullOrEmpty(fadeValue)))
    {
        (this->_fadeTime = static_cast<float>(::System::Prim<int32_t>::Parse(fadeValue)));
        (this->_fadeCounter = this->_fadeTime);
        this->_aiComponent->ChangeState(__S(1174), false);
        saveManager->RemoveString(__S(2625));
    }
    ::System::String* moveValue = saveManager->GetString_s(__S(2626));
    if ((!::System::String::IsNullOrEmpty(moveValue)))
    {
        ::System::Array<::System::String*>* split = moveValue->Split((char16_t)44, static_cast<::System::StringSplitOptions>(0));
        int32_t offsetX = ::System::Prim<int32_t>::Parse(split->at(0));
        int32_t offsetY = ::System::Prim<int32_t>::Parse(split->at(1));
        (this->_moveSpeed = ::System::Prim<float>::Parse(split->at(2), static_cast<::System::IFormatProvider*>(::System::Globalization::CultureInfo::get_InvariantCulture())));
        (this->_targetPosition = ::Microsoft::Xna::Framework::Vector2((this->EntityPosition->get_X() + static_cast<float>(offsetX)), (this->EntityPosition->get_Y() + static_cast<float>(offsetY))));
        this->_aiComponent->ChangeState(__S(833), false);
        saveManager->RemoveString(__S(2626));
    }
    ::System::String* seenHouse = saveManager->GetString_s_s(__S(2627), __S(7));
    if (::System::String::op_Equality(seenHouse, __S(73)))
    {
        saveManager->SetString(__S(446), __S(73));
    }
    ::System::String* returnValue = saveManager->GetString_s(__S(2621));
    if ((!::System::String::IsNullOrEmpty(returnValue)))
    {
        (this->_returning = true);
        this->_aiComponent->ChangeState(__S(909), false);
        saveManager->RemoveString(__S(2621));
        if (::System::String::op_Equality(saveManager->GetString_s_s(__S(446), __S(7)), __S(73)))
        {
            ::ProjectZ::InGame::SaveLoad::AchievementManager::Earn(62, true);
        }
        saveManager->RemoveString(__S(446));
    }
}

// ---- ObjTracy.cs
auto ::ProjectZ::InGame::GameObjects::NPCs::ObjTracy::__ctor_0() -> ::ProjectZ::InGame::GameObjects::NPCs::ObjTracy* {
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_s(__S(2183));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjTracy::__ctor_Map_i_i(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY) -> ::ProjectZ::InGame::GameObjects::NPCs::ObjTracy* {
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    ::ProjectZ::Game1::GameManager->SaveManager->SetString(__S(2773), __S(7));
    int32_t price = (((::ProjectZ::Game1::GameManager->KillCount % 2) == 0) ? 0 : 1);
    if ((::ProjectZ::Game1::GameManager->SaveManager->GetInt_s_i(__S(2773), 0) == 8))
    {
        (price = 2);
    }
    ::ProjectZ::Game1::GameManager->SaveManager->SetString(__S(2774), ::System::Prim<int32_t>::ToString(price));
    (this->_animator = ::ProjectZ::InGame::SaveLoad::AnimatorSaveLoad::LoadAnimator(__S(2775), false));
    this->_animator->Play_s(__S(96));
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>((posX + 8)), static_cast<float>((posY + 16)), 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(-8, -16, 16, 34));
    (this->_sprite = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_CPosition(this->EntityPosition));
    (this->_body = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent>())->__ctor(this->EntityPosition, -8, -11, 15, 11, 8));
    ::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent* animationComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent>())->__ctor(this->_animator, this->_sprite, ::Microsoft::Xna::Framework::Vector2::get_Zero());
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* interactBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f(this->EntityPosition, -8.0f, -11.0f, 15.0f, 29.0f, 8.0f);
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_body));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::CollisionComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyCollisionComponent>())->__ctor(this->_body, static_cast<::ProjectZ::InGame::Things::Values_CollisionTypes>(262145))));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::InteractComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::InteractComponent>())->__ctor(interactBox, ([&]() { auto __t1 = this; return ::System::Delegate<bool()>::Method((intptr_t)2242, __t1, [__t1]() -> bool { return __t1->Interact(); }); }()))));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BaseAnimationComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(animationComponent));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent>())->__ctor_UpdateTemplate(([&]() { auto __t2 = this; return ::System::Delegate<void()>::Method((intptr_t)2243, __t2, [__t2]() -> void { __t2->Update(); }); }()))));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawComponent>())->__ctor_BodyComponent_CSprite_i(this->_body, this->_sprite, ::ProjectZ::InGame::Things::Values::LayerPlayer)));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawShadowComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DrawShadowCSpriteComponent>())->__ctor(this->_sprite)));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjTracy::Update() -> void {
    if ((!this->_sprite->IsVisible))
    {
        return;
    }
    (this->_lookUpdateCounter += ::ProjectZ::Game1::DeltaTime);
    if ((this->_lookUpdateCounter > 250.0f))
    {
        (this->_lookUpdateCounter = 0.0f);
        ::Microsoft::Xna::Framework::Vector2 playerDirection = (::ProjectZ::InGame::Map::MapManager::ObjLink->get_Position() - this->EntityPosition->get_Position());
        if ((::System::Math::Abs((playerDirection).X) > ::System::Math::Abs((playerDirection).Y)))
        {
            if (((playerDirection).X < 0.0f))
            {
                this->_animator->Play_s(__S(1001));
            }
            else
            {
                this->_animator->Play_s(__S(1002));
            }
        }
        else
        {
            this->_animator->Play_s(__S(96));
        }
    }
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjTracy::Interact() -> bool {
    ::ProjectZ::Game1::GameManager->StartDialogPath(__S(2773));
    return true;
}

// ---- ObjLink2d.cs
auto ::ProjectZ::InGame::GameObjects::ObjLink::MapInit2D() -> void {
    ::ProjectZ::Base::Box box = ::ProjectZ::Base::Box::Empty;
    if (this->Map->Objects->Collision_Box_Box_CollisionTypes_i_i_BoxR(this->_body->BodyBox->Box, ::ProjectZ::Base::Box::Empty, ::ProjectZ::InGame::Things::Values_CollisionTypes::Ladder, 3, 0, box))
    {
        (this->_isWalking = true);
        (this->_isClimbing = true);
        (this->DirectionEntry = 1);
        this->UpdateAnimation2D();
    }
    else
    {
        if (this->Fall2DEntry)
        {
            (this->_jump2DHold = false);
            (this->_jump2DHeld = false);
            (this->Fall2DEntry = false);
            (this->CurrentState = ::ProjectZ::InGame::GameObjects::ObjLink_State::Jumping);
            ((this->_body->Velocity).Y = 1.5f);
            (this->_playedJumpAnimation = false);
            (this->Direction = 1);
            (this->DirectionEntry = this->Direction);
            this->Animation->Play_s(::System::String::Concat(__S(2900), ::System::ToStr(this->Direction)));
            (this->LastGroundY2D = 3.4028235E+38f);
            (this->JumpedFromGround2D = true);
        }
    }
    if ((this->DirectionEntry == 3))
    {
        ((this->_swimVelocity).Y = 0.4f);
    }
    (this->_init = true);
    (this->_jumpStartTime = 0.0);
    (this->LastGroundY2D = 3.4028235E+38f);
    (this->_swimDirection = this->DirectionEntry);
    (this->_swimAnimationMult = 0.75f);
    (this->_body->DeepWaterOffset = -9);
    (this->EntityPosition->Z = 0.0f);
    if (((this->DirectionEntry % 2) != 0))
    {
        (this->_swimDirection = ((this->EntityPosition->get_X() < (static_cast<float>((this->Map->get_MapWidth() * ::ProjectZ::InGame::Things::Values::TileSize)) / 2.0f)) ? 2 : 0));
    }
}

auto ::ProjectZ::InGame::GameObjects::ObjLink::UpdateFrozen2D() -> void {
    if (this->_isClimbing)
    {
        ((this->_body->Velocity).Y = 0.0f);
    }
}

auto ::ProjectZ::InGame::GameObjects::ObjLink::Update2D() -> void {
    this->UpdateGroundYPos();
    this->UpdateSpriteShadow2D();
    this->UpdateLadder();
    this->UpdateWaterLava();
    this->UpdateWalking2D();
    this->UpdateSwimming2D();
    this->UpdateJump2D();
    this->UpdateAnimation2D();
    this->UpdateSpikeDamage();
    this->UpdateDrowning2D();
    this->UpdateMovement2D();
    this->UpdateMovementPhysics();
    this->UpdateClimbing2D();
}

auto ::ProjectZ::InGame::GameObjects::ObjLink::UpdateSpriteShadow2D() -> void {
    if ((static_cast<::System::Object*>(this->_spriteShadow) != static_cast<::System::Object*>(nullptr)))
    {
        this->Map->Objects->RemoveObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this->_spriteShadow));
        (this->_spriteShadow = static_cast<::ProjectZ::InGame::GameObjects::Things::ObjSpriteShadow*>(nullptr));
    }
}

auto ::ProjectZ::InGame::GameObjects::ObjLink::UpdateMovement2D() -> void {
    if ((this->_hitCount > 0.0))
    {
        (this->_hitVelocity *= static_cast<float>(::System::Math::Pow(0.8999999761581421, static_cast<double>(::ProjectZ::Game1::TimeMultiplier))));
    }
    else
    {
        (this->_hitVelocity = ::Microsoft::Xna::Framework::Vector2::get_Zero());
    }
}

auto ::ProjectZ::InGame::GameObjects::ObjLink::InflictSpikeDamage2D() -> void {
    (this->_spikeDamage = true);
}

auto ::ProjectZ::InGame::GameObjects::ObjLink::UpdateSpikeDamage() -> void {
    if (((!this->_body->IsGrounded) && ((this->_body->Velocity).Y > 0.0f)))
    {
        (this->_fallSpeedForSpikes = ::System::MathF::Max(this->_fallSpeedForSpikes, (this->_body->Velocity).Y));
    }
    else
    {
        if ((this->_body->IsGrounded && this->_body->WasGrounded))
        {
            (this->_fallSpeedForSpikes = 0.0f);
        }
    }
    bool justHit = (this->_hitCount > this->_prevHitCount);
    (this->_prevHitCount = this->_hitCount);
    if (justHit)
    {
        if ((this->_hitVelocity != ::Microsoft::Xna::Framework::Vector2::get_Zero()))
        {
            (this->_hitVelocity).Normalize();
        }
        (this->_hitVelocity *= 1.75f);
        (this->_swimVelocity *= 0.25f);
        if (this->_spikeDamage)
        {
            float restitution = ::System::MathF::Sqrt(0.7f);
            float bounceUp = ::Microsoft::Xna::Framework::MathHelper::Clamp((restitution * this->_fallSpeedForSpikes), 1.5f, 3.5f);
            ((this->_body->Velocity).Y = (-bounceUp));
            (this->JumpedFromGround2D = true);
            float pushX = 0.0f;
            if (((this->_moveVector2D).X < 0.0f))
            {
                (pushX = 2.0f);
            }
            else
            {
                if (((this->_moveVector2D).X > 0.0f))
                {
                    (pushX = -2.0f);
                }
            }
            ((this->_hitVelocity).X = pushX);
            ((this->_hitVelocity).Y = 0.0f);
            (this->_lastMoveVelocity = ::Microsoft::Xna::Framework::Vector2::get_Zero());
            (this->_moveVector2D = ::Microsoft::Xna::Framework::Vector2::get_Zero());
            ((this->_body->Velocity).X = pushX);
            (this->_fallSpeedForSpikes = 0.0f);
        }
    }
    (this->_spikeDamage = false);
}

auto ::ProjectZ::InGame::GameObjects::ObjLink::UpdateAnimation2D() -> void {
    ::System::String* shieldString = ((::ProjectZ::Game1::GameManager->ShieldLevel == 2) ? __S(2795) : __S(2796));
    if ((!this->CarryShield))
    {
        (shieldString = __S(97));
    }
    if ((((this->CurrentState == ::ProjectZ::InGame::GameObjects::ObjLink_State::Jumping) || (this->CurrentState == ::ProjectZ::InGame::GameObjects::ObjLink_State::BootKnockback)) && (!this->_playedJumpAnimation)))
    {
        if ((!this->Animation->AnimationID->StartsWith(__S(2492))))
        {
            this->Animation->Play_s(::System::String::Concat(__S(2492), ::System::ToStr(this->Direction)));
            (this->_playedJumpAnimation = true);
        }
    }
    if ((this->_bootsHolding || this->_bootsRunning))
    {
        (this->_swordChargeCounter = this->sword_charge_time);
        if ((!this->_bootsRunning))
        {
            this->Animation->Play_s(::System::String::Concat(::System::String::Concat(__S(232), shieldString), ::System::ToStr(this->Direction)));
        }
        else
        {
            this->Animation->Play_s(::System::String::Concat(::System::String::Concat((this->CarryShield ? __S(2853) : __S(232)), shieldString), ::System::ToStr(this->Direction)));
        }
        (this->Animation->SpeedMultiplier = 2.0f);
        return;
    }
    (this->Animation->SpeedMultiplier = 1.0f);
    if ((((((((this->CurrentState != ::ProjectZ::InGame::GameObjects::ObjLink_State::Jumping) && (this->CurrentState != ::ProjectZ::InGame::GameObjects::ObjLink_State::BootKnockback)) || (!this->Animation->IsPlaying)) || this->_waterJump) && (this->CurrentState != ::ProjectZ::InGame::GameObjects::ObjLink_State::Attacking)) && (this->CurrentState != ::ProjectZ::InGame::GameObjects::ObjLink_State::AttackBlocking)) && (this->CurrentState != ::ProjectZ::InGame::GameObjects::ObjLink_State::AttackJumping)))
    {
        if (((this->CurrentState == ::ProjectZ::InGame::GameObjects::ObjLink_State::Jumping) || (this->CurrentState == ::ProjectZ::InGame::GameObjects::ObjLink_State::BootKnockback)))
        {
            this->Animation->Play_s(::System::String::Concat(__S(2900), ::System::ToStr(this->Direction)));
        }
        else
        {
            if ((this->CurrentState == ::ProjectZ::InGame::GameObjects::ObjLink_State::ChargeJumping))
            {
                this->Animation->Play_s(::System::String::Concat(::System::String::Concat(__S(2797), shieldString), ::System::ToStr(this->Direction)));
            }
            else
            {
                if ((this->CurrentState == ::ProjectZ::InGame::GameObjects::ObjLink_State::Idle))
                {
                    if ((this->_isWalking || this->_isClimbing))
                    {
                        bool blocking = (this->_blockButton && this->CarryShield);
                        ::System::String* newAnimation = ::System::String::Concat(::System::String::Concat((blocking ? __S(2853) : __S(232)), shieldString), ::System::ToStr(this->Direction));
                        if (!::System::String::op_Equality(this->Animation->get_CurrentAnimation()->Id, newAnimation))
                        {
                            this->PlayWalkingAnimation(shieldString, this->Direction, blocking, this->_isClimbing);
                        }
                        else
                        {
                            if (this->_isClimbing)
                            {
                                (this->Animation->IsPlaying = this->_isWalking);
                            }
                        }
                    }
                    else
                    {
                        this->Animation->Play_s(::System::String::Concat(::System::String::Concat(__S(226), shieldString), ::System::ToStr(this->Direction)));
                    }
                }
                else
                {
                    if (((!this->_isWalking) && ((this->CurrentState == ::ProjectZ::InGame::GameObjects::ObjLink_State::Charging) || (this->CurrentState == ::ProjectZ::InGame::GameObjects::ObjLink_State::ChargeJumping))))
                    {
                        this->Animation->Play_s(::System::String::Concat(::System::String::Concat(__S(226), shieldString), ::System::ToStr(this->Direction)));
                    }
                    else
                    {
                        if ((this->CurrentState == ::ProjectZ::InGame::GameObjects::ObjLink_State::Carrying))
                        {
                            this->Animation->Play_s(::System::String::Concat((this->_isWalking ? __S(2856) : __S(2857)), ::System::ToStr(this->Direction)));
                        }
                        else
                        {
                            if ((this->_isWalking && ((this->CurrentState == ::ProjectZ::InGame::GameObjects::ObjLink_State::Charging) || (this->CurrentState == ::ProjectZ::InGame::GameObjects::ObjLink_State::ChargeJumping))))
                            {
                                this->PlayWalkingAnimation(shieldString, this->Direction, false, false);
                            }
                            else
                            {
                                if (((this->CurrentState == ::ProjectZ::InGame::GameObjects::ObjLink_State::Blocking) || (this->CurrentState == ::ProjectZ::InGame::GameObjects::ObjLink_State::ChargeBlocking)))
                                {
                                    this->PlayWalkingAnimation(shieldString, this->Direction, true, this->_isClimbing);
                                }
                                else
                                {
                                    if ((this->CurrentState == ::ProjectZ::InGame::GameObjects::ObjLink_State::Grabbing))
                                    {
                                        this->Animation->Play_s(::System::String::Concat(__S(2859), ::System::ToStr(this->Direction)));
                                    }
                                    else
                                    {
                                        if ((this->CurrentState == ::ProjectZ::InGame::GameObjects::ObjLink_State::Pulling))
                                        {
                                            this->Animation->Play_s(::System::String::Concat(__S(2860), ::System::ToStr(this->Direction)));
                                        }
                                        else
                                        {
                                            if (((this->CurrentState == ::ProjectZ::InGame::GameObjects::ObjLink_State::Swimming) || (this->CurrentState == ::ProjectZ::InGame::GameObjects::ObjLink_State::ChargeSwimming)))
                                            {
                                                this->Animation->Play_s(::System::String::Concat(__S(2901), ::System::ToStr(this->_swimDirection)));
                                                (this->Animation->SpeedMultiplier = this->_swimAnimationMult);
                                            }
                                            else
                                            {
                                                if ((this->CurrentState == ::ProjectZ::InGame::GameObjects::ObjLink_State::Drowning))
                                                {
                                                    this->Animation->Play_s(__S(2861));
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    if (((((((((!this->DisableDirHack2D) && (!this->IsChargingState())) && (this->CurrentState != ::ProjectZ::InGame::GameObjects::ObjLink_State::Grabbing)) && (this->CurrentState != ::ProjectZ::InGame::GameObjects::ObjLink_State::Jumping)) && (this->CurrentState != ::ProjectZ::InGame::GameObjects::ObjLink_State::Pulling)) && (!this->_isHoldingSword)) && (this->CurrentState != ::ProjectZ::InGame::GameObjects::ObjLink_State::Hookshot)) && (!this->_hookshotPull)))
    {
        ::Microsoft::Xna::Framework::Vector2 moveVector = ::ProjectZ::InGame::Controls::ControlHandler::GetMoveVector2();
        if ((moveVector != ::Microsoft::Xna::Framework::Vector2::get_Zero()))
        {
            (this->Direction = ::ProjectZ::InGame::GameObjects::Base::AnimationHelper::GetDirection(moveVector, 3.926991f));
        }
    }
}

auto ::ProjectZ::InGame::GameObjects::ObjLink::OnMoveCollision2D(::ProjectZ::InGame::Things::Values_BodyCollision collision) -> void {
    bool groundDashBonk = ((this->CurrentState == ::ProjectZ::InGame::GameObjects::ObjLink_State::Idle) && this->_bootsWasRunning);
    bool airDashBonk = (this->IsJumpingState() && this->_bootsRunJump);
    if ((((groundDashBonk || airDashBonk) && ((collision & ::ProjectZ::InGame::Things::Values_BodyCollision::Horizontal) != static_cast<::ProjectZ::InGame::Things::Values_BodyCollision>(0))) && ((this->Direction % 2) == 0)))
    {
        int32_t dirX = (((collision & ::ProjectZ::InGame::Things::Values_BodyCollision::Left) != static_cast<::ProjectZ::InGame::Things::Values_BodyCollision>(0)) ? -1 : 1);
        (this->_bootsRunning = false);
        (this->_bootsRunJump = false);
        (this->_bootsCounter = 0.0f);
        (this->_lastMoveVelocity = ::Microsoft::Xna::Framework::Vector2((static_cast<float>((-dirX)) * this->_bootKnockbackPushX2D), 0.0f));
        (this->_moveVector2D = this->_lastMoveVelocity);
        ((this->_body->Velocity).X = 0.0f);
        ((this->_body->Velocity).Y = (-this->_bootKnockbackPushY2D));
        (this->_body->IsGrounded = false);
        (this->JumpedFromGround2D = true);
        (this->_bootKnockbackHeld = true);
        (this->_playedJumpAnimation = false);
        (this->_jump2DHeld = false);
        (this->CurrentState = ::ProjectZ::InGame::GameObjects::ObjLink_State::BootKnockback);
        if (::ProjectZ::InGame::Things::GameSettings::ScreenShake)
        {
            ::ProjectZ::Game1::GameManager->ShakeScreen(600, 1.0f, 0.5f, 11.0f, 5.0f, dirX, 1);
        }
        ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(1006), true, 1.0f, 0.0f, false, 0.0f);
        ::Microsoft::Xna::Framework::Vector2 damageOrigin = (this->get_BodyRectangle()).get_Center();
        ::ProjectZ::Base::Box damageBox = this->_body->BodyBox->Box;
        ((damageBox).X += (::ProjectZ::InGame::GameObjects::Base::AnimationHelper::DirectionOffset->at(this->Direction)).X);
        ((damageBox).Y += (::ProjectZ::InGame::GameObjects::Base::AnimationHelper::DirectionOffset->at(this->Direction)).Y);
        this->Map->Objects->Hit_GameObject_Vector2_Box_HitType_i_b_b(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this), damageOrigin, damageBox, ::ProjectZ::InGame::Things::HitType::PegasusBootsPush, 0, false, true);
        return;
    }
    if ((((collision & ::ProjectZ::InGame::Things::Values_BodyCollision::Horizontal) != static_cast<::ProjectZ::InGame::Things::Values_BodyCollision>(0)) && (!this->_isClimbing)))
    {
        (this->_body->SlideOffset = ::Microsoft::Xna::Framework::Vector2::get_Zero());
    }
    if (((collision & ::ProjectZ::InGame::Things::Values_BodyCollision::Bottom) != static_cast<::ProjectZ::InGame::Things::Values_BodyCollision>(0)))
    {
        if ((this->IsJumpingState() || (this->CurrentState == ::ProjectZ::InGame::GameObjects::ObjLink_State::BootKnockback)))
        {
            if ((this->CurrentState == ::ProjectZ::InGame::GameObjects::ObjLink_State::ChargeJumping))
            {
                (this->CurrentState = ::ProjectZ::InGame::GameObjects::ObjLink_State::Charging);
            }
            else
            {
                if ((this->CurrentState == ::ProjectZ::InGame::GameObjects::ObjLink_State::AttackJumping))
                {
                    (this->CurrentState = ::ProjectZ::InGame::GameObjects::ObjLink_State::Attacking);
                }
                else
                {
                    (this->CurrentState = ::ProjectZ::InGame::GameObjects::ObjLink_State::Idle);
                }
            }
            if ((!this->NoDropSound))
            {
                ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(703), true, 1.0f, 0.0f, false, 0.0f);
            }
            (this->_jump2DHeld = false);
            (this->_landedFromJump = true);
            (this->NoDropSound = false);
        }
    }
    else
    {
        if (((collision & ::ProjectZ::InGame::Things::Values_BodyCollision::Top) != static_cast<::ProjectZ::InGame::Things::Values_BodyCollision>(0)))
        {
            ((this->_body->Velocity).Y = 0.0f);
        }
        else
        {
            if (((collision & ::ProjectZ::InGame::Things::Values_BodyCollision::Horizontal) != static_cast<::ProjectZ::InGame::Things::Values_BodyCollision>(0)))
            {
                (this->_lastMoveVelocity = ::Microsoft::Xna::Framework::Vector2::get_Zero());
                ((this->_swimVelocity).X = 0.0f);
            }
        }
    }
    if (((collision & ::ProjectZ::InGame::Things::Values_BodyCollision::Vertical) != static_cast<::ProjectZ::InGame::Things::Values_BodyCollision>(0)))
    {
        ((this->_hitVelocity).Y = 0.0f);
        ((this->_swimVelocity).Y = 0.0f);
    }
}

auto ::ProjectZ::InGame::GameObjects::ObjLink::UpdateGroundYPos() -> void {
    if ((this->_body->IsGrounded || this->_isClimbing))
    {
        (this->LastGroundY2D = this->EntityPosition->get_Y());
        (this->JumpedFromGround2D = false);
    }
}

auto ::ProjectZ::InGame::GameObjects::ObjLink::UpdateWalking2D() -> void {
    (this->_isWalking = false);
    if (((((((((((((((((this->CurrentState != ::ProjectZ::InGame::GameObjects::ObjLink_State::Idle) && (this->CurrentState != ::ProjectZ::InGame::GameObjects::ObjLink_State::Jumping)) && (this->CurrentState != ::ProjectZ::InGame::GameObjects::ObjLink_State::AttackJumping)) && (this->CurrentState != ::ProjectZ::InGame::GameObjects::ObjLink_State::ChargeJumping)) && (this->CurrentState != ::ProjectZ::InGame::GameObjects::ObjLink_State::Attacking)) && (this->CurrentState != ::ProjectZ::InGame::GameObjects::ObjLink_State::Blocking)) && (this->CurrentState != ::ProjectZ::InGame::GameObjects::ObjLink_State::AttackBlocking)) && (this->CurrentState != ::ProjectZ::InGame::GameObjects::ObjLink_State::Powdering)) && (this->CurrentState != ::ProjectZ::InGame::GameObjects::ObjLink_State::Bombing)) && (this->CurrentState != ::ProjectZ::InGame::GameObjects::ObjLink_State::MagicRod)) && (this->CurrentState != ::ProjectZ::InGame::GameObjects::ObjLink_State::Throwing)) && (this->CurrentState != ::ProjectZ::InGame::GameObjects::ObjLink_State::Carrying)) && (this->CurrentState != ::ProjectZ::InGame::GameObjects::ObjLink_State::Charging)) && (this->CurrentState != ::ProjectZ::InGame::GameObjects::ObjLink_State::ChargeBlocking)) && (this->_body->IsGrounded || this->_isClimbing)) || this->_inWater))
    {
        (this->_moveVector2D = ::Microsoft::Xna::Framework::Vector2::get_Zero());
        (this->_lastBaseMoveVelocity = this->_moveVector2D);
        return;
    }
    ::Microsoft::Xna::Framework::Vector2 walkVelocity = ::Microsoft::Xna::Framework::Vector2::get_Zero();
    if ((((!this->_isLocked) && (!this->Hookshot->IsMoving)) && ((!this->IsAttackingState()) || (!this->_body->IsGrounded))))
    {
        (walkVelocity = ::ProjectZ::InGame::Controls::ControlHandler::GetMoveVector2());
    }
    float walkVelLength = (walkVelocity).Length();
    int32_t vectorDirection = this->ToDirection(walkVelocity);
    if (((this->_ladderCollision && ((((walkVelocity).Y != 0.0f) && (::System::Math::Abs((walkVelocity).X) <= ::System::Math::Abs((walkVelocity).Y))) || this->_tryClimbing)) && ((this->_jumpStartTime + 175.0) < ::ProjectZ::Game1::TotalGameTime)))
    {
        (this->_isClimbing = true);
        (this->_tryClimbing = false);
    }
    else
    {
        if (((((walkVelocity).Y > 0.0f) && (::System::Math::Abs((walkVelocity).X) <= ::System::Math::Abs((walkVelocity).Y))) && (!this->_bootsRunning)))
        {
            if ((this->_tryClimbing && (!this->_isHoldingSword)))
            {
                (this->Direction = 3);
            }
            (this->_tryClimbing = true);
        }
        else
        {
            (this->_tryClimbing = false);
        }
    }
    if ((this->_isClimbing && this->_ladderCollision))
    {
        (this->_moveVector2D = (walkVelocity * this->ClimbSpeed));
        (this->_lastMoveVelocity = ::Microsoft::Xna::Framework::Vector2((this->_moveVector2D).X, 0.0f));
        if (this->_isClimbing)
        {
            (this->Direction = 1);
        }
    }
    else
    {
        if ((this->_bootsRunning && ((walkVelLength < 0.0f) || (vectorDirection != this->ReverseDirection(this->Direction)))))
        {
            if ((!this->_bootsStop))
            {
                (this->_moveVector2D = (::ProjectZ::InGame::GameObjects::Base::AnimationHelper::DirectionOffset->at(this->Direction) * 2.0f));
            }
            (this->_lastMoveVelocity = this->_moveVector2D);
        }
        else
        {
            if ((walkVelLength > 0.0f))
            {
                if (((walkVelocity).X != 0.0f))
                {
                    ((walkVelocity).Y = 0.0f);
                }
                int32_t newDirection = ::ProjectZ::InGame::GameObjects::Base::AnimationHelper::GetDirection(walkVelocity, 3.926991f);
                if ((newDirection != this->Direction))
                {
                    (this->_bootsCounter = ((float)::System::fmod_(this->_bootsCounter, this->_bootsParticleTime)));
                    (this->_bootsRunning = false);
                }
                if (((((((((newDirection != 3) && (this->CurrentState != ::ProjectZ::InGame::GameObjects::ObjLink_State::Charging)) && (this->CurrentState != ::ProjectZ::InGame::GameObjects::ObjLink_State::ChargeBlocking)) && (this->CurrentState != ::ProjectZ::InGame::GameObjects::ObjLink_State::Attacking)) && (this->CurrentState != ::ProjectZ::InGame::GameObjects::ObjLink_State::AttackBlocking)) && (this->CurrentState != ::ProjectZ::InGame::GameObjects::ObjLink_State::Jumping)) && (this->CurrentState != ::ProjectZ::InGame::GameObjects::ObjLink_State::AttackJumping)) && (this->CurrentState != ::ProjectZ::InGame::GameObjects::ObjLink_State::ChargeJumping)))
                {
                    (this->Direction = newDirection);
                }
                if (((this->_body->IsGrounded && (this->CurrentState != ::ProjectZ::InGame::GameObjects::ObjLink_State::Hookshot)) && (!this->_hookshotPull)))
                {
                    float addSpeed = 0.0f;
                    if (((walkVelocity).X != 0.0f))
                    {
                        (addSpeed = (((walkVelocity).X > 0.0f) ? ::ProjectZ::InGame::Things::GameSettings::MoveSpeedAdded : (-::ProjectZ::InGame::Things::GameSettings::MoveSpeedAdded)));
                    }
                    (this->_moveVector2D = ::Microsoft::Xna::Framework::Vector2(((walkVelocity).X + addSpeed), 0.0f));
                    (this->_lastMoveVelocity = this->_moveVector2D);
                }
            }
            else
            {
                if (this->_body->IsGrounded)
                {
                    (this->_moveVector2D = ::Microsoft::Xna::Framework::Vector2::get_Zero());
                    (this->_lastMoveVelocity = ::Microsoft::Xna::Framework::Vector2::get_Zero());
                }
            }
        }
    }
    if (((!this->_body->IsGrounded) && (!this->_isClimbing)))
    {
        ((walkVelocity).Y = 0.0f);
        float distance = ((this->_lastMoveVelocity - (walkVelocity * this->_currentWalkSpeed))).Length();
        if (((distance > 0.0f) && (walkVelocity != ::Microsoft::Xna::Framework::Vector2::get_Zero())))
        {
            ::Microsoft::Xna::Framework::Vector2 direction = walkVelocity;
            (direction).Normalize();
            float speed = ::System::Math::Max((walkVelocity).Length(), (this->_lastMoveVelocity).Length());
            (this->_lastMoveVelocity = ::ProjectZ::InGame::GameObjects::Base::AnimationHelper::MoveToTarget_Vector2_Vector2_f(this->_lastMoveVelocity, (direction * speed), (0.05f * ::ProjectZ::Game1::TimeMultiplier)));
        }
        (this->_moveVector2D = this->_lastMoveVelocity);
        if (((this->CurrentState == ::ProjectZ::InGame::GameObjects::ObjLink_State::Jumping) && (this->_moveVector2D != ::Microsoft::Xna::Framework::Vector2::get_Zero())))
        {
            int32_t newDirection = ::ProjectZ::InGame::GameObjects::Base::AnimationHelper::GetDirection(this->_moveVector2D, 3.926991f);
            if (((newDirection % 2) == 0))
            {
                (this->Direction = newDirection);
            }
        }
    }
    if ((((this->_moveVector2D).X != 0.0f) || (this->_isClimbing && ((this->_moveVector2D).Y != 0.0f))))
    {
        (this->_isWalking = true);
    }
    (this->_lastBaseMoveVelocity = this->_moveVector2D);
}

auto ::ProjectZ::InGame::GameObjects::ObjLink::UpdateLadder() -> void {
    ::ProjectZ::Base::Box box = ::ProjectZ::Base::Box::Empty;
    (this->_ladderCollision = this->Map->Objects->Collision_Box_Box_CollisionTypes_i_i_BoxR(this->_body->BodyBox->Box, ::ProjectZ::Base::Box::Empty, ::ProjectZ::InGame::Things::Values_CollisionTypes::Ladder, 1, 0, box));
    if (((!this->_ladderCollision) && this->_isClimbing))
    {
        (this->_isClimbing = false);
        if ((this->CurrentState != ::ProjectZ::InGame::GameObjects::ObjLink_State::Carrying))
        {
            ((this->_body->Velocity).Y = 0.0f);
            (this->CurrentState = ::ProjectZ::InGame::GameObjects::ObjLink_State::Idle);
        }
    }
    if ((((((((((((((this->_isClimbing && (this->CurrentState != ::ProjectZ::InGame::GameObjects::ObjLink_State::Attacking)) && (this->CurrentState != ::ProjectZ::InGame::GameObjects::ObjLink_State::Blocking)) && (this->CurrentState != ::ProjectZ::InGame::GameObjects::ObjLink_State::AttackBlocking)) && (this->CurrentState != ::ProjectZ::InGame::GameObjects::ObjLink_State::AttackJumping)) && (this->CurrentState != ::ProjectZ::InGame::GameObjects::ObjLink_State::Dying)) && (this->CurrentState != ::ProjectZ::InGame::GameObjects::ObjLink_State::PickingUp)) && (this->CurrentState != ::ProjectZ::InGame::GameObjects::ObjLink_State::PreCarrying)) && (this->CurrentState != ::ProjectZ::InGame::GameObjects::ObjLink_State::Carrying)) && (this->CurrentState != ::ProjectZ::InGame::GameObjects::ObjLink_State::Hookshot)) && (this->CurrentState != ::ProjectZ::InGame::GameObjects::ObjLink_State::MagicRod)) && (this->CurrentState != ::ProjectZ::InGame::GameObjects::ObjLink_State::Powdering)) && (this->CurrentState != ::ProjectZ::InGame::GameObjects::ObjLink_State::Throwing)) && (this->CurrentState != ::ProjectZ::InGame::GameObjects::ObjLink_State::ShowToadstool)))
    {
        (this->CurrentState = ::ProjectZ::InGame::GameObjects::ObjLink_State::Idle);
    }
    if (this->_isClimbing)
    {
        ((this->_body->Velocity).Y = 0.0f);
    }
}

auto ::ProjectZ::InGame::GameObjects::ObjLink::UpdateClimbing2D() -> void {
    if ((this->_isClimbing || this->_tryClimbing))
    {
        (this->_body->CollisionTypes &= static_cast<::ProjectZ::InGame::Things::Values_CollisionTypes>(-65));
    }
    else
    {
        if (((this->CurrentState == ::ProjectZ::InGame::GameObjects::ObjLink_State::Jumping) || (this->CurrentState == ::ProjectZ::InGame::GameObjects::ObjLink_State::ChargeJumping)))
        {
            (this->_body->CollisionTypes |= ::ProjectZ::InGame::Things::Values_CollisionTypes::LadderTop);
        }
        else
        {
            (this->_body->CollisionTypes |= ::ProjectZ::InGame::Things::Values_CollisionTypes::LadderTop);
        }
    }
    if (this->_body->IsGrounded)
    {
        ::Microsoft::Xna::Framework::Vector2 bodyCenter = ::Microsoft::Xna::Framework::Vector2(this->EntityPosition->get_X(), this->EntityPosition->get_Y());
        ((bodyCenter).X = static_cast<float>(((static_cast<int32_t>(((bodyCenter).X / 16.0f)) * 16) + 8)));
        ::ProjectZ::Base::Box bodyBox = ::ProjectZ::Base::Box(((bodyCenter).X + this->_body->get_OffsetX()), ((bodyCenter).Y + this->_body->get_OffsetY()), 0.0f, this->_body->get_Width(), this->_body->get_Height(), this->_body->get_Depth());
        ::ProjectZ::Base::Box bodyBoxFloor = ::ProjectZ::Base::Box(((bodyCenter).X + this->_body->get_OffsetX()), (((bodyCenter).Y + this->_body->get_OffsetY()) + 1.0f), 0.0f, this->_body->get_Width(), this->_body->get_Height(), this->_body->get_Depth());
        ::ProjectZ::Base::Box cBox = ::ProjectZ::Base::Box::Empty;
        if (this->Map->Objects->Collision_Box_Box_CollisionTypes_CollisionTypes_i_i_BoxR(bodyBoxFloor, ::ProjectZ::Base::Box::Empty, this->_body->CollisionTypes, ::ProjectZ::InGame::Things::Values_CollisionTypes::MovingPlatform, 0, 0, cBox))
        {
            (this->_drownResetPosition = bodyCenter);
        }
    }
    if ((this->_isClimbing && ((this->_moveVector2D).Y > 0.0f)))
    {
        if ((this->EntityPosition->get_Y() == this->_lastClimbY))
        {
            ::ProjectZ::Base::Box groundCheckBox = ::ProjectZ::Base::Box((this->EntityPosition->get_X() + this->_body->get_OffsetX()), ((this->EntityPosition->get_Y() + this->_body->get_OffsetY()) + 1.0f), 0.0f, this->_body->get_Width(), this->_body->get_Height(), this->_body->get_Depth());
            ::ProjectZ::Base::Box refBox = ::ProjectZ::Base::Box::Empty;
            if (this->Map->Objects->Collision_Box_Box_CollisionTypes_i_i_BoxR(groundCheckBox, ::ProjectZ::Base::Box::Empty, ::ProjectZ::InGame::Things::Values_CollisionTypes::Normal, 0, 0, refBox))
            {
                (this->NoDropSound = true);
                (this->_isClimbing = false);
                (this->_tryClimbing = false);
                (this->_body->Velocity = ::Microsoft::Xna::Framework::Vector3::get_Zero());
                (this->_moveVector2D = ::Microsoft::Xna::Framework::Vector2::get_Zero());
                if ((this->CurrentState != ::ProjectZ::InGame::GameObjects::ObjLink_State::Carrying))
                {
                    (this->CurrentState = ::ProjectZ::InGame::GameObjects::ObjLink_State::Idle);
                }
                (this->Direction = 1);
            }
        }
    }
    if (this->_isClimbing)
    {
        (this->_lastClimbY = this->EntityPosition->get_Y());
    }
    (this->_wasClimbing = this->_isClimbing);
}

auto ::ProjectZ::InGame::GameObjects::ObjLink::UpdateSwimming2D() -> void {
    if ((((!this->_inWater) || (this->CurrentState == ::ProjectZ::InGame::GameObjects::ObjLink_State::Drowning)) || (this->CurrentState == ::ProjectZ::InGame::GameObjects::ObjLink_State::Drowned)))
    {
        return;
    }
    if (((this->Direction % 2) != 0))
    {
        (this->Direction = this->_swimDirection);
    }
    (this->_lastSwimDirection = this->_swimDirection);
    ::Microsoft::Xna::Framework::Vector2 moveVector = ::Microsoft::Xna::Framework::Vector2::get_Zero();
    if ((((!this->_isLocked) && (this->CurrentState != ::ProjectZ::InGame::GameObjects::ObjLink_State::Attacking)) && (this->CurrentState != ::ProjectZ::InGame::GameObjects::ObjLink_State::AttackSwimming)))
    {
        (moveVector = ::ProjectZ::InGame::Controls::ControlHandler::GetMoveVector2());
    }
    float moveVectorLength = (moveVector).Length();
    (moveVectorLength = ::System::Math::Clamp(moveVectorLength, 0.0f, this->MaxSwimSpeed2D));
    if ((moveVectorLength > 0.0f))
    {
        (moveVector).Normalize();
        (moveVector *= moveVectorLength);
        float distance = ((moveVector - this->_swimVelocity)).Length();
        float lerpPercentage = ::System::MathF::Min(1.0f, ((0.0225f * ::ProjectZ::Game1::TimeMultiplier) / distance));
        (this->_swimVelocity = ::Microsoft::Xna::Framework::Vector2::Lerp(this->_swimVelocity, moveVector, lerpPercentage));
        (this->_swimAnimationMult = ((moveVector).Length() / this->MaxSwimSpeed2D));
        (this->Direction = ::ProjectZ::InGame::GameObjects::Base::AnimationHelper::GetDirection(moveVector, 3.926991f));
        if (((moveVector).X != 0.0f))
        {
            (this->_swimDirection = (((moveVector).X < 0.0f) ? 0 : 2));
        }
    }
    else
    {
        float distance = (this->_swimVelocity).Length();
        float lerpPercentage = ::System::MathF::Min(1.0f, ((0.0225f / distance) * ::ProjectZ::Game1::TimeMultiplier));
        (this->_swimVelocity = ::Microsoft::Xna::Framework::Vector2::Lerp(this->_swimVelocity, ::Microsoft::Xna::Framework::Vector2::get_Zero(), lerpPercentage));
        (this->_swimAnimationMult = ::System::Math::Max(0.35f, ((this->_swimVelocity).Length() / this->MaxSwimSpeed2D)));
    }
    (this->_moveVector2D = this->_swimVelocity);
    ((this->_lastMoveVelocity).X = (this->_swimVelocity).X);
}

auto ::ProjectZ::InGame::GameObjects::ObjLink::UpdateDrowning2D() -> void {
    if ((this->CurrentState == ::ProjectZ::InGame::GameObjects::ObjLink_State::Drowning))
    {
        if ((this->Animation->get_CurrentFrameIndex() < 2))
        {
            (this->_body->Velocity = ::Microsoft::Xna::Framework::Vector3::get_Zero());
            this->EntityPosition->Set_Vector2(::Microsoft::Xna::Framework::Vector2(::System::MathF::Round(this->EntityPosition->get_X()), ::System::MathF::Round(this->EntityPosition->get_Y())));
        }
        if ((this->Animation->get_CurrentFrameIndex() == 2))
        {
            this->set_IsVisible(false);
            (this->CurrentState = ::ProjectZ::InGame::GameObjects::ObjLink_State::Drowned);
            (this->_drownResetCounter = 500.0f);
        }
    }
    else
    {
        if ((this->CurrentState == ::ProjectZ::InGame::GameObjects::ObjLink_State::Drowned))
        {
            (this->_body->Velocity = ::Microsoft::Xna::Framework::Vector3::get_Zero());
            (this->_drownResetCounter -= ::ProjectZ::Game1::DeltaTime);
            if ((this->_drownResetCounter <= 0.0f))
            {
                (this->CurrentState = ::ProjectZ::InGame::GameObjects::ObjLink_State::Idle);
                (this->CanWalk = true);
                this->set_IsVisible(true);
                (this->_hitCount = static_cast<double>(::ProjectZ::InGame::GameObjects::ObjLink::CooldownTime));
                if (this->_drownedInLava)
                {
                    if ((!::ProjectZ::InGame::Things::GameSettings::ChInvincibility))
                    {
                        (::ProjectZ::Game1::GameManager->CurrentHealth -= static_cast<int32_t>(::System::MathF::Ceiling((2.0f * (static_cast<float>(::ProjectZ::InGame::Things::GameSettings::DamageFactor) * 0.25f)))));
                    }
                    (this->_drownedInLava = false);
                }
                (this->_body->CurrentFieldState = ::ProjectZ::InGame::Map::MapStates_FieldStates::None);
                this->EntityPosition->Set_Vector2(this->_drownResetPosition);
            }
        }
    }
}

auto ::ProjectZ::InGame::GameObjects::ObjLink::Update2DSwimming() -> void {
    this->UpdateWaterLava();
}

auto ::ProjectZ::InGame::GameObjects::ObjLink::UpdateWaterLava() -> void {
    bool inLava = ((this->_body->CurrentFieldState & ::ProjectZ::InGame::Map::MapStates_FieldStates::Lava) != static_cast<::ProjectZ::InGame::Map::MapStates_FieldStates>(0));
    (this->_inWater = (((this->_body->CurrentFieldState & ::ProjectZ::InGame::Map::MapStates_FieldStates::DeepWater) != static_cast<::ProjectZ::InGame::Map::MapStates_FieldStates>(0)) || inLava));
    if (this->_init)
    {
        (this->_wasInWater = this->_inWater);
    }
    if ((this->_body->IsGrounded || this->_isClimbing))
    {
        (this->_playedJumpAnimation = false);
    }
    if (this->_inWater)
    {
        if ((!this->_wasInWater))
        {
            (this->_swimDirection = this->Direction);
            if (((this->_swimDirection % 2) != 0))
            {
                (this->_swimDirection = 0);
            }
        }
        if ((this->HasFlippers && (!inLava)))
        {
            if ((!this->_wasInWater))
            {
                ((this->_swimVelocity).X = ((this->_body->VelocityTarget).X * 0.35f));
                ((this->_swimVelocity).Y = (this->_isClimbing ? ((this->_body->VelocityTarget).Y * 0.35f) : (this->_body->Velocity).Y));
                (this->_body->Velocity = ::Microsoft::Xna::Framework::Vector3::get_Zero());
            }
            if (((this->CurrentState == ::ProjectZ::InGame::GameObjects::ObjLink_State::Attacking) || (this->CurrentState == ::ProjectZ::InGame::GameObjects::ObjLink_State::AttackSwimming)))
            {
                (this->CurrentState = ::ProjectZ::InGame::GameObjects::ObjLink_State::AttackSwimming);
            }
            else
            {
                if (((this->CurrentState == ::ProjectZ::InGame::GameObjects::ObjLink_State::Charging) || (this->CurrentState == ::ProjectZ::InGame::GameObjects::ObjLink_State::ChargeSwimming)))
                {
                    (this->CurrentState = ::ProjectZ::InGame::GameObjects::ObjLink_State::ChargeSwimming);
                }
                else
                {
                    if ((this->CurrentState == ::ProjectZ::InGame::GameObjects::ObjLink_State::Hookshot))
                    {
                        (this->CurrentState = ::ProjectZ::InGame::GameObjects::ObjLink_State::Hookshot);
                    }
                    else
                    {
                        if ((((((((((this->CurrentState != ::ProjectZ::InGame::GameObjects::ObjLink_State::AttackBlocking) && (this->CurrentState != ::ProjectZ::InGame::GameObjects::ObjLink_State::PickingUp)) && (this->CurrentState != ::ProjectZ::InGame::GameObjects::ObjLink_State::Hookshot)) && (this->CurrentState != ::ProjectZ::InGame::GameObjects::ObjLink_State::Bombing)) && (this->CurrentState != ::ProjectZ::InGame::GameObjects::ObjLink_State::Powdering)) && (this->CurrentState != ::ProjectZ::InGame::GameObjects::ObjLink_State::MagicRod)) && (this->CurrentState != ::ProjectZ::InGame::GameObjects::ObjLink_State::Dying)) && (this->CurrentState != ::ProjectZ::InGame::GameObjects::ObjLink_State::PreCarrying)) && (this->CurrentState != ::ProjectZ::InGame::GameObjects::ObjLink_State::ShowToadstool)))
                        {
                            (this->CurrentState = ::ProjectZ::InGame::GameObjects::ObjLink_State::Swimming);
                        }
                    }
                }
            }
            (this->_isClimbing = false);
        }
        else
        {
            if (((this->CurrentState != ::ProjectZ::InGame::GameObjects::ObjLink_State::Drowning) && (this->CurrentState != ::ProjectZ::InGame::GameObjects::ObjLink_State::Drowned)))
            {
                (this->_body->Velocity = ::Microsoft::Xna::Framework::Vector3::get_Zero());
                ((this->_body->Velocity).X = ((this->_lastMoveVelocity).X * 0.25f));
                if ((this->CurrentState != ::ProjectZ::InGame::GameObjects::ObjLink_State::Dying))
                {
                    ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(2847), true, 1.0f, 0.0f, false, 0.0f);
                    (this->CurrentState = ::ProjectZ::InGame::GameObjects::ObjLink_State::Drowning);
                    (this->_isClimbing = false);
                    (this->_hitCount = static_cast<double>((inLava ? ::ProjectZ::InGame::GameObjects::ObjLink::CooldownTime : 0)));
                    (this->_drownedInLava = inLava);
                }
            }
        }
    }
    else
    {
        if ((((this->CurrentState == ::ProjectZ::InGame::GameObjects::ObjLink_State::Swimming) || (this->CurrentState == ::ProjectZ::InGame::GameObjects::ObjLink_State::AttackSwimming)) || (this->CurrentState == ::ProjectZ::InGame::GameObjects::ObjLink_State::ChargeSwimming)))
        {
            (this->Direction = this->_swimDirection);
            ((this->_lastMoveVelocity).X = (this->_body->VelocityTarget).X);
            if (((this->_swimVelocity).Y < ((-this->MaxSwimSpeed2D) + ::ProjectZ::InGame::Things::GameSettings::MoveSpeedAdded)))
            {
                (this->CurrentState = ::ProjectZ::InGame::GameObjects::ObjLink_State::Idle);
                this->Jump2D(false);
            }
            else
            {
                (this->CurrentState = ::ProjectZ::InGame::GameObjects::ObjLink_State::Jumping);
                ((this->_body->Velocity).Y = -0.75f);
                (this->_playedJumpAnimation = true);
                (this->_waterJump = true);
            }
        }
    }
    (this->_body->IgnoresZ = (this->_inWater || this->_hookshotPull));
    (this->_wasInWater = this->_inWater);
    (this->_init = false);
}

auto ::ProjectZ::InGame::GameObjects::ObjLink::Jump2D(bool PlaySound) -> void {
    if (this->IsSwimmingState())
    {
        if (this->feather_swimming2d)
        {
            float swimJumpForce = 1.185f;
            ::Microsoft::Xna::Framework::Vector2 aim = ::ProjectZ::InGame::Controls::ControlHandler::GetMoveVector2();
            if ((aim != ::Microsoft::Xna::Framework::Vector2::get_Zero()))
            {
                (aim).Normalize();
                (this->_swimVelocity = (aim * 1.185f));
                ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(1604), true, 1.0f, 0.0f, false, 0.0f);
                (PlaySound = false);
            }
            else
            {
                ((this->_swimVelocity).Y = -1.185f);
                ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(1604), true, 1.0f, 0.0f, false, 0.0f);
            }
        }
        else
        {
            ((this->_swimVelocity).Y = -1.185f);
            ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(2868), true, 1.0f, 0.0f, false, 0.0f);
        }
    }
    if (((this->CurrentState == ::ProjectZ::InGame::GameObjects::ObjLink_State::Carrying) || (((((this->CurrentState != ::ProjectZ::InGame::GameObjects::ObjLink_State::Idle) && (this->CurrentState != ::ProjectZ::InGame::GameObjects::ObjLink_State::Attacking)) && (this->CurrentState != ::ProjectZ::InGame::GameObjects::ObjLink_State::AttackBlocking)) && (this->CurrentState != ::ProjectZ::InGame::GameObjects::ObjLink_State::Charging)) && (this->CurrentState != ::ProjectZ::InGame::GameObjects::ObjLink_State::ChargeBlocking))))
    {
        return;
    }
    if ((((!this->_body->IsGrounded) && (!this->_wasInWater)) && (!this->_isClimbing)))
    {
        return;
    }
    if (this->_isClimbing)
    {
        if ((::System::Math::Abs((this->_moveVector2D).X) > ::System::Math::Abs((this->_moveVector2D).Y)))
        {
            (this->Direction = (((this->_moveVector2D).X < 0.0f) ? 0 : 2));
        }
        else
        {
            (this->Direction = 1);
        }
    }
    if (PlaySound)
    {
        ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(2868), true, 1.0f, 0.0f, false, 0.0f);
    }
    (this->_jumpStartTime = ::ProjectZ::Game1::TotalGameTime);
    ((this->_body->Velocity).Y = (this->_isClimbing ? -1.5f : (this->_isWalking ? -2.1f : -1.95f)));
    (this->_body->IsGrounded = false);
    (this->JumpedFromGround2D = true);
    (this->_moveVector2D = ::Microsoft::Xna::Framework::Vector2::get_Zero());
    (this->_isClimbing = false);
    (this->_waterJump = false);
    (this->_bootsRunJump = (this->_bootsRunning || this->_bootsWasRunning));
    if (((((this->CurrentState != ::ProjectZ::InGame::GameObjects::ObjLink_State::Attacking) && (this->CurrentState != ::ProjectZ::InGame::GameObjects::ObjLink_State::AttackBlocking)) && (this->CurrentState != ::ProjectZ::InGame::GameObjects::ObjLink_State::Charging)) && (this->CurrentState != ::ProjectZ::InGame::GameObjects::ObjLink_State::ChargeBlocking)))
    {
        (this->_playedJumpAnimation = false);
        if ((this->CurrentState == ::ProjectZ::InGame::GameObjects::ObjLink_State::Attacking))
        {
            (this->CurrentState = ::ProjectZ::InGame::GameObjects::ObjLink_State::AttackJumping);
        }
        else
        {
            (this->CurrentState = ::ProjectZ::InGame::GameObjects::ObjLink_State::Jumping);
        }
    }
    else
    {
        (this->_playedJumpAnimation = true);
    }
    (this->_jump2DHeld = true);
    if ((this->CurrentState == ::ProjectZ::InGame::GameObjects::ObjLink_State::Attacking))
    {
        (this->CurrentState = ::ProjectZ::InGame::GameObjects::ObjLink_State::AttackJumping);
    }
    if ((this->CurrentState == ::ProjectZ::InGame::GameObjects::ObjLink_State::Charging))
    {
        (this->CurrentState = ::ProjectZ::InGame::GameObjects::ObjLink_State::ChargeJumping);
    }
}

auto ::ProjectZ::InGame::GameObjects::ObjLink::UpdateJump2D() -> void {
    if (((!this->_jump2DHold) && this->_jump2DHeld))
    {
        float threshold = -1.0f;
        float setY = -0.5f;
        {
            int32_t i = 0;
            for (; (i < 3); (i++))
            {
                if (((this->_body->Velocity).Y > threshold))
                {
                    ((this->_body->Velocity).Y = setY);
                    (this->_jump2DHeld = false);
                    break;
                }
                (threshold -= 0.15f);
                (setY += 0.15f);
            }
        }
    }
    if ((static_cast<double>((this->_body->Velocity).Y) >= -0.5))
    {
        (this->_jump2DHeld = false);
    }
    if ((this->CurrentState == ::ProjectZ::InGame::GameObjects::ObjLink_State::BootKnockback))
    {
        if (((!this->_bootsButtonHeld) && this->_bootKnockbackHeld))
        {
            float threshold = -1.0f;
            float setY = -0.5f;
            {
                int32_t i = 0;
                for (; (i < 3); (i++))
                {
                    if (((this->_body->Velocity).Y > threshold))
                    {
                        ((this->_body->Velocity).Y = setY);
                        (this->_bootKnockbackHeld = false);
                        break;
                    }
                    (threshold -= 0.1f);
                    (setY += 0.1f);
                }
            }
        }
        if (((this->_body->Velocity).Y >= -0.5f))
        {
            (this->_bootKnockbackHeld = false);
        }
    }
    ::ProjectZ::InGame::GameObjects::ObjLink_State initState = this->CurrentState;
    if ((((((!this->_body->IsGrounded) && (!this->_isClimbing)) && (!this->_bootsRunning)) && ((this->CurrentState == ::ProjectZ::InGame::GameObjects::ObjLink_State::Idle) || (this->CurrentState == ::ProjectZ::InGame::GameObjects::ObjLink_State::Blocking))) && ((!this->_tryClimbing) || (!this->_ladderCollision))))
    {
        if ((this->CurrentState == ::ProjectZ::InGame::GameObjects::ObjLink_State::Charging))
        {
            (this->CurrentState = ::ProjectZ::InGame::GameObjects::ObjLink_State::ChargeJumping);
        }
        else
        {
            (this->CurrentState = ::ProjectZ::InGame::GameObjects::ObjLink_State::Jumping);
        }
        (this->_waterJump = false);
        if (((this->_body->LastAdditionalMovementVT).X != 0.0f))
        {
            (this->Direction = (((this->_body->LastAdditionalMovementVT).X < 0.0f) ? 0 : 2));
        }
        if (this->_wasClimbing)
        {
            if ((::ProjectZ::InGame::GameObjects::Base::Systems::SystemBody::MoveBody(this->_body, ::Microsoft::Xna::Framework::Vector2(0.0f, 2.0f), (this->_body->CollisionTypes | ::ProjectZ::InGame::Things::Values_CollisionTypes::LadderTop), false, false, true) == ::ProjectZ::InGame::Things::Values_BodyCollision::None))
            {
                ::ProjectZ::InGame::GameObjects::Base::Systems::SystemBody::MoveBody(this->_body, ::Microsoft::Xna::Framework::Vector2(0.0f, -2.0f), (this->_body->CollisionTypes | ::ProjectZ::InGame::Things::Values_CollisionTypes::LadderTop), false, false, true);
                if ((::System::Math::Abs((this->_moveVector2D).X) >= ::System::Math::Abs((this->_moveVector2D).Y)))
                {
                    (this->Direction = (((this->_moveVector2D).X < 0.0f) ? 0 : 2));
                }
                else
                {
                    (this->Direction = 1);
                }
            }
            else
            {
                (this->_body->IsGrounded = true);
                ((this->_body->Velocity).Y = -0.5f);
                (this->CurrentState = initState);
            }
        }
    }
}

// ---- ObjZZZSpawner.cs
auto ::ProjectZ::InGame::GameObjects::Things::ObjZZZSpawner::__ctor_0() -> ::ProjectZ::InGame::GameObjects::Things::ObjZZZSpawner* {
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_s(__S(1680));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjZZZSpawner::__ctor_Map_i_i(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY) -> ::ProjectZ::InGame::GameObjects::Things::ObjZZZSpawner* {
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>(posX), static_cast<float>(posY), 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(0, 0, 16, 16));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent>())->__ctor_UpdateTemplate(([&]() { auto __t1 = this; return ::System::Delegate<void()>::Method((intptr_t)1694, __t1, [__t1]() -> void { __t1->Update(); }); }()))));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjZZZSpawner::Update() -> void {
    (this->_spawnCounter -= ::ProjectZ::Game1::DeltaTime);
    if ((this->_spawnCounter < 0.0f))
    {
        (this->_spawnCounter += 600.0f);
        ::ProjectZ::InGame::GameObjects::Things::ObjZZZ* objZzz = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Things::ObjZZZ>())->__ctor(this->Map, ::Microsoft::Xna::Framework::Vector2((this->EntityPosition->get_X() + 8.0f), (this->EntityPosition->get_Y() + 8.0f)), ::Microsoft::Xna::Framework::Vector2(1.0f, -1.0f));
        this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(objZzz));
    }
}

// ---- HdTexture.cs
auto ::ProjectZ::InGame::Graphics::HdTexture::SetTexelWidth(::Microsoft::Xna::Framework::Graphics::Texture2D* texture, float value) -> void {
}

auto ::ProjectZ::InGame::Graphics::HdTexture::SetTexelHeight(::Microsoft::Xna::Framework::Graphics::Texture2D* texture, float value) -> void {
}

auto ::ProjectZ::InGame::Graphics::HdTexture::GetScale(::Microsoft::Xna::Framework::Graphics::Texture2D* texture) -> int32_t {
    if ((static_cast<::System::Object*>(texture) == static_cast<::System::Object*>(nullptr)))
    {
        return 1;
    }
    ::ProjectZ::InGame::Graphics::HdTexture_ScaleBox* box{};
    return (::ProjectZ::InGame::Graphics::HdTexture::_scales->TryGetValue(texture, box) ? box->Value : 1);
}

auto ::ProjectZ::InGame::Graphics::HdTexture::LogicalWidth(::Microsoft::Xna::Framework::Graphics::Texture2D* texture) -> int32_t {
    return (texture->get_Width() / ::ProjectZ::InGame::Graphics::HdTexture::GetScale(texture));
}

auto ::ProjectZ::InGame::Graphics::HdTexture::LogicalHeight(::Microsoft::Xna::Framework::Graphics::Texture2D* texture) -> int32_t {
    return (texture->get_Height() / ::ProjectZ::InGame::Graphics::HdTexture::GetScale(texture));
}

auto ::ProjectZ::InGame::Graphics::HdTexture::InferScale(::Microsoft::Xna::Framework::Graphics::Texture2D* texture, ::Microsoft::Xna::Framework::Graphics::Texture2D* reference, ::System::String* debugName) -> void {
    if ((((static_cast<::System::Object*>(texture) == static_cast<::System::Object*>(nullptr)) || (static_cast<::System::Object*>(reference) == static_cast<::System::Object*>(nullptr))) || (::ProjectZ::InGame::Graphics::HdTexture::GetScale(texture) != 1)))
    {
        return;
    }
    int32_t baseWidth = ::ProjectZ::InGame::Graphics::HdTexture::LogicalWidth(reference);
    int32_t baseHeight = ::ProjectZ::InGame::Graphics::HdTexture::LogicalHeight(reference);
    if (((baseWidth <= 0) || (baseHeight <= 0)))
    {
        return;
    }
    if ((((texture->get_Width() % baseWidth) != 0) || ((texture->get_Height() % baseHeight) != 0)))
    {
        return;
    }
    int32_t scaleX = (texture->get_Width() / baseWidth);
    int32_t scaleY = (texture->get_Height() / baseHeight);
    if ((scaleX != scaleY))
    {
        ::System::Diagnostics::Debug::WriteLine(::System::String::Concat({__S(2910), debugName, __S(2911), ::System::ToStr(scaleX), __S(1359), ::System::ToStr(scaleY), __S(2912)}));
        return;
    }
    if ((scaleX > 1))
    {
        ::ProjectZ::InGame::Graphics::HdTexture::SetScale(texture, scaleX, debugName);
    }
}

auto ::ProjectZ::InGame::Graphics::HdTexture::SetScale(::Microsoft::Xna::Framework::Graphics::Texture2D* texture, int32_t scale, ::System::String* debugName) -> void {
    if ((static_cast<::System::Object*>(texture) == static_cast<::System::Object*>(nullptr)))
    {
        return;
    }
    if ((scale < 1))
    {
        (scale = 1);
    }
    if ((((texture->get_Width() % scale) != 0) || ((texture->get_Height() % scale) != 0)))
    {
        ::System::Diagnostics::Debug::WriteLine(::System::String::Concat({__S(2910), debugName, __S(61), ::System::ToStr(texture->get_Width()), __S(1359), ::System::ToStr(texture->get_Height()), __S(2913), ::System::ToStr(scale), __S(2914)}));
        (scale = 1);
    }
    if ((!::ProjectZ::InGame::Graphics::HdTexture::_supported))
    {
        if ((scale > 1))
        {
            ::System::Diagnostics::Debug::WriteLine(::System::String::Concat({__S(2910), debugName, __S(2915)}));
        }
        return;
    }
    {
        try
        {
            ::ProjectZ::InGame::Graphics::HdTexture::SetTexelWidth(texture, (static_cast<float>(scale) / static_cast<float>(texture->get_Width())));
            ::ProjectZ::InGame::Graphics::HdTexture::SetTexelHeight(texture, (static_cast<float>(scale) / static_cast<float>(texture->get_Height())));
        }
        catch (::System::MissingMemberException* ex)
        {
            {
                (::ProjectZ::InGame::Graphics::HdTexture::_supported = false);
                ::System::Diagnostics::Debug::WriteLine(::System::String::Concat({__S(2916), ex->get_Message()}));
                return;
            }
        }
    }
    ([&]() { auto __t1 = ::ProjectZ::InGame::Graphics::HdTexture::_scales; auto __t2 = texture; auto __t3 = ([&]() -> ::ProjectZ::InGame::Graphics::HdTexture_ScaleBox* { auto __t4 = (::System::gc_alloc<::ProjectZ::InGame::Graphics::HdTexture_ScaleBox>())->__ctor(); (__t4->Value = scale); return __t4; }()); __t1->AddOrUpdate(__t2, __t3); }());
    if ((scale > 1))
    {
        ::System::Diagnostics::Debug::WriteLine(::System::String::Concat({__S(2910), debugName, __S(2917), ::System::ToStr(scale), __S(2918), ::System::ToStr(texture->get_Width()), __S(1359), ::System::ToStr(texture->get_Height()), __S(2919), ::System::ToStr(::ProjectZ::InGame::Graphics::HdTexture::LogicalWidth(texture)), __S(1359), ::System::ToStr(::ProjectZ::InGame::Graphics::HdTexture::LogicalHeight(texture)), __S(2920)}));
    }
}

// ---- InterfaceImage.cs
auto ::ProjectZ::InGame::Interface::InterfaceImage::__ctor_DictAtlasEntry_Point(::ProjectZ::InGame::Graphics::DictAtlasEntry* sprite, ::Microsoft::Xna::Framework::Point margin) -> ::ProjectZ::InGame::Interface::InterfaceImage* {
    this->ImageColor = ::Microsoft::Xna::Framework::Color::get_White();
    this->::ProjectZ::InGame::Interface::InterfaceElement::__ctor();
    (this->_sprImage = sprite->Texture);
    (this->SourceRectangle = sprite->ScaledRectangle);
    (this->Size = ::Microsoft::Xna::Framework::Point((sprite->SourceRectangle).Width, (sprite->SourceRectangle).Height));
    (this->Margin = margin);
    return this;
}

auto ::ProjectZ::InGame::Interface::InterfaceImage::__ctor_Texture2D_Rectangle_Point_Point(::Microsoft::Xna::Framework::Graphics::Texture2D* sprImage, ::Microsoft::Xna::Framework::Rectangle rectangle, ::Microsoft::Xna::Framework::Point size, ::Microsoft::Xna::Framework::Point margin) -> ::ProjectZ::InGame::Interface::InterfaceImage* {
    this->ImageColor = ::Microsoft::Xna::Framework::Color::get_White();
    this->::ProjectZ::InGame::Interface::InterfaceElement::__ctor();
    (this->_sprImage = sprImage);
    (this->SourceRectangle = rectangle);
    if ((size == ::Microsoft::Xna::Framework::Point::get_Zero()))
    {
        (this->Size = ::Microsoft::Xna::Framework::Point((this->SourceRectangle).Width, (this->SourceRectangle).Height));
    }
    else
    {
        (this->Size = size);
    }
    (this->Margin = margin);
    if ((size != ::Microsoft::Xna::Framework::Point::get_Zero()))
    {
        (this->_drawOffset = ::Microsoft::Xna::Framework::Vector2(static_cast<float>((((this->Size).X / 2) - ((this->SourceRectangle).Width / 2))), static_cast<float>((((this->Size).Y / 2) - ((this->SourceRectangle).Height / 2)))));
    }
    return this;
}

auto ::ProjectZ::InGame::Interface::InterfaceImage::UpdateSprite(::ProjectZ::InGame::Graphics::DictAtlasEntry* sprite) -> void {
    (this->_sprImage = sprite->Texture);
    (this->SourceRectangle = sprite->ScaledRectangle);
}

auto ::ProjectZ::InGame::Interface::InterfaceImage::Draw(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch, ::Microsoft::Xna::Framework::Vector2 drawPosition, float scale, float transparency) -> void {
    this->::ProjectZ::InGame::Interface::InterfaceElement::Draw(spriteBatch, drawPosition, scale, transparency);
    if (((!this->get_Visible()) || this->get_Hidden()))
    {
        return;
    }
    spriteBatch->Draw(this->_sprImage, ::Microsoft::Xna::Framework::Rectangle(static_cast<int32_t>((((drawPosition).X + ((this->_drawOffset).X * scale)) + ((this->Offset).X * scale))), static_cast<int32_t>((((drawPosition).Y + ((this->_drawOffset).Y * scale)) + ((this->Offset).Y * scale))), static_cast<int32_t>((static_cast<float>((this->SourceRectangle).Width) * scale)), static_cast<int32_t>((static_cast<float>((this->SourceRectangle).Height) * scale))), ::System::Nullable<::Microsoft::Xna::Framework::Rectangle>((::Microsoft::Xna::Framework::Rectangle)(this->SourceRectangle)), (this->ImageColor * transparency), 0.0f, this->Origin, this->Effects, 0.0f);
}

// ---- InterfaceToggle.cs
auto ::ProjectZ::InGame::Interface::InterfaceToggle::__ctor_0() -> ::ProjectZ::InGame::Interface::InterfaceToggle* {
    this->custom_toggle_color_red = 40;
    this->custom_toggle_color_grn = 64;
    this->custom_toggle_color_blu = 128;
    this->custom_toggle_select_red = 90;
    this->custom_toggle_select_grn = 110;
    this->custom_toggle_select_blu = 170;
    this->custom_toggle_color_disabled_red = 100;
    this->custom_toggle_color_disabled_grn = 100;
    this->custom_toggle_color_disabled_blu = 100;
    this->custom_toggle_select_disabled_red = 150;
    this->custom_toggle_select_disabled_grn = 150;
    this->custom_toggle_select_disabled_blu = 150;
    this->custom_toggle_on_red = 40;
    this->custom_toggle_on_grn = 64;
    this->custom_toggle_on_blu = 128;
    this->custom_toggle_on_bg_red = 90;
    this->custom_toggle_on_bg_grn = 110;
    this->custom_toggle_on_bg_blu = 170;
    this->custom_toggle_off_red = 79;
    this->custom_toggle_off_grn = 79;
    this->custom_toggle_off_blu = 79;
    this->custom_toggle_off_bg_red = 188;
    this->custom_toggle_off_bg_grn = 188;
    this->custom_toggle_off_bg_blu = 188;
    this->::ProjectZ::InGame::Interface::InterfaceElement::__ctor();
    ::System::String* modFile = ::System::IO::Path::Combine(::ProjectZ::InGame::Things::Values::get_PathLAHDMods(), __S(3111));
    ::ProjectZ::InGame::Things::ModFile::Parse(modFile, static_cast<::System::Object*>(this));
    (this->Color = ::Microsoft::Xna::Framework::Color(this->custom_toggle_color_red, this->custom_toggle_color_grn, this->custom_toggle_color_blu));
    (this->SelectionColor = ::Microsoft::Xna::Framework::Color(this->custom_toggle_select_red, this->custom_toggle_select_grn, this->custom_toggle_select_blu));
    (this->ColorToggled = ::Microsoft::Xna::Framework::Color(this->custom_toggle_on_red, this->custom_toggle_on_grn, this->custom_toggle_on_blu));
    (this->ColorToggledBackground = ::Microsoft::Xna::Framework::Color(this->custom_toggle_on_bg_red, this->custom_toggle_on_bg_grn, this->custom_toggle_on_bg_blu));
    (this->ColorNotToggled = ::Microsoft::Xna::Framework::Color(this->custom_toggle_off_red, this->custom_toggle_off_grn, this->custom_toggle_off_blu));
    (this->ColorNotToggledBackground = ::Microsoft::Xna::Framework::Color(this->custom_toggle_off_bg_red, this->custom_toggle_off_bg_grn, this->custom_toggle_off_bg_blu));
    (this->Backup_ColorToggled = this->ColorToggled);
    (this->Backup_ColorToggledBackground = this->ColorToggledBackground);
    (this->Backup_ColorToggled_Disabled = ::Microsoft::Xna::Framework::Color(this->custom_toggle_color_disabled_red, this->custom_toggle_color_disabled_grn, this->custom_toggle_color_disabled_blu));
    (this->Backup_ColorToggledBackground_Disabled = ::Microsoft::Xna::Framework::Color(this->custom_toggle_select_disabled_red, this->custom_toggle_select_disabled_grn, this->custom_toggle_select_disabled_blu));
    return this;
}

auto ::ProjectZ::InGame::Interface::InterfaceToggle::__ctor_Point_Point_b_BFunction(::Microsoft::Xna::Framework::Point size, ::Microsoft::Xna::Framework::Point margin, bool startState, ::System::Delegate<void(bool)>* clickFunction) -> ::ProjectZ::InGame::Interface::InterfaceToggle* {
    this->::ProjectZ::InGame::Interface::InterfaceToggle::__ctor_0();
    (this->Size = size);
    (this->Margin = margin);
    (this->_toggleState = startState);
    (this->ClickFunction = clickFunction);
    (this->_toggleBackgroundRectangle = ::Microsoft::Xna::Framework::Rectangle(0, 0, (size).X, (size).Y));
    (this->_toggleRectangle = ::Microsoft::Xna::Framework::Rectangle(2, 2, ((size).Y - 4), ((size).Y - 4)));
    (this->_toggleAnimationState = static_cast<float>((this->_toggleState ? 1 : 0)));
    return this;
}

auto ::ProjectZ::InGame::Interface::InterfaceToggle::GetToggleButton(::Microsoft::Xna::Framework::Point size, ::Microsoft::Xna::Framework::Point margin, ::System::String* textKey, bool startState, ::System::Delegate<void(bool)>* clickFunction, ::System::Nullable<::Microsoft::Xna::Framework::Color> customColor, ::System::Nullable<::Microsoft::Xna::Framework::Color> customSelectionColor) -> ::ProjectZ::InGame::Interface::InterfaceListLayout* {
    ::ProjectZ::InGame::Interface::InterfaceListLayout* toggleLayout = ([&]() -> ::ProjectZ::InGame::Interface::InterfaceListLayout* { auto __t1 = (::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceListLayout>())->__ctor(); (__t1->Size = size); (__t1->Margin = margin); (__t1->HorizontalMode = true); (__t1->Selectable = true); return __t1; }());
    ::Microsoft::Xna::Framework::Point toggleSize = ::Microsoft::Xna::Framework::Point(static_cast<int32_t>((static_cast<float>((size).Y) * 1.75f)), ((size).Y - 2));
    ::Microsoft::Xna::Framework::Point buttonSize = ::Microsoft::Xna::Framework::Point((((size).X - (toggleSize).X) - 4), (size).Y);
    auto toggle = ::System::gc_new<::System::Cell<::ProjectZ::InGame::Interface::InterfaceToggle*>>((::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceToggle>())->__ctor_Point_Point_b_BFunction(toggleSize, ::Microsoft::Xna::Framework::Point(2, 0), startState, clickFunction));
    if ((customColor).HasValue)
    {
        (toggle->v->Color = (customColor).get_Value());
        (toggle->v->SelectionColor = ([&]() -> ::Microsoft::Xna::Framework::Color { auto __t2 = customSelectionColor; return __t2.HasValue ? (::Microsoft::Xna::Framework::Color)__t2.Value : (customColor).get_Value(); }()));
    }
    ::ProjectZ::InGame::Interface::InterfaceButton* button = (::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceButton>())->__ctor_Point_Point_s_BFunction(buttonSize, ::Microsoft::Xna::Framework::Point(2, 0), textKey, ::System::Delegate<void(::ProjectZ::InGame::Interface::InterfaceElement*)>::New({toggle}, [=](::ProjectZ::InGame::Interface::InterfaceElement* buttonElement) -> void
        {
            toggle->v->Toggle();
            return;
        }));
    if ((customColor).HasValue)
    {
        (button->Color = toggle->v->Color);
        (button->SelectionColor = toggle->v->SelectionColor);
    }
    toggleLayout->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(button));
    toggleLayout->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(toggle->v));
    return toggleLayout;
}

auto ::ProjectZ::InGame::Interface::InterfaceToggle::PressedButton(::ProjectZ::InGame::Controls::CButtons pressedButton) -> ::ProjectZ::InGame::Interface::InterfaceElement_InputEventReturn {
    if ((!::ProjectZ::InGame::Controls::ControlHandler::ButtonPressed(::ProjectZ::InGame::Controls::ControlHandler::ConfirmButton, false)))
    {
        return ::ProjectZ::InGame::Interface::InterfaceElement_InputEventReturn::Nothing;
    }
    this->Toggle();
    return ((this->ClickFunction != static_cast<::System::Delegate<void(bool)>*>(nullptr)) ? ::ProjectZ::InGame::Interface::InterfaceElement_InputEventReturn::Something : ::ProjectZ::InGame::Interface::InterfaceElement_InputEventReturn::Nothing);
}

auto ::ProjectZ::InGame::Interface::InterfaceToggle::SetValue(bool state) -> void {
    (this->_toggleState = state);
    (this->_toggleAnimationCounter = 0.0f);
    (this->_toggleAnimationState = static_cast<float>((state ? 1 : 0)));
}

auto ::ProjectZ::InGame::Interface::InterfaceToggle::Toggle() -> void {
    (this->_toggleState = (!this->_toggleState));
    (this->_toggleAnimationCounter = 100.0f);
    { auto __t1 = this->ClickFunction; if (__t1 != nullptr) { __t1->Invoke(this->_toggleState); } };
}

auto ::ProjectZ::InGame::Interface::InterfaceToggle::Update() -> void {
    this->::ProjectZ::InGame::Interface::InterfaceElement::Update();
    (this->_toggleAnimationCounter -= ::ProjectZ::Game1::DeltaTime);
    if ((this->_toggleAnimationCounter <= 0.0f))
    {
        (this->_toggleAnimationCounter = 0.0f);
    }
    float percentage = static_cast<float>(::System::Math::Sin(((static_cast<double>((1.0f - (this->_toggleAnimationCounter / 100.0f))) * 3.141592653589793) / 2.0)));
    (this->_toggleAnimationState = (this->_toggleState ? percentage : (1.0f - percentage)));
}

auto ::ProjectZ::InGame::Interface::InterfaceToggle::Draw(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch, ::Microsoft::Xna::Framework::Vector2 drawPosition, float scale, float transparency) -> void {
    ::ProjectZ::InGame::Graphics::Resources::RoundedCornerEffect->get_Parameters()->get_Item(__S(13))->SetValue(::ProjectZ::Game1::UiPageManager->get_MenuScale());
    spriteBatch->End();
    spriteBatch->Begin(static_cast<::Microsoft::Xna::Framework::Graphics::SpriteSortMode>(1), static_cast<::Microsoft::Xna::Framework::Graphics::BlendState*>(nullptr), static_cast<::Microsoft::Xna::Framework::Graphics::SamplerState*>(nullptr), static_cast<::Microsoft::Xna::Framework::Graphics::DepthStencilState*>(nullptr), ::ProjectZ::InGame::Interface::InterfaceElement::ActiveRasterizer, ::ProjectZ::InGame::Graphics::Resources::RoundedCornerEffect, ::System::Nullable<::Microsoft::Xna::Framework::Matrix>((::Microsoft::Xna::Framework::Matrix)(::ProjectZ::Game1::get_GetMatrix())));
    ::ProjectZ::InGame::Graphics::Resources::RoundedCornerEffect->get_Parameters()->get_Item(__S(14))->SetValue(4.0f);
    ::ProjectZ::InGame::Graphics::Resources::RoundedCornerEffect->get_Parameters()->get_Item(__S(11))->SetValue((this->_toggleBackgroundRectangle).Width);
    ::ProjectZ::InGame::Graphics::Resources::RoundedCornerEffect->get_Parameters()->get_Item(__S(12))->SetValue((this->_toggleBackgroundRectangle).Height);
    spriteBatch->Draw(::ProjectZ::InGame::Graphics::Resources::SprWhite, ::Microsoft::Xna::Framework::Rectangle(static_cast<int32_t>(((drawPosition).X + (static_cast<float>((this->_toggleBackgroundRectangle).X) * scale))), static_cast<int32_t>(((drawPosition).Y + (static_cast<float>((this->_toggleBackgroundRectangle).Y) * scale))), static_cast<int32_t>((static_cast<float>((this->_toggleBackgroundRectangle).Width) * scale)), static_cast<int32_t>((static_cast<float>((this->_toggleBackgroundRectangle).Height) * scale))), ((this->_toggleState ? this->ColorToggledBackground : this->ColorNotToggledBackground) * transparency));
    ::ProjectZ::InGame::Graphics::Resources::RoundedCornerEffect->get_Parameters()->get_Item(__S(14))->SetValue(4.0f);
    ::ProjectZ::InGame::Graphics::Resources::RoundedCornerEffect->get_Parameters()->get_Item(__S(11))->SetValue((this->_toggleRectangle).Width);
    ::ProjectZ::InGame::Graphics::Resources::RoundedCornerEffect->get_Parameters()->get_Item(__S(12))->SetValue((this->_toggleRectangle).Height);
    spriteBatch->Draw(::ProjectZ::InGame::Graphics::Resources::SprWhite, ::Microsoft::Xna::Framework::Rectangle(static_cast<int32_t>(((drawPosition).X + ((static_cast<float>((this->_toggleRectangle).X) + (this->_toggleAnimationState * static_cast<float>((((this->_toggleBackgroundRectangle).Width - (this->_toggleRectangle).Width) - 4)))) * scale))), static_cast<int32_t>(((drawPosition).Y + (static_cast<float>((this->_toggleRectangle).Y) * scale))), static_cast<int32_t>((static_cast<float>((this->_toggleRectangle).Width) * scale)), static_cast<int32_t>((static_cast<float>((this->_toggleRectangle).Height) * scale))), ((this->_toggleState ? this->ColorToggled : this->ColorNotToggled) * transparency));
    spriteBatch->End();
    spriteBatch->Begin(static_cast<::Microsoft::Xna::Framework::Graphics::SpriteSortMode>(0), static_cast<::Microsoft::Xna::Framework::Graphics::BlendState*>(nullptr), ::Microsoft::Xna::Framework::Graphics::SamplerState::PointWrap, static_cast<::Microsoft::Xna::Framework::Graphics::DepthStencilState*>(nullptr), ::ProjectZ::InGame::Interface::InterfaceElement::ActiveRasterizer, static_cast<::Microsoft::Xna::Framework::Graphics::Effect*>(nullptr), ::System::Nullable<::Microsoft::Xna::Framework::Matrix>((::Microsoft::Xna::Framework::Matrix)(::ProjectZ::Game1::get_GetMatrix())));
}

auto ::ProjectZ::InGame::Interface::InterfaceToggle::get_ToggleState() -> bool {
    return this->_toggleState;
}

void ::ProjectZ::InGame::Interface::InterfaceToggle::set_ToggleState(bool value) {
    this->SetValue(value);
}

// ---- BowWowSequence.cs
auto ::ProjectZ::InGame::Overlay::Sequences::BowWowSequence::__ctor() -> ::ProjectZ::InGame::Overlay::Sequences::BowWowSequence* {
    this->_flashPercentage = 0.0f;
    this->_chain = ::System::Array<::ProjectZ::InGame::Overlay::Sequences::SeqSprite*>::New(5);
    this->::ProjectZ::InGame::Overlay::Sequences::GameSequence::__ctor();
    (this->_sequenceWidth = 160);
    (this->_sequenceHeight = 144);
    (this->_usePixelGrid = true);
    return this;
}

auto ::ProjectZ::InGame::Overlay::Sequences::BowWowSequence::OnStart() -> void {
    this->Sprites->Clear();
    this->SpriteDict->Clear();
    ::Microsoft::Xna::Framework::Vector2 position = ::Microsoft::Xna::Framework::Vector2::get_Zero();
    (this->_isWalking = false);
    (this->_blocked = false);
    (this->_ending = false);
    (this->_attack = false);
    (this->_showPicture = false);
    (this->_blockCount = 0);
    (this->_linkVelocity = 0.0f);
    (this->_particleCounter = 0.0);
    (this->_counter = 0.0);
    (this->_sequenceIndex = 0);
    (this->_flashPercentage = 0.0f);
    this->Sprites->Add(static_cast<::ProjectZ::InGame::Overlay::Sequences::SeqDrawable*>((::System::gc_alloc<::ProjectZ::InGame::Overlay::Sequences::SeqSprite>())->__ctor(__S(222), position, 0, false)));
    this->Sprites->Add(static_cast<::ProjectZ::InGame::Overlay::Sequences::SeqDrawable*>((this->_spritePhoto = ([&]() -> ::ProjectZ::InGame::Overlay::Sequences::SeqSprite* { auto __t1 = (::System::gc_alloc<::ProjectZ::InGame::Overlay::Sequences::SeqSprite>())->__ctor(__S(223), position, 5, true); (__t1->Color = ::Microsoft::Xna::Framework::Color::get_Transparent()); return __t1; }()))));
    (this->_chainStartPosition = ::Microsoft::Xna::Framework::Vector2(((position).X + 90.0f), (((position).Y + 103.0f) - 6.0f)));
    {
        int32_t i = 0;
        for (; (i < this->_chain->get_Length()); (i++))
        {
            this->Sprites->Add(static_cast<::ProjectZ::InGame::Overlay::Sequences::SeqDrawable*>((this->_chain->at(i) = ([&]() -> ::ProjectZ::InGame::Overlay::Sequences::SeqSprite* { auto __t2 = (::System::gc_alloc<::ProjectZ::InGame::Overlay::Sequences::SeqSprite>())->__ctor(__S(224), this->_chainStartPosition, 1, false); (__t2->Color = (::Microsoft::Xna::Framework::Color::get_White() * 0.75f)); return __t2; }()))));
        }
    }
    this->Sprites->Add(static_cast<::ProjectZ::InGame::Overlay::Sequences::SeqDrawable*>((this->_aniLink = ([&]() -> ::ProjectZ::InGame::Overlay::Sequences::SeqAnimation* { auto __t3 = (::System::gc_alloc<::ProjectZ::InGame::Overlay::Sequences::SeqAnimation>())->__ctor(__S(225), __S(226), ::Microsoft::Xna::Framework::Vector2(((position).X + 134.0f), ((position).Y + 104.0f)), 3); (__t3->Shader = ::ProjectZ::InGame::Graphics::Resources::ColorShader); (__t3->Color = ::ProjectZ::Game1::GameManager->get_CloakColor()); return __t3; }()))));
    this->Sprites->Add(static_cast<::ProjectZ::InGame::Overlay::Sequences::SeqDrawable*>((this->_aniBowWow = (::System::gc_alloc<::ProjectZ::InGame::Overlay::Sequences::SeqAnimation>())->__ctor(__S(227), __S(228), ::Microsoft::Xna::Framework::Vector2(((position).X + 95.0f), ((position).Y + 103.0f)), 2))));
    this->Sprites->Add(static_cast<::ProjectZ::InGame::Overlay::Sequences::SeqDrawable*>((this->_spriteParticle = ([&]() -> ::ProjectZ::InGame::Overlay::Sequences::SeqSprite* { auto __t4 = (::System::gc_alloc<::ProjectZ::InGame::Overlay::Sequences::SeqSprite>())->__ctor(__S(229), this->_chainStartPosition, 4, false); (__t4->Color = ::Microsoft::Xna::Framework::Color::get_Transparent()); return __t4; }()))));
    this->Sprites->Add(static_cast<::ProjectZ::InGame::Overlay::Sequences::SeqDrawable*>((this->_spriteSmoke0 = ([&]() -> ::ProjectZ::InGame::Overlay::Sequences::SeqSprite* { auto __t5 = (::System::gc_alloc<::ProjectZ::InGame::Overlay::Sequences::SeqSprite>())->__ctor(__S(230), this->_chainStartPosition, 4, false); (__t5->Color = ::Microsoft::Xna::Framework::Color::get_Transparent()); return __t5; }()))));
    this->Sprites->Add(static_cast<::ProjectZ::InGame::Overlay::Sequences::SeqDrawable*>((this->_spriteSmoke1 = ([&]() -> ::ProjectZ::InGame::Overlay::Sequences::SeqSprite* { auto __t6 = (::System::gc_alloc<::ProjectZ::InGame::Overlay::Sequences::SeqSprite>())->__ctor(__S(230), this->_chainStartPosition, 4, false); (__t6->Color = ::Microsoft::Xna::Framework::Color::get_Transparent()); (__t6->SpriteEffect = static_cast<::Microsoft::Xna::Framework::Graphics::SpriteEffects>(1)); return __t6; }()))));
    this->Sprites->Add(static_cast<::ProjectZ::InGame::Overlay::Sequences::SeqDrawable*>((this->_spritePhotoFlash = (::System::gc_alloc<::ProjectZ::InGame::Overlay::Sequences::SeqColor>())->__ctor(::Microsoft::Xna::Framework::Rectangle(static_cast<int32_t>((position).X), static_cast<int32_t>((position).Y), 160, 144), ::Microsoft::Xna::Framework::Color::get_Transparent(), 5))));
    ::ProjectZ::Game1::GameManager->StartDialogPath(__S(231));
    (this->_bowWowDirection = -1);
    ((this->_bowWowVelocity).X = (0.75f * static_cast<float>(this->_bowWowDirection)));
    this->::ProjectZ::InGame::Overlay::Sequences::GameSequence::OnStart();
}

auto ::ProjectZ::InGame::Overlay::Sequences::BowWowSequence::Update() -> void {
    if (((this->_flashPercentage > 0.0f) && (this->_counter > 125.0)))
    {
        (this->_flashPercentage = ::ProjectZ::InGame::GameObjects::Base::AnimationHelper::MoveToTarget_f_f_f(this->_flashPercentage, 0.0f, (::ProjectZ::Game1::TimeMultiplier * 0.075f)));
    }
    (this->_spritePhotoFlash->Color = (::Microsoft::Xna::Framework::Color::get_White() * this->_flashPercentage));
    if (::ProjectZ::Game1::GameManager->InGameOverlay->TextboxOverlay->IsOpen)
    {
        return;
    }
    if (this->_showPicture)
    {
        (this->_counter += static_cast<double>(::ProjectZ::Game1::DeltaTime));
        if (((this->_counter > 2500.0) || ::ProjectZ::InGame::Controls::ControlHandler::ButtonPressed(::ProjectZ::InGame::Controls::CButtons::Start, false)))
        {
            ::ProjectZ::Game1::GameManager->InGameOverlay->CloseOverlay();
        }
        return;
    }
    this->::ProjectZ::InGame::Overlay::Sequences::GameSequence::Update();
    (this->_counter += static_cast<double>(::ProjectZ::Game1::DeltaTime));
    if (((this->_sequenceIndex == 0) && (this->_counter > 1000.0)))
    {
        (this->_sequenceIndex = 1);
        (this->_counter -= 1000.0);
        ::ProjectZ::Game1::GameManager->StartDialogPath(__S(231));
    }
    else
    {
        if (((this->_sequenceIndex == 1) && (this->_counter > 250.0)))
        {
            (this->_sequenceIndex = 2);
            (this->_counter -= 250.0);
            (this->_isWalking = true);
            this->_aniLink->Animator->Play_s(__S(232));
        }
    }
    if ((this->_particleCounter > 0.0))
    {
        (this->_particleCounter -= static_cast<double>(::ProjectZ::Game1::DeltaTime));
    }
    (this->_spriteParticle->Color = ((this->_particleCounter <= 0.0) ? ::Microsoft::Xna::Framework::Color::get_Transparent() : ::Microsoft::Xna::Framework::Color::get_White()));
    if (this->_attack)
    {
        if ((this->_counter > 250.0))
        {
            (this->_spriteSmoke0->Position = ::Microsoft::Xna::Framework::Vector2(((this->_aniBowWow->Position).X - 17.0f), ((this->_aniBowWow->Position).Y - 30.0f)));
            (this->_spriteSmoke1->Position = ::Microsoft::Xna::Framework::Vector2(((this->_aniBowWow->Position).X + 17.0f), ((this->_aniBowWow->Position).Y - 30.0f)));
        }
        if ((this->_counter > 500.0))
        {
            (this->_flashPercentage = 1.0f);
            (this->_spritePhotoFlash->Color = (::Microsoft::Xna::Framework::Color::get_White() * this->_flashPercentage));
            ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(233), true, 1.0f, 0.0f, false, 0.0f);
            (this->_showPicture = true);
            (this->_spritePhoto->Color = ::Microsoft::Xna::Framework::Color::get_White());
            (this->_counter = 0.0);
        }
        return;
    }
    if (this->_ending)
    {
        if ((this->_counter > 1500.0))
        {
            this->_aniLink->Animator->Play_s(__S(234));
        }
        else
        {
            if ((this->_counter > 500.0))
            {
                this->_aniLink->Animator->Play_s(__S(226));
            }
        }
        if ((this->_counter > 2500.0))
        {
            ((this->_aniBowWow->Position).X = (this->_bowWowAttackPosition + ::System::MathF::Sin(((static_cast<float>(this->_counter) - 2500.0f) / 75.0f))));
            ((this->_aniBowWow->Position).Y -= (0.25f * ::ProjectZ::Game1::TimeMultiplier));
            if (!::System::String::op_Equality(this->_aniBowWow->Animator->get_CurrentAnimation()->Id, __S(235)))
            {
                this->_aniBowWow->Animator->Play_s(__S(235));
            }
            else
            {
                if ((!this->_aniBowWow->Animator->IsPlaying))
                {
                    (this->_attack = true);
                    (this->_counter = 0.0);
                    this->_aniBowWow->Animator->Play_s(__S(236));
                    (this->_spriteSmoke0->Color = ::Microsoft::Xna::Framework::Color::get_White());
                    (this->_spriteSmoke0->Position = ::Microsoft::Xna::Framework::Vector2(((this->_aniBowWow->Position).X - 15.0f), ((this->_aniBowWow->Position).Y - 28.0f)));
                    (this->_spriteSmoke1->Color = ::Microsoft::Xna::Framework::Color::get_White());
                    (this->_spriteSmoke1->Position = ::Microsoft::Xna::Framework::Vector2(((this->_aniBowWow->Position).X + 15.0f), ((this->_aniBowWow->Position).Y - 28.0f)));
                }
            }
        }
        else
        {
            (this->_bowWowAttackPosition = (this->_aniBowWow->Position).X);
        }
        return;
    }
    (this->_aniBowWow->Position += (this->_bowWowVelocity * ::ProjectZ::Game1::TimeMultiplier));
    ((this->_bowWowVelocity).Y += (0.15f * ::ProjectZ::Game1::TimeMultiplier));
    if (((this->_aniBowWow->Position).Y > 103.0f))
    {
        ((this->_bowWowVelocity).X = 0.0f);
        ((this->_aniBowWow->Position).Y = 103.0f);
        if ((this->_blockCount < 3))
        {
            if ((!this->_blocked))
            {
                ((this->_bowWowVelocity).X = (0.75f * static_cast<float>(this->_bowWowDirection)));
                if ((::ProjectZ::Game1::RandomNumber->Next(0, 3) == 0))
                {
                    ((this->_bowWowVelocity).Y = -1.75f);
                }
                else
                {
                    ((this->_bowWowVelocity).Y = -1.0f);
                }
            }
            else
            {
                if (!::System::String::op_Equality(this->_aniBowWow->Animator->get_CurrentAnimation()->Id, __S(237)))
                {
                    this->_aniBowWow->Animator->Play_s(__S(237));
                }
            }
        }
        else
        {
            (this->_ending = true);
        }
    }
    if (this->_isWalking)
    {
        if (((!this->_blocked) && (this->_blockCount < 3)))
        {
            this->_aniLink->Animator->Play_s(__S(232));
            ((this->_aniLink->Position).X -= (0.125f * ::ProjectZ::Game1::TimeMultiplier));
        }
        else
        {
            ((this->_aniLink->Position).X += (this->_linkVelocity * ::ProjectZ::Game1::TimeMultiplier));
        }
        (this->_linkVelocity = ::ProjectZ::InGame::GameObjects::Base::AnimationHelper::MoveToTarget_f_f_f(this->_linkVelocity, 0.0f, (0.065f * ::ProjectZ::Game1::TimeMultiplier)));
        if ((((this->_blocked && ((this->_aniBowWow->Position).Y == 103.0f)) && (!this->_aniBowWow->Animator->IsPlaying)) && (this->_blockCount <= 3)))
        {
            (this->_blocked = false);
            ::ProjectZ::Game1::GameManager->StartDialogPath(__S(231));
        }
        if ((((this->_aniBowWow->Position).X + 12.0f) > (this->_aniLink->Position).X))
        {
            if ((this->_blockCount < 3))
            {
                (this->_blockCount++);
                ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(238), true, 1.0f, 0.0f, false, 0.0f);
                (this->_particleCounter = 175.0);
                (this->_spriteParticle->Position = ::Microsoft::Xna::Framework::Vector2(((this->_aniLink->Position).X - 12.0f), ((this->_aniLink->Position).Y - 14.0f)));
                this->_aniBowWow->Animator->Play_s(__S(228));
                if ((this->_blockCount < 3))
                {
                    ((this->_bowWowVelocity).X = (-(this->_bowWowVelocity).X));
                    ((this->_bowWowVelocity).Y = -1.0f);
                    (this->_bowWowDirection = (-this->_bowWowDirection));
                }
                else
                {
                    if ((!this->_blocked))
                    {
                        (this->_counter = 0.0);
                        ((this->_bowWowVelocity).Y = -1.0f);
                    }
                }
                (this->_blocked = true);
                this->_aniLink->Animator->Play_s(__S(239));
                (this->_linkVelocity += 1.0f);
            }
        }
    }
    if ((((this->_aniBowWow->Position).X < 56.0f) && (this->_bowWowDirection < 0)))
    {
        ((this->_bowWowVelocity).X = (-(this->_bowWowVelocity).X));
        (this->_bowWowDirection = (-this->_bowWowDirection));
        this->_aniBowWow->Animator->Play_s(__S(240));
    }
    else
    {
        if ((((this->_aniBowWow->Position).X > 118.0f) && (this->_bowWowDirection > 0)))
        {
            ((this->_bowWowVelocity).X = (-(this->_bowWowVelocity).X));
            (this->_bowWowDirection = (-this->_bowWowDirection));
            this->_aniBowWow->Animator->Play_s(__S(228));
        }
    }
    {
        int32_t i = 0;
        for (; (i < this->_chain->get_Length()); (i++))
        {
            if (((this->_chain->at(i)->Position).Y < (this->_chainStartPosition).Y))
            {
                ((this->_chain->at(i)->Position).Y += (0.25f * ::ProjectZ::Game1::TimeMultiplier));
            }
            if (((this->_chain->at(i)->Position).Y > (this->_chainStartPosition).Y))
            {
                ((this->_chain->at(i)->Position).Y = (this->_chainStartPosition).Y);
            }
        }
    }
    ::Microsoft::Xna::Framework::Vector2 lastPosition = ::Microsoft::Xna::Framework::Vector2(((this->_aniBowWow->Position).X + static_cast<float>((this->_bowWowDirection * 4))), ((this->_aniBowWow->Position).Y - 8.0f));
    {
        int32_t i = (this->_chain->get_Length() - 1);
        for (; (i > 0); (i--))
        {
            ::Microsoft::Xna::Framework::Vector2 direction = (this->_chain->at(i)->Position - lastPosition);
            if (((direction).Length() > 8.0f))
            {
                (direction).Normalize();
                (this->_chain->at(i)->Position = (lastPosition + (direction * 8.0f)));
            }
            (lastPosition = this->_chain->at(i)->Position);
        }
    }
    (lastPosition = this->_chainStartPosition);
    {
        int32_t i = 0;
        for (; (i < this->_chain->get_Length()); (i++))
        {
            ::Microsoft::Xna::Framework::Vector2 direction = (this->_chain->at(i)->Position - lastPosition);
            if (((direction).Length() > 8.0f))
            {
                (direction).Normalize();
                (this->_chain->at(i)->Position = (lastPosition + (direction * 8.0f)));
            }
            (lastPosition = this->_chain->at(i)->Position);
        }
    }
}

// ---- AchievementsResetPage.cs
auto ::ProjectZ::InGame::Pages::AchievementsResetPage::__ctor(int32_t width, int32_t height) -> ::ProjectZ::InGame::Pages::AchievementsResetPage* {
    this->::ProjectZ::InGame::Interface::InterfacePage::__ctor();
    int32_t margin = 6;
    ::ProjectZ::InGame::Interface::InterfaceListLayout* hLayout = ([&]() -> ::ProjectZ::InGame::Interface::InterfaceListLayout* { auto __t1 = (::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceListLayout>())->__ctor(); (__t1->Size = ::Microsoft::Xna::Framework::Point(150, 25)); (__t1->Margin = ::Microsoft::Xna::Framework::Point(0, 2)); (__t1->Selectable = true); (__t1->HorizontalMode = true); return __t1; }());
    hLayout->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(([&]() -> ::ProjectZ::InGame::Interface::InterfaceButton* { auto __t3 = (::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceButton>())->__ctor_Point_Point_s_BFunction(::Microsoft::Xna::Framework::Point(74, 25), ::Microsoft::Xna::Framework::Point::get_Zero(), __S(3140), ([&]() { auto __t2 = this; return ::System::Delegate<void(::ProjectZ::InGame::Interface::InterfaceElement*)>::Method((intptr_t)2309, __t2, [__t2](::ProjectZ::InGame::Interface::InterfaceElement* __a0) -> void { __t2->OnClickYes(__a0); }); }())); (__t3->Margin = ::Microsoft::Xna::Framework::Point(2, 0)); return __t3; }())));
    hLayout->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(([&]() -> ::ProjectZ::InGame::Interface::InterfaceButton* { auto __t5 = (::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceButton>())->__ctor_Point_Point_s_BFunction(::Microsoft::Xna::Framework::Point(74, 25), ::Microsoft::Xna::Framework::Point::get_Zero(), __S(3141), ([&]() { auto __t4 = this; return ::System::Delegate<void(::ProjectZ::InGame::Interface::InterfaceElement*)>::Method((intptr_t)2310, __t4, [__t4](::ProjectZ::InGame::Interface::InterfaceElement* __a0) -> void { __t4->OnClickNo(__a0); }); }())); (__t5->Margin = ::Microsoft::Xna::Framework::Point(2, 0)); return __t5; }())));
    ::ProjectZ::InGame::Interface::InterfaceListLayout* yesNoLayoutInside = ([&]() -> ::ProjectZ::InGame::Interface::InterfaceListLayout* { auto __t6 = (::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceListLayout>())->__ctor(); (__t6->Size = ::Microsoft::Xna::Framework::Point((150 + (margin * 2)), 55)); (__t6->Selectable = true); return __t6; }());
    yesNoLayoutInside->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(([&]() -> ::ProjectZ::InGame::Interface::InterfaceLabel* { auto __t7 = (::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceLabel>())->__ctor_SpriteFont_s_Point_Point(::ProjectZ::InGame::Graphics::Resources::GameHeaderFont, __S(3200), ::Microsoft::Xna::Framework::Point(150, 30), ::Microsoft::Xna::Framework::Point(1, 2)); (__t7->TextColor = ::ProjectZ::InGame::Interface::InterfaceElement::MainTextColor); return __t7; }())));
    yesNoLayoutInside->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(hLayout));
    ::ProjectZ::InGame::Interface::InterfaceListLayout* yesNoLayout = ([&]() -> ::ProjectZ::InGame::Interface::InterfaceListLayout* { auto __t8 = (::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceListLayout>())->__ctor(); (__t8->Size = ::Microsoft::Xna::Framework::Point(width, height)); (__t8->Selectable = true); return __t8; }());
    yesNoLayout->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(yesNoLayoutInside));
    (this->PageLayout = static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(yesNoLayout));
    return this;
}

auto ::ProjectZ::InGame::Pages::AchievementsResetPage::Update(::ProjectZ::InGame::Controls::CButtons pressedButtons, ::Microsoft::Xna::Framework::GameTime* gameTime) -> void {
    if ((((bool)(::ProjectZ::InGame::Controls::ControlHandler::ButtonPressed(::ProjectZ::InGame::Controls::CButtons::Up, false) | ::ProjectZ::InGame::Controls::ControlHandler::ButtonDown(::ProjectZ::InGame::Controls::CButtons::Up)) || ::ProjectZ::InGame::Controls::ControlHandler::ButtonPressed(::ProjectZ::InGame::Controls::CButtons::Down, false)) || ::ProjectZ::InGame::Controls::ControlHandler::ButtonDown(::ProjectZ::InGame::Controls::CButtons::Down)))
    {
        return;
    }
    this->::ProjectZ::InGame::Interface::InterfacePage::Update(pressedButtons, gameTime);
    if (::ProjectZ::InGame::Controls::ControlHandler::ButtonPressed(::ProjectZ::InGame::Controls::ControlHandler::CancelButton, false))
    {
        ::ProjectZ::Game1::UiPageManager->PopPage(static_cast<::System::Collections::Generic::Dictionary<::System::String*, ::System::Object*>*>(nullptr), ::ProjectZ::InGame::Pages::PageManager_TransitionAnimation::RightToLeft, ::ProjectZ::InGame::Pages::PageManager_TransitionAnimation::RightToLeft, false);
    }
}

auto ::ProjectZ::InGame::Pages::AchievementsResetPage::OnLoad(::System::Collections::Generic::Dictionary<::System::String*, ::System::Object*>* intent) -> void {
    this->PageLayout->Deselect(false);
    this->PageLayout->Select(::ProjectZ::InGame::Interface::InterfaceElement_Directions::Right, false);
}

auto ::ProjectZ::InGame::Pages::AchievementsResetPage::OnClickNo(::ProjectZ::InGame::Interface::InterfaceElement* element) -> void {
    ::ProjectZ::Game1::UiPageManager->PopPage(static_cast<::System::Collections::Generic::Dictionary<::System::String*, ::System::Object*>*>(nullptr), ::ProjectZ::InGame::Pages::PageManager_TransitionAnimation::RightToLeft, ::ProjectZ::InGame::Pages::PageManager_TransitionAnimation::RightToLeft, false);
}

auto ::ProjectZ::InGame::Pages::AchievementsResetPage::OnClickYes(::ProjectZ::InGame::Interface::InterfaceElement* element) -> void {
    ::ProjectZ::InGame::SaveLoad::AchievementManager::Delete();
    ::ProjectZ::Game1::UiPageManager->PopPage(static_cast<::System::Collections::Generic::Dictionary<::System::String*, ::System::Object*>*>(nullptr), ::ProjectZ::InGame::Pages::PageManager_TransitionAnimation::RightToLeft, ::ProjectZ::InGame::Pages::PageManager_TransitionAnimation::RightToLeft, false);
}

// ---- GameSettingsPage.cs
auto ::ProjectZ::InGame::Pages::GameSettingsPage::__ctor(int32_t width, int32_t height, ::Microsoft::Xna::Framework::Content::ContentManager* content) -> ::ProjectZ::InGame::Pages::GameSettingsPage* {
    this->_tooltips = ::System::gc_new<::System::Collections::Generic::List<::System::String*>>();
    this->::ProjectZ::InGame::Interface::InterfacePage::__ctor();
    (this->_content = content);
    (this->EnableTooltips = true);
    int32_t buttonWidth = 320;
    int32_t buttonHeight = (::ProjectZ::Game1::get_PlatformPresentation()->get_UseCompactMenus() ? 11 : 13);
    int32_t sliderHeight = (::ProjectZ::Game1::get_PlatformPresentation()->get_UseCompactMenus() ? 10 : 11);
    (buttonHeight = 14);
    (sliderHeight = 12);
    (this->_gameSettingsList = ([&]() -> ::ProjectZ::InGame::Interface::InterfaceListLayout* { auto __t1 = (::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceListLayout>())->__ctor(); (__t1->Size = ::Microsoft::Xna::Framework::Point(width, (height - 12))); (__t1->Selectable = true); return __t1; }()));
    this->_gameSettingsList->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>((::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceLabel>())->__ctor_SpriteFont_s_Point_Point(::ProjectZ::InGame::Graphics::Resources::GameHeaderFont, __S(3348), ::Microsoft::Xna::Framework::Point(buttonWidth, static_cast<int32_t>((static_cast<double>(height) * ::ProjectZ::InGame::Things::Values::MenuHeaderSize))), ::Microsoft::Xna::Framework::Point(0, 0))));
    (this->_contentLayout = ([&]() -> ::ProjectZ::InGame::Interface::InterfaceListLayout* { auto __t2 = (::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceListLayout>())->__ctor(); (__t2->Size = ::Microsoft::Xna::Framework::Point(width, (static_cast<int32_t>((static_cast<double>(height) * ::ProjectZ::InGame::Things::Values::MenuContentSize)) - 12))); (__t2->Selectable = true); (__t2->ContentAlignment = ::ProjectZ::InGame::Interface::InterfaceElement_Gravities::Top); (__t2->Scrollable = true); return __t2; }()));
    // [cn] The localized port no longer offers an HD language or dialect selector.
    (this->_toggleClassicSword = ([&]() { auto __t14 = ::Microsoft::Xna::Framework::Point(buttonWidth, buttonHeight); auto __t15 = ::Microsoft::Xna::Framework::Point(5, 2); auto __t16 = __S(3353); auto __t17 = ::ProjectZ::InGame::Things::GameSettings::ClassicSword; auto __t18 = ::System::Delegate<void(bool)>::New({}, [=](bool newState) -> void
        {
            (::ProjectZ::InGame::Things::GameSettings::ClassicSword = newState);
            return;
        }); auto __t19 = ::System::Nullable<::Microsoft::Xna::Framework::Color>(); auto __t20 = ::System::Nullable<::Microsoft::Xna::Framework::Color>(); return ::ProjectZ::InGame::Interface::InterfaceToggle::GetToggleButton(__t14, __t15, __t16, __t17, __t18, __t19, __t20); }()));
    this->_contentLayout->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(this->_toggleClassicSword));
    this->_tooltips->Add(__S(3354));
    (this->_toggleItemSlotSide = ([&]() { auto __t21 = ::Microsoft::Xna::Framework::Point(buttonWidth, buttonHeight); auto __t22 = ::Microsoft::Xna::Framework::Point(5, 2); auto __t23 = __S(3355); auto __t24 = ::ProjectZ::InGame::Things::GameSettings::ItemsOnRight; auto __t25 = ::System::Delegate<void(bool)>::New({}, [=](bool newState) -> void
        {
            (::ProjectZ::InGame::Things::GameSettings::ItemsOnRight = newState);
            return;
        }); auto __t26 = ::System::Nullable<::Microsoft::Xna::Framework::Color>(); auto __t27 = ::System::Nullable<::Microsoft::Xna::Framework::Color>(); return ::ProjectZ::InGame::Interface::InterfaceToggle::GetToggleButton(__t21, __t22, __t23, __t24, __t25, __t26, __t27); }()));
#ifndef __3DS__   // 3DS port (hand edit) [menus]: option without effect or PC-only on the 3DS
    this->_contentLayout->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(this->_toggleItemSlotSide));
    this->_tooltips->Add(__S(3356));
#endif
    (this->_sliderMenuBricks = ([&]() -> ::ProjectZ::InGame::Interface::InterfaceSlider* { auto __t37 = ([&]() { auto __t28 = __S(3357); auto __t29 = buttonWidth; auto __t30 = sliderHeight; auto __t31 = ::Microsoft::Xna::Framework::Point(1, 2); auto __t32 = 0; auto __t33 = 2; auto __t34 = 1; auto __t35 = ::ProjectZ::InGame::Things::GameSettings::MenuBorder; auto __t36 = ::System::Delegate<void(int32_t)>::New({}, [=](int32_t number) -> void
        {
            (::ProjectZ::InGame::Things::GameSettings::MenuBorder = number);
            return;
        }); return (::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceSlider>())->__ctor_s_i_i_Point_i_i_i_i_BFunction(__t28, __t29, __t30, __t31, __t32, __t33, __t34, __t35, __t36); }()); (__t37->SetString = ::System::Delegate<::System::String*(int32_t)>::New({static_cast<::System::Object*>(this)}, [=, this](int32_t number) -> ::System::String*
        {
            return this->MenuBorderScaleSliderAdjustment(number);
        })); return __t37; }()));
    this->_contentLayout->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(this->_sliderMenuBricks));
    this->_tooltips->Add(__S(3358));
    (this->_toggleSavePosition = ([&]() { auto __t38 = ::Microsoft::Xna::Framework::Point(buttonWidth, buttonHeight); auto __t39 = ::Microsoft::Xna::Framework::Point(5, 2); auto __t40 = __S(3359); auto __t41 = ::ProjectZ::InGame::Things::GameSettings::StoreSavePos; auto __t42 = ::System::Delegate<void(bool)>::New({}, [=](bool newState) -> void
        {
            (::ProjectZ::InGame::Things::GameSettings::StoreSavePos = newState);
            return;
        }); auto __t43 = ::System::Nullable<::Microsoft::Xna::Framework::Color>(); auto __t44 = ::System::Nullable<::Microsoft::Xna::Framework::Color>(); return ::ProjectZ::InGame::Interface::InterfaceToggle::GetToggleButton(__t38, __t39, __t40, __t41, __t42, __t43, __t44); }()));
    this->_contentLayout->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(this->_toggleSavePosition));
    this->_tooltips->Add(__S(3360));
    (this->_toggleAutosave = ([&]() { auto __t45 = ::Microsoft::Xna::Framework::Point(buttonWidth, buttonHeight); auto __t46 = ::Microsoft::Xna::Framework::Point(5, 2); auto __t47 = __S(3361); auto __t48 = ::ProjectZ::InGame::Things::GameSettings::Autosave; auto __t49 = ::System::Delegate<void(bool)>::New({}, [=](bool newState) -> void
        {
            (::ProjectZ::InGame::Things::GameSettings::Autosave = newState);
            return;
        }); auto __t50 = ::System::Nullable<::Microsoft::Xna::Framework::Color>(); auto __t51 = ::System::Nullable<::Microsoft::Xna::Framework::Color>(); return ::ProjectZ::InGame::Interface::InterfaceToggle::GetToggleButton(__t45, __t46, __t47, __t48, __t49, __t50, __t51); }()));
    this->_contentLayout->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(this->_toggleAutosave));
    this->_tooltips->Add(__S(3362));
    if (::ProjectZ::Game1::get_SharedSaveService()->get_IsSupported())
    {
        (this->_toggleSharedStorage = ::ProjectZ::InGame::Interface::InterfaceToggle::GetToggleButton(::Microsoft::Xna::Framework::Point(buttonWidth, buttonHeight), ::Microsoft::Xna::Framework::Point(5, 2), __S(3363), ::ProjectZ::InGame::Things::GameSettings::SharedStorage, ([&]() { auto __t52 = this; return ::System::Delegate<void(bool)>::Method((intptr_t)2316, __t52, [__t52](bool __a0) -> void { __t52->HandleSharedStorageToggle(__a0); }); }()), ::System::Nullable<::Microsoft::Xna::Framework::Color>(), ::System::Nullable<::Microsoft::Xna::Framework::Color>()));
#ifndef __3DS__   // 3DS port (hand edit) [menus]: option without effect or PC-only on the 3DS
        this->_contentLayout->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(this->_toggleSharedStorage));
        this->_tooltips->Add(__S(3364));
#endif
    }
    (this->_toggleAchieveNotify = ([&]() { auto __t53 = ::Microsoft::Xna::Framework::Point(buttonWidth, buttonHeight); auto __t54 = ::Microsoft::Xna::Framework::Point(5, 2); auto __t55 = __S(3365); auto __t56 = ::ProjectZ::InGame::Things::GameSettings::HideAchievement; auto __t57 = ::System::Delegate<void(bool)>::New({}, [=](bool newState) -> void
        {
            (::ProjectZ::InGame::Things::GameSettings::HideAchievement = newState);
            return;
        }); auto __t58 = ::System::Nullable<::Microsoft::Xna::Framework::Color>(); auto __t59 = ::System::Nullable<::Microsoft::Xna::Framework::Color>(); return ::ProjectZ::InGame::Interface::InterfaceToggle::GetToggleButton(__t53, __t54, __t55, __t56, __t57, __t58, __t59); }()));
    this->_contentLayout->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(this->_toggleAchieveNotify));
    this->_tooltips->Add(__S(3366));
    (this->_toggleStreamIntroAssets = ([&]() { auto __t60 = ::Microsoft::Xna::Framework::Point(buttonWidth, buttonHeight); auto __t61 = ::Microsoft::Xna::Framework::Point(5, 2); auto __t62 = __S(3367); auto __t63 = ::ProjectZ::InGame::Things::GameSettings::StreamAssets; auto __t64 = ::System::Delegate<void(bool)>::New({}, [=](bool newState) -> void
        {
            (::ProjectZ::InGame::Things::GameSettings::StreamAssets = newState);
            return;
        }); auto __t65 = ::System::Nullable<::Microsoft::Xna::Framework::Color>(); auto __t66 = ::System::Nullable<::Microsoft::Xna::Framework::Color>(); return ::ProjectZ::InGame::Interface::InterfaceToggle::GetToggleButton(__t60, __t61, __t62, __t63, __t64, __t65, __t66); }()));
#ifndef __3DS__   // 3DS port (hand edit) [menus]: option without effect or PC-only on the 3DS
    this->_contentLayout->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(this->_toggleStreamIntroAssets));
    this->_tooltips->Add(__S(3368));
#endif
    (this->_toggleMapThreadedLoads = ([&]() { auto __t67 = ::Microsoft::Xna::Framework::Point(buttonWidth, buttonHeight); auto __t68 = ::Microsoft::Xna::Framework::Point(5, 2); auto __t69 = __S(3369); auto __t70 = ::ProjectZ::InGame::Things::GameSettings::ThreadMapLoad; auto __t71 = ::System::Delegate<void(bool)>::New({}, [=](bool newState) -> void
        {
            (::ProjectZ::InGame::Things::GameSettings::ThreadMapLoad = newState);
            return;
        }); auto __t72 = ::System::Nullable<::Microsoft::Xna::Framework::Color>(); auto __t73 = ::System::Nullable<::Microsoft::Xna::Framework::Color>(); return ::ProjectZ::InGame::Interface::InterfaceToggle::GetToggleButton(__t67, __t68, __t69, __t70, __t71, __t72, __t73); }()));
#ifndef __3DS__   // 3DS port (hand edit) [menus]: option without effect or PC-only on the 3DS
    this->_contentLayout->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(this->_toggleMapThreadedLoads));
    this->_tooltips->Add(__S(3370));
#endif
    (this->_bottomBar = ([&]() -> ::ProjectZ::InGame::Interface::InterfaceListLayout* { auto __t74 = (::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceListLayout>())->__ctor(); (__t74->Size = ::Microsoft::Xna::Framework::Point(width, static_cast<int32_t>((static_cast<double>(height) * ::ProjectZ::InGame::Things::Values::MenuFooterSize)))); (__t74->Selectable = true); (__t74->HorizontalMode = true); return __t74; }()));
    this->_bottomBar->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>((::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceButton>())->__ctor_Point_Point_s_BFunction(::Microsoft::Xna::Framework::Point(100, 18), ::Microsoft::Xna::Framework::Point(2, 4), __S(3197), ::System::Delegate<void(::ProjectZ::InGame::Interface::InterfaceElement*)>::New({}, [=](::ProjectZ::InGame::Interface::InterfaceElement* element) -> void
        {
            ::ProjectZ::Game1::UiPageManager->PopPage(static_cast<::System::Collections::Generic::Dictionary<::System::String*, ::System::Object*>*>(nullptr), ::ProjectZ::InGame::Pages::PageManager_TransitionAnimation::RightToLeft, ::ProjectZ::InGame::Pages::PageManager_TransitionAnimation::RightToLeft, false);
            return;
        }))));
    this->_gameSettingsList->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(this->_contentLayout));
    this->_gameSettingsList->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(this->_bottomBar));
    (this->PageLayout = static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(this->_gameSettingsList));
    return this;
}

auto ::ProjectZ::InGame::Pages::GameSettingsPage::SetMenuBrickTex(int32_t value) -> void {
    this->_sliderMenuBricks->SetValue(value);
    this->get__menuScreen()->SetMenuBorderTexture(this->_content, value);
}

auto ::ProjectZ::InGame::Pages::GameSettingsPage::SetClassicSword(bool state) -> void {
    this->_toggleClassicSword->get_Toggle()->SetValue(state);
}

auto ::ProjectZ::InGame::Pages::GameSettingsPage::SetSavePosition(bool state) -> void {
    this->_toggleSavePosition->get_Toggle()->SetValue(state);
}

auto ::ProjectZ::InGame::Pages::GameSettingsPage::SetAutomaticSave(bool state) -> void {
    this->_toggleAutosave->get_Toggle()->SetValue(state);
}

auto ::ProjectZ::InGame::Pages::GameSettingsPage::SetAchieveNotify(bool state) -> void {
    this->_toggleAchieveNotify->get_Toggle()->SetValue(state);
}

auto ::ProjectZ::InGame::Pages::GameSettingsPage::SetItemSlotsRight(bool state) -> void {
    this->_toggleItemSlotSide->get_Toggle()->SetValue(state);
}

auto ::ProjectZ::InGame::Pages::GameSettingsPage::SetIntroThreading(bool state) -> void {
    this->_toggleStreamIntroAssets->get_Toggle()->SetValue(state);
}

auto ::ProjectZ::InGame::Pages::GameSettingsPage::SetLoadMapThread(bool state) -> void {
    this->_toggleMapThreadedLoads->get_Toggle()->SetValue(state);
}

auto ::ProjectZ::InGame::Pages::GameSettingsPage::Update(::ProjectZ::InGame::Controls::CButtons pressedButtons, ::Microsoft::Xna::Framework::GameTime* gameTime) -> void {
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

auto ::ProjectZ::InGame::Pages::GameSettingsPage::OnLoad(::System::Collections::Generic::Dictionary<::System::String*, ::System::Object*>* intent) -> void {
    this->_bottomBar->Deselect(false);
    this->_bottomBar->Select(::ProjectZ::InGame::Interface::InterfaceElement_Directions::Left, false);
    this->_bottomBar->Deselect(false);
    this->PageLayout->Deselect(false);
    this->PageLayout->Select(::ProjectZ::InGame::Interface::InterfaceElement_Directions::Top, false);
}

auto ::ProjectZ::InGame::Pages::GameSettingsPage::LangSliderAdjustment(int32_t number) -> ::System::String* {
    ::System::String* langKey = ([&]() -> ::System::String* {  auto __t1 = number; {  if ((__t1 == 1)) return __S(3371); } {  if ((__t1 == 2)) return __S(3372); } {  if (true) return __S(3373); } return ::System::switch_fail<::System::String*>(); }());
    return ::System::String::Concat(__S(363), ::ProjectZ::Game1::LanguageManager->GetString(langKey, __S(38), false, false));
}

auto ::ProjectZ::InGame::Pages::GameSettingsPage::PressButtonLanguageChange(::ProjectZ::InGame::Interface::InterfaceElement* element) -> void {
    ::ProjectZ::Game1::LanguageManager->ToggleLanguage();
    ::ProjectZ::InGame::Graphics::Resources::RefreshDynamicResources();
    ::ProjectZ::InGame::Interface::InterfacePage* customCamPage{};
    if (::ProjectZ::Game1::UiPageManager->InsideElement->TryGetValue(::System::TypeOf<::ProjectZ::InGame::Pages::CameraCustomPage>(), customCamPage))
    {
        ::ProjectZ::InGame::Pages::CameraCustomPage* CameraCustomPage = ::System::cast<::ProjectZ::InGame::Pages::CameraCustomPage>(customCamPage);
        CameraCustomPage->UpdateAllButtons();
    }
    ::ProjectZ::InGame::Interface::InterfacePage* controlPage{};
    if (::ProjectZ::Game1::UiPageManager->InsideElement->TryGetValue(::System::TypeOf<::ProjectZ::InGame::Pages::ControlSettingsPage>(), controlPage))
    {
        ::ProjectZ::InGame::Pages::ControlSettingsPage* ControlSettingsPage = ::System::cast<::ProjectZ::InGame::Pages::ControlSettingsPage>(controlPage);
        ControlSettingsPage->UpdateControllerOverrideText();
    }
    ::ProjectZ::InGame::Interface::InterfacePage* achievePage{};
    if (::ProjectZ::Game1::UiPageManager->InsideElement->TryGetValue(::System::TypeOf<::ProjectZ::InGame::Pages::AchievementsPage>(), achievePage))
    {
        ::ProjectZ::InGame::Pages::AchievementsPage* AchievementsPage = ::System::cast<::ProjectZ::InGame::Pages::AchievementsPage>(achievePage);
        AchievementsPage->RefreshStrings();
    }
}

auto ::ProjectZ::InGame::Pages::GameSettingsPage::MenuBorderScaleSliderAdjustment(int32_t number) -> ::System::String* {
    this->get__menuScreen()->SetMenuBorderTexture(this->_content, number);
    return ::System::String::Concat(__S(61), ([&]() -> ::System::String* {  auto __t1 = number; {  if ((__t1 == 0)) return ::ProjectZ::Game1::LanguageManager->GetString(__S(3374), __S(38), false, false); } {  if ((__t1 == 1)) return ::ProjectZ::Game1::LanguageManager->GetString(__S(3375), __S(38), false, false); } {  if ((__t1 == 2)) return ::ProjectZ::Game1::LanguageManager->GetString(__S(3376), __S(38), false, false); } {  if (true) return ::ProjectZ::Game1::LanguageManager->GetString(__S(3374), __S(38), false, false); } return ::System::switch_fail<::System::String*>(); }()));
}

auto ::ProjectZ::InGame::Pages::GameSettingsPage::HandleSharedStorageToggle(bool newState) -> void {
    if ((!newState))
    {
        (::ProjectZ::InGame::Things::GameSettings::SharedStorage = false);
        return;
    }
    if ((!::ProjectZ::Game1::get_SharedSaveService()->get_HasAccess()))
    {
        this->_toggleSharedStorage->get_Toggle()->SetValue(false);
        ::ProjectZ::Game1::get_SharedSaveService()->RequestAccess();
        return;
    }
    (::ProjectZ::InGame::Things::GameSettings::SharedStorage = true);
    {
        int32_t slot = 0;
        for (; (slot < 4); (slot++))
        {
            if (::ProjectZ::InGame::SaveLoad::SaveGameSaveLoad::SaveExists(slot))
            {
                ::ProjectZ::InGame::SaveLoad::SaveGameSaveLoad::MirrorPairToShared(slot);
            }
        }
    }
    ::ProjectZ::InGame::SaveLoad::SharedSaveSync::SyncFromSharedIfEnabled();
}

auto ::ProjectZ::InGame::Pages::GameSettingsPage::Draw(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch, ::Microsoft::Xna::Framework::Vector2 position, float height, float alpha) -> void {
    this->::ProjectZ::InGame::Interface::InterfacePage::Draw(spriteBatch, position, height, alpha);
    if (this->_showTooltip)
    {
        ::System::String* tooltipText = ::ProjectZ::InGame::Interface::PageTooltip::GetTooltipIndex(this->_gameSettingsList, this->_contentLayout, this->_tooltips);
        ::ProjectZ::InGame::Interface::PageTooltip::Draw(spriteBatch, tooltipText);
    }
}

auto ::ProjectZ::InGame::Pages::GameSettingsPage::get__menuScreen() -> ::ProjectZ::InGame::Screens::MenuScreen* {
    return ::System::cast<::ProjectZ::InGame::Screens::MenuScreen>(::ProjectZ::Game1::ScreenManager->GetScreen(__S(3152)));
}

// ---- SharedSaveSync.cs
auto ::ProjectZ::InGame::SaveLoad::SharedSaveSync::SyncFromSharedIfEnabled() -> void {
    ::ProjectZ::ISharedSaveService* sharedSaves = ::ProjectZ::Game1::get_SharedSaveService();
    if (((((!::ProjectZ::InGame::Things::GameSettings::SharedStorage) || (static_cast<::System::Object*>(sharedSaves) == static_cast<::System::Object*>(nullptr))) || (!sharedSaves->get_IsSupported())) || (!sharedSaves->get_HasAccess())))
    {
        return;
    }
    ::ProjectZ::InGame::SaveLoad::SharedSaveSync::SyncSaveSlots(sharedSaves);
    ::ProjectZ::InGame::SaveLoad::AchievementManager::SyncWithShared();
}

auto ::ProjectZ::InGame::SaveLoad::SharedSaveSync::SyncSaveSlots(::ProjectZ::ISharedSaveService* sharedSaves) -> void {
    {
        try
        {
            ::System::String* sharedDirectory = sharedSaves->get_SharedSaveDirectory();
            if ((!::System::IO::Directory::Exists(sharedDirectory)))
            {
                return;
            }
            ::System::String* scopedDirectory = ::ProjectZ::Game1::get_UserDataPaths()->get_SaveDirectory();
            sharedSaves->EnsureDirectory(scopedDirectory);
            {
                int32_t slot = 0;
                for (; (slot < 4); (slot++))
                {
                    ::ProjectZ::InGame::SaveLoad::SharedSaveSync::SyncSlot(slot, sharedDirectory, scopedDirectory, sharedSaves);
                }
            }
        }
        catch (...)
        {
            {
            }
        }
    }
}

auto ::ProjectZ::InGame::SaveLoad::SharedSaveSync::SyncSlot(int32_t slot, ::System::String* sharedDirectory, ::System::String* scopedDirectory, ::ProjectZ::ISharedSaveService* sharedSaves) -> void {
    ::System::String* sharedSave = ::System::IO::Path::Combine(sharedDirectory, ::System::String::Concat(::ProjectZ::InGame::SaveLoad::SaveGameSaveLoad::SaveFileName, ::System::ToStr(slot)));
    ::System::String* sharedSaveGame = ::System::IO::Path::Combine(sharedDirectory, ::System::String::Concat(::ProjectZ::InGame::SaveLoad::SaveGameSaveLoad::SaveFileNameGame, ::System::ToStr(slot)));
    ::System::String* scopedSave = ::System::IO::Path::Combine(scopedDirectory, ::System::String::Concat(::ProjectZ::InGame::SaveLoad::SaveGameSaveLoad::SaveFileName, ::System::ToStr(slot)));
    ::System::String* scopedSaveGame = ::System::IO::Path::Combine(scopedDirectory, ::System::String::Concat(::ProjectZ::InGame::SaveLoad::SaveGameSaveLoad::SaveFileNameGame, ::System::ToStr(slot)));
    if (((!sharedSaves->FileExists(sharedSave)) || (!sharedSaves->FileExists(sharedSaveGame))))
    {
        return;
    }
    if ((((!sharedSaves->FileExists(scopedSave)) || (!sharedSaves->FileExists(scopedSaveGame))) || (::ProjectZ::InGame::SaveLoad::SharedSaveSync::MinWriteTime(sharedSave, sharedSaveGame, sharedSaves) > ::ProjectZ::InGame::SaveLoad::SharedSaveSync::MaxWriteTime(scopedSave, scopedSaveGame, sharedSaves))))
    {
        {
            try
            {
                sharedSaves->CopyFile(sharedSave, scopedSave);
                sharedSaves->CopyFile(sharedSaveGame, scopedSaveGame);
            }
            catch (...)
            {
                {
                }
            }
        }
    }
}

auto ::ProjectZ::InGame::SaveLoad::SharedSaveSync::MinWriteTime(::System::String* first, ::System::String* second, ::ProjectZ::ISharedSaveService* sharedSaves) -> ::System::DateTime {
    return ((sharedSaves->GetLastWriteTimeUtc(first) < sharedSaves->GetLastWriteTimeUtc(second)) ? sharedSaves->GetLastWriteTimeUtc(first) : sharedSaves->GetLastWriteTimeUtc(second));
}

auto ::ProjectZ::InGame::SaveLoad::SharedSaveSync::MaxWriteTime(::System::String* first, ::System::String* second, ::ProjectZ::ISharedSaveService* sharedSaves) -> ::System::DateTime {
    return ((sharedSaves->GetLastWriteTimeUtc(first) > sharedSaves->GetLastWriteTimeUtc(second)) ? sharedSaves->GetLastWriteTimeUtc(first) : sharedSaves->GetLastWriteTimeUtc(second));
}

// ---- GameItem.cs
auto ::ProjectZ::InGame::Things::GameItem::__ctor(::ProjectZ::InGame::Graphics::DictAtlasEntry* sprite, ::ProjectZ::InGame::Graphics::DictAtlasEntry* mapSprite, bool animateSprite, ::System::String* name, ::System::String* pickUpDialog, ::System::String* soundEffectName, int32_t musicName, bool turnDownMusic, int32_t level, int32_t count, int32_t maxCount, int32_t drawLength, bool instrument, bool tradeItem, bool equipable, bool showEffect, bool swordCollect, int32_t showAnimation, int32_t showTime, int32_t collectWidth, int32_t collectHeight, int32_t collectOffsetX, int32_t collectOffsetY) -> ::ProjectZ::InGame::Things::GameItem* {
    (this->Sprite = sprite);
    (this->MapSprite = mapSprite);
    (this->AnimateSprite = animateSprite);
    (this->Name = name);
    (this->PickUpDialog = pickUpDialog);
    (this->SoundEffectName = soundEffectName);
    (this->MusicName = musicName);
    (this->TurnDownMusic = turnDownMusic);
    (this->Level = level);
    (this->Count = count);
    (this->MaxCount = maxCount);
    (this->DrawLength = drawLength);
    (this->Instrument = instrument);
    (this->TradeItem = tradeItem);
    (this->Equipable = equipable);
    (this->ShowEffect = showEffect);
    (this->SwordCollect = swordCollect);
    (this->ShowAnimation = showAnimation);
    (this->ShowTime = showTime);
    (this->CollectWidth = collectWidth);
    (this->CollectHeight = collectHeight);
    (this->CollectOffsetX = collectOffsetX);
    (this->CollectOffsetY = collectOffsetY);
    if ((static_cast<::System::Object*>(sprite) != static_cast<::System::Object*>(nullptr)))
    {
        (this->SourceRectangle = ::System::Nullable<::Microsoft::Xna::Framework::Rectangle>((::Microsoft::Xna::Framework::Rectangle)(sprite->SourceRectangle)));
    }
    return this;
}

auto ::ProjectZ::InGame::Things::GameItem::CreateCollectRectangle(::Microsoft::Xna::Framework::Rectangle sourceRectangle) -> ::Microsoft::Xna::Framework::Rectangle {
    int32_t width = ((this->CollectWidth > 0) ? this->CollectWidth : ((sourceRectangle).Width + 2));
    int32_t height = ((this->CollectHeight > 0) ? this->CollectHeight : ::System::Math::Min((sourceRectangle).Height, 12));
    return ::Microsoft::Xna::Framework::Rectangle((((-(sourceRectangle).Width) / 2) + this->CollectOffsetX), ((-height) + this->CollectOffsetY), width, height);
}

auto ::ProjectZ::InGame::Things::GameItemCollected::__ctor(::System::String* name) -> ::ProjectZ::InGame::Things::GameItemCollected* {
    (this->Name = name);
    return this;
}

// ---- PlatformServices.cs
auto ::ProjectZ::IPlatformInput::FilterKeyboardState(::Microsoft::Xna::Framework::Input::KeyboardState state) -> ::Microsoft::Xna::Framework::Input::KeyboardState {
    return state;
}

auto ::ProjectZ::IPlatformWindow::Exit(::Microsoft::Xna::Framework::Game* game) -> void {
    game->Exit();
}

::ProjectZ::PhotoPrintJob::PhotoPrintJob(::System::Array<uint8_t>* rgba, int32_t width, int32_t height, ::System::String* jobName, int32_t copies, bool grayscale, float widthInches) {
    this->set_Rgba(rgba);
    this->set_Width(width);
    this->set_Height(height);
    this->set_JobName(jobName);
    this->set_Copies(copies);
    this->set_Grayscale(grayscale);
    this->set_WidthInches(widthInches);
}

::ProjectZ::PlatformTouch::PlatformTouch(int32_t id, ::Microsoft::Xna::Framework::Vector2 position, ::ProjectZ::PlatformTouchState state) {
    this->set_Id(id);
    this->set_Position(position);
    this->set_State(state);
}

auto ::ProjectZ::PlatformDisplayConfiguration::__ctor(int32_t preferredBackBufferWidth, int32_t preferredBackBufferHeight) -> ::ProjectZ::PlatformDisplayConfiguration* {
    this->set_PreferredBackBufferWidth(preferredBackBufferWidth);
    this->set_PreferredBackBufferHeight(preferredBackBufferHeight);
    return this;
}

auto ::ProjectZ::LocalPlatformFileSystem::__ctor(::System::String* baseDirectory) -> ::ProjectZ::LocalPlatformFileSystem* {
    (this->_baseDirectory = ([&]() -> ::System::String* { auto __t1 = baseDirectory; return __t1 != nullptr ? (::System::String*)__t1 : ::System::AppContext::get_BaseDirectory(); }()));
    return this;
}

auto ::ProjectZ::LocalPlatformFileSystem::PackagedAssetExists(::System::String* path) -> bool {
    return ::System::IO::File::Exists(this->ToPath(path));
}

auto ::ProjectZ::LocalPlatformFileSystem::PackagedAssetDirectoryExists(::System::String* path) -> bool {
    return ::System::IO::Directory::Exists(this->ToPath(path));
}

auto ::ProjectZ::LocalPlatformFileSystem::OpenPackagedAsset(::System::String* path) -> ::System::IO::Stream* {
    return static_cast<::System::IO::Stream*>(::System::IO::File::Open(this->ToPath(path), static_cast<::System::IO::FileMode>(3), static_cast<::System::IO::FileAccess>(1), static_cast<::System::IO::FileShare>(1)));
}

auto ::ProjectZ::LocalPlatformFileSystem::ListPackagedAssets(::System::String* directory) -> ::System::Array<::System::String*>* {
    ::System::String* path = this->ToPath(directory);
    return (::System::IO::Directory::Exists(path) ? ::System::Linq::Enumerable::ToArray<::System::String*>(::System::Linq::Enumerable::Where<::System::String*>(::System::Linq::Enumerable::Select<::System::String*, ::System::String*>(static_cast<::System::Collections::Generic::IEnumerable<::System::String*>*>(::System::IO::Directory::GetFileSystemEntries(path)), ::System::Delegate<::System::String*(::System::String*)>::Method((intptr_t)1, nullptr, [](::System::String* __a0) -> ::System::String* { return ::System::IO::Path::GetFileName(__a0); })), ::System::Delegate<bool(::System::String*)>::New({}, [=](::System::String* name) -> bool
        {
            return (!::System::String::IsNullOrEmpty(name));
        }))) : ::System::Array<::System::String*>::Of({}));
}

auto ::ProjectZ::LocalPlatformFileSystem::ToPath(::System::String* path) -> ::System::String* {
    ::System::String* relativePath = path->TrimStart(::System::Array<char16_t>::Of({(char16_t)47, (char16_t)92}))->Replace((char16_t)47, ::System::IO::Path::DirectorySeparatorChar)->Replace((char16_t)92, ::System::IO::Path::DirectorySeparatorChar);
    return ::System::IO::Path::GetFullPath(::System::IO::Path::Combine(this->_baseDirectory, relativePath));
}

auto ::ProjectZ::LocalUserDataPaths::__ctor(::System::String* userDataRoot) -> ::ProjectZ::LocalUserDataPaths* {
    ::System::String* workingDirectory = ::System::AppContext::get_BaseDirectory();
    bool portable = ::System::IO::File::Exists(::System::IO::Path::Combine(workingDirectory, __S(3768)));
    this->set_UserDataRoot(([&]() -> ::System::String* { auto __t1 = userDataRoot; return __t1 != nullptr ? (::System::String*)__t1 : (portable ? workingDirectory : ::System::IO::Path::Combine(::System::Environment::GetFolderPath(static_cast<::System::Environment_SpecialFolder>(28)), __S(3769))); }()));
    this->set_ModsRoot(((!::System::String::IsNullOrEmpty(::System::Environment::GetEnvironmentVariable(__S(3770)))) ? ::System::IO::Path::Combine(::System::Environment::GetFolderPath(static_cast<::System::Environment_SpecialFolder>(28)), __S(3769), __S(3771)) : ::System::IO::Path::Combine(workingDirectory, __S(3771))));
    return this;
}

auto ::ProjectZ::LocalUserDataPaths::get_DefaultMapThreadLoad() -> bool {
    return true;
}

auto ::ProjectZ::LocalUserDataPaths::get_ShouldCreateModsDirs() -> bool {
    return true;
}

auto ::ProjectZ::LocalUserDataPaths::get_InternalModsRoot() -> ::System::String* {
    return nullptr;
}

auto ::ProjectZ::LocalUserDataPaths::get_SaveDirectory() -> ::System::String* {
    return ::System::IO::Path::Combine(this->get_UserDataRoot(), __S(3772));
}

auto ::ProjectZ::LocalUserDataPaths::get_SettingsFilePath() -> ::System::String* {
    return ::System::IO::Path::Combine(this->get_UserDataRoot(), __S(3773));
}

auto ::ProjectZ::LocalUserDataPaths::get_AdvancedFilePath() -> ::System::String* {
    return ::System::IO::Path::Combine(this->get_UserDataRoot(), __S(3774));
}

auto ::ProjectZ::LocalUserDataPaths::get_AchievementsFilePath() -> ::System::String* {
    return ::System::IO::Path::Combine(this->get_UserDataRoot(), __S(3518));
}

auto ::ProjectZ::UnavailableSharedSaveService::RequestAccess() -> void {
}

auto ::ProjectZ::UnavailableSharedSaveService::CopyFile(::System::String* sourcePath, ::System::String* destinationPath) -> void {
    ::System::throw_expr(static_cast<::System::Exception*>(::System::gc_new<::System::PlatformNotSupportedException>()));
}

auto ::ProjectZ::UnavailableSharedSaveService::FileExists(::System::String* path) -> bool {
    return false;
}

auto ::ProjectZ::UnavailableSharedSaveService::DeleteFile(::System::String* path) -> void {
    ::System::throw_expr(static_cast<::System::Exception*>(::System::gc_new<::System::PlatformNotSupportedException>()));
}

auto ::ProjectZ::UnavailableSharedSaveService::EnsureDirectory(::System::String* path) -> void {
    ::System::throw_expr(static_cast<::System::Exception*>(::System::gc_new<::System::PlatformNotSupportedException>()));
}

auto ::ProjectZ::UnavailableSharedSaveService::GetLastWriteTimeUtc(::System::String* path) -> ::System::DateTime {
    return ::System::throw_expr(static_cast<::System::Exception*>(::System::gc_new<::System::PlatformNotSupportedException>()));
}

auto ::ProjectZ::UnavailableSharedSaveService::get_IsSupported() -> bool {
    return false;
}

auto ::ProjectZ::UnavailableSharedSaveService::get_HasAccess() -> bool {
    return false;
}

auto ::ProjectZ::UnavailableSharedSaveService::get_SharedSaveDirectory() -> ::System::String* {
    return nullptr;
}

auto ::ProjectZ::UnavailableSharedSaveService::get_SharedRootDirectory() -> ::System::String* {
    return nullptr;
}

auto ::ProjectZ::NullPlatformInput::IsButtonDown(::ProjectZ::InGame::Controls::CButtons button) -> bool {
    return false;
}

auto ::ProjectZ::NullPlatformInput::WasButtonPressed(::ProjectZ::InGame::Controls::CButtons button) -> bool {
    return false;
}

auto ::ProjectZ::NullPlatformInput::WasButtonReleased(::ProjectZ::InGame::Controls::CButtons button) -> bool {
    return false;
}

auto ::ProjectZ::NullPlatformInput::ConsumeSelectPressed() -> bool {
    return false;
}

auto ::ProjectZ::NullPlatformInput::BeginFrame() -> void {
}

auto ::ProjectZ::NullPlatformInput::TryGetRawMouseClientOffset(::Microsoft::Xna::Framework::Game* game, ::Microsoft::Xna::Framework::Point& offset) -> bool {
    (offset = ::Microsoft::Xna::Framework::Point::get_Zero());
    return false;
}

auto ::ProjectZ::NullPlatformInput::get_HasTouchInput() -> bool {
    return false;
}

auto ::ProjectZ::NullPlatformInput::get_Touches() -> ::System::Collections::Generic::IReadOnlyList<::ProjectZ::PlatformTouch>* {
    return ::System::gc_new<::System::Collections::Generic::List<::ProjectZ::PlatformTouch>>(std::initializer_list<::ProjectZ::PlatformTouch>{});
}

auto ::ProjectZ::NullPlatformInput::get_RightStick() -> ::Microsoft::Xna::Framework::Vector2 {
    return ::Microsoft::Xna::Framework::Vector2::get_Zero();
}

auto ::ProjectZ::NullTextInputService::SetEnabled(bool enabled) -> void {
}

auto ::ProjectZ::NullTextInputService::OnGameActivated() -> void {
}

auto ::ProjectZ::DefaultPlatformWindow::__ctor(bool supportsFullscreenConfiguration, bool supportsInactiveWindowInput, bool forceFullscreen) -> ::ProjectZ::DefaultPlatformWindow* {
    this->set_SupportsFullscreenConfiguration(supportsFullscreenConfiguration);
    this->set_SupportsInactiveWindowInput(supportsInactiveWindowInput);
    this->set_ForceFullscreen(forceFullscreen);
    return this;
}

auto ::ProjectZ::GraphicsCapabilities::__ctor(bool usePresentationParametersForSize, bool canCreateGraphicsResourcesOnWorkerThread, bool supportsBlendFunctionMax, bool useAnisotropicFiltering, bool needsPreferredBackBufferSynchronization) -> ::ProjectZ::GraphicsCapabilities* {
    this->set_UsePresentationParametersForSize(usePresentationParametersForSize);
    this->set_NeedsPreferredBackBufferSynchronization(needsPreferredBackBufferSynchronization);
    this->set_CanCreateGraphicsResourcesOnWorkerThread(canCreateGraphicsResourcesOnWorkerThread);
    this->set_SupportsBlendFunctionMax(supportsBlendFunctionMax);
    this->set_UseAnisotropicFiltering(useAnisotropicFiltering);
    return this;
}

auto ::ProjectZ::PlatformPresentation::__ctor(int32_t minimumHeight, bool useCompactMenus, bool useFullWindowHud, int32_t defaultSequenceScaleAmplify) -> ::ProjectZ::PlatformPresentation* {
    this->set_MinimumHeight(minimumHeight);
    this->set_UseCompactMenus(useCompactMenus);
    this->set_UseFullWindowHud(useFullWindowHud);
    this->set_DefaultSequenceScaleAmplify(defaultSequenceScaleAmplify);
    return this;
}

auto ::ProjectZ::UnavailableFileDialogService::TryOpen(::System::String* extension, ::System::String* defaultPath, ::System::String*& path) -> bool {
    (path = static_cast<::System::String*>(nullptr));
    return false;
}

auto ::ProjectZ::UnavailableFileDialogService::TrySave(::System::String* extension, ::System::String* defaultPath, ::System::String*& path) -> bool {
    (path = static_cast<::System::String*>(nullptr));
    return false;
}

auto ::ProjectZ::UnavailableFileDialogService::OpenMultiple(::System::String* extension) -> ::System::Collections::Generic::IReadOnlyList<::System::String*>* {
    return ::System::gc_new<::System::Collections::Generic::List<::System::String*>>(std::initializer_list<::System::String*>{});
}

auto ::ProjectZ::UnavailablePhotoPrintService::GetPrinters() -> ::System::Collections::Generic::IReadOnlyList<::System::String*>* {
    return ::System::gc_new<::System::Collections::Generic::List<::System::String*>>(std::initializer_list<::System::String*>{});
}

auto ::ProjectZ::UnavailablePhotoPrintService::Print(::System::String* printerName, ::ProjectZ::PhotoPrintJob job, ::System::Delegate<void(bool, ::System::String*)>* onComplete) -> void {
    ([&]() { auto __t1 = onComplete; if (__t1 != nullptr) __t1->Invoke(false, __S(3775)); }());
}

auto ::ProjectZ::UnavailablePhotoPrintService::get_IsSupported() -> bool {
    return false;
}

auto ::ProjectZ::UnavailablePhotoPrintService::get_DefaultPrinter() -> ::System::String* {
    return nullptr;
}

