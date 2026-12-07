// Generated. Do not edit.
#include "types_impl.h"
#include "cn_font.h"
#include <string_view>
namespace dual { extern int g_hudPanel; }   // [hudpanel] runtime/dual_screen.cpp
// ---- UiScrollableList.cs
auto ::ProjectZ::Base::UI::UiScrollableList::__ctor(::Microsoft::Xna::Framework::Rectangle rectangle, ::System::String* elementId, ::System::String* screen, ::System::Delegate<void(::ProjectZ::Base::UI::UiElement*)>* update) -> ::ProjectZ::Base::UI::UiScrollableList* {
    this->ItemList = ::System::Array<::System::String*>::New(0);
    this->SelectionListItemHeight = 20;
    this->::ProjectZ::Base::UI::UiElement::__ctor(elementId, screen);
    (this->Rectangle = rectangle);
    (this->UpdateFunction = update);
    return this;
}

auto ::ProjectZ::Base::UI::UiScrollableList::Update() -> void {
    this->::ProjectZ::Base::UI::UiElement::Update();
    (this->Selection = ::System::Nullable<int32_t>{});
    (this->MouseOverSelection = ::System::Nullable<int32_t>{});
    int32_t scrollDirection = ::Microsoft::Xna::Framework::MathHelper::Clamp(((::ProjectZ::Base::InputHandler::get_LastMouseState()).get_ScrollWheelValue() - (::ProjectZ::Base::InputHandler::get_MouseState()).get_ScrollWheelValue()), -1, 1);
    if (::ProjectZ::Base::InputHandler::MouseIntersect(this->Rectangle))
    {
        this->set_SelectionListState(static_cast<int32_t>(this->get_SelectionListState() + scrollDirection));
    }
    (this->MaxLength = ((this->Rectangle).Height / this->SelectionListItemHeight));
    (this->ListLength = ::Microsoft::Xna::Framework::MathHelper::Min(this->ItemList->get_Length(), this->MaxLength));
    (this->ListPositionY = (((this->Rectangle).Height / 2) - ((this->MaxLength * this->SelectionListItemHeight) / 2)));
    if (::ProjectZ::Base::InputHandler::MouseIntersect(::Microsoft::Xna::Framework::Rectangle((this->Rectangle).X, ((this->Rectangle).Y + this->ListPositionY), (this->Rectangle).Width, (this->ListLength * this->SelectionListItemHeight))))
    {
        int32_t selection = ((((::ProjectZ::Base::InputHandler::MousePosition()).Y - (this->Rectangle).Y) - this->ListPositionY) / this->SelectionListItemHeight);
        if (((!((selection == 0) && ((selection + this->get_SelectionListState()) > 0))) && (!((selection == (this->ListLength - 1)) && ((selection + this->get_SelectionListState()) != (this->ItemList->get_Length() - 1))))))
        {
            (this->MouseOverSelection = ::System::Nullable<int32_t>((int32_t)((selection + this->get_SelectionListState()))));
        }
        if (::ProjectZ::Base::InputHandler::MouseLeftPressed_0())
        {
            (this->MouseOverSelection = ::System::Nullable<int32_t>{});
            if (((selection == 0) && ((selection + this->get_SelectionListState()) > 0)))
            {
                this->set_SelectionListState(0);
            }
            else
            {
                if (((selection == (this->ListLength - 1)) && ((selection + this->get_SelectionListState()) != (this->ItemList->get_Length() - 1))))
                {
                    this->set_SelectionListState((this->ItemList->get_Length() - ((this->Rectangle).Height / this->SelectionListItemHeight)));
                }
                else
                {
                    (this->Selection = ::System::Nullable<int32_t>((int32_t)((selection + this->get_SelectionListState()))));
                }
            }
        }
    }
}

auto ::ProjectZ::Base::UI::UiScrollableList::Draw(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch) -> void {
    {
        int32_t i = 0;
        for (; (i < this->ListLength); (i++))
        {
            ::System::String* strText = static_cast<::System::String*>(nullptr);
            if (((i == 0) && ((i + this->get_SelectionListState()) > 0)))
            {
                (strText = __S(15));
            }
            else
            {
                if (((i == (this->ListLength - 1)) && ((i + this->get_SelectionListState()) != (this->ItemList->get_Length() - 1))))
                {
                    (strText = __S(16));
                }
                else
                {
                    (strText = this->ItemList->at((i + this->get_SelectionListState())));
                }
            }
            ::Microsoft::Xna::Framework::Rectangle drawRectangle = ::Microsoft::Xna::Framework::Rectangle((this->Rectangle).X, (((this->Rectangle).Y + (i * this->SelectionListItemHeight)) + this->ListPositionY), (this->Rectangle).Width, this->SelectionListItemHeight);
            if (::ProjectZ::Base::InputHandler::MouseIntersect(drawRectangle))
            {
                spriteBatch->Draw(::ProjectZ::InGame::Graphics::Resources::SprWhite, drawRectangle, (::Microsoft::Xna::Framework::Color::get_Black() * 0.25f));
            }
            ::ProjectZ::Base::Basics::DrawStringCenter(this->Font, strText, ::Microsoft::Xna::Framework::Rectangle((this->Rectangle).X, (((this->Rectangle).Y + (i * this->SelectionListItemHeight)) + this->ListPositionY), (this->Rectangle).Width, this->SelectionListItemHeight), ::Microsoft::Xna::Framework::Color::get_White());
        }
    }
}

auto ::ProjectZ::Base::UI::UiScrollableList::get_SelectionListState() -> int32_t {
    return ::Microsoft::Xna::Framework::MathHelper::Clamp(this->_selectionListState, 0, (this->ItemList->get_Length() - ((this->Rectangle).Height / this->SelectionListItemHeight)));
}

void ::ProjectZ::Base::UI::UiScrollableList::set_SelectionListState(int32_t value) {
    (this->_selectionListState = value);
}

// ---- CSprite.cs
auto ::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite::__ctor_CPosition(::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition* position) -> ::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite* {
    this->Color = ::Microsoft::Xna::Framework::Color::get_White();
    this->Scale = 1.0f;
    this->IsVisible = true;
    (this->Position = position);
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite::__ctor_Texture2D_Rectangle(::Microsoft::Xna::Framework::Graphics::Texture2D* sprTexture, ::Microsoft::Xna::Framework::Rectangle sourceRectangle) -> ::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite* {
    this->Color = ::Microsoft::Xna::Framework::Color::get_White();
    this->Scale = 1.0f;
    this->IsVisible = true;
    (this->SprTexture = sprTexture);
    (this->SourceRectangle = sourceRectangle);
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite::__ctor_Texture2D_CPosition_Rectangle_Vector2(::Microsoft::Xna::Framework::Graphics::Texture2D* sprTexture, ::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition* position, ::Microsoft::Xna::Framework::Rectangle sourceRectangle, ::Microsoft::Xna::Framework::Vector2 drawOffset) -> ::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite* {
    this->Color = ::Microsoft::Xna::Framework::Color::get_White();
    this->Scale = 1.0f;
    this->IsVisible = true;
    (this->SprTexture = sprTexture);
    (this->Position = position);
    (this->SourceRectangle = sourceRectangle);
    (this->DrawOffset = drawOffset);
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite::__ctor_DictAtlasEntry_CPosition(::ProjectZ::InGame::Graphics::DictAtlasEntry* sprite, ::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition* position) -> ::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite* {
    this->Color = ::Microsoft::Xna::Framework::Color::get_White();
    this->Scale = 1.0f;
    this->IsVisible = true;
    this->SetSprite(sprite);
    (this->Position = position);
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite::__ctor_s_CPosition(::System::String* spriteId, ::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition* position) -> ::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite* {
    this->::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite::__ctor_DictAtlasEntry_CPosition(::ProjectZ::InGame::Graphics::Resources::GetSprite(spriteId), position);
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite::__ctor_DictAtlasEntry_CPosition_Vector2(::ProjectZ::InGame::Graphics::DictAtlasEntry* sprite, ::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition* position, ::Microsoft::Xna::Framework::Vector2 drawOffset) -> ::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite* {
    this->Color = ::Microsoft::Xna::Framework::Color::get_White();
    this->Scale = 1.0f;
    this->IsVisible = true;
    this->SetSprite(sprite);
    (this->Position = position);
    (this->DrawOffset = drawOffset);
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite::__ctor_s_CPosition_Vector2(::System::String* spriteId, ::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition* position, ::Microsoft::Xna::Framework::Vector2 drawOffset) -> ::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite* {
    this->::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite::__ctor_DictAtlasEntry_CPosition_Vector2(::ProjectZ::InGame::Graphics::Resources::GetSprite(spriteId), position, drawOffset);
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite::SetSprite(::ProjectZ::InGame::Graphics::DictAtlasEntry* sprite) -> void {
    (this->SprTexture = sprite->Texture);
    (this->SourceRectangle = sprite->ScaledRectangle);
    (this->Scale = sprite->Scale);
    (this->Center = sprite->ScaledOrigin);
}

auto ::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite::Draw(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch) -> void {
    if ((!this->IsVisible))
    {
        return;
    }
    float normX = (::ProjectZ::InGame::Things::GameSettings::PixelSnapping ? ::System::MathF::Round((this->Position->get_X() + (this->DrawOffset).X)) : (static_cast<float>(::System::Math::Round(static_cast<double>(((this->Position->get_X() + (this->DrawOffset).X) * ::ProjectZ::InGame::Map::MapManager::Camera->Scale)))) / ::ProjectZ::InGame::Map::MapManager::Camera->Scale));
    float normY = (::ProjectZ::InGame::Things::GameSettings::PixelSnapping ? ::System::MathF::Round(((this->Position->get_Y() + (this->DrawOffset).Y) - this->Position->Z)) : (static_cast<float>(::System::Math::Round(static_cast<double>((((this->Position->get_Y() + (this->DrawOffset).Y) - this->Position->Z) * ::ProjectZ::InGame::Map::MapManager::Camera->Scale)))) / ::ProjectZ::InGame::Map::MapManager::Camera->Scale));
    if ((static_cast<::System::Object*>(this->SpriteShader) != static_cast<::System::Object*>(nullptr)))
    {
        spriteBatch->End();
        ::ProjectZ::InGame::Map::ObjectManager::SpriteBatchBegin(spriteBatch, this->SpriteShader);
    }
    spriteBatch->Draw(this->SprTexture, ::Microsoft::Xna::Framework::Vector2(normX, normY), ::System::Nullable<::Microsoft::Xna::Framework::Rectangle>((::Microsoft::Xna::Framework::Rectangle)(this->SourceRectangle)), this->Color, this->Rotation, (this->Center * this->Scale), ::Microsoft::Xna::Framework::Vector2(this->Scale), this->SpriteEffect, 0.0f);
    if ((static_cast<::System::Object*>(this->SpriteShader) != static_cast<::System::Object*>(nullptr)))
    {
        spriteBatch->End();
        ::ProjectZ::InGame::Map::ObjectManager::SpriteBatchBegin(spriteBatch, static_cast<::ProjectZ::InGame::Graphics::SpriteShader*>(nullptr));
    }
}

auto ::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite::DrawShadow(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch, ::Microsoft::Xna::Framework::Color color, int32_t offsetY, float height, float rotation) -> void {
    if ((!this->IsVisible))
    {
        return;
    }
    float normX = (::ProjectZ::InGame::Things::GameSettings::PixelSnapping ? ::System::MathF::Round(((this->Position->get_X() + (this->DrawOffset).X) - (this->Center).X)) : (static_cast<float>(::System::Math::Round(static_cast<double>((((this->Position->get_X() + (this->DrawOffset).X) - (this->Center).X) * ::ProjectZ::InGame::Map::MapManager::Camera->Scale)))) / ::ProjectZ::InGame::Map::MapManager::Camera->Scale));
    float normY = (::ProjectZ::InGame::Things::GameSettings::PixelSnapping ? ::System::MathF::Round(((((this->Position->get_Y() + (this->DrawOffset).Y) - (this->Center).Y) - (this->Position->Z * 0.5f)) + static_cast<float>(offsetY))) : (static_cast<float>(::System::Math::Round(static_cast<double>((((((this->Position->get_Y() + (this->DrawOffset).Y) - (this->Center).Y) - (this->Position->Z * 0.5f)) + static_cast<float>(offsetY)) * ::ProjectZ::InGame::Map::MapManager::Camera->Scale)))) / ::ProjectZ::InGame::Map::MapManager::Camera->Scale));
    ::ProjectZ::InGame::Graphics::DrawHelper::DrawShadow(this->SprTexture, ::Microsoft::Xna::Framework::Vector2(normX, normY), this->SourceRectangle, static_cast<float>((this->SourceRectangle).Width), static_cast<float>((this->SourceRectangle).Height), (this->SpriteEffect == static_cast<::Microsoft::Xna::Framework::Graphics::SpriteEffects>(1)), height, rotation, color);
}

// ---- GameObjectFollower.cs
auto ::ProjectZ::InGame::GameObjects::Base::GameObjectFollower::__ctor_s(::System::String* spriteId) -> ::ProjectZ::InGame::GameObjects::Base::GameObjectFollower* {
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_s(spriteId);
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Base::GameObjectFollower::__ctor_Map(::ProjectZ::InGame::Map::Map* map) -> ::ProjectZ::InGame::GameObjects::Base::GameObjectFollower* {
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Base::GameObjectFollower::SetPosition(::Microsoft::Xna::Framework::Vector2 position) -> void {
}

auto ::ProjectZ::InGame::GameObjects::Base::GameObjectFollower::SetFacingDirection(int32_t direction) -> void {
}

// ---- SystemAi.cs
namespace {
inline void updateAiTriggers(::System::Collections::Generic::List<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>* list) {
    if (!list) return;
    int32_t n = list->get_Count();
    if (n <= 0) return;
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger* stackBuf[16];
    std::vector<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*> heapBuf;
    auto** ptr = stackBuf;
    if (n > 16) { heapBuf.resize((size_t)n); ptr = heapBuf.data(); }
    for (int32_t i = 0; i < n; ++i) ptr[i] = list->get_Item(i);
    for (int32_t i = 0; i < n; ++i) ptr[i]->Update();
}
} // namespace

auto ::ProjectZ::InGame::GameObjects::Base::Systems::SystemAi::__ctor(::ProjectZ::InGame::Map::ObjectManager* objectManager) -> ::ProjectZ::InGame::GameObjects::Base::Systems::SystemAi* {
    this->_objectList = ::System::gc_new<::System::Collections::Generic::List<::ProjectZ::InGame::GameObjects::Base::GameObject*>>();
    this->_objectListSet = ::System::gc_new<::System::Collections::Generic::HashSet<::ProjectZ::InGame::GameObjects::Base::GameObject*>>();
    (this->_objectManager = objectManager);
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Base::Systems::SystemAi::Update() -> void {
    if (::ProjectZ::InGame::Map::MapManager::Camera->get_FieldScrolling())
    {
        return;
    }
    this->_objectList->Clear();
    this->_objectListSet->Clear();
    if ((::ProjectZ::InGame::Map::Camera::get_ClassicMode() && (!::ProjectZ::InGame::Map::Camera::LockCamera)))
    {
        this->Pool->GetComponentList(this->_objectList, (::ProjectZ::InGame::Map::ObjectManager::UpdateField).X, (::ProjectZ::InGame::Map::ObjectManager::UpdateField).Y, (::ProjectZ::InGame::Map::ObjectManager::UpdateField).Width, (::ProjectZ::InGame::Map::ObjectManager::UpdateField).Height, ::ProjectZ::InGame::GameObjects::Base::Components::AiComponent::Mask);
        ::ProjectZ::InGame::Map::ObjectManager::FilterObjectsInField(this->_objectList, ::ProjectZ::Base::RectangleF::op_Implicit(::ProjectZ::InGame::Map::ObjectManager::ActualField));
        this->_objectListSet->UnionWith(static_cast<::System::Collections::Generic::IEnumerable<::ProjectZ::InGame::GameObjects::Base::GameObject*>*>(this->_objectList));
    }
    else
    {
        this->Pool->GetComponentList(this->_objectList, ::ProjectZ::InGame::Map::ObjectManager::ViewportX, ::ProjectZ::InGame::Map::ObjectManager::ViewportY, ::ProjectZ::InGame::Map::ObjectManager::ViewportW, ::ProjectZ::InGame::Map::ObjectManager::ViewportH, ::ProjectZ::InGame::GameObjects::Base::Components::AiComponent::Mask);
        ::ProjectZ::InGame::Map::ObjectManager::FilterObjectsInFog(this->_objectList);
        this->_objectListSet->UnionWith(static_cast<::System::Collections::Generic::IEnumerable<::ProjectZ::InGame::GameObjects::Base::GameObject*>*>(this->_objectList));
    }
    {
        int32_t i = 0;
        for (; (i < this->_objectManager->get_AlwaysAnimateObjectsTemp()->get_Count()); (i++))
        {
            ::ProjectZ::InGame::GameObjects::Base::GameObject* gameObject = this->_objectManager->get_AlwaysAnimateObjectsTemp()->get_Item(i);
            if ((((static_cast<::System::Object*>(gameObject) != static_cast<::System::Object*>(nullptr)) && (!gameObject->IsDead)) && this->_objectListSet->Add(gameObject)))
            {
                this->_objectList->Add(gameObject);
            }
        }
    }
    {
        int32_t i = 0;
        for (; (i < this->_objectList->get_Count()); (i++))
        {
            ::ProjectZ::InGame::GameObjects::Base::GameObject* gameObject = this->_objectList->get_Item(i);
            if (((!gameObject->get_IsActive()) || (this->GameWorldFrozen && (!gameObject->FreezePersist))))
            {
                continue;
            }
            ::ProjectZ::InGame::GameObjects::Base::Components::Component* __t1{};
            ::ProjectZ::InGame::GameObjects::Base::Components::AiComponent* aiComponent{};
            if ((((aiComponent = dynamic_cast<::ProjectZ::InGame::GameObjects::Base::Components::AiComponent*>((__t1 = gameObject->Components->at(::ProjectZ::InGame::GameObjects::Base::Components::AiComponent::Index)))) != nullptr)))
            {
                { auto __t2 = aiComponent->CurrentState->Update; if (__t2 != nullptr) { __t2->Invoke(); } };
                updateAiTriggers(aiComponent->CurrentState->Trigger);
                updateAiTriggers(aiComponent->Trigger);
            }
        }
    }
}

// ---- BossFinalBossDethITail.cs
auto ::ProjectZ::InGame::GameObjects::Bosses::BossFinalBossDethITail::__ctor(::ProjectZ::InGame::Map::Map* map, ::ProjectZ::InGame::GameObjects::Bosses::BossFinalBoss* owner, ::System::String* spriteId, ::Microsoft::Xna::Framework::Vector2 position) -> ::ProjectZ::InGame::GameObjects::Bosses::BossFinalBossDethITail* {
    this->light_source = true;
    this->light_red = 255;
    this->light_grn = 100;
    this->light_blu = 100;
    this->light_bright = 0.95f;
    this->light_size = 28;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    ::System::String* modFile = ::System::IO::Path::Combine(::ProjectZ::InGame::Things::Values::get_PathLAHDMods(), __S(887));
    ::ProjectZ::InGame::Things::ModFile::Parse(modFile, static_cast<::System::Object*>(this));
    (this->Tags = ::ProjectZ::InGame::Things::Values_GameObjectTag::Enemy);
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f((position).X, (position).Y, 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(-8, -8, 16, 16));
    (this->_spriteId = spriteId);
    (this->_owner = owner);
    (this->_sprite = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_s_CPosition(spriteId, this->EntityPosition));
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* damageCollider = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f(this->EntityPosition, -3.0f, -3.0f, 6.0f, 6.0f, 3.0f);
    ([&]() { auto __t1 = ::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent::Index; auto __t2 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_damageFieldComponent = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent* { auto __t3 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent>())->__ctor(damageCollider, ::ProjectZ::InGame::Things::HitType::Enemy, 4); (__t3->OnDamagedPlayer = ([&]() { auto __t4 = this; return ::System::Delegate<void()>::Method((intptr_t)220, __t4, [__t4]() -> void { __t4->OnDamagedPlayer(); }); }())); return __t3; }()))); this->AddComponent(__t1, __t2); }());
    ([&]() { auto __t5 = ::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index; auto __t6 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_drawComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent>())->__ctor_DrawTemplate_i_CPosition(([&]() { auto __t7 = this; return ::System::Delegate<void(::Microsoft::Xna::Framework::Graphics::SpriteBatch*)>::Method((intptr_t)221, __t7, [__t7](::Microsoft::Xna::Framework::Graphics::SpriteBatch* __a0) -> void { __t7->Draw(__a0); }); }()), ::ProjectZ::InGame::Things::Values::LayerBottom, this->EntityPosition))); this->AddComponent(__t5, __t6); }());
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::LightDrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::LightDrawComponent>())->__ctor_DrawTemplate(([&]() { auto __t8 = this; return ::System::Delegate<void(::Microsoft::Xna::Framework::Graphics::SpriteBatch*)>::Method((intptr_t)222, __t8, [__t8](::Microsoft::Xna::Framework::Graphics::SpriteBatch* __a0) -> void { __t8->DrawLight(__a0); }); }()))));
    this->SetActive(false);
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossFinalBossDethITail::OnDamagedPlayer() -> void {
    (this->_owner->DealtPlayerDamage = true);
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossFinalBossDethITail::DeactivateDamageField() -> void {
    (this->_damageFieldComponent->IsActive = false);
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossFinalBossDethITail::SetActive(bool state) -> void {
    (this->_damageFieldComponent->IsActive = state);
    (this->_drawComponent->IsActive = state);
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossFinalBossDethITail::Draw(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch) -> void {
    if ((!this->_drawComponent->IsActive))
    {
        return;
    }
    (this->_sprite->SpriteShader = this->_owner->get_Sprite()->SpriteShader);
    this->_sprite->Draw(spriteBatch);
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossFinalBossDethITail::DrawLight(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch) -> void {
    if ((((this->_drawComponent->IsActive && ::System::String::op_Equality(this->_spriteId, __S(780))) && this->light_source) && ::ProjectZ::InGame::Things::GameSettings::ObjectLights))
    {
        ::Microsoft::Xna::Framework::Color _lightColor = ::Microsoft::Xna::Framework::Color(this->light_red, this->light_grn, this->light_blu);
        ::Microsoft::Xna::Framework::Rectangle _lightRectangle = ::Microsoft::Xna::Framework::Rectangle((static_cast<int32_t>(this->EntityPosition->get_X()) - (this->light_size / 2)), (static_cast<int32_t>(this->EntityPosition->get_Y()) - (this->light_size / 2)), this->light_size, this->light_size);
        spriteBatch->Draw(::ProjectZ::InGame::Graphics::Resources::SprLight, _lightRectangle, (_lightColor * this->light_bright));
    }
}

// ---- BossGenie.cs
auto ::ProjectZ::InGame::GameObjects::Bosses::BossGenie::__ctor(::ProjectZ::InGame::Map::Map* map, ::System::String* saveKey, ::Microsoft::Xna::Framework::Vector3 position, ::ProjectZ::InGame::GameObjects::Bosses::BossGenieBottle* objBottle) -> ::ProjectZ::InGame::GameObjects::Bosses::BossGenie* {
    this->_lives = ::ProjectZ::InGame::GameObjects::EnemyLives::Genie;
    this->_throwDelay = 2857.0f;
    this->genie_fireball_interval = 800.0f;
    this->genie_fireball_shader = false;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    ::System::String* modFile = ::System::IO::Path::Combine(::ProjectZ::InGame::Things::Values::get_PathLAHDMods(), __S(903));
    ::ProjectZ::InGame::Things::ModFile::Parse(modFile, static_cast<::System::Object*>(this));
    (this->_saveKey = saveKey);
    (this->_objBottle = objBottle);
    (this->Tags = ::ProjectZ::InGame::Things::Values_GameObjectTag::Enemy);
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f((position).X, (position).Y, (position).Z));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(-20, -80, 40, 80));
    (this->_roomCenter = this->Map->GetRoomCenter((position).X, (position).Y));
    (this->_bodyAnimator = ::ProjectZ::InGame::SaveLoad::AnimatorSaveLoad::LoadAnimator(__S(904), false));
    this->_bodyAnimator->Play_s(__S(96));
    (this->_tailAnimator = ::ProjectZ::InGame::SaveLoad::AnimatorSaveLoad::LoadAnimator(__S(904), false));
    this->_tailAnimator->Play_s(__S(905));
    (this->_smokeTop = ::ProjectZ::InGame::SaveLoad::AnimatorSaveLoad::LoadAnimator(__S(906), false));
    (this->_smokeBottom = ::ProjectZ::InGame::SaveLoad::AnimatorSaveLoad::LoadAnimator(__S(906), false));
    (this->_sprite = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_CPosition(this->EntityPosition));
    (this->_body = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent* { auto __t1 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent>())->__ctor(this->EntityPosition, -5, -10, 10, 10, 8); (__t1->FieldRectangle = ::ProjectZ::Base::RectangleF::op_Implicit(map->GetField_f_f((position).X, (position).Y))); (__t1->FieldLocked = false); (__t1->Bounciness = 1.0f); (__t1->IgnoresZ = true); (__t1->CollisionTypes = ::ProjectZ::InGame::Things::Values_CollisionTypes::None); return __t1; }()));
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* hittableBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, -15.0f, -38.0f, 0.0f, 30.0f, 26.0f, 8.0f, true);
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* damageCollider = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, -15.0f, -38.0f, 0.0f, 30.0f, 30.0f, 8.0f, true);
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateIdle = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0();
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateSpawn = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t3 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t2 = this; return ::System::Delegate<void()>::Method((intptr_t)239, __t2, [__t2]() -> void { __t2->UpdateSpawn(); }); }())); (__t3->Init = ([&]() { auto __t4 = this; return ::System::Delegate<void()>::Method((intptr_t)240, __t4, [__t4]() -> void { __t4->InitSpawn(); }); }())); return __t3; }());
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateSpawnDelay = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0();
    stateSpawnDelay->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown>())->__ctor(1000, static_cast<::System::Delegate<void(double)>*>(nullptr), ([&]() { auto __t5 = this; return ::System::Delegate<void()>::Method((intptr_t)241, __t5, [__t5]() -> void { __t5->SpawnDelayEnd(); }); }()), true)));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateDespawn = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t7 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t6 = this; return ::System::Delegate<void()>::Method((intptr_t)242, __t6, [__t6]() -> void { __t6->UpdateDespawn(); }); }())); (__t7->Init = ([&]() { auto __t8 = this; return ::System::Delegate<void()>::Method((intptr_t)243, __t8, [__t8]() -> void { __t8->InitDespawn(); }); }())); return __t7; }());
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateAttack = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t9 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0(); (__t9->Init = ([&]() { auto __t10 = this; return ::System::Delegate<void()>::Method((intptr_t)244, __t10, [__t10]() -> void { __t10->InitAttack(); }); }())); return __t9; }());
    stateAttack->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown>())->__ctor(10000, ([&]() { auto __t11 = this; return ::System::Delegate<void(double)>::Method((intptr_t)245, __t11, [__t11](double __a0) -> void { __t11->AttackTick(__a0); }); }()), ([&]() { auto __t12 = this; return ::System::Delegate<void()>::Method((intptr_t)246, __t12, [__t12]() -> void { __t12->AttackEnd(); }); }()), true)));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateFollow = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t14 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t13 = this; return ::System::Delegate<void()>::Method((intptr_t)247, __t13, [__t13]() -> void { __t13->UpdateFollow(); }); }())); (__t14->Init = ([&]() { auto __t15 = this; return ::System::Delegate<void()>::Method((intptr_t)248, __t15, [__t15]() -> void { __t15->InitFollow(); }); }())); return __t14; }());
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateRotate = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t16 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0(); (__t16->Init = ([&]() { auto __t17 = this; return ::System::Delegate<void()>::Method((intptr_t)249, __t17, [__t17]() -> void { __t17->InitRotation(); }); }())); return __t16; }());
    stateRotate->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown>())->__ctor(2100, ([&]() { auto __t18 = this; return ::System::Delegate<void(double)>::Method((intptr_t)250, __t18, [__t18](double __a0) -> void { __t18->RotateTick(__a0); }); }()), ([&]() { auto __t19 = this; return ::System::Delegate<void()>::Method((intptr_t)251, __t19, [__t19]() -> void { __t19->RotateEnd(); }); }()), true)));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateReturn = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t21 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t20 = this; return ::System::Delegate<void()>::Method((intptr_t)252, __t20, [__t20]() -> void { __t20->UpdateReturn(); }); }())); (__t21->Init = ([&]() { auto __t22 = this; return ::System::Delegate<void()>::Method((intptr_t)253, __t22, [__t22]() -> void { __t22->InitReturn(); }); }())); return __t21; }());
    (this->_aiComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AiComponent>())->__ctor());
    this->_aiComponent->States->Add(__S(96), stateIdle);
    this->_aiComponent->States->Add(__S(752), stateSpawn);
    this->_aiComponent->States->Add(__S(726), stateSpawnDelay);
    this->_aiComponent->States->Add(__S(758), stateDespawn);
    this->_aiComponent->States->Add(__S(236), stateAttack);
    this->_aiComponent->States->Add(__S(907), stateFollow);
    this->_aiComponent->States->Add(__S(908), stateRotate);
    this->_aiComponent->States->Add(__S(909), stateReturn);
    (this->_damageState = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiDamageState>())->__ctor(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this), this->_body, this->_aiComponent, this->_sprite, this->_lives, 0, true, false, 396));
    this->_damageState->AddBossDamageState(([&]() { auto __t23 = this; return ::System::Delegate<void()>::Method((intptr_t)254, __t23, [__t23]() -> void { __t23->OnDeath(); }); }()));
    (this->_damageState->ExplosionOffsetY = -8);
    (this->_damageState->BossHitSound = true);
    this->_aiComponent->ChangeState(__S(96), false);
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::AiComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_aiComponent));
    ([&]() { auto __t24 = ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent::Index; auto __t25 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_pushableComponent = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent* { auto __t27 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent>())->__ctor_CBox_PushableTemplate(damageCollider, ([&]() { auto __t26 = this; return ::System::Delegate<bool(::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType)>::Method((intptr_t)255, __t26, [__t26](::Microsoft::Xna::Framework::Vector2 __a0, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType __a1) -> bool { return __t26->OnPush(__a0, __a1); }); }())); (__t27->IsActive = false); (__t27->RepelMultiplier = 2.05f); return __t27; }()))); this->AddComponent(__t24, __t25); }());
    ([&]() { auto __t28 = ::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent::Index; auto __t29 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_damageField = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent* { auto __t30 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent>())->__ctor(damageCollider, ::ProjectZ::InGame::Things::HitType::Enemy, 4); (__t30->IsActive = false); (__t30->OnDamagedPlayer = ([&]() { auto __t31 = this; return ::System::Delegate<void()>::Method((intptr_t)256, __t31, [__t31]() -> void { __t31->OnDamagedPlayer(); }); }())); return __t30; }()))); this->AddComponent(__t28, __t29); }());
    ([&]() { auto __t32 = ::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent::Index; auto __t33 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_hitComponent = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent* { auto __t35 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent>())->__ctor(hittableBox, ([&]() { auto __t34 = this; return ::System::Delegate<::ProjectZ::InGame::Things::Values_HitCollision(::ProjectZ::InGame::GameObjects::Base::GameObject*, ::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::Things::HitType, int32_t, bool)>::Method((intptr_t)257, __t34, [__t34](::ProjectZ::InGame::GameObjects::Base::GameObject* __a0, ::Microsoft::Xna::Framework::Vector2 __a1, ::ProjectZ::InGame::Things::HitType __a2, int32_t __a3, bool __a4) -> ::ProjectZ::InGame::Things::Values_HitCollision { return __t34->OnHit(__a0, __a1, __a2, __a3, __a4); }); }())); (__t35->BombMultiplier = true); (__t35->MagicRodMultiplier = true); return __t35; }()))); this->AddComponent(__t32, __t33); }());
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_body));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent>())->__ctor_UpdateTemplate(([&]() { auto __t36 = this; return ::System::Delegate<void()>::Method((intptr_t)258, __t36, [__t36]() -> void { __t36->Update(); }); }()))));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent>())->__ctor_DrawTemplate_i_CPosition(([&]() { auto __t37 = this; return ::System::Delegate<void(::Microsoft::Xna::Framework::Graphics::SpriteBatch*)>::Method((intptr_t)259, __t37, [__t37](::Microsoft::Xna::Framework::Graphics::SpriteBatch* __a0) -> void { __t37->Draw(__a0); }); }()), ::ProjectZ::InGame::Things::Values::LayerPlayer, this->EntityPosition)));
    ([&]() { auto __t38 = ::ProjectZ::InGame::GameObjects::Base::Components::DrawShadowComponent::Index; auto __t39 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_shadowComponent = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::ShadowBodyDrawComponent* { auto __t40 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::ShadowBodyDrawComponent>())->__ctor(this->EntityPosition); (__t40->ShadowWidth = 18); (__t40->ShadowHeight = 6); return __t40; }()))); this->AddComponent(__t38, __t39); }());
    (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Things::ObjSpriteShadow>())->__ctor_Map_GameObject_i_s(map, static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this), ::ProjectZ::InGame::Things::Values::LayerPlayer, __S(839));
    this->Map->Objects->RegisterAlwaysAnimateObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossGenie::OnDamagedPlayer() -> void {
    (this->DealtPlayerDamage = true);
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossGenie::Spawn(::Microsoft::Xna::Framework::Vector3 position) -> void {
    this->EntityPosition->Set_Vector3(position);
    this->_aiComponent->ChangeState(__S(752), false);
    (this->_spawnPosition = ::Microsoft::Xna::Framework::Vector2((position).X, (position).Y));
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossGenie::AttackSpawn(::Microsoft::Xna::Framework::Vector3 position) -> void {
    this->EntityPosition->Set_Vector3(position);
    this->_aiComponent->ChangeState(__S(752), false);
    this->_smokeTop->SetFrame(3);
    (this->_spawnCounter = 600.0f);
    this->UpdateSpawn();
    (this->_attackMode = true);
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossGenie::SpawnDelayEnd() -> void {
    if (this->_attackMode)
    {
        ::ProjectZ::Game1::GameManager->StartDialogPath(__S(910));
        this->_aiComponent->ChangeState(__S(907), false);
    }
    else
    {
        ::ProjectZ::Game1::GameManager->StartDialogPath(__S(911));
        this->_aiComponent->ChangeState(__S(236), false);
    }
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossGenie::InitDespawn() -> void {
    (this->_damageField->IsActive = false);
    (this->_smokePosition0 = ::Microsoft::Xna::Framework::Vector2(this->EntityPosition->get_X(), (this->EntityPosition->get_Y() - 54.0f)));
    (this->_smokePosition1 = ::Microsoft::Xna::Framework::Vector2(this->EntityPosition->get_X(), (this->EntityPosition->get_Y() - 54.0f)));
    this->_smokeTop->Play_s(__S(758));
    (this->_spawnCounter = static_cast<float>(this->_smokeTop->GetAnimationTime_0()));
    ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(912), true, 1.0f, 0.0f, false, 0.0f);
    (this->_drawSmoke = true);
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossGenie::UpdateDespawn() -> void {
    (this->_spawnCounter -= ::ProjectZ::Game1::DeltaTime);
    this->UpdateSmoke(this->_spawnCounter);
    if ((!this->_smokeTop->IsPlaying))
    {
        this->DespawnEnd();
    }
    if ((this->_smokeTop->get_CurrentFrameIndex() > 0))
    {
        this->set_IsVisible(false);
    }
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossGenie::DespawnEnd() -> void {
    (this->_drawSmoke = false);
    (this->_shadowComponent->IsActive = false);
    this->_aiComponent->ChangeState(__S(96), false);
    this->_objBottle->StartFollowing();
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossGenie::InitSpawn() -> void {
    (this->_spawnCounter = 0.0f);
    (this->_smokePosition0 = ::Microsoft::Xna::Framework::Vector2(this->EntityPosition->get_X(), (this->EntityPosition->get_Y() - 29.0f)));
    (this->_smokePosition1 = ::Microsoft::Xna::Framework::Vector2(this->EntityPosition->get_X(), (this->EntityPosition->get_Y() - 29.0f)));
    this->_smokeTop->Play_s(__S(310));
    ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(913), true, 1.0f, 0.0f, false, 0.0f);
    (this->_shadowComponent->IsActive = true);
    (this->_drawSmoke = true);
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossGenie::UpdateSpawn() -> void {
    (this->_spawnCounter += ::ProjectZ::Game1::DeltaTime);
    this->UpdateSmoke(this->_spawnCounter);
    if ((!this->_smokeTop->IsPlaying))
    {
        this->SpawnEnd();
    }
    if ((this->_smokeTop->get_CurrentFrameIndex() == 6))
    {
        this->set_IsVisible(true);
    }
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossGenie::SpawnEnd() -> void {
    (this->_pushableComponent->IsActive = true);
    (this->_damageField->IsActive = true);
    (this->_drawSmoke = false);
    this->_aiComponent->ChangeState(__S(726), false);
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossGenie::UpdateSmoke(float state) -> void {
    this->_smokeBottom->Update();
    this->_smokeTop->Update();
    if (((330.0f < this->_spawnCounter) && (this->_spawnCounter < 600.0f)))
    {
        this->_smokeBottom->Play_s(__S(311));
        ((this->_smokePosition1).Y = ((this->EntityPosition->get_Y() - 29.0f) - (((this->_spawnCounter - 330.0f) / 600.0f) * 25.0f)));
    }
    else
    {
        this->_smokeBottom->Stop();
    }
    float movePercentage = (::System::MathF::Sin((((this->_spawnCounter / 600.0f) * 3.1415927f) / 3.0f)) / ::System::MathF::Sin(1.0471976f));
    if ((this->_spawnCounter < 600.0f))
    {
        ((this->_smokePosition0).Y = ((this->EntityPosition->get_Y() - 29.0f) - (movePercentage * 25.0f)));
    }
    else
    {
        ((this->_smokePosition0).Y = (this->EntityPosition->get_Y() - 54.0f));
    }
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossGenie::InitFollow() -> void {
    this->_bodyAnimator->Play_s(__S(236));
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossGenie::UpdateFollow() -> void {
    ::Microsoft::Xna::Framework::Vector2 playerDirection = (::ProjectZ::InGame::Map::MapManager::ObjLink->get_Position() - ::Microsoft::Xna::Framework::Vector2(this->EntityPosition->get_X(), ((this->EntityPosition->get_Y() - this->EntityPosition->Z) - 8.0f)));
    if ((playerDirection != ::Microsoft::Xna::Framework::Vector2::get_Zero()))
    {
        (playerDirection).Normalize();
        float percentage = static_cast<float>(::System::Math::Pow(0.98, static_cast<double>(::ProjectZ::Game1::TimeMultiplier)));
        (this->_body->VelocityTarget = ((percentage * this->_body->VelocityTarget) + (((1.0f - percentage) * playerDirection) * 1.5f)));
    }
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossGenie::InitRotation() -> void {
    (this->_shadowComponent->IsActive = false);
    (this->_damageField->IsActive = false);
    (this->_pushableComponent->IsActive = false);
    (this->_body->VelocityTarget = ::Microsoft::Xna::Framework::Vector2::get_Zero());
    ::Microsoft::Xna::Framework::Vector2 centerOffset = (::Microsoft::Xna::Framework::Vector2((this->EntityPosition->get_Position()).X, ((this->EntityPosition->get_Position()).Y - 38.0f)) - this->_roomCenter);
    (this->_currentRotation = ::System::MathF::Atan2((centerOffset).Y, (centerOffset).X));
    (this->_rotationDistance = (centerOffset).Length());
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossGenie::RotateTick(double counter) -> void {
    if ((this->_rotationDistance > 4.0f))
    {
        (this->_rotationDistance -= (::ProjectZ::Game1::TimeMultiplier * ::Microsoft::Xna::Framework::MathHelper::Clamp((this->_rotationDistance / 100.0f), 0.0f, 0.3f)));
    }
    float rotationSpeed = ::Microsoft::Xna::Framework::MathHelper::Clamp(this->_rotationDistance, 0.0f, 6.0f);
    (this->_currentRotation += ((rotationSpeed / (this->_rotationDistance * 3.1415927f)) * ::ProjectZ::Game1::TimeMultiplier));
    ::Microsoft::Xna::Framework::Vector2 newPosition = (::Microsoft::Xna::Framework::Vector2((this->_roomCenter).X, ((this->_roomCenter).Y + 38.0f)) + (::Microsoft::Xna::Framework::Vector2(::System::MathF::Cos(this->_currentRotation), ::System::MathF::Sin(this->_currentRotation)) * this->_rotationDistance));
    this->EntityPosition->Set_Vector2(newPosition);
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossGenie::RotateEnd() -> void {
    (this->_shadowComponent->IsActive = true);
    (this->_damageField->IsActive = true);
    (this->_pushableComponent->IsActive = true);
    ::ProjectZ::InGame::GameObjects::Bosses::BossGenieFireball* fireball = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Bosses::BossGenieFireball>())->__ctor(this->Map, this, this->EntityPosition->ToVector3(), this->genie_fireball_shader);
    this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(fireball));
    if ((::ProjectZ::InGame::Map::MapManager::ObjLink->EntityPosition->get_X() < this->EntityPosition->get_X()))
    {
        (this->_fireballIndex = 0);
    }
    else
    {
        (this->_fireballIndex = 1);
    }
    this->ThrowFireball_BossGenieFireball(fireball);
    this->_aiComponent->ChangeState(__S(907), false);
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossGenie::InitAttack() -> void {
    (this->_fireballIndex = 0);
    (this->_fireballCount = 8);
    (this->_fireballs = ::System::Array<::ProjectZ::InGame::GameObjects::Bosses::BossGenieFireball*>::New(this->_fireballCount));
    {
        int32_t i = 0;
        for (; (i < this->_fireballCount); (i++))
        {
            (this->_fireballs->at(i) = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Bosses::BossGenieFireball>())->__ctor(this->Map, this, ::Microsoft::Xna::Framework::Vector3(this->EntityPosition->get_X(), (this->EntityPosition->get_Y() - 1.0f), (this->EntityPosition->Z + 12.0f)), this->genie_fireball_shader));
            this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this->_fireballs->at(i)));
        }
    }
    (this->_fireballTimer = this->_throwDelay);
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossGenie::AttackTick(double counter) -> void {
    float state = static_cast<float>(((10000.0 - counter) / 10000.0));
    {
        int32_t i = this->_fireballIndex;
        for (; (i < this->_fireballCount); (i++))
        {
            int32_t fullTurns = 7;
            float radiant = ((((state * 3.1415927f) * 2.0f) * static_cast<float>(fullTurns)) + ((static_cast<float>((i * 2)) * 6.2831855f) / 5.0f));
            ::Microsoft::Xna::Framework::Vector3 newPosition = ::Microsoft::Xna::Framework::Vector3((this->EntityPosition->get_X() - (::System::MathF::Sin(radiant) * 12.0f)), (this->EntityPosition->get_Y() - 1.0f), ((this->EntityPosition->Z + 30.0f) - (::System::MathF::Cos(radiant) * 15.0f)));
            this->_fireballs->at(i)->SetPosition(newPosition);
        }
    }
    (this->_fireballTimer -= ::ProjectZ::Game1::DeltaTime);
    if (((this->_fireballTimer <= 0.0f) && (this->_fireballIndex < this->_fireballCount)))
    {
        (this->_fireballTimer += this->genie_fireball_interval);
        this->ThrowFireball_0();
    }
    float moveState = (((state * 3.1415927f) * 2.0f) * 2.0f);
    float offsetX = (::System::MathF::Sin(moveState) * 27.0f);
    float offsetY = (::System::MathF::Sin((moveState * 7.0f)) * 4.0f);
    this->EntityPosition->Set_Vector2(::Microsoft::Xna::Framework::Vector2(((this->_spawnPosition).X + offsetX), ((this->_spawnPosition).Y + offsetY)));
    if ((this->_fireballIndex >= this->_fireballCount))
    {
        this->_aiComponent->ChangeState(__S(909), false);
    }
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossGenie::AttackEnd() -> void {
    this->_aiComponent->ChangeState(__S(909), false);
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossGenie::InitReturn() -> void {
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossGenie::UpdateReturn() -> void {
    ::Microsoft::Xna::Framework::Vector2 direction = ::Microsoft::Xna::Framework::Vector2(((this->_spawnPosition).X - this->EntityPosition->get_X()), ((this->_spawnPosition).Y - this->EntityPosition->get_Y()));
    if (((direction).Length() < 1.0f))
    {
        this->EntityPosition->Set_Vector2(this->_spawnPosition);
        this->_aiComponent->ChangeState(__S(758), false);
        return;
    }
    (direction).Normalize();
    this->EntityPosition->Set_Vector2(::Microsoft::Xna::Framework::Vector2((this->EntityPosition->get_X() + ((direction).X * ::ProjectZ::Game1::TimeMultiplier)), (this->EntityPosition->get_Y() + ((direction).Y * ::ProjectZ::Game1::TimeMultiplier))));
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossGenie::ThrowFireball_0() -> void {
    this->ThrowFireball_BossGenieFireball(this->_fireballs->at(this->_fireballIndex));
    this->_bodyAnimator->Play_s((((this->_fireballIndex % 2) == 0) ? __S(914) : __S(915)));
    (this->_fireballIndex++);
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossGenie::ThrowFireball_BossGenieFireball(::ProjectZ::InGame::GameObjects::Bosses::BossGenieFireball* fireball) -> void {
    fireball->EntityPosition->Set_Vector3(::Microsoft::Xna::Framework::Vector3((this->EntityPosition->get_X() + static_cast<float>((((this->_fireballIndex % 2) == 0) ? -15 : 15))), this->EntityPosition->get_Y(), (this->EntityPosition->Z + 30.0f)));
    ::Microsoft::Xna::Framework::Vector3 playerDirection = (::ProjectZ::InGame::Map::MapManager::ObjLink->EntityPosition->ToVector3() - fireball->EntityPosition->ToVector3());
    if ((playerDirection != ::Microsoft::Xna::Framework::Vector3::get_Zero()))
    {
        (playerDirection).Normalize();
        (playerDirection *= 2.25f);
    }
    fireball->ThrowFireball(playerDirection);
    ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(886), true, 1.0f, 0.0f, false, 0.0f);
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossGenie::Update() -> void {
    this->_bodyAnimator->Update();
    this->_tailAnimator->Update();
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossGenie::Draw(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch) -> void {
    if (this->get_IsVisible())
    {
        ::Microsoft::Xna::Framework::Color color = ::Microsoft::Xna::Framework::Color::get_White();
        if ((static_cast<::System::Object*>(this->_sprite->SpriteShader) != static_cast<::System::Object*>(nullptr)))
        {
            spriteBatch->End();
            ::ProjectZ::InGame::Map::ObjectManager::SpriteBatchBegin(spriteBatch, this->_sprite->SpriteShader);
        }
        if (::System::String::op_Equality(this->_aiComponent->CurrentStateId, __S(908)))
        {
            (color *= 0.5f);
            ::Microsoft::Xna::Framework::Vector2 drawPosition = ::Microsoft::Xna::Framework::Vector2((this->EntityPosition->get_Position()).X, (this->EntityPosition->get_Position()).Y);
            ::Microsoft::Xna::Framework::Vector2 centerOffset = (drawPosition - ::Microsoft::Xna::Framework::Vector2((this->_roomCenter).X, ((this->_roomCenter).Y + 38.0f)));
            ::Microsoft::Xna::Framework::Vector2 newPosition = ((drawPosition - (centerOffset * 2.0f)) + ::Microsoft::Xna::Framework::Vector2(0.0f, (-this->EntityPosition->Z)));
            this->_bodyAnimator->Draw(spriteBatch, newPosition, color);
            this->_tailAnimator->Draw(spriteBatch, newPosition, color);
        }
        this->_bodyAnimator->Draw(spriteBatch, ::Microsoft::Xna::Framework::Vector2(this->EntityPosition->get_X(), (this->EntityPosition->get_Y() - this->EntityPosition->Z)), color);
        this->_tailAnimator->Draw(spriteBatch, ::Microsoft::Xna::Framework::Vector2(this->EntityPosition->get_X(), (this->EntityPosition->get_Y() - this->EntityPosition->Z)), color);
        if ((static_cast<::System::Object*>(this->_sprite->SpriteShader) != static_cast<::System::Object*>(nullptr)))
        {
            spriteBatch->End();
            ::ProjectZ::InGame::Map::ObjectManager::SpriteBatchBegin(spriteBatch, static_cast<::ProjectZ::InGame::Graphics::SpriteShader*>(nullptr));
        }
    }
    if (this->_drawSmoke)
    {
        this->DrawSpawn(spriteBatch);
    }
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossGenie::DrawSpawn(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch) -> void {
    if (this->_smokeTop->IsPlaying)
    {
        this->_smokeTop->Draw(spriteBatch, this->_smokePosition0, ::Microsoft::Xna::Framework::Color::get_White());
    }
    if (this->_smokeBottom->IsPlaying)
    {
        this->_smokeBottom->Draw(spriteBatch, this->_smokePosition1, ::Microsoft::Xna::Framework::Color::get_White());
    }
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossGenie::OnDeath() -> void {
    if ((!::System::String::IsNullOrEmpty(this->_saveKey)))
    {
        ::ProjectZ::Game1::GameManager->SaveManager->SetString(this->_saveKey, __S(73));
    }
    ::ProjectZ::Game1::AudioManager->StopAllMusic(20);
    ::Microsoft::Xna::Framework::Vector2 heartPosition = ::Microsoft::Xna::Framework::Vector2(this->EntityPosition->get_X(), (this->EntityPosition->get_Y() - this->EntityPosition->Z));
    ::Microsoft::Xna::Framework::Vector2 centerDistance = (heartPosition - this->_roomCenter);
    ((centerDistance).X = ::Microsoft::Xna::Framework::MathHelper::Clamp((centerDistance).X, -56.0f, 56.0f));
    ((centerDistance).Y = ::Microsoft::Xna::Framework::MathHelper::Clamp((centerDistance).Y, -24.0f, 54.0f));
    (heartPosition = (this->_roomCenter + centerDistance));
    ::System::Collections::Generic::List<::ProjectZ::InGame::GameObjects::Base::GameObject*>* lampList = ::System::gc_new<::System::Collections::Generic::List<::ProjectZ::InGame::GameObjects::Base::GameObject*>>();
    this->Map->Objects->GetGameObjectsWithTag(lampList, ::ProjectZ::InGame::Things::Values_GameObjectTag::Lamp, (static_cast<int32_t>((this->_roomCenter).X) - 80), (static_cast<int32_t>((this->_roomCenter).Y) - 50), 160, 104);
    int32_t nudgeStep = 4;
    int32_t maxNudge = 32;
    {
        int32_t nudge = 0;
        for (; (nudge < 32); (nudge += 4))
        {
            ::Microsoft::Xna::Framework::Rectangle heartRect = ::Microsoft::Xna::Framework::Rectangle((static_cast<int32_t>((heartPosition).X) - 8), (static_cast<int32_t>((heartPosition).Y) - 16), 16, 16);
            bool overlaps = false;
            for (::ProjectZ::InGame::GameObjects::Base::GameObject* lamp : ::System::iter(*(lampList)))
            {
                ::Microsoft::Xna::Framework::Rectangle lampRect = ::Microsoft::Xna::Framework::Rectangle((static_cast<int32_t>(lamp->EntityPosition->get_X()) - 8), (static_cast<int32_t>(lamp->EntityPosition->get_Y()) - 8), 16, 16);
                if ((heartRect).Intersects(lampRect))
                {
                    (overlaps = true);
                    break;
                }
            }
            if ((!overlaps))
            {
                break;
            }
            ((heartPosition).Y += 4.0f);
        }
    }
    this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Things::ObjItem>())->__ctor_Map_i_i_s_s_s_s_b(this->Map, (static_cast<int32_t>((heartPosition).X) - 8), (static_cast<int32_t>((heartPosition).Y) - 16), __S(691), __S(916), __S(438), static_cast<::System::String*>(nullptr), false)));
    if ((!this->DealtPlayerDamage))
    {
        ::ProjectZ::InGame::SaveLoad::AchievementManager::Earn(22, true);
    }
    this->Map->Objects->DeleteObjects->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossGenie::OnHit(::ProjectZ::InGame::GameObjects::Base::GameObject* gameObject, ::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::Things::HitType hitType, int32_t damage, bool pieceOfPower) -> ::ProjectZ::InGame::Things::Values_HitCollision {
    if ((hitType == ::ProjectZ::InGame::Things::HitType::Bow))
    {
        return ::ProjectZ::InGame::Things::Values_HitCollision::Blocking;
    }
    if (((!::System::String::op_Equality(this->_aiComponent->CurrentStateId, __S(907)) || this->_damageState->IsInDamageState()) || (hitType == ::ProjectZ::InGame::Things::HitType::MagicPowder)))
    {
        return ::ProjectZ::InGame::Things::Values_HitCollision::None;
    }
    this->_aiComponent->ChangeState(__S(908), false);
    ::ProjectZ::InGame::Things::Values_HitCollision damageReturn = this->_damageState->OnHit(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(::ProjectZ::InGame::Map::MapManager::ObjLink), direction, ::ProjectZ::InGame::Things::HitType::ThrownObject, damage, pieceOfPower);
    if ((this->_damageState->CurrentLives <= 0))
    {
        (this->_body->VelocityTarget = ::Microsoft::Xna::Framework::Vector2::get_Zero());
        (this->_damageField->IsActive = false);
        (this->_hitComponent->IsActive = false);
        (this->_pushableComponent->IsActive = false);
    }
    return damageReturn;
}

auto ::ProjectZ::InGame::GameObjects::Bosses::BossGenie::OnPush(::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType type) -> bool {
    if ((type != ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType::Impact))
    {
        return false;
    }
    ((this->_body->Velocity).X = ((direction).X * 3.0f));
    ((this->_body->Velocity).Y = ((direction).Y * 3.0f));
    return true;
}

// ---- ObjTowerBackground.cs
auto ::ProjectZ::InGame::GameObjects::Dungeon::ObjTowerBackground::__ctor_0() -> ::ProjectZ::InGame::GameObjects::Dungeon::ObjTowerBackground* {
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_s(__S(1397));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Dungeon::ObjTowerBackground::__ctor_Map_i_i(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY) -> ::ProjectZ::InGame::GameObjects::Dungeon::ObjTowerBackground* {
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->_spawnPosition = ::Microsoft::Xna::Framework::Vector2(static_cast<float>(posX), static_cast<float>(posY)));
    (this->_clouds = ::ProjectZ::InGame::Graphics::Resources::GetSprite(__S(1398)));
    (this->_colorSky = ::Microsoft::Xna::Framework::Color(106, 98, 253));
    (this->_colorCloud = ::Microsoft::Xna::Framework::Color(254, 254, 254));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent>())->__ctor_UpdateTemplate(([&]() { auto __t1 = this; return ::System::Delegate<void()>::Method((intptr_t)1401, __t1, [__t1]() -> void { __t1->Update(); }); }()))));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent>())->__ctor_DrawTemplate_i_CPosition(([&]() { auto __t2 = this; return ::System::Delegate<void(::Microsoft::Xna::Framework::Graphics::SpriteBatch*)>::Method((intptr_t)1402, __t2, [__t2](::Microsoft::Xna::Framework::Graphics::SpriteBatch* __a0) -> void { __t2->Draw(__a0); }); }()), ::ProjectZ::InGame::Things::Values::LayerBackground, (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>(posX), static_cast<float>(posY), 0.0f))));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Dungeon::ObjTowerBackground::Update() -> void {
    (this->_cloudOffset += (((0.75f + (::System::MathF::Sin(this->_cloudOffset) * 0.25f)) * 0.0125f) * ::ProjectZ::Game1::TimeMultiplier));
}

auto ::ProjectZ::InGame::GameObjects::Dungeon::ObjTowerBackground::Draw(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch) -> void {
    ::Microsoft::Xna::Framework::Rectangle cameraRectangle = ::ProjectZ::InGame::Map::MapManager::Camera->GetCameraRectangle();
    spriteBatch->Draw(::ProjectZ::InGame::Graphics::Resources::SprWhite, ::Microsoft::Xna::Framework::Rectangle(static_cast<int32_t>(((static_cast<float>((cameraRectangle).X) / ::ProjectZ::InGame::Map::MapManager::Camera->Scale) - ::ProjectZ::InGame::Map::MapManager::Camera->Scale)), static_cast<int32_t>(((this->_spawnPosition).Y + 80.0f)), static_cast<int32_t>(((static_cast<float>((cameraRectangle).Width) / ::ProjectZ::InGame::Map::MapManager::Camera->Scale) + (::ProjectZ::InGame::Map::MapManager::Camera->Scale * 2.0f))), ((this->Map->get_MapHeight() * ::ProjectZ::InGame::Things::Values::TileSize) - static_cast<int32_t>(((this->_spawnPosition).Y + 80.0f)))), this->_colorCloud);
    spriteBatch->Draw(::ProjectZ::InGame::Graphics::Resources::SprWhite, ::Microsoft::Xna::Framework::Rectangle(static_cast<int32_t>(((static_cast<float>((cameraRectangle).X) / ::ProjectZ::InGame::Map::MapManager::Camera->Scale) - ::ProjectZ::InGame::Map::MapManager::Camera->Scale)), static_cast<int32_t>(((static_cast<float>((cameraRectangle).Y) / ::ProjectZ::InGame::Map::MapManager::Camera->Scale) - ::ProjectZ::InGame::Map::MapManager::Camera->Scale)), static_cast<int32_t>(((static_cast<float>((cameraRectangle).Width) / ::ProjectZ::InGame::Map::MapManager::Camera->Scale) + (::ProjectZ::InGame::Map::MapManager::Camera->Scale * 2.0f))), (static_cast<int32_t>(((this->_spawnPosition).Y + 48.0f)) - static_cast<int32_t>(((static_cast<float>((cameraRectangle).Y) / ::ProjectZ::InGame::Map::MapManager::Camera->Scale) - ::ProjectZ::InGame::Map::MapManager::Camera->Scale)))), this->_colorSky);
    int32_t leftCloud = (static_cast<int32_t>(::System::Math::Floor(static_cast<double>(((static_cast<float>((cameraRectangle).X) / ::ProjectZ::InGame::Map::MapManager::Camera->Scale) / static_cast<float>((this->_clouds->SourceRectangle).Width))))) - 1);
    int32_t rightCloud = static_cast<int32_t>(::System::Math::Ceiling(static_cast<double>(((static_cast<float>((cameraRectangle).get_Right()) / ::ProjectZ::InGame::Map::MapManager::Camera->Scale) / static_cast<float>((this->_clouds->SourceRectangle).Width)))));
    {
        int32_t i = leftCloud;
        for (; (i < rightCloud); (i++))
        {
            float x = ((this->_spawnPosition).X + static_cast<float>((i * ((this->_clouds->SourceRectangle).Width - 1))));
            ::ProjectZ::InGame::Graphics::DrawHelper::DrawNormalized_SpriteBatch_DictAtlasEntry_Vector2_Color(spriteBatch, this->_clouds, ::Microsoft::Xna::Framework::Vector2((x + ::System::fmod_(this->_cloudOffset, static_cast<float>((this->_clouds->SourceRectangle).Width))), ((this->_spawnPosition).Y + 48.0f)), ::Microsoft::Xna::Framework::Color::get_White());
        }
    }
}

// ---- EnemyBombite.cs
auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyBombite::__ctor_0() -> ::ProjectZ::InGame::GameObjects::Enemies::EnemyBombite* {
    this->_lives = ::ProjectZ::InGame::GameObjects::EnemyLives::Bombite;
    this->_dropIndex = 10;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_s(__S(1074));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyBombite::__ctor_Map_i_i(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY) -> ::ProjectZ::InGame::GameObjects::Enemies::EnemyBombite* {
    this->_lives = ::ProjectZ::InGame::GameObjects::EnemyLives::Bombite;
    this->_dropIndex = 10;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->Tags = ::ProjectZ::InGame::Things::Values_GameObjectTag::Enemy);
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>((posX + 8)), static_cast<float>((posY + 16)), 0.0f));
    (this->ResetPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>((posX + 8)), static_cast<float>((posY + 16)), 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(-8, -16, 16, 16));
    (this->CanReset = true);
    (this->OnReset = ([&]() { auto __t1 = this; return ::System::Delegate<void()>::Method((intptr_t)523, __t1, [__t1]() -> void { __t1->Reset(); }); }()));
    (this->_animator = ::ProjectZ::InGame::SaveLoad::AnimatorSaveLoad::LoadAnimator(__S(1075), false));
    this->_animator->Play_s(__S(96));
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite* sprite = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_CPosition(this->EntityPosition);
    ::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent* animationComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent>())->__ctor(this->_animator, sprite, ::Microsoft::Xna::Framework::Vector2(-7.0f, -16.0f));
    (this->_body = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent* { auto __t2 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent>())->__ctor(this->EntityPosition, -6, -12, 12, 11, 8); (__t2->MoveCollision = ([&]() { auto __t3 = this; return ::System::Delegate<void(::ProjectZ::InGame::Things::Values_BodyCollision)>::Method((intptr_t)524, __t3, [__t3](::ProjectZ::InGame::Things::Values_BodyCollision __a0) -> void { __t3->OnCollision(__a0); }); }())); (__t2->AbsorbPercentage = 0.9f); (__t2->CollisionTypes = static_cast<::ProjectZ::InGame::Things::Values_CollisionTypes>(1048577)); (__t2->AvoidTypes = static_cast<::ProjectZ::InGame::Things::Values_CollisionTypes>(130)); (__t2->FieldRectangle = ::ProjectZ::Base::RectangleF::op_Implicit(map->GetField_i_i(posX, posY))); (__t2->Bounciness = 0.25f); (__t2->Drag = 0.85f); return __t2; }()));
    (this->_fieldRect = ::ProjectZ::Base::RectangleF::op_Implicit(map->GetField_i_i(posX, posY)));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateIdle = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0();
    stateIdle->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerRandomTime>())->__ctor(([&]() { auto __t4 = this; return ::System::Delegate<void()>::Method((intptr_t)525, __t4, [__t4]() -> void { __t4->ChangeDirection(); }); }()), 250, 500)));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* statePong = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t5 = this; return ::System::Delegate<void()>::Method((intptr_t)526, __t5, [__t5]() -> void { __t5->UpdatePong(); }); }()));
    statePong->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown>())->__ctor(1100, static_cast<::System::Delegate<void(double)>*>(nullptr), ([&]() { auto __t6 = this; return ::System::Delegate<void()>::Method((intptr_t)527, __t6, [__t6]() -> void { __t6->Explode(); }); }()), true)));
    statePong->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown>())->__ctor(750, static_cast<::System::Delegate<void(double)>*>(nullptr), ([&]() { auto __t7 = this; return ::System::Delegate<void()>::Method((intptr_t)528, __t7, [__t7]() -> void { __t7->StartBlinking(); }); }()), true)));
    (this->_aiComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AiComponent>())->__ctor());
    this->_aiComponent->States->Add(__S(96), stateIdle);
    this->_aiComponent->States->Add(__S(1076), statePong);
    (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiFallState>())->__ctor(this->_aiComponent, this->_body, ([&]() { auto __t8 = this; return ::System::Delegate<void()>::Method((intptr_t)529, __t8, [__t8]() -> void { __t8->OnHoleAbsorb(); }); }()), static_cast<::System::Delegate<void()>*>(nullptr), 600);
    (this->_damageState = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiDamageState* { auto __t9 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiDamageState>())->__ctor(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this), this->_body, this->_aiComponent, sprite, this->_lives, this->_dropIndex, false, true, 396); (__t9->SpawnPowerups = false); return __t9; }()));
    this->_aiComponent->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((this->_damageCooldown = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerSwitch>())->__ctor(250))));
    this->_aiComponent->ChangeState(__S(96), false);
    this->ChangeDirection();
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* damageBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, -3.0f, -8.0f, 0.0f, 6.0f, 6.0f, 4.0f, false);
    (this->_pongCollider = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, -6.0f, -12.0f, 0.0f, 12.0f, 11.0f, 8.0f, false));
    ([&]() { auto __t10 = ::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent::Index; auto __t11 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_damageField = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent>())->__ctor(damageBox, ::ProjectZ::InGame::Things::HitType::Enemy, 4))); this->AddComponent(__t10, __t11); }());
    ([&]() { auto __t12 = ::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent::Index; auto __t13 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_hitComponent = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent* { auto __t15 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent>())->__ctor(this->_body->BodyBox, ([&]() { auto __t14 = this; return ::System::Delegate<::ProjectZ::InGame::Things::Values_HitCollision(::ProjectZ::InGame::GameObjects::Base::GameObject*, ::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::Things::HitType, int32_t, bool)>::Method((intptr_t)530, __t14, [__t14](::ProjectZ::InGame::GameObjects::Base::GameObject* __a0, ::Microsoft::Xna::Framework::Vector2 __a1, ::ProjectZ::InGame::Things::HitType __a2, int32_t __a3, bool __a4) -> ::ProjectZ::InGame::Things::Values_HitCollision { return __t14->OnHit(__a0, __a1, __a2, __a3, __a4); }); }())); (__t15->BombMultiplier = true); return __t15; }()))); this->AddComponent(__t12, __t13); }());
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_body));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::AiComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_aiComponent));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BaseAnimationComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(animationComponent));
    ([&]() { auto __t16 = ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent::Index; auto __t17 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_pushComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent>())->__ctor_CBox_PushableTemplate(this->_body->BodyBox, ([&]() { auto __t18 = this; return ::System::Delegate<bool(::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType)>::Method((intptr_t)531, __t18, [__t18](::Microsoft::Xna::Framework::Vector2 __a0, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType __a1) -> bool { return __t18->OnPush(__a0, __a1); }); }())))); this->AddComponent(__t16, __t17); }());
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawComponent>())->__ctor_BodyComponent_CSprite_i(this->_body, sprite, ::ProjectZ::InGame::Things::Values::LayerPlayer)));
    ([&]() { auto __t19 = ::ProjectZ::InGame::GameObjects::Base::Components::DrawShadowComponent::Index; auto __t20 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::DrawShadowCSpriteComponent* { auto __t21 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DrawShadowCSpriteComponent>())->__ctor(sprite); (__t21->Height = ::System::Nullable<float>((float)(1.0f))); (__t21->Rotation = ::System::Nullable<float>((float)(0.1f))); return __t21; }())); this->AddComponent(__t19, __t20); }());
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyBombite::Reset() -> void {
    (this->_damageField->IsActive = true);
    (this->_hitComponent->IsActive = true);
    (this->_pushComponent->IsActive = true);
    this->_animator->Play_s(__S(96));
    this->_aiComponent->ChangeState(__S(96), false);
    this->_aiComponent->ChangeState(__S(96), false);
    (this->_body->VelocityTarget = ::Microsoft::Xna::Framework::Vector2::get_Zero());
    (this->_animator->SpeedMultiplier = 1.0f);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyBombite::UpdatePong() -> void {
    ::ProjectZ::InGame::Things::Values_HitCollision hitReturn = this->Map->Objects->Hit_GameObject_Vector2_Box_HitType_i_b_b(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this), (this->_pongCollider->Box).get_Center(), this->_pongCollider->Box, ::ProjectZ::InGame::Things::HitType::Bomb, 2, false, true);
    if ((hitReturn == ::ProjectZ::InGame::Things::Values_HitCollision::Enemy))
    {
        this->Explode();
    }
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyBombite::ChangeDirection() -> void {
    (this->_direction = ::ProjectZ::Game1::RandomNumber->Next(0, 4));
    (this->_body->VelocityTarget = (::ProjectZ::InGame::GameObjects::Base::AnimationHelper::DirectionOffset->at(this->_direction) * 0.5f));
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyBombite::StartBlinking() -> void {
    if ((!this->_powderHit))
    {
        this->_damageState->SetDamageState(true);
    }
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyBombite::Explode() -> void {
    ::ProjectZ::InGame::GameObjects::Things::ObjBomb* objExplosion = ([&]() -> ::ProjectZ::InGame::GameObjects::Things::ObjBomb* { auto __t1 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Things::ObjBomb>())->__ctor(this->Map, this->EntityPosition->get_X(), this->EntityPosition->get_Y(), false, false, 1500, 1.75f); (__t1->DamageEnemies = true); return __t1; }());
    objExplosion->Explode();
    this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(objExplosion));
    this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Enemies::EnemyBombiteRespawner>())->__ctor(this->Map, (static_cast<int32_t>(this->ResetPosition->get_X()) - 8), (static_cast<int32_t>(this->ResetPosition->get_Y()) - 16), this->_fieldRect, false)));
    this->Map->Objects->DeleteObjects->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyBombite::OnPush(::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType type) -> bool {
    if ((type == ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType::Impact))
    {
        (this->_body->Velocity = ::Microsoft::Xna::Framework::Vector3(((direction).X * 2.5f), ((direction).Y * 2.5f), (this->_body->Velocity).Z));
    }
    return true;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyBombite::OnCollision(::ProjectZ::InGame::Things::Values_BodyCollision direction) -> void {
    if (::System::String::op_Equality(this->_aiComponent->CurrentStateId, __S(1076)))
    {
        ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(194), true, 1.0f, 0.0f, false, 0.0f);
        if (((direction & ::ProjectZ::InGame::Things::Values_BodyCollision::Horizontal) != static_cast<::ProjectZ::InGame::Things::Values_BodyCollision>(0)))
        {
            ((this->_body->VelocityTarget).X = (-(this->_body->VelocityTarget).X));
        }
        else
        {
            if (((direction & ::ProjectZ::InGame::Things::Values_BodyCollision::Vertical) != static_cast<::ProjectZ::InGame::Things::Values_BodyCollision>(0)))
            {
                ((this->_body->VelocityTarget).Y = (-(this->_body->VelocityTarget).Y));
            }
        }
    }
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyBombite::OnHoleAbsorb() -> void {
    (this->_animator->SpeedMultiplier = 3.0f);
    this->_animator->Play_s(__S(96));
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyBombite::OnHit(::ProjectZ::InGame::GameObjects::Base::GameObject* gameObject, ::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::Things::HitType hitType, int32_t damage, bool pieceOfPower) -> ::ProjectZ::InGame::Things::Values_HitCollision {
    if ((hitType == ::ProjectZ::InGame::Things::HitType::MagicPowder))
    {
        (this->_powderHit = true);
        (this->_body->VelocityTarget = ::Microsoft::Xna::Framework::Vector2::get_Zero());
        this->_animator->Play_s(__S(677));
        this->_aiComponent->ChangeState(__S(1076), false);
        return ::ProjectZ::InGame::Things::Values_HitCollision::Enemy;
    }
    if (((!this->_damageCooldown->State) || (static_cast<::System::Object*>(gameObject) == static_cast<::System::Object*>(this))))
    {
        return ::ProjectZ::InGame::Things::Values_HitCollision::None;
    }
    this->_damageCooldown->Reset();
    if ((((hitType & ::ProjectZ::InGame::Things::HitType::Bomb) != static_cast<::ProjectZ::InGame::Things::HitType>(0)) && (!(dynamic_cast<::ProjectZ::InGame::GameObjects::Enemies::EnemyBombite*>(gameObject) != nullptr))))
    {
        return this->_damageState->OnHit(gameObject, direction, hitType, damage, pieceOfPower);
    }
    (this->_body->VelocityTarget = (direction * 3.0f));
    this->_animator->Play_s(__S(677));
    this->_aiComponent->ChangeState(__S(1076), false);
    (this->_body->FieldRectangle = ::ProjectZ::Base::RectangleF::Empty);
    if (((hitType & ::ProjectZ::InGame::Things::HitType::Bomb) != static_cast<::ProjectZ::InGame::Things::HitType>(0)))
    {
        return ::ProjectZ::InGame::Things::Values_HitCollision::Enemy;
    }
    else
    {
        return ::ProjectZ::InGame::Things::Values_HitCollision::None;
    }
}

// ---- EnemyFlameFountain.cs
auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyFlameFountain::__ctor_0() -> ::ProjectZ::InGame::GameObjects::Enemies::EnemyFlameFountain* {
    this->_light = ::ProjectZ::InGame::GameObjects::Enemies::EnemyFlameFountain_LightSettings{};
    this->sprite_shader = true;
    this->light_source = true;
    this->light_red = 255;
    this->light_grn = 200;
    this->light_blu = 200;
    this->light_bright = 0.35f;
    this->light_size = 32;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_s(__S(1144));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyFlameFountain::__ctor_Map_i_i(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY) -> ::ProjectZ::InGame::GameObjects::Enemies::EnemyFlameFountain* {
    this->_light = ::ProjectZ::InGame::GameObjects::Enemies::EnemyFlameFountain_LightSettings{};
    this->sprite_shader = true;
    this->light_source = true;
    this->light_red = 255;
    this->light_grn = 200;
    this->light_blu = 200;
    this->light_bright = 0.35f;
    this->light_size = 32;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    ::System::String* modFile = ::System::IO::Path::Combine(::ProjectZ::InGame::Things::Values::get_PathLAHDMods(), __S(1145));
    ::ProjectZ::InGame::Things::ModFile::Parse(modFile, static_cast<::System::Object*>(this));
    ((this->_light).Shader = this->sprite_shader);
    ((this->_light).Enabled = this->light_source);
    ((this->_light).Red = this->light_red);
    ((this->_light).Green = this->light_grn);
    ((this->_light).Blue = this->light_blu);
    ((this->_light).Brightness = this->light_bright);
    ((this->_light).Size = this->light_size);
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>((posX + 8)), static_cast<float>((posY + 8)), 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(-8, -8, 16, 16));
    (this->CanReset = false);
    (this->_animator = ::ProjectZ::InGame::SaveLoad::AnimatorSaveLoad::LoadAnimator(__S(1146), false));
    this->_animator->Play_s(__S(96));
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite* sprite = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_CPosition(this->EntityPosition);
    ::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent* animationComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent>())->__ctor(this->_animator, sprite, ::Microsoft::Xna::Framework::Vector2(-8.0f, -8.0f));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent>())->__ctor_UpdateTemplate(([&]() { auto __t1 = this; return ::System::Delegate<void()>::Method((intptr_t)685, __t1, [__t1]() -> void { __t1->Update(); }); }()))));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BaseAnimationComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(animationComponent));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DrawCSpriteComponent>())->__ctor(sprite, ::ProjectZ::InGame::Things::Values::LayerBottom)));
    this->Map->Objects->RegisterAlwaysAnimateObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyFlameFountain::Update() -> void {
    if (((this->_animator->get_CurrentFrameIndex() == 1) && (this->_lastFrameIndex == 0)))
    {
        this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Enemies::EnemyFlameFountainFireball>())->__ctor(this->Map, ::Microsoft::Xna::Framework::Vector2(this->EntityPosition->get_X(), (this->EntityPosition->get_Y() + 8.0f)), ::Microsoft::Xna::Framework::Vector2(0.0f, 1.0f), this->_light)));
    }
    (this->_lastFrameIndex = this->_animator->get_CurrentFrameIndex());
}

// ---- EnemyGel.cs
auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyGel::__ctor_0() -> ::ProjectZ::InGame::GameObjects::Enemies::EnemyGel* {
    this->_lives = ::ProjectZ::InGame::GameObjects::EnemyLives::Gel;
    this->_dropIndex = 2;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_s(__S(1158));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyGel::__ctor_Map_i_i(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY) -> ::ProjectZ::InGame::GameObjects::Enemies::EnemyGel* {
    this->_lives = ::ProjectZ::InGame::GameObjects::EnemyLives::Gel;
    this->_dropIndex = 2;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    this->set_IsVisible(false);
    (this->Tags = ::ProjectZ::InGame::Things::Values_GameObjectTag::Enemy);
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>((posX + 8)), static_cast<float>((posY + 16)), 0.0f));
    (this->ResetPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>((posX + 8)), static_cast<float>((posY + 16)), 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(-4, -12, 7, 17));
    (this->CanReset = true);
    (this->OnReset = ([&]() { auto __t1 = this; return ::System::Delegate<void()>::Method((intptr_t)710, __t1, [__t1]() -> void { __t1->Reset(); }); }()));
    (this->_animator = ::ProjectZ::InGame::SaveLoad::AnimatorSaveLoad::LoadAnimator(__S(1159), false));
    this->_animator->Play_s(__S(7));
    (this->_sprite = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_CPosition(this->EntityPosition));
    (this->_animatorComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent>())->__ctor(this->_animator, this->_sprite, ::Microsoft::Xna::Framework::Vector2(-4.0f, -7.0f)));
    (this->_invulnerable = true);
    (this->_timerOffset = ::ProjectZ::Game1::RandomNumber->Next(0, 1000));
    (this->_body = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent* { auto __t2 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent>())->__ctor(this->EntityPosition, -3, -7, 6, 8, 8); (__t2->FieldRectangle = ::ProjectZ::Base::RectangleF::op_Implicit(map->GetField_i_i(posX, posY))); (__t2->Gravity = -0.2f); (__t2->CollisionTypes = static_cast<::ProjectZ::InGame::Things::Values_CollisionTypes>(1048577)); (__t2->AvoidTypes = static_cast<::ProjectZ::InGame::Things::Values_CollisionTypes>(130)); return __t2; }()));
    (this->_grabX = ::ProjectZ::Game1::RandomNumber->Next(90, 110));
    (this->_grabY = ::ProjectZ::Game1::RandomNumber->Next(25, 40));
    (this->_aiComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AiComponent>())->__ctor());
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateInit = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0();
    stateInit->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown>())->__ctor(100, static_cast<::System::Delegate<void(double)>*>(nullptr), ([&]() { auto __t3 = this; return ::System::Delegate<void()>::Method((intptr_t)711, __t3, [__t3]() -> void { __t3->EndIdle(); }); }()), true)));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateIdle = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t4 = this; return ::System::Delegate<void()>::Method((intptr_t)712, __t4, [__t4]() -> void { __t4->UpdateIdle(); }); }()));
    stateIdle->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown>())->__ctor(200, static_cast<::System::Delegate<void(double)>*>(nullptr), ([&]() { auto __t5 = this; return ::System::Delegate<void()>::Method((intptr_t)711, __t5, [__t5]() -> void { __t5->EndIdle(); }); }()), true)));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateWalking = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t6 = this; return ::System::Delegate<void()>::Method((intptr_t)713, __t6, [__t6]() -> void { __t6->UpdateWalking(); }); }()));
    stateWalking->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerRandomTime>())->__ctor(([&]() { auto __t7 = this; return ::System::Delegate<void()>::Method((intptr_t)714, __t7, [__t7]() -> void { __t7->EndWalking(); }); }()), 100, 150)));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateShaking = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t8 = this; return ::System::Delegate<void()>::Method((intptr_t)715, __t8, [__t8]() -> void { __t8->UpdateShaking(); }); }()));
    stateShaking->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown>())->__ctor(1000, static_cast<::System::Delegate<void(double)>*>(nullptr), ([&]() { auto __t9 = this; return ::System::Delegate<void()>::Method((intptr_t)716, __t9, [__t9]() -> void { __t9->EndShaking(); }); }()), true)));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateJumping = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t10 = this; return ::System::Delegate<void()>::Method((intptr_t)717, __t10, [__t10]() -> void { __t10->UpdateJumping(); }); }()));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateGrabbing = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t11 = this; return ::System::Delegate<void()>::Method((intptr_t)718, __t11, [__t11]() -> void { __t11->UpdateGrabbing(); }); }()));
    stateGrabbing->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerRandomTime>())->__ctor(([&]() { auto __t12 = this; return ::System::Delegate<void()>::Method((intptr_t)719, __t12, [__t12]() -> void { __t12->EndGrabbing(); }); }()), 1500, 2500)));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateGrabbingRelease = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t13 = this; return ::System::Delegate<void()>::Method((intptr_t)717, __t13, [__t13]() -> void { __t13->UpdateJumping(); }); }()));
    this->_aiComponent->States->Add(__S(755), stateInit);
    this->_aiComponent->States->Add(__S(96), stateIdle);
    this->_aiComponent->States->Add(__S(1049), stateWalking);
    this->_aiComponent->States->Add(__S(711), stateShaking);
    this->_aiComponent->States->Add(__S(940), stateJumping);
    this->_aiComponent->States->Add(__S(1160), stateGrabbing);
    this->_aiComponent->States->Add(__S(1161), stateGrabbingRelease);
    (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiFallState>())->__ctor(this->_aiComponent, this->_body, static_cast<::System::Delegate<void()>*>(nullptr), static_cast<::System::Delegate<void()>*>(nullptr), 100);
    (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiDeepWaterState>())->__ctor(this->_body);
    (this->_damageState = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiDamageState* { auto __t14 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiDamageState>())->__ctor(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this), this->_body, this->_aiComponent, this->_sprite, this->_lives, this->_dropIndex, true, true, 396); (__t14->OnBurn = ([&]() { auto __t15 = this; return ::System::Delegate<void()>::Method((intptr_t)720, __t15, [__t15]() -> void { __t15->OnBurn(); }); }())); return __t14; }()));
    this->_aiComponent->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((this->_grabCooldown = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerSwitch>())->__ctor(2000))));
    this->_aiComponent->ChangeState(__S(755), false);
    ([&]() { auto __t16 = ::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent::Index; auto __t17 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_hitComponent = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent* { auto __t19 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent>())->__ctor(this->_body->BodyBox, ([&]() { auto __t18 = this; return ::System::Delegate<::ProjectZ::InGame::Things::Values_HitCollision(::ProjectZ::InGame::GameObjects::Base::GameObject*, ::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::Things::HitType, int32_t, bool)>::Method((intptr_t)721, __t18, [__t18](::ProjectZ::InGame::GameObjects::Base::GameObject* __a0, ::Microsoft::Xna::Framework::Vector2 __a1, ::ProjectZ::InGame::Things::HitType __a2, int32_t __a3, bool __a4) -> ::ProjectZ::InGame::Things::Values_HitCollision { return __t18->OnHit(__a0, __a1, __a2, __a3, __a4); }); }())); (__t19->BoomerangMultiplier = true); return __t19; }()))); this->AddComponent(__t16, __t17); }());
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::ObjectCollisionComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::ObjectCollisionComponent>())->__ctor_CRectangle_ObjectCollisionTemplate((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CRectangle>())->__ctor_CPosition_Rectangle_b(this->EntityPosition, ::Microsoft::Xna::Framework::Rectangle(-3, -7, 6, 8), false), ([&]() { auto __t20 = this; return ::System::Delegate<void(::ProjectZ::InGame::GameObjects::Base::GameObject*)>::Method((intptr_t)722, __t20, [__t20](::ProjectZ::InGame::GameObjects::Base::GameObject* __a0) -> void { __t20->OnPlayerCollision(__a0); }); }()))));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::AiComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_aiComponent));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_body));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BaseAnimationComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_animatorComponent));
    ([&]() { auto __t21 = ::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index; auto __t22 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_bodyDrawComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawComponent>())->__ctor_BodyComponent_CSprite_i(this->_body, this->_sprite, ::ProjectZ::InGame::Things::Values::LayerPlayer))); this->AddComponent(__t21, __t22); }());
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawShadowComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawShadowComponent>())->__ctor(this->_body, this->_sprite)));
    ([&]() { auto __t23 = ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent::Index; auto __t24 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_pushComponent = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent* { auto __t26 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent>())->__ctor_CBox_PushableTemplate(this->_body->BodyBox, ([&]() { auto __t25 = this; return ::System::Delegate<bool(::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType)>::Method((intptr_t)723, __t25, [__t25](::Microsoft::Xna::Framework::Vector2 __a0, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType __a1) -> bool { return __t25->OnPush(__a0, __a1); }); }())); (__t26->RepelMultiplier = 2.25f); return __t26; }()))); this->AddComponent(__t23, __t24); }());
    (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Things::ObjSpriteShadow>())->__ctor_Map_GameObject_i_s(map, static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this), ::ProjectZ::InGame::Things::Values::LayerPlayer, __S(1162));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyGel::Reset() -> void {
    if ((this->get_IsActive() && this->WasSpawned))
    {
        ::System::Collections::Generic::List<::ProjectZ::InGame::GameObjects::Base::GameObject*>* enemyTriggers = ::System::gc_new<::System::Collections::Generic::List<::ProjectZ::InGame::GameObjects::Base::GameObject*>>();
        if (((((static_cast<::System::Object*>(this->OtherGel) != static_cast<::System::Object*>(nullptr)) && (!this->IsDead)) && (!this->OtherGel->IsDead)) && this->IsMainGel))
        {
            ::ProjectZ::InGame::GameObjects::Enemies::EnemyRedZol* newZol = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Enemies::EnemyRedZol>())->__ctor_Map_i_i(this->Map, static_cast<int32_t>((this->ZolRespawnPos).X), static_cast<int32_t>((this->ZolRespawnPos).Y));
            this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(newZol));
            this->Map->Objects->GetGameObjectsWithTag(enemyTriggers, ::ProjectZ::InGame::Things::Values_GameObjectTag::Utility, static_cast<int32_t>((this->_body->FieldRectangle).X), static_cast<int32_t>((this->_body->FieldRectangle).Y), static_cast<int32_t>((this->_body->FieldRectangle).Width), static_cast<int32_t>((this->_body->FieldRectangle).Height));
            for (::ProjectZ::InGame::GameObjects::Base::GameObject* trigger : ::System::iter(*(enemyTriggers)))
            {
                ::ProjectZ::InGame::GameObjects::Things::ObjEnemyTrigger* etrig{};
                if ((((etrig = dynamic_cast<::ProjectZ::InGame::GameObjects::Things::ObjEnemyTrigger*>(trigger)) != nullptr)))
                {
                    etrig->EnemyTriggerList->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(newZol));
                    newZol->AddToEnemyTriggerGroup(etrig);
                }
            }
        }
        this->set_IsActive(false);
        (this->_sprite->IsVisible = false);
        (this->_damageState->IsActive = false);
        this->Map->Objects->DeleteObjects->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
    }
    (this->_hitComponent->IsActive = true);
    (this->_pushComponent->IsActive = true);
    this->_aiComponent->ChangeState(__S(96), false);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyGel::OnBurn() -> void {
    this->_animator->Pause();
    (this->_hitComponent->IsActive = false);
    (this->_pushComponent->IsActive = false);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyGel::OnPush(::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType type) -> bool {
    if ((type != ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType::Impact))
    {
        return false;
    }
    return true;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyGel::InitSpawn() -> void {
    ((this->_body->Velocity).Z = 2.0f);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyGel::UpdateIdle() -> void {
    this->set_IsVisible(this->get_IsActive());
    (this->_body->VelocityTarget = ::Microsoft::Xna::Framework::Vector2::get_Zero());
    this->_animator->Play_s(::System::Prim<int32_t>::ToString(this->_dir));
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyGel::EndIdle() -> void {
    (this->_invulnerable = false);
    if ((!(this->_body->FieldRectangle).Contains_Vector2(::ProjectZ::InGame::Map::MapManager::ObjLink->get_CenterPosition())))
    {
        this->_aiComponent->ChangeState(__S(96), false);
        return;
    }
    this->_aiComponent->ChangeState(__S(1049), false);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyGel::UpdateWalking() -> void {
    ::Microsoft::Xna::Framework::Vector2 vecDirection = ::Microsoft::Xna::Framework::Vector2((::ProjectZ::InGame::Map::MapManager::ObjLink->get_PosX() - this->EntityPosition->get_X()), (::ProjectZ::InGame::Map::MapManager::ObjLink->get_PosY() - this->EntityPosition->get_Y()));
    if ((vecDirection != ::Microsoft::Xna::Framework::Vector2::get_Zero()))
    {
        (vecDirection).Normalize();
    }
    (this->_dir = (((vecDirection).X < 0.0f) ? -1 : 1));
    this->_animator->Play_s(::System::Prim<int32_t>::ToString((-this->_dir)));
    (this->_body->VelocityTarget = (vecDirection * 0.5f));
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyGel::EndWalking() -> void {
    if ((::ProjectZ::Game1::RandomNumber->Next(0, 10) == 0))
    {
        this->_aiComponent->ChangeState(__S(711), false);
    }
    else
    {
        this->_aiComponent->ChangeState(__S(96), false);
    }
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyGel::UpdateShaking() -> void {
    (this->_body->VelocityTarget = ::Microsoft::Xna::Framework::Vector2::get_Zero());
    ((this->_animatorComponent->SpriteOffset).X = (-4.0f + static_cast<float>(::System::Math::Sin(((::ProjectZ::Game1::TotalGameTime + static_cast<double>(this->_timerOffset)) / 25.0)))));
    this->_animatorComponent->UpdateSprite();
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyGel::EndShaking() -> void {
    this->_aiComponent->ChangeState(__S(940), false);
    ((this->_animatorComponent->SpriteOffset).X = -4.0f);
    ::Microsoft::Xna::Framework::Vector2 vecDirection = ::Microsoft::Xna::Framework::Vector2((::ProjectZ::InGame::Map::MapManager::ObjLink->get_PosX() - this->EntityPosition->get_X()), (::ProjectZ::InGame::Map::MapManager::ObjLink->get_PosY() - this->EntityPosition->get_Y()));
    if ((vecDirection != ::Microsoft::Xna::Framework::Vector2::get_Zero()))
    {
        (vecDirection).Normalize();
    }
    (this->_body->VelocityTarget = (vecDirection * 1.25f));
    ((this->_body->Velocity).Z = 1.25f);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyGel::UpdateJumping() -> void {
    (this->_invulnerable = false);
    if (this->_body->IsGrounded)
    {
        (this->_body->VelocityTarget = ::Microsoft::Xna::Framework::Vector2::get_Zero());
        this->_aiComponent->ChangeState(__S(96), false);
    }
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyGel::UpdateGrabbing() -> void {
    this->EntityPosition->Set_CPosition(::ProjectZ::InGame::Map::MapManager::ObjLink->EntityPosition);
    ::ProjectZ::InGame::Map::MapManager::ObjLink->SlowDown(0.5f);
    (::ProjectZ::InGame::Map::MapManager::ObjLink->DisableItems = true);
    (this->_bodyDrawComponent->Layer = ::ProjectZ::InGame::Things::Values::LayerTop);
    this->_animator->Play_s(::System::Prim<int32_t>::ToString(this->_dir));
    ((this->_animatorComponent->SpriteOffset).X = (-4.0f + (static_cast<float>(::System::Math::Sin(((::ProjectZ::Game1::TotalGameTime + static_cast<double>(this->_timerOffset)) / static_cast<double>(this->_grabX)))) * 3.5f)));
    ((this->_animatorComponent->SpriteOffset).Y = (-9.0f + (static_cast<float>(::System::Math::Sin(((::ProjectZ::Game1::TotalGameTime + static_cast<double>(this->_timerOffset)) / static_cast<double>(this->_grabY)))) * 1.5f)));
    this->_animatorComponent->UpdateSprite();
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyGel::EndGrabbing() -> void {
    float angle = ((static_cast<float>(::ProjectZ::Game1::RandomNumber->Next(-100, 100)) / 200.0f) * 3.1415927f);
    ::Microsoft::Xna::Framework::Vector2 vecDirection = ::Microsoft::Xna::Framework::Vector2(static_cast<float>(::System::Math::Sin(static_cast<double>(angle))), (-static_cast<float>(::System::Math::Cos(static_cast<double>(angle)))));
    (this->_body->VelocityTarget = vecDirection);
    ((this->_body->Velocity).Z = 1.5f);
    ((this->_animatorComponent->SpriteOffset).X = -4.0f);
    ((this->_animatorComponent->SpriteOffset).Y = -7.0f);
    (this->_bodyDrawComponent->Layer = ::ProjectZ::InGame::Things::Values::LayerPlayer);
    this->_aiComponent->ChangeState(__S(1161), false);
    this->_grabCooldown->Reset();
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyGel::OnPlayerCollision(::ProjectZ::InGame::GameObjects::Base::GameObject* gameObject) -> void {
    if ((((this->_grabCooldown->State && !::System::String::op_Equality(this->_aiComponent->CurrentStateId, __S(1160))) && !::System::String::op_Equality(this->_aiComponent->CurrentStateId, __S(1161))) && !::System::String::op_Equality(this->_aiComponent->CurrentStateId, __S(679))))
    {
        this->_aiComponent->ChangeState(__S(1160), false);
    }
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyGel::SetOtherGel(::ProjectZ::InGame::GameObjects::Enemies::EnemyGel* otherGel, bool isMainGel, ::Microsoft::Xna::Framework::Vector2 zolPos) -> void {
    (this->WasSpawned = true);
    (this->OtherGel = otherGel);
    (this->IsMainGel = isMainGel);
    (this->ZolRespawnPos = zolPos);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyGel::OnHit(::ProjectZ::InGame::GameObjects::Base::GameObject* originObject, ::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::Things::HitType hitType, int32_t damage, bool pieceOfPower) -> ::ProjectZ::InGame::Things::Values_HitCollision {
    if (this->_invulnerable)
    {
        return ::ProjectZ::InGame::Things::Values_HitCollision::None;
    }
    if (::System::String::op_Equality(this->_aiComponent->CurrentStateId, __S(1160)))
    {
        return ::ProjectZ::InGame::Things::Values_HitCollision::None;
    }
    if (((hitType & ::ProjectZ::InGame::Things::HitType::AnySword) != static_cast<::ProjectZ::InGame::Things::HitType>(0)))
    {
        this->_damageState->set_CooldownTime(0);
        (this->_damageState->MoveBody = false);
    }
    (this->IsDead = true);
    (this->_body->VelocityTarget = ::Microsoft::Xna::Framework::Vector2::get_Zero());
    return this->_damageState->OnHit(originObject, direction, hitType, damage, pieceOfPower);
}

// ---- EnemyPincer.cs
auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyPincer::__ctor_0() -> ::ProjectZ::InGame::GameObjects::Enemies::EnemyPincer* {
    this->_tailRectangle = ::Microsoft::Xna::Framework::Rectangle(184, 124, 8, 8);
    this->_lives = ::ProjectZ::InGame::GameObjects::EnemyLives::Pincer;
    this->_dropIndex = 1;
    this->_offsetY = 4;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_s(__S(1250));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyPincer::__ctor_Map_i_i(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY) -> ::ProjectZ::InGame::GameObjects::Enemies::EnemyPincer* {
    this->_tailRectangle = ::Microsoft::Xna::Framework::Rectangle(184, 124, 8, 8);
    this->_lives = ::ProjectZ::InGame::GameObjects::EnemyLives::Pincer;
    this->_dropIndex = 1;
    this->_offsetY = 4;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->Tags = ::ProjectZ::InGame::Things::Values_GameObjectTag::Enemy);
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>((posX + 8)), static_cast<float>((posY + 8)), 0.0f));
    (this->ResetPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>((posX + 8)), static_cast<float>((posY + 8)), 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(-32, -32, 64, 64));
    (this->CanReset = true);
    (this->OnReset = ([&]() { auto __t1 = this; return ::System::Delegate<void()>::Method((intptr_t)1035, __t1, [__t1]() -> void { __t1->Reset(); }); }()));
    (this->_spawnPosition = ::Microsoft::Xna::Framework::Vector2(this->EntityPosition->get_X(), this->EntityPosition->get_Y()));
    (this->_animator = ::ProjectZ::InGame::SaveLoad::AnimatorSaveLoad::LoadAnimator(__S(1251), false));
    this->_animator->Play_s(__S(1252));
    (this->_sprite = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite* { auto __t2 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_CPosition(this->EntityPosition); (__t2->IsVisible = false); return __t2; }()));
    ::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent* animationComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent>())->__ctor(this->_animator, this->_sprite, ::Microsoft::Xna::Framework::Vector2(-8.0f, -8.0f));
    (this->_body = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent* { auto __t3 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent>())->__ctor(this->EntityPosition, -6, -6, 12, 12, 8); (__t3->MoveCollision = ([&]() { auto __t4 = this; return ::System::Delegate<void(::ProjectZ::InGame::Things::Values_BodyCollision)>::Method((intptr_t)1036, __t4, [__t4](::ProjectZ::InGame::Things::Values_BodyCollision __a0) -> void { __t4->OnMoveCollision(__a0); }); }())); (__t3->CollisionTypes = ::ProjectZ::InGame::Things::Values_CollisionTypes::Field); (__t3->Drag = 0.75f); (__t3->FieldRectangle = ::ProjectZ::Base::RectangleF::op_Implicit(map->GetField_i_i(posX, posY))); (__t3->IgnoreHoles = true); (__t3->IgnoreInsideCollision = false); (__t3->InsideCollisionEscape = 0.5f); return __t3; }()));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateWaiting = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t5 = this; return ::System::Delegate<void()>::Method((intptr_t)1037, __t5, [__t5]() -> void { __t5->UpdateWaiting(); }); }()));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateSpawning = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(static_cast<::System::Delegate<void()>*>(nullptr));
    stateSpawning->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown>())->__ctor(1000, static_cast<::System::Delegate<void(double)>*>(nullptr), ([&]() { auto __t6 = this; return ::System::Delegate<void()>::Method((intptr_t)1038, __t6, [__t6]() -> void { __t6->ToAttack(); }); }()), true)));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateAttacking = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t7 = this; return ::System::Delegate<void()>::Method((intptr_t)1039, __t7, [__t7]() -> void { __t7->UpdateAttack(); }); }()));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateAttackWait = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(static_cast<::System::Delegate<void()>*>(nullptr));
    stateAttackWait->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown>())->__ctor(1000, static_cast<::System::Delegate<void(double)>*>(nullptr), ([&]() { auto __t8 = this; return ::System::Delegate<void()>::Method((intptr_t)1040, __t8, [__t8]() -> void { __t8->ToRetract(); }); }()), true)));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateRetract = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t9 = this; return ::System::Delegate<void()>::Method((intptr_t)1041, __t9, [__t9]() -> void { __t9->UpdateRetract(); }); }()));
    (this->_aiComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AiComponent>())->__ctor());
    this->_aiComponent->States->Add(__S(708), stateWaiting);
    this->_aiComponent->States->Add(__S(723), stateSpawning);
    this->_aiComponent->States->Add(__S(1090), stateAttacking);
    this->_aiComponent->States->Add(__S(1253), stateAttackWait);
    this->_aiComponent->States->Add(__S(1254), stateRetract);
    (this->_damageState = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiDamageState* { auto __t10 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiDamageState>())->__ctor(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this), this->_body, this->_aiComponent, this->_sprite, this->_lives, this->_dropIndex, false, true, 396); (__t10->OnBurn = ([&]() { auto __t11 = this; return ::System::Delegate<void()>::Method((intptr_t)1042, __t11, [__t11]() -> void { __t11->OnBurn(); }); }())); (__t10->HitMultiplierX = 1.5f); (__t10->HitMultiplierY = 1.5f); return __t10; }()));
    (this->_aiStunnedState = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiStunnedState* { auto __t12 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiStunnedState>())->__ctor(this->_body, this->_aiComponent, animationComponent, 3300, 900); (__t12->OnStun = ([&]() { auto __t13 = this; return ::System::Delegate<void()>::Method((intptr_t)1043, __t13, [__t13]() -> void { __t13->OnStun(); }); }())); (__t12->OnStunRelease = ([&]() { auto __t14 = this; return ::System::Delegate<void()>::Method((intptr_t)1044, __t14, [__t14]() -> void { __t14->OnStunRelease(); }); }())); return __t12; }()));
    (this->_aiStunnedState->StunKnockbackSpeed = 0.0f);
    this->_aiComponent->ChangeState(__S(708), false);
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* damageBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, -3.0f, -3.0f, 0.0f, 6.0f, 6.0f, 4.0f, false);
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* hittableBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, -7.0f, -7.0f, 0.0f, 14.0f, 14.0f, 8.0f, false);
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::AiComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_aiComponent));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BaseAnimationComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(animationComponent));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_body));
    ([&]() { auto __t15 = ::ProjectZ::InGame::GameObjects::Base::Components::CarriableComponent::Index; auto __t16 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_carriableComponent = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::CarriableComponent* { auto __t20 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::CarriableComponent>())->__ctor((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CRectangle>())->__ctor_CPosition_Rectangle_b(this->EntityPosition, ::Microsoft::Xna::Framework::Rectangle(-6, -12, 12, 12), false), ([&]() { auto __t17 = this; return ::System::Delegate<::Microsoft::Xna::Framework::Vector3()>::Method((intptr_t)1045, __t17, [__t17]() -> ::Microsoft::Xna::Framework::Vector3 { return __t17->CarryInit(); }); }()), ([&]() { auto __t18 = this; return ::System::Delegate<bool(::Microsoft::Xna::Framework::Vector3)>::Method((intptr_t)1046, __t18, [__t18](::Microsoft::Xna::Framework::Vector3 __a0) -> bool { return __t18->CarryUpdate(__a0); }); }()), ([&]() { auto __t19 = this; return ::System::Delegate<void(::Microsoft::Xna::Framework::Vector2)>::Method((intptr_t)1047, __t19, [__t19](::Microsoft::Xna::Framework::Vector2 __a0) -> void { __t19->CarryThrow(__a0); }); }())); (__t20->IsInstant = true); (__t20->StartGrabbing = ([&]() { auto __t21 = this; return ::System::Delegate<void()>::Method((intptr_t)1048, __t21, [__t21]() -> void { __t21->StartGrabbing(); }); }())); (__t20->IsActive = false); return __t20; }()))); this->AddComponent(__t15, __t16); }());
    ([&]() { auto __t22 = ::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent::Index; auto __t23 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_damageField = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent* { auto __t24 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent>())->__ctor(damageBox, ::ProjectZ::InGame::Things::HitType::Enemy, 4); (__t24->IsActive = false); return __t24; }()))); this->AddComponent(__t22, __t23); }());
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent>())->__ctor_DrawTemplate_i_CPosition(([&]() { auto __t25 = this; return ::System::Delegate<void(::Microsoft::Xna::Framework::Graphics::SpriteBatch*)>::Method((intptr_t)1049, __t25, [__t25](::Microsoft::Xna::Framework::Graphics::SpriteBatch* __a0) -> void { __t25->Draw(__a0); }); }()), ::ProjectZ::InGame::Things::Values::LayerPlayer, this->EntityPosition)));
    ([&]() { auto __t26 = ::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent::Index; auto __t27 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_hitComponent = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent* { auto __t29 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent>())->__ctor(hittableBox, ([&]() { auto __t28 = this; return ::System::Delegate<::ProjectZ::InGame::Things::Values_HitCollision(::ProjectZ::InGame::GameObjects::Base::GameObject*, ::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::Things::HitType, int32_t, bool)>::Method((intptr_t)1050, __t28, [__t28](::ProjectZ::InGame::GameObjects::Base::GameObject* __a0, ::Microsoft::Xna::Framework::Vector2 __a1, ::ProjectZ::InGame::Things::HitType __a2, int32_t __a3, bool __a4) -> ::ProjectZ::InGame::Things::Values_HitCollision { return __t28->OnHit(__a0, __a1, __a2, __a3, __a4); }); }())); (__t29->StunPowder = true); (__t29->ArrowMultiplier = true); (__t29->BombMultiplier = true); (__t29->BoomerangMultiplier = true); return __t29; }()))); this->AddComponent(__t26, __t27); }());
    ([&]() { auto __t30 = ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent::Index; auto __t31 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_pushComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent>())->__ctor_CBox_PushableTemplate(hittableBox, ([&]() { auto __t32 = this; return ::System::Delegate<bool(::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType)>::Method((intptr_t)1051, __t32, [__t32](::Microsoft::Xna::Framework::Vector2 __a0, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType __a1) -> bool { return __t32->OnPush(__a0, __a1); }); }())))); this->AddComponent(__t30, __t31); }());
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent>())->__ctor_UpdateTemplate(([&]() { auto __t33 = this; return ::System::Delegate<void()>::Method((intptr_t)1052, __t33, [__t33]() -> void { __t33->Update(); }); }()))));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyPincer::Reset() -> void {
    if (this->_carriableComponent->IsPickedUp)
    {
        return;
    }
    this->_aiStunnedState->EndStun();
    this->_animator->Continue();
    (this->_attackCounter = 0.0f);
    (this->_sprite->IsVisible = false);
    (this->_damageField->IsActive = false);
    (this->_hitComponent->IsActive = true);
    (this->_pushComponent->IsActive = true);
    this->_aiComponent->ChangeState(__S(708), false);
    this->_aiComponent->ChangeState(__S(708), false);
    (this->_damageState->CurrentLives = ::ProjectZ::InGame::GameObjects::EnemyLives::Pincer);
    (this->_overHole = false);
    (this->_isThrown = false);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyPincer::OnStun() -> void {
    (this->_carriableComponent->IsActive = true);
    (this->_damageField->IsActive = false);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyPincer::OnStunRelease() -> void {
    (this->_carriableComponent->IsActive = false);
    (this->_damageField->IsActive = true);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyPincer::Update() -> void {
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
    if (this->_aiStunnedState->Active)
    {
        return;
    }
    if ((static_cast<::System::Object*>(this->_hole) == static_cast<::System::Object*>(nullptr)))
    {
        ::System::Collections::Generic::List<::ProjectZ::InGame::GameObjects::Base::GameObject*>* holes = ::System::gc_new<::System::Collections::Generic::List<::ProjectZ::InGame::GameObjects::Base::GameObject*>>();
        this->Map->Objects->GetGameObjectsWithTag(holes, ::ProjectZ::InGame::Things::Values_GameObjectTag::Hole, (static_cast<int32_t>(this->EntityPosition->get_X()) - 8), (static_cast<int32_t>(this->EntityPosition->get_Y()) - 8), 16, 16);
        if ((holes->get_Count() > 0))
        {
            (this->_hole = ::System::cast<::ProjectZ::InGame::GameObjects::Things::ObjHole>(holes->get_Item(0)));
        }
    }
    else
    {
        ::ProjectZ::Base::RectangleF holeRect = (this->_hole->CollisionBox->Box).Rectangle();
        ::Microsoft::Xna::Framework::Rectangle overRect = ::Microsoft::Xna::Framework::Rectangle((static_cast<int32_t>((holeRect).X) + 2), (static_cast<int32_t>((holeRect).Y) + 2), (static_cast<int32_t>((holeRect).Width) - 4), (static_cast<int32_t>((holeRect).Height) - 4));
        (this->_overHole = (this->_hole->get_IsActive() && (overRect).Contains(this->EntityPosition->get_Position())));
    }
    if (((this->_overHole && this->_aiStunnedState->IsStunned()) && (!this->_carriableComponent->IsPickedUp)))
    {
        this->FakeHoleDeath();
    }
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyPincer::StartGrabbing() -> void {
    if (this->_isThrown)
    {
        (::ProjectZ::InGame::Map::MapManager::ObjLink->CurrentState = ::ProjectZ::InGame::GameObjects::ObjLink_State::Idle);
    }
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyPincer::CarryInit() -> ::Microsoft::Xna::Framework::Vector3 {
    (this->_body->IsActive = false);
    (this->_body->BodyBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f(this->EntityPosition, -4.0f, static_cast<float>((-8 + this->_offsetY)), 8.0f, 8.0f, 12.0f));
    return ::Microsoft::Xna::Framework::Vector3(this->EntityPosition->get_X(), (this->EntityPosition->get_Y() - static_cast<float>(this->_offsetY)), this->EntityPosition->Z);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyPincer::CarryUpdate(::Microsoft::Xna::Framework::Vector3 newPosition) -> bool {
    this->_aiStunnedState->ResetStun();
    this->EntityPosition->set_X((newPosition).X);
    this->EntityPosition->set_Y(((newPosition).Y - static_cast<float>(this->_offsetY)));
    (this->EntityPosition->Z = (newPosition).Z);
    this->EntityPosition->NotifyListeners();
    return true;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyPincer::CarryThrow(::Microsoft::Xna::Framework::Vector2 velocity) -> void {
    (this->_isThrown = true);
    (this->_carriableComponent->Thrown = true);
    (this->_body->IsGrounded = false);
    (this->_body->IsActive = true);
    (this->_body->Velocity = (::Microsoft::Xna::Framework::Vector3((velocity).X, (velocity).Y, 0.0f) * 2.0f));
    (this->_body->Level = ::ProjectZ::InGame::Map::MapStates::GetLevel(::ProjectZ::InGame::Map::MapManager::ObjLink->get_Body()->CurrentFieldState));
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyPincer::OnPush(::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType type) -> bool {
    if (((type == ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType::Impact) && (((::System::String::op_Equality(this->_aiComponent->CurrentStateId, __S(1090)) || ::System::String::op_Equality(this->_aiComponent->CurrentStateId, __S(1253))) || ::System::String::op_Equality(this->_aiComponent->CurrentStateId, __S(1254))) || this->_aiStunnedState->IsStunned())))
    {
        if (::System::String::op_Equality(this->_aiComponent->CurrentStateId, __S(1090)))
        {
            this->_aiComponent->ChangeState(__S(1253), false);
        }
        (this->_body->Velocity = ::Microsoft::Xna::Framework::Vector3(((direction).X * 2.5f), ((direction).Y * 2.5f), 0.0f));
        return true;
    }
    return false;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyPincer::OnBurn() -> void {
    this->_animator->Pause();
    (this->_damageField->IsActive = false);
    (this->_hitComponent->IsActive = false);
    (this->_pushComponent->IsActive = false);
    (this->_carriableComponent->IsActive = false);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyPincer::TryReleaseStun() -> void {
    if (((!this->_aiStunnedState->Active) && this->_sprite->IsVisible))
    {
        (this->_damageField->IsActive = true);
    }
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyPincer::ToWaiting() -> void {
    this->_aiComponent->ChangeState(__S(708), false);
    (this->_sprite->IsVisible = false);
    (this->_damageField->IsActive = false);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyPincer::UpdateWaiting() -> void {
    if ((this->_waitTimer < 750.0f))
    {
        (this->_powderWindow = true);
        (this->_waitTimer += ::ProjectZ::Game1::DeltaTime);
        return;
    }
    (this->_direction = (::ProjectZ::InGame::Map::MapManager::ObjLink->get_Position() - ::Microsoft::Xna::Framework::Vector2((this->EntityPosition->get_Position()).X, ((this->EntityPosition->get_Position()).Y - 4.0f))));
    if (((this->_direction).Length() < 36.0f))
    {
        this->_aiComponent->ChangeState(__S(723), false);
        this->EntityPosition->Set_Vector2(this->_spawnPosition);
        (this->_powderWindow = false);
        (this->_sprite->IsVisible = true);
        this->_animator->Play_s(__S(1252));
    }
    this->TryReleaseStun();
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyPincer::ToAttack() -> void {
    (this->_waitTimer = 0.0f);
    (this->_damageField->IsActive = true);
    this->_aiComponent->ChangeState(__S(1090), false);
    this->GetAttackDirection();
    this->TryReleaseStun();
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyPincer::UpdateAttack() -> void {
    (this->_attackCounter += ((::ProjectZ::Game1::TimeMultiplier * 2.0f) / 42.0f));
    if ((this->_attackCounter > 1.0f))
    {
        (this->_attackCounter = 1.0f);
    }
    (this->_attackOffset = ((this->_direction * this->_attackCounter) * 42.0f));
    this->EntityPosition->Set_Vector2((this->_spawnPosition + this->_attackOffset));
    if ((this->_attackCounter >= 1.0f))
    {
        this->_aiComponent->ChangeState(__S(1253), false);
    }
    this->TryReleaseStun();
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyPincer::ToRetract() -> void {
    this->_aiComponent->ChangeState(__S(1254), false);
    (this->_retractStartPosition = (this->EntityPosition->get_Position() - this->_spawnPosition));
    (this->_attackCounter = 1.0f);
    this->TryReleaseStun();
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyPincer::UpdateRetract() -> void {
    (this->_attackCounter -= ((::ProjectZ::Game1::TimeMultiplier * 1.25f) / 42.0f));
    if ((this->_attackCounter < 0.0f))
    {
        (this->_attackCounter = 0.0f);
    }
    (this->_attackOffset = ::Microsoft::Xna::Framework::Vector2::Lerp(this->_retractStartPosition, ::Microsoft::Xna::Framework::Vector2::get_Zero(), (1.0f - this->_attackCounter)));
    this->EntityPosition->Set_Vector2((this->_spawnPosition + this->_attackOffset));
    if ((this->_attackCounter <= 0.0f))
    {
        this->ToWaiting();
    }
    this->TryReleaseStun();
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyPincer::Draw(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch) -> void {
    if ((this->_sprite->IsVisible && !::System::String::op_Equality(this->_aiComponent->CurrentStateId, __S(723))))
    {
        {
            int32_t i = 0;
            for (; (i < 3); (i++))
            {
                float t = (0.2f + ((static_cast<float>(i) / 2.0f) * 0.5f));
                ::Microsoft::Xna::Framework::Vector2 rawPosition = ((this->_spawnPosition + ((this->EntityPosition->get_Position() - this->_spawnPosition) * t)) - ::Microsoft::Xna::Framework::Vector2(4.0f, 4.0f));
                ((rawPosition).Y -= (this->EntityPosition->Z * t));
                ::Microsoft::Xna::Framework::Vector2 position = (::ProjectZ::InGame::Things::GameSettings::PixelSnapping ? ::Microsoft::Xna::Framework::Vector2(::System::MathF::Round((rawPosition).X), ::System::MathF::Round((rawPosition).Y)) : rawPosition);
                spriteBatch->Draw(::ProjectZ::InGame::Graphics::Resources::SprEnemies, position, ::System::Nullable<::Microsoft::Xna::Framework::Rectangle>((::Microsoft::Xna::Framework::Rectangle)(this->_tailRectangle)), ::Microsoft::Xna::Framework::Color::get_White());
            }
        }
    }
    this->_sprite->Draw(spriteBatch);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyPincer::GetAttackDirection() -> void {
    (this->_direction = (::ProjectZ::InGame::Map::MapManager::ObjLink->get_Position() - this->EntityPosition->get_Position()));
    if ((this->_direction != ::Microsoft::Xna::Framework::Vector2::get_Zero()))
    {
        (this->_direction).Normalize();
    }
    float degree = (::Microsoft::Xna::Framework::MathHelper::ToDegrees(static_cast<float>(::System::Math::Atan2(static_cast<double>((-(this->_direction).Y)), static_cast<double>((-(this->_direction).X))))) + 360.0f);
    (this->_dirIndex = (static_cast<int32_t>(((degree + 22.5f) / 45.0f)) % 8));
    this->_animator->Play_s(::System::Prim<int32_t>::ToString(this->_dirIndex));
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyPincer::FakeHoleDeath() -> void {
    ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(682), true, 1.0f, 0.0f, false, 0.0f);
    ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(695), true, 1.0f, 0.0f, false, 0.0f);
    ::ProjectZ::InGame::GameObjects::Effects::ObjAnimator* fallAnimation = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Effects::ObjAnimator>())->__ctor_Map_i_i_i_s_s_b(this->_aiComponent->Owner->Map, 0, 0, ::ProjectZ::InGame::Things::Values::LayerBottom, __S(696), __S(96), true);
    fallAnimation->EntityPosition->Set_Vector2(::Microsoft::Xna::Framework::Vector2((((this->_body->Position->get_X() + this->_body->get_OffsetX()) + (this->_body->get_Width() / 2.0f)) - 5.0f), (((this->_body->Position->get_Y() + this->_body->get_OffsetY()) + (this->_body->get_Height() / 2.0f)) - 5.0f)));
    this->_aiComponent->Owner->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(fallAnimation));
    this->Map->Objects->DeleteObjects->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyPincer::OnHit(::ProjectZ::InGame::GameObjects::Base::GameObject* gameObject, ::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::Things::HitType hitType, int32_t damage, bool pieceOfPower) -> ::ProjectZ::InGame::Things::Values_HitCollision {
    if ((((hitType == ::ProjectZ::InGame::Things::HitType::MagicPowder) && this->_powderWindow) || (this->_overHole && (this->_damageState->CurrentLives <= 0))))
    {
        this->FakeHoleDeath();
    }
    if ((((!::System::String::op_Equality(this->_aiComponent->CurrentStateId, __S(1090)) && !::System::String::op_Equality(this->_aiComponent->CurrentStateId, __S(1253))) && !::System::String::op_Equality(this->_aiComponent->CurrentStateId, __S(1254))) && (!this->_aiStunnedState->IsStunned())))
    {
        return ::ProjectZ::InGame::Things::Values_HitCollision::None;
    }
    if (::System::String::op_Equality(this->_aiComponent->CurrentStateId, __S(1090)))
    {
        this->_aiComponent->ChangeState(__S(1253), false);
    }
    this->_damageState->OnHit(gameObject, direction, hitType, damage, pieceOfPower);
    if (pieceOfPower)
    {
        (this->_body->Drag = 0.75f);
    }
    return ::ProjectZ::InGame::Things::Values_HitCollision::Enemy;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyPincer::OnMoveCollision(::ProjectZ::InGame::Things::Values_BodyCollision direction) -> void {
    if ((this->_isThrown && ((direction & ::ProjectZ::InGame::Things::Values_BodyCollision::Floor) != static_cast<::ProjectZ::InGame::Things::Values_BodyCollision>(0))))
    {
        (this->_isThrown = false);
        (this->_carriableComponent->Thrown = false);
        this->_aiStunnedState->ResetBodyState();
    }
}

// ---- ObjHouse.cs
auto ::ProjectZ::InGame::GameObjects::Identifiers::ObjHouse::__ctor_0() -> ::ProjectZ::InGame::GameObjects::Identifiers::ObjHouse* {
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_s(__S(2340));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Identifiers::ObjHouse::__ctor_Map_i_i(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY) -> ::ProjectZ::InGame::GameObjects::Identifiers::ObjHouse* {
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (map->IsHouse = true);
    return this;
}

// ---- ObjShellHouse.cs
auto ::ProjectZ::InGame::GameObjects::Identifiers::ObjShellHouse::__ctor_0() -> ::ProjectZ::InGame::GameObjects::Identifiers::ObjShellHouse* {
    this->_barHeight = 16.0f;
    this->_particleCounter = 1250.0f;
    this->_spawnCounter = 300.0f;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_s(__S(2344));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Identifiers::ObjShellHouse::__ctor_Map_i_i(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY) -> ::ProjectZ::InGame::GameObjects::Identifiers::ObjShellHouse* {
    this->_barHeight = 16.0f;
    this->_particleCounter = 1250.0f;
    this->_spawnCounter = 300.0f;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>(posX), static_cast<float>((posY + 16)), 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(0, -16, 16, 16));
    if (::System::String::op_Equality(::ProjectZ::Game1::GameManager->SaveManager->GetString_s(__S(2345)), __S(73)))
    {
        (this->IsDead = true);
        return this;
    }
    (this->_barSprite = ::ProjectZ::InGame::Graphics::Resources::GetSprite(__S(2344)));
    (this->_barAnimator = ::ProjectZ::InGame::SaveLoad::AnimatorSaveLoad::LoadAnimator(__S(2346), false));
    ::System::String* shellPresentString = ::ProjectZ::Game1::GameManager->SaveManager->GetString_s(__S(2347));
    ::System::String* savedVersionString = ::ProjectZ::Game1::GameManager->SaveManager->GetString_s(__S(452));
    int32_t PresentsAsInt{};
    ::System::Prim<int32_t>::TryParse(shellPresentString, PresentsAsInt);
    int32_t SaveFileAsInt{};
    ::System::Prim<int32_t>::TryParse(savedVersionString, SaveFileAsInt);
    (this->_PresentCount = PresentsAsInt);
    (this->_SaveFileVersion = SaveFileAsInt);
    ::ProjectZ::InGame::Things::GameItemCollected* objShells = ::ProjectZ::Game1::GameManager->GetItem(__S(117));
    if ((static_cast<::System::Object*>(objShells) != static_cast<::System::Object*>(nullptr)))
    {
        (this->_shellCount = ::Microsoft::Xna::Framework::MathHelper::Min(objShells->Count, 20));
        (this->_targetHeight = 16);
        if ((::ProjectZ::InGame::Things::GameSettings::Unmissables && (this->_SaveFileVersion >= 1)))
        {
            if ((this->_PresentCount == 0))
            {
                (this->_targetHeight += static_cast<int32_t>(((static_cast<float>(::Microsoft::Xna::Framework::MathHelper::Min(this->_shellCount, 5)) / 5.0f) * 32.0f)));
            }
            else
            {
                if ((this->_PresentCount < 2))
                {
                    (this->_targetHeight += static_cast<int32_t>(((static_cast<float>(::Microsoft::Xna::Framework::MathHelper::Min(this->_shellCount, 10)) / 5.0f) * 32.0f)));
                }
                else
                {
                    (this->_targetHeight += static_cast<int32_t>(((static_cast<float>(::Microsoft::Xna::Framework::MathHelper::Min(this->_shellCount, 10)) / 5.0f) * 32.0f)));
                    (this->_targetHeight += static_cast<int32_t>(::Microsoft::Xna::Framework::MathHelper::Max(0.0f, ((static_cast<float>((this->_shellCount - 10)) / 10.0f) * 32.0f))));
                }
            }
        }
        else
        {
            (this->_targetHeight += static_cast<int32_t>(((static_cast<float>(::Microsoft::Xna::Framework::MathHelper::Min(this->_shellCount, 10)) / 5.0f) * 32.0f)));
            (this->_targetHeight += static_cast<int32_t>(::Microsoft::Xna::Framework::MathHelper::Max(0.0f, ((static_cast<float>((this->_shellCount - 10)) / 10.0f) * 32.0f))));
        }
    }
    if (((static_cast<::System::Object*>(objShells) == static_cast<::System::Object*>(nullptr)) || (objShells->Count == 0)))
    {
        (this->_triggerDialog = true);
        (this->_targetHeight = 0);
    }
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent>())->__ctor_UpdateTemplate(([&]() { auto __t1 = this; return ::System::Delegate<void()>::Method((intptr_t)1698, __t1, [__t1]() -> void { __t1->Update(); }); }()))));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent>())->__ctor_DrawTemplate_i_CPosition(([&]() { auto __t2 = this; return ::System::Delegate<void(::Microsoft::Xna::Framework::Graphics::SpriteBatch*)>::Method((intptr_t)1699, __t2, [__t2](::Microsoft::Xna::Framework::Graphics::SpriteBatch* __a0) -> void { __t2->Draw(__a0); }); }()), ::ProjectZ::InGame::Things::Values::LayerBottom, this->EntityPosition)));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Identifiers::ObjShellHouse::Update() -> void {
    ::Microsoft::Xna::Framework::Vector2 playerDistance = (this->EntityPosition->get_Position() - ::ProjectZ::InGame::Map::MapManager::ObjLink->get_Position());
    if (((!this->_triggerEntryDialog) && ((playerDistance).X < 105.0f)))
    {
        (this->_triggerEntryDialog = true);
        ::ProjectZ::Game1::GameManager->StartDialogPath(__S(2348));
    }
    if (((!this->_triggerDialog) && ((playerDistance).X < 66.0f)))
    {
        (this->_fillBar = true);
        (this->_triggerDialog = true);
        (::ProjectZ::InGame::Map::MapManager::ObjLink->CurrentState = ::ProjectZ::InGame::GameObjects::ObjLink_State::Idle);
    }
    if (this->_fillBar)
    {
        ::ProjectZ::InGame::Map::MapManager::ObjLink->FreezePlayer();
        ::ProjectZ::InGame::Map::MapManager::ObjLink->DisableInventory(true);
        (::ProjectZ::InGame::Map::MapManager::ObjLink->DisableDirHack2D = true);
        (this->_soundCounter -= ::ProjectZ::Game1::DeltaTime);
        if ((this->_soundCounter < 0.0f))
        {
            (this->_soundCounter += static_cast<float>(::ProjectZ::Game1::RandomNumber->Next(50, 200)));
            ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(2349), true, 1.0f, 0.0f, false, 0.0f);
        }
        float addValue = ((::ProjectZ::Game1::DeltaTime / 125.0f) * 2.0f);
        if ((static_cast<float>(this->_targetHeight) > (this->_barHeight + addValue)))
        {
            (this->_barHeight += addValue);
        }
        else
        {
            (this->_fillBar = false);
            (this->_barHeight = static_cast<float>(this->_targetHeight));
            (this->_particle = true);
            if (((this->_shellCount >= 20) && (((!::ProjectZ::InGame::Things::GameSettings::Unmissables) || (this->_SaveFileVersion < 1)) || (this->_PresentCount >= 2))))
            {
                this->_barAnimator->Play_s(__S(96));
            }
            bool PlaySound = (((this->_shellCount == 5) || (this->_shellCount == 10)) || (this->_shellCount >= 20));
            if ((::ProjectZ::InGame::Things::GameSettings::Unmissables && (this->_SaveFileVersion >= 1)))
            {
                (PlaySound = ((((this->_shellCount >= 5) && (this->_PresentCount == 0)) || ((this->_shellCount >= 10) && (this->_PresentCount < 2))) || (this->_shellCount >= 20)));
            }
            if (PlaySound)
            {
                ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(1343), true, 1.0f, 0.0f, false, 0.0f);
            }
            else
            {
                ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(35), true, 1.0f, 0.0f, false, 0.0f);
            }
            ::ProjectZ::InGame::GameObjects::Effects::ObjAnimator* objParticle0 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Effects::ObjAnimator>())->__ctor_Map_i_i_i_i_i_s_s_b(this->Map, 0, 0, 0, 0, ::ProjectZ::InGame::Things::Values::LayerPlayer, __S(2350), __S(96), true);
            (objParticle0->Animator->get_CurrentAnimation()->LoopCount = 1);
            objParticle0->EntityPosition->Set_Vector2(::Microsoft::Xna::Framework::Vector2(static_cast<float>((static_cast<int32_t>(this->EntityPosition->get_X()) - 8)), static_cast<float>(((static_cast<int32_t>(this->EntityPosition->get_Y()) - static_cast<int32_t>(this->_barHeight)) + 7))));
            this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(objParticle0));
            ::ProjectZ::InGame::GameObjects::Effects::ObjAnimator* objParticle1 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Effects::ObjAnimator>())->__ctor_Map_i_i_i_i_i_s_s_b(this->Map, 0, 0, 0, 0, ::ProjectZ::InGame::Things::Values::LayerPlayer, __S(2350), __S(96), true);
            (objParticle1->Animator->get_CurrentAnimation()->LoopCount = 1);
            objParticle1->EntityPosition->Set_Vector2(::Microsoft::Xna::Framework::Vector2(static_cast<float>(((static_cast<int32_t>(this->EntityPosition->get_X()) + 16) + 8)), static_cast<float>(((static_cast<int32_t>(this->EntityPosition->get_Y()) - static_cast<int32_t>(this->_barHeight)) + 7))));
            this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(objParticle1));
        }
    }
    else
    {
        if (this->_particle)
        {
            ::ProjectZ::InGame::Map::MapManager::ObjLink->FreezePlayer();
            if ((this->_particleCounter > 0.0f))
            {
                (this->_particleCounter -= ::ProjectZ::Game1::DeltaTime);
            }
            else
            {
                (this->_particle = false);
                bool SpawnShell = ((this->_shellCount == 5) || (this->_shellCount == 10));
                if ((::ProjectZ::InGame::Things::GameSettings::Unmissables && (this->_SaveFileVersion >= 1)))
                {
                    (SpawnShell = (((this->_shellCount >= 5) && (this->_PresentCount == 0)) || ((this->_shellCount >= 10) && (this->_PresentCount < 2))));
                }
                if (SpawnShell)
                {
                    (this->_spawnPresent = true);
                    ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(333), true, 1.0f, 0.0f, false, 0.0f);
                    ::ProjectZ::InGame::GameObjects::Effects::ObjAnimator* objExplosion = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Effects::ObjAnimator>())->__ctor_Map_i_i_i_i_i_s_s_b(this->Map, 0, 0, 0, 0, ::ProjectZ::InGame::Things::Values::LayerBottom, __S(2351), __S(196), true);
                    objExplosion->EntityPosition->Set_Vector2(::Microsoft::Xna::Framework::Vector2(static_cast<float>((static_cast<int32_t>(this->EntityPosition->get_X()) - 48)), static_cast<float>((static_cast<int32_t>(this->EntityPosition->get_Y()) - 64))));
                    this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(objExplosion));
                }
                else
                {
                    if ((this->_shellCount >= 20))
                    {
                        ::ProjectZ::Game1::GameManager->StartDialogPath(__S(2352));
                        (this->_spawnSword = true);
                    }
                    else
                    {
                        ::ProjectZ::Game1::GameManager->StartDialogPath(__S(2353));
                    }
                }
            }
        }
        else
        {
            if ((!this->_spawnSword))
            {
                ::ProjectZ::InGame::Map::MapManager::ObjLink->DisableInventory(false);
                (::ProjectZ::InGame::Map::MapManager::ObjLink->DisableDirHack2D = false);
            }
        }
    }
    if (this->_spawnPresent)
    {
        if ((this->_spawnCounter > 0.0f))
        {
            (this->_spawnCounter -= ::ProjectZ::Game1::DeltaTime);
        }
        else
        {
            (this->_spawnPresent = false);
            ::ProjectZ::InGame::GameObjects::Things::ObjItem* objItem = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Things::ObjItem>())->__ctor_Map_i_i_s_s_s_s_b(this->Map, 0, 0, static_cast<::System::String*>(nullptr), static_cast<::System::String*>(nullptr), __S(484), static_cast<::System::String*>(nullptr), false);
            objItem->EntityPosition->Set_Vector2(::Microsoft::Xna::Framework::Vector2(static_cast<float>((static_cast<int32_t>(this->EntityPosition->get_X()) - 48)), static_cast<float>((static_cast<int32_t>(this->EntityPosition->get_Y()) - 56))));
            this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(objItem));
        }
    }
    if (this->_barAnimator->IsPlaying)
    {
        this->_barAnimator->Update();
    }
}

auto ::ProjectZ::InGame::GameObjects::Identifiers::ObjShellHouse::Draw(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch) -> void {
    if (this->_barAnimator->IsPlaying)
    {
        {
            int32_t i = 1;
            for (; (i < 8); (i++))
            {
                this->_barAnimator->Draw(spriteBatch, ::Microsoft::Xna::Framework::Vector2(this->EntityPosition->get_X(), (this->EntityPosition->get_Y() - static_cast<float>((16 * i)))), ::Microsoft::Xna::Framework::Color::get_White());
            }
        }
    }
    else
    {
        spriteBatch->Draw(this->_barSprite->Texture, ::Microsoft::Xna::Framework::Rectangle(static_cast<int32_t>(this->EntityPosition->get_X()), (static_cast<int32_t>(this->EntityPosition->get_Y()) - static_cast<int32_t>(this->_barHeight)), 16, static_cast<int32_t>(this->_barHeight)), ::System::Nullable<::Microsoft::Xna::Framework::Rectangle>((::Microsoft::Xna::Framework::Rectangle)(this->_barSprite->ScaledRectangle)), ::Microsoft::Xna::Framework::Color::get_White());
    }
}

// ---- ObjAlligator.cs
auto ::ProjectZ::InGame::GameObjects::NPCs::ObjAlligator::__ctor_0() -> ::ProjectZ::InGame::GameObjects::NPCs::ObjAlligator* {
    this->_eatCountdown = 2100.0f;
    this->_canGravity = 0.005f;
    this->_canSpeed = -0.1f;
    this->_canMultiplier = 0.25f;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_s(__S(2180));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjAlligator::__ctor_Map_i_i(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY) -> ::ProjectZ::InGame::GameObjects::NPCs::ObjAlligator* {
    this->_eatCountdown = 2100.0f;
    this->_canGravity = 0.005f;
    this->_canSpeed = -0.1f;
    this->_canMultiplier = 0.25f;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->_canSprite = ::ProjectZ::InGame::Graphics::Resources::GetSprite(__S(497)));
    (this->_animator = ::ProjectZ::InGame::SaveLoad::AnimatorSaveLoad::LoadAnimator(__S(2511), false));
    this->_animator->Play_s(__S(96));
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>((posX + 8)), static_cast<float>((posY + 16)), 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(-16, -24, 32, 24));
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite* sprite = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_CPosition(this->EntityPosition);
    ::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent* animationComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent>())->__ctor(this->_animator, sprite, ::Microsoft::Xna::Framework::Vector2(-13.0f, -23.0f));
    ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent* body = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent>())->__ctor(this->EntityPosition, -12, -16, 20, 16, 8);
    (this->_bodyDrawComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawComponent>())->__ctor_BodyComponent_CSprite_i(body, sprite, 1));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::KeyChangeListenerComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::KeyChangeListenerComponent>())->__ctor_KeyChangeTemplate(([&]() { auto __t1 = this; return ::System::Delegate<void()>::Method((intptr_t)1976, __t1, [__t1]() -> void { __t1->KeyChanged(); }); }()))));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(body));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::CollisionComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyCollisionComponent>())->__ctor(body, static_cast<::ProjectZ::InGame::Things::Values_CollisionTypes>(278529))));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::InteractComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::InteractComponent>())->__ctor(body->BodyBox, ([&]() { auto __t2 = this; return ::System::Delegate<bool()>::Method((intptr_t)1977, __t2, [__t2]() -> bool { return __t2->Interact(); }); }()))));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BaseAnimationComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(animationComponent));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent>())->__ctor_UpdateTemplate(([&]() { auto __t3 = this; return ::System::Delegate<void()>::Method((intptr_t)1978, __t3, [__t3]() -> void { __t3->Update(); }); }()))));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent>())->__ctor_DrawTemplate_i_CPosition(([&]() { auto __t4 = this; return ::System::Delegate<void(::Microsoft::Xna::Framework::Graphics::SpriteBatch*)>::Method((intptr_t)1979, __t4, [__t4](::Microsoft::Xna::Framework::Graphics::SpriteBatch* __a0) -> void { __t4->Draw(__a0); }); }()), ::ProjectZ::InGame::Things::Values::LayerPlayer, this->EntityPosition)));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawShadowComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DrawShadowCSpriteComponent>())->__ctor(sprite)));
    this->SpawnBanana();
    return this;
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjAlligator::SpawnBanana() -> void {
    if (::System::String::op_Equality(::ProjectZ::Game1::GameManager->SaveManager->GetString_s(__S(497)), __S(73)))
    {
        return;
    }
    (this->_gameObjectBanana = ::ProjectZ::InGame::Map::ObjectManager::GetGameObject(this->Map, __S(1787), static_cast<::System::Array<::System::Object*>*>(nullptr)));
    this->_gameObjectBanana->EntityPosition->Set_Vector2(::Microsoft::Xna::Framework::Vector2(static_cast<float>((static_cast<int32_t>(this->EntityPosition->get_X()) - 8)), static_cast<float>((static_cast<int32_t>(this->EntityPosition->get_Y()) + 20))));
    this->Map->Objects->SpawnObject_GameObject(this->_gameObjectBanana);
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjAlligator::Update() -> void {
    if (this->_freezePlayer)
    {
        ::ProjectZ::InGame::Map::MapManager::ObjLink->FreezePlayer();
    }
    if (this->_startEating)
    {
        (this->_startEating = false);
        this->ThrowCan();
    }
    if (this->_isCanActive)
    {
        ((this->_canVelocity).Y += ((this->_canGravity * ::ProjectZ::Game1::TimeMultiplier) * this->_canMultiplier));
        (this->_canPosition += (this->_canVelocity * ::ProjectZ::Game1::DeltaTime));
        ((this->_canVelocity).Y += ((this->_canGravity * ::ProjectZ::Game1::TimeMultiplier) * this->_canMultiplier));
        if (((this->_canPosition).Y > ((this->EntityPosition->get_Y() - 7.0f) - static_cast<float>((this->_canSprite->ScaledRectangle).Height))))
        {
            this->_animator->Play_s(__S(2512));
            (this->_isCanActive = false);
            (this->_isEating = true);
        }
    }
    if (this->_isEating)
    {
        (this->_eatCountdown -= ::ProjectZ::Game1::DeltaTime);
        if ((this->_eatCountdown <= 0.0f))
        {
            (this->_freezePlayer = false);
            (this->_isEating = false);
            this->_animator->Play_s(__S(96));
            ::ProjectZ::Game1::GameManager->StartDialogPath(__S(2513));
        }
    }
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjAlligator::ThrowCan() -> void {
    this->_animator->Play_s(__S(1019));
    (this->_isCanActive = true);
    (this->_canPosition = ::Microsoft::Xna::Framework::Vector2(((this->EntityPosition->get_X() - 2.0f) - static_cast<float>((this->_canSprite->ScaledRectangle).Width)), ((this->EntityPosition->get_Y() - 10.0f) - static_cast<float>((this->_canSprite->ScaledRectangle).Height))));
    (this->_canVelocity = ::Microsoft::Xna::Framework::Vector2(0.0f, this->_canSpeed));
    ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(1115), true, 1.0f, 0.0f, false, 0.0f);
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjAlligator::KeyChanged() -> void {
    ::System::String* freeze = ::ProjectZ::Game1::GameManager->SaveManager->GetString_s(__S(2514));
    if ((!::System::String::op_Equality(freeze, static_cast<::System::String*>(nullptr)) && ::System::String::op_Equality(freeze, __S(73))))
    {
        (this->_freezePlayer = true);
        ::ProjectZ::Game1::GameManager->SaveManager->RemoveString(__S(2514));
    }
    ::System::String* value = ::ProjectZ::Game1::GameManager->SaveManager->GetString_s(__S(2515));
    if ((!::System::String::op_Equality(value, static_cast<::System::String*>(nullptr)) && ::System::String::op_Equality(value, __S(2512))))
    {
        (this->_startEating = true);
        ::ProjectZ::Game1::GameManager->SaveManager->SetString(__S(2515), __S(2516));
    }
    ::System::String* traded = ::ProjectZ::Game1::GameManager->SaveManager->GetString_s(__S(497));
    if ((::System::String::op_Equality(traded, __S(73)) && (static_cast<::System::Object*>(this->_gameObjectBanana) != static_cast<::System::Object*>(nullptr))))
    {
        this->Map->Objects->DeleteObjects->Add(this->_gameObjectBanana);
        (this->_gameObjectBanana = static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(nullptr));
    }
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjAlligator::Interact() -> bool {
    ::ProjectZ::Game1::GameManager->StartDialogPath(__S(2180));
    return true;
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjAlligator::Draw(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch) -> void {
    this->_bodyDrawComponent->Draw->Invoke(spriteBatch);
    if (this->_isCanActive)
    {
        ::ProjectZ::InGame::Graphics::DrawHelper::DrawNormalized_SpriteBatch_DictAtlasEntry_Vector2_Color(spriteBatch, this->_canSprite, this->_canPosition, ::Microsoft::Xna::Framework::Color::get_White());
    }
}

// ---- ObjBowWow.cs
auto ::ProjectZ::InGame::GameObjects::NPCs::ObjBowWow::__ctor_0() -> ::ProjectZ::InGame::GameObjects::NPCs::ObjBowWow* {
    this->_enemyList = ::System::gc_new<::System::Collections::Generic::List<::ProjectZ::InGame::GameObjects::Base::GameObject*>>();
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_s(__S(2540));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjBowWow::__ctor_Map_i_i_s(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY, ::System::String* mode) -> ::ProjectZ::InGame::GameObjects::NPCs::ObjBowWow* {
    this->_enemyList = ::System::gc_new<::System::Collections::Generic::List<::ProjectZ::InGame::GameObjects::Base::GameObject*>>();
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>(posX), static_cast<float>((posY + 16)), 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(-8, -16, 16, 16));
    (this->_origin = ::Microsoft::Xna::Framework::Vector2(static_cast<float>((posX + 8)), static_cast<float>((posY + 8))));
    ::System::String* state = ::ProjectZ::Game1::GameManager->SaveManager->GetString_s(__S(208));
    if (::System::String::op_Equality(mode, __S(2541)))
    {
        if (::System::String::op_Equality(state, __S(73)))
        {
            this->EntityPosition->Set_Vector2(::Microsoft::Xna::Framework::Vector2((this->EntityPosition->get_X() - 8.0f), this->EntityPosition->get_Y()));
            (this->_followMode = false);
        }
        else
        {
            (this->IsDead = true);
        }
    }
    else
    {
        if (::System::String::op_Equality(state, __S(73)))
        {
            (this->IsDead = true);
        }
        if (((::System::String::op_Equality(state, __S(88)) || ::System::String::op_Equality(state, __S(464))) || ::System::String::op_Equality(state, __S(469))))
        {
            (this->_followMode = true);
        }
        if (::System::String::op_Equality(state, __S(466)))
        {
            (this->_followMode = false);
        }
    }
    if ((((::System::String::IsNullOrEmpty(mode) && !::System::String::op_Equality(state, __S(88))) && !::System::String::op_Equality(state, __S(464))) && !::System::String::op_Equality(state, __S(469))))
    {
        (this->IsDead = true);
    }
    if (this->IsDead)
    {
        return this;
    }
    (this->_body = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent* { auto __t1 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent>())->__ctor(this->EntityPosition, -7, -10, 14, 10, 16); (__t1->IgnoreHoles = true); (__t1->Gravity = -0.175f); (__t1->MoveCollision = ([&]() { auto __t2 = this; return ::System::Delegate<void(::ProjectZ::InGame::Things::Values_BodyCollision)>::Method((intptr_t)2021, __t2, [__t2](::ProjectZ::InGame::Things::Values_BodyCollision __a0) -> void { __t2->OnCollision(__a0); }); }())); (__t1->CollisionTypes = ::ProjectZ::InGame::Things::Values_CollisionTypes::NPCWall); (__t1->FieldRectangle = ::ProjectZ::Base::RectangleF::op_Implicit(map->GetField_i_i(posX, posY))); return __t1; }()));
    (this->_animator = ::ProjectZ::InGame::SaveLoad::AnimatorSaveLoad::LoadAnimator(__S(2542), false));
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite* sprite = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_CPosition(this->EntityPosition);
    ::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent* animationComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent>())->__ctor(this->_animator, sprite, ::Microsoft::Xna::Framework::Vector2(-8.0f, -16.0f));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateIAttack = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t3 = this; return ::System::Delegate<void()>::Method((intptr_t)2022, __t3, [__t3]() -> void { __t3->UpdateIAttack(); }); }()));
    stateIAttack->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown>())->__ctor(400, static_cast<::System::Delegate<void(double)>*>(nullptr), ([&]() { auto __t4 = this; return ::System::Delegate<void()>::Method((intptr_t)2023, __t4, [__t4]() -> void { __t4->ToAttack(); }); }()), true)));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateIdle = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t5 = this; return ::System::Delegate<void()>::Method((intptr_t)2024, __t5, [__t5]() -> void { __t5->UpdateIdle(); }); }()));
    stateIdle->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerRandomTime>())->__ctor(([&]() { auto __t6 = this; return ::System::Delegate<void()>::Method((intptr_t)2025, __t6, [__t6]() -> void { __t6->EndIdle(); }); }()), 500, 1500)));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateWalking = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t8 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t7 = this; return ::System::Delegate<void()>::Method((intptr_t)2026, __t7, [__t7]() -> void { __t7->UpdateWalking(); }); }())); (__t8->Init = ([&]() { auto __t9 = this; return ::System::Delegate<void()>::Method((intptr_t)2027, __t9, [__t9]() -> void { __t9->InitWalking(); }); }())); return __t8; }());
    stateWalking->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerRandomTime>())->__ctor(([&]() { auto __t10 = this; return ::System::Delegate<void()>::Method((intptr_t)2028, __t10, [__t10]() -> void { __t10->EndWalking(); }); }()), 500, 1000)));
    stateWalking->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((this->_changeDirectionSwitch = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerSwitch>())->__ctor(250))));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateAttack = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t11 = this; return ::System::Delegate<void()>::Method((intptr_t)2029, __t11, [__t11]() -> void { __t11->UpdateAttack(); }); }()));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateAttackPlayer = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t12 = this; return ::System::Delegate<void()>::Method((intptr_t)2030, __t12, [__t12]() -> void { __t12->UpdateAttackPlayer(); }); }()));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateTreasure = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t13 = this; return ::System::Delegate<void()>::Method((intptr_t)2031, __t13, [__t13]() -> void { __t13->UpdateTreasure(); }); }()));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateWorldTeleportRise = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t14 = this; return ::System::Delegate<void()>::Method((intptr_t)2032, __t14, [__t14]() -> void { __t14->UpdateWorldTeleportRise(); }); }()));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateWorldTeleportFall = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t15 = this; return ::System::Delegate<void()>::Method((intptr_t)2033, __t15, [__t15]() -> void { __t15->UpdateWorldTeleportFall(); }); }()));
    (this->_aiComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AiComponent>())->__ctor());
    this->_aiComponent->States->Add(__S(2543), stateIAttack);
    this->_aiComponent->States->Add(__S(96), stateIdle);
    this->_aiComponent->States->Add(__S(1049), stateWalking);
    this->_aiComponent->States->Add(__S(236), stateAttack);
    this->_aiComponent->States->Add(__S(2544), stateAttackPlayer);
    this->_aiComponent->States->Add(__S(2545), stateTreasure);
    this->_aiComponent->States->Add(__S(2546), stateWorldTeleportRise);
    this->_aiComponent->States->Add(__S(2547), stateWorldTeleportFall);
    (this->_swampAchievementEarned = ::ProjectZ::InGame::SaveLoad::AchievementManager::IsEarned(25));
    if ((!this->_swampAchievementEarned))
    {
        this->_aiComponent->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((this->_trackSwamp = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerUpdate>())->__ctor(([&]() { auto __t16 = this; return ::System::Delegate<void()>::Method((intptr_t)2034, __t16, [__t16]() -> void { __t16->SwampAchievementTracking(); }); }())))));
    }
    if ((::ProjectZ::Game1::RandomNumber->Next(0, 100) < 50))
    {
        this->_aiComponent->ChangeState(__S(2543), false);
    }
    else
    {
        this->_aiComponent->ChangeState(__S(1049), false);
    }
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_body));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::AiComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_aiComponent));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BaseAnimationComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(animationComponent));
    ([&]() { auto __t17 = ::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index; auto __t18 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_drawComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawComponent>())->__ctor_BodyComponent_CSprite_i(this->_body, sprite, ::ProjectZ::InGame::Things::Values::LayerPlayer))); this->AddComponent(__t17, __t18); }());
    ([&]() { auto __t19 = ::ProjectZ::InGame::GameObjects::Base::Components::DrawShadowComponent::Index; auto __t20 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_shadowComponent = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawShadowComponent* { auto __t21 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawShadowComponent>())->__ctor(this->_body, sprite); (__t21->ShadowWidth = 12); (__t21->ShadowHeight = 5); return __t21; }()))); this->AddComponent(__t19, __t20); }());
    ([&]() { auto __t22 = ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent::Index; auto __t23 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_pushComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent>())->__ctor_CBox_PushableTemplate(this->_body->BodyBox, ([&]() { auto __t24 = this; return ::System::Delegate<bool(::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType)>::Method((intptr_t)2035, __t24, [__t24](::Microsoft::Xna::Framework::Vector2 __a0, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType __a1) -> bool { return __t24->OnPush(__a0, __a1); }); }())))); this->AddComponent(__t22, __t23); }());
    ([&]() { auto __t25 = ::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent::Index; auto __t26 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_hitComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent>())->__ctor(this->_body->BodyBox, ([&]() { auto __t27 = this; return ::System::Delegate<::ProjectZ::InGame::Things::Values_HitCollision(::ProjectZ::InGame::GameObjects::Base::GameObject*, ::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::Things::HitType, int32_t, bool)>::Method((intptr_t)2036, __t27, [__t27](::ProjectZ::InGame::GameObjects::Base::GameObject* __a0, ::Microsoft::Xna::Framework::Vector2 __a1, ::ProjectZ::InGame::Things::HitType __a2, int32_t __a3, bool __a4) -> ::ProjectZ::InGame::Things::Values_HitCollision { return __t27->OnHit(__a0, __a1, __a2, __a3, __a4); }); }())))); this->AddComponent(__t25, __t26); }());
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::KeyChangeListenerComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::KeyChangeListenerComponent>())->__ctor_KeyChangeTemplate(([&]() { auto __t28 = this; return ::System::Delegate<void()>::Method((intptr_t)2037, __t28, [__t28]() -> void { __t28->OnKeyChange(); }); }()))));
    this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>((this->_chain = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Things::ObjChain>())->__ctor(map, this->_origin))));
    (this->_currentDirectionOffset = ::ProjectZ::InGame::GameObjects::Base::AnimationHelper::DirectionOffset->at(this->_direction));
    this->SetFollowMode(this->_followMode);
    (this->_waterGraphic = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::NPCs::ObjBowWowWater>())->__ctor_Map_f_f_ObjBowWow(this->Map, static_cast<float>(posX), static_cast<float>(posY), this));
    (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Things::ObjSpriteShadow>())->__ctor_Map_GameObject_i_s(map, static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this), ::ProjectZ::InGame::Things::Values::LayerPlayer, __S(924));
    this->AchievementSaveLoadWorkaround();
    return this;
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjBowWow::AchievementSaveLoadWorkaround() -> void {
    ::ProjectZ::InGame::GameObjects::ObjLink* objLink = ::ProjectZ::InGame::Map::MapManager::ObjLink;
    ::System::Nullable<::Microsoft::Xna::Framework::Vector2> __t2{};
    ::Microsoft::Xna::Framework::Vector2 savePos{};
    if ((!(((__t2 = ([&]() -> ::System::Nullable<::Microsoft::Xna::Framework::Vector2> { auto __t1 = objLink; return __t1 != nullptr ? (::System::Nullable<::Microsoft::Xna::Framework::Vector2>)::System::Nullable<::Microsoft::Xna::Framework::Vector2>(__t1->SavePosition) : ::System::Nullable<::Microsoft::Xna::Framework::Vector2>{}; }()))).HasValue && ((savePos = (__t2).get_Value()), true))))
    {
        return;
    }
    ::Microsoft::Xna::Framework::Vector2 savePosition = ::Microsoft::Xna::Framework::Vector2((objLink->SavePosition).X, (objLink->SavePosition).Y);
    if (((!this->_swampAchievementEarned) && (savePos == ::Microsoft::Xna::Framework::Vector2(712.0f, 298.0f))))
    {
        { auto __t3 = ::ProjectZ::Game1::GameManager; if (__t3 != nullptr) { { auto __t4 = __t3->SaveManager; if (__t4 != nullptr) { __t4->SetString(__S(2548), __S(73)); } }; } };
    }
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjBowWow::OnKeyChange() -> void {
    ::System::String* state = ::ProjectZ::Game1::GameManager->SaveManager->GetString_s(__S(208));
    if ((!::System::String::op_Equality(state, static_cast<::System::String*>(nullptr)) && ((::System::String::op_Equality(state, __S(88)) || ::System::String::op_Equality(state, __S(464))) || ::System::String::op_Equality(state, __S(469)))))
    {
        this->SetFollowMode(true);
    }
    if (this->_swampAchievementEarned)
    {
        return;
    }
    ::System::String* swampCheck = ::ProjectZ::Game1::GameManager->SaveManager->GetString_s(__S(2548));
    if ((!::System::String::IsNullOrEmpty(swampCheck)))
    {
        if (::System::String::op_Equality(swampCheck, __S(73)))
        {
            (this->_swampTracking = true);
        }
        if (::System::String::op_Equality(swampCheck, __S(7)))
        {
            (this->_swampTracking = false);
            (this->_swampKillCount = 0);
        }
    }
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjBowWow::SwampAchievementTracking() -> void {
    if ((!this->_swampTracking))
    {
        return;
    }
    if (::ProjectZ::InGame::Map::MapManager::ObjLink->get_InDamageState())
    {
        (this->_swampKillCount = 0);
    }
    if ((this->_swampKillCount >= 15))
    {
        (this->_swampTracking = false);
        (this->_swampKillCount = 0);
        this->_aiComponent->Trigger->Remove(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>(this->_trackSwamp));
        (this->_swampAchievementEarned = true);
        ::ProjectZ::InGame::SaveLoad::AchievementManager::Earn(25, true);
    }
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjBowWow::OnHit(::ProjectZ::InGame::GameObjects::Base::GameObject* originObject, ::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::Things::HitType hitType, int32_t damage, bool pieceOfPower) -> ::ProjectZ::InGame::Things::Values_HitCollision {
    return static_cast<::ProjectZ::InGame::Things::Values_HitCollision>(280);
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjBowWow::Init() -> void {
    if ((this->_followMode && (::ProjectZ::InGame::Map::MapManager::ObjLink->NextMapPositionEnd).HasValue))
    {
        this->EntityPosition->Set_Vector2((::ProjectZ::InGame::Map::MapManager::ObjLink->NextMapPositionEnd).get_Value());
        this->_chain->SetChainPosition((::ProjectZ::InGame::Map::MapManager::ObjLink->NextMapPositionEnd).get_Value());
    }
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjBowWow::OnPush(::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType type) -> bool {
    if ((type == ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType::Impact))
    {
        (this->_body->Velocity = ::Microsoft::Xna::Framework::Vector3((direction).X, (direction).Y, 0.25f));
    }
    return true;
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjBowWow::SetFollowMode(bool follow) -> void {
    (this->_followMode = follow);
    (this->_hitComponent->IsActive = (!follow));
    (this->_pushComponent->IsActive = (!follow));
    if (follow)
    {
        (this->_body->CollisionTypes = ::ProjectZ::InGame::Things::Values_CollisionTypes::None);
        (this->_body->FieldRectangle = ::ProjectZ::Base::RectangleF::op_Implicit(this->Map->GetField_Vector2(::ProjectZ::InGame::Map::MapManager::ObjLink->get_CenterPosition())));
        ::ProjectZ::InGame::Map::MapManager::ObjLink->SetBowWowFollower(this);
        this->Map->Objects->RegisterAlwaysAnimateObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
        (this->_chainMax = 46);
    }
    else
    {
        (this->_body->CollisionTypes = ::ProjectZ::InGame::Things::Values_CollisionTypes::NPCWall);
        (this->_chainMax = 40);
    }
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjBowWow::ToIdle() -> void {
    this->_aiComponent->ChangeState(__S(96), false);
    ((this->_body->VelocityTarget).X = 0.0f);
    ((this->_body->VelocityTarget).Y = 0.0f);
    (this->_idleBobTimer = static_cast<float>(::ProjectZ::Game1::RandomNumber->Next(530, 1580)));
    if ((!this->_followMode))
    {
        (this->_outsideCounter = static_cast<float>(::ProjectZ::Game1::RandomNumber->Next(80, 200)));
    }
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjBowWow::UpdateIAttack() -> void {
    this->UpdatePosition();
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjBowWow::UpdateIdle() -> void {
    if ((this->_attackPlayerCooldown > 0.0f))
    {
        (this->_attackPlayerCooldown -= ::ProjectZ::Game1::DeltaTime);
    }
    (this->_idleBobTimer -= ::ProjectZ::Game1::DeltaTime);
    if ((this->_idleBobTimer <= 0.0f))
    {
        (this->_idleBobTimer = static_cast<float>(::ProjectZ::Game1::RandomNumber->Next(530, 1580)));
        ::System::Array<::Microsoft::Xna::Framework::Vector2>* dirs = ::System::Array<::Microsoft::Xna::Framework::Vector2>::Of({::Microsoft::Xna::Framework::Vector2(0.25f, -0.75f), ::Microsoft::Xna::Framework::Vector2(0.5f, -0.5f), ::Microsoft::Xna::Framework::Vector2(0.75f, 0.25f), ::Microsoft::Xna::Framework::Vector2(0.5f, 0.5f), ::Microsoft::Xna::Framework::Vector2(-0.25f, 0.75f), ::Microsoft::Xna::Framework::Vector2(-0.5f, 0.5f), ::Microsoft::Xna::Framework::Vector2(-0.75f, -0.25f), ::Microsoft::Xna::Framework::Vector2(-0.5f, -0.5f)});
        ::Microsoft::Xna::Framework::Vector2 dir = dirs->at(::ProjectZ::Game1::RandomNumber->Next(0, 8));
        (this->_body->VelocityTarget = dir);
        ((this->_body->Velocity).Z = 1.0f);
        (this->_body->IsGrounded = false);
        (this->_direction = ::ProjectZ::InGame::GameObjects::Base::AnimationHelper::GetDirection(this->_body->VelocityTarget, 3.926991f));
        this->_animator->Play_s(::System::String::Concat(__S(1044), ::System::ToStr(this->_direction)));
    }
    if ((!this->_followMode))
    {
        (this->_outsideCounter -= ::ProjectZ::Game1::DeltaTime);
        if ((this->_outsideCounter <= 0.0f))
        {
            this->EndIdle();
        }
        return;
    }
    this->UpdatePosition();
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjBowWow::EndIdle() -> void {
    if (this->_followMode)
    {
        (this->_treasurePosition = this->GetTreasurePosition());
        if ((this->_treasurePosition != ::Microsoft::Xna::Framework::Vector2::get_Zero()))
        {
            ::Microsoft::Xna::Framework::Vector2 direction = (this->_treasurePosition - this->EntityPosition->get_Position());
            if ((direction != ::Microsoft::Xna::Framework::Vector2::get_Zero()))
            {
                (direction).Normalize();
            }
            (this->_body->VelocityTarget = (direction * 1.5f));
            (this->_direction = ::ProjectZ::InGame::GameObjects::Base::AnimationHelper::GetDirection(this->_body->VelocityTarget, 3.926991f));
            this->_animator->Play_s(::System::String::Concat(__S(1044), ::System::ToStr(this->_direction)));
            this->_aiComponent->ChangeState(__S(2545), false);
            return;
        }
        if ((::ProjectZ::Game1::RandomNumber->Next(0, 100) < 35))
        {
            this->_aiComponent->ChangeState(__S(1049), false);
        }
        else
        {
            this->ToAttack();
        }
    }
    else
    {
        if (((::ProjectZ::Game1::RandomNumber->Next(0, 100) < 65) || (this->_attackPlayerCooldown > 0.0f)))
        {
            this->_aiComponent->ChangeState(__S(1049), false);
        }
        else
        {
            this->ToAttackPlayer();
        }
    }
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjBowWow::InitWalking() -> void {
    float rotation = 1.0f;
    if (this->_followMode)
    {
        ::Microsoft::Xna::Framework::Vector2 origin = (::ProjectZ::InGame::Map::MapManager::ObjLink->get_Position() - ::Microsoft::Xna::Framework::Vector2(0.0f, 4.0f));
        ::Microsoft::Xna::Framework::Vector2 directionToStart = (origin - this->EntityPosition->get_Position());
        float radiusToCenter = ::System::MathF::Atan2((directionToStart).Y, (directionToStart).X);
        float maxDistanceX = 64.0f;
        float maxDistanceY = 64.0f;
        float distanceMultiplier = ::Microsoft::Xna::Framework::MathHelper::Clamp(::System::MathF::Min(((maxDistanceX - ::System::MathF::Abs((directionToStart).X)) / maxDistanceX), ((maxDistanceY - ::System::MathF::Abs((directionToStart).Y)) / maxDistanceY)), 0.0f, 1.0f);
        (rotation = (radiusToCenter + ((3.1415927f - (static_cast<float>(::ProjectZ::Game1::RandomNumber->Next(0, 628)) / 100.0f)) * distanceMultiplier)));
    }
    else
    {
        (rotation = (static_cast<float>(::ProjectZ::Game1::RandomNumber->Next(0, 628)) / 100.0f));
    }
    this->SetWalkDirection(::Microsoft::Xna::Framework::Vector2(static_cast<float>(::System::Math::Cos(static_cast<double>(rotation))), static_cast<float>(::System::Math::Sin(static_cast<double>(rotation)))));
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjBowWow::SetWalkDirection(::Microsoft::Xna::Framework::Vector2 direction) -> void {
    (this->_body->VelocityTarget = ((direction * static_cast<float>(::ProjectZ::Game1::RandomNumber->Next(25, 40))) / 25.0f));
    (this->_direction = ::ProjectZ::InGame::GameObjects::Base::AnimationHelper::GetDirection(this->_body->VelocityTarget, 3.926991f));
    this->_animator->Play_s(::System::String::Concat(__S(1044), ::System::ToStr(this->_direction)));
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjBowWow::UpdateWalking() -> void {
    if ((this->_attackPlayerCooldown > 0.0f))
    {
        (this->_attackPlayerCooldown -= ::ProjectZ::Game1::DeltaTime);
    }
    if (this->_body->IsGrounded)
    {
        ((this->_body->Velocity).Z = 1.5f);
    }
    this->UpdatePosition();
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjBowWow::EndWalking() -> void {
    if (this->_followMode)
    {
        if ((::ProjectZ::Game1::RandomNumber->Next(0, 100) < 35))
        {
            this->ToIdle();
        }
        else
        {
            this->ToAttack();
        }
    }
    else
    {
        if (((::ProjectZ::Game1::RandomNumber->Next(0, 100) < 65) || (this->_attackPlayerCooldown > 0.0f)))
        {
            this->ToIdle();
        }
        else
        {
            this->ToAttackPlayer();
        }
    }
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjBowWow::ToAttackPlayer() -> void {
    (this->_attackPlayerCooldown = 3000.0f);
    ::Microsoft::Xna::Framework::Vector2 playerPos = ::Microsoft::Xna::Framework::Vector2(::ProjectZ::InGame::Map::MapManager::ObjLink->EntityPosition->get_X(), (::ProjectZ::InGame::Map::MapManager::ObjLink->EntityPosition->get_Y() - 8.0f));
    ::Microsoft::Xna::Framework::Vector2 direction = (playerPos - ::Microsoft::Xna::Framework::Vector2(this->EntityPosition->get_X(), (this->EntityPosition->get_Y() - 8.0f)));
    if ((direction == ::Microsoft::Xna::Framework::Vector2::get_Zero()))
    {
        this->ToIdle();
        return;
    }
    (direction).Normalize();
    (this->_body->VelocityTarget = (direction * 4.0f));
    ((this->_body->Velocity).Z = 2.0f);
    (this->_body->IsGrounded = false);
    (this->_direction = ::ProjectZ::InGame::GameObjects::Base::AnimationHelper::GetDirection(this->_body->VelocityTarget, 3.926991f));
    this->_animator->Play_s(::System::String::Concat(__S(1044), ::System::ToStr(this->_direction)));
    this->_aiComponent->ChangeState(__S(2544), false);
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjBowWow::UpdateAttackPlayer() -> void {
    if (((this->_body->IsGrounded && ((this->_body->Velocity).Z == 0.0f)) && (this->_body->Position->Z <= 0.0f)))
    {
        (this->_body->VelocityTarget = ::Microsoft::Xna::Framework::Vector2::get_Zero());
        this->ToIdle();
        return;
    }
    this->UpdatePosition();
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjBowWow::ToAttack() -> void {
    if (this->_followMode)
    {
        (this->_body->FieldRectangle = ::ProjectZ::Base::RectangleF::op_Implicit(this->Map->GetField_Vector2(::ProjectZ::InGame::Map::MapManager::ObjLink->get_CenterPosition())));
    }
    (this->_enemyTarget = static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(nullptr));
    auto reachOrigin = ::System::gc_new<::System::Cell<::Microsoft::Xna::Framework::Vector2>>((this->_followMode ? (::ProjectZ::InGame::Map::MapManager::ObjLink->get_Position() - ::Microsoft::Xna::Framework::Vector2(0.0f, 4.0f)) : this->_origin));
    auto reachRadius = ::System::gc_new<::System::Cell<int32_t>>((this->_chainMax + 8));
    ::Microsoft::Xna::Framework::Vector2 bowWowPoint = ::Microsoft::Xna::Framework::Vector2(this->EntityPosition->get_X(), (this->EntityPosition->get_Y() - 8.0f));
    this->Map->Objects->GetGameObjectsWithTag(this->_enemyList, ::ProjectZ::InGame::Things::Values_GameObjectTag::Enemy, (static_cast<int32_t>((::ProjectZ::InGame::Map::MapManager::ObjLink->get_CenterPosition()).X) - 50), (static_cast<int32_t>((::ProjectZ::InGame::Map::MapManager::ObjLink->get_CenterPosition()).Y) - 50), 100, 100);
    this->_enemyList->RemoveAll(::System::Delegate<bool(::ProjectZ::InGame::GameObjects::Base::GameObject*)>::New({}, [=](::ProjectZ::InGame::GameObjects::Base::GameObject* obj) -> bool
        {
            return obj->BowWowImmune;
        }));
    if (::ProjectZ::InGame::Map::Camera::get_ClassicMode())
    {
        this->_enemyList->RemoveAll(::System::Delegate<bool(::ProjectZ::InGame::GameObjects::Base::GameObject*)>::New({static_cast<::System::Object*>(this)}, [=, this](::ProjectZ::InGame::GameObjects::Base::GameObject* obj) -> bool
            {
                return (!(this->_body->FieldRectangle).Contains_Vector2(obj->EntityPosition->get_Position()));
            }));
    }
    this->_enemyList->RemoveAll(::System::Delegate<bool(::ProjectZ::InGame::GameObjects::Base::GameObject*)>::New({static_cast<::System::Object*>(this), reachOrigin, reachRadius}, [=, this](::ProjectZ::InGame::GameObjects::Base::GameObject* obj) -> bool
        {
            return ((!obj->get_IsActive()) || (((this->GetTargetPoint(obj) - reachOrigin->v)).Length() > static_cast<float>(reachRadius->v)));
        }));
    float bestFlower = 3.4028235E+38f;
    float bestOther = 3.4028235E+38f;
    ::ProjectZ::InGame::GameObjects::Base::GameObject* closestFlower = static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(nullptr);
    ::ProjectZ::InGame::GameObjects::Base::GameObject* closestOther = static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(nullptr);
    for (::ProjectZ::InGame::GameObjects::Base::GameObject* obj : ::System::iter(*(this->_enemyList)))
    {
        float dist = ((this->GetTargetPoint(obj) - bowWowPoint)).LengthSquared();
        if (((dynamic_cast<::ProjectZ::InGame::GameObjects::Enemies::EnemyGopongaFlower*>(obj) != nullptr) || (dynamic_cast<::ProjectZ::InGame::GameObjects::Enemies::EnemyGopongaFlowerGiant*>(obj) != nullptr)))
        {
            if ((dist < bestFlower))
            {
                (bestFlower = dist);
                (closestFlower = obj);
            }
        }
        else
        {
            if ((dist < bestOther))
            {
                (bestOther = dist);
                (closestOther = obj);
            }
        }
    }
    (this->_enemyTarget = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::GameObject* { auto __t1 = closestFlower; return __t1 != nullptr ? (::ProjectZ::InGame::GameObjects::Base::GameObject*)__t1 : closestOther; }()));
    if ((static_cast<::System::Object*>(this->_enemyTarget) == static_cast<::System::Object*>(nullptr)))
    {
        if (::System::String::op_Equality(this->_aiComponent->CurrentStateId, __S(2543)))
        {
            this->_animator->Play_s(::System::String::Concat(__S(1044), ::System::ToStr(this->_direction)));
            this->_aiComponent->ChangeState(__S(1049), false);
            return;
        }
        this->ToIdle();
        return;
    }
    ::ProjectZ::InGame::GameObjects::Enemies::EnemyFish* fish{};
    if ((((fish = dynamic_cast<::ProjectZ::InGame::GameObjects::Enemies::EnemyFish*>(this->_enemyTarget)) != nullptr)))
    {
        fish->MakeVulerable();
    }
    ::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent* damageState = ::System::cast<::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent>(this->_enemyTarget->Components->at(::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent::Index));
    ::Microsoft::Xna::Framework::Vector2 attackDir = ((damageState->HittableBox->Box).get_Center() - bowWowPoint);
    if ((attackDir != ::Microsoft::Xna::Framework::Vector2::get_Zero()))
    {
        (attackDir).Normalize();
    }
    (this->_body->VelocityTarget = (attackDir * 3.0f));
    (this->_direction = ::ProjectZ::InGame::GameObjects::Base::AnimationHelper::GetDirection(this->_body->VelocityTarget, 3.926991f));
    this->_animator->Play_s(::System::String::Concat(__S(1044), ::System::ToStr(this->_direction)));
    this->_aiComponent->ChangeState(__S(236), false);
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjBowWow::GetTargetPoint(::ProjectZ::InGame::GameObjects::Base::GameObject* obj) -> ::Microsoft::Xna::Framework::Vector2 {
    ::ProjectZ::InGame::GameObjects::Base::Components::Component* __t1{};
    ::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent* hit{};
    if ((((hit = dynamic_cast<::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent*>((__t1 = obj->Components->at(::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent::Index)))) != nullptr)))
    {
        return (hit->HittableBox->Box).get_Center();
    }
    return obj->EntityPosition->get_Position();
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjBowWow::GetTreasurePosition() -> ::Microsoft::Xna::Framework::Vector2 {
    if (((static_cast<::System::Object*>(([&]() -> ::System::Array2<::System::String*>* { auto __t1 = this->Map; return __t1 != nullptr ? (::System::Array2<::System::String*>*)__t1->DigMap : static_cast<::System::Array2<::System::String*>*>(nullptr); }())) == static_cast<::System::Object*>(nullptr)) || (static_cast<::System::Object*>(([&]() -> ::System::Array3<int32_t>* { auto __t2 = this->Map; return __t2 != nullptr ? (::System::Array3<int32_t>*)([&]() -> ::System::Array3<int32_t>* { auto __t3 = __t2->HoleMap; return __t3 != nullptr ? (::System::Array3<int32_t>*)__t3->ArrayTileMap : static_cast<::System::Array3<int32_t>*>(nullptr); }()) : static_cast<::System::Array3<int32_t>*>(nullptr); }())) == static_cast<::System::Object*>(nullptr))))
    {
        return ::Microsoft::Xna::Framework::Vector2::get_Zero();
    }
    int32_t digPositionX = (static_cast<int32_t>(this->EntityPosition->get_X()) / 16);
    int32_t digPositionY = (static_cast<int32_t>(this->EntityPosition->get_Y()) / 16);
    {
        int32_t y = (digPositionY - 3);
        for (; (y < (digPositionY + 3)); (y++))
        {
            if (((y < 0) || (this->Map->DigMap->GetLength(1) <= y)))
            {
                continue;
            }
            {
                int32_t x = (digPositionX - 3);
                for (; (x < (digPositionX + 3)); (x++))
                {
                    if (((x < 0) || (this->Map->DigMap->GetLength(0) <= x)))
                    {
                        continue;
                    }
                    if (((x == digPositionX) && (y == digPositionY)))
                    {
                        continue;
                    }
                    ::System::String* digCell = this->Map->DigMap->at(x, y);
                    if ((((this->Map->HoleMap->ArrayTileMap->at(x, y, 0) < 0) && (!::System::String::IsNullOrEmpty(digCell))) && digCell->Contains((char16_t)58)))
                    {
                        ::System::Array<::System::String*>* split = digCell->Split((char16_t)58, static_cast<::System::StringSplitOptions>(0));
                        if (((split->get_Length() >= 2) && !::System::String::op_Equality(::ProjectZ::Game1::GameManager->SaveManager->GetString_s_s(split->at(1), __S(7)), __S(73))))
                        {
                            (this->_lastTreasure = split->at(1));
                            return ::Microsoft::Xna::Framework::Vector2(static_cast<float>(((x * 16) + 8)), static_cast<float>(((y * 16) + 8)));
                        }
                    }
                }
            }
        }
    }
    return ::Microsoft::Xna::Framework::Vector2::get_Zero();
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjBowWow::UpdateAttack() -> void {
    ::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent* damageState = ::System::cast<::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent>(this->_enemyTarget->Components->at(::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent::Index));
    ::Microsoft::Xna::Framework::Vector2 direction = ((damageState->HittableBox->Box).get_Center() - ::Microsoft::Xna::Framework::Vector2(this->EntityPosition->get_X(), (this->EntityPosition->get_Y() - 8.0f)));
    if (((direction).Length() < 5.0f))
    {
        if ((static_cast<::System::Object*>(this->_enemyTarget->Map) != static_cast<::System::Object*>(nullptr)))
        {
            ::System::Nullable<::ProjectZ::InGame::Things::Values_HitCollision> hit = ([&]() -> ::System::Nullable<::ProjectZ::InGame::Things::Values_HitCollision> { auto __t1 = damageState; return __t1 != nullptr ? (::System::Nullable<::ProjectZ::InGame::Things::Values_HitCollision>)::System::Nullable<::ProjectZ::InGame::Things::Values_HitCollision>(__t1->Hit->Invoke(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this), (this->_body->VelocityTarget * 0.1f), ::ProjectZ::InGame::Things::HitType::BowWow, 8, false)) : ::System::Nullable<::ProjectZ::InGame::Things::Values_HitCollision>{}; }());
            if ((this->_swampTracking && ::System::nullable_eq(hit, ::System::Nullable<::ProjectZ::InGame::Things::Values_HitCollision>((::ProjectZ::InGame::Things::Values_HitCollision)(::ProjectZ::InGame::Things::Values_HitCollision::Enemy)))))
            {
                (this->_swampKillCount++);
            }
        }
        this->ToIdle();
    }
    if ((this->_body->VelocityTarget == ::Microsoft::Xna::Framework::Vector2::get_Zero()))
    {
        this->ToIdle();
    }
    this->UpdatePosition();
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjBowWow::UpdateTreasure() -> void {
    ::Microsoft::Xna::Framework::Vector2 direction = (this->_treasurePosition - this->EntityPosition->get_Position());
    if (((direction).Length() < 5.0f))
    {
        if ((this->_lastTreasure->Contains(__S(117)) && (!::ProjectZ::InGame::SaveLoad::AchievementManager::IsEarned(28))))
        {
            int32_t bit = ([&]() -> int32_t {  auto __t1 = this->_lastTreasure; {  if (::System::String::op_Equality(__t1, __S(2549))) return 0; } {  if (::System::String::op_Equality(__t1, __S(2550))) return 1; } {  if (::System::String::op_Equality(__t1, __S(2551))) return 2; } {  if (::System::String::op_Equality(__t1, __S(2552))) return 3; } {  if (true) return -1; } return ::System::switch_fail<int32_t>(); }());
            if ((bit >= 0))
            {
                ::ProjectZ::InGame::SaveLoad::SaveManager* saveManager = ::ProjectZ::Game1::GameManager->SaveManager;
                int32_t shellMask = saveManager->GetInt_s_i(__S(439), 0);
                if (((shellMask & (1 << bit)) == 0))
                {
                    (shellMask |= (1 << bit));
                    if ((shellMask == 15))
                    {
                        ::ProjectZ::InGame::SaveLoad::AchievementManager::Earn(28, true);
                        saveManager->RemoveInt(__S(439));
                    }
                    else
                    {
                        saveManager->SetInt(__S(439), shellMask);
                    }
                }
            }
        }
        ::ProjectZ::Game1::GameManager->StartDialogPath(__S(2553));
        this->ToIdle();
    }
    this->UpdatePosition();
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjBowWow::UpdatePosition() -> void {
    if (this->_followMode)
    {
        (this->_origin = (::ProjectZ::InGame::Map::MapManager::ObjLink->get_Position() - ::Microsoft::Xna::Framework::Vector2(0.0f, 4.0f)));
        (this->_body->FieldRectangle = ::ProjectZ::Base::RectangleF::op_Implicit(this->Map->GetField_Vector2(::ProjectZ::InGame::Map::MapManager::ObjLink->get_CenterPosition())));
    }
    ::Microsoft::Xna::Framework::Vector2 distance = (((this->EntityPosition->get_Position() + (::Microsoft::Xna::Framework::Vector2(((this->_body->VelocityTarget).X + (this->_body->Velocity).X), ((this->_body->VelocityTarget).Y + (this->_body->Velocity).Y)) * ::ProjectZ::Game1::TimeMultiplier)) - ::Microsoft::Xna::Framework::Vector2(0.0f, 4.0f)) - this->_origin);
    float dist = (distance).Length();
    if ((dist > static_cast<float>(this->_chainMax)))
    {
        ::Microsoft::Xna::Framework::Vector2 dir = distance;
        (dir).Normalize();
        ::Microsoft::Xna::Framework::Vector2 newPosition = ((this->_origin + (dir * static_cast<float>(this->_chainMax))) + ::Microsoft::Xna::Framework::Vector2(0.0f, 4.0f));
        ::Microsoft::Xna::Framework::Vector2 direction = (newPosition - this->EntityPosition->get_Position());
        if (((direction).Length() > 0.0f))
        {
            (direction).Normalize();
        }
        float mult = (0.125f + ::System::Math::Clamp(((dist - static_cast<float>(this->_chainMax)) / 4.0f), 0.0f, 4.0f));
        (this->_chainPull = (direction * mult));
        if (this->_followMode)
        {
            if ((dist < ((distance + this->_body->VelocityTarget)).Length()))
            {
                (this->_body->VelocityTarget = ::ProjectZ::InGame::GameObjects::Base::AnimationHelper::MoveToTarget_Vector2_Vector2_f(this->_body->VelocityTarget, ::Microsoft::Xna::Framework::Vector2::get_Zero(), ::ProjectZ::Game1::TimeMultiplier));
            }
            (this->_outsideCounter -= ::ProjectZ::Game1::DeltaTime);
            if ((this->_outsideCounter <= 0.0f))
            {
                (this->_outsideCounter += 350.0f);
                this->SetWalkDirection(direction);
                (this->_body->VelocityTarget *= 1.5f);
                this->_aiComponent->ChangeState(__S(1049), true);
            }
        }
        else
        {
            ::Microsoft::Xna::Framework::Vector2 actualDistance = ((this->EntityPosition->get_Position() - ::Microsoft::Xna::Framework::Vector2(0.0f, 4.0f)) - this->_origin);
            float actualDist = (actualDistance).Length();
            if ((actualDist > static_cast<float>(this->_chainMax)))
            {
                ::Microsoft::Xna::Framework::Vector2 clampDir = (actualDistance / actualDist);
                this->EntityPosition->Set_Vector2(::Microsoft::Xna::Framework::Vector2(((this->_origin).X + ((clampDir).X * static_cast<float>(this->_chainMax))), (((this->_origin).Y + ((clampDir).Y * static_cast<float>(this->_chainMax))) + 4.0f)));
                (this->_body->VelocityTarget = ::Microsoft::Xna::Framework::Vector2::get_Zero());
                (this->_body->Velocity = ::Microsoft::Xna::Framework::Vector3(0.0f, 0.0f, (this->_body->Velocity).Z));
                (this->_chainPull = ::Microsoft::Xna::Framework::Vector2::get_Zero());
                if (::System::String::op_Equality(this->_aiComponent->CurrentStateId, __S(2544)))
                {
                    this->ToIdle();
                }
            }
        }
    }
    else
    {
        (this->_outsideCounter = 350.0f);
        (this->_chainPull = ::Microsoft::Xna::Framework::Vector2::get_Zero());
    }
    (this->_body->AdditionalMovementVT = this->_chainPull);
    (this->_chainPull *= static_cast<float>(::System::Math::Pow(0.75, static_cast<double>(::ProjectZ::Game1::TimeMultiplier))));
    this->UpdateChain();
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjBowWow::UpdateChain() -> void {
    ::Microsoft::Xna::Framework::Vector2 directionOffset = (::ProjectZ::InGame::GameObjects::Base::AnimationHelper::DirectionOffset->at(this->_direction) * ::Microsoft::Xna::Framework::Vector2(6.0f, 3.0f));
    (this->_currentDirectionOffset = ::Microsoft::Xna::Framework::Vector2::Lerp(this->_currentDirectionOffset, directionOffset, (::ProjectZ::Game1::TimeMultiplier * 0.25f)));
    ::Microsoft::Xna::Framework::Vector3 startPosition = ::Microsoft::Xna::Framework::Vector3((this->_origin).X, (this->_origin).Y, (this->_followMode ? ::ProjectZ::InGame::Map::MapManager::ObjLink->EntityPosition->Z : 0.0f));
    ::Microsoft::Xna::Framework::Vector3 goalPosition = ::Microsoft::Xna::Framework::Vector3(((this->EntityPosition->get_Position()).X - (this->_currentDirectionOffset).X), (((this->EntityPosition->get_Position()).Y - 4.0f) - (this->_currentDirectionOffset).Y), this->EntityPosition->Z);
    ((startPosition).Z = ::Microsoft::Xna::Framework::MathHelper::Clamp((startPosition).Z, 0.0f, 12.0f));
    this->_chain->UpdateChain(startPosition, goalPosition);
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjBowWow::StartWorldTeleportRise(float durationMs) -> void {
    (this->_worldTeleportRiseTime = 0.0f);
    (this->_worldTeleportRiseDuration = durationMs);
    (this->_body->IgnoresZ = true);
    (this->_body->IsGrounded = false);
    (this->_body->Velocity = ::Microsoft::Xna::Framework::Vector3::get_Zero());
    (this->_body->VelocityTarget = ::Microsoft::Xna::Framework::Vector2::get_Zero());
    (this->_body->AdditionalMovementVT = ::Microsoft::Xna::Framework::Vector2::get_Zero());
    (this->_chainPull = ::Microsoft::Xna::Framework::Vector2::get_Zero());
    (this->EntityPosition->Z = 0.0f);
    this->_chain->SetVisible(false);
    this->_aiComponent->ChangeState(__S(2546), false);
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjBowWow::UpdateWorldTeleportRise() -> void {
    (this->_body->VelocityTarget = ::Microsoft::Xna::Framework::Vector2::get_Zero());
    (this->_body->AdditionalMovementVT = ::Microsoft::Xna::Framework::Vector2::get_Zero());
    (this->_chainPull = ::Microsoft::Xna::Framework::Vector2::get_Zero());
    (this->_worldTeleportRiseTime += ::ProjectZ::Game1::DeltaTime);
    float percentage = ::Microsoft::Xna::Framework::MathHelper::Clamp((this->_worldTeleportRiseTime / this->_worldTeleportRiseDuration), 0.0f, 1.0f);
    (this->EntityPosition->Z = (percentage * 128.0f));
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjBowWow::HoldForWorldTeleportFall(float delayMs) -> void {
    (this->_worldTeleportFallDelay = delayMs);
    (this->_body->IgnoresZ = true);
    (this->_body->IsGrounded = false);
    (this->_body->Velocity = ::Microsoft::Xna::Framework::Vector3::get_Zero());
    (this->_body->VelocityTarget = ::Microsoft::Xna::Framework::Vector2::get_Zero());
    (this->_body->AdditionalMovementVT = ::Microsoft::Xna::Framework::Vector2::get_Zero());
    (this->_chainPull = ::Microsoft::Xna::Framework::Vector2::get_Zero());
    (this->_direction = 3);
    this->_animator->Play_s(::System::String::Concat(__S(1044), ::System::ToStr(this->_direction)));
    this->_aiComponent->ChangeState(__S(2547), false);
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjBowWow::UpdateWorldTeleportFall() -> void {
    (this->_body->VelocityTarget = ::Microsoft::Xna::Framework::Vector2::get_Zero());
    (this->_body->AdditionalMovementVT = ::Microsoft::Xna::Framework::Vector2::get_Zero());
    (this->_chainPull = ::Microsoft::Xna::Framework::Vector2::get_Zero());
    if ((this->_worldTeleportFallDelay > 0.0f))
    {
        (this->_worldTeleportFallDelay -= ::ProjectZ::Game1::DeltaTime);
        return;
    }
    (this->_body->IgnoresZ = false);
    if (this->_body->IsGrounded)
    {
        this->_chain->SetVisible(true);
        this->_aiComponent->ChangeState(__S(1049), false);
    }
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjBowWow::OnCollision(::ProjectZ::InGame::Things::Values_BodyCollision moveCollision) -> void {
    if (((moveCollision & ::ProjectZ::InGame::Things::Values_BodyCollision::Horizontal) != static_cast<::ProjectZ::InGame::Things::Values_BodyCollision>(0)))
    {
        if ((!this->_changeDirectionSwitch->State))
        {
            return;
        }
        this->_changeDirectionSwitch->Reset();
        ((this->_body->VelocityTarget).X = ((-(this->_body->VelocityTarget).X) * 0.5f));
    }
    else
    {
        if (((moveCollision & ::ProjectZ::InGame::Things::Values_BodyCollision::Vertical) != static_cast<::ProjectZ::InGame::Things::Values_BodyCollision>(0)))
        {
            ((this->_body->VelocityTarget).Y = ((-(this->_body->VelocityTarget).Y) * 0.5f));
        }
    }
    if (((moveCollision & static_cast<::ProjectZ::InGame::Things::Values_BodyCollision>(96)) != static_cast<::ProjectZ::InGame::Things::Values_BodyCollision>(0)))
    {
        (this->_direction = ::ProjectZ::InGame::GameObjects::Base::AnimationHelper::GetDirection(this->_body->VelocityTarget, 3.926991f));
        this->_animator->Play_s(::System::String::Concat(__S(1044), ::System::ToStr(this->_direction)));
    }
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjBowWow::get_Body() -> ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent* {
    return this->_body;
}

// ---- ObjEnemyDeathSync.cs
auto ::ProjectZ::InGame::GameObjects::Things::ObjEnemyDeathSync::__ctor_0() -> ::ProjectZ::InGame::GameObjects::Things::ObjEnemyDeathSync* {
    this->EnemyList = ::System::gc_new<::System::Collections::Generic::List<::ProjectZ::InGame::GameObjects::Base::GameObject*>>();
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_s(__S(1509));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjEnemyDeathSync::__ctor_Map_i_i_s_b_f(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY, ::System::String* triggerKey, bool respawn, float syncWindow) -> ::ProjectZ::InGame::GameObjects::Things::ObjEnemyDeathSync* {
    this->EnemyList = ::System::gc_new<::System::Collections::Generic::List<::ProjectZ::InGame::GameObjects::Base::GameObject*>>();
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>(posX), static_cast<float>(posY), 0.0f));
    (this->Tags = ::ProjectZ::InGame::Things::Values_GameObjectTag::Utility);
    if (::System::String::IsNullOrEmpty(triggerKey))
    {
        (this->IsDead = true);
        return this;
    }
    (this->_triggerKey = triggerKey);
    (this->_triggerField = map->GetField_i_i(posX, posY));
    (this->_respawn = respawn);
    (this->_syncWindow = syncWindow);
    (this->_findEnemies = true);
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent>())->__ctor_UpdateTemplate(([&]() { auto __t1 = this; return ::System::Delegate<void()>::Method((intptr_t)1515, __t1, [__t1]() -> void { __t1->Update(); }); }()))));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjEnemyDeathSync::Update() -> void {
    if (this->_findEnemies)
    {
        this->EnemyList->Clear();
        this->Map->Objects->GetGameObjectsWithTag(this->EnemyList, ::ProjectZ::InGame::Things::Values_GameObjectTag::Enemy, (this->_triggerField).X, (this->_triggerField).Y, (this->_triggerField).Width, (this->_triggerField).Height);
        (this->_findEnemies = false);
        (this->_firstDeath = false);
        (this->_deathTimer = 0.0f);
        (this->_enemyCount = this->EnemyList->get_Count());
        if (((this->_respawn && (this->_enemyCount > 0)) && (this->_triggerField).Contains(::ProjectZ::InGame::Map::MapManager::ObjLink->get_CenterPosition())))
        {
            ::ProjectZ::Game1::GameManager->SaveManager->SetString(this->_triggerKey, __S(7));
        }
    }
    if (::ProjectZ::InGame::Map::MapManager::ObjLink->FieldChange)
    {
        (this->_findEnemies = true);
    }
    if ((this->_enemyCount == 0))
    {
        if ((!this->_respawn))
        {
            this->Map->Objects->DeleteObjects->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
            return;
        }
        (this->_recheckTimer += ::ProjectZ::Game1::DeltaTime);
        if ((this->_recheckTimer > 200.0f))
        {
            (this->_recheckTimer = 0.0f);
            (this->_findEnemies = true);
        }
        return;
    }
    int32_t aliveCount = 0;
    for (::ProjectZ::InGame::GameObjects::Base::GameObject* enemy : ::System::iter(*(this->EnemyList)))
    {
        if ((static_cast<::System::Object*>(enemy->Map) != static_cast<::System::Object*>(nullptr)))
        {
            (aliveCount++);
        }
    }
    if (((!this->_firstDeath) && (aliveCount < this->_enemyCount)))
    {
        (this->_firstDeath = true);
        (this->_deathTimer = 0.0f);
    }
    else
    {
        if (this->_firstDeath)
        {
            (this->_deathTimer += ::ProjectZ::Game1::DeltaTime);
        }
    }
    if ((aliveCount > 0))
    {
        return;
    }
    if ((this->_deathTimer <= this->_syncWindow))
    {
        ::ProjectZ::Game1::GameManager->SaveManager->SetString(this->_triggerKey, __S(73));
        ::ProjectZ::Game1::GameManager->StartDialogPath(this->_triggerKey);
    }
    (this->_enemyCount = 0);
    this->EnemyList->Clear();
    if ((!this->_respawn))
    {
        this->Map->Objects->DeleteObjects->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
    }
    else
    {
        (this->_recheckTimer = 0.0f);
    }
}

// ---- ObjHoleResetPoint.cs
auto ::ProjectZ::InGame::GameObjects::Things::ObjHoleResetPoint::__ctor(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY, int32_t direction) -> ::ProjectZ::InGame::GameObjects::Things::ObjHoleResetPoint* {
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->SprEditorImage = ::ProjectZ::InGame::Graphics::Resources::SprWhite);
    (this->EditorIconSource = ::Microsoft::Xna::Framework::Rectangle(0, 0, 16, 16));
    (this->EditorColor = (::Microsoft::Xna::Framework::Color::get_Yellow() * 0.75f));
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>(posX), static_cast<float>(posY), 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(0, 0, 16, 16));
    (this->_direction = direction);
    ::Microsoft::Xna::Framework::Rectangle collisionRectangle = ::Microsoft::Xna::Framework::Rectangle(posX, posY, 16, 16);
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::ObjectCollisionComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::ObjectCollisionComponent>())->__ctor_Rectangle_ObjectCollisionTemplate(collisionRectangle, ([&]() { auto __t1 = this; return ::System::Delegate<void(::ProjectZ::InGame::GameObjects::Base::GameObject*)>::Method((intptr_t)1534, __t1, [__t1](::ProjectZ::InGame::GameObjects::Base::GameObject* __a0) -> void { __t1->OnCollision(__a0); }); }()))));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjHoleResetPoint::OnCollision(::ProjectZ::InGame::GameObjects::Base::GameObject* gameObject) -> void {
    ::ProjectZ::InGame::Map::MapManager::ObjLink->SetHoleResetPosition_Vector3_i(this->EntityPosition->ToVector3(), this->_direction);
}

// ---- ObjIntroStarter.cs
auto ::ProjectZ::InGame::GameObjects::Things::ObjIntroStarter::__ctor_0() -> ::ProjectZ::InGame::GameObjects::Things::ObjIntroStarter* {
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_s(__S(1546));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjIntroStarter::__ctor_Map_i_i(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY) -> ::ProjectZ::InGame::GameObjects::Things::ObjIntroStarter* {
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    if (::System::String::op_Equality(::ProjectZ::Game1::GameManager->SaveManager->GetString_s(__S(1547)), __S(73)))
    {
        (this->IsDead = true);
        return this;
    }
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent>())->__ctor_UpdateTemplate(([&]() { auto __t1 = this; return ::System::Delegate<void()>::Method((intptr_t)1545, __t1, [__t1]() -> void { __t1->Update(); }); }()))));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjIntroStarter::Update() -> void {
    if (((!this->_init) && (static_cast<::System::Object*>(::ProjectZ::InGame::Map::MapManager::ObjLink->Map) != static_cast<::System::Object*>(nullptr))))
    {
        (this->_init = true);
        ::ProjectZ::InGame::Map::MapManager::ObjLink->StartIntro();
        ::ProjectZ::InGame::SaveLoad::SaveGameSaveLoad::SaveGame(::ProjectZ::Game1::GameManager, true);
    }
    if (::ProjectZ::InGame::Map::MapManager::ObjLink->Animation->IsPlaying)
    {
        return;
    }
    ::ProjectZ::InGame::Map::MapManager::ObjLink->Animation->Play_s(__S(1548));
    ::ProjectZ::Game1::GameManager->StartDialogPath(__S(1549));
    this->Map->Objects->DeleteObjects->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
}

// ---- ObjJumpRaft.cs
auto ::ProjectZ::InGame::GameObjects::Things::ObjJumpRaft::__ctor_0() -> ::ProjectZ::InGame::GameObjects::Things::ObjJumpRaft* {
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_s(__S(1565));
    (this->EditorColor = (::Microsoft::Xna::Framework::Color::get_Blue() * 0.5f));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjJumpRaft::__ctor_Map_i_i_i_i(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY, int32_t width, int32_t offsetY) -> ::ProjectZ::InGame::GameObjects::Things::ObjJumpRaft* {
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>(posX), static_cast<float>(posY), 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(0, 0, width, 16));
    (this->_collisionRectangle = ::ProjectZ::Base::RectangleF(static_cast<float>(posX), static_cast<float>(posY), static_cast<float>(width), 16.0f));
    (this->_offsetY = offsetY);
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent>())->__ctor_UpdateTemplate(([&]() { auto __t1 = this; return ::System::Delegate<void()>::Method((intptr_t)1560, __t1, [__t1]() -> void { __t1->Update(); }); }()))));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjJumpRaft::Update() -> void {
    if ((this->_collisionRectangle).Intersects(::ProjectZ::InGame::Map::MapManager::ObjLink->get_BodyRectangle()))
    {
        ::Microsoft::Xna::Framework::Vector2 goalPosition = ::Microsoft::Xna::Framework::Vector2(::ProjectZ::InGame::Map::MapManager::ObjLink->EntityPosition->get_X(), (this->EntityPosition->get_Y() + static_cast<float>(this->_offsetY)));
        ::ProjectZ::InGame::Map::MapManager::ObjLink->RaftJump(goalPosition);
    }
}

// ---- ObjLava.cs
auto ::ProjectZ::InGame::GameObjects::Things::ObjLava::__ctor_0() -> ::ProjectZ::InGame::GameObjects::Things::ObjLava* {
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_s(__S(1575));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjLava::__ctor_Map_i_i(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY) -> ::ProjectZ::InGame::GameObjects::Things::ObjLava* {
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>(posX), static_cast<float>(posY), 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(0, 0, 16, 16));
    (this->AnimatedTile = true);
    (this->Tags = ::ProjectZ::InGame::Things::Values_GameObjectTag::Trap);
    (this->_fieldX = (posX / 16));
    (this->_fieldY = (posY / 16));
    this->SetActive(true);
    (this->_animator = ::ProjectZ::InGame::SaveLoad::AnimatorSaveLoad::LoadAnimator(__S(1576), false));
    this->_animator->Play_s(__S(96));
    (this->_animationLength = this->_animator->GetAnimationTime_i_i(0, this->_animator->get_CurrentAnimation()->Frames->get_Length()));
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite* sprite = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_CPosition(this->EntityPosition);
    (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent>())->__ctor(this->_animator, sprite, ::Microsoft::Xna::Framework::Vector2::get_Zero());
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::CollisionComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BoxCollisionComponent>())->__ctor((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_f_f_f_f_f_f(static_cast<float>(posX), static_cast<float>(posY), -4.0f, 16.0f, 16.0f, 8.0f), ::ProjectZ::InGame::Things::Values_CollisionTypes::DeepWater)));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent>())->__ctor_UpdateTemplate(([&]() { auto __t1 = this; return ::System::Delegate<void()>::Method((intptr_t)1570, __t1, [__t1]() -> void { __t1->Update(); }); }()))));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DrawCSpriteComponent>())->__ctor(sprite, ::ProjectZ::InGame::Things::Values::LayerBackground)));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjLava::Update() -> void {
    this->_animator->SetFrame(0);
    this->_animator->SetTime(::System::fmod_(::ProjectZ::Game1::TotalGameTime, static_cast<double>(this->_animationLength)));
    this->_animator->Update();
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjLava::SetActive(bool active) -> void {
    this->set_IsActive(active);
    if (active)
    {
        this->Map->AddFieldState(this->_fieldX, this->_fieldY, static_cast<::ProjectZ::InGame::Map::MapStates_FieldStates>(24));
    }
    else
    {
        this->Map->SetFieldState(this->_fieldX, this->_fieldY, ::ProjectZ::InGame::Map::MapStates_FieldStates::None);
    }
}

// ---- ObjMermaidStatue.cs
auto ::ProjectZ::InGame::GameObjects::Things::ObjMermaidStatue::__ctor_0() -> ::ProjectZ::InGame::GameObjects::Things::ObjMermaidStatue* {
    this->_moveTime = 650;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_s(__S(1586));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjMermaidStatue::__ctor_Map_i_i_s(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY, ::System::String* strKey) -> ::ProjectZ::InGame::GameObjects::Things::ObjMermaidStatue* {
    this->_moveTime = 650;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    int32_t offset = -4;
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>((posX + 8)), static_cast<float>(((posY + 32) + offset)), 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(-8, (-32 - offset), 16, 32));
    (this->_startPosition = this->EntityPosition->get_Position());
    (this->_endPosition = (this->_startPosition - ::Microsoft::Xna::Framework::Vector2(16.0f, 0.0f)));
    (this->_strKey = strKey);
    (this->_body = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent>())->__ctor(this->EntityPosition, -8, (-16 - offset), 16, 16, 8));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateIdle = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0();
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* statePreMoving = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t1 = this; return ::System::Delegate<void()>::Method((intptr_t)1586, __t1, [__t1]() -> void { __t1->UpdateFreezePlayer(); }); }()));
    statePreMoving->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown>())->__ctor(250, static_cast<::System::Delegate<void(double)>*>(nullptr), ::System::Delegate<void()>::New({static_cast<::System::Object*>(this)}, [=, this]() -> void
        {
            this->_aiComponent->ChangeState(__S(709), false);
            return;
        }), true)));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateMoving = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t3 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t2 = this; return ::System::Delegate<void()>::Method((intptr_t)1586, __t2, [__t2]() -> void { __t2->UpdateFreezePlayer(); }); }())); (__t3->Init = ([&]() { auto __t4 = this; return ::System::Delegate<void()>::Method((intptr_t)1587, __t4, [__t4]() -> void { __t4->InitMoving(); }); }())); return __t3; }());
    stateMoving->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown>())->__ctor(this->_moveTime, ([&]() { auto __t5 = this; return ::System::Delegate<void(double)>::Method((intptr_t)1588, __t5, [__t5](double __a0) -> void { __t5->MoveTick(__a0); }); }()), ([&]() { auto __t6 = this; return ::System::Delegate<void()>::Method((intptr_t)1589, __t6, [__t6]() -> void { __t6->MoveEnd(); }); }()), true)));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateMoved = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0();
    (this->_aiComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AiComponent>())->__ctor());
    this->_aiComponent->States->Add(__S(96), stateIdle);
    this->_aiComponent->States->Add(__S(1587), statePreMoving);
    this->_aiComponent->States->Add(__S(709), stateMoving);
    this->_aiComponent->States->Add(__S(1476), stateMoved);
    this->_aiComponent->ChangeState(__S(96), false);
    (this->_box = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f(this->EntityPosition, -8.0f, static_cast<float>((-16 - offset)), 16.0f, 16.0f, 16.0f));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::InteractComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::InteractComponent>())->__ctor(this->_box, ([&]() { auto __t7 = this; return ::System::Delegate<bool()>::Method((intptr_t)1590, __t7, [__t7]() -> bool { return __t7->OnInteract(); }); }()))));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::AiComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_aiComponent));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_body));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::CollisionComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BoxCollisionComponent>())->__ctor(this->_box, static_cast<::ProjectZ::InGame::Things::Values_CollisionTypes>(1025))));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DrawSpriteComponent>())->__ctor_s_CPosition_i(__S(1586), this->EntityPosition, ::ProjectZ::InGame::Things::Values::LayerPlayer)));
    if (((!::System::String::IsNullOrEmpty(this->_strKey)) && ::System::String::op_Equality(::ProjectZ::Game1::GameManager->SaveManager->GetString_s(this->_strKey), __S(73))))
    {
        this->MoveTick(0.0);
        this->_aiComponent->ChangeState(__S(1476), false);
    }
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjMermaidStatue::OnInteract() -> bool {
    ::ProjectZ::InGame::Things::GameItemCollected* itemScale = ::ProjectZ::Game1::GameManager->GetItem(__S(509));
    if (((static_cast<::System::Object*>(itemScale) != static_cast<::System::Object*>(nullptr)) && (itemScale->Count >= 1)))
    {
        ::ProjectZ::Game1::GameManager->RemoveItem(__S(509), 1);
        ::ProjectZ::Game1::GameManager->StartDialogPath(__S(1588));
        ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(1197), true, 1.0f, 0.0f, false, 0.0f);
        this->_aiComponent->ChangeState(__S(1587), false);
    }
    else
    {
        ::ProjectZ::Game1::GameManager->StartDialogPath(__S(1589));
    }
    return true;
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjMermaidStatue::UpdateFreezePlayer() -> void {
    ::ProjectZ::InGame::Map::MapManager::ObjLink->FreezePlayer();
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjMermaidStatue::InitMoving() -> void {
    ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(1590), true, 1.0f, 0.0f, false, 0.0f);
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjMermaidStatue::MoveTick(double time_) -> void {
    float amount = static_cast<float>(::System::Math::Sin((((static_cast<double>(this->_moveTime) - time_) / static_cast<double>(this->_moveTime)) * 1.5707963267948966)));
    ::Microsoft::Xna::Framework::Vector2 newPosition = ::Microsoft::Xna::Framework::Vector2::Lerp(this->_startPosition, this->_endPosition, amount);
    this->EntityPosition->Set_Vector2(newPosition);
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjMermaidStatue::MoveEnd() -> void {
    this->MoveTick(0.0);
    ::ProjectZ::Game1::GameManager->SaveManager->SetString(this->_strKey, __S(73));
    this->_aiComponent->ChangeState(__S(1476), false);
    ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(1343), true, 1.0f, 0.0f, false, 0.0f);
}

// ---- ObjRollBand.cs
auto ::ProjectZ::InGame::GameObjects::Things::ObjRollBand::__ctor_0() -> ::ProjectZ::InGame::GameObjects::Things::ObjRollBand* {
    this->_collidingObjects = ::System::gc_new<::System::Collections::Generic::List<::ProjectZ::InGame::GameObjects::Base::GameObject*>>();
    this->_animationSpeed = 100;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_s(__S(1621));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjRollBand::__ctor_Map_i_i_i(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY, int32_t direction) -> ::ProjectZ::InGame::GameObjects::Things::ObjRollBand* {
    this->_collidingObjects = ::System::gc_new<::System::Collections::Generic::List<::ProjectZ::InGame::GameObjects::Base::GameObject*>>();
    this->_animationSpeed = 100;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->Tags = ::ProjectZ::InGame::Things::Values_GameObjectTag::Utility);
    (this->_sourceRectangle = ::ProjectZ::InGame::Graphics::Resources::SourceRectangle(__S(1621)));
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>(posX), static_cast<float>(posY), 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(0, 0, 16, 16));
    ((this->_drawPosition).X = (posX + 8));
    ((this->_drawPosition).Y = (posY + 8));
    (this->_direction = static_cast<float>(((static_cast<double>(direction) * 3.141592653589793) / 2.0)));
    (this->_vecRollBand = (::ProjectZ::InGame::GameObjects::Base::AnimationHelper::DirectionOffset->at(((direction + 3) % 4)) * 0.25f));
    (this->_collisionBox = ::ProjectZ::Base::Box(static_cast<float>((posX + 3)), static_cast<float>((posY + 3)), 0.0f, 10.0f, 10.0f, 8.0f));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent>())->__ctor_UpdateTemplate(([&]() { auto __t1 = this; return ::System::Delegate<void()>::Method((intptr_t)1642, __t1, [__t1]() -> void { __t1->Update(); }); }()))));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent>())->__ctor_DrawTemplate_i_CPosition(([&]() { auto __t2 = this; return ::System::Delegate<void(::Microsoft::Xna::Framework::Graphics::SpriteBatch*)>::Method((intptr_t)1643, __t2, [__t2](::Microsoft::Xna::Framework::Graphics::SpriteBatch* __a0) -> void { __t2->Draw(__a0); }); }()), ::ProjectZ::InGame::Things::Values::LayerBottom, this->EntityPosition)));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjRollBand::Update() -> void {
    (this->_animationCount = ((static_cast<int32_t>(::ProjectZ::Game1::TotalGameTime) % (16 * this->_animationSpeed)) / this->_animationSpeed));
    this->_collidingObjects->Clear();
    this->Map->Objects->GetComponentList(this->_collidingObjects, static_cast<int32_t>((this->_collisionBox).get_Left()), static_cast<int32_t>((this->_collisionBox).get_Back()), static_cast<int32_t>((this->_collisionBox).Width), static_cast<int32_t>((this->_collisionBox).Height), ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent::Mask);
    for (::ProjectZ::InGame::GameObjects::Base::GameObject* gameObject : ::System::iter(*(this->_collidingObjects)))
    {
        ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent* gameObjectBody = ::System::cast<::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent>(gameObject->Components->at(::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent::Index));
        if ((this->_collisionBox).Contains_Box(gameObjectBody->BodyBox->Box))
        {
            (gameObjectBody->AdditionalMovementVT = this->_vecRollBand);
        }
    }
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjRollBand::Draw(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch) -> void {
    int32_t sourceY = ((-this->_animationCount) % 16);
    spriteBatch->Draw(::ProjectZ::InGame::Graphics::Resources::get_SprObjects(), ::Microsoft::Xna::Framework::Rectangle((this->_drawPosition).X, (this->_drawPosition).Y, (this->_sourceRectangle).Width, (this->_sourceRectangle).Height), ::System::Nullable<::Microsoft::Xna::Framework::Rectangle>((::Microsoft::Xna::Framework::Rectangle)(::Microsoft::Xna::Framework::Rectangle((this->_sourceRectangle).X, ((this->_sourceRectangle).Y + sourceY), (this->_sourceRectangle).Width, (this->_sourceRectangle).Height))), ::Microsoft::Xna::Framework::Color::get_White(), this->_direction, ::Microsoft::Xna::Framework::Vector2(8.0f, 8.0f), static_cast<::Microsoft::Xna::Framework::Graphics::SpriteEffects>(0), 0.0f);
}

// ---- ObjSwordShot.cs
auto ::ProjectZ::InGame::GameObjects::Things::ObjSwordShot::__ctor(::ProjectZ::InGame::Map::Map* map, ::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition* linkPos, ::Microsoft::Xna::Framework::Vector2 offsetpos, int32_t damage, int32_t direction) -> ::ProjectZ::InGame::GameObjects::Things::ObjSwordShot* {
    this->_damage = 2;
    this->swordbeam_damage = 0;
    this->swordbeam_duration = 600;
    this->swordbeam_speed = 4.0f;
    this->swordbeam_cast2d = false;
    this->light_source = true;
    this->light_red = 255;
    this->light_grn = 255;
    this->light_blu = 255;
    this->light_bright = 1.0f;
    this->light_size = 22;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->CanReset = true);
    (this->OnReset = ([&]() { auto __t1 = this; return ::System::Delegate<void()>::Method((intptr_t)1674, __t1, [__t1]() -> void { __t1->Reset(); }); }()));
    ::System::String* modFile = ::System::IO::Path::Combine(::ProjectZ::InGame::Things::Values::get_PathLAHDMods(), __S(1647));
    ::ProjectZ::InGame::Things::ModFile::Parse(modFile, static_cast<::System::Object*>(this));
    ::Microsoft::Xna::Framework::Vector3 spawnPosition = ::Microsoft::Xna::Framework::Vector3((linkPos->get_X() + (offsetpos).X), (linkPos->get_Y() + (offsetpos).Y), linkPos->Z);
    if (this->swordbeam_cast2d)
    {
        (spawnPosition = ::Microsoft::Xna::Framework::Vector3((linkPos->get_X() + (offsetpos).X), ((linkPos->get_Y() + (offsetpos).Y) - linkPos->Z), 0.0f));
    }
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_Vector3(spawnPosition));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(-8, -8, 16, 16));
    (this->_spawnPosition = ::Microsoft::Xna::Framework::Vector3((spawnPosition).X, (spawnPosition).Y, (spawnPosition).Z));
    (this->_damage = ((this->swordbeam_damage == 0) ? damage : this->swordbeam_damage));
    (this->_damageBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, -3.0f, -3.0f, 0.0f, 6.0f, 6.0f, 8.0f, true));
    (this->_sprite = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite* { auto __t2 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_s_CPosition(__S(1648), this->EntityPosition); (__t2->Color = ::Microsoft::Xna::Framework::Color::get_Transparent()); (__t2->Rotation = ((static_cast<float>((direction - 1)) * 3.1415927f) * 0.5f)); (__t2->DrawOffset = ((-::ProjectZ::InGame::GameObjects::Base::AnimationHelper::DirectionOffset->at(direction)) * 4.0f)); return __t2; }()));
    ::Microsoft::Xna::Framework::Vector2 directionOffset = ::ProjectZ::InGame::GameObjects::Base::AnimationHelper::DirectionOffset->at(((direction + 1) % 4));
    (this->_body = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent* { auto __t3 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent>())->__ctor(this->EntityPosition, (-1 + (static_cast<int32_t>((directionOffset).X) * 2)), (-1 + (static_cast<int32_t>((directionOffset).Y) * 2)), 2, 2, 8); (__t3->VelocityTarget = (::ProjectZ::InGame::GameObjects::Base::AnimationHelper::DirectionOffset->at(direction) * this->swordbeam_speed)); (__t3->CollisionTypes = static_cast<::ProjectZ::InGame::Things::Values_CollisionTypes>(5242881)); (__t3->CollisionTypesIgnore = static_cast<::ProjectZ::InGame::Things::Values_CollisionTypes>(16908288)); (__t3->MoveCollision = ([&]() { auto __t4 = this; return ::System::Delegate<void(::ProjectZ::InGame::Things::Values_BodyCollision)>::Method((intptr_t)1675, __t4, [__t4](::ProjectZ::InGame::Things::Values_BodyCollision __a0) -> void { __t4->OnCollision(__a0); }); }())); (__t3->IgnoreHoles = true); (__t3->IgnoresZ = true); (__t3->IgnoreInsideCollision = false); (__t3->Level = ::ProjectZ::InGame::Map::MapStates::GetLevel(::ProjectZ::InGame::Map::MapManager::ObjLink->get_Body()->CurrentFieldState)); return __t3; }()));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent>())->__ctor_UpdateTemplate(([&]() { auto __t5 = this; return ::System::Delegate<void()>::Method((intptr_t)1676, __t5, [__t5]() -> void { __t5->Update(); }); }()))));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_body));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent>())->__ctor_DrawTemplate_i_CPosition(([&]() { auto __t6 = this; return ::System::Delegate<void(::Microsoft::Xna::Framework::Graphics::SpriteBatch*)>::Method((intptr_t)1677, __t6, [__t6](::Microsoft::Xna::Framework::Graphics::SpriteBatch* __a0) -> void { __t6->Draw(__a0); }); }()), ::ProjectZ::InGame::Things::Values::LayerPlayer, this->EntityPosition)));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::LightDrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::LightDrawComponent>())->__ctor_DrawTemplate(([&]() { auto __t7 = this; return ::System::Delegate<void(::Microsoft::Xna::Framework::Graphics::SpriteBatch*)>::Method((intptr_t)1678, __t7, [__t7](::Microsoft::Xna::Framework::Graphics::SpriteBatch* __a0) -> void { __t7->DrawLight(__a0); }); }()))));
    if (::ProjectZ::InGame::Things::GameSettings::SwBeamShrubs)
    {
        (this->_body->CollisionTypesIgnore = static_cast<::ProjectZ::InGame::Things::Values_CollisionTypes>(25296896));
    }
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjSwordShot::Reset() -> void {
    this->Map->Objects->DeleteObjects->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjSwordShot::Init() -> void {
    ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(1649), true, 1.0f, 0.0f, false, 0.0f);
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjSwordShot::Update() -> void {
    (this->_spawnCounter += ::ProjectZ::Game1::DeltaTime);
    (this->_lightState = static_cast<float>(static_cast<int32_t>((::System::Math::Sin(static_cast<double>((this->_spawnCounter / 10.0f))) + 1.5))));
    if ((this->_spawnCounter > 10.0f))
    {
        if ((this->_spawnCounter > static_cast<float>(this->swordbeam_duration)))
        {
            (this->_sprite->Color = (::Microsoft::Xna::Framework::Color::get_White() * (1.0f - ::System::Math::Clamp(((this->_spawnCounter - static_cast<float>(this->swordbeam_duration)) / 25.0f), 0.0f, 1.0f))));
        }
        else
        {
            (this->_sprite->Color = (::Microsoft::Xna::Framework::Color::get_White() * ::System::Math::Clamp(((this->_spawnCounter - 10.0f) / 15.0f), 0.0f, 1.0f)));
        }
        if ((this->_spawnCounter > static_cast<float>((this->swordbeam_duration + 25))))
        {
            this->Map->Objects->DeleteObjects->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
            return;
        }
    }
    if (((!::ProjectZ::InGame::Map::Camera::get_ClassicMode()) && (!(::ProjectZ::InGame::Map::MapManager::Camera->GetGameView()).Contains(this->EntityPosition->get_Position()))))
    {
        this->OnCollision(::ProjectZ::InGame::Things::Values_BodyCollision::None);
        this->CreateSparkingEffect();
        return;
    }
    else
    {
        if ((::ProjectZ::InGame::Map::Camera::get_ClassicMode() && (!(::ProjectZ::InGame::Map::MapManager::ObjLink->CurrentField).Contains(this->EntityPosition->get_Position()))))
        {
            this->OnCollision(::ProjectZ::InGame::Things::Values_BodyCollision::None);
            this->CreateSparkingEffect();
            return;
        }
    }
    this->DealDamage();
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjSwordShot::Draw(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch) -> void {
    ::Microsoft::Xna::Framework::Vector2 spawnPosVec2 = ::Microsoft::Xna::Framework::Vector2((this->_spawnPosition).X, (this->_spawnPosition).Y);
    float spawnDistance = ((::Microsoft::Xna::Framework::Vector2(this->EntityPosition->get_X(), this->EntityPosition->get_Y()) - spawnPosVec2)).Length();
    int32_t trailCount = 3;
    float distMult = 1.5f;
    {
        int32_t i = 0;
        for (; (i < trailCount); (i++))
        {
            ::Microsoft::Xna::Framework::Vector2 rawDrawPosition = ((::Microsoft::Xna::Framework::Vector2(this->EntityPosition->get_X(), (this->EntityPosition->get_Y() - this->EntityPosition->Z)) + this->_sprite->DrawOffset) - ((::Microsoft::Xna::Framework::Vector2((this->_body->VelocityTarget).X, (this->_body->VelocityTarget).Y) * static_cast<float>((trailCount - i))) * distMult));
            ::Microsoft::Xna::Framework::Vector2 drawPosition = (::ProjectZ::InGame::Things::GameSettings::PixelSnapping ? ::Microsoft::Xna::Framework::Vector2(::System::MathF::Round((rawDrawPosition).X), ::System::MathF::Round((rawDrawPosition).Y)) : rawDrawPosition);
            if ((spawnDistance > ((static_cast<float>((trailCount - i)) * this->swordbeam_speed) * distMult)))
            {
                spriteBatch->Draw(this->_sprite->SprTexture, drawPosition, ::System::Nullable<::Microsoft::Xna::Framework::Rectangle>((::Microsoft::Xna::Framework::Rectangle)(this->_sprite->SourceRectangle)), (this->_sprite->Color * (0.2f + (0.3f * (static_cast<float>((i + 1)) / static_cast<float>(trailCount))))), this->_sprite->Rotation, (this->_sprite->Center * this->_sprite->Scale), ::Microsoft::Xna::Framework::Vector2(this->_sprite->Scale), static_cast<::Microsoft::Xna::Framework::Graphics::SpriteEffects>(0), 0.0f);
            }
        }
    }
    bool changeColor = ((::System::fmod_(::ProjectZ::Game1::TotalGameTime, 133.33333333333334) >= 66.66666666666667) && (static_cast<::System::Object*>(::ProjectZ::InGame::Map::ObjectManager::CurrentEffect) != static_cast<::System::Object*>(::ProjectZ::InGame::Graphics::Resources::DamageSpriteShader0->Effect)));
    if (changeColor)
    {
        spriteBatch->End();
        ::ProjectZ::InGame::Map::ObjectManager::SpriteBatchBegin(spriteBatch, ::ProjectZ::InGame::Graphics::Resources::DamageSpriteShader0);
    }
    this->_sprite->Draw(spriteBatch);
    if (changeColor)
    {
        spriteBatch->End();
        ::ProjectZ::InGame::Map::ObjectManager::SpriteBatchBegin(spriteBatch, static_cast<::ProjectZ::InGame::Graphics::SpriteShader*>(nullptr));
    }
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjSwordShot::OnCollision(::ProjectZ::InGame::Things::Values_BodyCollision collision) -> void {
    if (this->_collided)
    {
        return;
    }
    (this->_collided = true);
    this->DealDamage();
    this->CreateSparkingEffect();
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjSwordShot::DealDamage() -> void {
    if (this->_dealtHit)
    {
        return;
    }
    ::ProjectZ::InGame::Things::Values_HitCollision collision = this->Map->Objects->Hit_GameObject_Vector2_Box_HitType_i_b_b(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this), this->EntityPosition->get_Position(), this->_damageBox->Box, ::ProjectZ::InGame::Things::HitType::SwordShot, this->_damage, false, true);
    if (((collision & static_cast<::ProjectZ::InGame::Things::Values_HitCollision>(3)) != static_cast<::ProjectZ::InGame::Things::Values_HitCollision>(0)))
    {
        (this->_dealtHit = true);
        this->Map->Objects->DeleteObjects->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
    }
    else
    {
        if (((collision & ::ProjectZ::InGame::Things::Values_HitCollision::RepellingParticle) != static_cast<::ProjectZ::InGame::Things::Values_HitCollision>(0)))
        {
            (this->_dealtHit = true);
            this->CreateSparkingEffect();
        }
    }
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjSwordShot::CreateSparkingEffect() -> void {
    ::ProjectZ::InGame::GameObjects::Effects::ObjSwordShotSpark* animation = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Effects::ObjSwordShotSpark>())->__ctor(this->Map, static_cast<int32_t>(this->EntityPosition->get_X()), (static_cast<int32_t>(this->EntityPosition->get_Y()) - static_cast<int32_t>(this->EntityPosition->Z)), 0, 0);
    this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(animation));
    this->Map->Objects->DeleteObjects->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjSwordShot::DrawLight(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch) -> void {
    if ((this->light_source && ::ProjectZ::InGame::Things::GameSettings::ObjectLights))
    {
        ::Microsoft::Xna::Framework::Rectangle _lightRectangle = ::Microsoft::Xna::Framework::Rectangle((static_cast<int32_t>(this->EntityPosition->get_X()) - (this->light_size / 2)), ((static_cast<int32_t>(this->EntityPosition->get_Y()) - (this->light_size / 2)) - static_cast<int32_t>(this->EntityPosition->Z)), this->light_size, this->light_size);
        ::ProjectZ::InGame::Graphics::DrawHelper::DrawLight(spriteBatch, _lightRectangle, (::Microsoft::Xna::Framework::Color(this->light_red, this->light_grn, this->light_blu) * (0.125f + (this->_lightState * this->light_bright))));
    }
}

// ---- CameraField.cs
auto ::ProjectZ::InGame::Map::CameraField::FindClosestCoords() -> void {
    this->CameraFieldList->Clear();
    (this->CameraFieldCoords = ::Microsoft::Xna::Framework::Vector2::get_Zero());
    ::ProjectZ::InGame::Map::Map* map = ([&]() -> ::ProjectZ::InGame::Map::Map* { auto __t1 = ::ProjectZ::InGame::Map::MapManager::ObjLink; return __t1 != nullptr ? (::ProjectZ::InGame::Map::Map*)__t1->Map : static_cast<::ProjectZ::InGame::Map::Map*>(nullptr); }());
    ::ProjectZ::InGame::Map::ObjectManager* objects = ([&]() -> ::ProjectZ::InGame::Map::ObjectManager* { auto __t2 = map; return __t2 != nullptr ? (::ProjectZ::InGame::Map::ObjectManager*)__t2->Objects : static_cast<::ProjectZ::InGame::Map::ObjectManager*>(nullptr); }());
    if ((static_cast<::System::Object*>(objects) == static_cast<::System::Object*>(nullptr)))
    {
        return;
    }
    ::Microsoft::Xna::Framework::Vector2 playerPos = ::ProjectZ::InGame::Map::MapManager::ObjLink->get_CenterPosition();
    ::System::Collections::Generic::List<::ProjectZ::InGame::GameObjects::Base::GameObject*>* objList = objects->GetObjects((static_cast<int32_t>((playerPos).X) - 160), (static_cast<int32_t>((playerPos).Y) - 100), 320, 200);
    for (::ProjectZ::InGame::GameObjects::Base::GameObject* gameObject : ::System::iter(*(objList)))
    {
        ::ProjectZ::InGame::GameObjects::Things::ObjCameraField* camField{};
        if ((((camField = dynamic_cast<::ProjectZ::InGame::GameObjects::Things::ObjCameraField*>(gameObject)) != nullptr)))
        {
            this->CameraFieldList->Add(camField);
        }
    }
    if ((this->CameraFieldList->get_Count() <= 0))
    {
        return;
    }
    ::ProjectZ::InGame::GameObjects::Things::ObjCameraField* closestCam = static_cast<::ProjectZ::InGame::GameObjects::Things::ObjCameraField*>(nullptr);
    float closestDist = 3.4028235E+38f;
    for (::ProjectZ::InGame::GameObjects::Things::ObjCameraField* fieldCenter : ::System::iter(*(this->CameraFieldList)))
    {
        float dist = ::Microsoft::Xna::Framework::Vector2::Distance(playerPos, fieldCenter->EntityPosition->get_Position());
        if ((dist < closestDist))
        {
            (closestDist = dist);
            (closestCam = fieldCenter);
        }
    }
    if ((static_cast<::System::Object*>(closestCam) == static_cast<::System::Object*>(nullptr)))
    {
        return;
    }
    (this->CameraFieldCoords = ::Microsoft::Xna::Framework::Vector2(closestCam->EntityPosition->get_X(), closestCam->EntityPosition->get_Y()));
}

auto ::ProjectZ::InGame::Map::CameraField::ClearList() -> void {
    this->CameraFieldList->Clear();
    (this->CameraFieldCoords = ::Microsoft::Xna::Framework::Vector2::get_Zero());
}

auto ::ProjectZ::InGame::Map::CameraField::SetEndingCameraList(::System::Collections::IEnumerable* endingCameras) -> void {
    this->EndingCameraList->Clear();
    if ((static_cast<::System::Object*>(endingCameras) == static_cast<::System::Object*>(nullptr)))
    {
        return;
    }
    for (::System::Object* gameObject : ::System::iter(*(endingCameras)))
    {
        ::ProjectZ::InGame::GameObjects::Things::ObjCameraFieldEnding* endingCamera{};
        if ((((endingCamera = dynamic_cast<::ProjectZ::InGame::GameObjects::Things::ObjCameraFieldEnding*>(gameObject)) != nullptr)))
        {
            this->EndingCameraList->Add(endingCamera);
        }
    }
    this->EndingCameraList->Sort(::System::Delegate<int32_t(::ProjectZ::InGame::GameObjects::Things::ObjCameraFieldEnding*, ::ProjectZ::InGame::GameObjects::Things::ObjCameraFieldEnding*)>::New({}, [=](::ProjectZ::InGame::GameObjects::Things::ObjCameraFieldEnding* a, ::ProjectZ::InGame::GameObjects::Things::ObjCameraFieldEnding* b) -> int32_t
        {
            return ::System::Prim<int32_t>::CompareTo(a->Index, b->Index);
        }));
}

auto ::ProjectZ::InGame::Map::CameraField::ClearEndingCameraList() -> void {
    this->EndingCameraList->Clear();
}

// ---- HUDOverlay.cs
auto ::ProjectZ::InGame::Overlay::HUDOverlay::__ctor() -> ::ProjectZ::InGame::Overlay::HUDOverlay* {
    this->_itemSlotOverlay = (::System::gc_alloc<::ProjectZ::InGame::Overlay::ItemSlotOverlay>())->__ctor();
    this->custom_items_show = true;
    this->custom_items_scale = 0;
    this->custom_items_offsetx = 0;
    this->custom_items_offsety = 0;
    this->custom_items_red = 255;
    this->custom_items_grn = 255;
    this->custom_items_blu = 190;
    this->custom_items_alpha = 0.65f;
    this->custom_heart_show = true;
    this->custom_heart_scale = 0;
    this->custom_heart_offsetx = 0;
    this->custom_heart_offsety = 0;
    this->custom_heart_red = 255;
    this->custom_heart_grn = 255;
    this->custom_heart_blu = 190;
    this->custom_heart_alpha = 0.65f;
    this->custom_rupee_show = true;
    this->custom_rupee_scale = 0;
    this->custom_rupee_offsetx = 0;
    this->custom_rupee_offsety = 0;
    this->custom_rupee_red = 255;
    this->custom_rupee_grn = 255;
    this->custom_rupee_blu = 190;
    this->custom_rupee_alpha = 0.65f;
    this->custom_keys_show = true;
    this->custom_keys_scale = 0;
    this->custom_keys_offsetx = 0;
    this->custom_keys_offsety = 0;
    this->custom_keys_red = 255;
    this->custom_keys_grn = 255;
    this->custom_keys_blu = 190;
    this->custom_keys_alpha = 0.65f;
    this->custom_sicon_show = true;
    this->custom_sicon_scale = 0;
    this->custom_sicon_offsetx = 0;
    this->custom_sicon_offsety = 0;
    ::System::String* modFile = ::System::IO::Path::Combine(::ProjectZ::InGame::Things::Values::get_PathLAHDMods(), __S(104));
    ::ProjectZ::InGame::Things::ModFile::Parse(modFile, static_cast<::System::Object*>(this));
    (this->ItemsBackgroundColor = (::Microsoft::Xna::Framework::Color(this->custom_items_red, this->custom_items_grn, this->custom_items_blu) * this->custom_items_alpha));
    (this->HeartBackgroundColor = (::Microsoft::Xna::Framework::Color(this->custom_heart_red, this->custom_heart_grn, this->custom_heart_blu) * this->custom_heart_alpha));
    (this->RupeeBackgroundColor = (::Microsoft::Xna::Framework::Color(this->custom_rupee_red, this->custom_rupee_grn, this->custom_rupee_blu) * this->custom_rupee_alpha));
    (this->KeysBackgroundColor = (::Microsoft::Xna::Framework::Color(this->custom_keys_red, this->custom_keys_grn, this->custom_keys_blu) * this->custom_keys_alpha));
    if (this->custom_heart_show)
    {
        (this->_heartBackground = ([&]() -> ::ProjectZ::Base::UI::UiRectangle* { auto __t1 = (::System::gc_alloc<::ProjectZ::Base::UI::UiRectangle>())->__ctor(::Microsoft::Xna::Framework::Rectangle::get_Empty(), __S(82), __S(55), ::ProjectZ::InGame::Things::Values::OverlayBackgroundColor, ::ProjectZ::InGame::Things::Values::OverlayBackgroundBlurColor, static_cast<::System::Delegate<void(::ProjectZ::Base::UI::UiElement*)>*>(nullptr)); (__t1->Radius = 2.0f); (__t1->IsHudElement = true); return __t1; }()));
        ::ProjectZ::Game1::UiManager->AddElement(static_cast<::ProjectZ::Base::UI::UiElement*>(this->_heartBackground), false);
    }
    if (this->custom_rupee_show)
    {
        (this->_rupeeBackground = ([&]() -> ::ProjectZ::Base::UI::UiRectangle* { auto __t2 = (::System::gc_alloc<::ProjectZ::Base::UI::UiRectangle>())->__ctor(::Microsoft::Xna::Framework::Rectangle::get_Empty(), __S(105), __S(55), ::ProjectZ::InGame::Things::Values::OverlayBackgroundColor, ::ProjectZ::InGame::Things::Values::OverlayBackgroundBlurColor, static_cast<::System::Delegate<void(::ProjectZ::Base::UI::UiElement*)>*>(nullptr)); (__t2->Radius = 2.0f); (__t2->IsHudElement = true); return __t2; }()));
        ::ProjectZ::Game1::UiManager->AddElement(static_cast<::ProjectZ::Base::UI::UiElement*>(this->_rupeeBackground), false);
    }
    if (this->custom_keys_show)
    {
        (this->_keyBackground = ([&]() -> ::ProjectZ::Base::UI::UiRectangle* { auto __t3 = (::System::gc_alloc<::ProjectZ::Base::UI::UiRectangle>())->__ctor(::Microsoft::Xna::Framework::Rectangle::get_Empty(), __S(106), __S(55), ::ProjectZ::InGame::Things::Values::OverlayBackgroundColor, ::ProjectZ::InGame::Things::Values::OverlayBackgroundBlurColor, static_cast<::System::Delegate<void(::ProjectZ::Base::UI::UiElement*)>*>(nullptr)); (__t3->Radius = 2.0f); (__t3->IsHudElement = true); return __t3; }()));
        ::ProjectZ::Game1::UiManager->AddElement(static_cast<::ProjectZ::Base::UI::UiElement*>(this->_keyBackground), false);
    }
    if (this->custom_sicon_show)
    {
        (this->_saveIcon = ::ProjectZ::InGame::Graphics::Resources::GetSprite(__S(107)));
    }
    return this;
}

auto ::ProjectZ::InGame::Overlay::HUDOverlay::ResolutionChange() -> void {
    (this->_itemsScale = ((this->custom_items_scale == 0) ? ::ProjectZ::Game1::UiScale : this->custom_items_scale));
    (this->_heartScale = ((this->custom_heart_scale == 0) ? ::ProjectZ::Game1::UiScale : this->custom_heart_scale));
    (this->_rupeeScale = ((this->custom_rupee_scale == 0) ? ::ProjectZ::Game1::UiScale : this->custom_rupee_scale));
    (this->_keysScale = ((this->custom_keys_scale == 0) ? ::ProjectZ::Game1::UiScale : this->custom_keys_scale));
    (this->_siconScale = ((this->custom_sicon_scale == 0) ? ::ProjectZ::Game1::UiScale : this->custom_sicon_scale));
}

auto ::ProjectZ::InGame::Overlay::HUDOverlay::Update(float fadePercentage, float transparency) -> void {
    (this->_saveIconCounter -= ::ProjectZ::Game1::DeltaTime);
    if ((this->_saveIconCounter < 0.0f))
    {
        (this->_saveIconCounter = 0.0f);
    }
    (this->_saveIconTransparency = ::System::Math::Min(::System::Math::Clamp((this->_saveIconCounter / 100.0f), 0.0f, 1.0f), ::System::Math::Clamp(((1000.0f - this->_saveIconCounter) / 100.0f), 0.0f, 1.0f)));
    float scale = ::System::Math::Min((static_cast<float>(::ProjectZ::Game1::WindowWidth) / static_cast<float>(::ProjectZ::InGame::Things::Values::MinWidth)), (static_cast<float>(::ProjectZ::Game1::WindowHeight) / static_cast<float>(::ProjectZ::InGame::Things::Values::get_MinHeight())));
    ((this->_gameUiWindow).Width = static_cast<int32_t>((static_cast<float>(::ProjectZ::InGame::Things::Values::MinWidth) * scale)));
    ((this->_gameUiWindow).Height = static_cast<int32_t>((static_cast<float>(::ProjectZ::InGame::Things::Values::get_MinHeight()) * scale)));
    if (::ProjectZ::Game1::get_PlatformPresentation()->get_UseFullWindowHud())
    {
        ((this->_gameUiWindow).X = 0);
        ((this->_gameUiWindow).Y = 0);
        ((this->_gameUiWindow).Width = ::ProjectZ::Game1::WindowWidth);
        ((this->_gameUiWindow).Height = ::ProjectZ::Game1::WindowHeight);
    }
    else
    {
        float ar = ::Microsoft::Xna::Framework::MathHelper::Clamp((static_cast<float>(::ProjectZ::Game1::WindowWidth) / static_cast<float>(::ProjectZ::Game1::WindowHeight)), 1.0f, 2.0f);
        ((this->_gameUiWindow).Width = ::Microsoft::Xna::Framework::MathHelper::Clamp(static_cast<int32_t>((static_cast<float>(::ProjectZ::Game1::WindowHeight) * ar)), 0, ::ProjectZ::Game1::WindowWidth));
        ((this->_gameUiWindow).Height = ::Microsoft::Xna::Framework::MathHelper::Clamp(static_cast<int32_t>((static_cast<float>(::ProjectZ::Game1::WindowWidth) / ar)), 0, ::ProjectZ::Game1::WindowHeight));
        ((this->_gameUiWindow).X = ((::ProjectZ::Game1::WindowWidth / 2) - ((this->_gameUiWindow).Width / 2)));
        ((this->_gameUiWindow).Y = ((::ProjectZ::Game1::WindowHeight / 2) - ((this->_gameUiWindow).Height / 2)));
    }
    // 3DS port (hand edit, also on the host): with the scaled classic camera the play field is a centered
    // 300x240 box; keep the HUD inside it (8 px margin instead of 16) instead of in the bars.
    if (((::ProjectZ::InGame::Map::Camera::get_ClassicMode() && ::ProjectZ::InGame::Things::GameSettings::ClassicScaling) && (::ProjectZ::InGame::Things::GameSettings::ClassicBorder != 2)))
    {
        int32_t fieldW = static_cast<int32_t>((160.0f * ::ProjectZ::InGame::Map::MapManager::Camera->Scale));
        int32_t fieldH = static_cast<int32_t>((128.0f * ::ProjectZ::InGame::Map::MapManager::Camera->Scale));
        int32_t margin = (8 * ::ProjectZ::Game1::UiScale);
        ((this->_gameUiWindow).X = ((((::ProjectZ::Game1::WindowWidth - fieldW) / 2)) - margin));
        ((this->_gameUiWindow).Y = ((((::ProjectZ::Game1::WindowHeight - fieldH) / 2)) - margin));
        ((this->_gameUiWindow).Width = (fieldW + (2 * margin)));
        ((this->_gameUiWindow).Height = (fieldH + (2 * margin)));
    }
    if (this->custom_heart_show)
    {
        (this->_heartPosition = ::Microsoft::Xna::Framework::Point((((this->_gameUiWindow).X + (16 * ::ProjectZ::Game1::UiScale)) + this->custom_heart_offsetx), (((this->_gameUiWindow).Y + (16 * ::ProjectZ::Game1::UiScale)) + this->custom_heart_offsety)));
        (this->_heartBackground->Rectangle = ::ProjectZ::InGame::Graphics::ItemDrawHelper::GetHeartRectangle(this->_heartPosition, this->_heartScale));
        ((this->_heartBackground->Rectangle).X -= static_cast<int32_t>(((fadePercentage * 10.0f) * static_cast<float>(this->_heartScale))));
        (this->_heartBackground->BackgroundColor = (this->RupeeBackgroundColor * (::dual::g_hudPanel ? transparency : 0.0f)));   // 3DS port (hand edit) [hudpanel]
        (this->_heartBackground->BlurColor = (::ProjectZ::InGame::Things::Values::OverlayBackgroundBlurColor * (::dual::g_hudPanel ? transparency : 0.0f)));   // 3DS port (hand edit) [hudpanel]
    }
    if (this->custom_rupee_show)
    {
        (this->_rubeePosition = ::Microsoft::Xna::Framework::Point((((((this->_gameUiWindow).X + (this->_gameUiWindow).Width) - ((::ProjectZ::InGame::Graphics::ItemDrawHelper::RubeeSize).X * this->_rupeeScale)) - (16 * ::ProjectZ::Game1::UiScale)) + this->custom_rupee_offsetx), (((this->_gameUiWindow).Y + (16 * ::ProjectZ::Game1::UiScale)) + this->custom_rupee_offsety)));
        (this->_rupeeBackground->Rectangle = ::ProjectZ::InGame::Graphics::ItemDrawHelper::GetRubeeRectangle(::Microsoft::Xna::Framework::Point((this->_rubeePosition).X, (this->_rubeePosition).Y), this->_rupeeScale));
        ((this->_rupeeBackground->Rectangle).X += static_cast<int32_t>(((fadePercentage * 10.0f) * static_cast<float>(this->_rupeeScale))));
        (this->_rupeeBackground->BackgroundColor = (this->HeartBackgroundColor * (::dual::g_hudPanel ? transparency : 0.0f)));   // 3DS port (hand edit) [hudpanel]
        (this->_rupeeBackground->BlurColor = (::ProjectZ::InGame::Things::Values::OverlayBackgroundBlurColor * (::dual::g_hudPanel ? transparency : 0.0f)));   // 3DS port (hand edit) [hudpanel]
    }
    if (this->custom_keys_show)
    {
        (this->_keyPosition = ::Microsoft::Xna::Framework::Point((((((this->_gameUiWindow).X + (this->_gameUiWindow).Width) - ((::ProjectZ::InGame::Graphics::ItemDrawHelper::KeySize).X * this->_keysScale)) - (16 * ::ProjectZ::Game1::UiScale)) + this->custom_keys_offsetx), (((this->_gameUiWindow).Y + (32 * this->_rupeeScale)) + this->custom_keys_offsety)));
        (this->_keyBackground->Rectangle = ::ProjectZ::InGame::Graphics::ItemDrawHelper::GetKeyRectangle(::Microsoft::Xna::Framework::Point((this->_keyPosition).X, (this->_keyPosition).Y), this->_keysScale));
        ((this->_keyBackground->Rectangle).X += static_cast<int32_t>(((fadePercentage * 10.0f) * static_cast<float>(this->_keysScale))));
        ::ProjectZ::InGame::Things::GameItemCollected* __t1{};
        if ((((__t1 = ::ProjectZ::Game1::GameManager->GetItem(__S(102))) == nullptr)))
        {
            (this->_keyBackground->BackgroundColor = (::ProjectZ::InGame::Things::Values::OverlayBackgroundColor * 0.0f));
            (this->_keyBackground->BlurColor = (::ProjectZ::InGame::Things::Values::OverlayBackgroundBlurColor * 0.0f));
        }
        else
        {
            (this->_keyBackground->BackgroundColor = (this->KeysBackgroundColor * (::dual::g_hudPanel ? transparency : 0.0f)));   // 3DS port (hand edit) [hudpanel]
            (this->_keyBackground->BlurColor = (::ProjectZ::InGame::Things::Values::OverlayBackgroundBlurColor * (::dual::g_hudPanel ? transparency : 0.0f)));   // 3DS port (hand edit) [hudpanel]
        }
    }
    int32_t direction = (::ProjectZ::InGame::Things::GameSettings::ItemsOnRight ? 1 : -1);
    this->_itemSlotOverlay->UpdatePositions(this->_gameUiWindow, ::Microsoft::Xna::Framework::Point((direction * static_cast<int32_t>(((fadePercentage * 10.0f) * static_cast<float>(::ProjectZ::Game1::UiScale)))), 0), this->_itemsScale);
    if (this->custom_sicon_show)
    {
        (this->_saveIconPosition = ::Microsoft::Xna::Framework::Vector2(static_cast<float>((::ProjectZ::InGame::Things::GameSettings::ItemsOnRight ? (((this->_gameUiWindow).X + ((this->_saveIcon->SourceRectangle).Width * ::ProjectZ::Game1::UiScale)) + this->custom_sicon_offsetx) : (((((this->_gameUiWindow).X + (this->_gameUiWindow).Width) - ((this->_saveIcon->SourceRectangle).Width * ::ProjectZ::Game1::UiScale)) - (16 * this->_siconScale)) + this->custom_sicon_offsetx))), static_cast<float>((((((this->_gameUiWindow).Y + (this->_gameUiWindow).Height) - ((this->_saveIcon->SourceRectangle).Height * ::ProjectZ::Game1::UiScale)) - (16 * this->_siconScale)) + this->custom_sicon_offsety))));
    }
    this->_itemSlotOverlay->SetTransparency(transparency);
}

auto ::ProjectZ::InGame::Overlay::HUDOverlay::DrawTop(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch, float fadePercentage, float transparency) -> void {
    if (::ProjectZ::Base::UI::UiManager::HideOverlay)
    {
        return;
    }
    if (this->custom_items_show)
    {
        ::ProjectZ::InGame::Overlay::ItemSlotOverlay::Draw(spriteBatch, this->custom_items_show, (this->_itemSlotOverlay->ItemSlotPosition + ::Microsoft::Xna::Framework::Point((::ProjectZ::InGame::Things::GameSettings::ItemsOnRight ? 1 : (-1 * static_cast<int32_t>(((fadePercentage * 13.0f) * static_cast<float>(this->_itemsScale))))), 0)), this->_itemsScale, transparency);
    }
    if (this->custom_keys_show)
    {
        ::ProjectZ::InGame::Graphics::ItemDrawHelper::DrawSmallKeys(spriteBatch, (this->_keyPosition + ::Microsoft::Xna::Framework::Point(static_cast<int32_t>(((fadePercentage * 13.0f) * static_cast<float>(this->_keysScale))), 0)), this->_keysScale, (::Microsoft::Xna::Framework::Color::get_White() * transparency));
    }
    if (this->custom_rupee_show)
    {
        ::ProjectZ::InGame::Graphics::ItemDrawHelper::DrawRubee(spriteBatch, (this->_rubeePosition + ::Microsoft::Xna::Framework::Point(static_cast<int32_t>(((fadePercentage * 13.0f) * static_cast<float>(this->_rupeeScale))), 0)), this->_rupeeScale, (::Microsoft::Xna::Framework::Color::get_Black() * transparency));
    }
    if (this->custom_heart_show)
    {
        ::ProjectZ::InGame::Graphics::ItemDrawHelper::DrawHearts(spriteBatch, (this->_heartPosition - ::Microsoft::Xna::Framework::Point(static_cast<int32_t>(((fadePercentage * 13.0f) * static_cast<float>(this->_heartScale))), 0)), this->_heartScale, (::Microsoft::Xna::Framework::Color::get_White() * transparency));
    }
}

auto ::ProjectZ::InGame::Overlay::HUDOverlay::ShowSaveIcon() -> void {
    (this->_saveIconCounter = 1000.0f);
}

auto ::ProjectZ::InGame::Overlay::HUDOverlay::DrawSaveIcon(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch, bool blurEnabled) -> void {
    if (this->custom_sicon_show)
    {
        if (blurEnabled)
        {
            ::ProjectZ::InGame::Graphics::Resources::RoundedCornerBlurEffect->get_Parameters()->get_Item(__S(10))->SetValue(((::ProjectZ::InGame::Things::Values::OverlayBackgroundBlurColor * this->_saveIconTransparency)).ToVector4());
            ::ProjectZ::InGame::Graphics::DrawHelper::DrawNormalized_SpriteBatch_Texture2D_Vector2_Rectangle_Color_f(spriteBatch, this->_saveIcon->Texture, this->_saveIconPosition, this->_saveIcon->ScaledRectangle, (::ProjectZ::InGame::Things::Values::OverlayBackgroundColor * this->_saveIconTransparency), static_cast<float>(this->_siconScale));
        }
        else
        {
            ::ProjectZ::InGame::Graphics::DrawHelper::DrawNormalized_SpriteBatch_Texture2D_Vector2_Rectangle_Color_f(spriteBatch, this->_saveIcon->Texture, this->_saveIconPosition, this->_saveIcon->ScaledRectangle, (::ProjectZ::Base::UI::UiRectangle::OpaqueHudColor * this->_saveIconTransparency), static_cast<float>(this->_siconScale));
        }
    }
}

auto ::ProjectZ::InGame::Overlay::HUDOverlay::get_ShowItems() -> bool {
    return this->custom_items_show;
}

auto ::ProjectZ::InGame::Overlay::HUDOverlay::get_ItemsOffsetX() -> int32_t {
    return this->custom_items_offsetx;
}

auto ::ProjectZ::InGame::Overlay::HUDOverlay::get_ItemsOffsetY() -> int32_t {
    return this->custom_items_offsety;
}

// ---- ShrineSequence.cs
auto ::ProjectZ::InGame::Overlay::Sequences::ShrineSequence::__ctor() -> ::ProjectZ::InGame::Overlay::Sequences::ShrineSequence* {
    this->::ProjectZ::InGame::Overlay::Sequences::GameSequence::__ctor();
    (this->_sequenceWidth = 160);
    (this->_sequenceHeight = 144);
    (this->_usePixelGrid = true);
    this->Sprites->Add(static_cast<::ProjectZ::InGame::Overlay::Sequences::SeqDrawable*>((::System::gc_alloc<::ProjectZ::InGame::Overlay::Sequences::SeqSprite>())->__ctor(__S(205), ::Microsoft::Xna::Framework::Vector2(0.0f, 0.0f), 0, false)));
    return this;
}

auto ::ProjectZ::InGame::Overlay::Sequences::ShrineSequence::Update() -> void {
    this->::ProjectZ::InGame::Overlay::Sequences::GameSequence::Update();
    if (((!::ProjectZ::Game1::GameManager->DialogIsRunning()) && ((::ProjectZ::InGame::Controls::ControlHandler::ButtonReleased(::ProjectZ::InGame::Controls::CButtons::Start) || ::ProjectZ::InGame::Controls::ControlHandler::ButtonPressed(::ProjectZ::InGame::Controls::ControlHandler::CancelButton, false)) || ::ProjectZ::InGame::Controls::ControlHandler::ButtonPressed(::ProjectZ::InGame::Controls::ControlHandler::ConfirmButton, false))))
    {
        ::ProjectZ::Game1::GameManager->InGameOverlay->CloseOverlay();
        ::ProjectZ::InGame::SaveLoad::AchievementManager::Earn(76, true);
    }
}

namespace dual { extern int g_textScale; }

namespace {
bool useChineseDialog() {
    auto* lang = ::ProjectZ::Game1::LanguageManager;
    return lang && ::System::String::op_Equality(lang->CurrentLanguageCode, __S(56));
}

// CN sizes are native pixels, not a 2x enlargement of the normal face.
int chineseDialogPx() { return ::dual::g_textScale > 1 ? 16 : 12; }
int dialogLineHeight() {
    return useChineseDialog() ? chineseDialogPx() : ::ProjectZ::InGame::Graphics::Resources::GameFontHeight;
}

::Microsoft::Xna::Framework::Vector2 measureDialog(::System::String* text) {
    return useChineseDialog() ? ::cn::measure(text, chineseDialogPx()) : ::ProjectZ::InGame::Graphics::DrawHelper::MeasureString(text);
}

// Chinese line breaking needs the same advances as rendering, including mixed ASCII.
// Keep LF/FF (dialogue scroll/page controls) intact, and preserve {centered lines}.
::System::String* wrapChineseDialog(::System::String* input, int budget) {
    const auto& text = input->s;
    std::u16string out;
    out.reserve(text.size());
    const int px = dialogLineHeight();
    const auto nextGlyph = [](std::u16string_view line, size_t& i) -> char16_t {
        auto c = line[i++];
        if (c >= 0xd800 && c <= 0xdbff && i < line.size() && line[i] >= 0xdc00 && line[i] <= 0xdfff) {
            ++i;
            return u'\ufffd';
        }
        return c;
    };
    const float space = std::max(1.0f, ::cn::advance(u' ', px));
    const auto append = [&](std::u16string_view line, bool center) {
        for (size_t i = 0; i < line.size();) {
            size_t end = i, lastSpace = std::u16string_view::npos;
            float width = 0, spaceWidth = 0;
            while (end < line.size()) {
                size_t next = end;
                const char16_t glyph = nextGlyph(line, next);
                const float advance = ::cn::advance(glyph, px);
                if (line[end] == u' ' && end != i) { lastSpace = end; spaceWidth = width; }
                if (end != i && width + advance > budget) break;
                width += advance;
                end = next;
            }
            const bool soft = end < line.size() && lastSpace != std::u16string_view::npos;
            if (soft) { end = lastSpace; width = spaceWidth; }
            if (center) out.append(static_cast<size_t>(std::max(0.0f, (budget - width) / (2 * space))), u' ');
            out.append(line.data() + i, end - i);
            i = end;
            if (soft) while (i < line.size() && line[i] == u' ') ++i;
            if (i < line.size()) out += u'\n';
        }
    };
    for (size_t start = 0; start < text.size();) {
        const size_t end = text.find_first_of(u"\n\f", start);
        const size_t stop = end == std::u16string::npos ? text.size() : end;
        std::u16string_view line(text.data() + start, stop - start);
        while (!line.empty()) {
            const size_t open = line.find(u'{');
            const size_t close = open == std::u16string_view::npos ? open : line.find(u'}', open + 1);
            if (close == std::u16string_view::npos) { append(line, false); break; }
            if (open > 0) { append(line.substr(0, open), false); out += u'\n'; }
            append(line.substr(open + 1, close - open - 1), true);
            line.remove_prefix(close + 1);
            if (!line.empty()) out += u'\n';
        }
        if (stop < text.size()) out += text[stop];
        start = stop + 1;
    }
    return ::System::String::New(std::move(out));
}
} // namespace

// ---- TextboxOverlay.cs
auto ::ProjectZ::InGame::Overlay::TextboxOverlay::__ctor() -> ::ProjectZ::InGame::Overlay::TextboxOverlay* {
    this->_scrollSpeed = 20;
    this->_textboxBackgroundChoice = ::System::Array<::ProjectZ::Base::UI::UiRectangle*>::New(4);
    this->_textboxChoice = ::System::Array<::ProjectZ::InGame::Overlay::TextboxOverlay_ChoiceButton>::New(4);
    this->_paddingLeft = 5;
    this->_paddingRight = 12;
    this->_paddingV = 5;
    this->_textboxMargin = 16;
    this->_dialogBoxWidth = 200;
    this->_running = true;
    this->_openDialog = false;
    this->_uiScale = 4.0f;
    this->textbox_scale = 0.0f;
    this->textbox_offset_x = 0;
    this->textbox_offset_y = 0;
    this->max_textbox_characters = 26;
    this->max_textbox_lines = 3;
    this->textbox_font_color_red = 248;
    this->textbox_font_color_grn = 248;
    this->textbox_font_color_blu = 136;
    this->textbox_background_red = 0;
    this->textbox_background_grn = 0;
    this->textbox_background_blu = 0;
    this->textbox_background_alpha = 0.85f;
    ::System::String* modFile = ::System::IO::Path::Combine(::ProjectZ::InGame::Things::Values::get_PathLAHDMods(), __S(350));
    ::ProjectZ::InGame::Things::ModFile::Parse(modFile, static_cast<::System::Object*>(this));
    (this->MaxCharacters = this->max_textbox_characters);
    (this->MaxLines = this->max_textbox_lines);
    float alpha = (((!::ProjectZ::InGame::Things::GameSettings::DisableUiBlur) || (this->textbox_background_alpha != 0.85f)) ? this->textbox_background_alpha : 0.92f);
    // 3DS port (hand edit): flat, opaque dialog box (no blur behind it, no see-through).
    if ((this->textbox_background_alpha == 0.85f))
    {
        (alpha = 1.0f);
    }
    (this->_fontColor = ::Microsoft::Xna::Framework::Color(this->textbox_font_color_red, this->textbox_font_color_grn, this->textbox_font_color_blu));
    (this->_backgroundColor = (::Microsoft::Xna::Framework::Color(this->textbox_background_red, this->textbox_background_grn, this->textbox_background_blu) * alpha));
    (this->_animator = ::ProjectZ::InGame::SaveLoad::AnimatorSaveLoad::LoadAnimator(__S(351), false));
    (this->_textboxBackground = ([&]() -> ::ProjectZ::Base::UI::UiRectangle* { auto __t1 = (::System::gc_alloc<::ProjectZ::Base::UI::UiRectangle>())->__ctor(::Microsoft::Xna::Framework::Rectangle::get_Empty(), __S(352), __S(55), ::Microsoft::Xna::Framework::Color::get_Transparent(), ::Microsoft::Xna::Framework::Color::get_Transparent(), static_cast<::System::Delegate<void(::ProjectZ::Base::UI::UiElement*)>*>(nullptr)); (__t1->Radius = 3.0f); return __t1; }()));
    ::ProjectZ::Game1::UiManager->AddElement(static_cast<::ProjectZ::Base::UI::UiElement*>(this->_textboxBackground), true);
    {
        int32_t i = 0;
        for (; (i < this->_textboxBackgroundChoice->get_Length()); (i++))
        {
            (this->_textboxBackgroundChoice->at(i) = ([&]() -> ::ProjectZ::Base::UI::UiRectangle* { auto __t2 = (::System::gc_alloc<::ProjectZ::Base::UI::UiRectangle>())->__ctor(::Microsoft::Xna::Framework::Rectangle::get_Empty(), __S(0), __S(55), ::Microsoft::Xna::Framework::Color::get_Transparent(), ::Microsoft::Xna::Framework::Color::get_Transparent(), static_cast<::System::Delegate<void(::ProjectZ::Base::UI::UiElement*)>*>(nullptr)); (__t2->Radius = 3.0f); return __t2; }()));
            ::ProjectZ::Game1::UiManager->AddElement(static_cast<::ProjectZ::Base::UI::UiElement*>(this->_textboxBackgroundChoice->at(i)), true);
        }
    }
    return this;
}

auto ::ProjectZ::InGame::Overlay::TextboxOverlay::Init() -> void {
    (this->IsOpen = false);
    (this->_currentOpacity = 0.0f);
    this->UpdateTextBoxState();
}

auto ::ProjectZ::InGame::Overlay::TextboxOverlay::Update() -> void {
    if (::ProjectZ::InGame::Map::MapManager::ObjLink->IsTransitioning)
    {
        return;
    }
    if ((this->IsOpen && (this->_currentOpacity < 1.0f)))
    {
        (this->_currentOpacity += (0.15f * ::ProjectZ::Game1::TimeMultiplier));
    }
    else
    {
        if (((!this->IsOpen) && (this->_currentOpacity > 0.0f)))
        {
            (this->_currentOpacity -= (0.15f * ::ProjectZ::Game1::TimeMultiplier));
        }
    }
    (this->_currentOpacity = ::Microsoft::Xna::Framework::MathHelper::Clamp(this->_currentOpacity, 0.0f, 1.0f));
    if (((this->_currentOpacity <= 0.0f) && this->_openDialog))
    {
        (this->_openDialog = false);
        ::ProjectZ::Game1::GameManager->SaveManager->SetString(__S(353), __S(7));
    }
    if ((this->_currentOpacity >= 1.0f))
    {
        this->UpdateDialogBox();
    }
    (this->_textboxOffsetY = ((static_cast<float>(::System::Math::Sin(((static_cast<double>((1.0f - this->_currentOpacity)) * 3.141592653589793) / 2.0))) * 3.0f) * this->_uiScale));
    this->UpdateTextBoxState();
    if (((this->_isChoice && (!this->_running)) && this->_end))
    {
        (this->_choicePercentage = ::ProjectZ::InGame::GameObjects::Base::AnimationHelper::MoveToTarget_f_f_f(this->_choicePercentage, 1.0f, (0.075f * ::ProjectZ::Game1::TimeMultiplier)));
        (this->_choiceWidth = 0);
        {
            int32_t i = 0;
            for (; (i < this->_choices->get_Length()); (i++))
            {
                int32_t width = static_cast<int32_t>((((measureDialog(this->_choices->at(i))).X + 8.0f) * this->_uiScale));
                if ((this->_choiceWidth < width))
                {
                    (this->_choiceWidth = width);
                }
            }
        }
        {
            int32_t i = 0;
            for (; (i < this->_choices->get_Length()); (i++))
            {
                if ((this->_choicePercentage >= (static_cast<float>(i) * 0.25f)))
                {
                    ((this->_textboxChoice->at(i)).Percentage = ::ProjectZ::InGame::GameObjects::Base::AnimationHelper::MoveToTarget_f_f_f((this->_textboxChoice->at(i)).Percentage, 1.0f, (0.15f * ::ProjectZ::Game1::TimeMultiplier)));
                }
                ((this->_textboxChoice->at(i)).SelectionPercentage = ::ProjectZ::InGame::GameObjects::Base::AnimationHelper::MoveToTarget_f_f_f((this->_textboxChoice->at(i)).SelectionPercentage, static_cast<float>(((this->_currentChoiceSelection == i) ? 1 : 0)), (0.15f * ::ProjectZ::Game1::TimeMultiplier)));
                int32_t choicePositionY = (this->_dialogBoxHeight + 1);
                int32_t padding = static_cast<int32_t>(((this->_textboxChoice->at(i)).SelectionPercentage * this->_uiScale));
                (this->_textboxBackgroundChoice->at(i)->BackgroundColor = ((::Microsoft::Xna::Framework::Color::Lerp(this->_backgroundColor, this->_fontColor, (this->_textboxChoice->at(i)).SelectionPercentage) * this->_currentOpacity) * (this->_textboxChoice->at(i)).Percentage));
                (this->_textboxBackgroundChoice->at(i)->BlurColor = ((::ProjectZ::InGame::Things::Values::TextboxBlurColor * this->_currentOpacity) * (this->_textboxChoice->at(i)).Percentage));
                (this->_textboxBackgroundChoice->at(i)->Rectangle = ::Microsoft::Xna::Framework::Rectangle(static_cast<int32_t>((((static_cast<float>((((this->_dialogBoxRectangle).X + (this->_dialogBoxRectangle).Width) - (this->_choiceWidth * (this->_choices->get_Length() - i)))) - ((3.0f * this->_uiScale) * static_cast<float>(((this->_choices->get_Length() - 1) - i)))) - static_cast<float>(padding)) - this->_uiScale)), static_cast<int32_t>(((((static_cast<float>((this->_dialogBoxRectangle).Y) + (static_cast<float>(choicePositionY) * this->_uiScale)) + static_cast<float>(static_cast<int32_t>(this->_textboxOffsetY))) - static_cast<float>(padding)) + static_cast<float>(static_cast<int32_t>(((::System::Math::Sin(((static_cast<double>((1.0f - (this->_textboxChoice->at(i)).Percentage)) * 3.141592653589793) / 2.0)) * 4.0) * static_cast<double>(this->_uiScale)))))), (this->_choiceWidth + (2 * padding)), static_cast<int32_t>(((static_cast<float>((dialogLineHeight() + 4)) * this->_uiScale) + static_cast<float>((2 * padding))))));
            }
        }
    }
    this->UpdateGameState();
}

auto ::ProjectZ::InGame::Overlay::TextboxOverlay::UpdateTextBoxState() -> void {
    (this->_textboxBackground->BackgroundColor = (this->_backgroundColor * this->_currentOpacity));
    (this->_textboxBackground->BlurColor = (::ProjectZ::InGame::Things::Values::TextboxBlurColor * this->_currentOpacity));
    ((this->_textboxBackground->Rectangle).Y = ((this->_dialogBoxRectangle).Y + static_cast<int32_t>(this->_textboxOffsetY)));
}

auto ::ProjectZ::InGame::Overlay::TextboxOverlay::UpdateGameState() -> void {
    if (::ProjectZ::InGame::Map::MapManager::ObjLink->IsTransitioning)
    {
        return;
    }
    if ((this->_openDialog && (!this->UpdateObjects)))
    {
        (::ProjectZ::Game1::UpdateGame = false);
    }
    if ((this->_openDialog && this->UpdateObjects))
    {
        ::ProjectZ::InGame::Map::MapManager::ObjLink->FreezePlayer();
    }
}

auto ::ProjectZ::InGame::Overlay::TextboxOverlay::DrawTop(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch) -> void {
    if ((this->_currentOpacity <= 0.0f))
    {
        return;
    }
    using namespace ::Microsoft::Xna::Framework;
    const float textY = this->DialogBoxTextBox.Y + this->_textboxOffsetY;
    const float baseY = textY + this->_textOffsetY * this->_uiScale;
    const float line = dialogLineHeight() * this->_uiScale;
    const auto drawLine = [&](::System::String* text, float y, Color color) {
        const Vector2 pos(static_cast<float>(this->DialogBoxTextBox.X), y);
        if (useChineseDialog()) {
            Rectangle clip = this->DialogBoxTextBox;
            clip.Y = static_cast<int32_t>(textY);
            ::cn::draw(spriteBatch, text, pos, color, chineseDialogPx(), 0.0f,
                Vector2::get_Zero(), Vector2(this->_uiScale), ::Microsoft::Xna::Framework::Graphics::SpriteEffects::None, 0.0f,
                ::System::Nullable<Rectangle>(clip));
        } else {
            ::ProjectZ::InGame::Graphics::DrawHelper::DrawString_SpriteBatch_s_Vector2_Color_f_Vector2_f_SpriteEffects_f(
                spriteBatch, text, pos, color, 0.0f, Vector2::get_Zero(), this->_uiScale, ::Microsoft::Xna::Framework::Graphics::SpriteEffects::None, 0.0f);
        }
    };
    float scrollOffset = 0.0f;
    if (this->_textScrolling) {
        const float percent = this->_scrollCounter / 125.0f;
        scrollOffset = percent * line;
        drawLine(this->_scrollText, baseY - line + scrollOffset,
                 this->_fontColor * this->_currentOpacity * ::System::Math::Clamp(percent * 2.0f - 1.0f, 0.0f, 1.0f));
    }
    drawLine(this->_strDialog, baseY + scrollOffset, this->_fontColor * this->_currentOpacity);
    if (((!this->_running) && (!this->_end)))
    {
        this->_animator->DrawBasic(spriteBatch, ::Microsoft::Xna::Framework::Vector2((static_cast<float>((this->_dialogBoxRectangle).get_Right()) - (this->_uiScale * 2.0f)), (static_cast<float>((this->_dialogBoxRectangle).get_Bottom()) - (this->_uiScale * 2.0f))), ::Microsoft::Xna::Framework::Color::get_White(), this->_uiScale);
    }
    if (((this->_isChoice && (!this->_running)) && this->_end))
    {
        {
            int32_t i = 0;
            for (; (i < this->_choices->get_Length()); (i++))
            {
                ::Microsoft::Xna::Framework::Vector2 textSize = measureDialog(this->_choices->at(i));
                ::Microsoft::Xna::Framework::Color color = ::Microsoft::Xna::Framework::Color::Lerp(this->_fontColor, this->_backgroundColor, (this->_textboxChoice->at(i)).SelectionPercentage);
                float posX = (static_cast<float>(((this->_textboxBackgroundChoice->at(i)->Rectangle).X + ((this->_textboxBackgroundChoice->at(i)->Rectangle).Width / 2))) - (((textSize).X * this->_uiScale) / 2.0f));
                float posY = ((static_cast<float>(((this->_textboxBackgroundChoice->at(i)->Rectangle).Y + ((this->_textboxBackgroundChoice->at(i)->Rectangle).Height / 2))) - (((textSize).Y * this->_uiScale) / 2.0f)) + this->_uiScale);
                const Vector2 pos(static_cast<float>(static_cast<int32_t>(posX)), static_cast<float>(static_cast<int32_t>(posY)));
                const Color tint = (color * this->_currentOpacity) * this->_textboxChoice->at(i).Percentage;
                if (useChineseDialog()) ::cn::draw(spriteBatch, this->_choices->at(i), pos, tint, chineseDialogPx());
                else ::ProjectZ::InGame::Graphics::DrawHelper::DrawString_SpriteBatch_s_Vector2_Color_f_Vector2_f_SpriteEffects_f(
                    spriteBatch, this->_choices->at(i), pos, tint, 0.0f, Vector2::get_Zero(), this->_uiScale,
                    ::Microsoft::Xna::Framework::Graphics::SpriteEffects::None, 0.0f);
            }
        }
    }
}

auto ::ProjectZ::InGame::Overlay::TextboxOverlay::UpdateDialogBox() -> void {
    this->_animator->Update();
    if (((this->_isChoice && (!this->_running)) && this->_end))
    {
        this->ChoiceUpdate();
    }
    if (this->_textScrolling)
    {
        (this->_scrollCounter -= ::ProjectZ::Game1::DeltaTime);
        if ((this->_scrollCounter <= 0.0f))
        {
            (this->_textScrolling = false);
            (this->_scrollCounter = 0.0f);
        }
        return;
    }
    bool confirmPressed = ::ProjectZ::InGame::Controls::ControlHandler::ButtonPressed(::ProjectZ::InGame::Controls::ControlHandler::ConfirmButton, false);
    bool cancelPressed = ::ProjectZ::InGame::Controls::ControlHandler::ButtonPressed(::ProjectZ::InGame::Controls::ControlHandler::CancelButton, false);
    bool startPressed = (::ProjectZ::InGame::Controls::ControlHandler::ButtonPressed(::ProjectZ::InGame::Controls::CButtons::Start, false) && ::ProjectZ::InGame::Things::GameSettings::DialogSkip);
    if (startPressed)
    {
        (this->_skipToEnd = true);
        (this->_scrollSpeed = 100);
    }
    if ((((confirmPressed || cancelPressed) || startPressed) || this->_skipToEnd))
    {
        if (this->_end)
        {
            if (((!this->_isChoice) || (this->_isChoice && confirmPressed)))
            {
                (this->OwlMode = false);
                (this->IsOpen = false);
                ::ProjectZ::Base::InputHandler::ResetInputState();
                if ((this->_isChoice && confirmPressed))
                {
                    ::ProjectZ::Game1::GameManager->SaveManager->SetString(this->_choiceKey, ::System::Prim<int32_t>::ToString(this->_currentChoiceSelection));
                }
                ::ProjectZ::InGame::Map::MapManager::ObjLink->ToggleBlockButton(false);
            }
        }
        else
        {
            if ((!this->_running))
            {
                (this->_textMult = static_cast<float>((this->_skipToEnd ? 350 : 1)));
                (this->_running = true);
                if (this->_boxEnd)
                {
                    (this->_currentLine = 0);
                    (this->_currentState += (this->_currentDialogCount + 1));
                    (this->_currentDialogCount = 0);
                    (this->_textScrollCounter = -150.0f);
                    (this->_strDialog = __S(0));
                    (this->_textOffsetY = this->CalculateTextOffsetY(this->_strFullText));
                }
                else
                {
                    (this->_currentLineAddition = 0);
                }
            }
            else
            {
                (this->_textMult = static_cast<float>((this->_skipToEnd ? 350 : 4)));
            }
        }
    }
    if (this->_running)
    {
        (this->_textScrollCounter += (::ProjectZ::Game1::DeltaTime * this->_textMult));
    }
    bool updated = false;
    while (((this->_running && ((this->_currentState + this->_currentDialogCount) < this->_strFullText->get_Length())) && (this->_textScrollCounter > static_cast<float>(this->_scrollSpeed))))
    {
        (updated = true);
        (this->_textScrollCounter -= static_cast<float>(this->_scrollSpeed));
        this->NextLetter(false);
    }
    if (updated)
    {
        (this->_strDialog = this->_strFullText->Substring(this->_currentState, this->_currentDialogCount));
    }
    if ((this->_running && ((this->_currentState + this->_currentDialogCount) >= this->_strFullText->get_Length())))
    {
        (this->_end = true);
        (this->_running = false);
        ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(34), true, 1.0f, 0.0f, false, 0.0f);
    }
}

auto ::ProjectZ::InGame::Overlay::TextboxOverlay::NextLetter(bool fastForward) -> void {
    if ((static_cast<int32_t>(this->_strFullText->get_Chars((this->_currentState + this->_currentDialogCount))) == 12))
    {
        this->_animator->Stop();
        this->_animator->Play_s(__S(96));
        (this->_boxEnd = true);
        (this->_running = false);
        (this->_currentLineAddition = this->MaxLines);
        return;
    }
    if ((static_cast<int32_t>(this->_strFullText->get_Chars((this->_currentState + this->_currentDialogCount))) == 10))
    {
        if (((this->_currentLine + 1) < this->MaxLines))
        {
            (this->_currentLine++);
        }
        else
        {
            if ((this->_currentLineAddition < this->MaxLines))
            {
                (this->_currentLineAddition++);
                (this->_textScrolling = true);
                (this->_scrollCounter = 125.0f);
                int32_t offset = ((this->_strFullText->IndexOf((char16_t)10, this->_currentState) - this->_currentState) + 1);
                (this->_scrollText = this->_strFullText->Substring(this->_currentState, offset));
                (this->_strDialog = this->_strFullText->Substring(this->_currentState, this->_currentDialogCount));
                (this->_currentState += offset);
                (this->_currentDialogCount -= offset);
            }
            else
            {
                this->_animator->Stop();
                this->_animator->Play_s(__S(96));
                (this->_boxEnd = false);
                (this->_running = false);
                if ((!fastForward))
                {
                    ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(34), true, 1.0f, 0.0f, false, 0.0f);
                }
                return;
            }
        }
    }
    bool isMonkey = ::ProjectZ::Game1::GameManager->get_CurrentDialogKey()->StartsWith(__S(354));
    if (((((!fastForward) && isMonkey) && this->_running) && ((this->_currentDialogCount % 7) == 0)))
    {
        ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(355), true, 1.0f, 0.0f, false, 0.0f);
    }
    else
    {
        if (((((!fastForward) && (!this->OwlMode)) && this->_running) && ((this->_currentDialogCount % 6) == 0)))
        {
            ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(356), true, 1.0f, 0.0f, false, 0.0f);
        }
        else
        {
            if (((((!fastForward) && this->OwlMode) && this->_running) && ((this->_currentDialogCount % 28) == 0)))
            {
                ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(357), true, 1.0f, 0.0f, false, 0.0f);
            }
        }
    }
    (this->_currentDialogCount++);
}

auto ::ProjectZ::InGame::Overlay::TextboxOverlay::ChoiceUpdate() -> void {
    int32_t newSelection = this->_currentChoiceSelection;
    ::Microsoft::Xna::Framework::Vector2 direction = ::ProjectZ::InGame::Controls::ControlHandler::GetMoveVector2();
    int32_t dir = ::ProjectZ::InGame::GameObjects::Base::AnimationHelper::GetDirection(direction, 3.926991f);
    if ((((direction).Length() > 0.0f) && ((dir == 0) || (dir == 2))))
    {
        (this->_selectionCounter -= ::ProjectZ::Game1::DeltaTime);
        if ((this->_selectionCounter <= 0.0f))
        {
            (this->_selectionCounter += 250.0f);
            if ((dir == 0))
            {
                (newSelection--);
            }
            else
            {
                if ((dir == 2))
                {
                    (newSelection++);
                }
            }
        }
    }
    else
    {
        (this->_selectionCounter = 0.0f);
    }
    (newSelection = ::Microsoft::Xna::Framework::MathHelper::Clamp(newSelection, 0, (this->_choices->get_Length() - 1)));
    if ((this->_currentChoiceSelection != newSelection))
    {
        (this->_currentChoiceSelection = newSelection);
        ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(41), true, 1.0f, 0.0f, false, 0.0f);
    }
}

auto ::ProjectZ::InGame::Overlay::TextboxOverlay::ResolutionChange() -> void {
    if (useChineseDialog()) {
        this->_uiScale = 1.0f;
        this->SetUpDialogBox();
        return;
    }
    if ((this->textbox_scale > 0.0f))
    {
        (this->_uiScale = this->textbox_scale);
    }
    else
    {
        (this->_uiScale = static_cast<float>(::ProjectZ::Game1::UiScale));
    }
#ifdef __3DS__
    if (this->textbox_scale <= 0.0f && ::dual::g_textScale > 1)   // [textsize] Video "Text Size"
        (this->_uiScale = static_cast<float>(::ProjectZ::Game1::UiScale * ::dual::g_textScale));
#endif
    this->SetUpDialogBox();
}

auto ::ProjectZ::InGame::Overlay::TextboxOverlay::SetUpDialogBox() -> void {
    (this->_letterSize = ::Microsoft::Xna::Framework::Point(static_cast<int32_t>((::ProjectZ::InGame::Graphics::DrawHelper::MeasureString(__S(17))).X), static_cast<int32_t>((::ProjectZ::InGame::Graphics::DrawHelper::MeasureString(__S(17))).Y)));
    (this->_dialogBoxWidth = ((((this->_letterSize).X * this->MaxCharacters) + this->_paddingLeft) + this->_paddingRight));
    (this->_dialogBoxHeight = (((this->_letterSize).Y * this->MaxLines) + (this->_paddingV * 2)));
    if (useChineseDialog()) {
        // Keep the nominal 8 px-per-cell box width; wrap using native CN advances.
        const int padding = this->_paddingLeft + this->_paddingRight;
        const int screenWidth = ::ProjectZ::Game1::WindowWidth;
        const int maxWidth = screenWidth > 0 ? static_cast<int>((screenWidth - 16) / std::max(1.0f, this->_uiScale)) : 208 + padding;
        this->_dialogBoxWidth = std::max<int>(16 + padding, std::min<int>(8 * this->MaxCharacters + padding, maxWidth));
        this->_dialogBoxHeight = dialogLineHeight() * this->MaxLines + this->_paddingV * 2;
    }
    (this->_dialogBoxRectangle = ::Microsoft::Xna::Framework::Rectangle(static_cast<int32_t>(((static_cast<float>((::ProjectZ::Game1::WindowWidth / 2)) - ((static_cast<float>(this->_dialogBoxWidth) * this->_uiScale) / 2.0f)) + (static_cast<float>(this->textbox_offset_x) * this->_uiScale))), static_cast<int32_t>((((static_cast<float>(::ProjectZ::Game1::WindowHeight) - (this->_uiScale * static_cast<float>(this->_dialogBoxHeight))) - (this->_uiScale * static_cast<float>(this->_textboxMargin))) + (static_cast<float>(this->textbox_offset_y) * this->_uiScale))), static_cast<int32_t>((static_cast<float>(this->_dialogBoxWidth) * this->_uiScale)), static_cast<int32_t>((static_cast<float>(this->_dialogBoxHeight) * this->_uiScale))));
    (this->DialogBoxTextBox = ::Microsoft::Xna::Framework::Rectangle(static_cast<int32_t>((static_cast<float>((this->_dialogBoxRectangle).X) + (static_cast<float>(this->_paddingLeft) * this->_uiScale))), static_cast<int32_t>((static_cast<float>((this->_dialogBoxRectangle).Y) + (static_cast<float>(this->_paddingV) * this->_uiScale))), static_cast<int32_t>((static_cast<float>((this->_dialogBoxRectangle).Width) - (static_cast<float>((this->_paddingLeft + this->_paddingRight)) * this->_uiScale))), static_cast<int32_t>((static_cast<float>((this->_dialogBoxRectangle).Height) - (static_cast<float>((this->_paddingV * 2)) * this->_uiScale)))));
    (this->_textboxBackground->Rectangle = this->_dialogBoxRectangle);
}

auto ::ProjectZ::InGame::Overlay::TextboxOverlay::StartDialog(::System::String* dialogText) -> void {
    (this->_openDialog = true);
    ::ProjectZ::Game1::GameManager->SaveManager->SetString(__S(353), __S(73));
    (this->_currentLine = 0);
    (this->_currentLineAddition = this->MaxLines);
    (this->_currentState = 0);
    (this->_currentDialogCount = 0);
    (this->_textMult = 1.0f);
    (this->_skipToEnd = false);
    (this->_scrollSpeed = 20);
    (this->_textScrollCounter = 0.0f);
    if (useChineseDialog()) this->ResolutionChange();
    (this->_strFullText = this->SetUpString(dialogText));
    (this->_textOffsetY = this->CalculateTextOffsetY(this->_strFullText));
    (this->_strDialog = __S(0));
    (this->_end = false);
    (this->IsOpen = true);
    (this->_running = true);
    (this->_isChoice = false);
    this->ResetChoice();
    this->UpdateGameState();
}

auto ::ProjectZ::InGame::Overlay::TextboxOverlay::StartChoice(::System::String* choiceKey, ::System::String* choiceText, ::System::Array<::System::String*>* choices) -> void {
    (this->_openDialog = true);
    ::ProjectZ::Game1::GameManager->SaveManager->SetString(__S(353), __S(73));
    (this->_currentLine = 0);
    (this->_currentLineAddition = this->MaxLines);
    (this->_currentState = 0);
    (this->_currentDialogCount = 0);
    (this->_textMult = 1.0f);
    (this->_skipToEnd = false);
    (this->_scrollSpeed = 20);
    (this->_textScrollCounter = 0.0f);
    (this->_choiceKey = choiceKey);
    if (useChineseDialog()) this->ResolutionChange();
    (this->_strFullText = this->SetUpString(choiceText));
    (this->_textOffsetY = this->CalculateTextOffsetY(this->_strFullText));
    (this->_choices = choices);
    (this->_strDialog = __S(0));
    (this->_end = false);
    (this->IsOpen = true);
    (this->_running = true);
    (this->_isChoice = true);
    this->ResetChoice();
    this->UpdateGameState();
}

auto ::ProjectZ::InGame::Overlay::TextboxOverlay::ResetChoice() -> void {
    (this->_choicePercentage = 0.0f);
    {
        int32_t i = 0;
        for (; (i < this->_textboxChoice->get_Length()); (i++))
        {
            ((this->_textboxChoice->at(i)).Percentage = 0.0f);
            ((this->_textboxChoice->at(i)).SelectionPercentage = 0.0f);
            (this->_textboxBackgroundChoice->at(i)->BlurColor = ::Microsoft::Xna::Framework::Color::get_Transparent());
            (this->_textboxBackgroundChoice->at(i)->BackgroundColor = ::Microsoft::Xna::Framework::Color::get_Transparent());
        }
    }
    (this->_currentChoiceSelection = 0);
    ((this->_textboxChoice->at(0)).SelectionPercentage = 1.0f);
}

auto ::ProjectZ::InGame::Overlay::TextboxOverlay::ReplaceKeys(::System::String* inputString) -> ::System::String* {
    if (!inputString) return nullptr;
    int32_t cursor = 0;
    while (cursor < inputString->get_Length()) {
        const int32_t open = inputString->IndexOf((char16_t)91, cursor);
        if (open < 0 || open + 1 >= inputString->get_Length()) break;
        const int32_t close = inputString->IndexOf((char16_t)93, open + 1);
        if (close < 0) break;
        auto* key = inputString->Substring(open + 1, close - open - 1);
        auto* value = ::ProjectZ::Game1::GameManager->SaveManager->GetString_s(key);
        if (value) {
            inputString = inputString->Remove(open, close - open + 1)->Insert(open, value);
            cursor = open + value->get_Length();
        } else {
            cursor = close + 1;
        }
    }
    return inputString;
}

auto ::ProjectZ::InGame::Overlay::TextboxOverlay::SetUpString(::System::String* inputString) -> ::System::String* {
    (inputString = this->ReplaceKeys(inputString));
    return this->SetUpStringSplit(inputString);
}

auto ::ProjectZ::InGame::Overlay::TextboxOverlay::CalculateTextOffsetY(::System::String* inputString) -> int32_t {
    int32_t fIndex = inputString->IndexOf((char16_t)12, this->_currentState);
    if ((fIndex > 0))
    {
        (inputString = inputString->Substring(this->_currentState, ((-this->_currentState) + fIndex)));
    }
    else
    {
        (inputString = inputString->Substring(this->_currentState));
    }
    int32_t lineBreaks = ::System::Linq::Enumerable::Count<char16_t>(static_cast<::System::Collections::Generic::IEnumerable<char16_t>*>(inputString), ::System::Delegate<bool(char16_t)>::New({}, [=](char16_t c) -> bool
        {
            return (static_cast<int32_t>(c) == 10);
        }));
    if ((lineBreaks < 2))
    {
        return ((((this->MaxLines - lineBreaks) - 1) * dialogLineHeight()) / 2);
    }
    else
    {
        return 0;
    }
}

auto ::ProjectZ::InGame::Overlay::TextboxOverlay::SetUpStringSplit(::System::String* inputString) -> ::System::String* {
    if (::System::String::op_Equality(inputString, static_cast<::System::String*>(nullptr)))
    {
        return __S(358);
    }
    (inputString = inputString->Replace(__S(359), __S(18)));
    (inputString = inputString->Replace(__S(360), __S(361)));
    if (useChineseDialog()) {
        return wrapChineseDialog(inputString, std::max<int>(16, this->_dialogBoxWidth - this->_paddingLeft - this->_paddingRight));
    }
    ::System::String* outString = __S(0);
    int32_t currentState = 0;
    int32_t lines = 0;
    while ((currentState < inputString->get_Length()))
    {
        (lines++);
        ::System::String* subString = inputString->Substring(currentState, ::System::Math::Min(this->MaxCharacters, (inputString->get_Length() - currentState)));
        int32_t indexN = subString->IndexOf((char16_t)10);
        int32_t indexF = subString->IndexOf((char16_t)12);
        int32_t indexC = subString->IndexOf(__S(362));
        (indexN = ((indexN == -1) ? 999 : indexN));
        (indexF = ((indexF == -1) ? 999 : indexF));
        (indexC = ((indexC == -1) ? 999 : indexC));
        if ((((indexC != 999) && (indexC < indexN)) && (indexC < indexF)))
        {
            if ((indexC != 0))
            {
                (outString = ::System::String::Concat(outString, ::System::String::Concat(subString->Substring(0, indexC), __S(18))));
                (currentState += indexC);
                continue;
            }
            int32_t closeIndex = subString->IndexOf((char16_t)125, indexC);
            if ((closeIndex != -1))
            {
                ::System::String* strCenter = subString->Substring((indexC + 1), (closeIndex - (indexC + 1)));
                {
                    int32_t i = 0;
                    for (; (i < ((this->MaxCharacters - strCenter->get_Length()) / 2)); (i++))
                    {
                        (outString = ::System::String::Concat(outString, __S(363)));
                    }
                }
                (outString = ::System::String::Concat(outString, strCenter));
                if (((((currentState + closeIndex) + 1) < inputString->get_Length()) && (static_cast<int32_t>(inputString->get_Chars(((currentState + closeIndex) + 1))) != 12)))
                {
                    (outString = ::System::String::Concat(outString, __S(18)));
                }
                (currentState += (closeIndex + 1));
            }
            else
            {
                (currentState += this->MaxCharacters);
                (outString = ::System::String::Concat(outString, subString));
            }
        }
        else
        {
            if ((((indexN != 999) && (indexN < indexC)) && (indexN < indexF)))
            {
                (currentState = ((currentState + indexN) + 1));
                (outString = ::System::String::Concat(outString, subString->Substring(0, (indexN + 1))));
            }
            else
            {
                if ((indexF != 999))
                {
                    (currentState = ((currentState + indexF) + 1));
                    (outString = ::System::String::Concat(outString, ::System::String::Concat(subString->Substring(0, indexF), __S(361))));
                }
                else
                {
                    if (((inputString->get_Length() - currentState) <= this->MaxCharacters))
                    {
                        (outString = ::System::String::Concat(outString, subString));
                        break;
                    }
                    else
                    {
                        bool splitString = false;
                        {
                            int32_t i = 0;
                            for (; (i < this->MaxCharacters); (i++))
                            {
                                if ((static_cast<int32_t>(inputString->get_Chars(((currentState + this->MaxCharacters) - i))) == 32))
                                {
                                    (splitString = true);
                                    (outString = ::System::String::Concat(outString, ::System::String::Concat(inputString->Substring(currentState, (this->MaxCharacters - i)), __S(18))));
                                    (currentState = (((currentState + this->MaxCharacters) - i) + 1));
                                    break;
                                }
                            }
                        }
                        if ((!splitString))
                        {
                            (outString = ::System::String::Concat(outString, ::System::String::Concat(inputString->Substring(currentState, this->MaxCharacters), __S(18))));
                            (currentState = (currentState + this->MaxCharacters));
                        }
                    }
                }
            }
        }
    }
    return outString;
}

auto ::ProjectZ::InGame::Overlay::TextboxOverlay::get_TransitionState() -> float {
    return this->_currentOpacity;
}

auto ::ProjectZ::InGame::Overlay::TextboxOverlay::get_TextboxBackground() -> ::ProjectZ::Base::UI::UiRectangle* {
    return this->_textboxBackground;
}

auto ::ProjectZ::InGame::Overlay::TextboxOverlay::get_TextboxBackgroundChoice() -> ::System::Array<::ProjectZ::Base::UI::UiRectangle*>* {
    return this->_textboxBackgroundChoice;
}

// ---- SaveManager.cs
auto ::ProjectZ::InGame::SaveLoad::SaveManager::HasInstrument(int32_t index_) -> bool {
    if ((((static_cast<::System::Object*>(this->_hasInstruments) == static_cast<::System::Object*>(nullptr)) || (index_ < 0)) || (index_ >= this->_hasInstruments->get_Length())))
    {
        return false;
    }
    return this->_hasInstruments->at(index_);
}

auto ::ProjectZ::InGame::SaveLoad::SaveManager::GetSaveFilePath() -> ::System::String* {
    return ::ProjectZ::Game1::get_UserDataPaths()->get_SaveDirectory();
}

auto ::ProjectZ::InGame::SaveLoad::SaveManager::GetSettingsFile() -> ::System::String* {
    return ::ProjectZ::Game1::get_UserDataPaths()->get_SettingsFilePath();
}

auto ::ProjectZ::InGame::SaveLoad::SaveManager::GetAdvancedFile() -> ::System::String* {
    return ::ProjectZ::Game1::get_UserDataPaths()->get_AdvancedFilePath();
}

auto ::ProjectZ::InGame::SaveLoad::SaveManager::Save_s_i(::System::String* filePath, int32_t retries) -> void {
    {
        int32_t i = 0;
        for (; (i < retries); (i++))
        {
            {
                try
                {
                    this->Save_s(filePath);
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
    ::System::Diagnostics::Debug::WriteLine(__S(3598));
}

auto ::ProjectZ::InGame::SaveLoad::SaveManager::Save_s(::System::String* filePath) -> void {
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
                    for (::System::Collections::Generic::KeyValuePair<::System::String*, bool> element : ::System::iter(*(this->_boolDictionary)))
                    {
                        __emit(::System::String::Concat(::System::String::Concat(::System::String::Concat(__S(3599), (element).get_Key()), __S(363)), ::System::ToStr((element).get_Value())));
                    }
                    for (::System::Collections::Generic::KeyValuePair<::System::String*, int32_t> element : ::System::iter(*(this->_intDictionary)))
                    {
                        __emit(::System::String::Concat(::System::String::Concat(::System::String::Concat(__S(3600), (element).get_Key()), __S(363)), ::System::ToStr((element).get_Value())));
                    }
                    for (::System::Collections::Generic::KeyValuePair<::System::String*, float> element : ::System::iter(*(this->_floatDictionary)))
                    {
                        __emit(::System::String::Concat(::System::String::Concat(::System::String::Concat(__S(3601), (element).get_Key()), __S(363)), ::System::Prim<float>::ToString((element).get_Value(), static_cast<::System::IFormatProvider*>(::System::Globalization::CultureInfo::get_InvariantCulture()))));
                    }
                    for (::System::Collections::Generic::KeyValuePair<::System::String*, ::System::String*> element : ::System::iter(*(this->_stringDictionary)))
                    {
                        __emit(::System::String::Concat(::System::String::Concat(::System::String::Concat(__S(3602), (element).get_Key()), __S(363)), (element).get_Value()));
                    }
                }
    ::System::IO::File::__replaceTextFile(tempPath, filePath, __text);
}

auto ::ProjectZ::InGame::SaveLoad::SaveManager::Reset() -> void {
    this->_boolDictionary->Clear();
    this->_intDictionary->Clear();
    this->_floatDictionary->Clear();
    this->_stringDictionary->Clear();
    (this->_shellCount = 0);
    (this->_hasSwordLevel2 = false);
    (this->_hasMirrorShield = false);
    (this->_hasInstruments = static_cast<::System::Array<bool>*>(nullptr));
}

auto ::ProjectZ::InGame::SaveLoad::SaveManager::FileExists(::System::String* filePath) -> bool {
    return ::System::IO::File::Exists(filePath);
}

auto ::ProjectZ::InGame::SaveLoad::SaveManager::LoadFile(::System::String* filePath) -> bool {
    this->Reset();
    if ((!::System::IO::File::Exists(filePath)))
    {
        return false;
    }
    (this->_hasInstruments = ::System::Array<bool>::New(8));
    {
        int32_t i = 0;
        for (; (i < ::ProjectZ::InGame::Things::Values::LoadRetries); (i++))
        {
            {
                try
                {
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
                        ::System::Array<::System::String*>* parts = line->Split(::System::Array<char16_t>::Of({(char16_t)32}), 3, static_cast<::System::StringSplitOptions>(0));
                        if ((parts->get_Length() < 3))
                        {
                            continue;
                        }
                        ::System::String* type = parts->at(0);
                        ::System::String* key = parts->at(1);
                        ::System::String* valueString = parts->at(2);
                        if ((::System::String::IsNullOrEmpty(type) || ::System::String::IsNullOrEmpty(key)))
                        {
                            continue;
                        }
                        if (::System::String::op_Equality(type, __S(3603)))
                        {
                            bool b{};
                            if (::System::Prim<bool>::TryParse(valueString, b))
                            {
                                this->_boolDictionary->set_Item(key, b);
                            }
                        }
                        else
                        {
                            if (::System::String::op_Equality(type, __S(3604)))
                            {
                                int32_t n{};
                                if (::System::Prim<int32_t>::TryParse(valueString, n))
                                {
                                    this->_intDictionary->set_Item(key, n);
                                }
                            }
                            else
                            {
                                if (::System::String::op_Equality(type, __S(3605)))
                                {
                                    float f{};
                                    if (::System::Prim<float>::TryParse(valueString, static_cast<::System::Globalization::NumberStyles>(167), static_cast<::System::IFormatProvider*>(::System::Globalization::CultureInfo::get_InvariantCulture()), f))
                                    {
                                        this->_floatDictionary->set_Item(key, f);
                                    }
                                }
                                else
                                {
                                    if (::System::String::op_Equality(type, __S(1562)))
                                    {
                                        ::System::String* token = valueString->Split(::System::Array<char16_t>::Of({(char16_t)32}), 2)->at(0);
                                        if (::System::String::op_Equality(token, __S(3606)))
                                        {
                                            (this->_hasSwordLevel2 = true);
                                        }
                                        if (::System::String::op_Equality(token, __S(3607)))
                                        {
                                            (this->_hasMirrorShield = true);
                                        }
                                        if (token->StartsWith(__S(3608), static_cast<::System::StringComparison>(4)))
                                        {
                                            ::System::Array<::System::String*>* shellSplit = token->Split((char16_t)58, static_cast<::System::StringSplitOptions>(0));
                                            int32_t shellCount{};
                                            if (((shellSplit->get_Length() == 2) && ::System::Prim<int32_t>::TryParse(shellSplit->at(1), shellCount)))
                                            {
                                                (this->_shellCount = shellCount);
                                            }
                                        }
                                        {
                                            int32_t j = 0;
                                            for (; (j < 8); (j++))
                                            {
                                                if (::System::String::op_Equality(token, ::System::String::Concat(::System::String::Concat(__S(113), ::System::ToStr(j)), __S(3591))))
                                                {
                                                    (this->_hasInstruments->at(j) = true);
                                                }
                                            }
                                        }
                                        this->_stringDictionary->set_Item(key, valueString);
                                    }
                                }
                            }
                        }
                    }
                    return true;
                }
                catch (...)
                {
                    {
                    }
                }
            }
        }
    }
    return false;
}

auto ::ProjectZ::InGame::SaveLoad::SaveManager::SetBool(::System::String* key, bool value) -> void {
    if (this->_boolDictionary->ContainsKey(key))
    {
        if ((this->_historyEnabled && (this->_boolDictionary->get_Item(key) != value)))
        {
            this->_history->Push(([&]() -> ::ProjectZ::InGame::SaveLoad::SaveManager_HistoryFrame { auto __t1 = ::ProjectZ::InGame::SaveLoad::SaveManager_HistoryFrame{}; (__t1.Key = key); (__t1.BoolValueOld = ::System::Nullable<bool>((bool)(this->_boolDictionary->get_Item(key)))); (__t1.BoolValue = ::System::Nullable<bool>((bool)(value))); return __t1; }()));
        }
        this->_boolDictionary->set_Item(key, value);
    }
    else
    {
        if (this->_historyEnabled)
        {
            this->_history->Push(([&]() -> ::ProjectZ::InGame::SaveLoad::SaveManager_HistoryFrame { auto __t2 = ::ProjectZ::InGame::SaveLoad::SaveManager_HistoryFrame{}; (__t2.Key = key); (__t2.BoolValue = ::System::Nullable<bool>((bool)(value))); return __t2; }()));
        }
        this->_boolDictionary->Add(key, value);
    }
    ::ProjectZ::Game1::GameManager->MapManager->CurrentMap->Objects->TriggerKeyChange();
}

auto ::ProjectZ::InGame::SaveLoad::SaveManager::GetBool(::System::String* key, bool defaultReturn) -> bool {
    if ((!::System::String::op_Equality(key, static_cast<::System::String*>(nullptr)) && this->_boolDictionary->ContainsKey(key)))
    {
        return this->_boolDictionary->get_Item(key);
    }
    return defaultReturn;
}

auto ::ProjectZ::InGame::SaveLoad::SaveManager::SetInt(::System::String* key, int32_t value) -> void {
    if (this->_intDictionary->ContainsKey(key))
    {
        if ((this->_historyEnabled && (this->_intDictionary->get_Item(key) != value)))
        {
            this->_history->Push(([&]() -> ::ProjectZ::InGame::SaveLoad::SaveManager_HistoryFrame { auto __t1 = ::ProjectZ::InGame::SaveLoad::SaveManager_HistoryFrame{}; (__t1.Key = key); (__t1.IntValueOld = ::System::Nullable<int32_t>((int32_t)(this->_intDictionary->get_Item(key)))); (__t1.IntValue = ::System::Nullable<int32_t>((int32_t)(value))); return __t1; }()));
        }
        this->_intDictionary->set_Item(key, value);
    }
    else
    {
        if (this->_historyEnabled)
        {
            this->_history->Push(([&]() -> ::ProjectZ::InGame::SaveLoad::SaveManager_HistoryFrame { auto __t2 = ::ProjectZ::InGame::SaveLoad::SaveManager_HistoryFrame{}; (__t2.Key = key); (__t2.IntValue = ::System::Nullable<int32_t>((int32_t)(value))); return __t2; }()));
        }
        this->_intDictionary->Add(key, value);
    }
    ::ProjectZ::Game1::GameManager->MapManager->CurrentMap->Objects->TriggerKeyChange();
}

auto ::ProjectZ::InGame::SaveLoad::SaveManager::GetInt_s(::System::String* key) -> int32_t {
    if ((bool)(::System::String::op_Equality(key, __S(3576)) & this->_intDictionary->ContainsKey(__S(3609))))
    {
        (key = __S(3609));
    }
    if ((bool)(::System::String::op_Equality(key, __S(3579)) & this->_intDictionary->ContainsKey(__S(3610))))
    {
        (key = __S(3610));
    }
    return this->_intDictionary->get_Item(key);
}

auto ::ProjectZ::InGame::SaveLoad::SaveManager::GetInt_s_i(::System::String* key, int32_t defaultReturn) -> int32_t {
    if (this->_intDictionary->ContainsKey(key))
    {
        return this->_intDictionary->get_Item(key);
    }
    return defaultReturn;
}

auto ::ProjectZ::InGame::SaveLoad::SaveManager::RemoveInt(::System::String* key) -> void {
    if (this->_intDictionary->ContainsKey(key))
    {
        if (this->_historyEnabled)
        {
            this->_history->Push(([&]() -> ::ProjectZ::InGame::SaveLoad::SaveManager_HistoryFrame { auto __t1 = ::ProjectZ::InGame::SaveLoad::SaveManager_HistoryFrame{}; (__t1.Key = key); (__t1.IntValueOld = ::System::Nullable<int32_t>((int32_t)(this->_intDictionary->get_Item(key)))); return __t1; }()));
        }
        this->_intDictionary->Remove(key);
    }
    ::ProjectZ::Game1::GameManager->MapManager->CurrentMap->Objects->TriggerKeyChange();
}

auto ::ProjectZ::InGame::SaveLoad::SaveManager::SetFloat(::System::String* key, float value) -> void {
    if (this->_floatDictionary->ContainsKey(key))
    {
        if ((this->_historyEnabled && (this->_floatDictionary->get_Item(key) != value)))
        {
            this->_history->Push(([&]() -> ::ProjectZ::InGame::SaveLoad::SaveManager_HistoryFrame { auto __t1 = ::ProjectZ::InGame::SaveLoad::SaveManager_HistoryFrame{}; (__t1.Key = key); (__t1.FloatValueOld = ::System::Nullable<float>((float)(this->_floatDictionary->get_Item(key)))); (__t1.FloatValue = ::System::Nullable<float>((float)(value))); return __t1; }()));
        }
        this->_floatDictionary->set_Item(key, value);
    }
    else
    {
        if (this->_historyEnabled)
        {
            this->_history->Push(([&]() -> ::ProjectZ::InGame::SaveLoad::SaveManager_HistoryFrame { auto __t2 = ::ProjectZ::InGame::SaveLoad::SaveManager_HistoryFrame{}; (__t2.Key = key); (__t2.FloatValue = ::System::Nullable<float>((float)(value))); return __t2; }()));
        }
        this->_floatDictionary->Add(key, value);
    }
    ::ProjectZ::Game1::GameManager->MapManager->CurrentMap->Objects->TriggerKeyChange();
}

auto ::ProjectZ::InGame::SaveLoad::SaveManager::GetFloat_s(::System::String* key) -> float {
    return this->_floatDictionary->get_Item(key);
}

auto ::ProjectZ::InGame::SaveLoad::SaveManager::GetFloat_s_f(::System::String* key, float defaultReturn) -> float {
    if (this->_floatDictionary->ContainsKey(key))
    {
        return this->_floatDictionary->get_Item(key);
    }
    return defaultReturn;
}

auto ::ProjectZ::InGame::SaveLoad::SaveManager::SetString(::System::String* key, ::System::String* value) -> void {
    if (this->_stringDictionary->ContainsKey(key))
    {
        if ((this->_historyEnabled && !::System::String::op_Equality(this->_stringDictionary->get_Item(key), value)))
        {
            this->_history->Push(([&]() -> ::ProjectZ::InGame::SaveLoad::SaveManager_HistoryFrame { auto __t1 = ::ProjectZ::InGame::SaveLoad::SaveManager_HistoryFrame{}; (__t1.Key = key); (__t1.StringValueOld = this->_stringDictionary->get_Item(key)); (__t1.StringValue = value); return __t1; }()));
        }
        this->_stringDictionary->set_Item(key, value);
    }
    else
    {
        if (this->_historyEnabled)
        {
            this->_history->Push(([&]() -> ::ProjectZ::InGame::SaveLoad::SaveManager_HistoryFrame { auto __t2 = ::ProjectZ::InGame::SaveLoad::SaveManager_HistoryFrame{}; (__t2.Key = key); (__t2.StringValue = value); return __t2; }()));
        }
        this->_stringDictionary->Add(key, value);
    }
    ::ProjectZ::Game1::GameManager->MapManager->CurrentMap->Objects->TriggerKeyChange();
}

auto ::ProjectZ::InGame::SaveLoad::SaveManager::GetString_s(::System::String* key) -> ::System::String* {
    ::System::String* outString{};
    this->_stringDictionary->TryGetValue(key, outString);
    return outString;
}

auto ::ProjectZ::InGame::SaveLoad::SaveManager::GetString_s_s(::System::String* key, ::System::String* defaultValue) -> ::System::String* {
    ::System::String* outString{};
    this->_stringDictionary->TryGetValue(key, outString);
    if (::System::String::op_Equality(outString, static_cast<::System::String*>(nullptr)))
    {
        (outString = defaultValue);
    }
    return outString;
}

auto ::ProjectZ::InGame::SaveLoad::SaveManager::RemoveString(::System::String* key) -> void {
    if (this->_stringDictionary->ContainsKey(key))
    {
        if (this->_historyEnabled)
        {
            this->_history->Push(([&]() -> ::ProjectZ::InGame::SaveLoad::SaveManager_HistoryFrame { auto __t1 = ::ProjectZ::InGame::SaveLoad::SaveManager_HistoryFrame{}; (__t1.Key = key); (__t1.StringValueOld = this->_stringDictionary->get_Item(key)); return __t1; }()));
        }
        this->_stringDictionary->Remove(key);
    }
    ::ProjectZ::Game1::GameManager->MapManager->CurrentMap->Objects->TriggerKeyChange();
}

auto ::ProjectZ::InGame::SaveLoad::SaveManager::ContainsValue(::System::String* key) -> bool {
    return (((this->_boolDictionary->ContainsKey(key) || this->_intDictionary->ContainsKey(key)) || this->_floatDictionary->ContainsKey(key)) || this->_stringDictionary->ContainsKey(key));
}

auto ::ProjectZ::InGame::SaveLoad::SaveManager::EnableHistory() -> void {
    (this->_historyEnabled = true);
}

auto ::ProjectZ::InGame::SaveLoad::SaveManager::DisableHistory() -> void {
    (this->_historyEnabled = false);
    this->_history->Clear();
}

auto ::ProjectZ::InGame::SaveLoad::SaveManager::RevertHistory() -> void {
    while ((0 < this->_history->get_Count()))
    {
        ::ProjectZ::InGame::SaveLoad::SaveManager_HistoryFrame frame = this->_history->Pop();
        if (!::System::nullable_eq((frame).BoolValue, nullptr))
        {
            if (!::System::nullable_eq((frame).BoolValueOld, nullptr))
            {
                this->_boolDictionary->set_Item((frame).Key, ((frame).BoolValueOld).get_Value());
            }
            else
            {
                this->_boolDictionary->Remove((frame).Key);
            }
        }
        else
        {
            if (!::System::nullable_eq((frame).IntValue, nullptr))
            {
                if (!::System::nullable_eq((frame).IntValueOld, nullptr))
                {
                    this->_intDictionary->set_Item((frame).Key, ((frame).IntValueOld).get_Value());
                }
                else
                {
                    this->_intDictionary->Remove((frame).Key);
                }
            }
            else
            {
                if (!::System::nullable_eq((frame).FloatValue, nullptr))
                {
                    if (!::System::nullable_eq((frame).FloatValueOld, nullptr))
                    {
                        this->_floatDictionary->set_Item((frame).Key, ((frame).FloatValueOld).get_Value());
                    }
                    else
                    {
                        this->_floatDictionary->Remove((frame).Key);
                    }
                }
                else
                {
                    if (!::System::String::op_Equality((frame).StringValue, static_cast<::System::String*>(nullptr)))
                    {
                        if (!::System::String::op_Equality((frame).StringValueOld, static_cast<::System::String*>(nullptr)))
                        {
                            this->_stringDictionary->set_Item((frame).Key, (frame).StringValueOld);
                        }
                        else
                        {
                            this->_stringDictionary->Remove((frame).Key);
                        }
                    }
                }
            }
        }
    }
}

auto ::ProjectZ::InGame::SaveLoad::SaveManager::get_ShellCount() -> int32_t {
    return this->_shellCount;
}

auto ::ProjectZ::InGame::SaveLoad::SaveManager::get_HasSwordLevel2() -> bool {
    return this->_hasSwordLevel2;
}

auto ::ProjectZ::InGame::SaveLoad::SaveManager::get_HasMirrorShield() -> bool {
    return this->_hasMirrorShield;
}

auto ::ProjectZ::InGame::SaveLoad::SaveManager::get_HistoryEnabled() -> bool {
    return this->_historyEnabled;
}

