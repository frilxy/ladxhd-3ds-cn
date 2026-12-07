// Generated. Do not edit.
#include "types_impl.h"
#ifdef __3DS__
#include <3ds.h>
namespace dual { float zoomForStep(int step); }   // 3DS port (hand edit) [zoom15]
namespace System::gc { void memLogLine(const char*); }
namespace {
// Boot profiling: logs each LoadContentThreaded phase to sdmc:/3ds/ladxhd/memlog.txt.
struct BootPhase {
    const char* name; u64 t0;
    explicit BootPhase(const char* n) : name(n), t0(svcGetSystemTick()) {}
    ~BootPhase() {
        char b[96];
        std::snprintf(b, sizeof b, "[boot] %s %u ms", name, (unsigned)((svcGetSystemTick() - t0) / CPU_TICKS_PER_MSEC));
        ::System::gc::memLogLine(b);
    }
};
}
#define BOOT_PHASE(n, stmt) { BootPhase __bp(n); stmt; }
#else
#define BOOT_PHASE(n, stmt) { stmt; }
#endif
// ---- Game1.cs
auto ::ProjectZ::Game1::__ctor(bool editorMode, bool loadSave, int32_t loadSlot) -> ::ProjectZ::Game1* {
    this->_fpsCounter = (::System::gc_alloc<::ProjectZ::Base::SimpleFps>())->__ctor();
    this->max_game_scale = 20;
    this->background_input = false;
    this->editor_mode = false;
    this->pixel_grid_alpha = 0.2f;
    this->::Microsoft::Xna::Framework::Game::__ctor();
    (this->Exiting = ::System::Delegate_Combine(this->Exiting, ([&]() { auto __t1 = this; return ::System::Delegate<void(::System::Object*, ::Microsoft::Xna::Framework::ExitingEventArgs*)>::Method((intptr_t)2319, __t1, [__t1](::System::Object* __a0, ::Microsoft::Xna::Framework::ExitingEventArgs* __a1) -> void { __t1->OnGameExiting(__a0, __a1); }); }())));
    (this->_requestedEditorMode = editorMode);
    (::ProjectZ::Game1::Graphics = ::System::gc_new<::Microsoft::Xna::Framework::GraphicsDeviceManager>(static_cast<::Microsoft::Xna::Framework::Game*>(this)));
    ::ProjectZ::Game1::Graphics->set_GraphicsProfile(static_cast<::Microsoft::Xna::Framework::Graphics::GraphicsProfile>(1));
    ::ProjectZ::Game1::Graphics->set_PreferredBackBufferWidth((::ProjectZ::InGame::Things::Values::MinWidth * 3));
    ::ProjectZ::Game1::Graphics->set_PreferredBackBufferHeight((::ProjectZ::InGame::Things::Values::get_MinHeight() * 3));
    ::ProjectZ::Game1::Graphics->ApplyChanges();
    (::ProjectZ::Game1::AutoLoadSave = loadSave);
    (::ProjectZ::Game1::AutoLoadSlot = loadSlot);
    this->get_Content()->set_RootDirectory(__S(377));
    return this;
}

auto ::ProjectZ::Game1::Initialize() -> void {
    (::ProjectZ::Game1::Instance = this);
    ::ProjectZ::InGame::Things::ModFile::LoadAdvancedCache();
    (::ProjectZ::Game1::EditorManager = dynamic_cast<::ProjectZ::IEditorManager*>(this->get_Services()->GetService(::System::TypeOf<::ProjectZ::IEditorManager>())));
    ::ProjectZ::Game1::set_PlatformFileSystem(([&]() -> ::ProjectZ::IPlatformFileSystem* { auto __t1 = ::System::cast<::ProjectZ::IPlatformFileSystem>(this->get_Services()->GetService(::System::TypeOf<::ProjectZ::IPlatformFileSystem>())); return __t1 != nullptr ? (::ProjectZ::IPlatformFileSystem*)__t1 : ::ProjectZ::Game1::get_PlatformFileSystem(); }()));
    ::ProjectZ::Game1::set_UserDataPaths(([&]() -> ::ProjectZ::IUserDataPaths* { auto __t2 = ::System::cast<::ProjectZ::IUserDataPaths>(this->get_Services()->GetService(::System::TypeOf<::ProjectZ::IUserDataPaths>())); return __t2 != nullptr ? (::ProjectZ::IUserDataPaths*)__t2 : ::ProjectZ::Game1::get_UserDataPaths(); }()));
    ::ProjectZ::Game1::set_SharedSaveService(([&]() -> ::ProjectZ::ISharedSaveService* { auto __t3 = ::System::cast<::ProjectZ::ISharedSaveService>(this->get_Services()->GetService(::System::TypeOf<::ProjectZ::ISharedSaveService>())); return __t3 != nullptr ? (::ProjectZ::ISharedSaveService*)__t3 : ::ProjectZ::Game1::get_SharedSaveService(); }()));
    ::ProjectZ::Game1::set_PlatformInput(([&]() -> ::ProjectZ::IPlatformInput* { auto __t4 = ::System::cast<::ProjectZ::IPlatformInput>(this->get_Services()->GetService(::System::TypeOf<::ProjectZ::IPlatformInput>())); return __t4 != nullptr ? (::ProjectZ::IPlatformInput*)__t4 : ::ProjectZ::Game1::get_PlatformInput(); }()));
    ::ProjectZ::Game1::set_TextInputService(([&]() -> ::ProjectZ::ITextInputService* { auto __t5 = ::System::cast<::ProjectZ::ITextInputService>(this->get_Services()->GetService(::System::TypeOf<::ProjectZ::ITextInputService>())); return __t5 != nullptr ? (::ProjectZ::ITextInputService*)__t5 : ::ProjectZ::Game1::get_TextInputService(); }()));
    ::ProjectZ::Game1::set_PlatformWindow(([&]() -> ::ProjectZ::IPlatformWindow* { auto __t6 = ::System::cast<::ProjectZ::IPlatformWindow>(this->get_Services()->GetService(::System::TypeOf<::ProjectZ::IPlatformWindow>())); return __t6 != nullptr ? (::ProjectZ::IPlatformWindow*)__t6 : ::ProjectZ::Game1::get_PlatformWindow(); }()));
    ::ProjectZ::Game1::set_PlatformWindowLifecycle(dynamic_cast<::ProjectZ::IPlatformWindowLifecycle*>(this->get_Services()->GetService(::System::TypeOf<::ProjectZ::IPlatformWindowLifecycle>())));
    ::ProjectZ::Game1::set_GraphicsCapabilities(([&]() -> ::ProjectZ::IGraphicsCapabilities* { auto __t7 = ::System::cast<::ProjectZ::IGraphicsCapabilities>(this->get_Services()->GetService(::System::TypeOf<::ProjectZ::IGraphicsCapabilities>())); return __t7 != nullptr ? (::ProjectZ::IGraphicsCapabilities*)__t7 : ::ProjectZ::Game1::get_GraphicsCapabilities(); }()));
    ::ProjectZ::Game1::set_PlatformPresentation(([&]() -> ::ProjectZ::IPlatformPresentation* { auto __t8 = ::System::cast<::ProjectZ::IPlatformPresentation>(this->get_Services()->GetService(::System::TypeOf<::ProjectZ::IPlatformPresentation>())); return __t8 != nullptr ? (::ProjectZ::IPlatformPresentation*)__t8 : ::ProjectZ::Game1::get_PlatformPresentation(); }()));
    ::ProjectZ::Game1::set_FileDialogService(([&]() -> ::ProjectZ::IFileDialogService* { auto __t9 = ::System::cast<::ProjectZ::IFileDialogService>(this->get_Services()->GetService(::System::TypeOf<::ProjectZ::IFileDialogService>())); return __t9 != nullptr ? (::ProjectZ::IFileDialogService*)__t9 : ::ProjectZ::Game1::get_FileDialogService(); }()));
    ::ProjectZ::Game1::set_PhotoPrintService(([&]() -> ::ProjectZ::IPhotoPrintService* { auto __t10 = ::System::cast<::ProjectZ::IPhotoPrintService>(this->get_Services()->GetService(::System::TypeOf<::ProjectZ::IPhotoPrintService>())); return __t10 != nullptr ? (::ProjectZ::IPhotoPrintService*)__t10 : ::ProjectZ::Game1::get_PhotoPrintService(); }()));
    (this->_usesFixedBackBuffer = (this->get_Services()->GetService(::System::TypeOf<::ProjectZ::IPlatformDisplayConfiguration>()) != static_cast<::System::Object*>(nullptr)));
    (::ProjectZ::Game1::GameManager = (::System::gc_alloc<::ProjectZ::InGame::Things::GameManager>())->__ctor());
    ::ProjectZ::Game1::get_TextInputService()->SetEnabled(false);
    (this->Activated = ::System::Delegate_Combine(this->Activated, ::System::Delegate<void(::System::Object*, ::System::EventArgs*)>::New({}, [=](::System::Object* _, ::System::EventArgs* __d1) -> void
        {
            ::ProjectZ::Game1::get_TextInputService()->OnGameActivated();
            return;
        })));
    { auto __t11 = ::ProjectZ::Game1::get_PlatformWindowLifecycle(); if (__t11 != nullptr) { __t11->Initialize(this); } };
    ::ProjectZ::InGame::Things::ModFile::Parse(::System::IO::Path::Combine(::ProjectZ::InGame::Things::Values::get_PathLAHDMods(), __S(3750)), static_cast<::System::Object*>(this));
#ifdef __3DS__
    // 3DS port (hand edit): modern camera zoom steps 1x, 2x, 3x + Auto on the 400x240
    // top screen ([zoom15]: step -> scale in dual::zoomForStep).
    if (this->max_game_scale > 3) this->max_game_scale = 3;
#endif
    (::ProjectZ::Game1::MaxGameScale = this->max_game_scale);
    (::ProjectZ::Game1::PixelGridAlpha = this->pixel_grid_alpha);
    (::ProjectZ::InGame::Things::GameSettings::GameScale = (this->max_game_scale + 1));
    (::ProjectZ::InGame::Things::GameSettings::SeqScaleAmplify = ::ProjectZ::Game1::get_PlatformPresentation()->get_DefaultSequenceScaleAmplify());
    (::ProjectZ::Game1::EditorMode = (this->_requestedEditorMode || this->editor_mode));
    (::ProjectZ::InGame::Things::GameSettings::ThreadMapLoad = ::ProjectZ::Game1::get_UserDataPaths()->get_DefaultMapThreadLoad());
    ::System::Object* __t12{};
    ::ProjectZ::IPlatformDisplayConfiguration* display{};
    if ((((display = dynamic_cast<::ProjectZ::IPlatformDisplayConfiguration*>((__t12 = this->get_Services()->GetService(::System::TypeOf<::ProjectZ::IPlatformDisplayConfiguration>())))) != nullptr)))
    {
        int32_t preferredWidth = display->get_PreferredBackBufferWidth();
        int32_t preferredHeight = display->get_PreferredBackBufferHeight();
        if (((preferredWidth <= 0) || (preferredHeight <= 0)))
        {
            ::Microsoft::Xna::Framework::Graphics::DisplayMode* displayMode = ::Microsoft::Xna::Framework::Graphics::GraphicsAdapter::get_DefaultAdapter()->get_CurrentDisplayMode();
            (preferredWidth = displayMode->get_Width());
            (preferredHeight = displayMode->get_Height());
        }
        if (((preferredWidth > 0) && (preferredHeight > 0)))
        {
            ::ProjectZ::Game1::Graphics->set_PreferredBackBufferWidth(preferredWidth);
            ::ProjectZ::Game1::Graphics->set_PreferredBackBufferHeight(preferredHeight);
            ::ProjectZ::Game1::Graphics->ApplyChanges();
        }
    }
    this->::Microsoft::Xna::Framework::Game::Initialize();
}

auto ::ProjectZ::Game1::LoadContent() -> void {
    if (::ProjectZ::Game1::get_UserDataPaths()->get_ShouldCreateModsDirs())
    {
        ::System::IO::Directory::CreateDirectory(::ProjectZ::InGame::Things::Values::get_PathMods());
        ::System::IO::Directory::CreateDirectory(::ProjectZ::InGame::Things::Values::get_PathAnimationMods());
        ::System::IO::Directory::CreateDirectory(::ProjectZ::InGame::Things::Values::get_PathDungeonMods());
        ::System::IO::Directory::CreateDirectory(::ProjectZ::InGame::Things::Values::get_PathGraphicsMods());
        ::System::IO::Directory::CreateDirectory(::ProjectZ::InGame::Things::Values::get_PathMusicMods());
        ::System::IO::Directory::CreateDirectory(::ProjectZ::InGame::Things::Values::get_PathLanguageMods());
        ::System::IO::Directory::CreateDirectory(::ProjectZ::InGame::Things::Values::get_PathLAHDMods());
        ::System::IO::Directory::CreateDirectory(::ProjectZ::InGame::Things::Values::get_PathMapMods());
        ::System::IO::Directory::CreateDirectory(::ProjectZ::InGame::Things::Values::get_PathSoundEffectMods());
    }
    (::ProjectZ::Game1::Graphics->get_GraphicsDevice()->DeviceReset = ::System::Delegate_Combine(::ProjectZ::Game1::Graphics->get_GraphicsDevice()->DeviceReset, ([&]() { auto __t1 = this; return ::System::Delegate<void(::System::Object*, ::System::EventArgs*)>::Method((intptr_t)2320, __t1, [__t1](::System::Object* __a0, ::System::EventArgs* __a1) -> void { __t1->OnDeviceReset(__a0, __a1); }); }())));
    (::ProjectZ::Game1::SpriteBatch = ::System::gc_new<::Microsoft::Xna::Framework::Graphics::SpriteBatch>(::ProjectZ::Game1::Graphics->get_GraphicsDevice()));
    ::ProjectZ::InGame::Controls::ControlHandler::Initialize();
    this->get_Components()->Add(static_cast<::Microsoft::Xna::Framework::IGameComponent*>((::System::gc_alloc<::ProjectZ::Base::InputHandler>())->__ctor(static_cast<::Microsoft::Xna::Framework::Game*>(this))));
    if (::ProjectZ::Game1::get_PlatformInput()->get_HasTouchInput())
    {
        ::ProjectZ::InGame::Controls::VirtualController::Initialize(::ProjectZ::Game1::Graphics->get_PreferredBackBufferWidth(), ::ProjectZ::Game1::Graphics->get_PreferredBackBufferHeight(), ::System::Nullable<bool>((bool)(true)));
    }
    ::ProjectZ::InGame::SaveLoad::SettingsSaveLoad::LoadSettings();
    { auto __t2 = ::ProjectZ::Game1::get_PlatformWindowLifecycle(); if (__t2 != nullptr) { __t2->ApplySavedSettings(this); } };
    ::ProjectZ::InGame::SaveLoad::AchievementManager::Load();
    ::ProjectZ::InGame::SaveLoad::AchievementManager::SyncWithShared();
    ::ProjectZ::Game1::AudioManager->UpdateSoundEffects();
    BOOT_PHASE("LoadIntro", ::ProjectZ::InGame::Graphics::Resources::LoadIntro(::ProjectZ::Game1::Graphics->get_GraphicsDevice(), this->get_Content()))
    ::ProjectZ::InGame::Graphics::Resources::LoadShaders(this->get_Content());
    BOOT_PHASE("ScreenManager.LoadIntro", ::ProjectZ::Game1::ScreenManager->LoadIntro(this->get_Content()))
    bool threadLoad = (::ProjectZ::InGame::Things::GameSettings::StreamAssets && ::ProjectZ::Game1::get_GraphicsCapabilities()->get_CanCreateGraphicsResourcesOnWorkerThread());
    if (threadLoad)
    {
        ::System::Threading::ThreadPool::QueueUserWorkItem(([&]() { auto __t3 = this; return ::System::Delegate<void(::System::Object*)>::Method((intptr_t)2321, __t3, [__t3](::System::Object* __a0) -> void { __t3->LoadContentThreaded(__a0); }); }()));
    }
    else
    {
        BOOT_PHASE("LoadContentThreaded(total)", this->LoadContentThreaded(static_cast<::System::Object*>(nullptr)))
    }
    BOOT_PHASE("GbsPlayer.LoadFile", ::ProjectZ::Game1::GbsPlayer->LoadFile(::System::IO::Path::Combine(::ProjectZ::InGame::Things::Values::PathDataFolder, __S(371), __S(3751))))
    ::ProjectZ::Game1::GbsPlayer->StartThread();
    this->UpdateFpsSettings();
    ::ProjectZ::InGame::GameObjects::EnemyLives::Initialize();
}

auto ::ProjectZ::Game1::LoadContentThreaded(::System::Object* obj) -> void {
    if (::ProjectZ::Game1::_isExiting)
    {
        return;
    }
    BOOT_PHASE("LoadBlurEffect", ::ProjectZ::InGame::Graphics::Resources::LoadBlurEffect(this->get_Content()))
    BOOT_PHASE("LoadTextures", ::ProjectZ::InGame::Graphics::Resources::LoadTextures(::ProjectZ::Game1::Graphics->get_GraphicsDevice(), this->get_Content()))
    BOOT_PHASE("LoadSounds", ::ProjectZ::InGame::Graphics::Resources::LoadSounds(this->get_Content()))
    BOOT_PHASE("GameManager.Load", ::ProjectZ::Game1::GameManager->Load(this->get_Content()))
    BOOT_PHASE("SetUpGameObjects", ::ProjectZ::InGame::GameObjects::GameObjectTemplates::SetUpGameObjects())
    BOOT_PHASE("ScreenManager.Load", ::ProjectZ::Game1::ScreenManager->Load(this->get_Content()))
    BOOT_PHASE("LanguageManager.Load", ::ProjectZ::Game1::LanguageManager->Load())
    BOOT_PHASE("UiPageManager.Load", ::ProjectZ::Game1::UiPageManager->Load(this->get_Content()))
    if (::ProjectZ::Game1::EditorMode)
    {
        { auto __t1 = ::ProjectZ::Game1::EditorManager; if (__t1 != nullptr) { __t1->SetUpEditorUi(); } };
    }
    // Publish a ready title only after choosing its Chinese or base logo.
    BOOT_PHASE("RefreshDynamicResources", ::ProjectZ::InGame::Graphics::Resources::RefreshDynamicResources())
    (::ProjectZ::Game1::_finishedLoading = true);
}

auto ::ProjectZ::Game1::Update(::Microsoft::Xna::Framework::GameTime* gameTime) -> void {
    { auto __t1 = ::ProjectZ::Game1::get_PlatformWindowLifecycle(); if (__t1 != nullptr) { __t1->Update(this); } };
    if ((!this->_startDelayFinished))
    {
        (this->_startDelayElapsed += (gameTime->get_ElapsedGameTime()).get_TotalSeconds());
        if ((static_cast<::System::Object*>(::ProjectZ::Game1::Graphics->get_GraphicsDevice()) != static_cast<::System::Object*>(nullptr)))
        {
            ::Microsoft::Xna::Framework::Graphics::PresentationParameters* pp = ::ProjectZ::Game1::Graphics->get_GraphicsDevice()->get_PresentationParameters();
            int32_t ppW = (::ProjectZ::Game1::get_GraphicsCapabilities()->get_UsePresentationParametersForSize() ? pp->get_BackBufferWidth() : ((pp->get_BackBufferWidth() > 0) ? pp->get_BackBufferWidth() : (this->get_Window()->get_ClientBounds()).Width));
            int32_t ppH = (::ProjectZ::Game1::get_GraphicsCapabilities()->get_UsePresentationParametersForSize() ? pp->get_BackBufferHeight() : ((pp->get_BackBufferHeight() > 0) ? pp->get_BackBufferHeight() : (this->get_Window()->get_ClientBounds()).Height));
            if (((::ProjectZ::Game1::WindowWidth != ppW) || (::ProjectZ::Game1::WindowHeight != ppH)))
            {
                this->RefreshPresentationSize();
            }
        }
        else
        {
            if (((::ProjectZ::Game1::WindowWidth != (this->get_Window()->get_ClientBounds()).Width) || (::ProjectZ::Game1::WindowHeight != (this->get_Window()->get_ClientBounds()).Height)))
            {
                this->RefreshPresentationSize();
            }
        }
        if ((this->_startDelayElapsed < 1.5))
        {
            return;
        }
        (this->_startDelayFinished = true);
    }
    if (this->_firstFrameDrawn)
    {
        { auto __t2 = ::ProjectZ::Game1::get_PlatformWindowLifecycle(); if (__t2 != nullptr) { __t2->ApplyInitialFullscreen(this); } };
    }
    if ((!this->background_input))
    {
        (::ProjectZ::Game1::WasActive = this->get_IsActive());
    }
    else
    {
        (::ProjectZ::Game1::WasActive = true);
    }
    this->set_IsMouseVisible((::ProjectZ::Game1::EditorMode && ::ProjectZ::Game1::EditorOpen));
    ::ProjectZ::Game1::AudioManager->HandleInactiveWindow(this->get_IsActive());
    this->_fpsCounter->Update(gameTime);
    if ((::ProjectZ::Game1::_finishedLoading && (!::ProjectZ::Game1::_initRenderTargets)))
    {
        (::ProjectZ::Game1::_initRenderTargets = true);
        (::ProjectZ::Game1::WindowWidth = 0);
        (::ProjectZ::Game1::WindowHeight = 0);
        (::ProjectZ::Game1::WindowWidthEnd = 0);
        (::ProjectZ::Game1::WindowHeightEnd = 0);
    }
    if ((::ProjectZ::Game1::get_GraphicsCapabilities()->get_UsePresentationParametersForSize() && (static_cast<::System::Object*>(::ProjectZ::Game1::Graphics->get_GraphicsDevice()) != static_cast<::System::Object*>(nullptr))))
    {
        ::Microsoft::Xna::Framework::Graphics::PresentationParameters* pp = ::ProjectZ::Game1::Graphics->get_GraphicsDevice()->get_PresentationParameters();
        if (((::ProjectZ::Game1::WindowWidth != pp->get_BackBufferWidth()) || (::ProjectZ::Game1::WindowHeight != pp->get_BackBufferHeight())))
        {
            this->RefreshPresentationSize();
        }
    }
    else
    {
        if (((::ProjectZ::Game1::WindowWidth != (this->get_Window()->get_ClientBounds()).Width) || (::ProjectZ::Game1::WindowHeight != (this->get_Window()->get_ClientBounds()).Height)))
        {
            this->RefreshPresentationSize();
        }
    }
    if (::ProjectZ::Game1::ScaleChanged)
    {
        this->UpdateScale();
    }
    if (::ProjectZ::Game1::FpsSettingChanged)
    {
        this->UpdateFpsSettings();
        (::ProjectZ::Game1::FpsSettingChanged = false);
    }
    if (::ProjectZ::Game1::get_PlatformInput()->get_HasTouchInput())
    {
        ::ProjectZ::InGame::Controls::VirtualController::Update();
    }
    ::ProjectZ::InGame::Controls::ControlHandler::Update();
    this->UpdateRenderTargets();
    if (::ProjectZ::Game1::_finishedLoading)
    {
        if ((::ProjectZ::Game1::EditorMode && (static_cast<::System::Object*>(::ProjectZ::Game1::EditorManager) != static_cast<::System::Object*>(nullptr))))
        {
            ::ProjectZ::Game1::UiManager->Update();
            ::ProjectZ::Game1::EditorManager->EditorUpdate(gameTime);
        }
        ::ProjectZ::Game1::UiManager->set_CurrentScreen(__S(0));
        ::ProjectZ::Game1::UiPageManager->Update(gameTime);
    }
    if (((::ProjectZ::Game1::EditorMode && ::ProjectZ::Game1::_finishedLoading) && ::ProjectZ::Base::InputHandler::KeyPressed(::ProjectZ::Game1::DebugToggleText)))
    {
        (::ProjectZ::Game1::ShowDebugText = (!::ProjectZ::Game1::ShowDebugText));
    }
    if ((!::ProjectZ::Game1::DebugStepper))
    {
        (::ProjectZ::Game1::TimeMultiplier = ((static_cast<float>((gameTime->get_ElapsedGameTime()).get_Ticks()) / 166667.0f) * ::ProjectZ::Game1::DebugTimeScale));
        (::ProjectZ::Game1::TotalGameTimeLast = ::ProjectZ::Game1::TotalGameTime);
        if ((::ProjectZ::Game1::TimeMultiplier > 2.0f))
        {
            (::ProjectZ::Game1::TimeMultiplier = 2.0f);
            (::ProjectZ::Game1::DeltaTime = ((::ProjectZ::Game1::TimeMultiplier * 1000.0f) / 60.0f));
            (::ProjectZ::Game1::TotalTime += ((static_cast<double>(::ProjectZ::Game1::TimeMultiplier) * 1000.0) / 60.0));
            (::ProjectZ::Game1::DebugText = ::System::String::Concat(::ProjectZ::Game1::DebugText, __S(3752)));
            if (::ProjectZ::Game1::UpdateGame)
            {
                (::ProjectZ::Game1::TotalGameTime += ((static_cast<double>(::ProjectZ::Game1::TimeMultiplier) * 1000.0) / 60.0));
            }
        }
        else
        {
            (::ProjectZ::Game1::DeltaTime = (static_cast<float>((gameTime->get_ElapsedGameTime()).get_TotalMilliseconds()) * ::ProjectZ::Game1::DebugTimeScale));
            (::ProjectZ::Game1::TotalTime += ((gameTime->get_ElapsedGameTime()).get_TotalMilliseconds() * static_cast<double>(::ProjectZ::Game1::DebugTimeScale)));
            if (::ProjectZ::Game1::UpdateGame)
            {
                (::ProjectZ::Game1::TotalGameTime += ((gameTime->get_ElapsedGameTime()).get_TotalMilliseconds() * static_cast<double>(::ProjectZ::Game1::DebugTimeScale)));
            }
        }
    }
    (::ProjectZ::Game1::UpdateGame = true);
    if (((!::ProjectZ::Game1::DebugStepper) || ::ProjectZ::Base::InputHandler::KeyPressed(static_cast<::Microsoft::Xna::Framework::Input::Keys>(77))))
    {
        ::ProjectZ::Game1::ScreenManager->Update(gameTime);
    }
    ::ProjectZ::Game1::GbsPlayer->Pump();
    if ((::ProjectZ::Game1::_finishedLoading && ::ProjectZ::Game1::ShowDebugText))
    {
        (::ProjectZ::Game1::DebugText = ::System::String::Concat(::ProjectZ::Game1::DebugText, this->_fpsCounter->Msg));
        ::ProjectZ::Game1::_avgTotalMs->AddValue((gameTime->get_ElapsedGameTime()).get_TotalMilliseconds());
        ::ProjectZ::Game1::_avgTimeMult->AddValue(static_cast<double>(::ProjectZ::Game1::TimeMultiplier));
        (::ProjectZ::Game1::DebugText = ::System::String::Concat(::ProjectZ::Game1::DebugText, ::System::String::Concat(::System::String::Concat(::System::String::Concat(::System::String::Concat({__S(3753), ::System::ToStrF(::ProjectZ::Game1::_avgTotalMs->Average, __S(2), 6)}), ::System::String::Concat({__S(3754), ::System::ToStrF(::ProjectZ::Game1::_avgTimeMult->Average, __S(2), 6)})), ::System::String::Concat({__S(3755), ::System::ToStr(::ProjectZ::Game1::DebugTimeScale)})), ::System::String::Concat({__S(3756), ::System::ToStr(::ProjectZ::Game1::TotalGameTime)}))));
        (::ProjectZ::Game1::DebugText = ::System::String::Concat(::ProjectZ::Game1::DebugText, ::System::String::Concat(__S(3757), ::System::ToStr(::ProjectZ::Game1::GameManager->SaveManager->get_HistoryEnabled()))));
        if ((static_cast<::System::Object*>(::ProjectZ::InGame::Map::MapManager::ObjLink) != static_cast<::System::Object*>(nullptr)))
        {
            ::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition* pos = ::ProjectZ::InGame::Map::MapManager::ObjLink->EntityPosition;
            (::ProjectZ::Game1::DebugText = ::System::String::Concat(::ProjectZ::Game1::DebugText, ::System::String::Concat(__S(3758), ::System::ToStr(pos->get_X()))));
            (::ProjectZ::Game1::DebugText = ::System::String::Concat(::ProjectZ::Game1::DebugText, ::System::String::Concat(__S(3759), ::System::ToStr(pos->get_Y()))));
            (::ProjectZ::Game1::DebugText = ::System::String::Concat(::ProjectZ::Game1::DebugText, ::System::String::Concat(__S(3760), ::System::ToStr(pos->Z))));
            (::ProjectZ::Game1::DebugText = ::System::String::Concat(::ProjectZ::Game1::DebugText, ::System::String::Concat(__S(3761), ::System::ToStr(::ProjectZ::InGame::Map::MapManager::ObjLink->CurrentState))));
        }
    }
    this->::Microsoft::Xna::Framework::Game::Update(gameTime);
}

auto ::ProjectZ::Game1::Draw(::Microsoft::Xna::Framework::GameTime* gameTime) -> void {
    PROFZ(0);
    if ((!this->_startDelayFinished))
    {
        ::ProjectZ::Game1::Graphics->get_GraphicsDevice()->Clear(::Microsoft::Xna::Framework::Color::get_Black());
        return;
    }
    (this->_firstFrameDrawn = true);
    this->_fpsCounter->CountDraw();
    (::ProjectZ::InGame::Screens::IntroScreen::PixelGridRequested = false);
    { PROFZ(1); ::ProjectZ::Game1::ScreenManager->DrawRT(::ProjectZ::Game1::SpriteBatch); }
#ifndef __3DS__
    if ((static_cast<::System::Object*>(::ProjectZ::Game1::MainRenderTarget) == static_cast<::System::Object*>(nullptr)))
    {
        ::ProjectZ::Game1::Graphics->get_GraphicsDevice()->Clear(::Microsoft::Xna::Framework::Color::get_CadetBlue());
        ::ProjectZ::Game1::ScreenManager->Draw(::ProjectZ::Game1::SpriteBatch);
        return;
    }
    ::ProjectZ::Game1::Graphics->get_GraphicsDevice()->SetRenderTarget(::ProjectZ::Game1::MainRenderTarget);
#else
    // 3DS: the top screen is exactly the size of MainRenderTarget and _finalRenderTarget and no
    // post effect (pixel grid, color correction, UI blur) exists there, so the screens draw
    // straight to the back buffer. This removes two full screen copies, three clears and the
    // five blur passes per frame (each clear after a draw submits a GPU command list).
    ::ProjectZ::Game1::Graphics->get_GraphicsDevice()->SetRenderTarget(static_cast<::Microsoft::Xna::Framework::Graphics::RenderTarget2D*>(nullptr));
#endif
    ::ProjectZ::Game1::Graphics->get_GraphicsDevice()->Clear(::Microsoft::Xna::Framework::Color::get_CadetBlue());
    { PROFZ(2); ::ProjectZ::Game1::ScreenManager->Draw(::ProjectZ::Game1::SpriteBatch); }
    PROFZ(4);
    bool blurDisabled = ::ProjectZ::InGame::Things::GameSettings::DisableUiBlur;
    float blurParameter = (blurDisabled ? 0.0f : 1.0f);
#ifndef __3DS__   // 3DS: no UI blur (effects are not implemented, the blurred copy was never sampled), no final/back buffer copies and no effect parameters
    if ((!blurDisabled))
    {
        PROFZ(3); this->BlurImage();
    }
    ::ProjectZ::Game1::Graphics->get_GraphicsDevice()->SetRenderTarget(static_cast<::Microsoft::Xna::Framework::Graphics::RenderTarget2D*>(nullptr));
    ::ProjectZ::Game1::Graphics->get_GraphicsDevice()->Clear(::Microsoft::Xna::Framework::Color::get_Black());
    ::Microsoft::Xna::Framework::Graphics::Viewport backBufferViewport = ::ProjectZ::Game1::Graphics->get_GraphicsDevice()->get_Viewport();
    ::ProjectZ::Game1::Graphics->get_GraphicsDevice()->SetRenderTarget(::ProjectZ::Game1::_finalRenderTarget);
    ::ProjectZ::Game1::Graphics->get_GraphicsDevice()->Clear(::Microsoft::Xna::Framework::Color::get_Black());
    int32_t finalWidth = ::ProjectZ::Game1::_finalRenderTarget->get_Width();
    int32_t finalHeight = ::ProjectZ::Game1::_finalRenderTarget->get_Height();
    bool introGrid = ::ProjectZ::InGame::Screens::IntroScreen::PixelGridRequested;
    bool drawPixelGrid = ((((!::ProjectZ::Game1::EditorOpen) && ::ProjectZ::InGame::Things::GameSettings::PixelSnapping) && ::ProjectZ::InGame::Things::GameSettings::PixelGrid) && (::ProjectZ::Game1::InProgress || introGrid));
    if (drawPixelGrid)
    {
        float gridScale = (introGrid ? ::ProjectZ::InGame::Screens::IntroScreen::PixelGridScale : ::ProjectZ::InGame::Map::MapManager::Camera->Scale);
        ::Microsoft::Xna::Framework::Vector2 gridOffset = (introGrid ? ::ProjectZ::InGame::Screens::IntroScreen::PixelGridOffset : ::ProjectZ::InGame::Map::MapManager::Camera->get_PixelGridOffset());
        { auto __t1 = ::ProjectZ::InGame::Graphics::Resources::PixelGrid; if (__t1 != nullptr) { { auto __t2 = __t1->get_Parameters()->get_Item(__S(45)); if (__t2 != nullptr) { __t2->SetValue(::Microsoft::Xna::Framework::Vector2((static_cast<float>(finalWidth) / gridScale), (static_cast<float>(finalHeight) / gridScale))); } }; } };
        { auto __t3 = ::ProjectZ::InGame::Graphics::Resources::PixelGrid; if (__t3 != nullptr) { { auto __t4 = __t3->get_Parameters()->get_Item(__S(46)); if (__t4 != nullptr) { __t4->SetValue(this->pixel_grid_alpha); } }; } };
        { auto __t5 = ::ProjectZ::InGame::Graphics::Resources::PixelGrid; if (__t5 != nullptr) { { auto __t6 = __t5->get_Parameters()->get_Item(__S(47)); if (__t6 != nullptr) { __t6->SetValue(gridOffset); } }; } };
    }
    ::Microsoft::Xna::Framework::Graphics::Effect* doPixelGrid = (drawPixelGrid ? ::ProjectZ::InGame::Graphics::Resources::PixelGrid : static_cast<::Microsoft::Xna::Framework::Graphics::Effect*>(nullptr));
    ::ProjectZ::Game1::SpriteBatch->Begin(static_cast<::Microsoft::Xna::Framework::Graphics::SpriteSortMode>(0), ::Microsoft::Xna::Framework::Graphics::BlendState::Opaque, ::Microsoft::Xna::Framework::Graphics::SamplerState::PointClamp, ::Microsoft::Xna::Framework::Graphics::DepthStencilState::None, ::Microsoft::Xna::Framework::Graphics::RasterizerState::CullNone, doPixelGrid, ::System::Nullable<::Microsoft::Xna::Framework::Matrix>());
    ::ProjectZ::Game1::SpriteBatch->Draw(static_cast<::Microsoft::Xna::Framework::Graphics::Texture2D*>(::ProjectZ::Game1::MainRenderTarget), ::Microsoft::Xna::Framework::Rectangle(0, 0, finalWidth, finalHeight), ::Microsoft::Xna::Framework::Color::get_White());
    ::ProjectZ::Game1::SpriteBatch->End();
    if ((static_cast<::System::Object*>(::ProjectZ::Game1::_renderTarget2) != static_cast<::System::Object*>(nullptr)))
    {
        ::ProjectZ::InGame::Graphics::Resources::BlurEffect->get_Parameters()->get_Item(__S(3762))->SetValue(static_cast<::Microsoft::Xna::Framework::Graphics::Texture*>(::ProjectZ::Game1::_renderTarget2));
        ::ProjectZ::InGame::Graphics::Resources::RoundedCornerBlurEffect->get_Parameters()->get_Item(__S(3762))->SetValue(static_cast<::Microsoft::Xna::Framework::Graphics::Texture*>(::ProjectZ::Game1::_renderTarget2));
    }
    ::Microsoft::Xna::Framework::Graphics::Viewport vp = ::ProjectZ::Game1::Graphics->get_GraphicsDevice()->get_Viewport();
    ::ProjectZ::InGame::Graphics::Resources::BlurEffect->get_Parameters()->get_Item(__S(11))->SetValue((vp).get_Width());
    ::ProjectZ::InGame::Graphics::Resources::BlurEffect->get_Parameters()->get_Item(__S(12))->SetValue((vp).get_Height());
    ::ProjectZ::InGame::Graphics::Resources::RoundedCornerBlurEffect->get_Parameters()->get_Item(__S(3763))->SetValue((vp).get_Width());
    ::ProjectZ::InGame::Graphics::Resources::RoundedCornerBlurEffect->get_Parameters()->get_Item(__S(3764))->SetValue((vp).get_Height());
    { auto __t7 = ::ProjectZ::InGame::Graphics::Resources::RoundedCornerBlurEffect->get_Parameters()->get_Item(__S(3765)); if (__t7 != nullptr) { __t7->SetValue(blurParameter); } };
#else
    ::ProjectZ::Game1::Graphics->get_GraphicsDevice()->SetRenderTarget(static_cast<::Microsoft::Xna::Framework::Graphics::RenderTarget2D*>(nullptr));
    (void)blurParameter;
#endif
    ::ProjectZ::Game1::Graphics->get_GraphicsDevice()->get_SamplerStates()->set_Item(1, ::Microsoft::Xna::Framework::Graphics::SamplerState::LinearClamp);
    ::ProjectZ::Game1::SpriteBatch->Begin(static_cast<::Microsoft::Xna::Framework::Graphics::SpriteSortMode>(1), static_cast<::Microsoft::Xna::Framework::Graphics::BlendState*>(nullptr), ::Microsoft::Xna::Framework::Graphics::SamplerState::AnisotropicClamp, static_cast<::Microsoft::Xna::Framework::Graphics::DepthStencilState*>(nullptr), static_cast<::Microsoft::Xna::Framework::Graphics::RasterizerState*>(nullptr), ::ProjectZ::InGame::Graphics::Resources::RoundedCornerBlurEffect, ::System::Nullable<::Microsoft::Xna::Framework::Matrix>((::Microsoft::Xna::Framework::Matrix)(::ProjectZ::Game1::get_GetMatrix())));
    if (::ProjectZ::Game1::_finishedLoading)
    {
        ::ProjectZ::Game1::UiManager->DrawBlur(::ProjectZ::Game1::SpriteBatch);
    }
    if ((!blurDisabled))
    {
        { auto __t8 = ::ProjectZ::Game1::GameManager; if (__t8 != nullptr) { { auto __t9 = __t8->InGameOverlay; if (__t9 != nullptr) { { auto __t10 = __t9->InGameHud; if (__t10 != nullptr) { __t10->DrawSaveIcon(::ProjectZ::Game1::SpriteBatch, true); } }; } }; } };
        this->DebugTextBackground();
    }
    ::ProjectZ::Game1::SpriteBatch->End();
    if (blurDisabled)
    {
        ::ProjectZ::Game1::SpriteBatch->Begin(static_cast<::Microsoft::Xna::Framework::Graphics::SpriteSortMode>(0), static_cast<::Microsoft::Xna::Framework::Graphics::BlendState*>(nullptr), ::Microsoft::Xna::Framework::Graphics::SamplerState::PointClamp, static_cast<::Microsoft::Xna::Framework::Graphics::DepthStencilState*>(nullptr), static_cast<::Microsoft::Xna::Framework::Graphics::RasterizerState*>(nullptr), static_cast<::Microsoft::Xna::Framework::Graphics::Effect*>(nullptr), ::System::Nullable<::Microsoft::Xna::Framework::Matrix>((::Microsoft::Xna::Framework::Matrix)(::ProjectZ::Game1::get_GetMatrix())));
        { auto __t11 = ::ProjectZ::Game1::GameManager; if (__t11 != nullptr) { { auto __t12 = __t11->InGameOverlay; if (__t12 != nullptr) { { auto __t13 = __t12->InGameHud; if (__t13 != nullptr) { __t13->DrawSaveIcon(::ProjectZ::Game1::SpriteBatch, false); } }; } }; } };
        ::ProjectZ::Game1::SpriteBatch->End();
    }
    {
        ::ProjectZ::Game1::SpriteBatch->Begin(static_cast<::Microsoft::Xna::Framework::Graphics::SpriteSortMode>(0), static_cast<::Microsoft::Xna::Framework::Graphics::BlendState*>(nullptr), ::Microsoft::Xna::Framework::Graphics::SamplerState::PointClamp, static_cast<::Microsoft::Xna::Framework::Graphics::DepthStencilState*>(nullptr), static_cast<::Microsoft::Xna::Framework::Graphics::RasterizerState*>(nullptr), static_cast<::Microsoft::Xna::Framework::Graphics::Effect*>(nullptr), ::System::Nullable<::Microsoft::Xna::Framework::Matrix>((::Microsoft::Xna::Framework::Matrix)(::ProjectZ::Game1::get_GetMatrix())));
        if (::ProjectZ::Game1::_finishedLoading)
        {
            ::ProjectZ::Game1::UiManager->Draw(::ProjectZ::Game1::SpriteBatch);
        }
        ::ProjectZ::Game1::UiPageManager->Draw(::ProjectZ::Game1::SpriteBatch);
        ::ProjectZ::Game1::ScreenManager->DrawTop(::ProjectZ::Game1::SpriteBatch);
        if (::ProjectZ::Game1::get_PlatformInput()->get_HasTouchInput())
        {
            ::ProjectZ::InGame::Controls::VirtualController::Draw(::ProjectZ::Game1::SpriteBatch);
        }
        this->DrawDebugText();
        (::ProjectZ::Game1::DebugText = __S(0));
        ::ProjectZ::Game1::SpriteBatch->End();
    }
#ifndef __3DS__   // 3DS: everything above was already drawn on the back buffer
    ::ProjectZ::Game1::Graphics->get_GraphicsDevice()->SetRenderTarget(static_cast<::Microsoft::Xna::Framework::Graphics::RenderTarget2D*>(nullptr));
    ::ProjectZ::Game1::Graphics->get_GraphicsDevice()->set_Viewport(backBufferViewport);
    ::ProjectZ::Game1::Graphics->get_GraphicsDevice()->Clear(::Microsoft::Xna::Framework::Color::get_Black());
    ::Microsoft::Xna::Framework::Graphics::Effect* doColorCorrect = ((::ProjectZ::InGame::Things::GameSettings::ColorCorrection && (static_cast<::System::Object*>(::ProjectZ::Game1::_finalRenderTarget) != static_cast<::System::Object*>(nullptr))) ? ::ProjectZ::InGame::Graphics::Resources::ColorCorrect : static_cast<::Microsoft::Xna::Framework::Graphics::Effect*>(nullptr));
    ::ProjectZ::Game1::SpriteBatch->Begin(static_cast<::Microsoft::Xna::Framework::Graphics::SpriteSortMode>(1), ::Microsoft::Xna::Framework::Graphics::BlendState::Opaque, ::Microsoft::Xna::Framework::Graphics::SamplerState::PointClamp, ::Microsoft::Xna::Framework::Graphics::DepthStencilState::None, ::Microsoft::Xna::Framework::Graphics::RasterizerState::CullNone, doColorCorrect, ::System::Nullable<::Microsoft::Xna::Framework::Matrix>());
    ::ProjectZ::Game1::SpriteBatch->Draw(static_cast<::Microsoft::Xna::Framework::Graphics::Texture2D*>(::ProjectZ::Game1::_finalRenderTarget), ::Microsoft::Xna::Framework::Rectangle(0, 0, (backBufferViewport).get_Width(), (backBufferViewport).get_Height()), ::Microsoft::Xna::Framework::Color::get_White());
    ::ProjectZ::Game1::SpriteBatch->End();
#endif
    this->::Microsoft::Xna::Framework::Game::Draw(gameTime);
}

auto ::ProjectZ::Game1::BlurImage() -> void {
    if ((((static_cast<::System::Object*>(::ProjectZ::Game1::MainRenderTarget) == static_cast<::System::Object*>(nullptr)) || (static_cast<::System::Object*>(::ProjectZ::Game1::_renderTarget1) == static_cast<::System::Object*>(nullptr))) || (static_cast<::System::Object*>(::ProjectZ::Game1::_renderTarget2) == static_cast<::System::Object*>(nullptr))))
    {
        return;
    }
    float blurValue = 0.2f;
    if (((static_cast<::System::Object*>(::ProjectZ::InGame::Graphics::Resources::BlurEffectH) == static_cast<::System::Object*>(nullptr)) || (static_cast<::System::Object*>(::ProjectZ::InGame::Graphics::Resources::BlurEffectV) == static_cast<::System::Object*>(nullptr))))
    {
        return;
    }
    ::ProjectZ::InGame::Graphics::Resources::BlurEffectH->get_Parameters()->get_Item(__S(417))->SetValue((1.0f / static_cast<float>(::ProjectZ::Game1::_renderTarget1->get_Width())));
    ::ProjectZ::InGame::Graphics::Resources::BlurEffectV->get_Parameters()->get_Item(__S(418))->SetValue((1.0f / static_cast<float>(::ProjectZ::Game1::_renderTarget1->get_Height())));
    float mult0 = blurValue;
    float mult1 = ((1.0f - (blurValue * 2.0f)) / 2.0f);
    ::ProjectZ::InGame::Graphics::Resources::BlurEffectH->get_Parameters()->get_Item(__S(419))->SetValue(mult0);
    ::ProjectZ::InGame::Graphics::Resources::BlurEffectH->get_Parameters()->get_Item(__S(420))->SetValue(mult1);
    ::ProjectZ::InGame::Graphics::Resources::BlurEffectV->get_Parameters()->get_Item(__S(419))->SetValue(mult0);
    ::ProjectZ::InGame::Graphics::Resources::BlurEffectV->get_Parameters()->get_Item(__S(420))->SetValue(mult1);
    ::ProjectZ::Game1::Graphics->get_GraphicsDevice()->SetRenderTarget(::ProjectZ::Game1::_renderTarget2);
    ::Microsoft::Xna::Framework::Graphics::SpriteEffects verticalFlipBlur = (::ProjectZ::Game1::get_PlatformWindow()->get_VerticalFlipBlur() ? static_cast<::Microsoft::Xna::Framework::Graphics::SpriteEffects>(2) : static_cast<::Microsoft::Xna::Framework::Graphics::SpriteEffects>(0));
    ::ProjectZ::Game1::SpriteBatch->Begin(static_cast<::Microsoft::Xna::Framework::Graphics::SpriteSortMode>(1), static_cast<::Microsoft::Xna::Framework::Graphics::BlendState*>(nullptr), ::Microsoft::Xna::Framework::Graphics::SamplerState::AnisotropicClamp, static_cast<::Microsoft::Xna::Framework::Graphics::DepthStencilState*>(nullptr), static_cast<::Microsoft::Xna::Framework::Graphics::RasterizerState*>(nullptr), static_cast<::Microsoft::Xna::Framework::Graphics::Effect*>(nullptr), ::System::Nullable<::Microsoft::Xna::Framework::Matrix>{});
    ::ProjectZ::Game1::SpriteBatch->Draw(static_cast<::Microsoft::Xna::Framework::Graphics::Texture2D*>(::ProjectZ::Game1::MainRenderTarget), ::Microsoft::Xna::Framework::Rectangle(0, 0, ::ProjectZ::Game1::_renderTarget2->get_Width(), ::ProjectZ::Game1::_renderTarget2->get_Height()), ::System::Nullable<::Microsoft::Xna::Framework::Rectangle>{}, ::Microsoft::Xna::Framework::Color::get_White(), 0.0f, ::Microsoft::Xna::Framework::Vector2::get_Zero(), verticalFlipBlur, 0.0f);
    ::ProjectZ::Game1::SpriteBatch->End();
    {
        int32_t i = 0;
        for (; (i < 2); (i++))
        {
            ::ProjectZ::Game1::Graphics->get_GraphicsDevice()->SetRenderTarget(::ProjectZ::Game1::_renderTarget1);
            ::ProjectZ::Game1::SpriteBatch->Begin(static_cast<::Microsoft::Xna::Framework::Graphics::SpriteSortMode>(1), static_cast<::Microsoft::Xna::Framework::Graphics::BlendState*>(nullptr), ::Microsoft::Xna::Framework::Graphics::SamplerState::AnisotropicClamp, static_cast<::Microsoft::Xna::Framework::Graphics::DepthStencilState*>(nullptr), static_cast<::Microsoft::Xna::Framework::Graphics::RasterizerState*>(nullptr), ::ProjectZ::InGame::Graphics::Resources::BlurEffectV, ::System::Nullable<::Microsoft::Xna::Framework::Matrix>{});
            ::ProjectZ::Game1::SpriteBatch->Draw(static_cast<::Microsoft::Xna::Framework::Graphics::Texture2D*>(::ProjectZ::Game1::_renderTarget2), ::Microsoft::Xna::Framework::Vector2::get_Zero(), ::Microsoft::Xna::Framework::Color::get_White());
            ::ProjectZ::Game1::SpriteBatch->End();
            ::ProjectZ::Game1::Graphics->get_GraphicsDevice()->SetRenderTarget(::ProjectZ::Game1::_renderTarget2);
            ::ProjectZ::Game1::SpriteBatch->Begin(static_cast<::Microsoft::Xna::Framework::Graphics::SpriteSortMode>(1), static_cast<::Microsoft::Xna::Framework::Graphics::BlendState*>(nullptr), ::Microsoft::Xna::Framework::Graphics::SamplerState::AnisotropicClamp, static_cast<::Microsoft::Xna::Framework::Graphics::DepthStencilState*>(nullptr), static_cast<::Microsoft::Xna::Framework::Graphics::RasterizerState*>(nullptr), ::ProjectZ::InGame::Graphics::Resources::BlurEffectH, ::System::Nullable<::Microsoft::Xna::Framework::Matrix>{});
            ::ProjectZ::Game1::SpriteBatch->Draw(static_cast<::Microsoft::Xna::Framework::Graphics::Texture2D*>(::ProjectZ::Game1::_renderTarget1), ::Microsoft::Xna::Framework::Vector2::get_Zero(), ::Microsoft::Xna::Framework::Color::get_White());
            ::ProjectZ::Game1::SpriteBatch->End();
        }
    }
}

auto ::ProjectZ::Game1::TriggerFpsSettings() -> void {
    if ((!this->get_IsFixedTimeStep()))
    {
        this->set_IsFixedTimeStep(true);
        ::ProjectZ::Game1::Graphics->set_SynchronizeWithVerticalRetrace(false);
    }
    else
    {
        this->set_IsFixedTimeStep(false);
        ::ProjectZ::Game1::Graphics->set_SynchronizeWithVerticalRetrace(true);
    }
    { auto __t1 = ::ProjectZ::Game1::get_PlatformWindowLifecycle(); if (__t1 != nullptr) { __t1->PreparePresentationReset(this); } };
    ::ProjectZ::Game1::Graphics->ApplyChanges();
}

auto ::ProjectZ::Game1::ToggleFullscreen() -> void {
    { auto __t1 = ::ProjectZ::Game1::get_PlatformWindowLifecycle(); if (__t1 != nullptr) { __t1->ToggleFullscreen(::ProjectZ::Game1::Instance); } };
}

auto ::ProjectZ::Game1::ToggleFullscreenFromHotkey() -> void {
    (::ProjectZ::InGame::Things::GameSettings::ScreenMode = ((::ProjectZ::InGame::Things::GameSettings::ScreenMode > 0) ? 0 : 1));
    ::ProjectZ::InGame::Interface::InterfacePage* page{};
    if (::ProjectZ::Game1::UiPageManager->InsideElement->TryGetValue(::System::TypeOf<::ProjectZ::InGame::Pages::VideoSettingsPage>(), page))
    {
        ::System::cast<::ProjectZ::InGame::Pages::VideoSettingsPage>(page)->SetFullscreenMode(::ProjectZ::InGame::Things::GameSettings::ScreenMode);
    }
    ::ProjectZ::Game1::ToggleFullscreen();
    ::ProjectZ::InGame::SaveLoad::SettingsSaveLoad::SaveSettings();
}

auto ::ProjectZ::Game1::UpdateFpsSettings() -> void {
    this->set_IsFixedTimeStep(false);
    ::ProjectZ::Game1::Graphics->set_SynchronizeWithVerticalRetrace(::ProjectZ::InGame::Things::GameSettings::VerticalSync);
    { auto __t1 = ::ProjectZ::Game1::get_PlatformWindowLifecycle(); if (__t1 != nullptr) { __t1->PreparePresentationReset(this); } };
    ::ProjectZ::Game1::Graphics->ApplyChanges();
}

auto ::ProjectZ::Game1::DebugTextBackground() -> void {
    if (((!::ProjectZ::Game1::ShowDebugText) || (!::ProjectZ::Game1::_finishedLoading)))
    {
        return;
    }
    (this->_debugTextSize = ::ProjectZ::InGame::Graphics::DrawHelper::MeasureString(::ProjectZ::Game1::DebugText));
    ::ProjectZ::Game1::SpriteBatch->Draw(static_cast<::Microsoft::Xna::Framework::Graphics::Texture2D*>(::ProjectZ::Game1::_renderTarget2), ::Microsoft::Xna::Framework::Rectangle(0, 0, (static_cast<int32_t>(((this->_debugTextSize).X * 2.0f)) + 20), (static_cast<int32_t>(((this->_debugTextSize).Y * 2.0f)) + 20)), ::Microsoft::Xna::Framework::Color::get_White());
}

auto ::ProjectZ::Game1::DrawDebugText() -> void {
    if (((!::ProjectZ::Game1::ShowDebugText) || (!::ProjectZ::Game1::_finishedLoading)))
    {
        return;
    }
    ::ProjectZ::Game1::SpriteBatch->Draw(::ProjectZ::InGame::Graphics::Resources::SprWhite, ::Microsoft::Xna::Framework::Rectangle(0, 0, (static_cast<int32_t>(((this->_debugTextSize).X * 2.0f)) + 20), (static_cast<int32_t>(((this->_debugTextSize).Y * 2.0f)) + 20)), (::Microsoft::Xna::Framework::Color::get_Black() * 0.75f));
    ::ProjectZ::InGame::Graphics::DrawHelper::DrawString_SpriteBatch_s_Vector2_Color_f_Vector2_f_SpriteEffects_f(::ProjectZ::Game1::SpriteBatch, ::ProjectZ::Game1::DebugText, ::Microsoft::Xna::Framework::Vector2(10.0f), ::Microsoft::Xna::Framework::Color::get_White(), 0.0f, ::Microsoft::Xna::Framework::Vector2::get_Zero(), 2.0f, static_cast<::Microsoft::Xna::Framework::Graphics::SpriteEffects>(0), 0.0f);
}

auto ::ProjectZ::Game1::OnDeviceReset(::System::Object* sender, ::System::EventArgs* e) -> void {
    { auto __t1 = ::ProjectZ::Game1::GameManager; if (__t1 != nullptr) { __t1->UpdateRenderTargets(); } };
    this->UpdateRenderTargetSizes(::ProjectZ::Game1::WindowWidth, ::ProjectZ::Game1::WindowHeight);
}

auto ::ProjectZ::Game1::RefreshPresentationSize() -> void {
    int32_t w = 0;
    int32_t h = 0;
    if ((static_cast<::System::Object*>(::ProjectZ::Game1::Graphics->get_GraphicsDevice()) == static_cast<::System::Object*>(nullptr)))
    {
        return;
    }
    ::Microsoft::Xna::Framework::Graphics::PresentationParameters* pp = ::ProjectZ::Game1::Graphics->get_GraphicsDevice()->get_PresentationParameters();
    (w = pp->get_BackBufferWidth());
    (h = pp->get_BackBufferHeight());
    if (((w <= 0) || (h <= 0)))
    {
        (w = (this->get_Window()->get_ClientBounds()).Width);
        (h = (this->get_Window()->get_ClientBounds()).Height);
    }
    if (((w <= 0) || (h <= 0)))
    {
        return;
    }
    (::ProjectZ::Game1::WindowWidth = w);
    (::ProjectZ::Game1::WindowHeight = h);
    (::ProjectZ::Game1::ScaleChanged = true);
}

auto ::ProjectZ::Game1::ForceRecalculateScaling() -> void {
    int32_t w = 0;
    int32_t h = 0;
    if ((::ProjectZ::Game1::get_GraphicsCapabilities()->get_UsePresentationParametersForSize() && (static_cast<::System::Object*>(::ProjectZ::Game1::Graphics->get_GraphicsDevice()) != static_cast<::System::Object*>(nullptr))))
    {
        ::Microsoft::Xna::Framework::Graphics::PresentationParameters* pp = ::ProjectZ::Game1::Graphics->get_GraphicsDevice()->get_PresentationParameters();
        (w = pp->get_BackBufferWidth());
        (h = pp->get_BackBufferHeight());
    }
    else
    {
        (w = (this->get_Window()->get_ClientBounds()).Width);
        (h = (this->get_Window()->get_ClientBounds()).Height);
    }
    if (((w <= 0) || (h <= 0)))
    {
        return;
    }
    (::ProjectZ::Game1::WindowWidth = w);
    (::ProjectZ::Game1::WindowHeight = h);
    (::ProjectZ::Game1::ScaleChanged = true);
    this->UpdateScale();
    (::ProjectZ::Game1::WindowWidthEnd = 0);
    (::ProjectZ::Game1::WindowHeightEnd = 0);
    this->UpdateRenderTargets();
}

auto ::ProjectZ::Game1::UpdateScale() -> void {
    if ((::ProjectZ::InGame::Map::Camera::get_ClassicMode() && ::ProjectZ::InGame::Things::GameSettings::ClassicScaling))
    {
        int32_t gameScale = ::System::Math::Max(1, ::System::Math::Min((::ProjectZ::Game1::WindowWidth / 160), (::ProjectZ::Game1::WindowHeight / 128)));
        if ((::ProjectZ::InGame::Things::GameSettings::ClassicBorder == 2))
        {
            (gameScale = ::System::Math::Max(1, ::System::Math::Min((::ProjectZ::Game1::WindowWidth / 256), (::ProjectZ::Game1::WindowHeight / 224))));
        }
        // 3DS port (hand edit, also on the host): the integer fit of 160x128 into 400x240 is 1x (a tiny window).
        // Use the largest fractional scale that fits instead (240/128 = 1.875 -> 300x240) and
        // render it directly at that size (SetGameScale(1) keeps the render targets at 400x240).
        if ((::ProjectZ::InGame::Things::GameSettings::ClassicBorder != 2))
        {
            (::ProjectZ::InGame::Map::MapManager::Camera->Scale = ::System::Math::Min((static_cast<float>(::ProjectZ::Game1::WindowWidth) / 160.0f), (static_cast<float>(::ProjectZ::Game1::WindowHeight) / 128.0f)));
            ::ProjectZ::Game1::GameManager->SetGameScale(1.0f);
        }
        else
        {
        (::ProjectZ::InGame::Map::MapManager::Camera->Scale = static_cast<float>(gameScale));
        ::ProjectZ::Game1::GameManager->SetGameScale(static_cast<float>(gameScale));
        }
    }
    else
    {
        int32_t maxScale = (::ProjectZ::Game1::MaxGameScale + 1);
#ifdef __3DS__
        // 3DS: a saved or UI-chosen zoom below 1x is not allowed (see ChangeGameScale).
        if ((::ProjectZ::InGame::Things::GameSettings::GameScale < 1))
        {
            (::ProjectZ::InGame::Things::GameSettings::GameScale = 1);
        }
#endif
        float gameScale = static_cast<float>(::Microsoft::Xna::Framework::MathHelper::Clamp(::System::Math::Min((::ProjectZ::Game1::WindowWidth / 160), (::ProjectZ::Game1::WindowHeight / 128)), 1, maxScale));
        float usedScale = gameScale;
        if ((::ProjectZ::InGame::Things::GameSettings::GameScale >= maxScale))
        {
            (usedScale = (gameScale / 2.0f));
        }
        (::ProjectZ::InGame::Map::MapManager::Camera->Scale = ((::ProjectZ::InGame::Things::GameSettings::GameScale >= maxScale) ? ::System::MathF::Ceiling(usedScale) : static_cast<float>(::ProjectZ::InGame::Things::GameSettings::GameScale)));
#ifdef __3DS__
        // 3DS port (hand edit) [zoom15]: steps are 1x, 2x, 3x (zoomForStep; a fractional value would be
        // drawn straight at that scale with SetGameScale(1), like the classic camera's 1.875x).
        if ((::ProjectZ::InGame::Things::GameSettings::GameScale < maxScale))
        {
            const float z = ::dual::zoomForStep(::ProjectZ::InGame::Things::GameSettings::GameScale);
            (::ProjectZ::InGame::Map::MapManager::Camera->Scale = z);
            ::ProjectZ::Game1::GameManager->SetGameScale((z == ::System::MathF::Floor(z)) ? z : 1.0f);
        }
        else
#endif
        if ((::ProjectZ::InGame::Map::MapManager::Camera->Scale < 1.0f))
        {
            (::ProjectZ::InGame::Map::MapManager::Camera->Scale = (1.0f / (2.0f - ::ProjectZ::InGame::Map::MapManager::Camera->Scale)));
            ::ProjectZ::Game1::GameManager->SetGameScale(1.0f);
        }
        else
        {
            float newGameScale = ((::ProjectZ::InGame::Things::GameSettings::GameScale >= maxScale) ? ::System::MathF::Ceiling(usedScale) : static_cast<float>(::ProjectZ::InGame::Things::GameSettings::GameScale));
            ::ProjectZ::Game1::GameManager->SetGameScale(newGameScale);
        }
    }
    int32_t interfaceScale = ::Microsoft::Xna::Framework::MathHelper::Clamp(::System::Math::Min((::ProjectZ::Game1::WindowWidth / ::ProjectZ::InGame::Things::Values::MinWidth), (::ProjectZ::Game1::WindowHeight / ::ProjectZ::InGame::Things::Values::get_MinHeight())), 1, 11);
    if ((::ProjectZ::InGame::Things::GameSettings::UiScale > interfaceScale))
    {
        (::ProjectZ::Game1::UiScale = interfaceScale);
    }
    else
    {
        (::ProjectZ::Game1::UiScale = ((::ProjectZ::InGame::Things::GameSettings::UiScale == 0) ? interfaceScale : ::Microsoft::Xna::Framework::MathHelper::Clamp(::ProjectZ::InGame::Things::GameSettings::UiScale, 1, interfaceScale)));
    }
    if (::ProjectZ::Game1::_finishedLoading)
    {
        { auto __t1 = ::ProjectZ::Game1::GameManager; if (__t1 != nullptr) { __t1->OnResize(); } };
    }
    { auto __t2 = ::ProjectZ::Game1::UiManager; if (__t2 != nullptr) { __t2->OnResize(); } };
    { auto __t3 = ::ProjectZ::Game1::ScreenManager; if (__t3 != nullptr) { __t3->OnResize(::ProjectZ::Game1::WindowWidth, ::ProjectZ::Game1::WindowHeight); } };
    { auto __t4 = ::ProjectZ::Game1::UiPageManager; if (__t4 != nullptr) { __t4->OnResize(::ProjectZ::Game1::WindowWidth, ::ProjectZ::Game1::WindowHeight); } };
    if (::ProjectZ::Game1::get_PlatformInput()->get_HasTouchInput())
    {
        ::ProjectZ::InGame::Controls::VirtualController::Initialize(::ProjectZ::Game1::WindowWidth, ::ProjectZ::Game1::WindowHeight, ::System::Nullable<bool>{});
    }
    (::ProjectZ::InGame::Map::Camera::SnapCameraOnce = true);
    (::ProjectZ::Game1::ScaleChanged = false);
}

auto ::ProjectZ::Game1::UpdateRenderTargets() -> void {
    if (((::ProjectZ::Game1::WindowWidthEnd == ::ProjectZ::Game1::WindowWidth) && (::ProjectZ::Game1::WindowHeightEnd == ::ProjectZ::Game1::WindowHeight)))
    {
        return;
    }
    (::ProjectZ::Game1::WindowWidthEnd = ::ProjectZ::Game1::WindowWidth);
    (::ProjectZ::Game1::WindowHeightEnd = ::ProjectZ::Game1::WindowHeight);
    this->UpdateRenderTargetSizes(::ProjectZ::Game1::WindowWidth, ::ProjectZ::Game1::WindowHeight);
    ::ProjectZ::Game1::ScreenManager->OnResizeEnd(::ProjectZ::Game1::WindowWidth, ::ProjectZ::Game1::WindowHeight);
    if (::ProjectZ::Game1::_finishedLoading)
    {
        { auto __t1 = ::ProjectZ::Game1::GameManager; if (__t1 != nullptr) { __t1->OnResizeEnd(); } };
    }
}

auto ::ProjectZ::Game1::UpdateRenderTargetSizes(int32_t width, int32_t height) -> void {
    (width = ::System::Math::Max(1, width));
    (height = ::System::Math::Max(1, height));
    if (::ProjectZ::Game1::_finishedLoading)
    {
        if ((static_cast<::System::Object*>(::ProjectZ::InGame::Graphics::Resources::BlurEffect) != static_cast<::System::Object*>(nullptr)))
        {
            { auto __t1 = ::ProjectZ::InGame::Graphics::Resources::BlurEffect->get_Parameters()->get_Item(__S(11)); if (__t1 != nullptr) { __t1->SetValue(width); } };
            { auto __t2 = ::ProjectZ::InGame::Graphics::Resources::BlurEffect->get_Parameters()->get_Item(__S(12)); if (__t2 != nullptr) { __t2->SetValue(height); } };
        }
        if ((static_cast<::System::Object*>(::ProjectZ::InGame::Graphics::Resources::RoundedCornerBlurEffect) != static_cast<::System::Object*>(nullptr)))
        {
            { auto __t3 = ::ProjectZ::InGame::Graphics::Resources::RoundedCornerBlurEffect->get_Parameters()->get_Item(__S(3766)); if (__t3 != nullptr) { __t3->SetValue(width); } };
            { auto __t4 = ::ProjectZ::InGame::Graphics::Resources::RoundedCornerBlurEffect->get_Parameters()->get_Item(__S(3767)); if (__t4 != nullptr) { __t4->SetValue(height); } };
        }
    }
    float blurScale = ::Microsoft::Xna::Framework::MathHelper::Clamp((::ProjectZ::InGame::Map::MapManager::Camera->Scale / 2.0f), 1.0f, 10.0f);
    int32_t blurRtWidth = ::System::Math::Max(1, static_cast<int32_t>((static_cast<float>(width) / blurScale)));
    int32_t blurRtHeight = ::System::Math::Max(1, static_cast<int32_t>((static_cast<float>(height) / blurScale)));
    ::Microsoft::Xna::Framework::Graphics::RenderTarget2D* newMain = static_cast<::Microsoft::Xna::Framework::Graphics::RenderTarget2D*>(nullptr);
    ::Microsoft::Xna::Framework::Graphics::RenderTarget2D* newRt1 = static_cast<::Microsoft::Xna::Framework::Graphics::RenderTarget2D*>(nullptr);
    ::Microsoft::Xna::Framework::Graphics::RenderTarget2D* newRt2 = static_cast<::Microsoft::Xna::Framework::Graphics::RenderTarget2D*>(nullptr);
    ::Microsoft::Xna::Framework::Graphics::RenderTarget2D* newFin = static_cast<::Microsoft::Xna::Framework::Graphics::RenderTarget2D*>(nullptr);
    {
        try
        {
            (newMain = ::System::gc_new<::Microsoft::Xna::Framework::Graphics::RenderTarget2D>(::ProjectZ::Game1::Graphics->get_GraphicsDevice(), width, height));
            // 3DS port (hand edit): the UI blur is always off (GameSettings::DisableUiBlur), so the two
            // blur targets are never drawn; not allocating them frees 2 x 256 KB of VRAM.
            if ((!::ProjectZ::InGame::Things::GameSettings::DisableUiBlur))
            {
            (newRt1 = ::System::gc_new<::Microsoft::Xna::Framework::Graphics::RenderTarget2D>(::ProjectZ::Game1::Graphics->get_GraphicsDevice(), blurRtWidth, blurRtHeight));
            (newRt2 = ::System::gc_new<::Microsoft::Xna::Framework::Graphics::RenderTarget2D>(::ProjectZ::Game1::Graphics->get_GraphicsDevice(), blurRtWidth, blurRtHeight));
            }
            (newFin = ::System::gc_new<::Microsoft::Xna::Framework::Graphics::RenderTarget2D>(::ProjectZ::Game1::Graphics->get_GraphicsDevice(), width, height));
        }
        catch (::System::Exception* __ex)
        {
            {
                { auto __t5 = newMain; if (__t5 != nullptr) { __t5->Dispose(); } };
                { auto __t6 = newRt1; if (__t6 != nullptr) { __t6->Dispose(); } };
                { auto __t7 = newRt2; if (__t7 != nullptr) { __t7->Dispose(); } };
                { auto __t8 = newFin; if (__t8 != nullptr) { __t8->Dispose(); } };
                return;
            }
        }
    }
    { auto __t9 = ::ProjectZ::Game1::MainRenderTarget; if (__t9 != nullptr) { __t9->Dispose(); } };
    { auto __t10 = ::ProjectZ::Game1::_renderTarget1; if (__t10 != nullptr) { __t10->Dispose(); } };
    { auto __t11 = ::ProjectZ::Game1::_renderTarget2; if (__t11 != nullptr) { __t11->Dispose(); } };
    { auto __t12 = ::ProjectZ::Game1::_finalRenderTarget; if (__t12 != nullptr) { __t12->Dispose(); } };
    (::ProjectZ::Game1::MainRenderTarget = newMain);
    (::ProjectZ::Game1::_renderTarget1 = newRt1);
    (::ProjectZ::Game1::_renderTarget2 = newRt2);
    (::ProjectZ::Game1::_finalRenderTarget = newFin);
}

auto ::ProjectZ::Game1::DisposeRenderTargets() -> void {
    { auto __t1 = ::ProjectZ::Game1::MainRenderTarget; if (__t1 != nullptr) { __t1->Dispose(); } };
    (::ProjectZ::Game1::MainRenderTarget = static_cast<::Microsoft::Xna::Framework::Graphics::RenderTarget2D*>(nullptr));
    { auto __t2 = ::ProjectZ::Game1::_renderTarget1; if (__t2 != nullptr) { __t2->Dispose(); } };
    (::ProjectZ::Game1::_renderTarget1 = static_cast<::Microsoft::Xna::Framework::Graphics::RenderTarget2D*>(nullptr));
    { auto __t3 = ::ProjectZ::Game1::_renderTarget2; if (__t3 != nullptr) { __t3->Dispose(); } };
    (::ProjectZ::Game1::_renderTarget2 = static_cast<::Microsoft::Xna::Framework::Graphics::RenderTarget2D*>(nullptr));
    { auto __t4 = ::ProjectZ::Game1::_finalRenderTarget; if (__t4 != nullptr) { __t4->Dispose(); } };
    (::ProjectZ::Game1::_finalRenderTarget = static_cast<::Microsoft::Xna::Framework::Graphics::RenderTarget2D*>(nullptr));
}

auto ::ProjectZ::Game1::OnGameExiting(::System::Object* sender, ::System::EventArgs* e) -> void {
    {
        try
        {
            ::ProjectZ::InGame::SaveLoad::SettingsSaveLoad::SaveSettings();
        }
        catch (...)
        {
            {
            }
        }
    }
    (::ProjectZ::Game1::UpdateGame = false);
    (::ProjectZ::Game1::_isExiting = true);
    ::ProjectZ::Game1::GbsPlayer->OnExit();
    {
        try
        {
            this->DisposeRenderTargets();
            { auto __t1 = ::ProjectZ::Game1::GameManager; if (__t1 != nullptr) { __t1->DisposeRenderTargets(true); } };
            { auto __t2 = ::ProjectZ::Game1::SpriteBatch; if (__t2 != nullptr) { __t2->Dispose(); } };
            (::ProjectZ::Game1::SpriteBatch = static_cast<::Microsoft::Xna::Framework::Graphics::SpriteBatch*>(nullptr));
            { auto __t3 = this->get_Content(); if (__t3 != nullptr) { __t3->Unload(); } };
        }
        catch (...)
        {
            {
            }
        }
    }
}

auto ::ProjectZ::Game1::get_FinishedLoading() -> bool {
    return ::ProjectZ::Game1::_finishedLoading;
}

auto ::ProjectZ::Game1::get_GetMatrix() -> ::Microsoft::Xna::Framework::Matrix {
    ::Microsoft::Xna::Framework::Graphics::GraphicsDevice* gd = ([&]() -> ::Microsoft::Xna::Framework::Graphics::GraphicsDevice* { auto __t1 = ::ProjectZ::Game1::Graphics; return __t1 != nullptr ? (::Microsoft::Xna::Framework::Graphics::GraphicsDevice*)__t1->get_GraphicsDevice() : static_cast<::Microsoft::Xna::Framework::Graphics::GraphicsDevice*>(nullptr); }());
    if ((((static_cast<::System::Object*>(gd) == static_cast<::System::Object*>(nullptr)) || (::ProjectZ::Game1::WindowWidth <= 0)) || (::ProjectZ::Game1::WindowHeight <= 0)))
    {
        return ::Microsoft::Xna::Framework::Matrix::get_Identity();
    }
    ::Microsoft::Xna::Framework::Graphics::Viewport viewport = gd->get_Viewport();
    return ::Microsoft::Xna::Framework::Matrix::CreateScale((static_cast<float>((viewport).get_Width()) / static_cast<float>(::ProjectZ::Game1::WindowWidth)), (static_cast<float>((viewport).get_Height()) / static_cast<float>(::ProjectZ::Game1::WindowHeight)), 1.0f);
}

// ---- ObjDungeonTilePuzzle.cs
auto ::ProjectZ::InGame::GameObjects::Dungeon::ObjDungeonTilePuzzle::__ctor_0() -> ::ProjectZ::InGame::GameObjects::Dungeon::ObjDungeonTilePuzzle* {
    this->_buttonOrderTiles = ::System::gc_new<::System::Collections::Generic::List<::ProjectZ::InGame::GameObjects::Dungeon::ObjButtonOrder*>>();
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_s(__S(1375));
    (this->EditorColor = ::Microsoft::Xna::Framework::Color::get_Blue());
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Dungeon::ObjDungeonTilePuzzle::__ctor_Map_i_i_s_s_s_b(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY, ::System::String* puzzleKey, ::System::String* strStateKey, ::System::String* strKey, bool drawSprite) -> ::ProjectZ::InGame::GameObjects::Dungeon::ObjDungeonTilePuzzle* {
    this->_buttonOrderTiles = ::System::gc_new<::System::Collections::Generic::List<::ProjectZ::InGame::GameObjects::Dungeon::ObjButtonOrder*>>();
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    if (::System::String::op_Equality(::ProjectZ::Game1::GameManager->SaveManager->GetString_s_s(puzzleKey, __S(7)), __S(7)))
    {
        ::ProjectZ::Game1::GameManager->SaveManager->SetString(puzzleKey, ::System::Prim<int32_t>::ToString(::ProjectZ::Game1::RandomNumber->Next(1, 5)));
    }
    ::System::String* variation = ::ProjectZ::Game1::GameManager->SaveManager->GetString_s(puzzleKey);
    ::System::Array<int32_t>* stepOrder = ([&]() -> ::System::Array<int32_t>* {  auto __t1 = variation; {  if (::System::String::op_Equality(__t1, __S(73))) return ::System::Array<int32_t>::Of({3, 2, 0, 1, 4}); } {  if (::System::String::op_Equality(__t1, __S(88))) return ::System::Array<int32_t>::Of({0, 4, 2, 3, 1}); } {  if (::System::String::op_Equality(__t1, __S(464))) return ::System::Array<int32_t>::Of({2, 3, 4, 0, 1}); } {  if (::System::String::op_Equality(__t1, __S(466))) return ::System::Array<int32_t>::Of({4, 1, 0, 3, 2}); } {  if (true) return ::System::Array<int32_t>::Of({3, 2, 0, 1, 4}); } return ::System::switch_fail<::System::Array<int32_t>*>(); }());
    ::System::Array<::Microsoft::Xna::Framework::Point>* tilePos = ::System::Array<::Microsoft::Xna::Framework::Point>::New(5);
    (tilePos->at(0) = ::Microsoft::Xna::Framework::Point((posX - 48), (posY - 16)));
    (tilePos->at(1) = ::Microsoft::Xna::Framework::Point((posX + 32), (posY - 16)));
    (tilePos->at(2) = ::Microsoft::Xna::Framework::Point(posX, posY));
    (tilePos->at(3) = ::Microsoft::Xna::Framework::Point((posX - 48), (posY + 16)));
    (tilePos->at(4) = ::Microsoft::Xna::Framework::Point((posX + 32), (posY + 16)));
    ::System::Array<::System::String*>* finalStrKey = ::System::Array<::System::String*>::New(5);
    {
        int32_t i = 0;
        for (; (i < tilePos->get_Length()); (i++))
        {
            (finalStrKey->at(i) = ((stepOrder->at(i) == 4) ? strKey : __S(0)));
            this->_buttonOrderTiles->Add((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Dungeon::ObjButtonOrder>())->__ctor(map, (tilePos->at(i)).X, (tilePos->at(i)).Y, stepOrder->at(i), strStateKey, finalStrKey->at(i), drawSprite));
            this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this->_buttonOrderTiles->get_Item(i)));
        }
    }
    return this;
}

// ---- ObjWallKnight.cs
auto ::ProjectZ::InGame::GameObjects::Dungeon::ObjWallKnight::__ctor_0() -> ::ProjectZ::InGame::GameObjects::Dungeon::ObjWallKnight* {
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_s(__S(1399));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Dungeon::ObjWallKnight::__ctor_Map_i_i_b(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY, bool spawnGoldLeaf) -> ::ProjectZ::InGame::GameObjects::Dungeon::ObjWallKnight* {
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>(posX), static_cast<float>(posY), 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(0, 0, 16, 16));
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* rectangle = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_f_f_f_f_f_f(static_cast<float>(posX), static_cast<float>(posY), 0.0f, 16.0f, 16.0f, 16.0f);
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite* sprite = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_s_CPosition(__S(1399), this->EntityPosition);
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::CollisionComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BoxCollisionComponent>())->__ctor(rectangle, ::ProjectZ::InGame::Things::Values_CollisionTypes::Normal)));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent>())->__ctor(rectangle, ([&]() { auto __t1 = this; return ::System::Delegate<::ProjectZ::InGame::Things::Values_HitCollision(::ProjectZ::InGame::GameObjects::Base::GameObject*, ::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::Things::HitType, int32_t, bool)>::Method((intptr_t)1403, __t1, [__t1](::ProjectZ::InGame::GameObjects::Base::GameObject* __a0, ::Microsoft::Xna::Framework::Vector2 __a1, ::ProjectZ::InGame::Things::HitType __a2, int32_t __a3, bool __a4) -> ::ProjectZ::InGame::Things::Values_HitCollision { return __t1->OnHit(__a0, __a1, __a2, __a3, __a4); }); }()))));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DrawCSpriteComponent>())->__ctor(sprite, ::ProjectZ::InGame::Things::Values::LayerBottom)));
    (this->_knight = ([&]() -> ::ProjectZ::InGame::GameObjects::Enemies::EnemyDarknut* { auto __t2 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Enemies::EnemyDarknut>())->__ctor_Map_i_i(map, posX, (posY + 16)); (__t2->SpawnGoldLeaf = spawnGoldLeaf); __t2->set_IsActive(false); return __t2; }()));
    map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this->_knight));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Dungeon::ObjWallKnight::OnHit(::ProjectZ::InGame::GameObjects::Base::GameObject* gameObject, ::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::Things::HitType hitType, int32_t damage, bool pieceOfPower) -> ::ProjectZ::InGame::Things::Values_HitCollision {
    if ((hitType == ::ProjectZ::InGame::Things::HitType::Bomb))
    {
        ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(1157), true, 1.0f, 0.0f, false, 0.0f);
        this->_knight->WallSpawn();
        this->Map->Objects->DeleteObjects->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
        return ::ProjectZ::InGame::Things::Values_HitCollision::Blocking;
    }
    return ::ProjectZ::InGame::Things::Values_HitCollision::None;
}

// ---- EnemyBladeTrap.cs
auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyBladeTrap::__ctor_0() -> ::ProjectZ::InGame::GameObjects::Enemies::EnemyBladeTrap* {
    this->_collisionRectangles = ::System::Array<::ProjectZ::Base::RectangleF>::New(4);
    this->_directions = ::System::Array<::Microsoft::Xna::Framework::Vector2>::Of({::Microsoft::Xna::Framework::Vector2(-1.0f, 0.0f), ::Microsoft::Xna::Framework::Vector2(1.0f, 0.0f), ::Microsoft::Xna::Framework::Vector2(0.0f, -1.0f), ::Microsoft::Xna::Framework::Vector2(0.0f, 1.0f)});
    this->_maxPosition = ::System::Array<int32_t>::New(4);
    this->_travelDistance = ::System::Array<int32_t>::New(4);
    this->_cReset = 225.0f;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_s(__S(1059));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyBladeTrap::__ctor_Map_i_i_i_i_i_i_b(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY, int32_t left, int32_t right, int32_t top, int32_t bottom, bool warning) -> ::ProjectZ::InGame::GameObjects::Enemies::EnemyBladeTrap* {
    this->_collisionRectangles = ::System::Array<::ProjectZ::Base::RectangleF>::New(4);
    this->_directions = ::System::Array<::Microsoft::Xna::Framework::Vector2>::Of({::Microsoft::Xna::Framework::Vector2(-1.0f, 0.0f), ::Microsoft::Xna::Framework::Vector2(1.0f, 0.0f), ::Microsoft::Xna::Framework::Vector2(0.0f, -1.0f), ::Microsoft::Xna::Framework::Vector2(0.0f, 1.0f)});
    this->_maxPosition = ::System::Array<int32_t>::New(4);
    this->_travelDistance = ::System::Array<int32_t>::New(4);
    this->_cReset = 225.0f;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->Tags = ::ProjectZ::InGame::Things::Values_GameObjectTag::Damage);
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>(posX), static_cast<float>(posY), 0.0f));
    (this->ResetPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>(posX), static_cast<float>(posY), 0.0f));
    (this->_startPosition = ::Microsoft::Xna::Framework::Vector2(static_cast<float>(posX), static_cast<float>(posY)));
    (this->CanReset = true);
    (this->OnReset = ::System::Delegate_Combine(this->OnReset, ([&]() { auto __t1 = this; return ::System::Delegate<void()>::Method((intptr_t)501, __t1, [__t1]() -> void { __t1->Reset(); }); }())));
    (this->_top = top);
    (this->_bottom = bottom);
    (this->_useWarning = warning);
    (this->_cTimer = this->_cReset);
    ::ProjectZ::InGame::GameObjects::Base::Animator* animator = ::ProjectZ::InGame::SaveLoad::AnimatorSaveLoad::LoadAnimator(__S(1060), false);
    animator->Play_s(__S(96));
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite* sprite = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_CPosition(this->EntityPosition);
    ::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent* animationComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent>())->__ctor(animator, sprite, ::Microsoft::Xna::Framework::Vector2(0.0f, 0.0f));
    int32_t padding = 2;
    int32_t width = (16 + (2 * padding));
    int32_t height = (16 + (2 * padding));
    (this->_maxPosition->at(0) = (left * 16));
    (this->_maxPosition->at(1) = (right * 16));
    (this->_travelDistance->at(0) = (left * 16));
    (this->_travelDistance->at(1) = (right * 16));
    int32_t extra = 0;
    if ((::ProjectZ::InGame::Map::Camera::get_ClassicMode() && warning))
    {
        (extra = 8);
    }
    (this->_maxPosition->at(2) = ((top * 16) - extra));
    (this->_maxPosition->at(3) = ((bottom * 16) - extra));
    (this->_travelDistance->at(2) = ((top * 16) - extra));
    (this->_travelDistance->at(3) = ((bottom * 16) - extra));
    (this->_collisionRectangles->at(0) = ::ProjectZ::Base::RectangleF(static_cast<float>(((posX - (left * 16)) - 16)), static_cast<float>(((posY + 8) - 13)), static_cast<float>(((left * 16) + 16)), 26.0f));
    (this->_collisionRectangles->at(1) = ::ProjectZ::Base::RectangleF(static_cast<float>((posX + 16)), static_cast<float>(((posY + 8) - 13)), static_cast<float>(((right * 16) + 16)), 26.0f));
    (this->_collisionRectangles->at(2) = ::ProjectZ::Base::RectangleF(static_cast<float>(((posX + 8) - 13)), static_cast<float>(((posY - (top * 16)) - 16)), 26.0f, static_cast<float>(((top * 16) + 16))));
    (this->_collisionRectangles->at(3) = ::ProjectZ::Base::RectangleF(static_cast<float>(((posX + 8) - 13)), static_cast<float>((posY + 16)), 26.0f, static_cast<float>(((bottom * 16) + 16))));
    (this->_field = this->Map->GetField_i_i(posX, posY));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateWait = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0();
    stateWait->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown>())->__ctor(350, static_cast<::System::Delegate<void(double)>*>(nullptr), ::System::Delegate<void()>::New({static_cast<::System::Object*>(this)}, [=, this]() -> void
        {
            this->_aiComponent->ChangeState(__S(1061), false);
            return;
        }), true)));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateCooldown = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0();
    stateCooldown->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown>())->__ctor(500, static_cast<::System::Delegate<void(double)>*>(nullptr), ::System::Delegate<void()>::New({static_cast<::System::Object*>(this)}, [=, this]() -> void
        {
            this->_aiComponent->ChangeState(__S(96), false);
            return;
        }), true)));
    (this->_aiComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AiComponent>())->__ctor());
    this->_aiComponent->States->Add(__S(96), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t2 = this; return ::System::Delegate<void()>::Method((intptr_t)502, __t2, [__t2]() -> void { __t2->UpdateIdle(); }); }())));
    this->_aiComponent->States->Add(__S(1062), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t3 = this; return ::System::Delegate<void()>::Method((intptr_t)503, __t3, [__t3]() -> void { __t3->UpdateSnap(); }); }())));
    this->_aiComponent->States->Add(__S(1018), stateWait);
    this->_aiComponent->States->Add(__S(1061), (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t4 = this; return ::System::Delegate<void()>::Method((intptr_t)504, __t4, [__t4]() -> void { __t4->UpdateMoveBack(); }); }())));
    this->_aiComponent->States->Add(__S(1063), stateCooldown);
    this->_aiComponent->ChangeState(__S(96), false);
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* bodyBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, 0.0f, 0.0f, 0.0f, 16.0f, 16.0f, 4.0f, false);
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* damageBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, 5.0f, 5.0f, 0.0f, 6.0f, 6.0f, 4.0f, false);
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent>())->__ctor_CBox_PushableTemplate(bodyBox, ([&]() { auto __t5 = this; return ::System::Delegate<bool(::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType)>::Method((intptr_t)505, __t5, [__t5](::Microsoft::Xna::Framework::Vector2 __a0, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType __a1) -> bool { return __t5->OnPush(__a0, __a1); }); }()))));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent>())->__ctor(damageBox, ::ProjectZ::InGame::Things::HitType::Enemy, 4)));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BaseAnimationComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(animationComponent));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::AiComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_aiComponent));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent>())->__ctor(bodyBox, ([&]() { auto __t6 = this; return ::System::Delegate<::ProjectZ::InGame::Things::Values_HitCollision(::ProjectZ::InGame::GameObjects::Base::GameObject*, ::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::Things::HitType, int32_t, bool)>::Method((intptr_t)506, __t6, [__t6](::ProjectZ::InGame::GameObjects::Base::GameObject* __a0, ::Microsoft::Xna::Framework::Vector2 __a1, ::ProjectZ::InGame::Things::HitType __a2, int32_t __a3, bool __a4) -> ::ProjectZ::InGame::Things::Values_HitCollision { return __t6->OnHit(__a0, __a1, __a2, __a3, __a4); }); }()))));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DrawCSpriteComponent>())->__ctor(sprite, ::ProjectZ::InGame::Things::Values::LayerPlayer)));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyBladeTrap::Reset() -> void {
    (this->_cTimer = this->_cReset);
    (this->_movePosition = 0.0f);
    this->UpdatePosition();
    this->_aiComponent->ChangeState(__S(96), false);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyBladeTrap::OnPush(::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType type) -> bool {
    return true;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyBladeTrap::OnHit(::ProjectZ::InGame::GameObjects::Base::GameObject* originObject, ::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::Things::HitType hitType, int32_t damage, bool pieceOfPower) -> ::ProjectZ::InGame::Things::Values_HitCollision {
    return static_cast<::ProjectZ::InGame::Things::Values_HitCollision>(280);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyBladeTrap::PredictMaxMove(int32_t dirIndex) -> int32_t {
    int32_t step = 1;
    int32_t max_ = this->_travelDistance->at(dirIndex);
    ::Microsoft::Xna::Framework::Vector2 direction = this->_directions->at(dirIndex);
    {
        int32_t dist = 0;
        for (; (dist <= max_); (dist += step))
        {
            float x = ((this->_startPosition).X + ((direction).X * static_cast<float>(dist)));
            float y = ((this->_startPosition).Y + ((direction).Y * static_cast<float>(dist)));
            ::ProjectZ::Base::Box block = ::ProjectZ::Base::Box::Empty;
            ::ProjectZ::Base::Box box = ::ProjectZ::Base::Box(x, y, 0.0f, 16.0f, 16.0f, 4.0f);
            if (this->Map->Objects->Collision_Box_Box_CollisionTypes_i_i_BoxR(box, ::ProjectZ::Base::Box::Empty, ::ProjectZ::InGame::Things::Values_CollisionTypes::Normal, 0, 0, block))
            {
                return dist;
            }
        }
    }
    return max_;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyBladeTrap::UpdateIdle() -> void {
    if (::ProjectZ::InGame::Map::Camera::get_ClassicMode())
    {
        if ((!(this->_field).Contains(::ProjectZ::InGame::Map::MapManager::ObjLink->get_CenterPosition())))
        {
            return;
        }
        else
        {
            (this->_cTimer -= ::ProjectZ::Game1::DeltaTime);
        }
        if ((this->_cTimer > 0.0f))
        {
            return;
        }
    }
    {
        int32_t i = 0;
        for (; (i < this->_directions->get_Length()); (i++))
        {
            if ((this->_collisionRectangles->at(i)).Intersects(::ProjectZ::InGame::Map::MapManager::ObjLink->get_BodyRectangle()))
            {
                int32_t predicted = this->PredictMaxMove(i);
                if ((predicted < 2))
                {
                    return;
                }
                (this->_maxPosition->at(i) = predicted);
                ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(1064), true, 1.0f, 0.0f, false, 0.0f);
                this->_aiComponent->ChangeState(__S(1062), false);
                (this->_moveDir = i);
            }
        }
    }
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyBladeTrap::UpdateSnap() -> void {
    (this->_movePosition += (2.0f * ::ProjectZ::Game1::TimeMultiplier));
    if ((this->_movePosition >= static_cast<float>(this->_maxPosition->at(this->_moveDir))))
    {
        (this->_movePosition = static_cast<float>(this->_maxPosition->at(this->_moveDir)));
        this->_aiComponent->ChangeState(__S(1018), false);
        ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(238), true, 1.0f, 0.0f, false, 0.0f);
    }
    this->UpdatePosition();
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyBladeTrap::UpdateMoveBack() -> void {
    if ((this->_movePosition > 0.0f))
    {
        (this->_movePosition -= (0.5f * ::ProjectZ::Game1::TimeMultiplier));
    }
    else
    {
        (this->_movePosition = 0.0f);
        this->_aiComponent->ChangeState(__S(1063), false);
        if ((this->_useWarning && (!this->_warningShot)))
        {
            (this->_warningShot = true);
            (this->_travelDistance->at(2) = (this->_top * 16));
            (this->_travelDistance->at(3) = (this->_bottom * 16));
        }
    }
    this->UpdatePosition();
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyBladeTrap::UpdatePosition() -> void {
    this->EntityPosition->Set_Vector2((this->_startPosition + (this->_directions->at(this->_moveDir) * this->_movePosition)));
}

// ---- EnemyFireball.cs
auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyFireball::__ctor(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY, float speed, bool blink, double hitDelay) -> ::ProjectZ::InGame::GameObjects::Enemies::EnemyFireball* {
    this->_liveTime = 2500.0;
    this->light_source = true;
    this->light_red = 255;
    this->light_grn = 240;
    this->light_blu = 235;
    this->light_bright = 0.75f;
    this->light_size = 30;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    ::System::String* modFile = ::System::IO::Path::Combine(::ProjectZ::InGame::Things::Values::get_PathLAHDMods(), __S(1137));
    ::ProjectZ::InGame::Things::ModFile::Parse(modFile, static_cast<::System::Object*>(this));
    (this->Tags = ::ProjectZ::InGame::Things::Values_GameObjectTag::Enemy);
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>(posX), static_cast<float>(posY), 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(-5, -5, 10, 10));
    (this->CanReset = true);
    (this->OnReset = ([&]() { auto __t1 = this; return ::System::Delegate<void()>::Method((intptr_t)671, __t1, [__t1]() -> void { __t1->Reset(); }); }()));
    ::ProjectZ::InGame::GameObjects::Base::Animator* animator = ::ProjectZ::InGame::SaveLoad::AnimatorSaveLoad::LoadAnimator(__S(1138), false);
    animator->Play_s(__S(96));
    (this->_sprite = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_CPosition(this->EntityPosition));
    ::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent* animationComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent>())->__ctor(animator, this->_sprite, ::Microsoft::Xna::Framework::Vector2(-5.0f, -5.0f));
    (this->_body = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent* { auto __t2 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent>())->__ctor(this->EntityPosition, -5, -5, 10, 10, 8); (__t2->FieldRectangle = ::ProjectZ::Base::RectangleF::op_Implicit(map->GetField_i_i(posX, posY))); (__t2->FieldLocked = false); (__t2->IgnoresZ = true); (__t2->IgnoreHoles = true); (__t2->CollisionTypes = ::ProjectZ::InGame::Things::Values_CollisionTypes::None); return __t2; }()));
    (this->_blink = blink);
    (this->_hitDelay = hitDelay);
    ::Microsoft::Xna::Framework::Vector2 playerDirection = (::Microsoft::Xna::Framework::Vector2(::ProjectZ::InGame::Map::MapManager::ObjLink->EntityPosition->get_X(), (::ProjectZ::InGame::Map::MapManager::ObjLink->EntityPosition->get_Y() - 4.0f)) - this->EntityPosition->get_Position());
    if ((playerDirection != ::Microsoft::Xna::Framework::Vector2::get_Zero()))
    {
        (playerDirection).Normalize();
    }
    (this->_body->VelocityTarget = (playerDirection * speed));
    (this->_damageBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, -3.0f, -3.0f, 0.0f, 6.0f, 6.0f, 4.0f, false));
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* hittableBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, -4.0f, -4.0f, 0.0f, 8.0f, 8.0f, 8.0f, false);
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_body));
    ([&]() { auto __t3 = ::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent::Index; auto __t4 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_damageField = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent* { auto __t5 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent>())->__ctor(this->_damageBox, ::ProjectZ::InGame::Things::HitType::Enemy, 2); (__t5->OnDamagedPlayer = ([&]() { auto __t6 = this; return ::System::Delegate<void()>::Method((intptr_t)672, __t6, [__t6]() -> void { __t6->OnDamagedPlayer(); }); }())); return __t5; }()))); this->AddComponent(__t3, __t4); }());
    ([&]() { auto __t7 = ::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent::Index; auto __t8 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_hitComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent>())->__ctor(hittableBox, ([&]() { auto __t9 = this; return ::System::Delegate<::ProjectZ::InGame::Things::Values_HitCollision(::ProjectZ::InGame::GameObjects::Base::GameObject*, ::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::Things::HitType, int32_t, bool)>::Method((intptr_t)673, __t9, [__t9](::ProjectZ::InGame::GameObjects::Base::GameObject* __a0, ::Microsoft::Xna::Framework::Vector2 __a1, ::ProjectZ::InGame::Things::HitType __a2, int32_t __a3, bool __a4) -> ::ProjectZ::InGame::Things::Values_HitCollision { return __t9->OnHit(__a0, __a1, __a2, __a3, __a4); }); }())))); this->AddComponent(__t7, __t8); }());
    ([&]() { auto __t10 = ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent::Index; auto __t11 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_pushComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent>())->__ctor_CBox_PushableTemplate(this->_damageBox, ([&]() { auto __t12 = this; return ::System::Delegate<bool(::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType)>::Method((intptr_t)674, __t12, [__t12](::Microsoft::Xna::Framework::Vector2 __a0, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType __a1) -> bool { return __t12->OnPush(__a0, __a1); }); }())))); this->AddComponent(__t10, __t11); }());
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent>())->__ctor_UpdateTemplate(([&]() { auto __t13 = this; return ::System::Delegate<void()>::Method((intptr_t)675, __t13, [__t13]() -> void { __t13->Update(); }); }()))));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BaseAnimationComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(animationComponent));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DrawCSpriteComponent>())->__ctor(this->_sprite, ::ProjectZ::InGame::Things::Values::LayerTop)));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::LightDrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::LightDrawComponent>())->__ctor_DrawTemplate(([&]() { auto __t14 = this; return ::System::Delegate<void(::Microsoft::Xna::Framework::Graphics::SpriteBatch*)>::Method((intptr_t)676, __t14, [__t14](::Microsoft::Xna::Framework::Graphics::SpriteBatch* __a0) -> void { __t14->DrawLight(__a0); }); }()))));
    this->Map->Objects->RegisterAlwaysAnimateObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyFireball::OnDamagedPlayer() -> void {
    { auto __t1 = this->OnHitPlayer; if (__t1 != nullptr) { __t1->Invoke(); } };
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyFireball::Reset() -> void {
    (this->_sprite->IsVisible = false);
    (this->_damageField->IsActive = false);
    this->Map->Objects->DeleteObjects->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyFireball::SetVelocity(::Microsoft::Xna::Framework::Vector2 velocity) -> void {
    (this->_body->VelocityTarget = velocity);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyFireball::Update() -> void {
    if ((this->_hitDelay > 0.0))
    {
        (this->_hitDelay -= static_cast<double>(::ProjectZ::Game1::DeltaTime));
    }
    (this->_liveTime -= static_cast<double>(::ProjectZ::Game1::DeltaTime));
    if ((this->_blink && (!::ProjectZ::InGame::Things::GameSettings::EpilepsySafe)))
    {
        (this->_sprite->SpriteShader = ((::System::fmod_(::ProjectZ::Game1::TotalGameTime, 132.0) < 66.0) ? ::ProjectZ::InGame::Graphics::Resources::DamageSpriteShader0 : static_cast<::ProjectZ::InGame::Graphics::SpriteShader*>(nullptr)));
    }
    if ((this->_liveTime <= 125.0))
    {
        (this->_sprite->Color = (::Microsoft::Xna::Framework::Color::get_White() * (static_cast<float>(this->_liveTime) / 125.0f)));
    }
    if ((this->_liveTime <= 0.0))
    {
        this->Delete();
        return;
    }
    if (this->_reflected)
    {
        ::ProjectZ::InGame::Things::Values_HitCollision collision = this->Map->Objects->Hit_GameObject_Vector2_Box_HitType_i_b_b(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(::ProjectZ::InGame::Map::MapManager::ObjLink), this->EntityPosition->get_Position(), this->_damageBox->Box, ::ProjectZ::InGame::Things::HitType::Bow, 2, false, false);
        if (((collision & ::ProjectZ::InGame::Things::Values_HitCollision::Enemy) != static_cast<::ProjectZ::InGame::Things::Values_HitCollision>(0)))
        {
            this->Map->Objects->DeleteObjects->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
        }
    }
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyFireball::OnPush(::Microsoft::Xna::Framework::Vector2 vecDirection, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType type) -> bool {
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
                if ((this->_hitDelay <= 0.0))
                {
                    this->OnDeath(false);
                }
            }
        }
    }
    return true;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyFireball::Reflect(::Microsoft::Xna::Framework::Vector2 shieldDirection) -> void {
    ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(1023), true, 1.0f, 0.0f, false, 0.0f);
    (this->_reflected = true);
    (this->_hitComponent->IsActive = false);
    (this->_damageField->IsActive = false);
    (this->_pushComponent->IsActive = false);
    (this->_liveTime = 4000.0);
    (shieldDirection).Normalize();
    ::Microsoft::Xna::Framework::Vector2 incoming = this->_body->VelocityTarget;
    ::Microsoft::Xna::Framework::Vector2 reflected = ((incoming - ((2.0f * ::Microsoft::Xna::Framework::Vector2::Dot(incoming, shieldDirection)) * shieldDirection)) * 1.75f);
    (this->_body->VelocityTarget = reflected);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyFireball::OnDeath(bool playSound) -> void {
    if (playSound)
    {
        ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(682), true, 1.0f, 0.0f, false, 0.0f);
    }
    bool blink = (this->_blink || this->_hitBlink);
    (this->_deathAnimation = static_cast<::ProjectZ::InGame::GameObjects::Effects::ObjAnimator*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Effects::ObjFireballDeath>())->__ctor(this->Map, static_cast<int32_t>((this->EntityPosition->get_Position()).X), static_cast<int32_t>((this->EntityPosition->get_Position()).Y), -8, -8, blink)));
    this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this->_deathAnimation));
    this->Delete();
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyFireball::Delete() -> void {
    this->Map->Objects->DeleteObjects->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyFireball::OnHit(::ProjectZ::InGame::GameObjects::Base::GameObject* originObject, ::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::Things::HitType hitType, int32_t damage, bool pieceOfPower) -> ::ProjectZ::InGame::Things::Values_HitCollision {
    if (((hitType & ::ProjectZ::InGame::Things::HitType::Sword) == static_cast<::ProjectZ::InGame::Things::HitType>(0)))
    {
        return ::ProjectZ::InGame::Things::Values_HitCollision::None;
    }
    if ((this->_hitDelay > 0.0))
    {
        return ::ProjectZ::InGame::Things::Values_HitCollision::None;
    }
    (this->_hitBlink = true);
    ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(682), true, 1.0f, 0.0f, false, 0.0f);
    this->OnDeath(true);
    return ::ProjectZ::InGame::Things::Values_HitCollision::Enemy;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyFireball::DrawLight(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch) -> void {
    if ((this->light_source && ::ProjectZ::InGame::Things::GameSettings::ObjectLights))
    {
        ::Microsoft::Xna::Framework::Color _lightColor = ::Microsoft::Xna::Framework::Color(this->light_red, this->light_grn, this->light_blu);
        ::Microsoft::Xna::Framework::Rectangle _lightRectangle = ::Microsoft::Xna::Framework::Rectangle((static_cast<int32_t>(this->EntityPosition->get_X()) - (this->light_size / 2)), (static_cast<int32_t>(this->EntityPosition->get_Y()) - (this->light_size / 2)), this->light_size, this->light_size);
        spriteBatch->Draw(::ProjectZ::InGame::Graphics::Resources::SprLight, _lightRectangle, (_lightColor * this->light_bright));
    }
}

// ---- EnemyLikeLike.cs
auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyLikeLike::__ctor_0() -> ::ProjectZ::InGame::GameObjects::Enemies::EnemyLikeLike* {
    this->_moveSpeed = 0.5f;
    this->_lives = ::ProjectZ::InGame::GameObjects::EnemyLives::LikeLike;
    this->_dropIndex = 4;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_s(__S(1203));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyLikeLike::__ctor_Map_i_i(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY) -> ::ProjectZ::InGame::GameObjects::Enemies::EnemyLikeLike* {
    this->_moveSpeed = 0.5f;
    this->_lives = ::ProjectZ::InGame::GameObjects::EnemyLives::LikeLike;
    this->_dropIndex = 4;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->Tags = ::ProjectZ::InGame::Things::Values_GameObjectTag::Enemy);
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>((posX + 8)), static_cast<float>((posY + 16)), 0.0f));
    (this->ResetPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>((posX + 8)), static_cast<float>((posY + 16)), 0.0f));
    this->EntityPosition->AddPositionListener(::System::TypeOf<::ProjectZ::InGame::GameObjects::Enemies::EnemyLikeLike>(), ([&]() { auto __t1 = this; return ::System::Delegate<void(::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition*)>::Method((intptr_t)859, __t1, [__t1](::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition* __a0) -> void { __t1->UpdatePosition(__a0); }); }()));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(-8, -16, 16, 16));
    (this->CanReset = true);
    (this->OnReset = ([&]() { auto __t2 = this; return ::System::Delegate<void()>::Method((intptr_t)860, __t2, [__t2]() -> void { __t2->Reset(); }); }()));
    (this->_animator = ::ProjectZ::InGame::SaveLoad::AnimatorSaveLoad::LoadAnimator(__S(1204), false));
    this->_animator->Play_s(__S(96));
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite* sprite = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_CPosition(this->EntityPosition);
    ::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent* animationComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent>())->__ctor(this->_animator, sprite, ::Microsoft::Xna::Framework::Vector2(-8.0f, -16.0f));
    (this->_body = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent* { auto __t3 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent>())->__ctor(this->EntityPosition, -7, -14, 14, 14, 8); (__t3->MoveCollision = ([&]() { auto __t4 = this; return ::System::Delegate<void(::ProjectZ::InGame::Things::Values_BodyCollision)>::Method((intptr_t)861, __t4, [__t4](::ProjectZ::InGame::Things::Values_BodyCollision __a0) -> void { __t4->OnCollision(__a0); }); }())); (__t3->CollisionTypes = static_cast<::ProjectZ::InGame::Things::Values_CollisionTypes>(1048593)); (__t3->AvoidTypes = static_cast<::ProjectZ::InGame::Things::Values_CollisionTypes>(130)); (__t3->FieldRectangle = ::ProjectZ::Base::RectangleF::op_Implicit(map->GetField_i_i(posX, posY))); (__t3->Bounciness = 0.25f); (__t3->Drag = 0.85f); (__t3->AbsorbPercentage = 0.75f); return __t3; }()));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateMove = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t5 = this; return ::System::Delegate<void()>::Method((intptr_t)862, __t5, [__t5]() -> void { __t5->UpdateMoving(); }); }()));
    stateMove->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerRandomTime>())->__ctor(([&]() { auto __t6 = this; return ::System::Delegate<void()>::Method((intptr_t)863, __t6, [__t6]() -> void { __t6->ChangeDirection(); }); }()), 350, 650)));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateTrap = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t7 = this; return ::System::Delegate<void()>::Method((intptr_t)864, __t7, [__t7]() -> void { __t7->UpdateTrap(); }); }()));
    (this->_aiComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AiComponent>())->__ctor());
    this->_aiComponent->States->Add(__S(709), stateMove);
    this->_aiComponent->States->Add(__S(1034), stateTrap);
    (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiFallState>())->__ctor(this->_aiComponent, this->_body, ([&]() { auto __t8 = this; return ::System::Delegate<void()>::Method((intptr_t)865, __t8, [__t8]() -> void { __t8->OnHoleAbsorb(); }); }()), static_cast<::System::Delegate<void()>*>(nullptr), 600);
    (this->_damageState = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiDamageState* { auto __t9 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiDamageState>())->__ctor(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this), this->_body, this->_aiComponent, sprite, this->_lives, this->_dropIndex, true, true, 396); (__t9->OnBurn = ([&]() { auto __t10 = this; return ::System::Delegate<void()>::Method((intptr_t)866, __t10, [__t10]() -> void { __t10->OnBurn(); }); }())); return __t9; }()));
    (this->_damageState->OnDeath = ([&]() { auto __t11 = this; return ::System::Delegate<void(bool)>::Method((intptr_t)867, __t11, [__t11](bool __a0) -> void { __t11->OnDeath(__a0); }); }()));
    this->ToMoving(true);
    (this->_direction = ::ProjectZ::Game1::RandomNumber->Next(0, 4));
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* boxHittable = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f(this->EntityPosition, -8.0f, -16.0f, 16.0f, 16.0f, 8.0f);
    (this->_collisionBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f(this->EntityPosition, -5.0f, -10.0f, 10.0f, 8.0f, 2.0f));
    ([&]() { auto __t12 = ::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent::Index; auto __t13 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_hitComponent = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent* { auto __t15 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent>())->__ctor(boxHittable, ([&]() { auto __t14 = this; return ::System::Delegate<::ProjectZ::InGame::Things::Values_HitCollision(::ProjectZ::InGame::GameObjects::Base::GameObject*, ::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::Things::HitType, int32_t, bool)>::Method((intptr_t)868, __t14, [__t14](::ProjectZ::InGame::GameObjects::Base::GameObject* __a0, ::Microsoft::Xna::Framework::Vector2 __a1, ::ProjectZ::InGame::Things::HitType __a2, int32_t __a3, bool __a4) -> ::ProjectZ::InGame::Things::Values_HitCollision { return __t14->OnHit(__a0, __a1, __a2, __a3, __a4); }); }())); (__t15->ArrowMultiplier = true); (__t15->BombMultiplier = true); (__t15->BoomerangMultiplier = true); return __t15; }()))); this->AddComponent(__t12, __t13); }());
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_body));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::AiComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_aiComponent));
    ([&]() { auto __t16 = ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent::Index; auto __t17 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_pushComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent>())->__ctor_CBox_PushableTemplate(this->_body->BodyBox, ([&]() { auto __t18 = this; return ::System::Delegate<bool(::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType)>::Method((intptr_t)869, __t18, [__t18](::Microsoft::Xna::Framework::Vector2 __a0, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType __a1) -> bool { return __t18->OnPush(__a0, __a1); }); }())))); this->AddComponent(__t16, __t17); }());
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BaseAnimationComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(animationComponent));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawComponent>())->__ctor_BodyComponent_CSprite_i(this->_body, sprite, ::ProjectZ::InGame::Things::Values::LayerPlayer)));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawShadowComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DrawShadowCSpriteComponent>())->__ctor(sprite)));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyLikeLike::Reset() -> void {
    this->_animator->Continue();
    (this->_collisionTimer = 0.0f);
    (this->_hitComponent->IsActive = true);
    (this->_pushComponent->IsActive = true);
    this->_aiComponent->ChangeState(__S(709), false);
    this->_aiComponent->ChangeState(__S(709), false);
    (this->_damageState->CurrentLives = ::ProjectZ::InGame::GameObjects::EnemyLives::LikeLike);
    (this->_animator->SpeedMultiplier = 1.0f);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyLikeLike::OnBurn() -> void {
    this->_animator->Pause();
    (this->_hitComponent->IsActive = false);
    (this->_pushComponent->IsActive = false);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyLikeLike::UpdatePosition(::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition* newPosition) -> void {
    if (this->_hasPlayerTrapped)
    {
        ::ProjectZ::InGame::Map::MapManager::ObjLink->SetPosition(newPosition->get_Position());
    }
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyLikeLike::ToMoving(bool init) -> void {
    this->ChangeDirection();
    (this->_animator->SpeedMultiplier = 1.0f);
    this->_aiComponent->ChangeState(__S(709), false);
    (this->_hasPlayerTrapped = false);
    (this->_body->Drag = 0.85f);
    (this->_collisionTimer = static_cast<float>((init ? 0 : 1750)));
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyLikeLike::UpdateMoving() -> void {
    if ((this->_collisionTimer > 0.0f))
    {
        (this->_collisionTimer -= ::ProjectZ::Game1::DeltaTime);
    }
    if ((((this->_collisionTimer <= 0.0f) && (!::ProjectZ::InGame::Map::MapManager::ObjLink->IsTrapped())) && (this->_collisionBox->Box).Intersects(::ProjectZ::InGame::Map::MapManager::ObjLink->get_Body()->BodyBox->Box)))
    {
        this->ToTrap();
    }
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyLikeLike::ToTrap() -> void {
    ::ProjectZ::InGame::Map::MapManager::ObjLink->TrapPlayer(false);
    ::ProjectZ::InGame::Map::MapManager::ObjLink->SetPosition(::Microsoft::Xna::Framework::Vector2((this->EntityPosition->get_Position()).X, (this->EntityPosition->get_Y() - 1.0f)));
    if ((!this->_stoleShield))
    {
        (this->_stoleShield = ::ProjectZ::InGame::Map::MapManager::ObjLink->StealShield());
        if (this->_stoleShield)
        {
            (this->_damageState->SpawnPowerups = false);
            (this->_damageState->DropTableIndex = 13);
        }
    }
    (this->_animator->SpeedMultiplier = 2.0f);
    this->_aiComponent->ChangeState(__S(1034), false);
    (this->_body->VelocityTarget = ::Microsoft::Xna::Framework::Vector2::get_Zero());
    (this->_body->Drag = 0.0f);
    (this->_hasPlayerTrapped = true);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyLikeLike::UpdateTrap() -> void {
    ::Microsoft::Xna::Framework::Vector2 linkPos = ::ProjectZ::InGame::Map::MapManager::ObjLink->get_Position();
    ::Microsoft::Xna::Framework::Vector2 likePos = ::Microsoft::Xna::Framework::Vector2((this->EntityPosition->get_Position()).X, (this->EntityPosition->get_Y() - 1.0f));
    if ((!::ProjectZ::InGame::Map::MapManager::ObjLink->IsTrapped()))
    {
        this->ToMoving(false);
    }
    else
    {
        if ((::ProjectZ::InGame::Map::MapManager::ObjLink->IsTrapped() && (linkPos != likePos)))
        {
            ::ProjectZ::InGame::Map::MapManager::ObjLink->SetPosition(likePos);
        }
    }
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyLikeLike::ChangeDirection() -> void {
    (this->_direction = ::ProjectZ::Game1::RandomNumber->Next(0, 4));
    (this->_body->VelocityTarget = (::ProjectZ::InGame::GameObjects::Base::AnimationHelper::DirectionOffset->at(this->_direction) * this->_moveSpeed));
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyLikeLike::OnDeath(bool pieceOfPower) -> void {
    this->_damageState->BaseOnDeath(pieceOfPower);
    if (this->_hasPlayerTrapped)
    {
        ::ProjectZ::InGame::Map::MapManager::ObjLink->FreeTrappedPlayer();
    }
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyLikeLike::OnPush(::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType type) -> bool {
    if ((type == ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType::Impact))
    {
        (this->_body->Velocity = ::Microsoft::Xna::Framework::Vector3(((direction).X * 2.5f), ((direction).Y * 2.5f), (this->_body->Velocity).Z));
    }
    return true;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyLikeLike::OnCollision(::ProjectZ::InGame::Things::Values_BodyCollision direction) -> void {
    if (!::System::String::op_Equality(this->_aiComponent->CurrentStateId, __S(709)))
    {
        return;
    }
    if (((direction & static_cast<::ProjectZ::InGame::Things::Values_BodyCollision>(96)) != static_cast<::ProjectZ::InGame::Things::Values_BodyCollision>(0)))
    {
        (this->_direction = ((this->_direction + 2) % 4));
        (this->_body->VelocityTarget = (::ProjectZ::InGame::GameObjects::Base::AnimationHelper::DirectionOffset->at(this->_direction) * this->_moveSpeed));
    }
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyLikeLike::OnHoleAbsorb() -> void {
    (this->_animator->SpeedMultiplier = 3.0f);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyLikeLike::OnHit(::ProjectZ::InGame::GameObjects::Base::GameObject* gameObject, ::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::Things::HitType hitType, int32_t damage, bool pieceOfPower) -> ::ProjectZ::InGame::Things::Values_HitCollision {
    if ((this->_hasPlayerTrapped && ((hitType & ::ProjectZ::InGame::Things::HitType::Sword) != static_cast<::ProjectZ::InGame::Things::HitType>(0))))
    {
        return ::ProjectZ::InGame::Things::Values_HitCollision::None;
    }
    if ((this->_hasPlayerTrapped && ((((hitType == ::ProjectZ::InGame::Things::HitType::Boomerang) || (hitType == ::ProjectZ::InGame::Things::HitType::Bow)) || (hitType == ::ProjectZ::InGame::Things::HitType::Hookshot)) || (hitType == ::ProjectZ::InGame::Things::HitType::MagicRod))))
    {
        (this->_hasPlayerTrapped = false);
        ::ProjectZ::InGame::Map::MapManager::ObjLink->FreeTrappedPlayer();
        (direction = ::ProjectZ::InGame::Map::MapManager::ObjLink->get_ForwardVector());
    }
    ::ProjectZ::InGame::Things::Values_HitCollision hit = this->_damageState->OnHit(gameObject, direction, hitType, damage, pieceOfPower);
    if ((this->_damageState->CurrentLives <= 0))
    {
        (this->_hitComponent->IsActive = false);
        (this->_pushComponent->IsActive = false);
    }
    return hit;
}

// ---- EnemyPodoboo.cs
auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyPodoboo::__ctor_0() -> ::ProjectZ::InGame::GameObjects::Enemies::EnemyPodoboo* {
    this->light_source = true;
    this->light_red = 255;
    this->light_grn = 200;
    this->light_blu = 200;
    this->light_bright = 0.75f;
    this->light_size = 64;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_s(__S(1257));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyPodoboo::__ctor_Map_i_i_i(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY, int32_t timeOffset) -> ::ProjectZ::InGame::GameObjects::Enemies::EnemyPodoboo* {
    this->light_source = true;
    this->light_red = 255;
    this->light_grn = 200;
    this->light_blu = 200;
    this->light_bright = 0.75f;
    this->light_size = 64;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    ::System::String* modFile = ::System::IO::Path::Combine(::ProjectZ::InGame::Things::Values::get_PathLAHDMods(), __S(1258));
    ::ProjectZ::InGame::Things::ModFile::Parse(modFile, static_cast<::System::Object*>(this));
    (this->Tags = ::ProjectZ::InGame::Things::Values_GameObjectTag::Enemy);
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>((posX + 8)), static_cast<float>((posY + 16)), 0.0f));
    (this->ResetPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>((posX + 8)), static_cast<float>((posY + 16)), 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(-32, -40, 64, 64));
    (this->CanReset = true);
    (this->OnReset = ([&]() { auto __t1 = this; return ::System::Delegate<void()>::Method((intptr_t)1057, __t1, [__t1]() -> void { __t1->Reset(); }); }()));
    (this->_startPosition = this->EntityPosition->get_Position());
    ::ProjectZ::InGame::GameObjects::Base::Animator* animator = ::ProjectZ::InGame::SaveLoad::AnimatorSaveLoad::LoadAnimator(__S(1259), false);
    animator->Play_s(__S(96));
    (this->_sprite = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_CPosition(this->EntityPosition));
    (this->_animationComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent>())->__ctor(animator, this->_sprite, ::Microsoft::Xna::Framework::Vector2(0.0f, -8.0f)));
    (this->_body = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent* { auto __t2 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent>())->__ctor(this->EntityPosition, -5, -13, 10, 10, 8); (__t2->FieldRectangle = ::ProjectZ::Base::RectangleF::op_Implicit(map->GetField_i_i(posX, posY))); (__t2->Gravity2D = 0.05f); (__t2->CollisionTypes = ::ProjectZ::InGame::Things::Values_CollisionTypes::None); (__t2->SplashEffect = false); return __t2; }()));
    (this->_aiComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AiComponent>())->__ctor());
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateFlying = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t4 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t3 = this; return ::System::Delegate<void()>::Method((intptr_t)1058, __t3, [__t3]() -> void { __t3->UpdateFlying(); }); }())); (__t4->Init = ([&]() { auto __t5 = this; return ::System::Delegate<void()>::Method((intptr_t)1059, __t5, [__t5]() -> void { __t5->InitFlying(); }); }())); return __t4; }());
    stateFlying->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>(([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown* { auto __t7 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown>())->__ctor(250, static_cast<::System::Delegate<void(double)>*>(nullptr), ([&]() { auto __t6 = this; return ::System::Delegate<void()>::Method((intptr_t)1060, __t6, [__t6]() -> void { __t6->SpawnParticle(); }); }()), true); (__t7->ResetAfterEnd = true); return __t7; }())));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateHidden = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t8 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0(); (__t8->Init = ([&]() { auto __t9 = this; return ::System::Delegate<void()>::Method((intptr_t)1061, __t9, [__t9]() -> void { __t9->InitHidden(); }); }())); return __t8; }());
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown* hiddenCountdown = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown>())->__ctor(2000, static_cast<::System::Delegate<void(double)>*>(nullptr), ::System::Delegate<void()>::New({static_cast<::System::Object*>(this)}, [=, this]() -> void
        {
            this->_aiComponent->ChangeState(__S(885), false);
            return;
        }), true);
    stateHidden->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>(hiddenCountdown));
    this->_aiComponent->States->Add(__S(885), stateFlying);
    this->_aiComponent->States->Add(__S(759), stateHidden);
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* damageBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, -3.0f, -11.0f, 0.0f, 6.0f, 6.0f, 8.0f, true);
    ([&]() { auto __t10 = ::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent::Index; auto __t11 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_damageField = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent>())->__ctor(damageBox, ::ProjectZ::InGame::Things::HitType::Enemy, 2))); this->AddComponent(__t10, __t11); }());
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_body));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::AiComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_aiComponent));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BaseAnimationComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_animationComponent));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DrawCSpriteComponent>())->__ctor(this->_sprite, ::ProjectZ::InGame::Things::Values::LayerBottom)));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::LightDrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::LightDrawComponent>())->__ctor_DrawTemplate(([&]() { auto __t12 = this; return ::System::Delegate<void(::Microsoft::Xna::Framework::Graphics::SpriteBatch*)>::Method((intptr_t)1062, __t12, [__t12](::Microsoft::Xna::Framework::Graphics::SpriteBatch* __a0) -> void { __t12->DrawLight(__a0); }); }()))));
    this->_aiComponent->ChangeState(__S(759), false);
    (hiddenCountdown->CurrentTime = static_cast<double>(timeOffset));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyPodoboo::Reset() -> void {
    this->_aiComponent->ChangeState(__S(759), false);
    this->_aiComponent->ChangeState(__S(759), false);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyPodoboo::InitFlying() -> void {
    (this->_sprite->IsVisible = true);
    (this->_damageField->IsActive = true);
    (this->_body->IsActive = true);
    ((this->_body->Velocity).Y = -2.7f);
    this->SpawnSplash();
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyPodoboo::UpdateFlying() -> void {
    (this->_sprite->SpriteShader = ((::System::fmod_(::ProjectZ::Game1::TotalGameTime, 133.3333282470703) >= 66.66666412353516) ? ::ProjectZ::InGame::Graphics::Resources::DamageSpriteShader0 : static_cast<::ProjectZ::InGame::Graphics::SpriteShader*>(nullptr)));
    if ((((this->_body->Velocity).Y > 0.0f) && (!this->_animationComponent->get_MirroredV())))
    {
        this->_animationComponent->set_MirroredV(true);
    }
    if ((this->EntityPosition->get_Y() > (this->_startPosition).Y))
    {
        this->SpawnSplash();
        this->_aiComponent->ChangeState(__S(759), false);
    }
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyPodoboo::InitHidden() -> void {
    this->EntityPosition->Set_Vector2(this->_startPosition);
    (this->_body->IsActive = false);
    (this->_sprite->IsVisible = false);
    (this->_damageField->IsActive = false);
    this->_animationComponent->set_MirroredV(false);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyPodoboo::SpawnParticle() -> void {
    ::ProjectZ::InGame::GameObjects::Enemies::EnemyPodobooParticle* particle = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Enemies::EnemyPodobooParticle>())->__ctor(this->Map, ::Microsoft::Xna::Framework::Vector2(this->EntityPosition->get_X(), this->EntityPosition->get_Y()), this->_animationComponent->get_MirroredV());
    this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(particle));
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyPodoboo::SpawnSplash() -> void {
    this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Enemies::EnemyPodobooSplash>())->__ctor(this->Map, ::Microsoft::Xna::Framework::Vector2((this->_startPosition).X, (this->_startPosition).Y), ::Microsoft::Xna::Framework::Vector2(-0.5f, -0.85f))));
    this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Enemies::EnemyPodobooSplash>())->__ctor(this->Map, ::Microsoft::Xna::Framework::Vector2((this->_startPosition).X, (this->_startPosition).Y), ::Microsoft::Xna::Framework::Vector2(0.5f, -0.85f))));
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyPodoboo::DrawLight(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch) -> void {
    if ((this->light_source && ::ProjectZ::InGame::Things::GameSettings::ObjectLights))
    {
        ::ProjectZ::InGame::Graphics::DrawHelper::DrawLight(spriteBatch, ::Microsoft::Xna::Framework::Rectangle((static_cast<int32_t>(this->EntityPosition->get_X()) - (this->light_size / 2)), (static_cast<int32_t>(this->EntityPosition->get_Y()) - (this->light_size / 2)), this->light_size, this->light_size), (::Microsoft::Xna::Framework::Color(this->light_red, this->light_grn, this->light_blu) * this->light_bright));
    }
}

// ---- EnemySpikedThwomp.cs
auto ::ProjectZ::InGame::GameObjects::Things::EnemySpikedThwomp::__ctor_0() -> ::ProjectZ::InGame::GameObjects::Things::EnemySpikedThwomp* {
    this->_collidingObjects = ::System::gc_new<::System::Collections::Generic::List<::ProjectZ::InGame::GameObjects::Base::GameObject*>>();
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_s(__S(1415));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Things::EnemySpikedThwomp::__ctor_Map_i_i(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY) -> ::ProjectZ::InGame::GameObjects::Things::EnemySpikedThwomp* {
    this->_collidingObjects = ::System::gc_new<::System::Collections::Generic::List<::ProjectZ::InGame::GameObjects::Base::GameObject*>>();
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>((posX + 16)), static_cast<float>((posY + 16)), 0.0f));
    (this->ResetPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>((posX + 16)), static_cast<float>((posY + 16)), 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(-16, -16, 32, 32));
    (this->CanReset = true);
    (this->OnReset = ([&]() { auto __t1 = this; return ::System::Delegate<void()>::Method((intptr_t)1409, __t1, [__t1]() -> void { __t1->Reset(); }); }()));
    (this->_startPosition = this->EntityPosition->get_Position());
    (this->_body = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent* { auto __t2 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent>())->__ctor(this->EntityPosition, -16, -16, 32, 31, 8); (__t2->Gravity2D = 0.175f); (__t2->IgnoresZ = true); (__t2->CollisionTypes = static_cast<::ProjectZ::InGame::Things::Values_CollisionTypes>(1048705)); (__t2->MoveCollision = ([&]() { auto __t3 = this; return ::System::Delegate<void(::ProjectZ::InGame::Things::Values_BodyCollision)>::Method((intptr_t)1410, __t3, [__t3](::ProjectZ::InGame::Things::Values_BodyCollision __a0) -> void { __t3->OnCollision(__a0); }); }())); return __t2; }()));
    (this->_animator = ::ProjectZ::InGame::SaveLoad::AnimatorSaveLoad::LoadAnimator(__S(1416), false));
    this->_animator->Play_s(__S(236));
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite* sprite = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_CPosition(this->EntityPosition);
    ::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent* animationComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent>())->__ctor(this->_animator, sprite, ::Microsoft::Xna::Framework::Vector2(-16.0f, -16.0f));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateIdle = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t4 = this; return ::System::Delegate<void()>::Method((intptr_t)1411, __t4, [__t4]() -> void { __t4->UpdateIdle(); }); }()));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateAttack = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0();
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateAttackCooldown = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0();
    stateAttackCooldown->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown>())->__ctor(1000, static_cast<::System::Delegate<void(double)>*>(nullptr), ([&]() { auto __t5 = this; return ::System::Delegate<void()>::Method((intptr_t)1412, __t5, [__t5]() -> void { __t5->ToGoingUp(); }); }()), true)));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateGoingUp = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t6 = this; return ::System::Delegate<void()>::Method((intptr_t)1413, __t6, [__t6]() -> void { __t6->UpdateGoingUp(); }); }()));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateUpWaiting = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0();
    stateUpWaiting->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown>())->__ctor(600, static_cast<::System::Delegate<void(double)>*>(nullptr), ([&]() { auto __t7 = this; return ::System::Delegate<void()>::Method((intptr_t)1414, __t7, [__t7]() -> void { __t7->ToIdle(); }); }()), true)));
    (this->_aiComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AiComponent>())->__ctor());
    this->_aiComponent->States->Add(__S(96), stateIdle);
    this->_aiComponent->States->Add(__S(236), stateAttack);
    this->_aiComponent->States->Add(__S(1417), stateAttackCooldown);
    this->_aiComponent->States->Add(__S(1418), stateGoingUp);
    this->_aiComponent->States->Add(__S(1419), stateUpWaiting);
    this->_aiComponent->ChangeState(__S(96), false);
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* damageBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f(this->EntityPosition, -14.0f, -16.0f, 28.0f, 32.0f, 4.0f);
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* hittableBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f(this->EntityPosition, -14.0f, -16.0f, 28.0f, 32.0f, 8.0f);
    (this->_collisionBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f(this->EntityPosition, -16.0f, -16.0f, 32.0f, 4.0f, 8.0f));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent>())->__ctor(hittableBox, ([&]() { auto __t8 = this; return ::System::Delegate<::ProjectZ::InGame::Things::Values_HitCollision(::ProjectZ::InGame::GameObjects::Base::GameObject*, ::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::Things::HitType, int32_t, bool)>::Method((intptr_t)1415, __t8, [__t8](::ProjectZ::InGame::GameObjects::Base::GameObject* __a0, ::Microsoft::Xna::Framework::Vector2 __a1, ::ProjectZ::InGame::Things::HitType __a2, int32_t __a3, bool __a4) -> ::ProjectZ::InGame::Things::Values_HitCollision { return __t8->OnHit(__a0, __a1, __a2, __a3, __a4); }); }()))));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent>())->__ctor(damageBox, ::ProjectZ::InGame::Things::HitType::Enemy, 2)));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::AiComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_aiComponent));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BaseAnimationComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(animationComponent));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_body));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::CollisionComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BoxCollisionComponent>())->__ctor(this->_collisionBox, ::ProjectZ::InGame::Things::Values_CollisionTypes::Enemy)));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DrawCSpriteComponent>())->__ctor(sprite, ::ProjectZ::InGame::Things::Values::LayerBottom)));
    this->Map->Objects->RegisterAlwaysAnimateObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Things::EnemySpikedThwomp::Reset() -> void {
    this->_aiComponent->ChangeState(__S(96), false);
    (this->_body->Velocity = ::Microsoft::Xna::Framework::Vector3::get_Zero());
    (this->_body->VelocityTarget = ::Microsoft::Xna::Framework::Vector2::get_Zero());
    (this->_body->IgnoresZ = true);
    this->_animator->Play_s(__S(96));
}

auto ::ProjectZ::InGame::GameObjects::Things::EnemySpikedThwomp::OnHit(::ProjectZ::InGame::GameObjects::Base::GameObject* originObject, ::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::Things::HitType hitType, int32_t damage, bool pieceOfPower) -> ::ProjectZ::InGame::Things::Values_HitCollision {
    return ::ProjectZ::InGame::Things::Values_HitCollision::RepellingParticle;
}

auto ::ProjectZ::InGame::GameObjects::Things::EnemySpikedThwomp::ToIdle() -> void {
    this->_aiComponent->ChangeState(__S(96), false);
}

auto ::ProjectZ::InGame::GameObjects::Things::EnemySpikedThwomp::UpdateIdle() -> void {
    ::Microsoft::Xna::Framework::Vector2 lookDirection = (::ProjectZ::InGame::Map::MapManager::ObjLink->get_Position() - this->EntityPosition->get_Position());
    float radiant = ::System::MathF::Atan2((lookDirection).X, (-(lookDirection).Y));
    float clampedValue = ::System::Math::Clamp(((::System::Math::Abs(radiant) - 0.75f) / 1.8915927f), 0.0f, 2.0f);
    int32_t animationDir = (static_cast<int32_t>((clampedValue * 3.0f)) + 1);
    if ((animationDir <= 3))
    {
        this->_animator->Play_s(::System::String::Concat(((radiant < 0.0f) ? __S(1236) : __S(1237)), ::System::ToStr(animationDir)));
    }
    else
    {
        this->_animator->Play_s(__S(1070));
    }
    if ((::System::Math::Abs((lookDirection).X) < 22.0f))
    {
        this->ToAttacking();
    }
}

auto ::ProjectZ::InGame::GameObjects::Things::EnemySpikedThwomp::ToAttacking() -> void {
    this->_aiComponent->ChangeState(__S(236), false);
    this->_animator->Play_s(__S(236));
    (this->_body->IgnoresZ = false);
    ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(1040), true, 1.0f, 0.0f, false, 0.0f);
}

auto ::ProjectZ::InGame::GameObjects::Things::EnemySpikedThwomp::ToGoingUp() -> void {
    this->_aiComponent->ChangeState(__S(1418), false);
    (this->_body->IgnoresZ = true);
    ((this->_body->Velocity).Y = 0.0f);
}

auto ::ProjectZ::InGame::GameObjects::Things::EnemySpikedThwomp::UpdateGoingUp() -> void {
    (this->_lastCollisionBox = this->_collisionBox->Box);
    this->EntityPosition->Move(::Microsoft::Xna::Framework::Vector2(0.0f, -0.5f));
    if ((this->EntityPosition->get_Y() < (this->_startPosition).Y))
    {
        this->EntityPosition->Set_Vector2(::Microsoft::Xna::Framework::Vector2(this->EntityPosition->get_X(), (this->_startPosition).Y));
        this->_aiComponent->ChangeState(__S(1419), false);
    }
    this->MoveBodies();
}

auto ::ProjectZ::InGame::GameObjects::Things::EnemySpikedThwomp::OnCollision(::ProjectZ::InGame::Things::Values_BodyCollision collision) -> void {
    if ((((collision & ::ProjectZ::InGame::Things::Values_BodyCollision::Bottom) != static_cast<::ProjectZ::InGame::Things::Values_BodyCollision>(0)) && ::System::String::op_Equality(this->_aiComponent->CurrentStateId, __S(236))))
    {
        this->HitGround();
    }
}

auto ::ProjectZ::InGame::GameObjects::Things::EnemySpikedThwomp::HitGround() -> void {
    if (::ProjectZ::InGame::Things::GameSettings::ScreenShake)
    {
        ::ProjectZ::Game1::GameManager->ShakeScreen(350, 0.0f, 1.0f, 10.0f, 25.0f, 1, 1);
    }
    ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(333), true, 1.0f, 0.0f, false, 0.0f);
    this->_aiComponent->ChangeState(__S(1417), false);
}

auto ::ProjectZ::InGame::GameObjects::Things::EnemySpikedThwomp::MoveBodies() -> void {
    this->_collidingObjects->Clear();
    this->Map->Objects->GetComponentList(this->_collidingObjects, static_cast<int32_t>((this->_lastCollisionBox).get_Left()), (static_cast<int32_t>((this->_lastCollisionBox).get_Back()) - 8), static_cast<int32_t>((this->_lastCollisionBox).Width), static_cast<int32_t>((this->_lastCollisionBox).Height), ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent::Mask);
    for (::ProjectZ::InGame::GameObjects::Base::GameObject* collidingObject : ::System::iter(*(this->_collidingObjects)))
    {
        ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent* body = ::System::cast<::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent>(collidingObject->Components->at(::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent::Index));
        if (((((body->BodyBox->Box).get_Front() <= (this->_lastCollisionBox).get_Back()) && ((body->BodyBox->Box).get_Front() >= (this->_collisionBox->Box).get_Back())) && (body->BodyBox->Box).Intersects(this->_collisionBox->Box)))
        {
            float correction = ((this->_collisionBox->Box).get_Back() - (body->BodyBox->Box).get_Front());
            if ((correction != 0.0f))
            {
                ::Microsoft::Xna::Framework::Vector2 offset = ::Microsoft::Xna::Framework::Vector2(0.0f, correction);
                ::ProjectZ::InGame::GameObjects::Base::Systems::SystemBody::MoveBody(body, offset, body->CollisionTypes, false, false, false);
                body->Position->NotifyListeners();
            }
        }
    }
}

// ---- ObjZombieSpawner.cs
auto ::ProjectZ::InGame::GameObjects::Enemies::ObjZombieSpawner::__ctor_0() -> ::ProjectZ::InGame::GameObjects::Enemies::ObjZombieSpawner* {
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_s(__S(1329));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::ObjZombieSpawner::__ctor_Map_i_i_i(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY, int32_t spawnTime) -> ::ProjectZ::InGame::GameObjects::Enemies::ObjZombieSpawner* {
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->_triggerField = map->GetField_i_i(posX, posY));
    (this->_spawnTime = static_cast<float>(spawnTime));
    (this->_spawnCounter = static_cast<float>(spawnTime));
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>((this->_triggerField).X), static_cast<float>((this->_triggerField).Y), 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(0, 0, (this->_triggerField).Width, (this->_triggerField).Height));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent>())->__ctor_UpdateTemplate(([&]() { auto __t1 = this; return ::System::Delegate<void()>::Method((intptr_t)1327, __t1, [__t1]() -> void { __t1->Update(); }); }()))));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::ObjZombieSpawner::Update() -> void {
    bool inZombieField = (this->_triggerField).Contains(::ProjectZ::InGame::Map::MapManager::ObjLink->get_CenterPosition());
    if ((inZombieField && (!::ProjectZ::InGame::Map::MapManager::ObjLink->FreezeWorldForEvents)))
    {
        (this->_spawnCounter -= ::ProjectZ::Game1::DeltaTime);
    }
    if ((this->_spawnCounter <= 0.0f))
    {
        (this->_spawnCounter = this->_spawnTime);
        {
            int32_t i = 0;
            for (; (i < 10); (i++))
            {
                int32_t posX = ((this->_triggerField).X + (::ProjectZ::Game1::RandomNumber->Next(0, 10) * ::ProjectZ::InGame::Things::Values::TileSize));
                int32_t posY = ((this->_triggerField).Y + (::ProjectZ::Game1::RandomNumber->Next(0, 8) * ::ProjectZ::InGame::Things::Values::TileSize));
                ::ProjectZ::Base::Box collidingRectangle = ::ProjectZ::Base::Box::Empty;
                if ((!this->Map->Objects->Collision_Box_Box_CollisionTypes_i_i_BoxR(::ProjectZ::Base::Box(static_cast<float>(posX), static_cast<float>(posY), 0.0f, 16.0f, 16.0f, 8.0f), ::ProjectZ::Base::Box::Empty, static_cast<::ProjectZ::InGame::Things::Values_CollisionTypes>(2097177), 0, 0, collidingRectangle)))
                {
                    ::ProjectZ::InGame::GameObjects::Enemies::EnemyZombie* newZombie = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Enemies::EnemyZombie>())->__ctor_Map_i_i(this->Map, posX, posY);
                    this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(newZombie));
                    break;
                }
            }
        }
    }
}

// ---- MBossArmosKnight.cs
auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossArmosKnight::__ctor_0() -> ::ProjectZ::InGame::GameObjects::MidBoss::MBossArmosKnight* {
    this->_hitRepelling = true;
    this->_lives = ::ProjectZ::InGame::GameObjects::EnemyLives::ArmosKnight;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_s(__S(2354));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossArmosKnight::__ctor_Map_i_i_s(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY, ::System::String* saveKey) -> ::ProjectZ::InGame::GameObjects::MidBoss::MBossArmosKnight* {
    this->_hitRepelling = true;
    this->_lives = ::ProjectZ::InGame::GameObjects::EnemyLives::ArmosKnight;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>((posX + 16)), static_cast<float>((posY + 32)), 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(-16, -32, 32, 32));
    (this->_saveKey = saveKey);
    if (((!::System::String::IsNullOrEmpty(this->_saveKey)) && ::System::String::op_Equality(::ProjectZ::Game1::GameManager->SaveManager->GetString_s(this->_saveKey), __S(73))))
    {
        this->SpawnKey();
        (this->IsDead = true);
        return this;
    }
    (this->_animator = ::ProjectZ::InGame::SaveLoad::AnimatorSaveLoad::LoadAnimator(__S(2355), false));
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite* sprite = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_CPosition(this->EntityPosition);
    (this->_animationComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent>())->__ctor(this->_animator, sprite, ::Microsoft::Xna::Framework::Vector2(0.0f, -32.0f)));
    (this->_body = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent* { auto __t1 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent>())->__ctor(this->EntityPosition, -14, -20, 28, 20, 8); (__t1->IgnoreHoles = true); (__t1->Gravity = -0.15f); (__t1->DragAir = 0.875f); (__t1->MaxJumpHeight = 8.0f); return __t1; }()));
    (this->_aiComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AiComponent>())->__ctor());
    this->_aiComponent->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((this->_knockbackSwitch = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerSwitch>())->__ctor(400))));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateIdle = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t3 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t2 = this; return ::System::Delegate<void()>::Method((intptr_t)1700, __t2, [__t2]() -> void { __t2->UpdateIdle(); }); }())); (__t3->Init = ([&]() { auto __t4 = this; return ::System::Delegate<void()>::Method((intptr_t)1701, __t4, [__t4]() -> void { __t4->InitIdle(); }); }())); return __t3; }());
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateAwake = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t6 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t5 = this; return ::System::Delegate<void()>::Method((intptr_t)1702, __t5, [__t5]() -> void { __t5->UpdateAwake(); }); }())); (__t6->Init = ([&]() { auto __t7 = this; return ::System::Delegate<void()>::Method((intptr_t)1703, __t7, [__t7]() -> void { __t7->InitAwake(); }); }())); return __t6; }());
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateShake = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0();
    stateShake->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown>())->__ctor(500, ([&]() { auto __t8 = this; return ::System::Delegate<void(double)>::Method((intptr_t)1704, __t8, [__t8](double __a0) -> void { __t8->ShakeTick(__a0); }); }()), ([&]() { auto __t9 = this; return ::System::Delegate<void()>::Method((intptr_t)1705, __t9, [__t9]() -> void { __t9->ShakeEnd(); }); }()), true)));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateWalk = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t11 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t10 = this; return ::System::Delegate<void()>::Method((intptr_t)1706, __t10, [__t10]() -> void { __t10->UpdateWalk(); }); }())); (__t11->Init = ([&]() { auto __t12 = this; return ::System::Delegate<void()>::Method((intptr_t)1707, __t12, [__t12]() -> void { __t12->InitWalk(); }); }())); return __t11; }());
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateJump = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0();
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateAttackUp = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t13 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0(); (__t13->Init = ([&]() { auto __t14 = this; return ::System::Delegate<void()>::Method((intptr_t)1708, __t14, [__t14]() -> void { __t14->InitAttackUp(); }); }())); return __t13; }());
    stateAttackUp->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown>())->__ctor(400, ([&]() { auto __t15 = this; return ::System::Delegate<void(double)>::Method((intptr_t)1709, __t15, [__t15](double __a0) -> void { __t15->AttackUpTick(__a0); }); }()), ([&]() { auto __t16 = this; return ::System::Delegate<void()>::Method((intptr_t)1710, __t16, [__t16]() -> void { __t16->AttackUpEnd(); }); }()), true)));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateAttackWait = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0();
    stateAttackWait->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown>())->__ctor(200, static_cast<::System::Delegate<void(double)>*>(nullptr), ::System::Delegate<void()>::New({static_cast<::System::Object*>(this)}, [=, this]() -> void
        {
            this->_aiComponent->ChangeState(__S(236), false);
            return;
        }), true)));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateAttack = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t18 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t17 = this; return ::System::Delegate<void()>::Method((intptr_t)1711, __t17, [__t17]() -> void { __t17->UpdateAttack(); }); }())); (__t18->Init = ([&]() { auto __t19 = this; return ::System::Delegate<void()>::Method((intptr_t)1712, __t19, [__t19]() -> void { __t19->InitAttack(); }); }())); return __t18; }());
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateAttackFinished = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0();
    stateAttackFinished->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown>())->__ctor(850, static_cast<::System::Delegate<void(double)>*>(nullptr), ::System::Delegate<void()>::New({static_cast<::System::Object*>(this)}, [=, this]() -> void
        {
            this->_aiComponent->ChangeState(__S(232), false);
            return;
        }), true)));
    this->_aiComponent->States->Add(__S(96), stateIdle);
    this->_aiComponent->States->Add(__S(286), stateAwake);
    this->_aiComponent->States->Add(__S(697), stateShake);
    this->_aiComponent->States->Add(__S(232), stateWalk);
    this->_aiComponent->States->Add(__S(1087), stateJump);
    this->_aiComponent->States->Add(__S(2356), stateAttackUp);
    this->_aiComponent->States->Add(__S(1253), stateAttackWait);
    this->_aiComponent->States->Add(__S(236), stateAttack);
    this->_aiComponent->States->Add(__S(2357), stateAttackFinished);
    (this->_aiDamageState = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiDamageState* { auto __t20 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiDamageState>())->__ctor(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this), this->_body, this->_aiComponent, sprite, this->_lives, 0, false, true, 396); (__t20->BossHitSound = true); return __t20; }()));
    this->_aiDamageState->AddBossDamageState(([&]() { auto __t21 = this; return ::System::Delegate<void()>::Method((intptr_t)1713, __t21, [__t21]() -> void { __t21->RemoveObject(); }); }()));
    this->_aiComponent->ChangeState(__S(96), false);
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* damageCollider = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, -14.0f, -24.0f, 0.0f, 28.0f, 24.0f, 8.0f, false);
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* hittableBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, -13.0f, -24.0f, 0.0f, 26.0f, 22.0f, 8.0f, false);
    ([&]() { auto __t22 = ::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent::Index; auto __t23 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_damageField = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent>())->__ctor(damageCollider, ::ProjectZ::InGame::Things::HitType::Enemy, 6))); this->AddComponent(__t22, __t23); }());
    ([&]() { auto __t24 = ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent::Index; auto __t25 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_pushComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent>())->__ctor_CBox_PushableTemplate(this->_body->BodyBox, ([&]() { auto __t26 = this; return ::System::Delegate<bool(::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType)>::Method((intptr_t)1714, __t26, [__t26](::Microsoft::Xna::Framework::Vector2 __a0, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType __a1) -> bool { return __t26->OnPush(__a0, __a1); }); }())))); this->AddComponent(__t24, __t25); }());
    ([&]() { auto __t27 = ::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent::Index; auto __t28 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_hitComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent>())->__ctor(hittableBox, ([&]() { auto __t29 = this; return ::System::Delegate<::ProjectZ::InGame::Things::Values_HitCollision(::ProjectZ::InGame::GameObjects::Base::GameObject*, ::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::Things::HitType, int32_t, bool)>::Method((intptr_t)1715, __t29, [__t29](::ProjectZ::InGame::GameObjects::Base::GameObject* __a0, ::Microsoft::Xna::Framework::Vector2 __a1, ::ProjectZ::InGame::Things::HitType __a2, int32_t __a3, bool __a4) -> ::ProjectZ::InGame::Things::Values_HitCollision { return __t29->OnHit(__a0, __a1, __a2, __a3, __a4); }); }())))); this->AddComponent(__t27, __t28); }());
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::AiComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_aiComponent));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_body));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BaseAnimationComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_animationComponent));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawComponent>())->__ctor_BodyComponent_CSprite_i(this->_body, sprite, ::ProjectZ::InGame::Things::Values::LayerPlayer)));
    ([&]() { auto __t30 = ::ProjectZ::InGame::GameObjects::Base::Components::DrawShadowComponent::Index; auto __t31 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawShadowComponent* { auto __t32 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawShadowComponent>())->__ctor(this->_body, sprite); (__t32->ShadowWidth = 24); (__t32->ShadowHeight = 6); return __t32; }())); this->AddComponent(__t30, __t31); }());
    (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Things::ObjSpriteShadow>())->__ctor_Map_GameObject_i_s(map, static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this), ::ProjectZ::InGame::Things::Values::LayerPlayer, __S(839));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossArmosKnight::InitIdle() -> void {
    this->_animator->Play_s(__S(96));
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossArmosKnight::UpdateIdle() -> void {
    ::Microsoft::Xna::Framework::Vector2 distance = (::ProjectZ::InGame::Map::MapManager::ObjLink->get_Position() - this->EntityPosition->get_Position());
    if (((distance).Length() < 42.0f))
    {
        this->_aiComponent->ChangeState(__S(286), false);
    }
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossArmosKnight::InitAwake() -> void {
    this->_animator->Play_s(__S(950));
    ::ProjectZ::Game1::AudioManager->SetMusicFadeTransition(79, 2, 350.0f);
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossArmosKnight::UpdateAwake() -> void {
    if ((!this->_animator->IsPlaying))
    {
        this->_aiComponent->ChangeState(__S(697), false);
        (this->_hitRepelling = false);
    }
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossArmosKnight::ShakeTick(double counter) -> void {
    ((this->_animationComponent->SpriteOffset).X = ::System::MathF::Sin((3.1415927f * (((500.0f - static_cast<float>(counter)) / 1000.0f) * 12.0f))));
    this->_animationComponent->UpdateSprite();
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossArmosKnight::ShakeEnd() -> void {
    ((this->_animationComponent->SpriteOffset).X = 0.0f);
    this->_aiComponent->ChangeState(__S(232), false);
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossArmosKnight::InitWalk() -> void {
    (this->_jumpCount = 0);
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossArmosKnight::UpdateWalk() -> void {
    if ((this->_body->IsGrounded && (this->_aiDamageState->CurrentLives > 0)))
    {
        ::Microsoft::Xna::Framework::Vector2 distance = (::ProjectZ::InGame::Map::MapManager::ObjLink->get_Position() - this->EntityPosition->get_Position());
        if ((this->_jumpCount >= 4))
        {
            this->_aiComponent->ChangeState(__S(2356), false);
        }
        else
        {
            if ((distance != ::Microsoft::Xna::Framework::Vector2::get_Zero()))
            {
                (this->_jumpCount++);
                (distance).Normalize();
                ((this->_body->Velocity).Z += 1.125f);
                (this->_body->VelocityTarget = (distance * 0.6f));
                ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(841), true, 1.0f, 0.0f, false, 0.0f);
            }
        }
    }
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossArmosKnight::InitAttackUp() -> void {
    (this->_body->IsGrounded = false);
    (this->_body->IgnoresZ = true);
    (this->_body->VelocityTarget = ::Microsoft::Xna::Framework::Vector2::get_Zero());
    ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(1115), true, 1.0f, 0.0f, false, 0.0f);
    ::Microsoft::Xna::Framework::Vector2 distance = (::ProjectZ::InGame::Map::MapManager::ObjLink->get_Position() - this->EntityPosition->get_Position());
    if ((distance != ::Microsoft::Xna::Framework::Vector2::get_Zero()))
    {
        (distance).Normalize();
        (this->_body->Velocity = ::Microsoft::Xna::Framework::Vector3((distance * 1.0f), 0.0f));
    }
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossArmosKnight::AttackUpTick(double time_) -> void {
    (this->EntityPosition->Z = (::System::MathF::Sin(((static_cast<float>(((400.0 - time_) / 400.0)) * 3.1415927f) * 0.5f)) * 38.0f));
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossArmosKnight::AttackUpEnd() -> void {
    this->_aiComponent->ChangeState(__S(1253), false);
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossArmosKnight::InitAttack() -> void {
    (this->_body->IgnoresZ = false);
    (this->_body->JumpStartHeight = 0.0f);
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossArmosKnight::UpdateAttack() -> void {
    if (this->_body->IsGrounded)
    {
        ::ProjectZ::InGame::Map::MapManager::ObjLink->GroundStun(1000);
        if (::ProjectZ::InGame::Things::GameSettings::ScreenShake)
        {
            ::ProjectZ::Game1::GameManager->ShakeScreen(500, 0.0f, 2.5f, 0.0f, 10.0f, 1, 1);
        }
        ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(1006), true, 1.0f, 0.0f, false, 0.0f);
        this->_aiComponent->ChangeState(__S(2357), false);
    }
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossArmosKnight::InitAngry() -> void {
    if (::System::String::op_Equality(this->_animator->get_CurrentAnimation()->Id, __S(1309)))
    {
        return;
    }
    ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(927), true, 1.0f, 0.0f, false, 0.0f);
    this->SpawnStones();
    this->_animator->Play_s(__S(1309));
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossArmosKnight::InitBroke() -> void {
    if (::System::String::op_Equality(this->_animator->get_CurrentAnimation()->Id, __S(943)))
    {
        return;
    }
    ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(927), true, 1.0f, 0.0f, false, 0.0f);
    this->SpawnStones();
    this->_animator->Play_s(__S(943));
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossArmosKnight::SpawnStones() -> void {
    float randomOffset0 = (static_cast<float>(::ProjectZ::Game1::RandomNumber->Next(90, 110)) / 100.0f);
    float randomOffset1 = (static_cast<float>(::ProjectZ::Game1::RandomNumber->Next(90, 110)) / 100.0f);
    float randomOffset2 = (static_cast<float>(::ProjectZ::Game1::RandomNumber->Next(90, 110)) / 100.0f);
    float randomOffset3 = (static_cast<float>(::ProjectZ::Game1::RandomNumber->Next(90, 110)) / 100.0f);
    ::ProjectZ::InGame::GameObjects::Things::ObjSmallStone* stone0 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Things::ObjSmallStone>())->__ctor(this->Map, (static_cast<int32_t>(this->EntityPosition->get_X()) - 3), static_cast<int32_t>(this->EntityPosition->get_Y()), (static_cast<int32_t>(this->EntityPosition->Z) + 26), (::Microsoft::Xna::Framework::Vector3(-0.25f, 0.25f, 0.85f) * randomOffset0), true, 0);
    ::ProjectZ::InGame::GameObjects::Things::ObjSmallStone* stone1 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Things::ObjSmallStone>())->__ctor(this->Map, (static_cast<int32_t>(this->EntityPosition->get_X()) - 4), (static_cast<int32_t>(this->EntityPosition->get_Y()) + 8), (static_cast<int32_t>(this->EntityPosition->Z) + 26), (::Microsoft::Xna::Framework::Vector3(-0.35f, 0.25f, 0.85f) * randomOffset1), true, 0);
    ::ProjectZ::InGame::GameObjects::Things::ObjSmallStone* stone2 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Things::ObjSmallStone>())->__ctor(this->Map, (static_cast<int32_t>(this->EntityPosition->get_X()) + 3), static_cast<int32_t>(this->EntityPosition->get_Y()), (static_cast<int32_t>(this->EntityPosition->Z) + 26), (::Microsoft::Xna::Framework::Vector3(0.25f, 0.25f, 0.85f) * randomOffset2), true, 0);
    ::ProjectZ::InGame::GameObjects::Things::ObjSmallStone* stone3 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Things::ObjSmallStone>())->__ctor(this->Map, (static_cast<int32_t>(this->EntityPosition->get_X()) + 4), (static_cast<int32_t>(this->EntityPosition->get_Y()) + 8), (static_cast<int32_t>(this->EntityPosition->Z) + 26), (::Microsoft::Xna::Framework::Vector3(0.35f, 0.25f, 0.85f) * randomOffset3), true, 0);
    this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(stone0));
    this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(stone1));
    this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(stone2));
    this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(stone3));
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossArmosKnight::RemoveObject() -> void {
    if ((!::System::String::IsNullOrEmpty(this->_saveKey)))
    {
        ::ProjectZ::Game1::GameManager->SaveManager->SetString(this->_saveKey, __S(73));
    }
    this->SpawnKey();
    ::ProjectZ::Game1::AudioManager->SetMusicFadeTransition(-1, 2, 350.0f);
    this->Map->Objects->DeleteObjects->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossArmosKnight::SpawnKey() -> void {
    ::ProjectZ::InGame::GameObjects::Things::ObjItem* objItem = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Things::ObjItem>())->__ctor_Map_i_i_s_s_s_s_b(this->Map, 0, 0, __S(691), __S(2358), __S(527), static_cast<::System::String*>(nullptr), false);
    if ((!objItem->IsDead))
    {
        objItem->EntityPosition->Set_Vector2(::Microsoft::Xna::Framework::Vector2(this->EntityPosition->get_X(), (this->EntityPosition->get_Y() - 2.0f)));
        this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(objItem));
    }
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossArmosKnight::OnPush(::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType type) -> bool {
    if (((!this->_hitRepelling) && (type == ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType::Impact)))
    {
        (this->_body->Velocity = ::Microsoft::Xna::Framework::Vector3((direction).X, (direction).Y, (this->_body->Velocity).Z));
    }
    return true;
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossArmosKnight::OnHit(::ProjectZ::InGame::GameObjects::Base::GameObject* gameObject, ::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::Things::HitType hitType, int32_t damage, bool pieceOfPower) -> ::ProjectZ::InGame::Things::Values_HitCollision {
    if (((this->_aiDamageState->CurrentLives <= 0) || this->_aiDamageState->IsInDamageState()))
    {
        return ::ProjectZ::InGame::Things::Values_HitCollision::None;
    }
    if (((!this->_hitRepelling) && this->_knockbackSwitch->State))
    {
        this->_knockbackSwitch->Reset();
        (this->_body->VelocityTarget = ::Microsoft::Xna::Framework::Vector2::get_Zero());
        ((this->_body->Velocity).X = ((direction).X * 3.0f));
        ((this->_body->Velocity).Y = ((direction).Y * 3.0f));
    }
    if (this->_hitRepelling)
    {
        return ::ProjectZ::InGame::Things::Values_HitCollision::RepellingParticle;
    }
    if (((((((hitType & ::ProjectZ::InGame::Things::HitType::Sword2) != static_cast<::ProjectZ::InGame::Things::HitType>(0)) || ((hitType & ::ProjectZ::InGame::Things::HitType::SwordSpin) != static_cast<::ProjectZ::InGame::Things::HitType>(0))) || ((hitType & ::ProjectZ::InGame::Things::HitType::Bow) != static_cast<::ProjectZ::InGame::Things::HitType>(0))) || ((hitType & ::ProjectZ::InGame::Things::HitType::PegasusBootsSword) != static_cast<::ProjectZ::InGame::Things::HitType>(0))) || ((hitType & ::ProjectZ::InGame::Things::HitType::MagicRod) != static_cast<::ProjectZ::InGame::Things::HitType>(0))))
    {
        (this->_jumpCount = 0);
        ::ProjectZ::InGame::Things::Values_HitCollision result = this->_aiDamageState->OnHit(gameObject, direction, hitType, damage, pieceOfPower);
        if ((this->_aiDamageState->CurrentLives <= 0))
        {
            (this->_body->Velocity = ::Microsoft::Xna::Framework::Vector3::get_Zero());
            (this->_body->VelocityTarget = ::Microsoft::Xna::Framework::Vector2::get_Zero());
            (this->_damageField->IsActive = false);
            (this->_hitComponent->IsActive = false);
            (this->_pushComponent->IsActive = false);
        }
        if ((this->_aiDamageState->CurrentLives <= 3))
        {
            this->InitBroke();
        }
        else
        {
            if ((this->_aiDamageState->CurrentLives <= 7))
            {
                this->InitAngry();
            }
        }
        ::ProjectZ::InGame::Things::Values_HitCollision hitCollision = (((hitType == ::ProjectZ::InGame::Things::HitType::Bow) || (hitType == ::ProjectZ::InGame::Things::HitType::MagicRod)) ? ::ProjectZ::InGame::Things::Values_HitCollision::Blocking : ::ProjectZ::InGame::Things::Values_HitCollision::Repelling);
        return (result | hitCollision);
    }
    return ::ProjectZ::InGame::Things::Values_HitCollision::None;
}

// ---- ObjButterfly.cs
auto ::ProjectZ::InGame::GameObjects::NPCs::ObjButterfly::__ctor_0() -> ::ProjectZ::InGame::GameObjects::NPCs::ObjButterfly* {
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_s(__S(2208));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjButterfly::__ctor_Map_i_i(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY) -> ::ProjectZ::InGame::GameObjects::NPCs::ObjButterfly* {
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->_startPosition = ::Microsoft::Xna::Framework::Vector2(static_cast<float>(posX), static_cast<float>(posY)));
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>((posX + 8)), static_cast<float>(((posY + 8) + 15)), 15.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(-4, -24, 8, 24));
    (this->_startDistance = ::ProjectZ::Game1::RandomNumber->Next(25, 100));
    (this->_currentRotation = ((static_cast<float>(::ProjectZ::Game1::RandomNumber->Next(0, 100)) / 100.0f) * 6.2831855f));
    (this->_currentSpeed = (static_cast<float>(::ProjectZ::Game1::RandomNumber->Next(25, 45)) / 100.0f));
    (this->_lastSpeed = this->_currentSpeed);
    (this->_speedGoal = (static_cast<float>(::ProjectZ::Game1::RandomNumber->Next(25, 45)) / 100.0f));
    (this->_animator = ::ProjectZ::InGame::SaveLoad::AnimatorSaveLoad::LoadAnimator(__S(2562), false));
    this->_animator->Play_s(__S(96));
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite* sprite = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_CPosition(this->EntityPosition);
    ::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent* animationComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent>())->__ctor(this->_animator, sprite, ::Microsoft::Xna::Framework::Vector2::get_Zero());
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent>())->__ctor_UpdateTemplate(([&]() { auto __t1 = this; return ::System::Delegate<void()>::Method((intptr_t)2048, __t1, [__t1]() -> void { __t1->Update(); }); }()))));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BaseAnimationComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(animationComponent));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DrawCSpriteComponent>())->__ctor(sprite, ::ProjectZ::InGame::Things::Values::LayerTop)));
    this->Map->Objects->RegisterAlwaysAnimateObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjButterfly::Update() -> void {
    (this->_flyCounter -= ::ProjectZ::Game1::DeltaTime);
    if ((this->_flyCounter < 0.0f))
    {
        (this->_flyTime = ::ProjectZ::Game1::RandomNumber->Next(500, 1000));
        (this->_flyCounter += static_cast<float>(this->_flyTime));
        (this->_lastSpeed = this->_speedGoal);
        (this->_speedGoal = (static_cast<float>(::ProjectZ::Game1::RandomNumber->Next(25, 45)) / 100.0f));
        ::Microsoft::Xna::Framework::Vector2 startDifference = (this->EntityPosition->get_Position() - this->_startPosition);
        double targetRotation = ::System::Math::Atan2(static_cast<double>((startDifference).Y), static_cast<double>((startDifference).X));
        float randomDirection = ((static_cast<float>((::ProjectZ::Game1::RandomNumber->Next(0, 20) - 10)) / 6.0f) * (3.1415927f / (60.0f * (this->_flyCounter / 1000.0f))));
        float rotationDifference = (static_cast<float>(targetRotation) - this->_currentRotation);
        while ((rotationDifference < 0.0f))
        {
            (rotationDifference += 6.2831855f);
        }
        (rotationDifference = ::System::fmod_(rotationDifference, 6.2831855f));
        (rotationDifference -= 3.1415927f);
        float newRotation = (rotationDifference / (60.0f * (this->_flyCounter / 1000.0f)));
        (this->_directionChange = ::Microsoft::Xna::Framework::MathHelper::Lerp(randomDirection, newRotation, ((startDifference).Length() / static_cast<float>(this->_startDistance))));
    }
    (this->_currentSpeed = ::Microsoft::Xna::Framework::MathHelper::Lerp(this->_speedGoal, this->_lastSpeed, (this->_flyCounter / static_cast<float>(this->_flyTime))));
    (this->_currentRotation += (this->_directionChange * ::ProjectZ::Game1::TimeMultiplier));
    (this->_currentRotation = ::System::fmod_(this->_currentRotation, 6.2831855f));
    (this->_direction = (::Microsoft::Xna::Framework::Vector2(static_cast<float>(::System::Math::Cos(static_cast<double>(this->_currentRotation))), static_cast<float>(::System::Math::Sin(static_cast<double>(this->_currentRotation)))) * ((this->_animator->get_CurrentFrameIndex() == 0) ? this->_currentSpeed : (this->_currentSpeed * 1.125f))));
    this->EntityPosition->Move(this->_direction);
}

// ---- ObjFrog.cs
auto ::ProjectZ::InGame::GameObjects::NPCs::ObjFrog::__ctor(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY) -> ::ProjectZ::InGame::GameObjects::NPCs::ObjFrog* {
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->SprEditorImage = ::ProjectZ::InGame::Graphics::Resources::SprNpCs);
    (this->EditorIconSource = ::Microsoft::Xna::Framework::Rectangle(84, 28, 14, 12));
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>((posX + 8)), static_cast<float>((posY + 16)), 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(-8, -16, 16, 16));
    (this->_body = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent* { auto __t1 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent>())->__ctor(this->EntityPosition, -6, -8, 12, 8, 8); (__t1->MoveCollision = ([&]() { auto __t2 = this; return ::System::Delegate<void(::ProjectZ::InGame::Things::Values_BodyCollision)>::Method((intptr_t)2112, __t2, [__t2](::ProjectZ::InGame::Things::Values_BodyCollision __a0) -> void { __t2->OnCollision(__a0); }); }())); (__t1->CollisionTypes = static_cast<::ProjectZ::InGame::Things::Values_CollisionTypes>(129)); (__t1->FieldRectangle = ::ProjectZ::Base::RectangleF::op_Implicit(map->GetField_i_i(posX, posY))); (__t1->MaxJumpHeight = 4.0f); (__t1->DragAir = 0.99f); (__t1->Drag = 0.85f); (__t1->Gravity = -0.15f); return __t1; }()));
    (this->_animator = ::ProjectZ::InGame::SaveLoad::AnimatorSaveLoad::LoadAnimator(__S(2614), false));
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite* sprite = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_CPosition(this->EntityPosition);
    ::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent* animationComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent>())->__ctor(this->_animator, sprite, ::Microsoft::Xna::Framework::Vector2(-7.0f, -12.0f));
    (this->_hitCooldown = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerSwitch>())->__ctor(250));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateSitInit = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0();
    stateSitInit->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerRandomTime>())->__ctor(([&]() { auto __t3 = this; return ::System::Delegate<void()>::Method((intptr_t)2113, __t3, [__t3]() -> void { __t3->ToJump(); }); }()), 125, 1000)));
    stateSitInit->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>(this->_hitCooldown));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateSit = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0();
    stateSit->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>(this->_hitCooldown));
    stateSit->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerRandomTime>())->__ctor(([&]() { auto __t4 = this; return ::System::Delegate<void()>::Method((intptr_t)2113, __t4, [__t4]() -> void { __t4->ToJump(); }); }()), 750, 1500)));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateJump = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t5 = this; return ::System::Delegate<void()>::Method((intptr_t)2114, __t5, [__t5]() -> void { __t5->UpdateJump(); }); }()));
    stateJump->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>(this->_hitCooldown));
    (this->_aiComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AiComponent>())->__ctor());
    this->_aiComponent->States->Add(__S(2615), stateSitInit);
    this->_aiComponent->States->Add(__S(273), stateSit);
    this->_aiComponent->States->Add(__S(1087), stateJump);
    (this->_direction = ::ProjectZ::Game1::RandomNumber->Next(0, 4));
    this->_animator->Play_s(::System::String::Concat(__S(2616), ::System::ToStr(this->_direction)));
    this->_aiComponent->ChangeState(__S(2615), false);
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_body));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::AiComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_aiComponent));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BaseAnimationComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(animationComponent));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent>())->__ctor_CBox_PushableTemplate(this->_body->BodyBox, ([&]() { auto __t6 = this; return ::System::Delegate<bool(::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType)>::Method((intptr_t)2115, __t6, [__t6](::Microsoft::Xna::Framework::Vector2 __a0, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType __a1) -> bool { return __t6->OnPush(__a0, __a1); }); }()))));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent>())->__ctor(this->_body->BodyBox, ([&]() { auto __t7 = this; return ::System::Delegate<::ProjectZ::InGame::Things::Values_HitCollision(::ProjectZ::InGame::GameObjects::Base::GameObject*, ::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::Things::HitType, int32_t, bool)>::Method((intptr_t)2116, __t7, [__t7](::ProjectZ::InGame::GameObjects::Base::GameObject* __a0, ::Microsoft::Xna::Framework::Vector2 __a1, ::ProjectZ::InGame::Things::HitType __a2, int32_t __a3, bool __a4) -> ::ProjectZ::InGame::Things::Values_HitCollision { return __t7->OnHit(__a0, __a1, __a2, __a3, __a4); }); }()))));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawComponent>())->__ctor_BodyComponent_CSprite_i(this->_body, sprite, ::ProjectZ::InGame::Things::Values::LayerPlayer)));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawShadowComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawShadowComponent>())->__ctor(this->_body, sprite)));
    (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Things::ObjSpriteShadow>())->__ctor_Map_GameObject_i_s(map, static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this), ::ProjectZ::InGame::Things::Values::LayerPlayer, __S(924));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjFrog::TrySimulateTextBoxOpen() -> bool {
    if (::ProjectZ::Game1::GameManager->InGameOverlay->TextboxOverlay->IsOpen)
    {
        if ((!this->_textboxSimulated))
        {
            (this->_storeVelocity = ((this->_body->Velocity != ::Microsoft::Xna::Framework::Vector3::get_Zero()) ? this->_body->Velocity : ::Microsoft::Xna::Framework::Vector3::get_Zero()));
            this->_animator->Pause();
            (this->_body->Gravity = 0.0f);
            (this->_body->Velocity = ::Microsoft::Xna::Framework::Vector3::get_Zero());
            (this->_textboxSimulated = true);
        }
        return true;
    }
    if (this->_textboxSimulated)
    {
        this->_animator->Continue();
        (this->_body->Gravity = -0.15f);
        (this->_body->Velocity = ((this->_storeVelocity != ::Microsoft::Xna::Framework::Vector3::get_Zero()) ? this->_storeVelocity : ::Microsoft::Xna::Framework::Vector3::get_Zero()));
        (this->_storeVelocity = ::Microsoft::Xna::Framework::Vector3::get_Zero());
        (this->_textboxSimulated = false);
    }
    return false;
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjFrog::ToSit() -> void {
    if (this->TrySimulateTextBoxOpen())
    {
        return;
    }
    this->_aiComponent->ChangeState(__S(273), false);
    (this->_body->Velocity = ::Microsoft::Xna::Framework::Vector3::get_Zero());
    this->_animator->Play_s(::System::String::Concat(__S(2616), ::System::ToStr(this->_direction)));
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjFrog::ToJump() -> void {
    if (this->TrySimulateTextBoxOpen())
    {
        return;
    }
    this->_aiComponent->ChangeState(__S(1087), false);
    float rotation = (static_cast<float>(::ProjectZ::Game1::RandomNumber->Next(0, 628)) / 100.0f);
    ::Microsoft::Xna::Framework::Vector2 direction = ((::Microsoft::Xna::Framework::Vector2(static_cast<float>(::System::Math::Sin(static_cast<double>(rotation))), static_cast<float>(::System::Math::Cos(static_cast<double>(rotation)))) * static_cast<float>(::ProjectZ::Game1::RandomNumber->Next(25, 40))) / 50.0f);
    (this->_direction = ::ProjectZ::InGame::GameObjects::Base::AnimationHelper::GetDirection(direction, 3.926991f));
    (this->_body->Velocity = ::Microsoft::Xna::Framework::Vector3(((direction).X * 1.5f), ((direction).Y * 1.5f), 1.75f));
    this->_animator->Play_s(::System::String::Concat(__S(2492), ::System::ToStr(this->_direction)));
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjFrog::UpdateJump() -> void {
    if (this->TrySimulateTextBoxOpen())
    {
        return;
    }
    if (this->_body->IsGrounded)
    {
        this->ToSit();
    }
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjFrog::OnHit(::ProjectZ::InGame::GameObjects::Base::GameObject* gameObject, ::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::Things::HitType hitType, int32_t damage, bool pieceOfPower) -> ::ProjectZ::InGame::Things::Values_HitCollision {
    if ((!this->_hitCooldown->State))
    {
        return ::ProjectZ::InGame::Things::Values_HitCollision::None;
    }
    this->_hitCooldown->Reset();
    ((this->_body->Velocity).X += ((direction).X * 4.0f));
    ((this->_body->Velocity).Y += ((direction).Y * 4.0f));
    return ::ProjectZ::InGame::Things::Values_HitCollision::Blocking;
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjFrog::OnCollision(::ProjectZ::InGame::Things::Values_BodyCollision moveCollision) -> void {
    if (!::System::String::op_Equality(this->_aiComponent->CurrentStateId, __S(1087)))
    {
        return;
    }
    if (::System::Obj_HasFlag(moveCollision, ::ProjectZ::InGame::Things::Values_BodyCollision::Horizontal))
    {
        ((this->_body->Velocity).X *= -0.25f);
    }
    else
    {
        if (::System::Obj_HasFlag(moveCollision, ::ProjectZ::InGame::Things::Values_BodyCollision::Vertical))
        {
            ((this->_body->Velocity).Y *= -0.25f);
        }
    }
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjFrog::OnPush(::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType type) -> bool {
    if ((type == ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType::Impact))
    {
        (this->_body->Velocity = ::Microsoft::Xna::Framework::Vector3((direction * 1.25f), (this->_body->Velocity).Z));
    }
    return true;
}

// ---- ObjPerson.cs
auto ::ProjectZ::InGame::GameObjects::NPCs::ObjPerson::__ctor_0() -> ::ProjectZ::InGame::GameObjects::NPCs::ObjPerson* {
    this->_lastDirection = -1;
    this->_directionMode = true;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_s(__S(2171));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjPerson::__ctor_Map_i_i_s_Rectangle_Vector2_s(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY, ::System::String* personId, ::Microsoft::Xna::Framework::Rectangle bodyRectangle, ::Microsoft::Xna::Framework::Vector2 offset, ::System::String* animationName) -> ::ProjectZ::InGame::GameObjects::NPCs::ObjPerson* {
    this->_lastDirection = -1;
    this->_directionMode = true;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    if (::System::String::IsNullOrEmpty(personId))
    {
        (this->IsDead = true);
        return this;
    }
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>((posX + 8)), static_cast<float>((posY + 16)), 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(((-(bodyRectangle).Width) / 2), (-(bodyRectangle).Height), (bodyRectangle).Width, (bodyRectangle).Height));
    (this->_personId = personId);
    (this->Animator = ::ProjectZ::InGame::SaveLoad::AnimatorSaveLoad::LoadAnimator(::System::String::Concat(__S(2594), this->_personId), false));
    if ((static_cast<::System::Object*>(this->Animator) == static_cast<::System::Object*>(nullptr)))
    {
        (this->IsDead = true);
        return this;
    }
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite* sprite = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_CPosition(this->EntityPosition);
    ::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent* animationComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent>())->__ctor(this->Animator, sprite, ::Microsoft::Xna::Framework::Vector2(((static_cast<float>((-this->Animator->get_CurrentAnimation()->AnimationWidth)) / 2.0f) + (offset).X), (static_cast<float>((-this->Animator->get_CurrentAnimation()->AnimationHeight)) + (offset).Y)));
    (this->_body = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent* { auto __t1 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent>())->__ctor(this->EntityPosition, ((-(bodyRectangle).Width) / 2), (-(bodyRectangle).Height), (bodyRectangle).Width, (bodyRectangle).Height, (bodyRectangle).Height); (__t1->Gravity = -0.15f); return __t1; }()));
    if ((!::System::String::IsNullOrEmpty(animationName)))
    {
        (this->_directionMode = false);
        this->Animator->Play_s(animationName);
    }
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::KeyChangeListenerComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::KeyChangeListenerComponent>())->__ctor_KeyChangeTemplate(([&]() { auto __t2 = this; return ::System::Delegate<void()>::Method((intptr_t)2223, __t2, [__t2]() -> void { __t2->KeyChanged(); }); }()))));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_body));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::CollisionComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyCollisionComponent>())->__ctor(this->_body, static_cast<::ProjectZ::InGame::Things::Values_CollisionTypes>(278529))));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::InteractComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::InteractComponent>())->__ctor(this->_body->BodyBox, ([&]() { auto __t3 = this; return ::System::Delegate<bool()>::Method((intptr_t)2224, __t3, [__t3]() -> bool { return __t3->Interact(); }); }()))));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BaseAnimationComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(animationComponent));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent>())->__ctor_UpdateTemplate(([&]() { auto __t4 = this; return ::System::Delegate<void()>::Method((intptr_t)2225, __t4, [__t4]() -> void { __t4->Update(); }); }()))));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawComponent>())->__ctor_BodyComponent_CSprite_i(this->_body, sprite, ::ProjectZ::InGame::Things::Values::LayerPlayer)));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawShadowComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DrawShadowCSpriteComponent>())->__ctor(sprite)));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjPerson::Update() -> void {
    if (this->_isMoving)
    {
        (this->_movementCounter += (::ProjectZ::Game1::DeltaTime * this->_movementSpeed));
        if ((this->_movementCounter >= 1000.0f))
        {
            this->EntityPosition->Set_Vector2(this->_endPosition);
            (this->_isMoving = false);
        }
        else
        {
            ::Microsoft::Xna::Framework::Vector2 newPosition = ::Microsoft::Xna::Framework::Vector2::Lerp(this->_startPosition, this->_endPosition, (this->_movementCounter / 1000.0f));
            this->EntityPosition->Set_Vector2(newPosition);
        }
    }
    if (this->_directionMode)
    {
        ::Microsoft::Xna::Framework::Vector2 playerDistance = ::Microsoft::Xna::Framework::Vector2((::ProjectZ::InGame::Map::MapManager::ObjLink->EntityPosition->get_X() - this->EntityPosition->get_X()), (::ProjectZ::InGame::Map::MapManager::ObjLink->EntityPosition->get_Y() - (this->EntityPosition->get_Y() - 4.0f)));
        int32_t dir = 3;
        if (((playerDistance).Length() < 32.0f))
        {
            (dir = ::ProjectZ::InGame::GameObjects::Base::AnimationHelper::GetDirection(playerDistance, 3.926991f));
        }
        if ((this->_lastDirection != dir))
        {
            this->Animator->Play_s(::System::String::Concat(__S(1132), ::System::ToStr(dir)));
            (this->_lastDirection = dir);
        }
    }
    if ((!::System::String::op_Equality(this->_currentAnimation, static_cast<::System::String*>(nullptr)) && (!this->Animator->IsPlaying)))
    {
        (this->_currentAnimation = static_cast<::System::String*>(nullptr));
        ::ProjectZ::Game1::GameManager->SaveManager->SetString(::System::String::Concat(this->_personId, __S(2606)), __S(73));
    }
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjPerson::Interact() -> bool {
    ::ProjectZ::Game1::GameManager->StartDialogPath(this->_personId);
    return true;
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjPerson::ForceInteract() -> void {
    this->Interact();
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjPerson::KeyChanged() -> void {
    ::System::String* animationString = ::System::String::Concat(this->_personId, __S(2608));
    ::System::String* animationValues = ::ProjectZ::Game1::GameManager->SaveManager->GetString_s(animationString);
    if (!::System::String::op_Equality(animationValues, static_cast<::System::String*>(nullptr)))
    {
        (this->_currentAnimation = animationValues->ToLower());
        this->Animator->Play_s(this->_currentAnimation);
        ::ProjectZ::Game1::GameManager->SaveManager->RemoveString(animationString);
    }
    ::System::String* moveString = ::System::String::Concat(this->_personId, __S(2748));
    ::System::String* moveValue = ::ProjectZ::Game1::GameManager->SaveManager->GetString_s(moveString);
    if (!::System::String::op_Equality(moveValue, static_cast<::System::String*>(nullptr)))
    {
        ::System::Array<::System::String*>* split = moveValue->Split((char16_t)44, static_cast<::System::StringSplitOptions>(0));
        if ((split->get_Length() == 3))
        {
            int32_t offsetX = ::System::Prim<int32_t>::Parse(split->at(0));
            int32_t offsetY = ::System::Prim<int32_t>::Parse(split->at(1));
            float speed = ::System::Prim<float>::Parse(split->at(2), static_cast<::System::IFormatProvider*>(::System::Globalization::CultureInfo::get_InvariantCulture()));
            (this->_startPosition = this->EntityPosition->get_Position());
            (this->_endPosition = (this->_startPosition + ::Microsoft::Xna::Framework::Vector2(static_cast<float>(offsetX), static_cast<float>(offsetY))));
            (this->_movementSpeed = speed);
            (this->_isMoving = true);
            (this->_movementCounter = 0.0f);
        }
        ::ProjectZ::Game1::GameManager->SaveManager->RemoveString(moveString);
    }
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjPerson::get_Body() -> ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent* {
    return this->_body;
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjPerson::get_PersonID() -> ::System::String* {
    return this->_personId;
}

// ---- ObjAnimatedTile.cs
auto ::ProjectZ::InGame::GameObjects::Things::ObjAnimatedTile::__ctor(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY, ::System::String* spriteId, int32_t frames, int32_t animationSpeed, bool sync, int32_t spriteEffects, int32_t drawLayer) -> ::ProjectZ::InGame::GameObjects::Things::ObjAnimatedTile* {
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    ::ProjectZ::InGame::Graphics::DictAtlasEntry* sprite = ::ProjectZ::InGame::Graphics::Resources::GetSprite(spriteId);
    (this->_sourceRectangle = sprite->ScaledRectangle);
    (this->SprEditorImage = sprite->Texture);
    (this->EditorIconSource = this->_sourceRectangle);
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>(posX), static_cast<float>(posY), 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(0, 0, (this->_sourceRectangle).Width, (this->_sourceRectangle).Height));
    (this->AnimatedTile = true);
    (this->_frames = frames);
    (this->_animationSpeed = animationSpeed);
    (this->Sprite = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite* { auto __t1 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_Texture2D_CPosition_Rectangle_Vector2(sprite->Texture, this->EntityPosition, this->_sourceRectangle, ::Microsoft::Xna::Framework::Vector2::get_Zero()); (__t1->Scale = sprite->Scale); (__t1->SpriteEffect = static_cast<::Microsoft::Xna::Framework::Graphics::SpriteEffects>(spriteEffects)); return __t1; }()));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent>())->__ctor_UpdateTemplate((sync ? ([&]() { auto __t2 = this; return ::System::Delegate<void()>::Method((intptr_t)1419, __t2, [__t2]() -> void { __t2->UpdateSync(); }); }()) : ([&]() { auto __t3 = this; return ::System::Delegate<void()>::Method((intptr_t)1420, __t3, [__t3]() -> void { __t3->UpdateNoSync(); }); }())))));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DrawCSpriteComponent>())->__ctor(this->Sprite, drawLayer)));
    if ((!sync))
    {
        this->RandomizeStartFrame();
    }
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjAnimatedTile::RandomizeStartFrame() -> void {
    float pX = (this->EntityPosition->get_X() / 200.0f);
    float pY = (this->EntityPosition->get_Y() / 200.0f);
    (this->_timeCounter = static_cast<float>(static_cast<int32_t>((((pX * pX) + (pY * pY)) * 30.0f))));
    while ((this->_timeCounter >= static_cast<float>(this->_animationSpeed)))
    {
        (this->_currentFrame++);
        if ((this->_currentFrame >= this->_frames))
        {
            (this->_currentFrame = 0);
        }
        (this->_timeCounter -= static_cast<float>(this->_animationSpeed));
    }
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjAnimatedTile::UpdateSync() -> void {
    (this->_currentFrame = ((static_cast<int32_t>(::ProjectZ::Game1::TotalGameTime) % (this->_frames * this->_animationSpeed)) / this->_animationSpeed));
    this->UpdateSourceRectangle();
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjAnimatedTile::UpdateNoSync() -> void {
    (this->_timeCounter += ::ProjectZ::Game1::DeltaTime);
    if ((this->_timeCounter > static_cast<float>(this->_animationSpeed)))
    {
        (this->_currentFrame++);
        (this->_timeCounter -= static_cast<float>(this->_animationSpeed));
        if ((this->_currentFrame >= this->_frames))
        {
            (this->_currentFrame = 0);
        }
        this->UpdateSourceRectangle();
    }
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjAnimatedTile::UpdateSourceRectangle() -> void {
    ((this->Sprite->SourceRectangle).X = ((this->_sourceRectangle).X + ((this->_sourceRectangle).Width * this->_currentFrame)));
}

// ---- ObjBoomerang.cs
auto ::ProjectZ::InGame::GameObjects::Things::ObjBoomerang::__ctor() -> ::ProjectZ::InGame::GameObjects::Things::ObjBoomerang* {
    this->_itemList = ::System::gc_new<::System::Collections::Generic::List<::ProjectZ::InGame::GameObjects::Base::GameObject*>>();
    this->_itemsGrabbed = ::System::gc_new<::System::Collections::Generic::List<::ProjectZ::InGame::GameObjects::Things::ObjItem*>>();
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_0();
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(0.0f, 0.0f, 4.0f));
    this->EntityPosition->AddPositionListener(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjBoomerang>(), ([&]() { auto __t1 = this; return ::System::Delegate<void(::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition*)>::Method((intptr_t)1450, __t1, [__t1](::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition* __a0) -> void { __t1->UpdateItemPosition(__a0); }); }()));
    this->EntityPosition->AddPositionListener(::System::TypeOf<::ProjectZ::InGame::GameObjects::Things::ObjBoomerang>(), ([&]() { auto __t2 = this; return ::System::Delegate<void(::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition*)>::Method((intptr_t)1451, __t2, [__t2](::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition* __a0) -> void { __t2->UpdateFairyPosition(__a0); }); }()));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(-8, -12, 16, 16));
    (this->_damageBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, -5.0f, -5.0f, 0.0f, 10.0f, 10.0f, 20.0f, true));
    (this->_animator = (::ProjectZ::InGame::Things::GameSettings::ClassicSprites ? ::ProjectZ::InGame::SaveLoad::AnimatorSaveLoad::LoadAnimator(__S(1437), false) : ::ProjectZ::InGame::SaveLoad::AnimatorSaveLoad::LoadAnimator(__S(1438), false)));
    this->_animator->Play_s(__S(196));
    (this->_body = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent* { auto __t3 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent>())->__ctor(this->EntityPosition, -1, -1, 2, 2, 8); (__t3->IgnoresZ = true); (__t3->MoveCollision = ([&]() { auto __t4 = this; return ::System::Delegate<void(::ProjectZ::InGame::Things::Values_BodyCollision)>::Method((intptr_t)1452, __t4, [__t4](::ProjectZ::InGame::Things::Values_BodyCollision __a0) -> void { __t4->OnCollision(__a0); }); }())); (__t3->CollisionTypesIgnore = static_cast<::ProjectZ::InGame::Things::Values_CollisionTypes>(25296896)); (__t3->IgnoreInsideCollision = false); return __t3; }()));
    (this->_sprite = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_CPosition(this->EntityPosition));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_body));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent>())->__ctor(this->_damageBox, ([&]() { auto __t5 = this; return ::System::Delegate<::ProjectZ::InGame::Things::Values_HitCollision(::ProjectZ::InGame::GameObjects::Base::GameObject*, ::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::Things::HitType, int32_t, bool)>::Method((intptr_t)1453, __t5, [__t5](::ProjectZ::InGame::GameObjects::Base::GameObject* __a0, ::Microsoft::Xna::Framework::Vector2 __a1, ::ProjectZ::InGame::Things::HitType __a2, int32_t __a3, bool __a4) -> ::ProjectZ::InGame::Things::Values_HitCollision { return __t5->OnHit(__a0, __a1, __a2, __a3, __a4); }); }()))));
    ([&]() { auto __t6 = ::ProjectZ::InGame::GameObjects::Base::Components::BaseAnimationComponent::Index; auto __t7 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_animationComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent>())->__ctor(this->_animator, this->_sprite, ::Microsoft::Xna::Framework::Vector2(-6.0f, -6.0f)))); this->AddComponent(__t6, __t7); }());
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent>())->__ctor_UpdateTemplate(([&]() { auto __t8 = this; return ::System::Delegate<void()>::Method((intptr_t)1454, __t8, [__t8]() -> void { __t8->Update(); }); }()))));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DrawCSpriteComponent>())->__ctor(this->_sprite, ::ProjectZ::InGame::Things::Values::LayerPlayer)));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawShadowComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawShadowComponent>())->__ctor(this->_body, this->_sprite)));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjBoomerang::ToggleAnimator(bool toggle) -> void {
    (this->_animator = (toggle ? ::ProjectZ::InGame::SaveLoad::AnimatorSaveLoad::LoadAnimator(__S(1437), false) : ::ProjectZ::InGame::SaveLoad::AnimatorSaveLoad::LoadAnimator(__S(1438), false)));
    this->_animator->Play_s(__S(196));
    (this->_animationComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent>())->__ctor(this->_animator, this->_sprite, ::Microsoft::Xna::Framework::Vector2(-6.0f, -6.0f)));
    this->RemoveComponent(::ProjectZ::InGame::GameObjects::Base::Components::BaseAnimationComponent::Index);
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BaseAnimationComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_animationComponent));
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjBoomerang::Start(::ProjectZ::InGame::Map::Map* map, ::Microsoft::Xna::Framework::Vector3 position, ::Microsoft::Xna::Framework::Vector2 direction) -> void {
    (this->Map = map);
    this->EntityPosition->Set_Vector3(::Microsoft::Xna::Framework::Vector3((position).X, (position).Y, ((position).Z + 4.0f)));
    (this->_startPosition = ::Microsoft::Xna::Framework::Vector2((position).X, (position).Y));
    (this->_direction = direction);
    (this->_body->VelocityTarget = ::Microsoft::Xna::Framework::Vector2::get_Zero());
    (this->_body->CollisionTypes = ::ProjectZ::InGame::Things::Values_CollisionTypes::Normal);
    (this->_body->Level = ::ProjectZ::InGame::Map::MapStates::GetLevel(::ProjectZ::InGame::Map::MapManager::ObjLink->get_Body()->CurrentFieldState));
    (this->_comingBack = false);
    this->_itemsGrabbed->Clear();
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjBoomerang::OnHit(::ProjectZ::InGame::GameObjects::Base::GameObject* gameObject, ::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::Things::HitType hitType, int32_t damage, bool pieceOfPower) -> ::ProjectZ::InGame::Things::Values_HitCollision {
    if ((((((hitType & ::ProjectZ::InGame::Things::HitType::Sword) != static_cast<::ProjectZ::InGame::Things::HitType>(0)) && ::ProjectZ::InGame::Things::GameSettings::SwBoomerang) && (!this->_swordBounce)) && this->_comingBack))
    {
        (this->_comingBack = false);
        (this->_swordBounce = true);
        (this->_startPosition = this->EntityPosition->get_Position());
        (this->_body->CollisionTypes = ::ProjectZ::InGame::Things::Values_CollisionTypes::Normal);
        (this->_direction = ::ProjectZ::InGame::Map::MapManager::ObjLink->get_ForwardVector());
        (this->_body->VelocityTarget = (this->_direction * 3.0f));
        ::ProjectZ::InGame::GameObjects::Effects::ObjSparkingEffect* animation = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Effects::ObjSparkingEffect>())->__ctor(this->Map, 0, 0, 0, 0);
        animation->EntityPosition->Set_Vector3(::Microsoft::Xna::Framework::Vector3(this->EntityPosition->get_X(), (this->EntityPosition->get_Y() - this->EntityPosition->Z), 0.0f));
        this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(animation));
        ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(238), true, 1.0f, 0.0f, false, 0.0f);
    }
    return ::ProjectZ::InGame::Things::Values_HitCollision::None;
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjBoomerang::Update() -> void {
    if ((static_cast<::System::Object*>(this->Map) == static_cast<::System::Object*>(nullptr)))
    {
        return;
    }
    ::ProjectZ::InGame::GameObjects::ObjLink* Link = ::ProjectZ::InGame::Map::MapManager::ObjLink;
    ::Microsoft::Xna::Framework::Vector2 LinkPos = Link->EntityPosition->get_Position();
    ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(1127), false, 1.0f, 0.0f, false, 0.0f);
    if ((!this->_comingBack))
    {
        (this->EntityPosition->Z = ::ProjectZ::InGame::GameObjects::Base::AnimationHelper::MoveToTarget_f_f_f(this->EntityPosition->Z, 4.0f, (0.35f * ::ProjectZ::Game1::TimeMultiplier)));
        float distance = ((this->_startPosition - this->EntityPosition->get_Position())).Length();
        float speed = (3.0f - static_cast<float>(::System::Math::Sin((static_cast<double>(::Microsoft::Xna::Framework::MathHelper::Clamp((distance / 80.0f), 0.0f, 1.0f)) * 1.5707963267948966))));
        (this->_body->VelocityTarget = (this->_direction * speed));
        if (((!::ProjectZ::InGame::Map::Camera::get_ClassicMode()) && (!(::ProjectZ::InGame::Map::MapManager::Camera->GetGameView()).Contains(this->EntityPosition->get_Position()))))
        {
            this->ComeBack(true);
            return;
        }
        else
        {
            if ((::ProjectZ::InGame::Map::Camera::get_ClassicMode() && (!(Link->CurrentField).Contains(this->EntityPosition->get_Position()))))
            {
                this->ComeBack(true);
                return;
            }
            else
            {
                if ((distance >= 80.0f))
                {
                    this->ComeBack(false);
                }
            }
        }
    }
    else
    {
        (this->EntityPosition->Z = ::ProjectZ::InGame::GameObjects::Base::AnimationHelper::MoveToTarget_f_f_f(this->EntityPosition->Z, 4.0f, (1.25f * ::ProjectZ::Game1::TimeMultiplier)));
        ::Microsoft::Xna::Framework::Vector2 direction = (::Microsoft::Xna::Framework::Vector2((LinkPos).X, ((LinkPos).Y - 3.0f)) - this->EntityPosition->get_Position());
        float distance = (direction).Length();
        float speed = ::System::Math::Min((3.0f - static_cast<float>(::System::Math::Sin((static_cast<double>(::Microsoft::Xna::Framework::MathHelper::Clamp((distance / 80.0f), 0.0f, 1.0f)) * 1.5707963267948966)))), distance);
        if ((direction != ::Microsoft::Xna::Framework::Vector2::get_Zero()))
        {
            (direction).Normalize();
        }
        (this->_body->VelocityTarget = (direction * speed));
        if (((this->Map->Is2dMap || (::System::Math::Abs((Link->EntityPosition->Z - this->EntityPosition->Z)) <= 6.0f)) && (distance < 2.0f)))
        {
            this->Despawn();
        }
    }
    this->CollectItem();
    int32_t damage = 2;
    ::ProjectZ::InGame::Things::Values_HitCollision collision = this->Map->Objects->Hit_GameObject_Vector2_Box_HitType_i_b_b(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this), this->EntityPosition->get_Position(), this->_damageBox->Box, ::ProjectZ::InGame::Things::HitType::Boomerang, damage, false, true);
    if (((!this->_comingBack) && ((collision & static_cast<::ProjectZ::InGame::Things::Values_HitCollision>(19)) != static_cast<::ProjectZ::InGame::Things::Values_HitCollision>(0))))
    {
        bool particle = ((collision & ::ProjectZ::InGame::Things::Values_HitCollision::Repelling) != static_cast<::ProjectZ::InGame::Things::Values_HitCollision>(0));
        this->ComeBack(particle);
    }
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjBoomerang::CollectItem() -> void {
    if ((static_cast<::System::Object*>(this->Map) == static_cast<::System::Object*>(nullptr)))
    {
        return;
    }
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
                if ((((((newItem->get_IsActive() && (!newItem->Collected)) && (!newItem->_isFlying)) && (!isInstrument)) && (!this->_itemsGrabbed->Contains(newItem))) && (!isSwordLevel2)))
                {
                    this->_itemsGrabbed->Add(newItem);
                    newItem->InitCollection();
                }
            }
            else
            {
                ::ProjectZ::InGame::GameObjects::Dungeon::ObjDungeonFairy* fairy{};
                if ((((fairy = dynamic_cast<::ProjectZ::InGame::GameObjects::Dungeon::ObjDungeonFairy*>(collisionObject->Owner)) != nullptr)))
                {
                    (this->_fairy = fairy);
                    this->_fairy->RemoveCooldown();
                }
            }
        }
    }
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjBoomerang::UpdateItemPosition(::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition* position) -> void {
    for (::ProjectZ::InGame::GameObjects::Things::ObjItem* item : ::System::iter(*(::System::Linq::Enumerable::ToList<::ProjectZ::InGame::GameObjects::Things::ObjItem*>(static_cast<::System::Collections::Generic::IEnumerable<::ProjectZ::InGame::GameObjects::Things::ObjItem*>*>(this->_itemsGrabbed)))))
    {
        if (((static_cast<::System::Object*>(item) != static_cast<::System::Object*>(nullptr)) && (!item->Collected)))
        {
            item->EntityPosition->Set_Vector3(::Microsoft::Xna::Framework::Vector3(position->get_X(), (position->get_Y() + 4.0f), position->Z));
        }
        else
        {
            this->_itemsGrabbed->Remove(item);
        }
    }
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjBoomerang::Despawn() -> void {
    if ((static_cast<::System::Object*>(this->Map) != static_cast<::System::Object*>(nullptr)))
    {
        this->Map->Objects->DeleteObjects->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
    }
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjBoomerang::UpdateFairyPosition(::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition* position) -> void {
    { auto __t1 = this->_fairy; if (__t1 != nullptr) { __t1->EntityPosition->Set_Vector3(::Microsoft::Xna::Framework::Vector3(position->get_X(), (position->get_Y() + 4.0f), position->Z)); } };
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjBoomerang::OnCollision(::ProjectZ::InGame::Things::Values_BodyCollision collision) -> void {
    this->ComeBack(true);
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjBoomerang::ComeBack(bool particle) -> void {
    if ((static_cast<::System::Object*>(this->Map) == static_cast<::System::Object*>(nullptr)))
    {
        return;
    }
    if (particle)
    {
        ::ProjectZ::InGame::GameObjects::Effects::ObjSparkingEffect* animation = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Effects::ObjSparkingEffect>())->__ctor(this->Map, 0, 0, 0, 0);
        animation->EntityPosition->Set_Vector3(::Microsoft::Xna::Framework::Vector3(this->EntityPosition->get_X(), (this->EntityPosition->get_Y() - this->EntityPosition->Z), 0.0f));
        this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(animation));
        ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(238), true, 1.0f, 0.0f, false, 0.0f);
    }
    (this->_comingBack = true);
    (this->_swordBounce = false);
    (this->_body->CollisionTypes = ::ProjectZ::InGame::Things::Values_CollisionTypes::None);
}

// ---- ObjFinalFountain.cs
auto ::ProjectZ::InGame::GameObjects::Things::ObjFinalFountain::__ctor_0() -> ::ProjectZ::InGame::GameObjects::Things::ObjFinalFountain* {
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_s(__S(1522));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjFinalFountain::__ctor_Map_i_i_s(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY, ::System::String* activationKey) -> ::ProjectZ::InGame::GameObjects::Things::ObjFinalFountain* {
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->_activationKey = activationKey);
    (this->_animatorTop = ::ProjectZ::InGame::SaveLoad::AnimatorSaveLoad::LoadAnimator(__S(1523), false));
    this->_animatorTop->Play_s(__S(310));
    (this->_animatorBottom = ::ProjectZ::InGame::SaveLoad::AnimatorSaveLoad::LoadAnimator(__S(1523), false));
    this->_animatorBottom->Play_s(__S(311));
    (this->_startPosition = ::Microsoft::Xna::Framework::Vector2(static_cast<float>((posX + 8)), static_cast<float>((posY + 128))));
    (this->_targetPosition = ::Microsoft::Xna::Framework::Vector2(static_cast<float>((posX + 8)), static_cast<float>((posY + 8))));
    (this->_position = this->_startPosition);
    if ((!::System::String::IsNullOrEmpty(this->_activationKey)))
    {
        this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::KeyChangeListenerComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::KeyChangeListenerComponent>())->__ctor_KeyChangeTemplate(([&]() { auto __t1 = this; return ::System::Delegate<void()>::Method((intptr_t)1524, __t1, [__t1]() -> void { __t1->OnKeyChange(); }); }()))));
    }
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent>())->__ctor_UpdateTemplate(([&]() { auto __t2 = this; return ::System::Delegate<void()>::Method((intptr_t)1525, __t2, [__t2]() -> void { __t2->Update(); }); }()))));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent>())->__ctor_DrawTemplate_i_CPosition(([&]() { auto __t3 = this; return ::System::Delegate<void(::Microsoft::Xna::Framework::Graphics::SpriteBatch*)>::Method((intptr_t)1526, __t3, [__t3](::Microsoft::Xna::Framework::Graphics::SpriteBatch* __a0) -> void { __t3->Draw(__a0); }); }()), ::ProjectZ::InGame::Things::Values::LayerBackground, (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(0.0f, 0.0f, 0.0f))));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjFinalFountain::OnKeyChange() -> void {
    if (((!this->_isActive) && ::System::String::op_Equality(::ProjectZ::Game1::GameManager->SaveManager->GetString_s(this->_activationKey), __S(73))))
    {
        this->Activate();
    }
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjFinalFountain::Activate() -> void {
    (this->_isActive = true);
    ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(1524), true, 1.0f, 0.0f, false, 0.0f);
    if (::ProjectZ::InGame::Things::GameSettings::ScreenShake)
    {
        ::ProjectZ::Game1::GameManager->ShakeScreen(2500, 1.0f, 0.0f, 6.0f, 0.0f, 1, 1);
    }
    (this->Map->CameraTarget = ::System::Nullable<::Microsoft::Xna::Framework::Vector2>((::Microsoft::Xna::Framework::Vector2)(::Microsoft::Xna::Framework::Vector2(::ProjectZ::InGame::Map::MapManager::ObjLink->get_PosX(), ::ProjectZ::InGame::Map::MapManager::ObjLink->get_PosY()))));
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjFinalFountain::Update() -> void {
    if ((!this->_isActive))
    {
        return;
    }
    if (::ProjectZ::InGame::Map::Camera::get_ClassicMode())
    {
        (::ProjectZ::InGame::Map::Camera::LockCamera = true);
    }
    (this->_counter += static_cast<double>(::ProjectZ::Game1::DeltaTime));
    if ((this->_counter > 2500.0))
    {
        if (((!this->_despawnStairs) && ((this->_counter - 2500.0) > 150.0)))
        {
            (this->_despawnStairs = true);
            ::ProjectZ::Game1::GameManager->SaveManager->SetString(__S(1525), __S(73));
        }
        if (((this->_counter - 2500.0) < 250.0))
        {
            float percentage = ::System::Math::Clamp(((static_cast<float>(this->_counter) - 2500.0f) / 250.0f), 0.0f, 1.0f);
            (this->_position = ::Microsoft::Xna::Framework::Vector2::Lerp(this->_startPosition, this->_targetPosition, percentage));
        }
        else
        {
            if (((this->_counter - 2500.0) < 4750.0))
            {
                float percentage = ((static_cast<float>((((this->_counter - 2500.0) - 250.0) / 2000.0)) * 3.1415927f) * 2.0f);
                (this->_position = ::Microsoft::Xna::Framework::Vector2((this->_targetPosition).X, ((this->_targetPosition).Y - (::System::MathF::Sin(percentage) * 3.0f))));
            }
            else
            {
                ((this->_position).Y -= (::ProjectZ::Game1::TimeMultiplier * ::Microsoft::Xna::Framework::MathHelper::Clamp((static_cast<float>((((this->_counter - 2500.0) - 250.0) - 4000.0)) / 150.0f), 0.125f, 16.0f)));
            }
        }
        if (((((this->_counter - 2500.0) - 5000.0) - 250.0) > 1500.0))
        {
            (::ProjectZ::InGame::Map::Camera::LockCamera = false);
            ::ProjectZ::Game1::GameManager->InGameOverlay->StartSequence(__S(212));
        }
        if ((this->_moving || ((this->_position).Y < (::ProjectZ::InGame::Map::MapManager::ObjLink->get_PosY() + 36.0f))))
        {
            ::ProjectZ::InGame::Map::MapManager::ObjLink->SetPosition(::Microsoft::Xna::Framework::Vector2((this->_position).X, ((this->_position).Y - 36.0f)));
            if ((!this->_moving))
            {
                (this->_moving = true);
                ::ProjectZ::Game1::GameManager->SaveManager->SetString(__S(1526), __S(73));
                ::ProjectZ::Game1::GameManager->SaveManager->SetString(__S(1527), __S(1528));
            }
        }
    }
    this->_animatorTop->Update();
    this->_animatorBottom->Update();
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjFinalFountain::Draw(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch) -> void {
    if ((!this->_isActive))
    {
        return;
    }
    float fadePercentage = ::Microsoft::Xna::Framework::MathHelper::Clamp((static_cast<float>((this->_counter - 2500.0)) / 100.0f), 0.0f, 1.0f);
    this->_animatorTop->Draw(spriteBatch, this->_position, (::Microsoft::Xna::Framework::Color::get_White() * fadePercentage));
    ::Microsoft::Xna::Framework::Rectangle cameraView = ::ProjectZ::InGame::Map::MapManager::Camera->GetGameView();
    float top = ::System::Math::Max((this->_position).Y, static_cast<float>((cameraView).get_Top()));
    int32_t bottomCount = static_cast<int32_t>(::System::Math::Ceiling(static_cast<double>(((static_cast<float>((cameraView).get_Bottom()) - top) / 16.0f))));
    {
        int32_t i = 0;
        for (; (i < bottomCount); (i++))
        {
            ::Microsoft::Xna::Framework::Vector2 pos = ::Microsoft::Xna::Framework::Vector2((this->_position).X, (top + static_cast<float>((((bottomCount - i) - 1) * 16))));
            this->_animatorBottom->Draw(spriteBatch, pos, (::Microsoft::Xna::Framework::Color::get_White() * fadePercentage));
        }
    }
}

// ---- ObjLeaf.cs
auto ::ProjectZ::InGame::GameObjects::Things::ObjLeaf::__ctor(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY, float posZ, bool isGrass, ::Microsoft::Xna::Framework::Vector2 velocity, float bushAlpha, float grassAlpha) -> ::ProjectZ::InGame::GameObjects::Things::ObjLeaf* {
    this->_fallSpeed = 0.075f;
    this->_despawnTime = 250;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->_velocity = velocity);
    (this->_objTimer = static_cast<double>(static_cast<int32_t>((static_cast<float>(::ProjectZ::Game1::RandomNumber->Next(0, 250)) * (velocity).X))));
    (this->_direction = ((velocity).X / 2.0f));
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>(posX), static_cast<float>(posY), posZ));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(-2, -9, 12, 10));
    (this->_aiComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AiComponent>())->__ctor());
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateFalling = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t1 = this; return ::System::Delegate<void()>::Method((intptr_t)1571, __t1, [__t1]() -> void { __t1->StateFalling(); }); }()));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateLieing = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t2 = this; return ::System::Delegate<void()>::Method((intptr_t)1572, __t2, [__t2]() -> void { __t2->StateLie(); }); }()));
    stateLieing->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerRandomTime>())->__ctor(::System::Delegate<void()>::New({static_cast<::System::Object*>(this)}, [=, this]() -> void
        {
            this->_aiComponent->ChangeState(__S(1091), false);
            return;
        }), 250, 750)));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateDespawning = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t3 = this; return ::System::Delegate<void()>::Method((intptr_t)1573, __t3, [__t3]() -> void { __t3->StateFading(); }); }()));
    stateDespawning->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown>())->__ctor(this->_despawnTime, ([&]() { auto __t4 = this; return ::System::Delegate<void(double)>::Method((intptr_t)1574, __t4, [__t4](double __a0) -> void { __t4->FadeTick(__a0); }); }()), ([&]() { auto __t5 = this; return ::System::Delegate<void()>::Method((intptr_t)1575, __t5, [__t5]() -> void { __t5->FadeEnd(); }); }()), true)));
    this->_aiComponent->States->Add(__S(694), stateFalling);
    this->_aiComponent->States->Add(__S(1577), stateLieing);
    this->_aiComponent->States->Add(__S(1091), stateDespawning);
    this->_aiComponent->ChangeState(__S(694), false);
    ::Microsoft::Xna::Framework::Rectangle sourceRectangle = ::ProjectZ::InGame::Graphics::Resources::SourceRectangle(__S(1578));
    (this->_sprite = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_Texture2D_CPosition_Rectangle_Vector2(::ProjectZ::InGame::Graphics::Resources::get_SprObjects(), this->EntityPosition, sourceRectangle, ::Microsoft::Xna::Framework::Vector2(0.0f, -6.0f)));
    if (isGrass)
    {
        (this->_sprite->Color = (::Microsoft::Xna::Framework::Color::get_White() * grassAlpha));
    }
    else
    {
        (this->_sprite->Color = (::Microsoft::Xna::Framework::Color::get_White() * bushAlpha));
    }
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::AiComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_aiComponent));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DrawCSpriteComponent>())->__ctor(this->_sprite, ::ProjectZ::InGame::Things::Values::LayerPlayer)));
    ([&]() { auto __t6 = ::ProjectZ::InGame::GameObjects::Base::Components::DrawShadowComponent::Index; auto __t7 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_shadowSprite = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::DrawShadowSpriteComponent* { auto __t8 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DrawShadowSpriteComponent>())->__ctor_CSprite_Texture2D_CPosition_Rectangle_Vector2_Nullablef_Nullablef(this->_sprite, ::ProjectZ::InGame::Graphics::Resources::SprShadow, this->EntityPosition, ::Microsoft::Xna::Framework::Rectangle(0, 0, 65, 66), ::Microsoft::Xna::Framework::Vector2(-1.0f, -3.0f), ::System::Nullable<float>((float)(1.0f)), ::System::Nullable<float>((float)(0.0f))); (__t8->Width = 10.0f); (__t8->Height = 4.0f); return __t8; }()))); this->AddComponent(__t6, __t7); }());
    this->Map->Objects->RegisterAlwaysAnimateObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjLeaf::StateFalling() -> void {
    (this->_objTimer += static_cast<double>(::ProjectZ::Game1::DeltaTime));
    (this->EntityPosition->Z -= (::ProjectZ::Game1::TimeMultiplier * this->_fallSpeed));
    ((this->_sprite->DrawOffset).X = (static_cast<float>(::System::Math::Sin(((this->_objTimer / 150.0) * static_cast<double>(this->_direction)))) * 3.0f));
    ((this->_shadowSprite->DrawOffset).X = ((this->_sprite->DrawOffset).X - 1.0f));
    this->EntityPosition->Move(this->_velocity);
    if (((::System::Math::Cos((this->_objTimer / 150.0)) + static_cast<double>((this->_velocity).X)) < 0.0))
    {
        (this->_sprite->SpriteEffect = static_cast<::Microsoft::Xna::Framework::Graphics::SpriteEffects>(0));
    }
    else
    {
        (this->_sprite->SpriteEffect = static_cast<::Microsoft::Xna::Framework::Graphics::SpriteEffects>(1));
    }
    (this->_velocity *= static_cast<float>(::System::Math::Pow(0.85, static_cast<double>(::ProjectZ::Game1::TimeMultiplier))));
    if ((this->EntityPosition->Z <= 0.0f))
    {
        (this->EntityPosition->Z = 0.0f);
        this->_aiComponent->ChangeState(__S(1577), false);
    }
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjLeaf::StateLie() -> void {
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjLeaf::StateFading() -> void {
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjLeaf::FadeTick(double currentState) -> void {
    (this->_sprite->Color = ((::Microsoft::Xna::Framework::Color::get_White() * static_cast<float>((currentState / static_cast<double>(this->_despawnTime)))) * 0.9f));
    (this->_shadowSprite->Color = this->_sprite->Color);
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjLeaf::FadeEnd() -> void {
    this->Map->Objects->DeleteObjects->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
}

// ---- ObjOnPushKeySetter.cs
auto ::ProjectZ::InGame::GameObjects::Things::ObjOnPushKeySetter::__ctor_0() -> ::ProjectZ::InGame::GameObjects::Things::ObjOnPushKeySetter* {
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_s(__S(1607));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjOnPushKeySetter::__ctor_Map_i_i_s_i_b(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY, ::System::String* strKey, int32_t inertiaTime, bool reset) -> ::ProjectZ::InGame::GameObjects::Things::ObjOnPushKeySetter* {
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    if (::System::String::IsNullOrEmpty(strKey))
    {
        (this->IsDead = true);
        return this;
    }
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>(posX), static_cast<float>(posY), 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(0, 0, 16, 16));
    (this->_strKey = strKey);
    if (reset)
    {
        ::ProjectZ::Game1::GameManager->SaveManager->SetString(this->_strKey, __S(7));
    }
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* box = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f(this->EntityPosition, 0.0f, 0.0f, 16.0f, 16.0f, 16.0f);
    ([&]() { auto __t1 = ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent::Index; auto __t2 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent* { auto __t4 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent>())->__ctor_CBox_PushableTemplate(box, ([&]() { auto __t3 = this; return ::System::Delegate<bool(::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType)>::Method((intptr_t)1612, __t3, [__t3](::Microsoft::Xna::Framework::Vector2 __a0, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType __a1) -> bool { return __t3->OnPush(__a0, __a1); }); }())); (__t4->InertiaTime = inertiaTime); return __t4; }())); this->AddComponent(__t1, __t2); }());
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjOnPushKeySetter::OnPush(::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType type) -> bool {
    if ((type == ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType::Impact))
    {
        return false;
    }
    ::ProjectZ::Game1::GameManager->SaveManager->SetString(this->_strKey, __S(73));
    return true;
}

// ---- ObjQuicksand.cs
auto ::ProjectZ::InGame::GameObjects::Things::ObjQuicksand::__ctor_0() -> ::ProjectZ::InGame::GameObjects::Things::ObjQuicksand* {
    this->_collidingObjects = ::System::gc_new<::System::Collections::Generic::List<::ProjectZ::InGame::GameObjects::Base::GameObject*>>();
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_s(__S(1621));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjQuicksand::__ctor_Map_i_i_f_f_i(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY, float dirX, float dirY, int32_t mode) -> ::ProjectZ::InGame::GameObjects::Things::ObjQuicksand* {
    this->_collidingObjects = ::System::gc_new<::System::Collections::Generic::List<::ProjectZ::InGame::GameObjects::Base::GameObject*>>();
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>(posX), static_cast<float>(posY), 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(0, 0, 16, 16));
    (this->_direction = ::Microsoft::Xna::Framework::Vector2(dirX, dirY));
    (this->_mode = mode);
    (this->_collisionBox = ::ProjectZ::Base::RectangleF::op_Implicit(::Microsoft::Xna::Framework::Rectangle(posX, posY, 16, 16)));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent>())->__ctor_UpdateTemplate(([&]() { auto __t1 = this; return ::System::Delegate<void()>::Method((intptr_t)1635, __t1, [__t1]() -> void { __t1->Update(); }); }()))));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjQuicksand::Update() -> void {
    this->_collidingObjects->Clear();
    this->Map->Objects->GetComponentList(this->_collidingObjects, static_cast<int32_t>((this->_collisionBox).get_Left()), static_cast<int32_t>((this->_collisionBox).get_Top()), static_cast<int32_t>((this->_collisionBox).Width), static_cast<int32_t>((this->_collisionBox).Height), ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent::Mask);
    for (::ProjectZ::InGame::GameObjects::Base::GameObject* gameObject : ::System::iter(*(this->_collidingObjects)))
    {
        if (((this->_mode == 1) && (!(dynamic_cast<::ProjectZ::InGame::GameObjects::Things::ObjRaft*>(gameObject) != nullptr))))
        {
            continue;
        }
        ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent* gameObjectBody = ::System::cast<::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent>(gameObject->Components->at(::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent::Index));
        if (((gameObjectBody->IsActive && gameObjectBody->IsGrounded) && (this->_collisionBox).Intersects((gameObjectBody->BodyBox->Box).Rectangle())))
        {
            if ((gameObjectBody->AdditionalMovementVT == ::Microsoft::Xna::Framework::Vector2::get_Zero()))
            {
                (gameObjectBody->AdditionalMovementVT = gameObjectBody->LastAdditionalMovementVT);
            }
            ::Microsoft::Xna::Framework::Vector2 distance = ((gameObjectBody->BodyBox->Box).get_Center() - (this->_collisionBox).get_Center());
            float distanceMult = (2.0f - ::System::Math::Clamp(((distance).Length() / 8.0f), 0.0f, 2.0f));
            (gameObjectBody->AdditionalMovementVT = ::Microsoft::Xna::Framework::Vector2::Lerp(gameObjectBody->AdditionalMovementVT, this->_direction, ((0.125f * ::ProjectZ::Game1::TimeMultiplier) * distanceMult)));
        }
    }
}

// ---- ObjSpikes2D.cs
auto ::ProjectZ::InGame::GameObjects::Things::ObjSpikes2D::__ctor(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY) -> ::ProjectZ::InGame::GameObjects::Things::ObjSpikes2D* {
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->SprEditorImage = ::ProjectZ::InGame::Graphics::Resources::SprWhite);
    (this->EditorIconSource = ::Microsoft::Xna::Framework::Rectangle(0, 0, 16, 16));
    (this->EditorColor = ::Microsoft::Xna::Framework::Color::get_Red());
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>(posX), static_cast<float>(posY), 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(0, 0, 16, 16));
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* box = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_f_f_f_f_f_f(static_cast<float>(posX), static_cast<float>((posY + 10)), 0.0f, 16.0f, 6.0f, 8.0f);
    ([&]() { auto __t1 = ::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent::Index; auto __t2 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_damageField = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent* { auto __t3 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent>())->__ctor(box, ::ProjectZ::InGame::Things::HitType::Object, 2); (__t3->OnDamage = ([&]() { auto __t4 = this; return ::System::Delegate<bool()>::Method((intptr_t)1656, __t4, [__t4]() -> bool { return __t4->DamagePlayer(); }); }())); return __t3; }()))); this->AddComponent(__t1, __t2); }());
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjSpikes2D::DamagePlayer() -> bool {
    ::ProjectZ::InGame::Map::MapManager::ObjLink->InflictSpikeDamage2D();
    return ::ProjectZ::InGame::Map::MapManager::ObjLink->HitPlayer_Vector2_HitType_i_b_d(::Microsoft::Xna::Framework::Vector2(0.0f, -1.0f), this->_damageField->HitType, this->_damageField->Strength, false, 924.0);
}

// ---- ObjStoreItem.cs
auto ::ProjectZ::InGame::GameObjects::Things::ObjStoreItem::__ctor_0() -> ::ProjectZ::InGame::GameObjects::Things::ObjStoreItem* {
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_s(__S(1557));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjStoreItem::__ctor_Map_i_i_s_i_i(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY, ::System::String* itemName, int32_t itemPrice, int32_t count) -> ::ProjectZ::InGame::GameObjects::Things::ObjStoreItem* {
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>(posX), static_cast<float>(posY), 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(0, 0, 32, 40));
    (this->_itemPrice = itemPrice);
    (this->_itemCount = count);
    (this->_itemName = itemName);
    (this->_item = ::ProjectZ::Game1::GameManager->ItemManager->get_Item(itemName));
    bool shopPunish = ::System::String::op_Equality(::ProjectZ::Game1::GameManager->SaveManager->GetString_s_s(__S(1644), __S(7)), __S(73));
    if (((static_cast<::System::Object*>(this->_item) == static_cast<::System::Object*>(nullptr)) || shopPunish))
    {
        (this->IsDead = true);
        return this;
    }
    if ((this->_item->SourceRectangle).HasValue)
    {
        (this->_sourceRectangle = (this->_item->SourceRectangle).get_Value());
    }
    else
    {
        ::ProjectZ::InGame::Things::GameItem* baseItem = ::ProjectZ::Game1::GameManager->ItemManager->get_Item(this->_item->Name);
        (this->_sourceRectangle = (baseItem->SourceRectangle).get_Value());
    }
    int32_t countLength = ::System::Prim<int32_t>::ToString(this->_itemCount)->get_Length();
    int32_t textWidth = ((this->_itemCount > 1) ? (((::ProjectZ::InGame::Graphics::ItemDrawHelper::LetterWidth * countLength) + countLength) + 6) : 0);
    (this->_itemPosition = ::Microsoft::Xna::Framework::Vector2(((this->EntityPosition->get_X() + 16.0f) - static_cast<float>((((this->_sourceRectangle).Width + textWidth) / 2))), ((this->EntityPosition->get_Y() + 22.0f) - static_cast<float>(((this->_sourceRectangle).Height / 2)))));
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* interactRectangle = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_f_f_f_f_f_f(static_cast<float>(posX), static_cast<float>(posY), 0.0f, 32.0f, 40.0f, 16.0f);
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::InteractComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::InteractComponent>())->__ctor(interactRectangle, ([&]() { auto __t1 = this; return ::System::Delegate<bool()>::Method((intptr_t)1670, __t1, [__t1]() -> bool { return __t1->Interact(); }); }()))));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::KeyChangeListenerComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::KeyChangeListenerComponent>())->__ctor_KeyChangeTemplate(([&]() { auto __t2 = this; return ::System::Delegate<void()>::Method((intptr_t)1671, __t2, [__t2]() -> void { __t2->KeyChanged(); }); }()))));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent>())->__ctor_DrawTemplate_i_CPosition(([&]() { auto __t3 = this; return ::System::Delegate<void(::Microsoft::Xna::Framework::Graphics::SpriteBatch*)>::Method((intptr_t)1672, __t3, [__t3](::Microsoft::Xna::Framework::Graphics::SpriteBatch* __a0) -> void { __t3->Draw(__a0); }); }()), ::ProjectZ::InGame::Things::Values::LayerPlayer, this->EntityPosition)));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawShadowComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DrawShadowComponent>())->__ctor_DrawTemplate(([&]() { auto __t4 = this; return ::System::Delegate<void(::Microsoft::Xna::Framework::Graphics::SpriteBatch*)>::Method((intptr_t)1673, __t4, [__t4](::Microsoft::Xna::Framework::Graphics::SpriteBatch* __a0) -> void { __t4->DrawShadow(__a0); }); }()))));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjStoreItem::Interact() -> bool {
    if ((!this->_holding))
    {
        if ((static_cast<::System::Object*>(::ProjectZ::InGame::Map::MapManager::ObjLink->StoreItem) != static_cast<::System::Object*>(nullptr)))
        {
            return false;
        }
        ::ProjectZ::Game1::GameManager->SaveManager->SetString(__S(74), this->_itemName);
        ::ProjectZ::Game1::GameManager->SaveManager->SetString(__S(75), ::System::Prim<int32_t>::ToString(this->_itemPrice));
        ::ProjectZ::Game1::GameManager->SaveManager->SetString(__S(76), ::System::Prim<int32_t>::ToString(this->_itemCount));
        ::ProjectZ::InGame::Map::MapManager::ObjLink->StartHoldingItem(this->_item);
    }
    else
    {
        ::ProjectZ::InGame::Map::MapManager::ObjLink->StopHoldingItem();
    }
    ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(39), true, 1.0f, 0.0f, false, 0.0f);
    (this->_holding = (!this->_holding));
    return true;
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjStoreItem::KeyChanged() -> void {
    if ((!this->_holding))
    {
        return;
    }
    ::System::String* value = ::ProjectZ::Game1::GameManager->SaveManager->GetString_s(__S(1645));
    ::System::String* result = ::ProjectZ::Game1::GameManager->SaveManager->GetString_s(__S(1646));
    if (::System::String::op_Equality(value, __S(7)))
    {
        (this->_holding = false);
        ::ProjectZ::InGame::Map::MapManager::ObjLink->StopHoldingItem();
        if ((!::System::String::op_Equality(result, static_cast<::System::String*>(nullptr)) && ::System::String::op_Equality(result, __S(7))))
        {
            this->Map->Objects->DeleteObjects->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
        }
    }
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjStoreItem::Draw(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch) -> void {
    if (this->_holding)
    {
        return;
    }
    int32_t priceLength = ::System::Prim<int32_t>::ToString(this->_itemPrice)->get_Length();
    int32_t textWidth = (((::ProjectZ::InGame::Graphics::ItemDrawHelper::LetterWidth * priceLength) + priceLength) - 1);
    ::ProjectZ::InGame::Graphics::ItemDrawHelper::DrawNumber(spriteBatch, static_cast<int32_t>(((this->EntityPosition->get_X() + 16.0f) - (static_cast<float>(textWidth) / 2.0f))), static_cast<int32_t>(((this->EntityPosition->get_Y() + 12.0f) - static_cast<float>(::ProjectZ::InGame::Graphics::ItemDrawHelper::LetterHeight))), this->_itemPrice, priceLength, 1, ::Microsoft::Xna::Framework::Color::get_Black());
    if ((this->_itemCount > 1))
    {
        ::ProjectZ::InGame::Graphics::DrawHelper::DrawString_SpriteBatch_s_Vector2_Color(spriteBatch, __S(1359), ::Microsoft::Xna::Framework::Vector2(static_cast<float>(static_cast<int32_t>(((this->_itemPosition).X + static_cast<float>((this->_sourceRectangle).Width)))), static_cast<float>(static_cast<int32_t>(((this->EntityPosition->get_Y() + 24.0f) - static_cast<float>(::ProjectZ::InGame::Graphics::ItemDrawHelper::LetterHeight))))), ::Microsoft::Xna::Framework::Color::get_Black());
        int32_t countLength = ::System::Prim<int32_t>::ToString(this->_itemCount)->get_Length();
        ::ProjectZ::InGame::Graphics::ItemDrawHelper::DrawNumber(spriteBatch, static_cast<int32_t>((((this->_itemPosition).X + static_cast<float>((this->_sourceRectangle).Width)) + 7.0f)), static_cast<int32_t>(((this->EntityPosition->get_Y() + 25.0f) - static_cast<float>(::ProjectZ::InGame::Graphics::ItemDrawHelper::LetterHeight))), this->_itemCount, countLength, 1, ::Microsoft::Xna::Framework::Color::get_Black());
    }
    ::ProjectZ::InGame::Graphics::ItemDrawHelper::DrawItem(spriteBatch, this->_item, this->_itemPosition, ::Microsoft::Xna::Framework::Color::get_White(), 1, true);
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjStoreItem::DrawShadow(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch) -> void {
    if (this->_holding)
    {
        return;
    }
    ::ProjectZ::InGame::Things::GameItem* baseItem = ((this->_item->SourceRectangle).HasValue ? this->_item : ::ProjectZ::Game1::GameManager->ItemManager->get_Item(this->_item->Name));
    ::Microsoft::Xna::Framework::Rectangle sourceRectangle = (baseItem->SourceRectangle).get_Value();
    ::ProjectZ::InGame::Graphics::DrawHelper::DrawShadow(::ProjectZ::InGame::Graphics::Resources::get_SprItem(), this->_itemPosition, sourceRectangle, static_cast<float>((sourceRectangle).Width), static_cast<float>((sourceRectangle).Height), false, this->Map->ShadowHeight, this->Map->ShadowRotation, ::Microsoft::Xna::Framework::Color::get_White());
}

// ---- InterfaceElement.cs
auto ::ProjectZ::InGame::Interface::InterfaceElement::Select(::ProjectZ::InGame::Interface::InterfaceElement_Directions direction, bool animate) -> void {
    (this->Selected = true);
    (this->SelectionState = static_cast<float>((animate ? 0 : 1)));
    (this->_selectionCounter = (animate ? this->_selectAnimationTime : 0.0f));
}

auto ::ProjectZ::InGame::Interface::InterfaceElement::Deselect(bool animate) -> void {
    (this->Selected = false);
    if (((this->_selectionCounter != this->_selectAnimationTime) && animate))
    {
        (this->SelectionState = 1.0f);
        (this->_selectionCounter = this->_deselectionTime);
    }
    else
    {
        (this->SelectionState = 0.0f);
        (this->_selectionCounter = 0.0f);
    }
}

auto ::ProjectZ::InGame::Interface::InterfaceElement::PressedButton(::ProjectZ::InGame::Controls::CButtons pressedButton) -> ::ProjectZ::InGame::Interface::InterfaceElement_InputEventReturn {
    return ::ProjectZ::InGame::Interface::InterfaceElement_InputEventReturn::Nothing;
}

auto ::ProjectZ::InGame::Interface::InterfaceElement::CalculatePosition() -> void {
}

auto ::ProjectZ::InGame::Interface::InterfaceElement::Update() -> void {
    if ((this->_selectionCounter > 0.0f))
    {
        (this->_selectionCounter -= ::ProjectZ::Game1::DeltaTime);
        (this->SelectionState = (this->Selected ? (1.0f - (this->_selectionCounter / this->_selectAnimationTime)) : (this->_selectionCounter / this->_deselectionTime)));
    }
    else
    {
        (this->SelectionState = static_cast<float>((this->Selected ? 1 : 0)));
    }
}

auto ::ProjectZ::InGame::Interface::InterfaceElement::Draw(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch, ::Microsoft::Xna::Framework::Vector2 drawPosition, float scale, float transparency) -> void {
    ::Microsoft::Xna::Framework::Color color = (::Microsoft::Xna::Framework::Color::Lerp(this->Color, this->SelectionColor, this->SelectionState) * transparency);
    if ((color != ::Microsoft::Xna::Framework::Color::get_Transparent()))
    {
        spriteBatch->End();
        spriteBatch->Begin(static_cast<::Microsoft::Xna::Framework::Graphics::SpriteSortMode>(1), static_cast<::Microsoft::Xna::Framework::Graphics::BlendState*>(nullptr), static_cast<::Microsoft::Xna::Framework::Graphics::SamplerState*>(nullptr), static_cast<::Microsoft::Xna::Framework::Graphics::DepthStencilState*>(nullptr), ::ProjectZ::InGame::Interface::InterfaceElement::ActiveRasterizer, ::ProjectZ::InGame::Graphics::Resources::RoundedCornerEffect, ::System::Nullable<::Microsoft::Xna::Framework::Matrix>((::Microsoft::Xna::Framework::Matrix)(::ProjectZ::Game1::get_GetMatrix())));
        ::ProjectZ::InGame::Graphics::Resources::RoundedCornerEffect->get_Parameters()->get_Item(__S(14))->SetValue(this->CornerRadius);
        ::ProjectZ::InGame::Graphics::Resources::RoundedCornerEffect->get_Parameters()->get_Item(__S(11))->SetValue((this->Size).X);
        ::ProjectZ::InGame::Graphics::Resources::RoundedCornerEffect->get_Parameters()->get_Item(__S(12))->SetValue((this->Size).Y);
        ::ProjectZ::InGame::Graphics::Resources::RoundedCornerEffect->get_Parameters()->get_Item(__S(13))->SetValue(::ProjectZ::Game1::UiPageManager->get_MenuScale());
        spriteBatch->Draw(::ProjectZ::InGame::Graphics::Resources::SprWhite, ::Microsoft::Xna::Framework::Rectangle((static_cast<int32_t>((drawPosition).X) + static_cast<int32_t>(((-this->SelectionState) * scale))), (static_cast<int32_t>((drawPosition).Y) + static_cast<int32_t>(((-this->SelectionState) * scale))), (static_cast<int32_t>((static_cast<float>((this->Size).X) * scale)) + static_cast<int32_t>(((this->SelectionState * 2.0f) * scale))), (static_cast<int32_t>((static_cast<float>((this->Size).Y) * scale)) + static_cast<int32_t>(((this->SelectionState * 2.0f) * scale)))), color);
        spriteBatch->End();
        spriteBatch->Begin(static_cast<::Microsoft::Xna::Framework::Graphics::SpriteSortMode>(0), static_cast<::Microsoft::Xna::Framework::Graphics::BlendState*>(nullptr), ::Microsoft::Xna::Framework::Graphics::SamplerState::PointWrap, static_cast<::Microsoft::Xna::Framework::Graphics::DepthStencilState*>(nullptr), ::ProjectZ::InGame::Interface::InterfaceElement::ActiveRasterizer, static_cast<::Microsoft::Xna::Framework::Graphics::Effect*>(nullptr), ::System::Nullable<::Microsoft::Xna::Framework::Matrix>((::Microsoft::Xna::Framework::Matrix)(::ProjectZ::Game1::get_GetMatrix())));
    }
    if (::ProjectZ::Game1::DebugMode)
    {
        spriteBatch->Draw(::ProjectZ::InGame::Graphics::Resources::SprWhite, ::Microsoft::Xna::Framework::Rectangle(static_cast<int32_t>((drawPosition).X), static_cast<int32_t>((drawPosition).Y), static_cast<int32_t>((static_cast<float>((this->Size).X) * scale)), static_cast<int32_t>((static_cast<float>((this->Size).Y) * scale))), ((::Microsoft::Xna::Framework::Color::get_White() * 0.25f) * transparency));
    }
}

auto ::ProjectZ::InGame::Interface::InterfaceElement::get_Visible() -> bool {
    return this->_visible;
}

void ::ProjectZ::InGame::Interface::InterfaceElement::set_Visible(bool value) {
    (this->_visible = value);
}

auto ::ProjectZ::InGame::Interface::InterfaceElement::get_Hidden() -> bool {
    return this->_hidden;
}

void ::ProjectZ::InGame::Interface::InterfaceElement::set_Hidden(bool value) {
    (this->ChangeUp = true);
    (this->_hidden = value);
}

// ---- MapManager.cs
auto ::ProjectZ::InGame::Map::MapManager::__ctor() -> ::ProjectZ::InGame::Map::MapManager* {
    (this->CurrentMap = (::System::gc_alloc<::ProjectZ::InGame::Map::Map>())->__ctor());
    (this->NextMap = (::System::gc_alloc<::ProjectZ::InGame::Map::Map>())->__ctor());
    (::ProjectZ::InGame::Map::MapManager::Camera = (::System::gc_alloc<::ProjectZ::InGame::Map::Camera>())->__ctor());
    ::ProjectZ::InGame::Map::MapManager::Camera->LoadLAHDModFile();
    (::ProjectZ::InGame::Map::MapManager::LightBlendState = ([&]() -> ::Microsoft::Xna::Framework::Graphics::BlendState* { auto __t1 = ::System::gc_new<::Microsoft::Xna::Framework::Graphics::BlendState>(); __t1->set_ColorBlendFunction(static_cast<::Microsoft::Xna::Framework::Graphics::BlendFunction>(0)); __t1->set_ColorSourceBlend(static_cast<::Microsoft::Xna::Framework::Graphics::Blend>(0)); __t1->set_ColorDestinationBlend(static_cast<::Microsoft::Xna::Framework::Graphics::Blend>(5)); __t1->set_AlphaBlendFunction((::ProjectZ::Game1::get_GraphicsCapabilities()->get_SupportsBlendFunctionMax() ? static_cast<::Microsoft::Xna::Framework::Graphics::BlendFunction>(4) : static_cast<::Microsoft::Xna::Framework::Graphics::BlendFunction>(0))); __t1->set_AlphaSourceBlend(static_cast<::Microsoft::Xna::Framework::Graphics::Blend>(0)); __t1->set_AlphaDestinationBlend(static_cast<::Microsoft::Xna::Framework::Graphics::Blend>(0)); return __t1; }()));
    return this;
}

auto ::ProjectZ::InGame::Map::MapManager::Load() -> void {
    (::ProjectZ::InGame::Map::MapManager::ObjLink = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::ObjLink>())->__ctor());
}

auto ::ProjectZ::InGame::Map::MapManager::Update(bool frozen) -> void {
    this->CurrentMap->Objects->Update(frozen);
    this->CurrentMap->UpdateMapUpdateState();
    this->UpdateCamera();
}

auto ::ProjectZ::InGame::Map::MapManager::UpdateAnimation() -> void {
    this->CurrentMap->Objects->UpdateAnimations();
}

auto ::ProjectZ::InGame::Map::MapManager::GetCameraTarget() -> ::Microsoft::Xna::Framework::Vector2 {
    if ((this->CurrentMap->CameraTarget).HasValue)
    {
        return ((this->CurrentMap->CameraTarget).get_Value() * ::ProjectZ::InGame::Map::MapManager::Camera->Scale);
    }
    return ::ProjectZ::InGame::Map::MapManager::GetCameraTargetLink();
}

auto ::ProjectZ::InGame::Map::MapManager::GetCameraTargetLink() -> ::Microsoft::Xna::Framework::Vector2 {
    return ((::Microsoft::Xna::Framework::Vector2(::ProjectZ::InGame::Map::MapManager::ObjLink->get_PosX(), (::ProjectZ::InGame::Map::MapManager::ObjLink->get_PosY() - 4.0f)) + ::ProjectZ::InGame::Map::MapManager::CameraOffset) * ::ProjectZ::InGame::Map::MapManager::Camera->Scale);
}

auto ::ProjectZ::InGame::Map::MapManager::UpdateCamera() -> void {
    this->UpdateOffsetCoords();
    if ((this->UpdateCameraX || this->UpdateCameraY))
    {
        ::ProjectZ::InGame::Map::MapManager::Camera->Center(this->GetCameraTarget(), this->UpdateCameraX, this->UpdateCameraY);
    }
    ::ProjectZ::InGame::Map::MapManager::ObjLink->UpdateFieldScrollPush();
    (this->UpdateCameraX = true);
    (this->UpdateCameraY = true);
    if (::ProjectZ::InGame::Controls::ControlHandler::ButtonPressed(::ProjectZ::InGame::Controls::CButtons::RS, false))
    {
        ::ProjectZ::InGame::Map::MapManager::ResetOffset();
    }
}

auto ::ProjectZ::InGame::Map::MapManager::UpdateCameraOnly() -> void {
    if ((this->UpdateCameraX || this->UpdateCameraY))
    {
        ::ProjectZ::InGame::Map::MapManager::Camera->Center(this->GetCameraTarget(), this->UpdateCameraX, this->UpdateCameraY);
    }
    (this->UpdateCameraX = true);
    (this->UpdateCameraY = true);
}

auto ::ProjectZ::InGame::Map::MapManager::UpdateOffsetCoords() -> void {
    if ((::ProjectZ::InGame::Things::GameSettings::CameraLock || ::ProjectZ::InGame::Map::Camera::get_ClassicMode()))
    {
        (::ProjectZ::InGame::Map::MapManager::CameraOffset = ::Microsoft::Xna::Framework::Vector2::get_Zero());
        return;
    }
    ::Microsoft::Xna::Framework::Vector2 direction = ::ProjectZ::InGame::Controls::ControlHandler::GetCameraVector2();
    float cameraSpeed = 0.6f;
    (::ProjectZ::InGame::Map::MapManager::CameraOffset += ((direction * cameraSpeed) * ::ProjectZ::Game1::DeltaTime));
}

auto ::ProjectZ::InGame::Map::MapManager::ResetOffset() -> void {
    (::ProjectZ::InGame::Map::MapManager::CameraOffset = ::Microsoft::Xna::Framework::Vector2::get_Zero());
}

auto ::ProjectZ::InGame::Map::MapManager::Draw(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch) -> void {
    PROFZ(6);
    this->CurrentMap->Objects->UpdateViewPort();
    { PROFZ(16); this->CurrentMap->Objects->DrawBottom(spriteBatch); }
    { PROFZ(7); this->CurrentMap->TileMap->Draw(spriteBatch); }
    { PROFZ(17); this->CurrentMap->Objects->DrawMiddle(spriteBatch); }
    { PROFZ(8); this->DrawBlur(spriteBatch, ::ProjectZ::Game1::GameManager->TempRT2, ::ProjectZ::Game1::GameManager->TempRT0, ::ProjectZ::Game1::GameManager->TempRT1); }
    { PROFZ(18); this->CurrentMap->Objects->Draw(spriteBatch); }
    spriteBatch->End();
}

auto ::ProjectZ::InGame::Map::MapManager::DrawBegin(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch, ::Microsoft::Xna::Framework::Graphics::Effect* spriteEffect) -> void {
    if ((!::ProjectZ::Game1::GameManager->UseShockEffect))
    {
        spriteBatch->Begin(static_cast<::Microsoft::Xna::Framework::Graphics::SpriteSortMode>(0), static_cast<::Microsoft::Xna::Framework::Graphics::BlendState*>(nullptr), ::Microsoft::Xna::Framework::Graphics::SamplerState::PointWrap, static_cast<::Microsoft::Xna::Framework::Graphics::DepthStencilState*>(nullptr), static_cast<::Microsoft::Xna::Framework::Graphics::RasterizerState*>(nullptr), spriteEffect, ::System::Nullable<::Microsoft::Xna::Framework::Matrix>((::Microsoft::Xna::Framework::Matrix)(this->blurMatrix)));
    }
    else
    {
        ::ProjectZ::InGame::Map::ObjectManager::SpriteBatchBegin(spriteBatch, static_cast<::ProjectZ::InGame::Graphics::SpriteShader*>(nullptr));
    }
}

auto ::ProjectZ::InGame::Map::MapManager::DrawBlur(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch, ::Microsoft::Xna::Framework::Graphics::RenderTarget2D* blurRT0, ::Microsoft::Xna::Framework::Graphics::RenderTarget2D* blurRT1, ::Microsoft::Xna::Framework::Graphics::RenderTarget2D* blurRT2) -> void {
    if ((((static_cast<::System::Object*>(blurRT0) == static_cast<::System::Object*>(nullptr)) || (static_cast<::System::Object*>(blurRT1) == static_cast<::System::Object*>(nullptr))) || (static_cast<::System::Object*>(blurRT2) == static_cast<::System::Object*>(nullptr))))
    {
        return;
    }
    if (((((((blurRT0->get_Width() <= 0) || (blurRT0->get_Height() <= 0)) || (blurRT1->get_Width() <= 0)) || (blurRT1->get_Height() <= 0)) || (blurRT2->get_Width() <= 0)) || (blurRT2->get_Height() <= 0)))
    {
        return;
    }
#ifdef __3DS__
    // 3DS: the blur shaders are not implemented, so the three blur targets only produced a
    // half resolution copy of this layer. Draw it straight on the active target with the
    // camera transform (same as the shock effect path below): no target switches or clears.
    if ((!::ProjectZ::Game1::GameManager->UseShockEffect))
    {
        ::ProjectZ::InGame::Map::ObjectManager::SpriteBatchBegin(spriteBatch, static_cast<::ProjectZ::InGame::Graphics::SpriteShader*>(nullptr));
        this->CurrentMap->Objects->DrawBlur(spriteBatch);
        this->CurrentMap->TileMap->DrawBlurLayer(spriteBatch);
        spriteBatch->End();
        return;
    }
#endif
    {
        try
        {
            ::Microsoft::Xna::Framework::Vector2 matrixPosition = ::Microsoft::Xna::Framework::Vector2::get_Zero();
            if ((!::ProjectZ::Game1::GameManager->UseShockEffect))
            {
                ::ProjectZ::Game1::Graphics->get_GraphicsDevice()->SetRenderTarget(blurRT0);
                ::ProjectZ::Game1::Graphics->get_GraphicsDevice()->Clear(::Microsoft::Xna::Framework::Color::get_Transparent());
                ::Microsoft::Xna::Framework::Vector2 cameraPosition = ::Microsoft::Xna::Framework::Vector2((::ProjectZ::InGame::Map::MapManager::Camera->get_RoundX() / ::ProjectZ::InGame::Map::MapManager::Camera->Scale), (::ProjectZ::InGame::Map::MapManager::Camera->get_RoundY() / ::ProjectZ::InGame::Map::MapManager::Camera->Scale));
                (matrixPosition = ::Microsoft::Xna::Framework::Vector2(static_cast<float>((static_cast<int32_t>((cameraPosition).X) - 1)), static_cast<float>((static_cast<int32_t>((cameraPosition).Y) - 1))));
                float translateX = (-(matrixPosition).X);
                float translateY = (-(matrixPosition).Y);
                if ((::System::Prim<float>::IsNaN(translateX) || ::System::Prim<float>::IsNaN(translateY)))
                {
                    (translateX = 0.0f);
                    (translateY = 0.0f);
                }
                (this->blurMatrix = (((::Microsoft::Xna::Framework::Matrix::CreateScale(1.0f) * ::Microsoft::Xna::Framework::Matrix::CreateTranslation(::Microsoft::Xna::Framework::Vector3(translateX, translateY, 0.0f))) * ::Microsoft::Xna::Framework::Matrix::CreateTranslation(::Microsoft::Xna::Framework::Vector3(static_cast<float>(static_cast<int32_t>((static_cast<float>(::ProjectZ::Game1::GameManager->get_SideBlurRenderTargetWidth()) * 0.5f))), static_cast<float>(static_cast<int32_t>((static_cast<float>(::ProjectZ::Game1::GameManager->get_SideBlurRenderTargetHeight()) * 0.5f))), 0.0f))) * ::Microsoft::Xna::Framework::Matrix::CreateScale(::Microsoft::Xna::Framework::Vector3((static_cast<float>(blurRT0->get_Width()) / static_cast<float>(::ProjectZ::Game1::GameManager->get_SideBlurRenderTargetWidth())), (static_cast<float>(blurRT0->get_Height()) / static_cast<float>(::ProjectZ::Game1::GameManager->get_SideBlurRenderTargetHeight())), 1.0f))));
            }
            this->DrawBegin(spriteBatch, static_cast<::Microsoft::Xna::Framework::Graphics::Effect*>(nullptr));
            this->CurrentMap->Objects->DrawBlur(spriteBatch);
            this->CurrentMap->TileMap->DrawBlurLayer(spriteBatch);
            spriteBatch->End();
            if (::ProjectZ::Game1::GameManager->UseShockEffect)
            {
                return;
            }
            if (((((((static_cast<::System::Object*>(blurRT1) == static_cast<::System::Object*>(nullptr)) || (static_cast<::System::Object*>(blurRT2) == static_cast<::System::Object*>(nullptr))) || (blurRT1->get_Width() <= 0)) || (blurRT1->get_Height() <= 0)) || (blurRT2->get_Width() <= 0)) || (blurRT2->get_Height() <= 0)))
            {
                return;
            }
            ::ProjectZ::InGame::Graphics::Resources::BBlurEffectH->get_Parameters()->get_Item(__S(417))->SetValue((1.0f / static_cast<float>(blurRT1->get_Width())));
            ::ProjectZ::InGame::Graphics::Resources::BBlurEffectV->get_Parameters()->get_Item(__S(418))->SetValue((1.0f / static_cast<float>(blurRT1->get_Height())));
            ::ProjectZ::Game1::Graphics->get_GraphicsDevice()->SetRenderTarget(blurRT1);
            ::ProjectZ::Game1::Graphics->get_GraphicsDevice()->Clear(::Microsoft::Xna::Framework::Color::get_Transparent());
            float blurX = (((-::System::fmod_((matrixPosition).X, 2.0f)) / 2.0f) + (static_cast<float>((blurRT1->get_Width() % 2)) * 0.5f));
            float blurY = (((-::System::fmod_((matrixPosition).Y, 2.0f)) / 2.0f) + (static_cast<float>((blurRT1->get_Height() % 2)) * 0.5f));
            spriteBatch->Begin(static_cast<::Microsoft::Xna::Framework::Graphics::SpriteSortMode>(1), static_cast<::Microsoft::Xna::Framework::Graphics::BlendState*>(nullptr), ::Microsoft::Xna::Framework::Graphics::SamplerState::AnisotropicClamp, static_cast<::Microsoft::Xna::Framework::Graphics::DepthStencilState*>(nullptr), static_cast<::Microsoft::Xna::Framework::Graphics::RasterizerState*>(nullptr), ::ProjectZ::InGame::Graphics::Resources::BBlurEffectV, ::System::Nullable<::Microsoft::Xna::Framework::Matrix>{});
            spriteBatch->Draw(static_cast<::Microsoft::Xna::Framework::Graphics::Texture2D*>(blurRT0), ::Microsoft::Xna::Framework::Vector2(blurX, blurY), ::System::Nullable<::Microsoft::Xna::Framework::Rectangle>((::Microsoft::Xna::Framework::Rectangle)(::Microsoft::Xna::Framework::Rectangle(0, 0, blurRT0->get_Width(), blurRT0->get_Height()))), ::Microsoft::Xna::Framework::Color::get_White(), 0.0f, ::Microsoft::Xna::Framework::Vector2::get_Zero(), 0.5f, static_cast<::Microsoft::Xna::Framework::Graphics::SpriteEffects>(0), 0.0f);
            spriteBatch->End();
            ::ProjectZ::Game1::Graphics->get_GraphicsDevice()->SetRenderTarget(blurRT2);
            ::ProjectZ::Game1::Graphics->get_GraphicsDevice()->Clear(::Microsoft::Xna::Framework::Color::get_Transparent());
            spriteBatch->Begin(static_cast<::Microsoft::Xna::Framework::Graphics::SpriteSortMode>(1), static_cast<::Microsoft::Xna::Framework::Graphics::BlendState*>(nullptr), ::Microsoft::Xna::Framework::Graphics::SamplerState::AnisotropicClamp, static_cast<::Microsoft::Xna::Framework::Graphics::DepthStencilState*>(nullptr), static_cast<::Microsoft::Xna::Framework::Graphics::RasterizerState*>(nullptr), ::ProjectZ::InGame::Graphics::Resources::BBlurEffectH, ::System::Nullable<::Microsoft::Xna::Framework::Matrix>{});
            spriteBatch->Draw(static_cast<::Microsoft::Xna::Framework::Graphics::Texture2D*>(blurRT1), ::Microsoft::Xna::Framework::Vector2::get_Zero(), ::Microsoft::Xna::Framework::Color::get_White());
            spriteBatch->End();
            ::ProjectZ::Game1::GameManager->SetActiveRenderTarget();
            ::Microsoft::Xna::Framework::Matrix safeTransform = ::ProjectZ::InGame::Map::MapManager::Camera->get_TransformMatrix();
            if ((::System::Prim<float>::IsNaN((safeTransform).M11) || ::System::Prim<float>::IsNaN((safeTransform).M41)))
            {
                (safeTransform = ::Microsoft::Xna::Framework::Matrix::get_Identity());
            }
            spriteBatch->Begin(static_cast<::Microsoft::Xna::Framework::Graphics::SpriteSortMode>(0), static_cast<::Microsoft::Xna::Framework::Graphics::BlendState*>(nullptr), ::Microsoft::Xna::Framework::Graphics::SamplerState::AnisotropicClamp, static_cast<::Microsoft::Xna::Framework::Graphics::DepthStencilState*>(nullptr), static_cast<::Microsoft::Xna::Framework::Graphics::RasterizerState*>(nullptr), static_cast<::Microsoft::Xna::Framework::Graphics::Effect*>(nullptr), ::System::Nullable<::Microsoft::Xna::Framework::Matrix>((::Microsoft::Xna::Framework::Matrix)(safeTransform)));
            ::Microsoft::Xna::Framework::Vector2 scale = ::Microsoft::Xna::Framework::Vector2(((static_cast<float>(::ProjectZ::Game1::GameManager->get_BlurRenderTargetWidth()) / static_cast<float>(blurRT1->get_Width())) * 2.0f), ((static_cast<float>(::ProjectZ::Game1::GameManager->get_BlurRenderTargetHeight()) / static_cast<float>(blurRT1->get_Height())) * 2.0f));
            ::Microsoft::Xna::Framework::Vector2 drawPos = ::Microsoft::Xna::Framework::Vector2(((((matrixPosition).X + ::System::fmod_((matrixPosition).X, 2.0f)) - static_cast<float>(static_cast<int32_t>((static_cast<float>(::ProjectZ::Game1::GameManager->get_SideBlurRenderTargetWidth()) * 0.5f)))) - static_cast<float>((static_cast<int32_t>((static_cast<float>(::ProjectZ::Game1::RenderWidth) / (::ProjectZ::InGame::Map::MapManager::Camera->Scale * 2.0f))) % 2))), ((((matrixPosition).Y + ::System::fmod_((matrixPosition).Y, 2.0f)) - static_cast<float>(static_cast<int32_t>((static_cast<float>(::ProjectZ::Game1::GameManager->get_SideBlurRenderTargetHeight()) * 0.5f)))) - static_cast<float>((static_cast<int32_t>((static_cast<float>(::ProjectZ::Game1::RenderHeight) / (::ProjectZ::InGame::Map::MapManager::Camera->Scale * 2.0f))) % 2))));
            spriteBatch->Draw(static_cast<::Microsoft::Xna::Framework::Graphics::Texture2D*>(blurRT2), drawPos, ::System::Nullable<::Microsoft::Xna::Framework::Rectangle>((::Microsoft::Xna::Framework::Rectangle)(::Microsoft::Xna::Framework::Rectangle(0, 0, blurRT2->get_Width(), blurRT2->get_Height()))), ::Microsoft::Xna::Framework::Color::get_White(), 0.0f, ::Microsoft::Xna::Framework::Vector2::get_Zero(), scale, static_cast<::Microsoft::Xna::Framework::Graphics::SpriteEffects>(0), 0.0f);
            spriteBatch->End();
        }
        catch (::System::Exception* ex)
        {
            {
                ::System::Diagnostics::Debug::WriteLine(::System::String::Concat({__S(3118), ::System::ToStr(ex)}));
                {
                    try
                    {
                        ::ProjectZ::Game1::Graphics->get_GraphicsDevice()->SetRenderTarget(static_cast<::Microsoft::Xna::Framework::Graphics::RenderTarget2D*>(nullptr));
                    }
                    catch (...)
                    {
                        {
                        }
                    }
                }
            }
        }
    }
}

auto ::ProjectZ::InGame::Map::MapManager::DrawLight(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch) -> void {
    ::Microsoft::Xna::Framework::Color lighting = (::ProjectZ::InGame::Things::GameSettings::GlobalLights ? this->CurrentMap->LightColor : ::Microsoft::Xna::Framework::Color(255, 255, 255));
    ::ProjectZ::Game1::Graphics->get_GraphicsDevice()->Clear(lighting);
    ::Microsoft::Xna::Framework::Graphics::SamplerState* sampler = (::ProjectZ::Game1::get_GraphicsCapabilities()->get_UseAnisotropicFiltering() ? ::Microsoft::Xna::Framework::Graphics::SamplerState::AnisotropicClamp : ::Microsoft::Xna::Framework::Graphics::SamplerState::LinearClamp);
    spriteBatch->Begin(static_cast<::Microsoft::Xna::Framework::Graphics::SpriteSortMode>(0), ::ProjectZ::InGame::Map::MapManager::LightBlendState, sampler, static_cast<::Microsoft::Xna::Framework::Graphics::DepthStencilState*>(nullptr), static_cast<::Microsoft::Xna::Framework::Graphics::RasterizerState*>(nullptr), static_cast<::Microsoft::Xna::Framework::Graphics::Effect*>(nullptr), ::System::Nullable<::Microsoft::Xna::Framework::Matrix>((::Microsoft::Xna::Framework::Matrix)(::ProjectZ::InGame::Map::MapManager::Camera->get_TransformMatrix())));
    this->CurrentMap->Objects->DrawLight(spriteBatch);
    spriteBatch->End();
}

auto ::ProjectZ::InGame::Map::MapManager::ReloadMap() -> void {
    ::ProjectZ::InGame::Map::Map* tempTm = this->CurrentMap;
    (this->CurrentMap = this->NextMap);
    (this->NextMap = tempTm);
    this->NextMap->Objects->ReloadObjects();
    this->NextMap->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(::ProjectZ::InGame::Map::MapManager::ObjLink));
    ::ProjectZ::InGame::SaveLoad::SaveLoadMap::CreateEmptyHoleMap(this->NextMap->HoleMap, this->NextMap->get_MapWidth(), this->NextMap->get_MapHeight());
    ::ProjectZ::InGame::Map::MapManager::ObjLink->MapInit();
    (tempTm = this->CurrentMap);
    (this->CurrentMap = this->NextMap);
    (this->NextMap = tempTm);
    this->CurrentMap->Objects->TriggerKeyChange();
}

auto ::ProjectZ::InGame::Map::MapManager::FinishLoadingMap(::ProjectZ::InGame::Map::Map* map) -> void {
    ::ProjectZ::InGame::Map::MapManager::ObjLink->Map->Objects->RemoveObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(::ProjectZ::InGame::Map::MapManager::ObjLink));
    ::ProjectZ::InGame::Map::MapManager::ObjLink->FinishLoadingMap(map);
    map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(::ProjectZ::InGame::Map::MapManager::ObjLink));
    map->Objects->TriggerKeyChange();
}

// ---- TowerCollapseSequence.cs
auto ::ProjectZ::InGame::Overlay::Sequences::TowerCollapseSequence::OnStart() -> void {
    this->Sprites->Clear();
    this->SpriteDict->Clear();
    this->Sprites->Add(static_cast<::ProjectZ::InGame::Overlay::Sequences::SeqDrawable*>((::System::gc_alloc<::ProjectZ::InGame::Overlay::Sequences::SeqSprite>())->__ctor(__S(330), ::Microsoft::Xna::Framework::Vector2(0.0f, 0.0f), 0, false)));
    this->Sprites->Add(static_cast<::ProjectZ::InGame::Overlay::Sequences::SeqDrawable*>((::System::gc_alloc<::ProjectZ::InGame::Overlay::Sequences::SeqSprite>())->__ctor(__S(331), ::Microsoft::Xna::Framework::Vector2(48.0f, 96.0f), 1, false)));
    this->Sprites->Add(static_cast<::ProjectZ::InGame::Overlay::Sequences::SeqDrawable*>((this->_sprTower = (::System::gc_alloc<::ProjectZ::InGame::Overlay::Sequences::SeqSprite>())->__ctor(__S(332), ::Microsoft::Xna::Framework::Vector2(64.0f, 17.0f), 0, false))));
    (this->_usePixelGrid = true);
    (this->_sequenceCounter = 0.0);
    (this->_state = 0);
}

auto ::ProjectZ::InGame::Overlay::Sequences::TowerCollapseSequence::Update() -> void {
    this->::ProjectZ::InGame::Overlay::Sequences::GameSequence::Update();
    int32_t collapseTime = 800;
    int32_t shakeTime = 600;
    float shakePeriod = 4.5f;
    if (((this->_sequenceCounter > 250.0) && (this->_state == 0)))
    {
        if (::ProjectZ::InGame::Things::GameSettings::ScreenShake)
        {
            ::ProjectZ::Game1::GameManager->ShakeScreen(2300, 0.0f, 1.0f, 0.0f, shakePeriod, 1, 1);
        }
        (this->_state = 1);
    }
    else
    {
        if (((this->_sequenceCounter > 2500.0) && (this->_state == 1)))
        {
            ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(333), true, 1.0f, 0.0f, false, 0.0f);
            if (::ProjectZ::InGame::Things::GameSettings::ScreenShake)
            {
                ::ProjectZ::Game1::GameManager->ShakeScreen(shakeTime, 0.0f, 1.0f, 0.0f, shakePeriod, 1, 1);
            }
            this->Sprites->Add(static_cast<::ProjectZ::InGame::Overlay::Sequences::SeqDrawable*>((this->_aniDust = (::System::gc_alloc<::ProjectZ::InGame::Overlay::Sequences::SeqAnimation>())->__ctor(__S(334), __S(96), ::Microsoft::Xna::Framework::Vector2(56.0f, 88.0f), 1))));
            ((this->_sprTower->Position).Y += 8.0f);
            (this->_state = 2);
        }
        else
        {
            if (((this->_sequenceCounter > static_cast<double>((2500 + collapseTime))) && (this->_state == 2)))
            {
                ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(333), true, 1.0f, 0.0f, false, 0.0f);
                if (::ProjectZ::InGame::Things::GameSettings::ScreenShake)
                {
                    ::ProjectZ::Game1::GameManager->ShakeScreen(shakeTime, 0.0f, 1.0f, 0.0f, shakePeriod, 1, 1);
                }
                ((this->_sprTower->Position).Y += 8.0f);
                (this->_state = 3);
            }
            else
            {
                if (((this->_sequenceCounter > static_cast<double>((2500 + (collapseTime * 2)))) && (this->_state == 3)))
                {
                    ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(333), true, 1.0f, 0.0f, false, 0.0f);
                    if (::ProjectZ::InGame::Things::GameSettings::ScreenShake)
                    {
                        ::ProjectZ::Game1::GameManager->ShakeScreen(shakeTime, 0.0f, 1.0f, 0.0f, shakePeriod, 1, 1);
                    }
                    ((this->_sprTower->Position).Y += 8.0f);
                    (this->_state = 4);
                }
                else
                {
                    if (((this->_sequenceCounter > static_cast<double>((2500 + (collapseTime * 3)))) && (this->_state == 4)))
                    {
                        ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(333), true, 1.0f, 0.0f, false, 0.0f);
                        if (::ProjectZ::InGame::Things::GameSettings::ScreenShake)
                        {
                            ::ProjectZ::Game1::GameManager->ShakeScreen(shakeTime, 0.0f, 1.0f, 0.0f, shakePeriod, 1, 1);
                        }
                        ((this->_sprTower->Position).Y += 8.0f);
                        (this->_state = 5);
                    }
                    else
                    {
                        if (((this->_sequenceCounter > static_cast<double>(((2500 + (collapseTime * 3)) + 800))) && (this->_state == 5)))
                        {
                            this->Sprites->Remove(static_cast<::ProjectZ::InGame::Overlay::Sequences::SeqDrawable*>(this->_aniDust));
                            (this->_state = 6);
                        }
                        else
                        {
                            if (((this->_sequenceCounter > static_cast<double>(((2500 + (collapseTime * 4)) + 800))) && (this->_state == 6)))
                            {
                                ::ProjectZ::Game1::GameManager->InGameOverlay->CloseOverlay();
                            }
                        }
                    }
                }
            }
        }
    }
    ::ProjectZ::Game1::GameManager->UpdateShake();
}

// ---- MainMenuPage.cs
auto ::ProjectZ::InGame::Pages::MainMenuPage::__ctor(int32_t width, int32_t height) -> ::ProjectZ::InGame::Pages::MainMenuPage* {
    this->SaveEntries = ::System::Array<::ProjectZ::InGame::Interface::InterfaceListLayout*>::New(4);
    this->_playerSelectionState = ::System::Array<float>::New(4);
    this->_saveButtons = ::System::Array<::ProjectZ::InGame::Interface::InterfaceButton*>::New(4);
    this->_newGameIntent = ::System::gc_new<::System::Collections::Generic::Dictionary<::System::String*, ::System::Object*>>();
    this->_playerAnimation = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Animator>())->__ctor();
    this->_swordAnimation = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Animator>())->__ctor();
    this->_playerImage = ::System::Array<::InterfaceImagePlayer*>::New(4);
    this->_heartImage = ::System::Array<::System::Array<::ProjectZ::InGame::Interface::InterfaceElement*>*>::New(4);
    this->_rupeeImages = ::System::Array<::ProjectZ::InGame::Interface::InterfaceImage*>::New(4);
    this->_clockImages = ::System::Array<::ProjectZ::InGame::Interface::InterfaceImage*>::New(4);
    this->_deathImages = ::System::Array<::ProjectZ::InGame::Interface::InterfaceImage*>::New(4);
    this->_shellImages = ::System::Array<::ProjectZ::InGame::Interface::InterfaceImage*>::New(4);
    this->_deathLabels = ::System::Array<::ProjectZ::InGame::Interface::InterfaceLabel*>::New(4);
    this->_saveShells = ::System::Array<::ProjectZ::InGame::Interface::InterfaceLabel*>::New(4);
    this->_instrumentSprites = ::System::Array<::ProjectZ::InGame::Graphics::DictAtlasEntry*>::New(8);
    this->_instrumentImages = ::System::Array<::System::Array<::ProjectZ::InGame::Interface::InterfaceElement*>*>::New(4);
    this->_saveButtonLayouts = ::System::Array<::ProjectZ::InGame::Interface::InterfaceGravityLayout*>::New(4);
    this->_saveNames = ::System::Array<::ProjectZ::InGame::Interface::InterfaceLabel*>::New(4);
    this->_saveRupees = ::System::Array<::ProjectZ::InGame::Interface::InterfaceLabel*>::New(4);
    this->_savePlaytime = ::System::Array<::ProjectZ::InGame::Interface::InterfaceLabel*>::New(4);
    this->_deleteCopyLayouts = ::System::Array<::ProjectZ::InGame::Interface::InterfaceListLayout*>::New(4);
    this->cloakColors = ::System::Array<::System::String*>::New(4);
    this->::ProjectZ::InGame::Interface::InterfacePage::__ctor();
    int32_t smallButtonWidth = 100;
    int32_t smallButtonMargin = 2;
    ::Microsoft::Xna::Framework::Point saveButtonRec = ::Microsoft::Xna::Framework::Point(204, 32);
    int32_t sideSize = 70;
    (this->_heartSprite = ::ProjectZ::InGame::Graphics::Resources::GetSprite(__S(3153)));
    (this->_rupeeSprite = ::ProjectZ::InGame::Graphics::Resources::GetSprite(__S(2924)));
    (this->_clockSprite = ::ProjectZ::InGame::Graphics::Resources::GetSprite(__S(3154)));
    (this->_deathSprite = ::ProjectZ::InGame::Graphics::Resources::GetSprite(__S(3155)));
    (this->_shellSprite = ::ProjectZ::InGame::Graphics::Resources::GetSprite(__S(3156)));
    {
        int32_t i = 0;
        for (; (i < 8); (i++))
        {
            (this->_instrumentSprites->at(i) = ::ProjectZ::InGame::Graphics::Resources::GetSprite(::System::String::Concat({__S(113), ::System::ToStr(i)})));
        }
    }
    (this->_playerAnimation = ::ProjectZ::InGame::SaveLoad::AnimatorSaveLoad::LoadAnimator(__S(3157), false));
    this->_playerAnimation->Play_s(__S(939));
    (this->_swordAnimation = ::ProjectZ::InGame::SaveLoad::AnimatorSaveLoad::LoadAnimator(__S(3157), false));
    this->_swordAnimation->Play_s(__S(3158));
    (this->_newGameButtonLayout = ([&]() -> ::ProjectZ::InGame::Interface::InterfaceListLayout* { auto __t1 = (::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceListLayout>())->__ctor(); (__t1->Size = saveButtonRec); return __t1; }()));
    this->_newGameButtonLayout->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>((::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceLabel>())->__ctor_s(__S(3159))));
    (this->_saveFileList = ([&]() -> ::ProjectZ::InGame::Interface::InterfaceListLayout* { auto __t2 = (::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceListLayout>())->__ctor(); (__t2->Size = ::Microsoft::Xna::Framework::Point(width, (static_cast<int32_t>((static_cast<double>(height) * ::ProjectZ::InGame::Things::Values::MenuContentSize)) - 12))); (__t2->Selectable = true); return __t2; }()));
    {
        int32_t i = 0;
        for (; (i < 4); (i++))
        {
            (this->_saveButtonLayouts->at(i) = ([&]() -> ::ProjectZ::InGame::Interface::InterfaceGravityLayout* { auto __t3 = (::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceGravityLayout>())->__ctor(); (__t3->Size = ::Microsoft::Xna::Framework::Point((saveButtonRec).X, (saveButtonRec).Y)); return __t3; }()));
            int32_t numberWidth = 12;
            int32_t heartsWidth = 60;
            int32_t middleWidth = 64;
            int32_t instrumentsWidth = 64;
            ::ProjectZ::InGame::Interface::InterfaceLabel* saveSlotNumber = ([&]() -> ::ProjectZ::InGame::Interface::InterfaceLabel* { auto __t4 = (::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceLabel>())->__ctor_s_Point_Point(static_cast<::System::String*>(nullptr), ::Microsoft::Xna::Framework::Point(numberWidth, 28), ::Microsoft::Xna::Framework::Point::get_Zero()); (__t4->Gravity = ::ProjectZ::InGame::Interface::InterfaceElement_Gravities::Left); return __t4; }());
            saveSlotNumber->SetText(::System::Prim<int32_t>::ToString((i + 1)));
            this->_saveButtonLayouts->at(i)->AddElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(saveSlotNumber));
            ::ProjectZ::InGame::Interface::InterfaceListLayout* saveInfoLayout = ([&]() -> ::ProjectZ::InGame::Interface::InterfaceListLayout* { auto __t5 = (::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceListLayout>())->__ctor(); (__t5->HorizontalMode = true); (__t5->Size = ::Microsoft::Xna::Framework::Point(((saveButtonRec).X - numberWidth), (saveButtonRec).Y)); (__t5->Gravity = ::ProjectZ::InGame::Interface::InterfaceElement_Gravities::Right); return __t5; }());
            {
                ::ProjectZ::InGame::Interface::InterfaceListLayout* hearts = ([&]() -> ::ProjectZ::InGame::Interface::InterfaceListLayout* { auto __t6 = (::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceListLayout>())->__ctor(); (__t6->Size = ::Microsoft::Xna::Framework::Point(heartsWidth, 40)); return __t6; }());
                ::ProjectZ::InGame::Interface::InterfaceListLayout* rowOne = ([&]() -> ::ProjectZ::InGame::Interface::InterfaceListLayout* { auto __t7 = (::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceListLayout>())->__ctor(); (__t7->Size = ::Microsoft::Xna::Framework::Point((heartsWidth - 4), 7)); (__t7->Margin = ::Microsoft::Xna::Framework::Point(2, 1)); (__t7->HorizontalMode = true); (__t7->ContentAlignment = ::ProjectZ::InGame::Interface::InterfaceElement_Gravities::Left); return __t7; }());
                ::ProjectZ::InGame::Interface::InterfaceListLayout* rowTwo = ([&]() -> ::ProjectZ::InGame::Interface::InterfaceListLayout* { auto __t8 = (::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceListLayout>())->__ctor(); (__t8->Size = ::Microsoft::Xna::Framework::Point((heartsWidth - 4), 7)); (__t8->Margin = ::Microsoft::Xna::Framework::Point(2, 1)); (__t8->HorizontalMode = true); (__t8->ContentAlignment = ::ProjectZ::InGame::Interface::InterfaceElement_Gravities::Left); return __t8; }());
                (this->_heartImage->at(i) = ::System::Array<::ProjectZ::InGame::Interface::InterfaceElement*>::New(14));
                {
                    int32_t j = 0;
                    for (; (j < 7); (j++))
                    {
                        int32_t k = (j + 7);
                        (this->_heartImage->at(i)->at(j) = rowOne->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(([&]() -> ::ProjectZ::InGame::Interface::InterfaceImage* { auto __t9 = (::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceImage>())->__ctor_Texture2D_Rectangle_Point_Point(::ProjectZ::InGame::Graphics::Resources::get_SprItem(), this->_heartSprite->ScaledRectangle, ::Microsoft::Xna::Framework::Point::get_Zero(), ::Microsoft::Xna::Framework::Point(1, 1)); (__t9->Gravity = ::ProjectZ::InGame::Interface::InterfaceElement_Gravities::Left); return __t9; }()))));
                        (this->_heartImage->at(i)->at(k) = rowTwo->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(([&]() -> ::ProjectZ::InGame::Interface::InterfaceImage* { auto __t10 = (::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceImage>())->__ctor_Texture2D_Rectangle_Point_Point(::ProjectZ::InGame::Graphics::Resources::get_SprItem(), this->_heartSprite->ScaledRectangle, ::Microsoft::Xna::Framework::Point::get_Zero(), ::Microsoft::Xna::Framework::Point(1, 1)); (__t10->Gravity = ::ProjectZ::InGame::Interface::InterfaceElement_Gravities::Left); return __t10; }()))));
                    }
                }
                hearts->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(rowOne));
                hearts->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(rowTwo));
                hearts->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(([&]() -> ::ProjectZ::InGame::Interface::InterfaceListLayout* { auto __t11 = (::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceListLayout>())->__ctor(); (__t11->Size = ::Microsoft::Xna::Framework::Point(1, 1)); return __t11; }())));
                ::ProjectZ::InGame::Interface::InterfaceListLayout* deathRow = ([&]() -> ::ProjectZ::InGame::Interface::InterfaceListLayout* { auto __t12 = (::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceListLayout>())->__ctor(); (__t12->HorizontalMode = true); (__t12->Size = ::Microsoft::Xna::Framework::Point(((heartsWidth / 2) - 2), 10)); (__t12->Margin = ::Microsoft::Xna::Framework::Point(3, 5)); (__t12->ContentAlignment = ::ProjectZ::InGame::Interface::InterfaceElement_Gravities::Left); return __t12; }());
                (this->_deathImages->at(i) = ([&]() -> ::ProjectZ::InGame::Interface::InterfaceImage* { auto __t13 = (::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceImage>())->__ctor_Texture2D_Rectangle_Point_Point(this->_deathSprite->Texture, this->_deathSprite->SourceRectangle, ::Microsoft::Xna::Framework::Point::get_Zero(), ::Microsoft::Xna::Framework::Point(1, 1)); (__t13->Margin = ::Microsoft::Xna::Framework::Point(0, 1)); return __t13; }()));
                (this->_deathLabels->at(i) = ([&]() -> ::ProjectZ::InGame::Interface::InterfaceLabel* { auto __t14 = (::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceLabel>())->__ctor_s_Point_Point(static_cast<::System::String*>(nullptr), ::Microsoft::Xna::Framework::Point(((heartsWidth / 2) - 12), 10), ::Microsoft::Xna::Framework::Point::get_Zero()); (__t14->Margin = ::Microsoft::Xna::Framework::Point(2, 0)); __t14->set_TextAlignment(::ProjectZ::InGame::Interface::InterfaceElement_Gravities::Left); return __t14; }()));
                deathRow->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(this->_deathImages->at(i)));
                deathRow->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(this->_deathLabels->at(i)));
                ::ProjectZ::InGame::Interface::InterfaceListLayout* shellRow = ([&]() -> ::ProjectZ::InGame::Interface::InterfaceListLayout* { auto __t15 = (::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceListLayout>())->__ctor(); (__t15->HorizontalMode = true); (__t15->Size = ::Microsoft::Xna::Framework::Point((heartsWidth - 6), 10)); (__t15->Margin = ::Microsoft::Xna::Framework::Point(3, 0)); (__t15->ContentAlignment = ::ProjectZ::InGame::Interface::InterfaceElement_Gravities::Left); return __t15; }());
                ::ProjectZ::InGame::Interface::InterfaceLabel* shellLabel = ([&]() -> ::ProjectZ::InGame::Interface::InterfaceLabel* { auto __t16 = (::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceLabel>())->__ctor_s_Point_Point(static_cast<::System::String*>(nullptr), ::Microsoft::Xna::Framework::Point((heartsWidth - 20), 10), ::Microsoft::Xna::Framework::Point::get_Zero()); (__t16->Margin = ::Microsoft::Xna::Framework::Point(2, 0)); __t16->set_TextAlignment(::ProjectZ::InGame::Interface::InterfaceElement_Gravities::Left); return __t16; }());
                (this->_shellImages->at(i) = ([&]() -> ::ProjectZ::InGame::Interface::InterfaceImage* { auto __t17 = (::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceImage>())->__ctor_Texture2D_Rectangle_Point_Point(this->_shellSprite->Texture, this->_shellSprite->SourceRectangle, ::Microsoft::Xna::Framework::Point::get_Zero(), ::Microsoft::Xna::Framework::Point(1, 1)); (__t17->Margin = ::Microsoft::Xna::Framework::Point(0, 1)); return __t17; }()));
                shellRow->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(this->_shellImages->at(i)));
                shellRow->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(shellLabel));
                (this->_saveShells != nullptr ? this->_saveShells : (this->_saveShells = ::System::Array<::ProjectZ::InGame::Interface::InterfaceLabel*>::New(4)));
                (this->_saveShells->at(i) = shellLabel);
                ::ProjectZ::InGame::Interface::InterfaceListLayout* statsRow = ([&]() -> ::ProjectZ::InGame::Interface::InterfaceListLayout* { auto __t18 = (::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceListLayout>())->__ctor(); (__t18->HorizontalMode = true); (__t18->Size = ::Microsoft::Xna::Framework::Point(heartsWidth, 10)); (__t18->Margin = ::Microsoft::Xna::Framework::Point(0, 0)); (__t18->ContentAlignment = ::ProjectZ::InGame::Interface::InterfaceElement_Gravities::Left); return __t18; }());
                statsRow->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(deathRow));
                statsRow->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(shellRow));
                hearts->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(statsRow));
                saveInfoLayout->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(hearts));
            }
            {
                ::ProjectZ::InGame::Interface::InterfaceListLayout* middle = ([&]() -> ::ProjectZ::InGame::Interface::InterfaceListLayout* { auto __t19 = (::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceListLayout>())->__ctor(); (__t19->Size = ::Microsoft::Xna::Framework::Point(middleWidth, 30)); (__t19->Margin = ::Microsoft::Xna::Framework::Point(2, 0)); (__t19->Gravity = ::ProjectZ::InGame::Interface::InterfaceElement_Gravities::Left); return __t19; }());
                middle->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>((this->_saveNames->at(i) = ([&]() -> ::ProjectZ::InGame::Interface::InterfaceLabel* { auto __t20 = (::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceLabel>())->__ctor_s_Point_Point(static_cast<::System::String*>(nullptr), ::Microsoft::Xna::Framework::Point((middleWidth - 18), 10), ::Microsoft::Xna::Framework::Point::get_Zero()); (__t20->Margin = ::Microsoft::Xna::Framework::Point(1, 0)); __t20->set_TextAlignment(static_cast<::ProjectZ::InGame::Interface::InterfaceElement_Gravities>(18)); return __t20; }()))));
                ::ProjectZ::InGame::Interface::InterfaceListLayout* rupeeRow = ([&]() -> ::ProjectZ::InGame::Interface::InterfaceListLayout* { auto __t21 = (::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceListLayout>())->__ctor(); (__t21->HorizontalMode = true); (__t21->Size = ::Microsoft::Xna::Framework::Point((middleWidth - 17), 10)); (__t21->ContentAlignment = ::ProjectZ::InGame::Interface::InterfaceElement_Gravities::Left); return __t21; }());
                (this->_rupeeImages->at(i) = ([&]() -> ::ProjectZ::InGame::Interface::InterfaceImage* { auto __t22 = (::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceImage>())->__ctor_Texture2D_Rectangle_Point_Point(this->_rupeeSprite->Texture, this->_rupeeSprite->SourceRectangle, ::Microsoft::Xna::Framework::Point::get_Zero(), ::Microsoft::Xna::Framework::Point(1, 1)); (__t22->Margin = ::Microsoft::Xna::Framework::Point(0, 1)); return __t22; }()));
                rupeeRow->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(this->_rupeeImages->at(i)));
                (this->_saveRupees->at(i) = ([&]() -> ::ProjectZ::InGame::Interface::InterfaceLabel* { auto __t23 = (::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceLabel>())->__ctor_s_Point_Point(static_cast<::System::String*>(nullptr), ::Microsoft::Xna::Framework::Point((middleWidth - 25), 10), ::Microsoft::Xna::Framework::Point::get_Zero()); (__t23->Margin = ::Microsoft::Xna::Framework::Point(2, 0)); __t23->set_TextAlignment(::ProjectZ::InGame::Interface::InterfaceElement_Gravities::Left); return __t23; }()));
                rupeeRow->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(this->_saveRupees->at(i)));
                middle->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(rupeeRow));
                ::ProjectZ::InGame::Interface::InterfaceListLayout* playtimeRow = ([&]() -> ::ProjectZ::InGame::Interface::InterfaceListLayout* { auto __t24 = (::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceListLayout>())->__ctor(); (__t24->HorizontalMode = true); (__t24->Size = ::Microsoft::Xna::Framework::Point((middleWidth - 17), 10)); (__t24->ContentAlignment = ::ProjectZ::InGame::Interface::InterfaceElement_Gravities::Left); return __t24; }());
                (this->_clockImages->at(i) = ([&]() -> ::ProjectZ::InGame::Interface::InterfaceImage* { auto __t25 = (::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceImage>())->__ctor_Texture2D_Rectangle_Point_Point(this->_clockSprite->Texture, this->_clockSprite->SourceRectangle, ::Microsoft::Xna::Framework::Point::get_Zero(), ::Microsoft::Xna::Framework::Point(1, 1)); (__t25->Margin = ::Microsoft::Xna::Framework::Point(0, 1)); return __t25; }()));
                playtimeRow->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(this->_clockImages->at(i)));
                (this->_savePlaytime->at(i) = ([&]() -> ::ProjectZ::InGame::Interface::InterfaceLabel* { auto __t26 = (::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceLabel>())->__ctor_s_Point_Point(static_cast<::System::String*>(nullptr), ::Microsoft::Xna::Framework::Point((middleWidth - 25), 10), ::Microsoft::Xna::Framework::Point::get_Zero()); (__t26->Margin = ::Microsoft::Xna::Framework::Point(2, 0)); __t26->set_TextAlignment(::ProjectZ::InGame::Interface::InterfaceElement_Gravities::Left); return __t26; }()));
                playtimeRow->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(this->_savePlaytime->at(i)));
                middle->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(playtimeRow));
                saveInfoLayout->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(middle));
            }
            {
                int32_t instrumentWidth = 64;
                ::ProjectZ::InGame::Interface::InterfaceListLayout* instruments = ([&]() -> ::ProjectZ::InGame::Interface::InterfaceListLayout* { auto __t27 = (::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceListLayout>())->__ctor(); (__t27->Margin = ::Microsoft::Xna::Framework::Point(2, 1)); (__t27->Size = ::Microsoft::Xna::Framework::Point(instrumentsWidth, 0)); (__t27->Gravity = ::ProjectZ::InGame::Interface::InterfaceElement_Gravities::Left); return __t27; }());
                instruments->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(([&]() -> ::ProjectZ::InGame::Interface::InterfaceListLayout* { auto __t28 = (::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceListLayout>())->__ctor(); (__t28->Size = ::Microsoft::Xna::Framework::Point(1, 1)); return __t28; }())));
                ::ProjectZ::InGame::Interface::InterfaceListLayout* rowOne = ([&]() -> ::ProjectZ::InGame::Interface::InterfaceListLayout* { auto __t29 = (::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceListLayout>())->__ctor(); (__t29->Margin = ::Microsoft::Xna::Framework::Point(1, 1)); (__t29->HorizontalMode = true); (__t29->Size = ::Microsoft::Xna::Framework::Point(instrumentWidth, 14)); (__t29->ContentAlignment = ::ProjectZ::InGame::Interface::InterfaceElement_Gravities::Left); return __t29; }());
                ::ProjectZ::InGame::Interface::InterfaceListLayout* rowTwo = ([&]() -> ::ProjectZ::InGame::Interface::InterfaceListLayout* { auto __t30 = (::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceListLayout>())->__ctor(); (__t30->Margin = ::Microsoft::Xna::Framework::Point(1, 1)); (__t30->HorizontalMode = true); (__t30->Size = ::Microsoft::Xna::Framework::Point(instrumentWidth, 14)); (__t30->ContentAlignment = ::ProjectZ::InGame::Interface::InterfaceElement_Gravities::Left); return __t30; }());
                (this->_instrumentImages->at(i) = ::System::Array<::ProjectZ::InGame::Interface::InterfaceElement*>::New(8));
                {
                    int32_t j = 0;
                    for (; (j < 4); (j++))
                    {
                        (this->_instrumentImages->at(i)->at(j) = rowOne->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>((::System::gc_alloc<::InterfaceImageInstrument>())->__ctor(this->_instrumentSprites->at(j)))));
                        (this->_instrumentImages->at(i)->at((j + 4)) = rowTwo->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>((::System::gc_alloc<::InterfaceImageInstrument>())->__ctor(this->_instrumentSprites->at((j + 4))))));
                    }
                }
                instruments->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(rowOne));
                instruments->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(rowTwo));
                saveInfoLayout->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(instruments));
            }
            auto i1 = ::System::gc_new<::System::Cell<int32_t>>(i);
            this->_saveButtonLayouts->at(i)->AddElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(saveInfoLayout));
            (this->_saveButtons->at(i) = ([&]() -> ::ProjectZ::InGame::Interface::InterfaceButton* { auto __t31 = (::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceButton>())->__ctor_0(); (__t31->InsideElement = static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(this->_saveButtonLayouts->at(i))); (__t31->Size = ::Microsoft::Xna::Framework::Point((saveButtonRec).X, (saveButtonRec).Y)); (__t31->Margin = ::Microsoft::Xna::Framework::Point(0, 2)); (__t31->ClickFunction = ::System::Delegate<void(::ProjectZ::InGame::Interface::InterfaceElement*)>::New({static_cast<::System::Object*>(this), i1}, [=, this](::ProjectZ::InGame::Interface::InterfaceElement* e) -> void
                {
                    this->OnClickSave(i1->v);
                    return;
                })); return __t31; }()));
            (this->SaveEntries->at(i) = ([&]() -> ::ProjectZ::InGame::Interface::InterfaceListLayout* { auto __t32 = (::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceListLayout>())->__ctor(); (__t32->HorizontalMode = true); (__t32->Gravity = ::ProjectZ::InGame::Interface::InterfaceElement_Gravities::Right); (__t32->AutoSize = true); (__t32->Selectable = true); return __t32; }()));
            this->SaveEntries->at(i)->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(([&]() -> ::ProjectZ::InGame::Interface::InterfaceListLayout* { auto __t33 = (::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceListLayout>())->__ctor(); (__t33->Size = ::Microsoft::Xna::Framework::Point((sideSize - 20), 20)); return __t33; }())));
            this->SaveEntries->at(i)->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>((this->_playerImage->at(i) = (::System::gc_alloc<::InterfaceImagePlayer>())->__ctor(this->_playerAnimation, this->_swordAnimation, this->_playerAnimation->SprTexture, this->_playerAnimation->get_CurrentFrame()->SourceRectangle, ::Microsoft::Xna::Framework::Point(24, 16), ::Microsoft::Xna::Framework::Point(0, 0)))));
            this->SaveEntries->at(i)->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(this->_saveButtons->at(i)));
            auto currentSlot = ::System::gc_new<::System::Cell<int32_t>>(i);
            (this->_deleteCopyLayouts->at(i) = ([&]() -> ::ProjectZ::InGame::Interface::InterfaceListLayout* { auto __t34 = (::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceListLayout>())->__ctor(); (__t34->Gravity = ::ProjectZ::InGame::Interface::InterfaceElement_Gravities::Right); (__t34->Size = ::Microsoft::Xna::Framework::Point(sideSize, (saveButtonRec).Y)); (__t34->PreventSelection = true); (__t34->Selectable = true); __t34->set_Visible(false); return __t34; }()));
            ::ProjectZ::InGame::Interface::InterfaceListLayout* insideCopy = ([&]() -> ::ProjectZ::InGame::Interface::InterfaceListLayout* { auto __t35 = (::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceListLayout>())->__ctor(); (__t35->Size = ::Microsoft::Xna::Framework::Point((sideSize - 4), 13)); return __t35; }());
            insideCopy->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(([&]() -> ::ProjectZ::InGame::Interface::InterfaceLabel* { auto __t36 = (::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceLabel>())->__ctor_s(__S(3160)); (__t36->Size = ::Microsoft::Xna::Framework::Point(40, 12)); __t36->set_TextAlignment(::ProjectZ::InGame::Interface::InterfaceElement_Gravities::Bottom); return __t36; }())));
            this->_deleteCopyLayouts->at(i)->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>((::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceButton>())->__ctor_Point_Point_InterfaceElement_BFunction(::Microsoft::Xna::Framework::Point((sideSize - 4), 13), ::Microsoft::Xna::Framework::Point(0, 1), static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(insideCopy), ::System::Delegate<void(::ProjectZ::InGame::Interface::InterfaceElement*)>::New({static_cast<::System::Object*>(this), currentSlot}, [=, this](::ProjectZ::InGame::Interface::InterfaceElement* element) -> void
                {
                    this->OnClickCopy(currentSlot->v);
                    return;
                }))));
            ::ProjectZ::InGame::Interface::InterfaceListLayout* insideDelete = ([&]() -> ::ProjectZ::InGame::Interface::InterfaceListLayout* { auto __t37 = (::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceListLayout>())->__ctor(); (__t37->Size = ::Microsoft::Xna::Framework::Point((sideSize - 4), 13)); return __t37; }());
            insideDelete->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(([&]() -> ::ProjectZ::InGame::Interface::InterfaceLabel* { auto __t38 = (::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceLabel>())->__ctor_s(__S(3161)); (__t38->Size = ::Microsoft::Xna::Framework::Point(40, 12)); __t38->set_TextAlignment(::ProjectZ::InGame::Interface::InterfaceElement_Gravities::Bottom); return __t38; }())));
            this->_deleteCopyLayouts->at(i)->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>((::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceButton>())->__ctor_Point_Point_InterfaceElement_BFunction(::Microsoft::Xna::Framework::Point((sideSize - 4), 13), ::Microsoft::Xna::Framework::Point(0, 1), static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(insideDelete), ::System::Delegate<void(::ProjectZ::InGame::Interface::InterfaceElement*)>::New({static_cast<::System::Object*>(this), currentSlot}, [=, this](::ProjectZ::InGame::Interface::InterfaceElement* element) -> void
                {
                    this->OnClickDelete(currentSlot->v);
                    return;
                }))));
            this->SaveEntries->at(i)->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(this->_deleteCopyLayouts->at(i)));
            this->_saveFileList->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(this->SaveEntries->at(i)));
        }
    }
    int32_t buttonHeight = 18;
    (this->_menuBottomBar = ([&]() -> ::ProjectZ::InGame::Interface::InterfaceListLayout* { auto __t39 = (::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceListLayout>())->__ctor(); (__t39->Size = ::Microsoft::Xna::Framework::Point((saveButtonRec).X, static_cast<int32_t>((static_cast<double>(height) * ::ProjectZ::InGame::Things::Values::MenuFooterSize)))); (__t39->HorizontalMode = true); (__t39->Selectable = true); return __t39; }()));
    this->_menuBottomBar->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>((::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceButton>())->__ctor_Point_Point_s_BFunction(::Microsoft::Xna::Framework::Point(smallButtonWidth, buttonHeight), ::Microsoft::Xna::Framework::Point(smallButtonMargin, 0), __S(3162), ::System::Delegate<void(::ProjectZ::InGame::Interface::InterfaceElement*)>::New({static_cast<::System::Object*>(this)}, [=, this](::ProjectZ::InGame::Interface::InterfaceElement* element) -> void
        {
            this->OpenSettingsPage();
            return;
        }))));
#ifndef __3DS__   // 3DS port (hand edit) [menus]: no "Quit" on the title, the app never exits itself (HOME closes it)
    this->_menuBottomBar->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>((::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceButton>())->__ctor_Point_Point_s_BFunction(::Microsoft::Xna::Framework::Point(smallButtonWidth, buttonHeight), ::Microsoft::Xna::Framework::Point(smallButtonMargin, 0), __S(3163), ::System::Delegate<void(::ProjectZ::InGame::Interface::InterfaceElement*)>::New({static_cast<::System::Object*>(this)}, [=, this](::ProjectZ::InGame::Interface::InterfaceElement* element) -> void
        {
            this->OpenExitGamePage();
            return;
        }))));
#endif
    (this->_mainLayout = ([&]() -> ::ProjectZ::InGame::Interface::InterfaceListLayout* { auto __t40 = (::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceListLayout>())->__ctor(); (__t40->Size = ::Microsoft::Xna::Framework::Point(width, (height - 12))); (__t40->Gravity = ::ProjectZ::InGame::Interface::InterfaceElement_Gravities::Left); (__t40->Selectable = true); return __t40; }()));
    this->_mainLayout->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>((::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceLabel>())->__ctor_SpriteFont_s_Point_Point(::ProjectZ::InGame::Graphics::Resources::GameHeaderFont, __S(3164), ::Microsoft::Xna::Framework::Point(width, static_cast<int32_t>((static_cast<double>(height) * ::ProjectZ::InGame::Things::Values::MenuHeaderSize))), ::Microsoft::Xna::Framework::Point(0, 0))));
    this->_mainLayout->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(this->_saveFileList));
    this->_mainLayout->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(this->_menuBottomBar));
    (this->PageLayout = static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(this->_mainLayout));
    this->PageLayout->Select(::ProjectZ::InGame::Interface::InterfaceElement_Directions::Top, false);
    return this;
}

auto ::ProjectZ::InGame::Pages::MainMenuPage::HideInstruments() -> void {
    {
        int32_t i = 0;
        for (; (i < 4); (i++))
        {
            {
                int32_t j = 0;
                for (; (j < this->_instrumentSprites->get_Length()); (j++))
                {
                    this->_instrumentImages->at(i)->at(j)->set_Hidden(true);
                }
            }
        }
    }
}

auto ::ProjectZ::InGame::Pages::MainMenuPage::OpenSettingsPage() -> void {
    this->HideInstruments();
    ::ProjectZ::Game1::UiPageManager->ChangePage_Type(::System::TypeOf<::ProjectZ::InGame::Pages::SettingsPage>());
}

auto ::ProjectZ::InGame::Pages::MainMenuPage::OpenExitGamePage() -> void {
    this->HideInstruments();
    ::ProjectZ::Game1::UiPageManager->ChangePage_Type(::System::TypeOf<::ProjectZ::InGame::Pages::ExitGamePage>());
}

auto ::ProjectZ::InGame::Pages::MainMenuPage::OnLoad(::System::Collections::Generic::Dictionary<::System::String*, ::System::Object*>* intent) -> void {
    ::ProjectZ::InGame::SaveLoad::SharedSaveSync::SyncFromSharedIfEnabled();
    ::ProjectZ::InGame::SaveLoad::SaveStateManager::LoadSaveData();
    this->UpdateUi();
    (::ProjectZ::Game1::GameManager->GameCleared = false);
    {
        int32_t i = 0;
        for (; (i < this->_deleteCopyLayouts->get_Length()); (i++))
        {
            this->_deleteCopyLayouts->at(i)->set_Visible(((i == 0) && (static_cast<::System::Object*>(::ProjectZ::InGame::SaveLoad::SaveStateManager::SaveStates->at(i)) != static_cast<::System::Object*>(nullptr))));
        }
    }
    (this->PageLayout = static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(this->_mainLayout));
    this->PageLayout->Deselect(false);
    if ((::ProjectZ::InGame::Things::GameSettings::StoreSavePos && (!this->_selectStoredSave)))
    {
        this->_mainLayout->SetSelectionIndex(this->_mainLayout->Elements->IndexOf(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(this->_saveFileList)));
        this->_saveFileList->Select_i_b(::ProjectZ::InGame::Things::GameSettings::LastSavePos, false);
    }
    else
    {
        this->PageLayout->Select(::ProjectZ::InGame::Interface::InterfaceElement_Directions::Top, false);
    }
    (this->_selectStoredSave = true);
    this->UpdatePlayerAnimation();
}

auto ::ProjectZ::InGame::Pages::MainMenuPage::OnReturn(::System::Collections::Generic::Dictionary<::System::String*, ::System::Object*>* intent) -> void {
    ::ProjectZ::InGame::SaveLoad::SaveStateManager::LoadSaveData();
    this->UpdateUi();
    this->::ProjectZ::InGame::Interface::InterfacePage::OnReturn(intent);
    ::System::Object* deleteReturn{};
    if ((((static_cast<::System::Object*>(intent) != static_cast<::System::Object*>(nullptr)) && intent->TryGetValue(__S(3138), deleteReturn)) && ::System::unbox<bool>(deleteReturn)))
    {
        this->_saveFileList->Elements->get_Item(this->_selectedSaveIndex)->Deselect(false);
        this->_saveFileList->Elements->get_Item(this->_selectedSaveIndex)->Select(::ProjectZ::InGame::Interface::InterfaceElement_Directions::Left, false);
    }
    ::System::Object* deleteSaveState{};
    if ((((static_cast<::System::Object*>(intent) != static_cast<::System::Object*>(nullptr)) && intent->TryGetValue(__S(3139), deleteSaveState)) && ::System::unbox<bool>(deleteSaveState)))
    {
        ::ProjectZ::InGame::SaveLoad::SaveGameSaveLoad::DeleteSaveFile_i(this->_selectedSaveIndex);
        this->ReloadSaves();
    }
    ::System::Object* targetSlot{};
    if (((static_cast<::System::Object*>(intent) != static_cast<::System::Object*>(nullptr)) && intent->TryGetValue(__S(3133), targetSlot)))
    {
        ::ProjectZ::InGame::SaveLoad::SaveGameSaveLoad::CopySaveFile_i_i(this->_selectedSaveIndex, ::System::unbox<int32_t>(targetSlot));
        this->ReloadSaves();
        this->_saveFileList->Elements->get_Item(this->_selectedSaveIndex)->Deselect(false);
        this->_saveFileList->Elements->get_Item(this->_selectedSaveIndex)->Select(::ProjectZ::InGame::Interface::InterfaceElement_Directions::Left, false);
        this->_saveFileList->Elements->get_Item(this->_selectedSaveIndex)->Deselect(false);
        this->_saveFileList->Select_i_b(::System::unbox<int32_t>(targetSlot), false);
    }
}

auto ::ProjectZ::InGame::Pages::MainMenuPage::Update(::ProjectZ::InGame::Controls::CButtons pressedButtons, ::Microsoft::Xna::Framework::GameTime* gameTime) -> void {
    ::ProjectZ::InGame::Graphics::ItemDrawHelper::Update();
    if ((::ProjectZ::Game1::get_FinishedLoading() && ::ProjectZ::Game1::AutoLoadSave))
    {
        int32_t LoadSlot = ((((::ProjectZ::Game1::AutoLoadSlot >= 0) && (::ProjectZ::Game1::AutoLoadSlot <= 3))) ? ::ProjectZ::Game1::AutoLoadSlot : 0);
        (::ProjectZ::Game1::AutoLoadSave = false);
        this->LoadSave(LoadSlot);
    }
    this->::ProjectZ::InGame::Interface::InterfacePage::Update(pressedButtons, gameTime);
    this->UpdatePlayerAnimation();
    int32_t selectedSaveIndex = -1;
    {
        int32_t i = 0;
        for (; (i < this->_deleteCopyLayouts->get_Length()); (i++))
        {
            this->_deleteCopyLayouts->at(i)->set_Visible((this->_saveFileList->Elements->get_Item(i)->Selected && (static_cast<::System::Object*>(::ProjectZ::InGame::SaveLoad::SaveStateManager::SaveStates->at(i)) != static_cast<::System::Object*>(nullptr))));
            if (this->_saveFileList->Elements->get_Item(i)->Selected)
            {
                (selectedSaveIndex = i);
            }
        }
    }
    if (::ProjectZ::InGame::Controls::ControlHandler::ButtonPressed(::ProjectZ::InGame::Controls::ControlHandler::CancelButton, false))
    {
        (this->_selectedSaveIndex = selectedSaveIndex);
        (this->_selectStoredSave = false);
        this->HideInstruments();
        ::ProjectZ::Game1::ScreenManager->ChangeScreen(__S(294));
        ::ProjectZ::Game1::UiPageManager->PopPage(static_cast<::System::Collections::Generic::Dictionary<::System::String*, ::System::Object*>*>(nullptr), ::ProjectZ::InGame::Pages::PageManager_TransitionAnimation::TopToBottom, ::ProjectZ::InGame::Pages::PageManager_TransitionAnimation::TopToBottom, true);
    }
    int32_t index_ = this->_saveFileList->get_SelectionIndex();
    if ((((index_ >= 0) && (index_ <= 4))))
    {
        if ((!::System::String::IsNullOrEmpty(this->cloakColors->at(index_))))
        {
            this->_playerAnimation->Play_s(this->cloakColors->at(index_));
        }
        else
        {
            this->_playerAnimation->Play_s(__S(939));
        }
    }
    ::Microsoft::Xna::Framework::Color textInputColor = ::ProjectZ::InGame::Interface::InterfaceElement::MainTextColor;
    ::Microsoft::Xna::Framework::Color textGoldColor = ::Microsoft::Xna::Framework::Color(255, 215, 0);
    (this->textGoldTimer += static_cast<float>((gameTime->get_ElapsedGameTime()).get_TotalSeconds()));
    float cycle = 3.75f;
    float speed = (6.2831855f / cycle);
    float timer = ((::System::MathF::Sin((this->textGoldTimer * speed)) + 1.0f) * 0.5f);
    ::Microsoft::Xna::Framework::Color textOutputColor = ::Microsoft::Xna::Framework::Color::Lerp(textInputColor, textGoldColor, timer);
    {
        int32_t i = 0;
        for (; (i < 4); (i++))
        {
            if ((static_cast<::System::Object*>(::ProjectZ::InGame::SaveLoad::SaveStateManager::SaveStates->at(i)) == static_cast<::System::Object*>(nullptr)))
            {
                continue;
            }
            bool goldNames = (::ProjectZ::InGame::SaveLoad::SaveStateManager::SaveStates->at(i)->GameCleared && (!::ProjectZ::InGame::SaveLoad::SaveStateManager::SaveStates->at(i)->Thief));
            bool goldRupee = (::ProjectZ::InGame::SaveLoad::SaveStateManager::SaveStates->at(i)->CurrentRupees >= 999);
            bool goldDeath = ((::ProjectZ::InGame::SaveLoad::SaveStateManager::SaveStates->at(i)->Deaths == 0) && ::ProjectZ::InGame::SaveLoad::SaveStateManager::SaveStates->at(i)->GameCleared);
            bool goldShell = (::ProjectZ::InGame::SaveLoad::SaveStateManager::SaveStates->at(i)->CurrentShells >= 26);
            bool goldTimer = ::ProjectZ::InGame::SaveLoad::SaveStateManager::SaveStates->at(i)->GameCleared;
            (this->_saveNames->at(i)->TextColor = (goldNames ? textOutputColor : ::ProjectZ::InGame::Interface::InterfaceElement::MainTextColor));
            (this->_saveRupees->at(i)->TextColor = (goldRupee ? textOutputColor : ::ProjectZ::InGame::Interface::InterfaceElement::MainTextColor));
            (this->_deathLabels->at(i)->TextColor = (goldDeath ? textOutputColor : ::ProjectZ::InGame::Interface::InterfaceElement::MainTextColor));
            (this->_saveShells->at(i)->TextColor = (goldShell ? textOutputColor : ::ProjectZ::InGame::Interface::InterfaceElement::MainTextColor));
            (this->_savePlaytime->at(i)->TextColor = (goldTimer ? textOutputColor : ::ProjectZ::InGame::Interface::InterfaceElement::MainTextColor));
        }
    }
}

auto ::ProjectZ::InGame::Pages::MainMenuPage::UpdatePlayerAnimation() -> void {
    this->_playerAnimation->Update();
    {
        int32_t i = 0;
        for (; (i < 4); (i++))
        {
            (this->_playerSelectionState->at(i) = ::ProjectZ::InGame::GameObjects::Base::AnimationHelper::MoveToTarget_f_f_f(this->_playerSelectionState->at(i), static_cast<float>((this->_saveButtons->at(i)->Selected ? 1 : 0)), 1.0f));
            (this->_playerImage->at(i)->ImageColor = ::Microsoft::Xna::Framework::Color::Lerp(::Microsoft::Xna::Framework::Color::get_Transparent(), ::Microsoft::Xna::Framework::Color::get_White(), this->_playerSelectionState->at(i)));
            (this->_playerImage->at(i)->SourceRectangle = this->_playerAnimation->get_CurrentFrame()->SourceRectangle);
            (this->_playerImage->at(i)->Offset = ::Microsoft::Xna::Framework::Vector2(static_cast<float>(((this->_playerAnimation->get_CurrentAnimation()->Offset).X + (this->_playerAnimation->get_CurrentFrame()->Offset).X)), static_cast<float>(((this->_playerAnimation->get_CurrentAnimation()->Offset).Y + (this->_playerAnimation->get_CurrentFrame()->Offset).Y))));
            (this->_playerImage->at(i)->Effects = ((this->_playerAnimation->get_CurrentFrame()->MirroredV ? static_cast<::Microsoft::Xna::Framework::Graphics::SpriteEffects>(2) : static_cast<::Microsoft::Xna::Framework::Graphics::SpriteEffects>(0)) | (this->_playerAnimation->get_CurrentFrame()->MirroredH ? static_cast<::Microsoft::Xna::Framework::Graphics::SpriteEffects>(1) : static_cast<::Microsoft::Xna::Framework::Graphics::SpriteEffects>(0))));
        }
    }
}

auto ::ProjectZ::InGame::Pages::MainMenuPage::OnClickCopy(int32_t number) -> void {
    (this->_selectedSaveIndex = number);
    ::System::Collections::Generic::Dictionary<::System::String*, ::System::Object*>* intent = ::System::gc_new<::System::Collections::Generic::Dictionary<::System::String*, ::System::Object*>>();
    intent->Add(__S(3132), ::System::box<int32_t>(number));
    this->HideInstruments();
    ::ProjectZ::Game1::UiPageManager->ChangePage_Type_Dictionaryso_TransitionAnimation_TransitionAnimation(::System::TypeOf<::ProjectZ::InGame::Pages::CopyPage>(), intent, ::ProjectZ::InGame::Pages::PageManager_TransitionAnimation::Fade, ::ProjectZ::InGame::Pages::PageManager_TransitionAnimation::Fade);
}

auto ::ProjectZ::InGame::Pages::MainMenuPage::OnClickDelete(int32_t number) -> void {
    (this->_selectedSaveIndex = number);
    this->HideInstruments();
    ::ProjectZ::Game1::UiPageManager->ChangePage_Type_Dictionaryso_TransitionAnimation_TransitionAnimation(::System::TypeOf<::ProjectZ::InGame::Pages::DeleteSaveSlotPage>(), static_cast<::System::Collections::Generic::Dictionary<::System::String*, ::System::Object*>*>(nullptr), ::ProjectZ::InGame::Pages::PageManager_TransitionAnimation::Fade, ::ProjectZ::InGame::Pages::PageManager_TransitionAnimation::Fade);
}

auto ::ProjectZ::InGame::Pages::MainMenuPage::OnClickSave(int32_t number) -> void {
    (this->_selectedSaveIndex = number);
    this->LoadSave(number);
}

auto ::ProjectZ::InGame::Pages::MainMenuPage::LoadSave(int32_t saveIndex) -> void {
    if ((static_cast<::System::Object*>(::ProjectZ::InGame::SaveLoad::SaveStateManager::SaveStates->at(saveIndex)) != static_cast<::System::Object*>(nullptr)))
    {
        ::ProjectZ::Game1::ScreenManager->ChangeScreen(__S(55));
        ::ProjectZ::Game1::GameManager->LoadSaveFile(saveIndex);
        this->HideInstruments();
        ::ProjectZ::Game1::UiPageManager->PopPage(static_cast<::System::Collections::Generic::Dictionary<::System::String*, ::System::Object*>*>(nullptr), ::ProjectZ::InGame::Pages::PageManager_TransitionAnimation::TopToBottom, ::ProjectZ::InGame::Pages::PageManager_TransitionAnimation::TopToBottom, true);
        (::ProjectZ::InGame::Things::GameSettings::LastSavePos = saveIndex);
        (this->_selectStoredSave = false);
    }
    else
    {
        this->_newGameIntent->set_Item(__S(3165), ::System::box<int32_t>(saveIndex));
        this->HideInstruments();
        ::ProjectZ::Game1::UiPageManager->ChangePage_Type_Dictionaryso_TransitionAnimation_TransitionAnimation(::System::TypeOf<::ProjectZ::InGame::Pages::NewGamePage>(), this->_newGameIntent, ::ProjectZ::InGame::Pages::PageManager_TransitionAnimation::RightToLeft, ::ProjectZ::InGame::Pages::PageManager_TransitionAnimation::RightToLeft);
        (::ProjectZ::InGame::Things::GameSettings::LastSavePos = saveIndex);
    }
}

auto ::ProjectZ::InGame::Pages::MainMenuPage::ReloadSaves() -> void {
    ::ProjectZ::InGame::SaveLoad::SaveStateManager::LoadSaveData();
    this->UpdateUi();
}

auto ::ProjectZ::InGame::Pages::MainMenuPage::UpdateUi() -> void {
    {
        int32_t i = 0;
        for (; (i < 4); (i++))
        {
            if ((static_cast<::System::Object*>(::ProjectZ::InGame::SaveLoad::SaveStateManager::SaveStates->at(i)) == static_cast<::System::Object*>(nullptr)))
            {
                (this->cloakColors->at(i) = __S(939));
                (this->_playerImage->at(i)->ShowSword = false);
                (this->_playerImage->at(i)->ShowShield = false);
                (this->_saveButtons->at(i)->InsideElement = static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(this->_newGameButtonLayout));
                continue;
            }
            else
            {
                (this->_saveButtons->at(i)->InsideElement = static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(this->_saveButtonLayouts->at(i)));
            }
            bool sword = ::ProjectZ::InGame::SaveLoad::SaveStateManager::SaveStates->at(i)->SwordLevel2;
            int32_t cloak = ::ProjectZ::InGame::SaveLoad::SaveStateManager::SaveStates->at(i)->CloakType;
            bool shield = ::ProjectZ::InGame::SaveLoad::SaveStateManager::SaveStates->at(i)->MirrorShield;
            ::System::String* baseColor = ([&]() -> ::System::String* {  auto __t1 = cloak; {  if ((__t1 == 1)) return __S(1102); } {  if ((__t1 == 2)) return __S(950); } {  if (true) return __S(939); } return ::System::switch_fail<::System::String*>(); }());
            (this->_playerImage->at(i)->ShowSword = sword);
            (this->_playerImage->at(i)->ShowShield = shield);
            (this->cloakColors->at(i) = (shield ? ::System::String::Concat(baseColor, __S(1562)) : baseColor));
            {
                int32_t j = 0;
                for (; (j < 14); (j++))
                {
                    this->_heartImage->at(i)->at(j)->set_Hidden((::ProjectZ::InGame::SaveLoad::SaveStateManager::SaveStates->at(i)->MaxHearts <= j));
                    int32_t state = (4 - ::Microsoft::Xna::Framework::MathHelper::Clamp((::ProjectZ::InGame::SaveLoad::SaveStateManager::SaveStates->at(i)->CurrentHealth - (j * 4)), 0, 4));
                    (::System::cast<::ProjectZ::InGame::Interface::InterfaceImage>(this->_heartImage->at(i)->at(j))->SourceRectangle = ::Microsoft::Xna::Framework::Rectangle(((this->_heartSprite->ScaledRectangle).X + (((this->_heartSprite->ScaledRectangle).Width + this->_heartSprite->TextureScale) * state)), (this->_heartSprite->ScaledRectangle).Y, (this->_heartSprite->ScaledRectangle).Width, (this->_heartSprite->ScaledRectangle).Height));
                }
            }
            int32_t deaths = ::ProjectZ::InGame::SaveLoad::SaveStateManager::SaveStates->at(i)->Deaths;
            this->_deathLabels->at(i)->SetText(::System::Prim<int32_t>::ToString(deaths));
            int32_t shells = ::ProjectZ::InGame::SaveLoad::SaveStateManager::SaveStates->at(i)->CurrentShells;
            this->_saveShells->at(i)->SetText(::System::Prim<int32_t>::ToString(shells));
            this->_saveNames->at(i)->SetText((::ProjectZ::InGame::SaveLoad::SaveStateManager::SaveStates->at(i)->Thief ? ::ProjectZ::Game1::LanguageManager->GetString(__S(472), __S(38), false, false) : ::ProjectZ::InGame::SaveLoad::SaveStateManager::SaveStates->at(i)->Name));
            int32_t rupees = ::ProjectZ::InGame::SaveLoad::SaveStateManager::SaveStates->at(i)->CurrentRupees;
            this->_saveRupees->at(i)->SetText(::System::Prim<int32_t>::ToString(rupees));
            float totalMinutes = ::ProjectZ::InGame::SaveLoad::SaveStateManager::SaveStates->at(i)->TotalPlaytime;
            int32_t hours = static_cast<int32_t>((totalMinutes / 60.0f));
            int32_t minutes = static_cast<int32_t>(::System::fmod_(totalMinutes, 60.0f));
            ::System::String* playtimeText = ::System::String::Concat({::System::ToStrF(hours, __S(3166), 0), __S(3167), ::System::ToStrF(minutes, __S(3166), 0)});
            this->_savePlaytime->at(i)->SetText(playtimeText);
            {
                int32_t j = 0;
                for (; (j < this->_instrumentSprites->get_Length()); (j++))
                {
                    this->_instrumentImages->at(i)->at(j)->set_Hidden((!::ProjectZ::InGame::SaveLoad::SaveStateManager::SaveStates->at(i)->Instruments->at(j)));
                }
            }
        }
    }
}

