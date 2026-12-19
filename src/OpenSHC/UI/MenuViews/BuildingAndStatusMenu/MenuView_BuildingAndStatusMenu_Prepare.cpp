#include "../BuildingAndStatusMenu.func.hpp"

#include "OpenSHC/Audio/SFX/SFXState.func.hpp"
#include "OpenSHC/IO/ResourceManager.func.hpp"
#include "OpenSHC/Rendering/Bink/BinkControlClass.func.hpp"
#include "OpenSHC/Text/TextEditorState.func.hpp"
#include "OpenSHC/Text/UserTextHandler.func.hpp"
#include "OpenSHC/UI/Drawing/TextureRenderCore.func.hpp"
#include "OpenSHC/UI/MenuItems/BuildingAndStatusMenu.func.hpp"
#include "OpenSHC/UI/MenuItems/BuildingAndStatusPanel.func.hpp"
#include "OpenSHC/Audio/SFX/SoundEffectID.hpp"
#include "OpenSHC/Audio/SFX/SpeechEffectID.hpp"
#include "OpenSHC/Game/Resources/ResourceType.hpp"
#include "OpenSHC/IO/FileResourceType.hpp"
#include "OpenSHC/Map/Buildings/BuildingType.hpp"
#include "OpenSHC/Map/Buildings/BuildingTypeShort.hpp"
#include "OpenSHC/Map/Units/UnitType.hpp"
#include "OpenSHC/Map/Units/UnitTypeShort.hpp"
#include "OpenSHC/Rendering/ScreenResolutionEnum.hpp"
#include "OpenSHC/UI/Enums/BuildingsAndStatusMenuTabType.hpp"
#include "OpenSHC/string-literals.hpp"

#include "OpenSHC/Globals/DAT_00b95b68.hpp"
#include "OpenSHC/Globals/DAT_00b95b6c.hpp"
#include "OpenSHC/Globals/DAT_00b96108.hpp"
#include "OpenSHC/Globals/DAT_BinkControlState.hpp"
#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_MenuHandlerState.hpp"
#include "OpenSHC/Globals/DAT_RenderingDefinedData.hpp"
#include "OpenSHC/Globals/DAT_ResourceManager.hpp"
#include "OpenSHC/Globals/DAT_SFXState.hpp"
#include "OpenSHC/Globals/DAT_TextEditorState.hpp"
#include "OpenSHC/Globals/DAT_TextureRenderCoreObject.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"
#include "OpenSHC/Globals/DAT_UserTextHandlerState.hpp"
#include "OpenSHC/Globals/DAT_WindowAndDirectDraw.hpp"
#include "OpenSHC/Globals/INT_00b96124.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuViews {

        using OpenSHC::Audio::SFX::SoundEffectID;
        using OpenSHC::Map::Buildings::BuildingTypeShort;
        using OpenSHC::Map::Units::UnitTypeShort;

        // FUNCTION: STRONGHOLDCRUSADER 0x00446C00
        void BuildingAndStatusMenu::MenuView_BuildingAndStatusMenu_Prepare()
        {
            int menuY = DAT_WindowAndDirectDraw.resolutionY - 600;
            if (DAT_WindowAndDirectDraw.currentGameResolution == OpenSHC::Rendering::SRE_640x480) {
                Menu* const menu = DAT_MenuHandlerState.currentMenu;
                menu->xPosition = -698;
                menu->yPosition = menuY;
                DAT_MenuHandlerState.x = -698;
            } else {
                int menuX = DAT_WindowAndDirectDraw.mainMenuBorderWidth;
                Menu* const menu = DAT_MenuHandlerState.currentMenu;
                menu->xPosition = menuX;
                menu->yPosition = menuY;
                DAT_MenuHandlerState.x = menuX;
            }
            DAT_MenuHandlerState.y = menuY;
            DAT_UserTextHandlerState.resetToTextIndex(4);
            DAT_BuildingsState.menuBuildingHelpName = 0;
            DAT_BuildingsState.menuBuildingHelpSectionID = 0;
            DAT_BuildingsState.DAT_CurrentlyPlayingBuildingBik = 0;
            DAT_00b96108 = 0;
            DAT_00b95b68 = 0;
            if (DAT_GameCore.activeMenuTab.tabType != OpenSHC::UI::Enums::BASMTT_PEASANT
                && (DAT_GameCore.activeMenuTab.tabType < OpenSHC::UI::Enums::BASMTT_STATUS_OVERVIEW
                    || DAT_GameCore.activeMenuTab.tabType > OpenSHC::UI::Enums::BASMTT_STATUS_RELIGION)) {
                int const buildingID = DAT_BuildingsState.menuSelectedBuildingID;
                BuildingTypeShort const* const type = &DAT_BuildingsState.buildings[buildingID].buildingType;
                if (DAT_RenderingDefinedData.BuildingHelpArray[DAT_BuildingsState.buildings[buildingID].buildingType]
                        != 0
                    && DAT_TextEditorState.loadAndParseHelpFile(DAT_RenderingDefinedData
                            .BuildingHelpArray[DAT_BuildingsState.buildings[buildingID].buildingType])) {
                    DAT_BuildingsState.menuBuildingHelpName
                        = (undefined4)DAT_RenderingDefinedData.BuildingHelpArray[*type];
                }
                if (DAT_RenderingDefinedData.BuildingTgxSketchArray[*type] != 0) {
                    DAT_TextureRenderCoreObject.totalLoadedGfx = 0;
                    DAT_TextureRenderCoreObject.loadGfxFile(DAT_RenderingDefinedData.BuildingTgxSketchArray[*type]);
                    DAT_00b96108 = 1;
                }
                if (DAT_RenderingDefinedData.BuildingBikArray[*type] != 0) {
                    DAT_ResourceManager.resolveResourceFileName(
                        OpenSHC::IO::FRT_BINKS, DAT_RenderingDefinedData.BuildingBikArray[*type]);
                    if (DAT_ResourceManager.doesFileOfActiveResourceExist() && !DAT_GameCore.isBinkVideoPlaying) {
                        DAT_BuildingsState.DAT_CurrentlyPlayingBuildingBik
                            = DAT_RenderingDefinedData.BuildingBikArray[*type];
                        DAT_BinkControlState.playBINK(0, DAT_BuildingsState.DAT_CurrentlyPlayingBuildingBik, 1, 0,
                            DAT_MenuHandlerState.x + 571, DAT_MenuHandlerState.y + 465, 1);
                        DAT_BuildingsState.DAT_IsBuildingOrPeasantBinkPlaying = TRUE;
                    }
                }
                OpenSHC::UI::MenuItems::BuildingAndStatusPanel::HandleBuildingSelectionSpeech(buildingID);
            }
            int const playerID = DAT_GameSynchronyState.currentPlayerSlotID;
            DAT_GameState.playerDataArray[playerID].timeTaxesOrRationsChange = 0;
            switch (DAT_GameCore.activeMenuTab.tabType) {
            case OpenSHC::UI::Enums::BASMTT_KEEP_OR_MPMENU_IPX: {
                if (DAT_GameState.playerDataArray[playerID].currentResources[OpenSHC::Game::Resources::RT_GOLD]
                    > (DAT_GameState.playerDataArray[playerID].marketGold
                          + DAT_GameState.playerDataArray[playerID].beforeLastMonthsGold)
                        + 40) {
                    DAT_SFXState.playSpeechSFX(OpenSHC::Audio::SFX::SEID_TAXES_INCREASE1);
                } else if (DAT_GameState.playerDataArray[playerID].currentResources[OpenSHC::Game::Resources::RT_GOLD]
                    > (DAT_GameState.playerDataArray[playerID].marketGold
                        + DAT_GameState.playerDataArray[playerID].beforeLastMonthsGold)) {
                    DAT_SFXState.playSpeechSFX(OpenSHC::Audio::SFX::SEID_TAXES_INCREASE2);
                } else if (DAT_GameState.playerDataArray[playerID].currentResources[OpenSHC::Game::Resources::RT_GOLD]
                    < (DAT_GameState.playerDataArray[playerID].marketGold
                          + DAT_GameState.playerDataArray[playerID].beforeLastMonthsGold)
                        - 40) {
                    DAT_SFXState.playSpeechSFX(OpenSHC::Audio::SFX::SEID_TAXES_DECREASE2);
                } else if (DAT_GameState.playerDataArray[playerID].currentResources[OpenSHC::Game::Resources::RT_GOLD]
                    < (DAT_GameState.playerDataArray[playerID].marketGold
                        + DAT_GameState.playerDataArray[playerID].beforeLastMonthsGold)) {
                    DAT_SFXState.playSpeechSFX(OpenSHC::Audio::SFX::SEID_TAXES_DECREASE1);
                } else {
                    DAT_SFXState.playSpeechSFX(OpenSHC::Audio::SFX::SEID_TAXES_CONSTANT);
                }
                break;
            }
            case OpenSHC::UI::Enums::BASMTT_GRANARY_OR_MPMENU_TCPIP:
                if (DAT_GameState.playerDataArray[playerID].rationsSetting != 0) {
                    if (DAT_GameState.playerDataArray[playerID].totalFood <= 0) {
                        // "The granary is empty sire"
                        DAT_SFXState.playWAVSFX(s_food_warning5_wav_005a2acc);
                    } else {
                        int const before = DAT_GameState.playerDataArray[playerID].foodStorageLevelLastLastMonth;
                        int const level = DAT_GameState.playerDataArray[playerID].foodStorageLevel;
                        if (before < level) {
                            DAT_SFXState.playSpeechSFX(OpenSHC::Audio::SFX::SEID_FOOD_GROWING);
                        } else if (level < before) {
                            DAT_SFXState.playSpeechSFX(OpenSHC::Audio::SFX::SEID_FOOD_FALLING);
                        }
                    }
                }
                break;
            case OpenSHC::UI::Enums::BASMTT_BARRACKS_OR_MPMENU_MODEM:
                OpenSHC::UI::MenuItems::BuildingAndStatusMenu::SetEnoughGoldForRequestedUnitToTrueUnk();
                break;
            case OpenSHC::UI::Enums::BASMTT_MERCENARYPOST:
                OpenSHC::UI::MenuItems::BuildingAndStatusMenu::DisableMercPostPortraits();
                break;
            case OpenSHC::UI::Enums::BASMTT_ENGINEERSGUILD:
                OpenSHC::UI::MenuItems::BuildingAndStatusMenu::CheckIfEnoughGoldForLadderman();
                break;
            case OpenSHC::UI::Enums::BASMTT_TUNNELERSGUILD:
                OpenSHC::UI::MenuItems::BuildingAndStatusMenu::CheckIfEnoughGoldForTunneler();
                break;
            case OpenSHC::UI::Enums::BASMTT_FLETCHER:
            case OpenSHC::UI::Enums::BASMTT_BLACKSMITH:
            case OpenSHC::UI::Enums::BASMTT_POLETURNER:
                DAT_GameState.playerDataArray[playerID].workshopSelectedWeapon
                    = DAT_BuildingsState.buildings[DAT_BuildingsState.menuSelectedBuildingID].producedItemType;
                break;
            case OpenSHC::UI::Enums::BASMTT_CHAPEL_AND_CHURCH:
                switch (DAT_BuildingsState.buildings[DAT_BuildingsState.menuSelectedBuildingID].buildingType) {
                case OpenSHC::Map::Buildings::BT_CHAPEL:
                    DAT_SFXState.setUpSFXToPlayUnk(OpenSHC::Audio::SFX::SEID_CHAPEL_BELL);
                    break;
                case OpenSHC::Map::Buildings::BT_CHURCH:
                    DAT_SFXState.setUpSFXToPlayUnk(OpenSHC::Audio::SFX::SEID_CHURCH_BELL);
                    break;
                case OpenSHC::Map::Buildings::BT_CATHEDRAL:
                    DAT_SFXState.setUpSFXToPlayUnk(OpenSHC::Audio::SFX::SEID_CATHEDRAL_BELL);
                    break;
                }
                // "wedding_sketch.tgx"
                DAT_TextureRenderCoreObject.loadGfxFile(s_wedding_sketch_tgx_005a2ab8);
                break;
            case OpenSHC::UI::Enums::BASMTT_INN_OR_MPMMENU_UNK:
                DAT_SFXState.setUpSFXToPlayUnk(OpenSHC::Audio::SFX::SEID_INN);
                break;
            case OpenSHC::UI::Enums::BASMTT_MILL:
                DAT_SFXState.setUpSFXToPlayUnk(OpenSHC::Audio::SFX::SEID_MILL);
                break;
            case OpenSHC::UI::Enums::BASMTT_STABLES:
                DAT_SFXState.setUpSFXToPlayUnk((SoundEffectID)89);
                break;
            case OpenSHC::UI::Enums::BASMTT_CHOPPINGBLOCK:
                DAT_SFXState.setUpSFXToPlayUnk(OpenSHC::Audio::SFX::SEID_PIKE_KILL);
                break;
            case OpenSHC::UI::Enums::BASMTT_STRETCHINGRACK:
                DAT_SFXState.setUpSFXToPlayUnk(OpenSHC::Audio::SFX::SEID_STRETCHING_RACK);
                break;
            case OpenSHC::UI::Enums::BASMTT_CESSPIT:
                DAT_SFXState.setUpSFXToPlayUnk(OpenSHC::Audio::SFX::SEID_FLIES);
                break;
            case OpenSHC::UI::Enums::BASMTT_GALLOWS:
                DAT_SFXState.setUpSFXToPlayUnk(OpenSHC::Audio::SFX::SEID_GALLOWS);
                break;
            case OpenSHC::UI::Enums::BASMTT_DUNGEON:
                DAT_SFXState.setUpSFXToPlayUnk(OpenSHC::Audio::SFX::SEID_DUNGEON);
                break;
            case OpenSHC::UI::Enums::BASMTT_OILSMELTER:
                DAT_SFXState.setUpSFXToPlayUnk(OpenSHC::Audio::SFX::SEID_UNKNOWN_0x3D);
                break;
            case OpenSHC::UI::Enums::BASMTT_DAIRYFARM:
                DAT_SFXState.setUpSFXToPlayUnk((SoundEffectID)76);
                break;
            case OpenSHC::UI::Enums::BASMTT_PEASANT: {
                int const unitID = DAT_BuildingsState.menuSelectedUnitID;
                UnitTypeShort const unitType = DAT_UnitsState.units[unitID].unitType;
                DAT_00b95b6c = -1;
                if (unitType == OpenSHC::Map::Units::UT_JESTER && (int)DAT_GameCore.jesterSelectCount < 3) {
                    DAT_GameCore.jesterSelectCount++;
                }
                DAT_GameState.mapAndTime.drunkenManStatus++;
                if (DAT_GameState.mapAndTime.drunkenManStatus >= 32) {
                    DAT_GameState.mapAndTime.drunkenManStatus = 0;
                }
                if (DAT_RenderingDefinedData.ChimpTgxArray[unitType] != 0) {
                    DAT_ResourceManager.resolveResourceFileName(
                        OpenSHC::IO::FRT_GFX, DAT_RenderingDefinedData.ChimpTgxArray[unitType]);
                    if (DAT_ResourceManager.doesFileOfActiveResourceExist()) {
                        DAT_TextureRenderCoreObject.totalLoadedGfx = 0;
                        DAT_TextureRenderCoreObject.loadGfxFile(
                            DAT_RenderingDefinedData.ChimpTgxArray[DAT_UnitsState.units[unitID].unitType]);
                    } else {
                        DAT_TextureRenderCoreObject.totalLoadedGfx = 0;
                        // "chimp00_null.tgx"
                        DAT_TextureRenderCoreObject.loadGfxFile(s_chimp00_null_tgx_005a0c90);
                    }
                }
                DAT_TextureRenderCoreObject.loadGfxFile(
                    DAT_RenderingDefinedData.ChimpTgxSketchArray[DAT_UnitsState.units[unitID].unitType]);
                if (DAT_RenderingDefinedData.ChimpHelpArray[DAT_UnitsState.units[unitID].unitType] != 0
                    && DAT_TextEditorState.loadAndParseHelpFile(
                        DAT_RenderingDefinedData.ChimpHelpArray[DAT_UnitsState.units[unitID].unitType])) {
                    DAT_BuildingsState.menuBuildingHelpName
                        = (undefined4)(DAT_RenderingDefinedData.ChimpHelpArray[DAT_UnitsState.units[unitID].unitType]);
                }
                if (DAT_RenderingDefinedData.ChimpBikArray[DAT_UnitsState.units[unitID].unitType] != 0) {
                    DAT_ResourceManager.resolveResourceFileName(OpenSHC::IO::FRT_BINKS,
                        DAT_RenderingDefinedData.ChimpBikArray[DAT_UnitsState.units[unitID].unitType]);
                    if (DAT_ResourceManager.doesFileOfActiveResourceExist() && !DAT_GameCore.isBinkVideoPlaying) {
                        DAT_BuildingsState.DAT_CurrentlyPlayingBuildingBik
                            = DAT_RenderingDefinedData.ChimpBikArray[DAT_UnitsState.units[unitID].unitType];
                        DAT_BinkControlState.playBINK(0, DAT_BuildingsState.DAT_CurrentlyPlayingBuildingBik, 1, 0,
                            DAT_MenuHandlerState.x + 571, DAT_MenuHandlerState.y + 465, 1);
                        DAT_BuildingsState.DAT_IsBuildingOrPeasantBinkPlaying = TRUE;
                    }
                }
                INT_00b96124 = 0;
                break;
            }
            case OpenSHC::UI::Enums::BASMTT_STATUS_OVERVIEW:
                DAT_TextureRenderCoreObject.totalLoadedGfx = 0;
                if (DAT_GameCore.selectedLordType == 0) {
                    // "shield1.tgx"
                    DAT_TextureRenderCoreObject.loadGfxFile(s_shield1_tgx_005a2aac);
                } else {
                    // "shield2.tgx"
                    DAT_TextureRenderCoreObject.loadGfxFile(s_shield2_tgx_005a2aa0);
                }
                break;
            case OpenSHC::UI::Enums::BASMTT_STATUS_POPULARITY: {
                DAT_TextureRenderCoreObject.totalLoadedGfx = 0;
                // "popularity_sketch.tgx"
                DAT_TextureRenderCoreObject.loadGfxFile(s_popularity_sketch_tgx_005a2a88);
                int const popularity
                    = DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID].popularity / 100;
                DAT_00b96108 = 1;
                if (popularity == 100) {
                    DAT_SFXState.playSpeechSFX(OpenSHC::Audio::SFX::SEID_POP_POPULARITY1);
                } else if (popularity == 0) {
                    DAT_SFXState.playSpeechSFX(OpenSHC::Audio::SFX::SEID_POP_POPULARITY8);
                } else if (popularity < 20) {
                    DAT_SFXState.playSpeechSFX(OpenSHC::Audio::SFX::SEID_POP_POPULARITY7);
                } else if (popularity < 40) {
                    DAT_SFXState.playSpeechSFX(OpenSHC::Audio::SFX::SEID_POP_POPULARITY6);
                } else if (popularity < 50) {
                    DAT_SFXState.playSpeechSFX(OpenSHC::Audio::SFX::SEID_POP_POPULARITY5);
                } else if (popularity < 60) {
                    DAT_SFXState.playSpeechSFX(OpenSHC::Audio::SFX::SEID_POP_POPULARITY4);
                } else if (popularity < 80) {
                    DAT_SFXState.playSpeechSFX(OpenSHC::Audio::SFX::SEID_POP_POPULARITY3);
                } else if (popularity < 100) {
                    DAT_SFXState.playSpeechSFX(OpenSHC::Audio::SFX::SEID_POP_POPULARITY2);
                }
                break;
            }
            case OpenSHC::UI::Enums::BASMTT_STATUS_FEARFACTOR: {
                DAT_TextureRenderCoreObject.totalLoadedGfx = 0;
                // "fearfpos.tgx"
                DAT_TextureRenderCoreObject.loadGfxFile(s_fearfpos_tgx_005a2a78);
                // "fearfneg.tgx"
                DAT_TextureRenderCoreObject.loadGfxFile(s_fearfneg_tgx_005a2a68);
                int const fear
                    = DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID].fearFactorLevel;
                if (fear != 0) {
                    if (fear <= -5) {
                        // "You are truly the cruelest tyrant in the kingdom your lordship"
                        DAT_SFXState.playWAVSFX(SFX_CruellestTyrantInTheKingdom);
                    } else if (fear == -4) {
                        // "The people tremble at the very mention of your name sire"
                        DAT_SFXState.playWAVSFX(SFX_PeopleTrembleAtYourName);
                    } else if (fear == -3) {
                        // "The people are very scared of you my liege"
                        DAT_SFXState.playWAVSFX(SFX_PeopleAreVeryScared);
                    } else if (fear == -2) {
                        // "The people are frightened of you my lord"
                        DAT_SFXState.playWAVSFX(SFX_PeopleAreFrightened);
                    } else if (fear == -1) {
                        // "The people are a little afraid of you my lord"
                        DAT_SFXState.playWAVSFX(SFX_PeopleAreALittleAfraid);
                    } else if (fear == 1) {
                        // "The people trust you my lord"
                        DAT_SFXState.playWAVSFX(SFX_PeopleTrustYouMyLord);
                    } else if (fear == 2) {
                        // "The people are not afraid of you at all my lord"
                        DAT_SFXState.playWAVSFX(SFX_PeopleAreNotAfraidOfYouAtAll);
                    } else if (fear == 3) {
                        // "The people think you are fantastic liege"
                        DAT_SFXState.playWAVSFX(SFX_PeopleThinkYouAreFantastic);
                    } else if (fear == 4) {
                        // "The people think you are really really nice sire"
                        DAT_SFXState.playWAVSFX(SFX_PeopleThinkYouAreReallyNice);
                    } else if (fear >= 5) {
                        // "You are worshipped as the kindest man in all the kingdom my liege"
                        DAT_SFXState.playWAVSFX(SFX_PeopleWorshipYouAsKindestMan);
                    }
                }
                break;
            }
            case OpenSHC::UI::Enums::BASMTT_STATUS_POPULATION:
                DAT_TextureRenderCoreObject.totalLoadedGfx = 0;
                // "popgraph.tgx"
                DAT_TextureRenderCoreObject.loadGfxFile(s_popgraph_tgx_005a2990);
                // "population_sketch.tgx"
                DAT_TextureRenderCoreObject.loadGfxFile(s_population_sketch_tgx_005a2978);
                break;
            case OpenSHC::UI::Enums::BASMTT_STATUS_FOOD:
                DAT_TextureRenderCoreObject.totalLoadedGfx = 0;
                // "food_sketch.tgx"
                DAT_TextureRenderCoreObject.loadGfxFile(s_food_sketch_tgx_005a2968);
                DAT_00b96108 = 1;
                break;
            case OpenSHC::UI::Enums::BASMTT_STATUS_ARMY:
                DAT_TextureRenderCoreObject.totalLoadedGfx = 0;
                // "armysbar.tgx"
                DAT_TextureRenderCoreObject.loadGfxFile(s_armysbar_tgx_005a2958);
                // "armybar.tgx"
                DAT_TextureRenderCoreObject.loadGfxFile(s_armybar_tgx_005a294c);
                // "armylbd.tgx"
                DAT_TextureRenderCoreObject.loadGfxFile(s_armylbd_tgx_005a2940);
                // "armyrbd.tgx"
                DAT_TextureRenderCoreObject.loadGfxFile(s_armyrbd_tgx_005a2934);
                // "armys1.tgx"
                DAT_TextureRenderCoreObject.loadGfxFile(s_armys1_tgx_005a2928);
                // "armys2.tgx"
                DAT_TextureRenderCoreObject.loadGfxFile(s_armys2_tgx_005a291c);
                // "armys3.tgx"
                DAT_TextureRenderCoreObject.loadGfxFile(s_armys3_tgx_005a2910);
                // "armys4.tgx"
                DAT_TextureRenderCoreObject.loadGfxFile(s_armys4_tgx_005a2904);
                // "armys5.tgx"
                DAT_TextureRenderCoreObject.loadGfxFile(s_armys5_tgx_005a28f8);
                // "armys6.tgx"
                DAT_TextureRenderCoreObject.loadGfxFile(s_armys6_tgx_005a28ec);
                // "armys7.tgx"
                DAT_TextureRenderCoreObject.loadGfxFile(s_armys7_tgx_005a28e0);
                // "armys8.tgx"
                DAT_TextureRenderCoreObject.loadGfxFile(s_armys8_tgx_005a28d4);
                // "armys9.tgx"
                DAT_TextureRenderCoreObject.loadGfxFile(s_armys9_tgx_005a28c8);
                // "armys10.tgx"
                DAT_TextureRenderCoreObject.loadGfxFile(s_armys10_tgx_005a28bc);
                // "armys11.tgx"
                DAT_TextureRenderCoreObject.loadGfxFile(s_armys11_tgx_005a28b0);
                // "armys12.tgx"
                DAT_TextureRenderCoreObject.loadGfxFile(s_armys12_tgx_005a28a4);
                // "armys13.tgx"
                DAT_TextureRenderCoreObject.loadGfxFile(s_armys13_tgx_005a2898);
                // "armys14.tgx"
                DAT_TextureRenderCoreObject.loadGfxFile(s_armys14_tgx_005a288c);
                // "armys15.tgx"
                DAT_TextureRenderCoreObject.loadGfxFile(s_armys15_tgx_005a2880);
                // "armys16.tgx"
                DAT_TextureRenderCoreObject.loadGfxFile(s_armys16_tgx_005a2874);
                // "armys17.tgx"
                DAT_TextureRenderCoreObject.loadGfxFile(s_armys17_tgx_005a2868);
                // "armys18.tgx"
                DAT_TextureRenderCoreObject.loadGfxFile(s_armys18_tgx_005a285c);
                // "armys19.tgx"
                DAT_TextureRenderCoreObject.loadGfxFile(s_armys19_tgx_005a2850);
                // "armys20.tgx"
                DAT_TextureRenderCoreObject.loadGfxFile(s_armys20_tgx_005a2844);
                // "armys21.tgx"
                DAT_TextureRenderCoreObject.loadGfxFile(s_armys21_tgx_005a2838);
                // "armys22.tgx"
                DAT_TextureRenderCoreObject.loadGfxFile(s_armys22_tgx_005a282c);
                // "armys23.tgx"
                DAT_TextureRenderCoreObject.loadGfxFile(s_armys23_tgx_005a2820);
                // "armys24.tgx"
                DAT_TextureRenderCoreObject.loadGfxFile(s_armys24_tgx_005a2814);
                // "armys25.tgx"
                DAT_TextureRenderCoreObject.loadGfxFile(s_armys25_tgx_005a2808);
                // "armys26.tgx"
                DAT_TextureRenderCoreObject.loadGfxFile(s_armys26_tgx_005a27fc);
                OpenSHC::UI::MenuItems::BuildingAndStatusPanel::CountPlayerUnitsByType();
                break;
            case OpenSHC::UI::Enums::BASMTT_STATUS_RELIGION:
                DAT_TextureRenderCoreObject.totalLoadedGfx = 0;
                // "churchs.tgx"
                DAT_TextureRenderCoreObject.loadGfxFile(s_churchs_tgx_005a27f0);
                // "religion_sketch.tgx"
                DAT_TextureRenderCoreObject.loadGfxFile(s_religion_sketch_tgx_005a27dc);
                break;
            }
            if (DAT_BuildingsState.menuBuildingHelpName != 0) {
                DAT_BuildingsState.menuBuildingHelpSectionID
                    = DAT_TextEditorState.findOrAddHelpSectionName((char*)DAT_BuildingsState.menuBuildingHelpName);
            }
            DAT_WindowAndDirectDraw.pendingMenuRedraw = TRUE;
        }

    }
}
}
