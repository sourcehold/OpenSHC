#include "../BuildingMenus.func.hpp"

#include "OpenSHC/Audio/SFX/SFXState.func.hpp"
#include "OpenSHC/Game/GameStateStructures.func.hpp"
#include "OpenSHC/Synchrony/Commands.func.hpp"
#include "OpenSHC/Text/TextManager.func.hpp"
#include "OpenSHC/UI/Drawing.func.hpp"
#include "OpenSHC/UI/Drawing/TextureRenderCore.func.hpp"
#include "OpenSHC/UI/MenuItems/BuildingAndStatusMenu.func.hpp"
#include "OpenSHC/UI/MenuItems/InGameMenu.func.hpp"
#include "OpenSHC/UI/MenuViews/InGamePanel.func.hpp"
#include "OpenSHC/Audio/SFX/SpeechEffectID.hpp"
#include "OpenSHC/DE/SHCDE/eGM.hpp"
#include "OpenSHC/DE/SHCDE/eTextSections.hpp"
#include "OpenSHC/Game/Resources/ResourceType.hpp"
#include "OpenSHC/IO/Graphics/GmID.hpp"
#include "OpenSHC/Map/Buildings/BuildingType.hpp"
#include "OpenSHC/Rendering/Colors/BGR24.hpp"
#include "OpenSHC/Rendering/Enums/RenderTarget.hpp"
#include "OpenSHC/Text/TextAlignment.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_GMImageHeaders.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_MenuHandlerState.hpp"
#include "OpenSHC/Globals/DAT_SFXState.hpp"
#include "OpenSHC/Globals/DAT_TextManagerObject.hpp"
#include "OpenSHC/Globals/DAT_TextureRenderCoreObject.hpp"
#include "OpenSHC/Globals/GMFirstPictureIndex.hpp"

namespace OpenSHC {
namespace UI {

    using OpenSHC::Rendering::Colors::BGR24;
    using OpenSHC::Text::TextAlignment;
    using OpenSHC::WindowsHelper::Enums::BOOLEnum;

    // FUNCTION: STRONGHOLDCRUSADER 0x0043A9F0
    void BuildingMenus::RenderBuildingMenu_Keep()
    {
        int const playerID = DAT_GameSynchronyState::instance.currentPlayerSlotID;
        int const buildingID = DAT_BuildingsState::instance.menuSelectedBuildingID;
        int const gold
            = DAT_GameState::instance.playerDataArray[playerID].currentResources[OpenSHC::Game::Resources::RT_GOLD];
        // 2 seconds after a tax change SetTaxesSetting_unknown gets 2 (bribe), 1 (low) or 3 (high taxes),
        // after 2.5 seconds the adviser names the new rate
        if (DAT_GameState::instance.playerDataArray[playerID].timeTaxesOrRationsChange != 0) {
            DWORD now = timeGetTime();
            if (now - DAT_GameState::instance.playerDataArray[playerID].timeTaxesOrRationsChange > 2000) {
                int const taxes = DAT_GameState::instance.playerDataArray[playerID].taxesSliderUI;
                if (taxes < 3) {
                    MACRO_CALL(OpenSHC::UI::MenuItems::InGameMenu_Func::SetTaxesSetting_unknown)(2);
                } else if (taxes < 5) {
                    MACRO_CALL(OpenSHC::UI::MenuItems::InGameMenu_Func::SetTaxesSetting_unknown)(1);
                } else {
                    MACRO_CALL(OpenSHC::UI::MenuItems::InGameMenu_Func::SetTaxesSetting_unknown)(3);
                }
            }
            now = timeGetTime();
            if (now - DAT_GameState::instance.playerDataArray[playerID].timeTaxesOrRationsChange > 2500) {
                int speech = DAT_GameState::instance.playerDataArray[playerID].taxesSliderUI;
                DAT_GameState::instance.playerDataArray[playerID].timeTaxesOrRationsChange = 0;
                // slider positions 0-1, 2, 3, 4-5, 6-7, 8-9, 10, 11 speak lines 0 to 7 from SEID_TAXES_RATE1 on
                if (speech > 8) {
                    --speech;
                }
                if (speech > 6) {
                    --speech;
                }
                if (speech > 4) {
                    --speech;
                }
                if (speech > 0) {
                    --speech;
                }
                MACRO_CALL_MEMBER(OpenSHC::Audio::SFX::SFXState_Func::playSpeechSFX, DAT_SFXState::ptr)(
                    (OpenSHC::Audio::SFX::SpeechEffectID)(speech + OpenSHC::Audio::SFX::SEID_TAXES_RATE1));
            }
        }
        int const buildingType = DAT_BuildingsState::instance.buildings[buildingID].buildingType;
        DAT_TextureRenderCoreObject::instance.drawBufferChoiceValue = OpenSHC::Rendering::Enums::RT_SCREEN_MENU;
        // the title names the keep type ("Manor House", "Stone Keep", "Stronghold", ...); a keep door shows the title
        // of its keep
        if (buildingType >= OpenSHC::Map::Buildings::BT_KEEPDOOR_LEFT
            && buildingType <= OpenSHC::Map::Buildings::BT_KEEPDOOR) {
            int const keepID = DAT_BuildingsState::instance.buildings[buildingID].quarryStockpileID;
            if (keepID != 0
                && DAT_BuildingsState::instance.buildings[keepID].uid
                    == DAT_BuildingsState::instance.buildings[buildingID].uidWhenPlaced) {
                MACRO_CALL_MEMBER(OpenSHC::Text::TextManager_Func::renderText2, DAT_TextManagerObject::ptr)(
                    OpenSHC::DE::SHCDE::TEXT_IN_KEEP,
                    (DAT_BuildingsState::instance.buildings[keepID].buildingType
                        - OpenSHC::Map::Buildings::BT_MANORHOUSE)
                        * 2,
                    DAT_MenuHandlerState::instance.x + 25, DAT_MenuHandlerState::instance.y + 467,
                    OpenSHC::Text::TTA_LEFT, 0, 16, FALSE);
            }
        } else {
            MACRO_CALL_MEMBER(OpenSHC::Text::TextManager_Func::renderTextToScreen, DAT_TextManagerObject::ptr)(
                MACRO_CALL_MEMBER(
                    OpenSHC::Text::TextManager_Func::getTextStringInGroupAtOffset, DAT_TextManagerObject::ptr)(
                    OpenSHC::DE::SHCDE::TEXT_IN_KEEP, (buildingType - OpenSHC::Map::Buildings::BT_MANORHOUSE) * 2),
                DAT_MenuHandlerState::instance.x + 25, DAT_MenuHandlerState::instance.y + 467, OpenSHC::Text::TTA_LEFT,
                0, 16, FALSE, 0);
        }
        // the tax rate's name (TEXT_IN_KEEP 7 "Bribe level 2" to 18 "Tax level 9"), and population x tax per head =
        // income (a bribe below slider position 3)
        int const taxes = DAT_GameState::instance.playerDataArray[DAT_GameSynchronyState::instance.currentPlayerSlotID]
                              .taxesSliderUI;
        int blendStrength = 0;
        BOOLEnum keepOffsetX = FALSE;
        int fontSize = 18;
        BGR24 color = 0;
        int rateY = DAT_MenuHandlerState::instance.y + 567;
        TextAlignment alignment = OpenSHC::Text::TTA_LEFT;
        int rateX = DAT_MenuHandlerState::instance.x + 240;
        if (taxes >= 3) {
            MACRO_CALL_MEMBER(OpenSHC::Text::TextManager_Func::renderTextToScreen, DAT_TextManagerObject::ptr)(
                MACRO_CALL_MEMBER(OpenSHC::Text::TextManager_Func::getTextStringInGroupAtOffset,
                    DAT_TextManagerObject::ptr)(OpenSHC::DE::SHCDE::TEXT_IN_KEEP, taxes + 7),
                rateX, rateY, alignment, color, fontSize, keepOffsetX, blendStrength);
            MACRO_CALL_MEMBER(OpenSHC::Text::TextManager_Func::renderNumberToScreen2, DAT_TextManagerObject::ptr)(
                DAT_GameState::instance.playerDataArray[playerID].currentPopulation,
                DAT_MenuHandlerState::instance.x + 300, DAT_MenuHandlerState::instance.y + 483, OpenSHC::Text::TTA_LEFT,
                0, 18, FALSE, 0);
            MACRO_CALL_MEMBER(OpenSHC::UI::Drawing::TextureRenderCore_Func::renderGM, DAT_TextureRenderCoreObject::ptr)(
                OpenSHC::DE::SHCDE::GM_INTERFACE_ICONS2, 127,
                DAT_TextManagerObject::instance.currentXOffset_0x0 + 310 + DAT_MenuHandlerState::instance.x,
                DAT_MenuHandlerState::instance.y + 475);
            DAT_TextManagerObject::instance.currentXOffset_0x0
                += DAT_GMImageHeaders::instance
                       .imh[GMFirstPictureIndex::instance[OpenSHC::IO::Graphics::GID_INTERFACE_ICONS_2] + 126]
                       .width;
            MACRO_CALL_MEMBER(OpenSHC::Text::TextManager_Func::renderTextToScreen, DAT_TextManagerObject::ptr)(" = ",
                DAT_MenuHandlerState::instance.x + 320, DAT_MenuHandlerState::instance.y + 483, OpenSHC::Text::TTA_LEFT,
                0, 18, TRUE, 0);
            int const incomeY = DAT_MenuHandlerState::instance.y + 483;
            int const incomeX = DAT_MenuHandlerState::instance.x + 330;
            int const income
                = MACRO_CALL_MEMBER(OpenSHC::Game::GameStateStructures_Func::getNumberToDisplayPlayerTaxIncome,
                    DAT_GameState::ptr)(playerID, DAT_GameState::instance.playerDataArray[playerID].taxesSliderUI,
                    DAT_GameState::instance.playerDataArray[playerID].currentPopulation);
            MACRO_CALL_MEMBER(OpenSHC::Text::TextManager_Func::renderNumberToScreen2, DAT_TextManagerObject::ptr)(
                income, incomeX, incomeY, OpenSHC::Text::TTA_LEFT, 0, 18, TRUE, 0);
            MACRO_CALL_MEMBER(OpenSHC::UI::Drawing::TextureRenderCore_Func::renderGM, DAT_TextureRenderCoreObject::ptr)(
                OpenSHC::DE::SHCDE::GM_INTERFACE_ICONS2, 124,
                DAT_TextManagerObject::instance.currentXOffset_0x0 + 340 + DAT_MenuHandlerState::instance.x,
                DAT_MenuHandlerState::instance.y + 481);
        } else {
            MACRO_CALL_MEMBER(OpenSHC::Text::TextManager_Func::renderTextToScreen, DAT_TextManagerObject::ptr)(
                MACRO_CALL_MEMBER(OpenSHC::Text::TextManager_Func::getTextStringInGroupAtOffset,
                    DAT_TextManagerObject::ptr)(OpenSHC::DE::SHCDE::TEXT_IN_KEEP, taxes + 7),
                rateX, rateY, alignment, color, fontSize, keepOffsetX, blendStrength);
            MACRO_CALL_MEMBER(OpenSHC::Text::TextManager_Func::renderNumberToScreen2, DAT_TextManagerObject::ptr)(
                DAT_GameState::instance.playerDataArray[playerID].currentPopulation,
                DAT_MenuHandlerState::instance.x + 300, DAT_MenuHandlerState::instance.y + 483, OpenSHC::Text::TTA_LEFT,
                0, 18, FALSE, 0);
            MACRO_CALL_MEMBER(OpenSHC::UI::Drawing::TextureRenderCore_Func::renderGM, DAT_TextureRenderCoreObject::ptr)(
                OpenSHC::DE::SHCDE::GM_INTERFACE_ICONS2, 127,
                DAT_TextManagerObject::instance.currentXOffset_0x0 + 310 + DAT_MenuHandlerState::instance.x,
                DAT_MenuHandlerState::instance.y + 475);
            DAT_TextManagerObject::instance.currentXOffset_0x0
                += DAT_GMImageHeaders::instance
                       .imh[GMFirstPictureIndex::instance[OpenSHC::IO::Graphics::GID_INTERFACE_ICONS_2] + 126]
                       .width;
            MACRO_CALL_MEMBER(OpenSHC::Text::TextManager_Func::renderTextToScreen, DAT_TextManagerObject::ptr)(" = ",
                DAT_MenuHandlerState::instance.x + 320, DAT_MenuHandlerState::instance.y + 483, OpenSHC::Text::TTA_LEFT,
                0, 18, TRUE, 0);
            int const bribeY = DAT_MenuHandlerState::instance.y + 483;
            int const bribeX = DAT_MenuHandlerState::instance.x + 330;
            int const bribe = MACRO_CALL_MEMBER(OpenSHC::Game::GameStateStructures_Func::getNumberToDisplayBribeIncome,
                DAT_GameState::ptr)(playerID, DAT_GameState::instance.playerDataArray[playerID].taxesSliderUI,
                DAT_GameState::instance.playerDataArray[playerID].currentPopulation);
            MACRO_CALL_MEMBER(OpenSHC::Text::TextManager_Func::renderNumberToScreen2, DAT_TextManagerObject::ptr)(
                -bribe, bribeX, bribeY, OpenSHC::Text::TTA_LEFT, 0, 18, TRUE, 0);
            MACRO_CALL_MEMBER(OpenSHC::UI::Drawing::TextureRenderCore_Func::renderGM, DAT_TextureRenderCoreObject::ptr)(
                OpenSHC::DE::SHCDE::GM_INTERFACE_ICONS2, 124,
                DAT_TextManagerObject::instance.currentXOffset_0x0 + 340 + DAT_MenuHandlerState::instance.x,
                DAT_MenuHandlerState::instance.y + 481);
        }
        // the popularity effect, moved right when the rate's name is wider than 190 pixels
        int textFontSize = 18;
        int overhang = 0;
        int const rateWidth
            = MACRO_CALL_MEMBER(OpenSHC::Text::TextManager_Func::computeTextWidth, DAT_TextManagerObject::ptr)(
                MACRO_CALL_MEMBER(OpenSHC::Text::TextManager_Func::getTextStringInGroupAtOffset,
                    DAT_TextManagerObject::ptr)(OpenSHC::DE::SHCDE::TEXT_IN_KEEP,
                    DAT_GameState::instance.playerDataArray[DAT_GameSynchronyState::instance.currentPlayerSlotID]
                            .taxesSliderUI
                        + 7),
                textFontSize);
        if (rateWidth > 190) {
            overhang = rateWidth - 190;
        }
        int popularityEffect;
        if (DAT_GameState::instance.playerDataArray[DAT_GameSynchronyState::instance.currentPlayerSlotID]
                .currentPopulation
            == 0) {
            popularityEffect = 0;
        } else {
            int const slider
                = DAT_GameState::instance.playerDataArray[DAT_GameSynchronyState::instance.currentPlayerSlotID]
                      .taxesSliderUI;
            // a bribe without the gold to pay it is shown as the "no taxes" effect
            if (slider >= 3 || gold > 0) {
                if (slider == 0) {
                    popularityEffect = 175;
                } else if (slider == 1) {
                    popularityEffect = 125;
                } else if (slider == 2) {
                    popularityEffect = 75;
                } else if (slider == 3) {
                    popularityEffect = 25;
                } else if (slider == 4) {
                    popularityEffect = -50;
                } else if (slider == 5) {
                    popularityEffect = -100;
                } else if (slider == 6) {
                    popularityEffect = -150;
                } else if (slider == 7) {
                    popularityEffect = -200;
                } else if (slider == 8) {
                    popularityEffect = -300;
                } else if (slider == 9) {
                    popularityEffect = -400;
                } else if (slider == 10) {
                    popularityEffect = -500;
                } else if (slider == 11) {
                    popularityEffect = -600;
                } else {
                    // fixme: the original passes the gold for a slider position past 11 (there is none)
                    popularityEffect = gold;
                }
            } else {
                popularityEffect = 25;
            }
        }
        MACRO_CALL(OpenSHC::UI::MenuViews::InGamePanel_Func::TransformAndRenderPercentage)(
            DAT_MenuHandlerState::instance.x + 460 + overhang, DAT_MenuHandlerState::instance.y + 567, popularityEffect,
            FALSE);
        MACRO_CALL(OpenSHC::UI::MenuItems::BuildingAndStatusMenu_Func::ActionQueueChangeTaxes)();
        DAT_TextureRenderCoreObject::instance.drawBufferChoiceValue = OpenSHC::Rendering::Enums::RT_MAP_GAME;
    }

}
}
