#include "../General.func.hpp"

#include "OpenSHC/Audio/MissingResourceState.func.hpp"
#include "OpenSHC/Audio/SFX/SFXState.func.hpp"
#include "OpenSHC/Game.func.hpp"
#include "OpenSHC/Game/GameCore.func.hpp"
#include "OpenSHC/Game/GameStateStructures.func.hpp"
#include "OpenSHC/Map/Buildings/BuildingsState.func.hpp"
#include "OpenSHC/Map/Units/TribesState.func.hpp"
#include "OpenSHC/Map/Units/UnitsState.func.hpp"
#include "OpenSHC/Random/RNG.func.hpp"
#include "OpenSHC/Rendering/ViewportRenderState.func.hpp"
#include "OpenSHC/Synchrony/GameSynchronyState.func.hpp"
#include "OpenSHC/UI/MenuItems/InGameMenu.func.hpp"
#include "OpenSHC/UI/Tutorial.func.hpp"
#include "OpenSHC/Audio/SFX/ResourceLackSFX.hpp"
#include "OpenSHC/Audio/SFX/SoundEffectID.hpp"
#include "OpenSHC/Game/GameMode.hpp"
#include "OpenSHC/Game/GameMode2.hpp"
#include "OpenSHC/Game/Player/Enums/BuildingEntryInfoEnum.hpp"
#include "OpenSHC/Game/Resources/ResourceType.hpp"
#include "OpenSHC/Map/Buildings/BuildingType.hpp"
#include "OpenSHC/Map/MappersEnum.hpp"
#include "OpenSHC/Map/Units/UnitType.hpp"
#include "OpenSHC/Synchrony/GameCommandType.hpp"
#include "OpenSHC/UI/Enums/MenuViewType.hpp"

#include "OpenSHC/Globals/DAT_00b96110.hpp"
#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_MissingResourceState.hpp"
#include "OpenSHC/Globals/DAT_SFXState.hpp"
#include "OpenSHC/Globals/DAT_StopHandlingMenuItems.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_TribesState.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"
#include "OpenSHC/Globals/SEC_RNG.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuItems {

        using OpenSHC::Map::MappersEnum;

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00444640
        // FUNCTION: STRONGHOLDCRUSADER 0x00444410
        void General::MenuItemActionHandler_General_ToolbarButtonPressed(MappersEnum buttonID)
        {
            if (DAT_GameSynchronyState.syncStatus != 0) {
                return;
            }
            if (DAT_GameSynchronyState.isSaveInProgress != 0) {
                return;
            }
            if (DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID].gameEndState != 0) {
                if (DAT_GameSynchronyState.currentGameMode == OpenSHC::Game::GM_SOLITARY) {
                    return;
                }
                if (DAT_GameState.mapAndTime.gameOver != DAT_GameSynchronyState.currentPlayerSlotID) {
                    return;
                }
            }
            if (DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID].lordKilledByPlayerID != 0) {
                return;
            }
            if (DAT_GameCore.gamePausedLogical != 0) {
                return;
            }
            if (DAT_GameCore.gameMode_2 == OpenSHC::Game::GM_CRUSADER_TUTORIAL) {
                if (!OpenSHC::UI::Tutorial::Tutorial_IsActionAllowed(
                        1, DAT_BuildingsState.convertCommandBuildingTypeToBuildingType(buttonID))) {
                    OpenSHC::UI::Tutorial::SetTutorialHintActiveWithTimestamp();
                    return;
                }
                OpenSHC::UI::Tutorial::SetTutorialBuildingActionState(
                    6, DAT_BuildingsState.convertCommandBuildingTypeToBuildingType(buttonID));
            }
            DAT_00b96110 = 0;
            // cases in the original's block order, for the match
            switch (buttonID) {
            case OpenSHC::Map::M_MAPPER_WALL:
            case OpenSHC::Map::M_MAPPER_CRENAL:
            case OpenSHC::Map::M_MAPPER_STAIR:
            case OpenSHC::Map::M_MAPPER_WOODWALL:
                if (DAT_GameState.getWallTilesThatCanBeBuilt(
                        DAT_GameSynchronyState.currentPlayerSlotID, OpenSHC::Game::Resources::RT_STONE)
                    == 0) {
                    DAT_MissingResourceState.playResourceLackSFX(1, OpenSHC::Audio::SFX::RLSFX_STONE);
                    DAT_TileMapState.currentMapperCommand = OpenSHC::Map::M_MAPPER_NULL;
                    return;
                }
                break;
            case OpenSHC::Map::M_MAPPER_DELETE:
                DAT_TileMapState.placementOnWall = 0;
                break;
            case OpenSHC::Map::M_MAPPER_MOAT:
                if (DAT_GameCore.gameMode_2 == OpenSHC::Game::GM_EDITOR
                    || DAT_GameCore.gameMode_2 == OpenSHC::Game::GM_SIEGE_THAT) {
                    buttonID = OpenSHC::Map::M_MAPPER_DUGMOAT;
                }
                break;
            case OpenSHC::Map::M_MAPPER_ANTIMOAT:
                if (DAT_GameCore.gameMode_2 == OpenSHC::Game::GM_EDITOR
                    || DAT_GameCore.gameMode_2 == OpenSHC::Game::GM_SIEGE_THAT) {
                    buttonID = OpenSHC::Map::M_MAPPER_UNDUGMOAT;
                }
                break;
            case OpenSHC::Map::M_MAPPER_TOTEST:
                DAT_GameCore.switchToMenuView(OpenSHC::UI::Enums::MVT_MAP_EDITOR_LANDSCAPING, 0);
                return;
            case OpenSHC::Map::M_MAPPER_PATROL:
                if (DAT_UnitsState.getUnitTypeOfFirstSelectedUnit() == OpenSHC::Map::Units::UT_INVALID) {
                    return;
                }
                if (DAT_TribesState.patrolButtonPressed) {
                    OpenSHC::UI::MenuItems::InGameMenu::SetTribesPatrolButtonPressed(FALSE);
                    DAT_TribesState.rallyCount = 1;
                    return;
                }
                OpenSHC::UI::MenuItems::InGameMenu::SetTribesPatrolButtonPressed(TRUE);
                DAT_TribesState.rallyCount = 1;
                return;
            // each building case has its own copy; MSVC merges them into the first, as the original has it
            case OpenSHC::Map::M_MAPPER_GRANARY: {
                DAT_GameState.validateBuildingCategoryReference(
                    DAT_GameSynchronyState.currentPlayerSlotID, OpenSHC::Game::Player::Enums::BEIE_GRANARY);
                int const buildingID = DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID]
                                           .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_GRANARY]
                                           .id;
                if (buildingID != 0
                    && DAT_BuildingsState.buildings[buildingID].visibleTileCount
                        != DAT_BuildingsState.buildings[buildingID].widthOrHeight
                            * DAT_BuildingsState.buildings[buildingID].widthOrHeight) {
                    DAT_ViewportRenderState.focusOnCoordinate(
                        DAT_BuildingsState.buildings[buildingID].x + 1, DAT_BuildingsState.buildings[buildingID].y + 1);
                }
                break;
            }
            case OpenSHC::Map::M_MAPPER_STORES: {
                DAT_GameState.validateBuildingCategoryReference(
                    DAT_GameSynchronyState.currentPlayerSlotID, OpenSHC::Game::Player::Enums::BEIE_STOCKPILE);
                int const buildingID = DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID]
                                           .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_STOCKPILE]
                                           .id;
                if (buildingID != 0
                    && DAT_BuildingsState.buildings[buildingID].visibleTileCount
                        != DAT_BuildingsState.buildings[buildingID].widthOrHeight
                            * DAT_BuildingsState.buildings[buildingID].widthOrHeight) {
                    DAT_ViewportRenderState.focusOnCoordinate(
                        DAT_BuildingsState.buildings[buildingID].x + 1, DAT_BuildingsState.buildings[buildingID].y + 1);
                }
                break;
            }
            case OpenSHC::Map::M_MAPPER_ARMOURY: {
                DAT_GameState.validateBuildingCategoryReference(
                    DAT_GameSynchronyState.currentPlayerSlotID, OpenSHC::Game::Player::Enums::BEIE_ARMORY);
                int const buildingID = DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID]
                                           .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_ARMORY]
                                           .id;
                if (buildingID != 0
                    && DAT_BuildingsState.buildings[buildingID].visibleTileCount
                        != DAT_BuildingsState.buildings[buildingID].widthOrHeight
                            * DAT_BuildingsState.buildings[buildingID].widthOrHeight) {
                    DAT_ViewportRenderState.focusOnCoordinate(
                        DAT_BuildingsState.buildings[buildingID].x + 1, DAT_BuildingsState.buildings[buildingID].y + 1);
                }
                break;
            }
            case OpenSHC::Map::M_MAPPER_BARRACKS_EURO: {
                DAT_GameState.validateBuildingCategoryReference(
                    DAT_GameSynchronyState.currentPlayerSlotID, OpenSHC::Game::Player::Enums::BEIE_MERCENARYPOST);
                int const buildingID = DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID]
                                           .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_MERCENARYPOST]
                                           .id;
                if (buildingID != 0
                    && DAT_BuildingsState.buildings[buildingID].visibleTileCount
                        != DAT_BuildingsState.buildings[buildingID].widthOrHeight
                            * DAT_BuildingsState.buildings[buildingID].widthOrHeight) {
                    DAT_ViewportRenderState.focusOnCoordinate(
                        DAT_BuildingsState.buildings[buildingID].x + 1, DAT_BuildingsState.buildings[buildingID].y + 1);
                }
                break;
            }
            case OpenSHC::Map::M_MAPPER_BARRACKS_ARAB: {
                DAT_GameState.validateBuildingCategoryReference(
                    DAT_GameSynchronyState.currentPlayerSlotID, OpenSHC::Game::Player::Enums::BEIE_BARRACKS);
                int const buildingID = DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID]
                                           .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_BARRACKS]
                                           .id;
                if (buildingID != 0
                    && DAT_BuildingsState.buildings[buildingID].visibleTileCount
                        != DAT_BuildingsState.buildings[buildingID].widthOrHeight
                            * DAT_BuildingsState.buildings[buildingID].widthOrHeight) {
                    DAT_ViewportRenderState.focusOnCoordinate(
                        DAT_BuildingsState.buildings[buildingID].x + 1, DAT_BuildingsState.buildings[buildingID].y + 1);
                }
                break;
            }
            case OpenSHC::Map::M_MAPPER_ENGINEERS_GUILD: {
                DAT_GameState.validateBuildingCategoryReference(
                    DAT_GameSynchronyState.currentPlayerSlotID, OpenSHC::Game::Player::Enums::BEIE_ENGINEERSGUILD);
                int const buildingID = DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID]
                                           .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_ENGINEERSGUILD]
                                           .id;
                if (buildingID != 0
                    && DAT_BuildingsState.buildings[buildingID].visibleTileCount
                        != DAT_BuildingsState.buildings[buildingID].widthOrHeight
                            * DAT_BuildingsState.buildings[buildingID].widthOrHeight) {
                    DAT_ViewportRenderState.focusOnCoordinate(
                        DAT_BuildingsState.buildings[buildingID].x + 1, DAT_BuildingsState.buildings[buildingID].y + 1);
                }
                break;
            }
            case OpenSHC::Map::M_MAPPER_TUNNELERS_GUILD: {
                DAT_GameState.validateBuildingCategoryReference(
                    DAT_GameSynchronyState.currentPlayerSlotID, OpenSHC::Game::Player::Enums::BEIE_TUNNELERSGUILD);
                int const buildingID = DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID]
                                           .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_TUNNELERSGUILD]
                                           .id;
                if (buildingID != 0
                    && DAT_BuildingsState.buildings[buildingID].visibleTileCount
                        != DAT_BuildingsState.buildings[buildingID].widthOrHeight
                            * DAT_BuildingsState.buildings[buildingID].widthOrHeight) {
                    DAT_ViewportRenderState.focusOnCoordinate(
                        DAT_BuildingsState.buildings[buildingID].x + 1, DAT_BuildingsState.buildings[buildingID].y + 1);
                }
                break;
            }
            case OpenSHC::Map::M_MAPPER_TRADEPOST: {
                DAT_GameState.validateBuildingCategoryReference(
                    DAT_GameSynchronyState.currentPlayerSlotID, OpenSHC::Game::Player::Enums::BEIE_MARKETPLACE);
                int const buildingID = DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID]
                                           .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_MARKETPLACE]
                                           .id;
                if (buildingID != 0
                    && DAT_BuildingsState.buildings[buildingID].visibleTileCount
                        != DAT_BuildingsState.buildings[buildingID].widthOrHeight
                            * DAT_BuildingsState.buildings[buildingID].widthOrHeight) {
                    DAT_ViewportRenderState.focusOnCoordinate(
                        DAT_BuildingsState.buildings[buildingID].x + 1, DAT_BuildingsState.buildings[buildingID].y + 1);
                }
                break;
            }
            case OpenSHC::Map::M_MAPPER_HEADS:
                DAT_TileMapState.decorationVariantIndex = SEC_RNG.currentNumber1 % 7;
                SEC_RNG.nextRandomNumber1();
                break;
            case OpenSHC::Map::M_MAPPER_TUNNEL_CONSTRUCTION:
                if (!DAT_UnitsState.getTunnelerIDOnlyIfFirstSelected()) {
                    DAT_StopHandlingMenuItems = 0;
                    return;
                }
                OpenSHC::UI::MenuItems::InGameMenu::SetTribesPatrolButtonPressed(FALSE);
                break;
            case OpenSHC::Map::M_MAPPER_GATE_WOOD1A:
            case OpenSHC::Map::M_MAPPER_GATE_WOOD1B:
            case OpenSHC::Map::M_MAPPER_GATE_WOOD1C:
            case OpenSHC::Map::M_MAPPER_GATE_WOOD1D:
                buttonID = (MappersEnum)((DAT_TileMapState.mapOrientation / 2 - OpenSHC::Map::M_MAPPER_GATE_WOOD1A
                                             + buttonID)
                        % 4
                    + OpenSHC::Map::M_MAPPER_GATE_WOOD1A);
                break;
            case OpenSHC::Map::M_MAPPER_GATE_STONE1A:
            case OpenSHC::Map::M_MAPPER_GATE_STONE1B:
                buttonID = (MappersEnum)(((DAT_TileMapState.mapOrientation / 2 + buttonID) & 1)
                    + OpenSHC::Map::M_MAPPER_GATE_STONE1A);
                break;
            case OpenSHC::Map::M_MAPPER_GATE_STONE2A:
            case OpenSHC::Map::M_MAPPER_GATE_STONE2B:
                buttonID = (MappersEnum)(((DAT_TileMapState.mapOrientation / 2 + buttonID) & 1)
                    + OpenSHC::Map::M_MAPPER_GATE_STONE2A);
                break;
            case OpenSHC::Map::M_MAPPER_STANCE_STAND:
                DAT_TribesState.queueUnitStance(DAT_TribesState.DAT_CurrentTribeID, 0);
                return;
            case OpenSHC::Map::M_MAPPER_STANCE_DEFENSIVE:
                DAT_TribesState.queueUnitStance(DAT_TribesState.DAT_CurrentTribeID, 1);
                return;
            case OpenSHC::Map::M_MAPPER_STANCE_AGGRESSIVE:
                DAT_TribesState.queueUnitStance(DAT_TribesState.DAT_CurrentTribeID, 2);
                return;
            case OpenSHC::Map::M_MAPPER_CATAPULT:
            case OpenSHC::Map::M_MAPPER_TREBUCHET:
            case OpenSHC::Map::M_MAPPER_SIEGE_TOWER:
            case OpenSHC::Map::M_MAPPER_BATTERING_RAM:
            case OpenSHC::Map::M_MAPPER_PORTABLE_SHIELD:
            case OpenSHC::Map::M_MAPPER_ARAB_BALLISTA:
                if (DAT_UnitsState.returnFirstSelectedEngineer()) {
                    OpenSHC::UI::MenuItems::InGameMenu::SetTribesPatrolButtonPressed(FALSE);
                    break;
                }
                DAT_StopHandlingMenuItems = 0;
                return;
            case OpenSHC::Map::M_MAPPER_ENGINEER_BUILD:
                if (!DAT_UnitsState.returnFirstSelectedEngineer()) {
                    int const siegeEngines = DAT_UnitsState.countSelectedCatapultsAndTrebuchets();
                    if (siegeEngines == 0) {
                        DAT_StopHandlingMenuItems = 0;
                        return;
                    }
                    if (siegeEngines == 1) {
                        // one catapult or trebuchet: the command needs 10 stone
                        if (DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID]
                                .currentResources[OpenSHC::Game::Resources::RT_STONE]
                            < 10) {
                            DAT_MissingResourceState.playResourceLackSFX(1, OpenSHC::Audio::SFX::RLSFX_STONE);
                            return;
                        }
                        DAT_GameSynchronyState.DAT_GameCommandParam0 = DAT_UnitsState.unitIDSelectedCatapultOrTrebuchet;
                        DAT_GameSynchronyState.DAT_GameCommandParam1 = 0;
                        DAT_GameSynchronyState.queueCommand(OpenSHC::Synchrony::GCT_SELECTION_REPLENISH_AMMO);
                        return;
                    }
                    if (siegeEngines == 2) {
                        DAT_GameSynchronyState.DAT_GameCommandParam0 = DAT_TribesState.DAT_CurrentTribeID;
                        DAT_GameSynchronyState.DAT_GameCommandParam1 = 1;
                        DAT_GameSynchronyState.queueCommand(OpenSHC::Synchrony::GCT_SELECTION_REPLENISH_AMMO);
                        return;
                    }
                }
                OpenSHC::UI::MenuItems::InGameMenu::SetTribesPatrolButtonPressed(FALSE);
                DAT_UnitsState.hasEngineerSelected = TRUE;
                return;
            case OpenSHC::Map::M_MAPPER_BUILD_BACK:
                DAT_UnitsState.hasEngineerSelected = FALSE;
                return;
            }
            if (DAT_BuildingsState.convertCommandBuildingTypeToBuildingType(buttonID)
                != OpenSHC::Map::Buildings::BT_NONE) {
                DAT_GameState.checkRequiredResourcesForBuildingOrPlanToBuy(
                    buttonID, DAT_GameSynchronyState.currentPlayerSlotID, TRUE);
            }
            DAT_TileMapState.currentMapperCommand = buttonID;
            DAT_TileMapState.unitPlacementCount = 1;
            DAT_SFXState.scheduleSFX(OpenSHC::Audio::SFX::SEID_WOOD_BUTTON_PUSH);
            if (buttonID != OpenSHC::Map::M_MAPPER_CATAPULT && buttonID != OpenSHC::Map::M_MAPPER_ARAB_BALLISTA
                && buttonID != OpenSHC::Map::M_MAPPER_TREBUCHET && buttonID != OpenSHC::Map::M_MAPPER_SIEGE_TOWER
                && buttonID != OpenSHC::Map::M_MAPPER_BATTERING_RAM
                && buttonID != OpenSHC::Map::M_MAPPER_PORTABLE_SHIELD
                && buttonID != OpenSHC::Map::M_MAPPER_TUNNEL_CONSTRUCTION
                && DAT_TileMapState.currentMapperCommand != OpenSHC::Map::M_MAPPER_PLACE_ASSEMBLY_POINT1
                && DAT_TileMapState.currentMapperCommand != OpenSHC::Map::M_MAPPER_PLACE_ASSEMBLY_POINT2
                && DAT_TileMapState.currentMapperCommand != OpenSHC::Map::M_MAPPER_PLACE_ASSEMBLY_POINT3
                && DAT_TileMapState.currentMapperCommand != OpenSHC::Map::M_MAPPER_PLACE_ASSEMBLY_POINT4
                && DAT_TileMapState.currentMapperCommand != OpenSHC::Map::M_MAPPER_PLACE_ASSEMBLY_POINT5
                && DAT_TileMapState.currentMapperCommand != OpenSHC::Map::M_MAPPER_PLACE_ASSEMBLY_POINT6
                && DAT_TileMapState.currentMapperCommand != OpenSHC::Map::M_MAPPER_PLACE_ASSEMBLY_POINT7
                && DAT_TileMapState.currentMapperCommand != OpenSHC::Map::M_MAPPER_PLACE_ASSEMBLY_POINTM1
                && DAT_TileMapState.currentMapperCommand != OpenSHC::Map::M_MAPPER_PLACE_ASSEMBLY_POINTM2
                && DAT_TileMapState.currentMapperCommand != OpenSHC::Map::M_MAPPER_PLACE_ASSEMBLY_POINTM3
                && DAT_TileMapState.currentMapperCommand != OpenSHC::Map::M_MAPPER_PLACE_ASSEMBLY_POINTM4
                && DAT_TileMapState.currentMapperCommand != OpenSHC::Map::M_MAPPER_PLACE_ASSEMBLY_POINTM5
                && DAT_TileMapState.currentMapperCommand != OpenSHC::Map::M_MAPPER_PLACE_ASSEMBLY_POINTM6
                && DAT_TileMapState.currentMapperCommand != OpenSHC::Map::M_MAPPER_PLACE_ASSEMBLY_POINTM7
                && DAT_TileMapState.currentMapperCommand != OpenSHC::Map::M_MAPPER_PLACE_ASSEMBLY_POINTE1
                && DAT_TileMapState.currentMapperCommand != OpenSHC::Map::M_MAPPER_PLACE_ASSEMBLY_POINTE2
                && DAT_TileMapState.currentMapperCommand != OpenSHC::Map::M_MAPPER_PLACE_ASSEMBLY_POINTT1
                && DAT_TileMapState.currentMapperCommand != OpenSHC::Map::M_MAPPER_PLACE_ASSEMBLY_POINTK1
                && DAT_GameCore.activeMenuTab.tabType != DAT_GameCore.buildMenuReturnTabType) {
                DAT_GameCore.buildmenuMenuTabToSwitchTo.tabType = DAT_GameCore.buildMenuReturnTabType;
                DAT_GameCore.switchToMenuView(OpenSHC::UI::Enums::MVT_BUILD_MENU, 0);
            }
        }

    }
}
}
