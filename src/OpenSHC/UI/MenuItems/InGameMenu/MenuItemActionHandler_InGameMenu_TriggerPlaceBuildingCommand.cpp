#include "../InGameMenu.func.hpp"

#include "OpenSHC/Audio/SFX/SFXState.func.hpp"
#include "OpenSHC/Game/GameStateStructures.func.hpp"
#include "OpenSHC/Map/Buildings/BuildingsState.func.hpp"
#include "OpenSHC/Map/Navigation/PathFindingState.func.hpp"
#include "OpenSHC/Map/TileMapState.func.hpp"
#include "OpenSHC/Map/WallAndPitchState.func.hpp"
#include "OpenSHC/Random/RNG.func.hpp"
#include "OpenSHC/Rendering/ViewportRenderState.func.hpp"
#include "OpenSHC/Synchrony/GameSynchronyState.func.hpp"
#include "OpenSHC/UI/Actions.func.hpp"
#include "OpenSHC/UI/BottomLeftTextDisplayState.func.hpp"
#include "OpenSHC/UI/HoveredState.func.hpp"
#include "OpenSHC/DE/SHCDE/eSFX.hpp"
#include "OpenSHC/DE/SHCDE/eTextSections.hpp"
#include "OpenSHC/Game/GameMode.hpp"
#include "OpenSHC/Game/GameMode2.hpp"
#include "OpenSHC/Game/Player/Enums/BuildingEntryInfoEnum.hpp"
#include "OpenSHC/Game/Resources/ResourceType.hpp"
#include "OpenSHC/IO/Graphics/GmID.hpp"
#include "OpenSHC/Map/Buildings/BuildingFailReasonEnum.hpp"
#include "OpenSHC/Map/Buildings/BuildingType.hpp"
#include "OpenSHC/Map/Buildings/Enums/BuildingPlacementFailState.hpp"
#include "OpenSHC/Map/Buildings/Enums/BuildingPlacementWarning.hpp"
#include "OpenSHC/Map/Entities/EntityType.hpp"
#include "OpenSHC/Map/Enums/MapOrientation.hpp"
#include "OpenSHC/Map/LogicHelpers/Logic1.hpp"
#include "OpenSHC/Map/LogicHelpers/MiscDisplay.hpp"
#include "OpenSHC/Map/MappersEnum.hpp"
#include "OpenSHC/Map/Units/UnitType.hpp"
#include "OpenSHC/Synchrony/GameCommandType.hpp"
#include "OpenSHC/UI/Enums/MenuViewType.hpp"

#include "OpenSHC/Globals/DAT_00b96110.hpp"
#include "OpenSHC/Globals/DAT_00b98450.hpp"
#include "OpenSHC/Globals/DAT_00b98454.hpp"
#include "OpenSHC/Globals/DAT_BottomLeftTextDisplayState.hpp"
#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_HoveredState.hpp"
#include "OpenSHC/Globals/DAT_MouseState.hpp"
#include "OpenSHC/Globals/DAT_PathFindingState.hpp"
#include "OpenSHC/Globals/DAT_SFXState.hpp"
#include "OpenSHC/Globals/DAT_ScrollingHandler.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_TribesState.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"
#include "OpenSHC/Globals/DAT_WallAndPitchState.hpp"
#include "OpenSHC/Globals/SEC_RNG.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuItems {

        using namespace OpenSHC::Map;
        using namespace OpenSHC::Synchrony;

        // FUNCTION: STRONGHOLDCRUSADER 0x004451C0
        void InGameMenu::MenuItemActionHandler_InGameMenu_TriggerPlaceBuildingCommand(int unused, ...)
        {
            if (DAT_GameSynchronyState::instance.syncStatus != 0) {
                return;
            }
            if (DAT_GameSynchronyState::instance.saveRelated != 0) {
                return;
            }
            if (DAT_GameCore::instance.gamePausedLogical != 0) {
                return;
            }
            DAT_TileMapState::instance.DAT_BuildingSize
                = MACRO_CALL_MEMBER(Map::TileMapState_Func::getBuildingSizeForCommandBuildingType,
                    DAT_TileMapState::ptr)(DAT_TileMapState::instance.currentMapperCommand);
            if ((int)DAT_TileMapState::instance.DAT_BuildingSize < 0) {
                DAT_TileMapState::instance.DAT_BuildingSize = 0;
                return;
            }
            MACRO_CALL_MEMBER(UI::BottomLeftTextDisplayState_Func::setBottomLeftTextDisplayText,
                DAT_BottomLeftTextDisplayState::ptr)(2, -1, 0, DAT_TileMapState::instance.currentMapperCommand, 50, -1);
            if (DAT_ViewportRenderState::instance.viewportState.field_0x0 == 0) {
                return;
            }
            DAT_TileMapState::instance.buildingPlacementFailReason = Map::Buildings::BFRE_DEFAULT_CANT_PLACE_THAT_THERE;
            if (DAT_TileMapState::instance.flatViewToggleValue1) {
                MACRO_CALL_MEMBER(
                    Rendering::ViewportRenderState_Func::setupMouseTileXY2, DAT_ViewportRenderState::ptr)();
            } else {
                MACRO_CALL_MEMBER(
                    Rendering::ViewportRenderState_Func::setupMouseTileXY, DAT_ViewportRenderState::ptr)();
            }
            if (!DAT_MouseState::instance.leftClickStart && DAT_ScrollingHandler::instance.isScrolling_0x0) {
                return;
            }
            DAT_TileMapState::instance.DAT_ClickedTileY = DAT_ViewportRenderState::instance.viewportState.mouseTileY;
            DAT_TileMapState::instance.DAT_ClickedTileX = DAT_ViewportRenderState::instance.viewportState.mouseTileX;
            // The previews below pass createFloatingLayerElement a variation of flag bits whose names are unknown; the
            // blocked form of each preview adds 0x100000 (0x180000 for flags, heads and assembly points).
            if (DAT_TileMapState::instance.currentMapperCommand == M_MAPPER_MANGONEL) {
                int const tile = DAT_ViewportRenderState::instance
                                     .translationMatrix[DAT_ViewportRenderState::instance.viewportState.mouseTileY]
                                     .addXgetTile
                    + DAT_ViewportRenderState::instance.viewportState.mouseTileX;
                int const tower = DAT_TileMapState::instance.BuildingLayer[tile];
                if (!DAT_MouseState::instance.draggingStopped) {
                    if (tower != 0
                        && DAT_BuildingsState::instance.buildings[tower].owner
                            == DAT_GameSynchronyState::instance.currentPlayerSlotID
                        && (DAT_BuildingsState::instance.buildings[tower].buildingType == Map::Buildings::BT_TOWER4
                            || DAT_BuildingsState::instance.buildings[tower].buildingType == Map::Buildings::BT_TOWER5)
                        && (DAT_TileMapState::instance.LogicLayer[tile] & Map::LogicHelpers::L_KEEP_NON_MANOR_HOUSE)
                            != 0
                        && DAT_TileMapState::instance.UnitLayer[tile] == 0
                        && DAT_BuildingsState::instance.buildings[tower].defensiveTowerEngineType == 0) {
                        MACRO_CALL_MEMBER(Rendering::ViewportRenderState_Func::createFloatingLayerElement,
                            DAT_ViewportRenderState::ptr)(IO::Graphics::GID_BODY_MANGONEL, 1, 0, 0, tile, 5);
                        return;
                    }
                    MACRO_CALL_MEMBER(Rendering::ViewportRenderState_Func::createFloatingLayerElement,
                        DAT_ViewportRenderState::ptr)(IO::Graphics::GID_BODY_MANGONEL, 1, 0, 0, tile, 0x100005);
                    return;
                }
                if (tower == 0) {
                    return;
                }
                if (DAT_BuildingsState::instance.buildings[tower].owner
                    != DAT_GameSynchronyState::instance.currentPlayerSlotID) {
                    return;
                }
                if (DAT_BuildingsState::instance.buildings[tower].buildingType != Map::Buildings::BT_TOWER4
                    && DAT_BuildingsState::instance.buildings[tower].buildingType != Map::Buildings::BT_TOWER5) {
                    return;
                }
                if ((DAT_TileMapState::instance.LogicLayer[tile] & Map::LogicHelpers::L_KEEP_NON_MANOR_HOUSE) == 0) {
                    return;
                }
                if (DAT_TileMapState::instance.UnitLayer[tile] != 0) {
                    return;
                }
                if (DAT_BuildingsState::instance.buildings[tower].defensiveTowerEngineType != 0) {
                    return;
                }
                if (!MACRO_CALL_MEMBER(Game::GameStateStructures_Func::checkRequiredResourcesForBuildingOrPlanToBuy,
                        DAT_GameState::ptr)(
                        M_MAPPER_MANGONEL, DAT_GameSynchronyState::instance.currentPlayerSlotID, TRUE)) {
                    return;
                }
                MACRO_CALL_MEMBER(UI::HoveredState_Func::createHoverStateElement, DAT_HoveredState::ptr)(
                    DAT_TileMapState::instance.DAT_ClickedTileX, DAT_TileMapState::instance.DAT_ClickedTileY,
                    DAT_TileMapState::instance.currentMapperCommand, DAT_TileMapState::instance.DAT_BuildingSize, 0);
                DAT_TileMapState::instance.DAT_ClickedTileX = DAT_BuildingsState::instance.buildings[tower].x + 2;
                DAT_TileMapState::instance.DAT_ClickedTileY = DAT_BuildingsState::instance.buildings[tower].y + 2;
                // the engine goes onto the tower; the command takes the middle of the tile in 1/8 tile units
                DAT_GameSynchronyState::instance.DAT_GameCommandParam0
                    = DAT_TileMapState::instance.DAT_ClickedTileX * 8 + 4;
                DAT_GameSynchronyState::instance.DAT_GameCommandParam1
                    = DAT_TileMapState::instance.DAT_ClickedTileY * 8 + 4;
                DAT_GameSynchronyState::instance.DAT_GameCommandParam2
                    = DAT_TileMapState::instance
                          .HeightLayer[DAT_ViewportRenderState::instance
                                           .translationMatrix[DAT_TileMapState::instance.DAT_ClickedTileY]
                                           .addXgetTile
                              + DAT_TileMapState::instance.DAT_ClickedTileX];
                DAT_GameSynchronyState::instance.DAT_GameCommandParam3 = Map::Units::UT_S_MANGONEL;
                MACRO_CALL_MEMBER(Synchrony::GameSynchronyState_Func::queueCommand, DAT_GameSynchronyState::ptr)(
                    GCT_SIEGE_TENT);
                return;
            }
            if (DAT_TileMapState::instance.currentMapperCommand == M_MAPPER_BALLISTA) {
                int const tile = DAT_ViewportRenderState::instance
                                     .translationMatrix[DAT_ViewportRenderState::instance.viewportState.mouseTileY]
                                     .addXgetTile
                    + DAT_ViewportRenderState::instance.viewportState.mouseTileX;
                int const tower = DAT_TileMapState::instance.BuildingLayer[tile];
                if (!DAT_MouseState::instance.draggingStopped) {
                    if (tower != 0
                        && DAT_BuildingsState::instance.buildings[tower].owner
                            == DAT_GameSynchronyState::instance.currentPlayerSlotID
                        && (DAT_BuildingsState::instance.buildings[tower].buildingType == Map::Buildings::BT_TOWER4
                            || DAT_BuildingsState::instance.buildings[tower].buildingType == Map::Buildings::BT_TOWER5)
                        && (DAT_TileMapState::instance.LogicLayer[tile] & Map::LogicHelpers::L_KEEP_NON_MANOR_HOUSE)
                            != 0
                        && DAT_TileMapState::instance.UnitLayer[tile] == 0
                        && DAT_BuildingsState::instance.buildings[tower].defensiveTowerEngineType == 0) {
                        MACRO_CALL_MEMBER(Rendering::ViewportRenderState_Func::createFloatingLayerElement,
                            DAT_ViewportRenderState::ptr)(IO::Graphics::GID_BODY_BALLISTA, 1, 0, 0, tile, 5);
                        return;
                    }
                    MACRO_CALL_MEMBER(Rendering::ViewportRenderState_Func::createFloatingLayerElement,
                        DAT_ViewportRenderState::ptr)(IO::Graphics::GID_BODY_BALLISTA, 1, 0, 0, tile, 0x100005);
                    return;
                }
                if (tower == 0) {
                    return;
                }
                if (DAT_BuildingsState::instance.buildings[tower].owner
                    != DAT_GameSynchronyState::instance.currentPlayerSlotID) {
                    return;
                }
                if (DAT_BuildingsState::instance.buildings[tower].buildingType != Map::Buildings::BT_TOWER4
                    && DAT_BuildingsState::instance.buildings[tower].buildingType != Map::Buildings::BT_TOWER5) {
                    return;
                }
                if ((DAT_TileMapState::instance.LogicLayer[tile] & Map::LogicHelpers::L_KEEP_NON_MANOR_HOUSE) == 0) {
                    return;
                }
                if (DAT_TileMapState::instance.UnitLayer[tile] != 0) {
                    return;
                }
                if (DAT_BuildingsState::instance.buildings[tower].defensiveTowerEngineType != 0) {
                    return;
                }
                if (!MACRO_CALL_MEMBER(Game::GameStateStructures_Func::checkRequiredResourcesForBuildingOrPlanToBuy,
                        DAT_GameState::ptr)(
                        M_MAPPER_BALLISTA, DAT_GameSynchronyState::instance.currentPlayerSlotID, TRUE)) {
                    return;
                }
                MACRO_CALL_MEMBER(UI::HoveredState_Func::createHoverStateElement, DAT_HoveredState::ptr)(
                    DAT_TileMapState::instance.DAT_ClickedTileX, DAT_TileMapState::instance.DAT_ClickedTileY,
                    DAT_TileMapState::instance.currentMapperCommand, DAT_TileMapState::instance.DAT_BuildingSize, 0);
                DAT_TileMapState::instance.DAT_ClickedTileX = DAT_BuildingsState::instance.buildings[tower].x + 2;
                DAT_TileMapState::instance.DAT_ClickedTileY = DAT_BuildingsState::instance.buildings[tower].y + 2;
                // the engine goes onto the tower; the command takes the middle of the tile in 1/8 tile units
                DAT_GameSynchronyState::instance.DAT_GameCommandParam0
                    = DAT_TileMapState::instance.DAT_ClickedTileX * 8 + 4;
                DAT_GameSynchronyState::instance.DAT_GameCommandParam1
                    = DAT_TileMapState::instance.DAT_ClickedTileY * 8 + 4;
                DAT_GameSynchronyState::instance.DAT_GameCommandParam2
                    = DAT_TileMapState::instance
                          .HeightLayer[DAT_ViewportRenderState::instance
                                           .translationMatrix[DAT_TileMapState::instance.DAT_ClickedTileY]
                                           .addXgetTile
                              + DAT_TileMapState::instance.DAT_ClickedTileX];
                DAT_GameSynchronyState::instance.DAT_GameCommandParam3 = Map::Units::UT_S_BALLISTA;
                MACRO_CALL_MEMBER(Synchrony::GameSynchronyState_Func::queueCommand, DAT_GameSynchronyState::ptr)(
                    GCT_SIEGE_TENT);
                return;
            }

            {
                // The flag arm and the brazier arm share these two locals: the original keeps the flag's frame,
                // animation and height in the brazier's cost slots. The block keeps them out of the scope of the
                // tail calls further down.
                int first;
                int second;
                if (DAT_TileMapState::instance.currentMapperCommand == M_MAPPER_FLAG_TYPE0
                    || DAT_TileMapState::instance.currentMapperCommand == M_MAPPER_FLAG_TYPE1
                    || DAT_TileMapState::instance.currentMapperCommand == M_MAPPER_FLAG_TYPE2
                    || DAT_TileMapState::instance.currentMapperCommand == M_MAPPER_FLAG_TYPE3) {
                    int const tile = DAT_ViewportRenderState::instance
                                         .translationMatrix[DAT_ViewportRenderState::instance.viewportState.mouseTileY]
                                         .addXgetTile
                        + DAT_ViewportRenderState::instance.viewportState.mouseTileX;
                    int offsetX;
                    int offsetY;
                    // first frame of the flag's animation and its image offset in pixels
                    switch (DAT_TileMapState::instance.currentMapperCommand) {
                    case M_MAPPER_FLAG_TYPE0:
                        first = 9;
                        offsetY = 7;
                        offsetX = 15;
                        break;
                    case M_MAPPER_FLAG_TYPE1:
                        first = 41;
                        offsetY = -2;
                        offsetX = 15;
                        break;
                    case M_MAPPER_FLAG_TYPE2:
                        first = 73;
                        offsetY = 6;
                        offsetX = 6;
                        break;
                    case M_MAPPER_FLAG_TYPE3:
                        first = 1;
                        offsetY = 7;
                        offsetX = 6;
                        break;
                    }
                    if (!DAT_MouseState::instance.draggingStopped) {
                        second = IO::Graphics::GID_ANIM_FLAGS;
                        if (DAT_TileMapState::instance.currentMapperCommand == M_MAPPER_FLAG_TYPE3) {
                            second = IO::Graphics::GID_ANIM_CRUSADER_FLAG;
                        }
                        if (MACRO_CALL_MEMBER(Map::TileMapState_Func::getTotalHeightAt, DAT_TileMapState::ptr)(
                                tile, DAT_GameSynchronyState::instance.currentPlayerSlotID)
                                >= 0
                            && (DAT_TileMapState::instance.MiscDisplayLayer[tile]
                                   & Map::LogicHelpers::MD_DECORATION_ENTITY)
                                == 0) {
                            MACRO_CALL_MEMBER(Rendering::ViewportRenderState_Func::createFloatingLayerElement,
                                DAT_ViewportRenderState::ptr)(
                                (IO::Graphics::GmID)second, first, offsetX, offsetY, tile, 13);
                            return;
                        }
                        MACRO_CALL_MEMBER(Rendering::ViewportRenderState_Func::createFloatingLayerElement,
                            DAT_ViewportRenderState::ptr)(
                            (IO::Graphics::GmID)second, first, offsetX, offsetY, tile, 0x18000d);
                        return;
                    }
                    second = MACRO_CALL_MEMBER(Map::TileMapState_Func::getTotalHeightAt, DAT_TileMapState::ptr)(
                        tile, DAT_GameSynchronyState::instance.currentPlayerSlotID);
                    if (second < 0) {
                        return;
                    }
                    if ((DAT_TileMapState::instance.MiscDisplayLayer[tile] & Map::LogicHelpers::MD_DECORATION_ENTITY)
                        != 0) {
                        return;
                    }
                    Map::Entities::EntityType entityType;
                    int x;
                    int y;
                    switch (DAT_TileMapState::instance.currentMapperCommand) {
                    case M_MAPPER_FLAG_TYPE0:
                        entityType = Map::Entities::ET_FLAG_1;
                        x = DAT_TileMapState::instance.DAT_ClickedTileX * 8;
                        y = DAT_TileMapState::instance.DAT_ClickedTileY * 8;
                        MACRO_CALL_MEMBER(Audio::SFX::SFXState_Func::playSFXAtLocation, DAT_SFXState::ptr)(
                            DAT_TileMapState::instance.DAT_ClickedTileX, DAT_TileMapState::instance.DAT_ClickedTileY,
                            DE::SHCDE::FX_SMALL_FLAG);
                        break;
                    case M_MAPPER_FLAG_TYPE1:
                        x = DAT_TileMapState::instance.DAT_ClickedTileX * 8;
                        y = DAT_TileMapState::instance.DAT_ClickedTileY * 8;
                        MACRO_CALL_MEMBER(Audio::SFX::SFXState_Func::playSFXAtLocation, DAT_SFXState::ptr)(
                            DAT_TileMapState::instance.DAT_ClickedTileX, DAT_TileMapState::instance.DAT_ClickedTileY,
                            DE::SHCDE::FX_LARGE_FLAG);
                        entityType = Map::Entities::ET_FLAG_4;
                        break;
                    case M_MAPPER_FLAG_TYPE2:
                        entityType = Map::Entities::ET_FLAG_2;
                        x = DAT_TileMapState::instance.DAT_ClickedTileX * 8;
                        y = DAT_TileMapState::instance.DAT_ClickedTileY * 8;
                        MACRO_CALL_MEMBER(Audio::SFX::SFXState_Func::playSFXAtLocation, DAT_SFXState::ptr)(
                            DAT_TileMapState::instance.DAT_ClickedTileX, DAT_TileMapState::instance.DAT_ClickedTileY,
                            DE::SHCDE::FX_SMALL_FLAG);
                        break;
                    case M_MAPPER_FLAG_TYPE3:
                        entityType = Map::Entities::ET_FLAG_3;
                        x = DAT_TileMapState::instance.DAT_ClickedTileX * 8;
                        y = DAT_TileMapState::instance.DAT_ClickedTileY * 8;
                        MACRO_CALL_MEMBER(Audio::SFX::SFXState_Func::playSFXAtLocation, DAT_SFXState::ptr)(
                            DAT_TileMapState::instance.DAT_ClickedTileX, DAT_TileMapState::instance.DAT_ClickedTileY,
                            DE::SHCDE::FX_SMALL_FLAG);
                        break;
                    }
                    MACRO_CALL_MEMBER(UI::HoveredState_Func::createHoverStateElement, DAT_HoveredState::ptr)(
                        DAT_TileMapState::instance.DAT_ClickedTileX, DAT_TileMapState::instance.DAT_ClickedTileY,
                        DAT_TileMapState::instance.currentMapperCommand, DAT_TileMapState::instance.DAT_BuildingSize,
                        0);
                    DAT_GameSynchronyState::instance.DAT_GameCommandParam3 = second;
                    DAT_GameSynchronyState::instance.DAT_GameCommandParam5
                        = DAT_GameSynchronyState::instance.currentPlayerSlotID;
                    DAT_GameSynchronyState::instance.DAT_GameCommandParam4 = entityType;
                    DAT_GameSynchronyState::instance.DAT_GameCommandParam0
                        = DAT_GameSynchronyState::instance.currentPlayerSlotID;
                    DAT_GameSynchronyState::instance.DAT_GameCommandParam1 = x;
                    DAT_GameSynchronyState::instance.DAT_GameCommandParam2 = y;
                    MACRO_CALL_MEMBER(Synchrony::GameSynchronyState_Func::queueCommand, DAT_GameSynchronyState::ptr)(
                        GCT_SPAWN_ENTITY);
                    return;
                }

                if (DAT_TileMapState::instance.currentMapperCommand == M_MAPPER_HEADS) {
                    int const tile = DAT_ViewportRenderState::instance
                                         .translationMatrix[DAT_ViewportRenderState::instance.viewportState.mouseTileY]
                                         .addXgetTile
                        + DAT_ViewportRenderState::instance.viewportState.mouseTileX;
                    int const frame = DAT_TileMapState::instance.decorationVariantIndex + 1;
                    if (!DAT_MouseState::instance.draggingStopped) {
                        if (MACRO_CALL_MEMBER(Map::TileMapState_Func::getTotalHeightAt, DAT_TileMapState::ptr)(
                                tile, DAT_GameSynchronyState::instance.currentPlayerSlotID)
                                >= 0
                            && (DAT_TileMapState::instance.MiscDisplayLayer[tile]
                                   & Map::LogicHelpers::MD_DECORATION_ENTITY)
                                == 0) {
                            MACRO_CALL_MEMBER(Rendering::ViewportRenderState_Func::createFloatingLayerElement,
                                DAT_ViewportRenderState::ptr)(IO::Graphics::GID_ANIM_HEADS, frame, 15, 7, tile, 29);
                            return;
                        }
                        MACRO_CALL_MEMBER(Rendering::ViewportRenderState_Func::createFloatingLayerElement,
                            DAT_ViewportRenderState::ptr)(IO::Graphics::GID_ANIM_HEADS, frame, 15, 7, tile, 0x18001d);
                        return;
                    }
                    int const height = MACRO_CALL_MEMBER(Map::TileMapState_Func::getTotalHeightAt,
                        DAT_TileMapState::ptr)(tile, DAT_GameSynchronyState::instance.currentPlayerSlotID);
                    if (height < 0) {
                        return;
                    }
                    if ((DAT_TileMapState::instance.MiscDisplayLayer[tile] & Map::LogicHelpers::MD_DECORATION_ENTITY)
                        != 0) {
                        return;
                    }
                    int const y = DAT_TileMapState::instance.DAT_ClickedTileY * 8;
                    int const x = DAT_TileMapState::instance.DAT_ClickedTileX * 8;
                    MACRO_CALL_MEMBER(UI::HoveredState_Func::createHoverStateElement, DAT_HoveredState::ptr)(
                        DAT_TileMapState::instance.DAT_ClickedTileX, DAT_TileMapState::instance.DAT_ClickedTileY,
                        DAT_TileMapState::instance.currentMapperCommand,
                        DAT_TileMapState::instance.decorationVariantIndex, 0);
                    DAT_GameSynchronyState::instance.DAT_GameCommandParam5
                        = DAT_TileMapState::instance.decorationVariantIndex;
                    DAT_GameSynchronyState::instance.DAT_GameCommandParam0
                        = DAT_GameSynchronyState::instance.currentPlayerSlotID;
                    DAT_GameSynchronyState::instance.DAT_GameCommandParam4 = Map::Entities::ET_HEADS_ON_SPIKES;
                    DAT_GameSynchronyState::instance.DAT_GameCommandParam1 = x;
                    DAT_GameSynchronyState::instance.DAT_GameCommandParam2 = y;
                    DAT_GameSynchronyState::instance.DAT_GameCommandParam3 = height;
                    MACRO_CALL_MEMBER(Synchrony::GameSynchronyState_Func::queueCommand, DAT_GameSynchronyState::ptr)(
                        GCT_SPAWN_ENTITY);
                    // the next head is one of the 7 variants
                    DAT_TileMapState::instance.decorationVariantIndex = (int)SEC_RNG::instance.currentNumber1 % 7;
                    MACRO_CALL_MEMBER(Random::RNG_Func::nextRandomNumber1, SEC_RNG::ptr)();
                    return;
                }

                if (DAT_TileMapState::instance.currentMapperCommand == M_MAPPER_BRAZIER) {
                    int const tile = DAT_ViewportRenderState::instance
                                         .translationMatrix[DAT_ViewportRenderState::instance.viewportState.mouseTileY]
                                         .addXgetTile
                        + DAT_ViewportRenderState::instance.viewportState.mouseTileX;
                    BOOLEnum canAfford = TRUE;
                    if (DAT_GameCore::instance.gameMode_2 == Game::GM_SIEGE_THAT) {
                        MACRO_CALL_MEMBER(Map::Buildings::BuildingsState_Func::getBuildingCost,
                            DAT_BuildingsState::ptr)(M_MAPPER_BRAZIER, &first, &second);
                        if (second > DAT_GameState::instance
                                .playerDataArray[DAT_GameSynchronyState::instance.currentPlayerSlotID]
                                .startResources[Game::Resources::RT_GOLD]) {
                            canAfford = FALSE;
                        }
                    }
                    if (!DAT_MouseState::instance.draggingStopped) {
                        if (MACRO_CALL_MEMBER(Map::TileMapState_Func::getHeightAtTileIncludingOwnersBuildings,
                                DAT_TileMapState::ptr)(tile, DAT_GameSynchronyState::instance.currentPlayerSlotID)
                                != 0
                            && canAfford) {
                            MACRO_CALL_MEMBER(Rendering::ViewportRenderState_Func::createFloatingLayerElement,
                                DAT_ViewportRenderState::ptr)(IO::Graphics::GID_BODY_BRAZIER, 1, 15, 7, tile, 29);
                            return;
                        }
                        MACRO_CALL_MEMBER(Rendering::ViewportRenderState_Func::createFloatingLayerElement,
                            DAT_ViewportRenderState::ptr)(IO::Graphics::GID_BODY_BRAZIER, 1, 15, 7, tile, 0x10001d);
                        return;
                    }
                    if (MACRO_CALL_MEMBER(Map::TileMapState_Func::getHeightAtTileIncludingOwnersBuildings,
                            DAT_TileMapState::ptr)(tile, DAT_GameSynchronyState::instance.currentPlayerSlotID)
                        == 0) {
                        return;
                    }
                    if (!canAfford) {
                        return;
                    }
                    MACRO_CALL_MEMBER(UI::HoveredState_Func::createHoverStateElement, DAT_HoveredState::ptr)(
                        DAT_TileMapState::instance.DAT_ClickedTileX, DAT_TileMapState::instance.DAT_ClickedTileY,
                        DAT_TileMapState::instance.currentMapperCommand, DAT_TileMapState::instance.DAT_BuildingSize,
                        0);
                    // in 1/8 tile units, shifted by 7/8 of a tile depending on the map orientation
                    int x = DAT_TileMapState::instance.DAT_ClickedTileX * 8;
                    int y = DAT_TileMapState::instance.DAT_ClickedTileY * 8;
                    int const height
                        = MACRO_CALL_MEMBER(Map::TileMapState_Func::getTotalHeightAtTile, DAT_TileMapState::ptr)(tile);
                    switch (DAT_TileMapState::instance.mapOrientation) {
                    case Map::Enums::MO_EAST:
                        x += 7;
                        break;
                    case Map::Enums::MO_SOUTH:
                        x += 7;
                        y += 7;
                        break;
                    case Map::Enums::MO_WEST:
                        y += 7;
                        break;
                    }
                    DAT_GameSynchronyState::instance.DAT_GameCommandParam0
                        = DAT_GameSynchronyState::instance.currentPlayerSlotID;
                    DAT_GameSynchronyState::instance.DAT_GameCommandParam3 = height;
                    DAT_GameSynchronyState::instance.DAT_GameCommandParam4 = Map::Entities::ET_BRAZIER;
                    DAT_GameSynchronyState::instance.DAT_GameCommandParam1 = x;
                    DAT_GameSynchronyState::instance.DAT_GameCommandParam2 = y;
                    MACRO_CALL_MEMBER(Synchrony::GameSynchronyState_Func::queueCommand, DAT_GameSynchronyState::ptr)(
                        GCT_SPAWN_ENTITY);
                    return;
                }
            }
            if (DAT_TileMapState::instance.currentMapperCommand == M_MAPPER_PLACE_ASSEMBLY_POINT1
                || DAT_TileMapState::instance.currentMapperCommand == M_MAPPER_PLACE_ASSEMBLY_POINT2
                || DAT_TileMapState::instance.currentMapperCommand == M_MAPPER_PLACE_ASSEMBLY_POINT3
                || DAT_TileMapState::instance.currentMapperCommand == M_MAPPER_PLACE_ASSEMBLY_POINT4
                || DAT_TileMapState::instance.currentMapperCommand == M_MAPPER_PLACE_ASSEMBLY_POINT5
                || DAT_TileMapState::instance.currentMapperCommand == M_MAPPER_PLACE_ASSEMBLY_POINT6
                || DAT_TileMapState::instance.currentMapperCommand == M_MAPPER_PLACE_ASSEMBLY_POINT7) {
                MACRO_CALL_MEMBER(Map::Buildings::BuildingsState_Func::createEntityForAssemblyPointsForActiveTabType,
                    DAT_BuildingsState::ptr)();
                int const tile
                    = DAT_ViewportRenderState::instance.translationMatrix[DAT_TileMapState::instance.DAT_ClickedTileY]
                          .addXgetTile
                    + DAT_TileMapState::instance.DAT_ClickedTileX;
                int const buildingID
                    = DAT_GameState::instance.playerDataArray[DAT_GameSynchronyState::instance.currentPlayerSlotID]
                          .buildingEntryInfos[Game::Player::Enums::BEIE_BARRACKS]
                          .id;
                BOOLEnum reachable = TRUE;
                if (buildingID <= 0) {
                    reachable = FALSE;
                } else {
                    int const fromTile
                        = DAT_GameState::instance.playerDataArray[DAT_GameSynchronyState::instance.currentPlayerSlotID]
                              .barracksParadegroundLocations[0][0]
                              .x
                        + DAT_ViewportRenderState::instance
                              .translationMatrix[DAT_GameState::instance
                                      .playerDataArray[DAT_GameSynchronyState::instance.currentPlayerSlotID]
                                      .barracksParadegroundLocations[0][0]
                                      .y]
                              .addXgetTile;
                    if (!MACRO_CALL_MEMBER(
                            Map::Navigation::PathFindingState_Func::calculateCanPlayerUnitsNavigateToAreaFromArea,
                            DAT_PathFindingState::ptr)(DAT_GameSynchronyState::instance.currentPlayerSlotID,
                            DAT_TileMapState::instance.PathConnectionLayer[fromTile],
                            DAT_TileMapState::instance.PathConnectionLayer[tile], 0)) {
                        reachable = FALSE;
                    }
                    if (DAT_TileMapState::instance.BuildingLayer[tile] == buildingID) {
                        reachable = TRUE;
                    }
                }
                if (!DAT_MouseState::instance.draggingStopped) {
                    if (reachable) {
                        MACRO_CALL_MEMBER(Rendering::ViewportRenderState_Func::createFloatingLayerElement,
                            DAT_ViewportRenderState::ptr)(IO::Graphics::GID_FLOATS_NEW, 97, 15, 7, tile, 13);
                        return;
                    }
                    MACRO_CALL_MEMBER(Rendering::ViewportRenderState_Func::createFloatingLayerElement,
                        DAT_ViewportRenderState::ptr)(IO::Graphics::GID_FLOATS_NEW, 97, 15, 7, tile, 0x18000d);
                    return;
                }
                if (!reachable) {
                    return;
                }
                // the assembly point number: barracks 0.., mercenary post 10.., engineer's guild 20.., tunneler's guild
                // 30, cathedral 40
                DAT_GameSynchronyState::instance.DAT_GameCommandParam0
                    = DAT_TileMapState::instance.currentMapperCommand - M_MAPPER_PLACE_ASSEMBLY_POINT1;
                DAT_GameSynchronyState::instance.DAT_GameCommandParam1 = DAT_TileMapState::instance.DAT_ClickedTileX;
                DAT_GameSynchronyState::instance.DAT_GameCommandParam2 = DAT_TileMapState::instance.DAT_ClickedTileY;
                MACRO_CALL_MEMBER(Synchrony::GameSynchronyState_Func::queueCommand, DAT_GameSynchronyState::ptr)(
                    GCT_SET_ASSEMBLY_POINT);
                DAT_TileMapState::instance.currentMapperCommand = M_MAPPER_NULL;
                return;
            }
            if (DAT_TileMapState::instance.currentMapperCommand == M_MAPPER_PLACE_ASSEMBLY_POINTM1
                || DAT_TileMapState::instance.currentMapperCommand == M_MAPPER_PLACE_ASSEMBLY_POINTM2
                || DAT_TileMapState::instance.currentMapperCommand == M_MAPPER_PLACE_ASSEMBLY_POINTM3
                || DAT_TileMapState::instance.currentMapperCommand == M_MAPPER_PLACE_ASSEMBLY_POINTM4
                || DAT_TileMapState::instance.currentMapperCommand == M_MAPPER_PLACE_ASSEMBLY_POINTM5
                || DAT_TileMapState::instance.currentMapperCommand == M_MAPPER_PLACE_ASSEMBLY_POINTM6
                || DAT_TileMapState::instance.currentMapperCommand == M_MAPPER_PLACE_ASSEMBLY_POINTM7) {
                MACRO_CALL_MEMBER(Map::Buildings::BuildingsState_Func::createEntityForAssemblyPointsForActiveTabType,
                    DAT_BuildingsState::ptr)();
                int const tile
                    = DAT_ViewportRenderState::instance.translationMatrix[DAT_TileMapState::instance.DAT_ClickedTileY]
                          .addXgetTile
                    + DAT_TileMapState::instance.DAT_ClickedTileX;
                int const buildingID
                    = DAT_GameState::instance.playerDataArray[DAT_GameSynchronyState::instance.currentPlayerSlotID]
                          .buildingEntryInfos[Game::Player::Enums::BEIE_MERCENARYPOST]
                          .id;
                BOOLEnum reachable = TRUE;
                if (buildingID <= 0) {
                    reachable = FALSE;
                } else {
                    int const fromTile
                        = DAT_GameState::instance.playerDataArray[DAT_GameSynchronyState::instance.currentPlayerSlotID]
                              .structure.mercenaryOutpostCampgroundLocations[0][0][0]
                              .x
                        + DAT_ViewportRenderState::instance
                              .translationMatrix[DAT_GameState::instance
                                      .playerDataArray[DAT_GameSynchronyState::instance.currentPlayerSlotID]
                                      .structure.mercenaryOutpostCampgroundLocations[0][0][0]
                                      .y]
                              .addXgetTile;
                    if (!MACRO_CALL_MEMBER(
                            Map::Navigation::PathFindingState_Func::calculateCanPlayerUnitsNavigateToAreaFromArea,
                            DAT_PathFindingState::ptr)(DAT_GameSynchronyState::instance.currentPlayerSlotID,
                            DAT_TileMapState::instance.PathConnectionLayer[fromTile],
                            DAT_TileMapState::instance.PathConnectionLayer[tile], 0)) {
                        reachable = FALSE;
                    }
                    if (DAT_TileMapState::instance.BuildingLayer[tile] == buildingID) {
                        reachable = TRUE;
                    }
                }
                if (!DAT_MouseState::instance.draggingStopped) {
                    if (reachable) {
                        MACRO_CALL_MEMBER(Rendering::ViewportRenderState_Func::createFloatingLayerElement,
                            DAT_ViewportRenderState::ptr)(IO::Graphics::GID_FLOATS_NEW, 97, 15, 7, tile, 13);
                        return;
                    }
                    MACRO_CALL_MEMBER(Rendering::ViewportRenderState_Func::createFloatingLayerElement,
                        DAT_ViewportRenderState::ptr)(IO::Graphics::GID_FLOATS_NEW, 97, 15, 7, tile, 0x18000d);
                    return;
                }
                if (!reachable) {
                    return;
                }
                DAT_GameSynchronyState::instance.DAT_GameCommandParam0
                    = DAT_TileMapState::instance.currentMapperCommand - M_MAPPER_PLACE_ASSEMBLY_POINTM1 + 10;
                DAT_GameSynchronyState::instance.DAT_GameCommandParam1 = DAT_TileMapState::instance.DAT_ClickedTileX;
                DAT_GameSynchronyState::instance.DAT_GameCommandParam2 = DAT_TileMapState::instance.DAT_ClickedTileY;
                MACRO_CALL_MEMBER(Synchrony::GameSynchronyState_Func::queueCommand, DAT_GameSynchronyState::ptr)(
                    GCT_SET_ASSEMBLY_POINT);
                DAT_TileMapState::instance.currentMapperCommand = M_MAPPER_NULL;
                return;
            }
            if (DAT_TileMapState::instance.currentMapperCommand == M_MAPPER_PLACE_ASSEMBLY_POINTE1
                || DAT_TileMapState::instance.currentMapperCommand == M_MAPPER_PLACE_ASSEMBLY_POINTE2) {
                MACRO_CALL_MEMBER(Map::Buildings::BuildingsState_Func::createEntityForAssemblyPointsForActiveTabType,
                    DAT_BuildingsState::ptr)();
                int const tile
                    = DAT_ViewportRenderState::instance.translationMatrix[DAT_TileMapState::instance.DAT_ClickedTileY]
                          .addXgetTile
                    + DAT_TileMapState::instance.DAT_ClickedTileX;
                int const buildingID
                    = DAT_GameState::instance.playerDataArray[DAT_GameSynchronyState::instance.currentPlayerSlotID]
                          .buildingEntryInfos[Game::Player::Enums::BEIE_ENGINEERSGUILD]
                          .id;
                BOOLEnum reachable = TRUE;
                if (buildingID <= 0) {
                    reachable = FALSE;
                } else {
                    int const fromTile
                        = DAT_GameState::instance.playerDataArray[DAT_GameSynchronyState::instance.currentPlayerSlotID]
                              .engineersParadegroundLocations[0]
                              .x
                        + DAT_ViewportRenderState::instance
                              .translationMatrix[DAT_GameState::instance
                                      .playerDataArray[DAT_GameSynchronyState::instance.currentPlayerSlotID]
                                      .engineersParadegroundLocations[0]
                                      .y]
                              .addXgetTile;
                    if (!MACRO_CALL_MEMBER(
                            Map::Navigation::PathFindingState_Func::calculateCanPlayerUnitsNavigateToAreaFromArea,
                            DAT_PathFindingState::ptr)(DAT_GameSynchronyState::instance.currentPlayerSlotID,
                            DAT_TileMapState::instance.PathConnectionLayer[fromTile],
                            DAT_TileMapState::instance.PathConnectionLayer[tile], 0)) {
                        reachable = FALSE;
                    }
                    if (DAT_TileMapState::instance.BuildingLayer[tile] == buildingID) {
                        reachable = TRUE;
                    }
                }
                if (!DAT_MouseState::instance.draggingStopped) {
                    if (reachable) {
                        MACRO_CALL_MEMBER(Rendering::ViewportRenderState_Func::createFloatingLayerElement,
                            DAT_ViewportRenderState::ptr)(IO::Graphics::GID_FLOATS_NEW, 97, 15, 7, tile, 13);
                        return;
                    }
                    MACRO_CALL_MEMBER(Rendering::ViewportRenderState_Func::createFloatingLayerElement,
                        DAT_ViewportRenderState::ptr)(IO::Graphics::GID_FLOATS_NEW, 97, 15, 7, tile, 0x18000d);
                    return;
                }
                if (!reachable) {
                    return;
                }
                DAT_GameSynchronyState::instance.DAT_GameCommandParam0
                    = DAT_TileMapState::instance.currentMapperCommand - M_MAPPER_PLACE_ASSEMBLY_POINTE1 + 20;
                DAT_GameSynchronyState::instance.DAT_GameCommandParam1 = DAT_TileMapState::instance.DAT_ClickedTileX;
                DAT_GameSynchronyState::instance.DAT_GameCommandParam2 = DAT_TileMapState::instance.DAT_ClickedTileY;
                MACRO_CALL_MEMBER(Synchrony::GameSynchronyState_Func::queueCommand, DAT_GameSynchronyState::ptr)(
                    GCT_SET_ASSEMBLY_POINT);
                DAT_TileMapState::instance.currentMapperCommand = M_MAPPER_NULL;
                return;
            }
            if (DAT_TileMapState::instance.currentMapperCommand == M_MAPPER_PLACE_ASSEMBLY_POINTT1) {
                MACRO_CALL_MEMBER(Map::Buildings::BuildingsState_Func::createEntityForAssemblyPointsForActiveTabType,
                    DAT_BuildingsState::ptr)();
                int const tile
                    = DAT_ViewportRenderState::instance.translationMatrix[DAT_TileMapState::instance.DAT_ClickedTileY]
                          .addXgetTile
                    + DAT_TileMapState::instance.DAT_ClickedTileX;
                int const buildingID
                    = DAT_GameState::instance.playerDataArray[DAT_GameSynchronyState::instance.currentPlayerSlotID]
                          .buildingEntryInfos[Game::Player::Enums::BEIE_TUNNELERSGUILD]
                          .id;
                BOOLEnum reachable = TRUE;
                if (buildingID <= 0) {
                    reachable = FALSE;
                } else {
                    int const fromTile
                        = DAT_GameState::instance.playerDataArray[DAT_GameSynchronyState::instance.currentPlayerSlotID]
                              .tunnelersGuildParadegroundLocations[0]
                              .x
                        + DAT_ViewportRenderState::instance
                              .translationMatrix[DAT_GameState::instance
                                      .playerDataArray[DAT_GameSynchronyState::instance.currentPlayerSlotID]
                                      .tunnelersGuildParadegroundLocations[0]
                                      .y]
                              .addXgetTile;
                    if (!MACRO_CALL_MEMBER(
                            Map::Navigation::PathFindingState_Func::calculateCanPlayerUnitsNavigateToAreaFromArea,
                            DAT_PathFindingState::ptr)(DAT_GameSynchronyState::instance.currentPlayerSlotID,
                            DAT_TileMapState::instance.PathConnectionLayer[fromTile],
                            DAT_TileMapState::instance.PathConnectionLayer[tile], 0)) {
                        reachable = FALSE;
                    }
                    if (DAT_TileMapState::instance.BuildingLayer[tile] == buildingID) {
                        reachable = TRUE;
                    }
                }
                if (!DAT_MouseState::instance.draggingStopped) {
                    if (reachable) {
                        MACRO_CALL_MEMBER(Rendering::ViewportRenderState_Func::createFloatingLayerElement,
                            DAT_ViewportRenderState::ptr)(IO::Graphics::GID_FLOATS_NEW, 97, 15, 7, tile, 13);
                        return;
                    }
                    MACRO_CALL_MEMBER(Rendering::ViewportRenderState_Func::createFloatingLayerElement,
                        DAT_ViewportRenderState::ptr)(IO::Graphics::GID_FLOATS_NEW, 97, 15, 7, tile, 0x18000d);
                    return;
                }
                if (!reachable) {
                    return;
                }
                DAT_GameSynchronyState::instance.DAT_GameCommandParam0 = 30;
                DAT_GameSynchronyState::instance.DAT_GameCommandParam1 = DAT_TileMapState::instance.DAT_ClickedTileX;
                DAT_GameSynchronyState::instance.DAT_GameCommandParam2 = DAT_TileMapState::instance.DAT_ClickedTileY;
                MACRO_CALL_MEMBER(Synchrony::GameSynchronyState_Func::queueCommand, DAT_GameSynchronyState::ptr)(
                    GCT_SET_ASSEMBLY_POINT);
                DAT_TileMapState::instance.currentMapperCommand = M_MAPPER_NULL;
                return;
            }
            if (DAT_TileMapState::instance.currentMapperCommand == M_MAPPER_PLACE_ASSEMBLY_POINTK1) {
                MACRO_CALL_MEMBER(Map::Buildings::BuildingsState_Func::createEntityForAssemblyPointsForActiveTabType,
                    DAT_BuildingsState::ptr)();
                int const tile
                    = DAT_ViewportRenderState::instance.translationMatrix[DAT_TileMapState::instance.DAT_ClickedTileY]
                          .addXgetTile
                    + DAT_TileMapState::instance.DAT_ClickedTileX;
                int const fromTile = DAT_ViewportRenderState::instance
                                         .translationMatrix[DAT_GameState::instance
                                                 .playerDataArray[DAT_GameSynchronyState::instance.currentPlayerSlotID]
                                                 .buildingEntryInfos[Game::Player::Enums::BEIE_CAMPGROUND]
                                                 .yEntry]
                                         .addXgetTile
                    + DAT_GameState::instance.playerDataArray[DAT_GameSynchronyState::instance.currentPlayerSlotID]
                          .buildingEntryInfos[Game::Player::Enums::BEIE_CAMPGROUND]
                          .xEntry;
                BOOLEnum reachable = TRUE;
                if (!MACRO_CALL_MEMBER(
                        Map::Navigation::PathFindingState_Func::calculateCanPlayerUnitsNavigateToAreaFromArea,
                        DAT_PathFindingState::ptr)(DAT_GameSynchronyState::instance.currentPlayerSlotID,
                        DAT_TileMapState::instance.PathConnectionLayer[fromTile],
                        DAT_TileMapState::instance.PathConnectionLayer[tile], 0)) {
                    reachable = FALSE;
                }
                if (DAT_BuildingsState::instance.buildings[DAT_TileMapState::instance.BuildingLayer[tile]].buildingType
                    == Map::Buildings::BT_CATHEDRAL) {
                    reachable = TRUE;
                }
                if (!DAT_MouseState::instance.draggingStopped) {
                    if (reachable) {
                        MACRO_CALL_MEMBER(Rendering::ViewportRenderState_Func::createFloatingLayerElement,
                            DAT_ViewportRenderState::ptr)(IO::Graphics::GID_FLOATS_NEW, 97, 15, 7, tile, 13);
                        return;
                    }
                    MACRO_CALL_MEMBER(Rendering::ViewportRenderState_Func::createFloatingLayerElement,
                        DAT_ViewportRenderState::ptr)(IO::Graphics::GID_FLOATS_NEW, 97, 15, 7, tile, 0x18000d);
                    return;
                }
                if (!reachable) {
                    return;
                }
                DAT_GameSynchronyState::instance.DAT_GameCommandParam0 = 40;
                DAT_GameSynchronyState::instance.DAT_GameCommandParam1 = DAT_TileMapState::instance.DAT_ClickedTileX;
                DAT_GameSynchronyState::instance.DAT_GameCommandParam2 = DAT_TileMapState::instance.DAT_ClickedTileY;
                MACRO_CALL_MEMBER(Synchrony::GameSynchronyState_Func::queueCommand, DAT_GameSynchronyState::ptr)(
                    GCT_SET_ASSEMBLY_POINT);
                DAT_TileMapState::instance.currentMapperCommand = M_MAPPER_NULL;
                return;
            }

            if (DAT_TileMapState::instance.currentMapperCommand >= M_MAPPER_PEOPLE_ARCHERS
                && DAT_TileMapState::instance.currentMapperCommand <= M_MAPPER_PEOPLE_TUNNELERS) {
                MACRO_CALL(UI::Actions_Func::PlaceUnit)();
                return;
            }
            if (DAT_TileMapState::instance.currentMapperCommand >= M_MAPPER_PEOPLE_ARAB_BOW
                && DAT_TileMapState::instance.currentMapperCommand <= M_MAPPER_PEOPLE_ARAB_BALLISTA) {
                MACRO_CALL(UI::Actions_Func::PlaceUnit)();
                return;
            }

            DAT_TileMapState::instance.DAT_ClickedTileX = DAT_ViewportRenderState::instance.viewportState.mouseTileX
                - (int)DAT_TileMapState::instance.DAT_BuildingSize / 2;
            DAT_TileMapState::instance.DAT_ClickedTileY = DAT_ViewportRenderState::instance.viewportState.mouseTileY
                - (int)DAT_TileMapState::instance.DAT_BuildingSize / 2;
            DAT_TileMapState::instance.DAT_TempBuildingRotation = 0;
            if (DAT_GameCore::instance.currentMenuViewType == UI::Enums::MVT_MAP_EDITOR_LANDSCAPING) {
                switch (DAT_TileMapState::instance.currentMapperCommand) {
                case M_MAPPER_KEEP3:
                    if (DAT_GameCore::instance.mapU2MiddleBytes[2] != 0) {
                        MACRO_CALL_MEMBER(Map::TileMapState_Func::checkBuildingCanBePlacedHere, DAT_TileMapState::ptr)(
                            DAT_GameSynchronyState::instance.currentPlayerSlotID,
                            DAT_TileMapState::instance.DAT_ClickedTileX, DAT_TileMapState::instance.DAT_ClickedTileY,
                            (MappersEnumShort)M_MAPPER_KEEP3, DAT_TileMapState::instance.DAT_BuildingSize);
                    }
                case M_MAPPER_KEEP2:
                    if (DAT_GameCore::instance.mapU2MiddleBytes[1] != 0) {
                        MACRO_CALL_MEMBER(Map::TileMapState_Func::checkBuildingCanBePlacedHere, DAT_TileMapState::ptr)(
                            DAT_GameSynchronyState::instance.currentPlayerSlotID,
                            DAT_TileMapState::instance.DAT_ClickedTileX, DAT_TileMapState::instance.DAT_ClickedTileY,
                            (MappersEnumShort)M_MAPPER_KEEP2, DAT_TileMapState::instance.DAT_BuildingSize);
                    }
                case M_MAPPER_KEEP1:
                    if (DAT_GameCore::instance.mapU2MiddleBytes[0] != 0) {
                        MACRO_CALL_MEMBER(Map::TileMapState_Func::checkBuildingCanBePlacedHere, DAT_TileMapState::ptr)(
                            DAT_GameSynchronyState::instance.currentPlayerSlotID,
                            DAT_TileMapState::instance.DAT_ClickedTileX, DAT_TileMapState::instance.DAT_ClickedTileY,
                            (MappersEnumShort)M_MAPPER_KEEP1, DAT_TileMapState::instance.DAT_BuildingSize);
                    }
                    break;
                default:
                    MACRO_CALL_MEMBER(Map::TileMapState_Func::checkBuildingCanBePlacedHere, DAT_TileMapState::ptr)(
                        DAT_GameSynchronyState::instance.currentPlayerSlotID,
                        DAT_TileMapState::instance.DAT_ClickedTileX, DAT_TileMapState::instance.DAT_ClickedTileY,
                        (MappersEnumShort)DAT_TileMapState::instance.currentMapperCommand,
                        DAT_TileMapState::instance.DAT_BuildingSize);
                    break;
                }
            } else {
                MACRO_CALL_MEMBER(Map::TileMapState_Func::checkBuildingCanBePlacedHere, DAT_TileMapState::ptr)(
                    DAT_GameSynchronyState::instance.currentPlayerSlotID, DAT_TileMapState::instance.DAT_ClickedTileX,
                    DAT_TileMapState::instance.DAT_ClickedTileY,
                    (MappersEnumShort)DAT_TileMapState::instance.currentMapperCommand,
                    DAT_TileMapState::instance.DAT_BuildingSize);
            }
            switch (DAT_TileMapState::instance.currentMapperCommand) {
            case M_MAPPER_FLETCHER:
            case M_MAPPER_BAKER:
            case M_MAPPER_BREWER:
            case M_MAPPER_POLETURNER:
            case M_MAPPER_BLACKSMITH:
            case M_MAPPER_ARMOURER:
            case M_MAPPER_TANNER:
                MACRO_CALL_MEMBER(Map::TileMapState_Func::determineBuildingPlacementRotation, DAT_TileMapState::ptr)(
                    DAT_TileMapState::instance.DAT_ClickedTileX, DAT_TileMapState::instance.DAT_ClickedTileY);
                break;
            case M_MAPPER_DRAWBRIDGE:
                MACRO_CALL_MEMBER(Map::TileMapState_Func::checkDrawbridgePlacement, DAT_TileMapState::ptr)(
                    DAT_TileMapState::instance.DAT_ClickedTileX, DAT_TileMapState::instance.DAT_ClickedTileY);
                break;
            }

            if (DAT_TileMapState::instance.currentMapperCommand == M_MAPPER_MOAT
                || DAT_TileMapState::instance.currentMapperCommand == M_MAPPER_ANTIMOAT
                || DAT_TileMapState::instance.currentMapperCommand == M_MAPPER_DUGMOAT
                || DAT_TileMapState::instance.currentMapperCommand == M_MAPPER_UNDUGMOAT) {
                // moats are dug with a 2 tile brush; the command below carries the same size
                DAT_TileMapState::instance.editorActiveBrush = 2;
                if (!MACRO_CALL_MEMBER(Rendering::ViewportRenderState_Func::xyAreValid, DAT_ViewportRenderState::ptr)(
                        DAT_ViewportRenderState::instance.viewportState.mouseTileX,
                        DAT_ViewportRenderState::instance.viewportState.mouseTileY)) {
                    return;
                }
                int const tile = DAT_ViewportRenderState::instance
                                     .translationMatrix[DAT_ViewportRenderState::instance.viewportState.mouseTileY]
                                     .addXgetTile
                    + DAT_ViewportRenderState::instance.viewportState.mouseTileX;
                if ((DAT_TileMapState::instance.currentMapperCommand == M_MAPPER_MOAT
                        || DAT_TileMapState::instance.currentMapperCommand == M_MAPPER_DUGMOAT)
                    && MACRO_CALL_MEMBER(Map::TileMapState_Func::getUnownedMoatCount, DAT_TileMapState::ptr)() < 15) {
                    DAT_TileMapState::instance.buildingPlacementFail = Map::Buildings::Enums::BPFS_BLOCKED;
                    MACRO_CALL_MEMBER(Map::TileMapState_Func::renderPreviewMapperWithBrush, DAT_TileMapState::ptr)(
                        DAT_ViewportRenderState::instance.viewportState.mouseTileX,
                        DAT_ViewportRenderState::instance.viewportState.mouseTileY,
                        DAT_TileMapState::instance.currentMapperCommand);
                    MACRO_CALL_MEMBER(UI::BottomLeftTextDisplayState_Func::setBottomLeftTextDisplayText,
                        DAT_BottomLeftTextDisplayState::ptr)(1, DE::SHCDE::TEXT_BUBBLE_HELP_TEXT, 333, 0, 100, 6000);
                    return;
                }
                if (DAT_MouseState::instance.leftClickState && tile != DAT_00b96110::instance) {
                    DAT_00b96110::instance = tile;
                } else if (!DAT_MouseState::instance.draggingStopped) {
                    MACRO_CALL_MEMBER(Map::TileMapState_Func::renderPreviewMapperWithBrush, DAT_TileMapState::ptr)(
                        DAT_ViewportRenderState::instance.viewportState.mouseTileX,
                        DAT_ViewportRenderState::instance.viewportState.mouseTileY,
                        DAT_TileMapState::instance.currentMapperCommand);
                    return;
                }
                if (MACRO_CALL_MEMBER(Map::Navigation::PathFindingState_Func::isSignPostWithinDistance,
                        DAT_PathFindingState::ptr)(DAT_ViewportRenderState::instance.viewportState.mouseTileX,
                        DAT_ViewportRenderState::instance.viewportState.mouseTileY,
                        DAT_GameState::instance.mapAndTime.unk_signpostDistance + 5)) {
                    MACRO_CALL_MEMBER(UI::BottomLeftTextDisplayState_Func::setBottomLeftTextDisplayText,
                        DAT_BottomLeftTextDisplayState::ptr)(1, DE::SHCDE::TEXT_PANEL_FEEDBACK, 21, 0, 100, 6000);
                    return;
                }
                if ((DAT_TileMapState::instance.currentMapperCommand == M_MAPPER_MOAT
                        || DAT_TileMapState::instance.currentMapperCommand == M_MAPPER_ANTIMOAT)
                    && !MACRO_CALL_MEMBER(Map::TileMapState_Func::isValidCastleSiteLocation, DAT_TileMapState::ptr)(
                        DAT_ViewportRenderState::instance.viewportState.mouseTileX,
                        DAT_ViewportRenderState::instance.viewportState.mouseTileY,
                        DAT_TileMapState::instance.currentMapperCommand)) {
                    return;
                }
                if (DAT_GameSynchronyState::instance.currentGameMode != Game::GM_SOLITARY
                    && DAT_GameSynchronyState::instance.currentGameMode != Game::GM_SKIRMISH_SINGLE_PLAYER) {
                    // online, at most one command every 200 ms
                    DWORD now = timeGetTime();
                    if (DAT_00b98450::instance == 0) {
                        now = timeGetTime();
                    } else if (now - DAT_00b98450::instance <= 200) {
                        return;
                    }
                    DAT_00b98450::instance = now;
                }
                DAT_GameSynchronyState::instance.DAT_GameCommandParam0
                    = DAT_ViewportRenderState::instance.viewportState.mouseTileX;
                DAT_GameSynchronyState::instance.DAT_GameCommandParam1
                    = DAT_ViewportRenderState::instance.viewportState.mouseTileY;
                DAT_GameSynchronyState::instance.DAT_GameCommandParam2 = 2;
                DAT_GameSynchronyState::instance.DAT_GameCommandParam3 = Map::LogicHelpers::L_MOAT;
                if (DAT_TileMapState::instance.currentMapperCommand == M_MAPPER_MOAT) {
                    // param4: 0 moat, 1 anti-moat, 2 dug moat, 3 undug moat
                    DAT_GameSynchronyState::instance.DAT_GameCommandParam4 = 0;
                    MACRO_CALL_MEMBER(Synchrony::GameSynchronyState_Func::queueCommand, DAT_GameSynchronyState::ptr)(
                        GCT_SET_TERRAIN);
                    return;
                }
                if (DAT_TileMapState::instance.currentMapperCommand == M_MAPPER_ANTIMOAT) {
                    DAT_GameSynchronyState::instance.DAT_GameCommandParam4 = 1;
                    MACRO_CALL_MEMBER(Synchrony::GameSynchronyState_Func::queueCommand, DAT_GameSynchronyState::ptr)(
                        GCT_SET_TERRAIN);
                    return;
                }
                if (DAT_TileMapState::instance.currentMapperCommand == M_MAPPER_DUGMOAT) {
                    DAT_GameSynchronyState::instance.DAT_GameCommandParam4 = 2;
                } else {
                    DAT_GameSynchronyState::instance.DAT_GameCommandParam4 = 3;
                }
                MACRO_CALL_MEMBER(Synchrony::GameSynchronyState_Func::queueCommand, DAT_GameSynchronyState::ptr)(
                    GCT_SET_TERRAIN);
                return;
            }

            if (DAT_TileMapState::instance.currentMapperCommand == M_MAPPER_PITCH_DITCH) {
                if (MACRO_CALL_MEMBER(Map::TileMapState_Func::countUnownedPitchDitches, DAT_TileMapState::ptr)() < 15) {
                    DAT_TileMapState::instance.buildingPlacementFail = Map::Buildings::Enums::BPFS_BLOCKED;
                    MACRO_CALL_MEMBER(UI::BottomLeftTextDisplayState_Func::setBottomLeftTextDisplayText,
                        DAT_BottomLeftTextDisplayState::ptr)(1, DE::SHCDE::TEXT_BUBBLE_HELP_TEXT, 333, 0, 100, 6000);
                }
            } else if (DAT_BuildingsState::instance.unknownCountdown01 < 3
                || (DAT_BuildingsState::instance.unknownCountdown01 <= 10
                       || DAT_TileMapState::instance.currentMapperCommand != M_MAPPER_CATAPULT
                           && DAT_TileMapState::instance.currentMapperCommand != M_MAPPER_TREBUCHET
                           && DAT_TileMapState::instance.currentMapperCommand != M_MAPPER_SIEGE_TOWER
                           && DAT_TileMapState::instance.currentMapperCommand != M_MAPPER_BATTERING_RAM
                           && DAT_TileMapState::instance.currentMapperCommand != M_MAPPER_PORTABLE_SHIELD
                           && DAT_TileMapState::instance.currentMapperCommand != M_MAPPER_ARAB_BALLISTA)
                    && DAT_TileMapState::instance.currentMapperCommand != M_MAPPER_TUNNEL_CONSTRUCTION
                    && DAT_BuildingsState::instance.unknownCountdown01 < 20) {
                DAT_TileMapState::instance.buildingPlacementFail = Map::Buildings::Enums::BPFS_BLOCKED;
                MACRO_CALL_MEMBER(UI::BottomLeftTextDisplayState_Func::setBottomLeftTextDisplayText,
                    DAT_BottomLeftTextDisplayState::ptr)(1, DE::SHCDE::TEXT_BUBBLE_HELP_TEXT, 333, 0, 100, 6000);
            }
            if (DAT_MouseState::instance.leftClickStart) {
                DAT_00b96110::instance = 0;
            }

            BOOLEnum place = FALSE;
            if (DAT_MouseState::instance.leftClickState
                && DAT_TileMapState::instance.buildingPlacementFail == Map::Buildings::Enums::BPFS_NONE
                && DAT_TileMapState::instance.currentMapperCommand == M_MAPPER_PITCH_DITCH) {
                if (DAT_GameSynchronyState::instance.currentGameMode != Game::GM_SOLITARY
                    && DAT_GameSynchronyState::instance.currentGameMode != Game::GM_SKIRMISH_SINGLE_PLAYER) {
                    // online, at most one command every 200 ms
                    DWORD now = timeGetTime();
                    if (DAT_00b98454::instance == 0) {
                        now = timeGetTime();
                    } else if (now - DAT_00b98454::instance <= 200) {
                        return;
                    }
                    DAT_00b98454::instance = now;
                }
                int const tile
                    = DAT_ViewportRenderState::instance.translationMatrix[DAT_TileMapState::instance.DAT_ClickedTileY]
                          .addXgetTile
                    + DAT_TileMapState::instance.DAT_ClickedTileX;
                if (DAT_00b96110::instance != tile) {
                    if (DAT_00b96110::instance == 0) {
                        MACRO_CALL_MEMBER(
                            Map::WallAndPitchState_Func::resetWallAndPitchState, DAT_WallAndPitchState::ptr)();
                    }
                    DAT_00b96110::instance = tile;
                    place = TRUE;
                }
            }
            if (!place) {
                if (!DAT_MouseState::instance.draggingStopped) {
                    if (DAT_TileMapState::instance.currentMapperCommand < M_MAPPER_CATAPULT
                        || DAT_TileMapState::instance.currentMapperCommand > M_MAPPER_PORTABLE_SHIELD
                            && DAT_TileMapState::instance.currentMapperCommand != M_MAPPER_ARAB_BALLISTA
                        || DAT_TileMapState::instance.buildingPlacementFail != Map::Buildings::Enums::BPFS_NONE) {
                        MACRO_CALL_MEMBER(Map::TileMapState_Func::setConstructionGFXLayerBasedOnPlacementChecks,
                            DAT_TileMapState::ptr)(DAT_TileMapState::instance.DAT_ClickedTileX,
                            DAT_TileMapState::instance.DAT_ClickedTileY,
                            (MappersEnumShort)DAT_TileMapState::instance.currentMapperCommand,
                            DAT_TileMapState::instance.DAT_BuildingSize);
                        return;
                    }
                    // siege engines preview their tent one tile diagonally off, with an image offset per map
                    // orientation
                    int offsetX = 0;
                    int offsetY = 0;
                    int x = DAT_TileMapState::instance.DAT_ClickedTileX;
                    int y = DAT_TileMapState::instance.DAT_ClickedTileY;
                    switch (DAT_TileMapState::instance.mapOrientation) {
                    case Map::Enums::MO_NORTH:
                        offsetX = 13;
                        ++x;
                        ++y;
                        offsetY = 2;
                        break;
                    case Map::Enums::MO_SOUTH:
                        offsetX = 13;
                        --x;
                        --y;
                        offsetY = -30;
                        break;
                    case Map::Enums::MO_EAST:
                        offsetX = 45;
                        --x;
                        ++y;
                        offsetY = -14;
                        break;
                    case Map::Enums::MO_WEST:
                        offsetX = -19;
                        ++x;
                        --y;
                        offsetY = -12;
                        break;
                    }
                    MACRO_CALL_MEMBER(Rendering::ViewportRenderState_Func::createFloatingLayerElement,
                        DAT_ViewportRenderState::ptr)(IO::Graphics::GID_BODY_TENT, 1, offsetX, offsetY,
                        DAT_ViewportRenderState::instance.translationMatrix[y].addXgetTile + x, 5);
                    return;
                }
                if (DAT_TileMapState::instance.buildingPlacementFail != Map::Buildings::Enums::BPFS_NONE) {
                    if (DAT_TileMapState::instance.buildingPlacementFailReason == Map::Buildings::BRE_UNKNOWN_1000) {
                        MACRO_CALL_MEMBER(UI::BottomLeftTextDisplayState_Func::setBottomLeftTextDisplayText,
                            DAT_BottomLeftTextDisplayState::ptr)(1, DE::SHCDE::TEXT_MISC2, 2, 0, 100, 6000);
                        return;
                    }
                    if (DAT_TileMapState::instance.buildingPlacementFailReason
                        != Map::Buildings::BFRE_DEFAULT_CANT_PLACE_THAT_THERE) {
                        MACRO_CALL_MEMBER(UI::BottomLeftTextDisplayState_Func::setBottomLeftTextDisplayText,
                            DAT_BottomLeftTextDisplayState::ptr)(1, DE::SHCDE::TEXT_PANEL_FEEDBACK,
                            DAT_TileMapState::instance.buildingPlacementFailReason, 0, 100, 6000);
                        MACRO_CALL(OpenSHC::UI::MenuItems::InGameMenu_Func::PlayPlacementWarning)(
                            (Map::Buildings::BuildingFailReasonEnum)
                                DAT_TileMapState::instance.buildingPlacementFailReason);
                        return;
                    }
                    if (DAT_TileMapState::instance.placementWarning != Map::Buildings::Enums::BPW_NONE) {
                        MACRO_CALL(OpenSHC::UI::MenuItems::InGameMenu_Func::PlayPlacementWarning)(
                            (Map::Buildings::BuildingFailReasonEnum)(Map::Buildings::BFRE_DEFAULT_CANT_PLACE_THAT_THERE1
                                - DAT_TileMapState::instance.placementWarning));
                        return;
                    }
                    if (DAT_TileMapState::instance.currentMapperCommand == M_MAPPER_PITCH_DITCH
                        && DAT_00b96110::instance != 0) {
                        return;
                    }
                    MACRO_CALL(OpenSHC::UI::MenuItems::InGameMenu_Func::PlayPlacementWarning)(
                        Map::Buildings::BFRE_DEFAULT_CANT_PLACE_THAT_THERE1);
                    return;
                }
            }

            if (!MACRO_CALL_MEMBER(Game::GameStateStructures_Func::checkRequiredResourcesForBuildingOrPlanToBuy,
                    DAT_GameState::ptr)(DAT_TileMapState::instance.currentMapperCommand,
                    DAT_GameSynchronyState::instance.currentPlayerSlotID, TRUE)) {
                return;
            }
            DAT_GameSynchronyState::instance.DAT_GameCommandParam0 = DAT_TileMapState::instance.DAT_ClickedTileX;
            DAT_GameSynchronyState::instance.DAT_GameCommandParam1 = DAT_TileMapState::instance.DAT_ClickedTileY;
            DAT_GameSynchronyState::instance.DAT_GameCommandParam2 = DAT_TileMapState::instance.currentMapperCommand;
            DAT_GameSynchronyState::instance.DAT_GameCommandParam3 = DAT_TileMapState::instance.DAT_BuildingSize;
            // gates take their variant: the main and inner gate the chosen one, the wooden and stone gates fixed values
            int rotation;
            if (DAT_TileMapState::instance.currentMapperCommand == M_MAPPER_GATE_MAIN) {
                rotation = DAT_TileMapState::instance.gateOrientationVariant;
            } else if (DAT_TileMapState::instance.currentMapperCommand == M_MAPPER_GATE_INNER) {
                rotation = DAT_TileMapState::instance.gateOrientationVariant;
            } else if (DAT_TileMapState::instance.currentMapperCommand == M_MAPPER_GATE_WOOD1A) {
                rotation = 0;
            } else if (DAT_TileMapState::instance.currentMapperCommand == M_MAPPER_GATE_WOOD1B) {
                rotation = 2;
            } else if (DAT_TileMapState::instance.currentMapperCommand == M_MAPPER_GATE_WOOD1C) {
                rotation = 4;
            } else if (DAT_TileMapState::instance.currentMapperCommand == M_MAPPER_GATE_WOOD1D) {
                rotation = 6;
            } else if (DAT_TileMapState::instance.currentMapperCommand == M_MAPPER_GATE_STONE1B) {
                rotation = 80;
            } else if (DAT_TileMapState::instance.currentMapperCommand == M_MAPPER_GATE_STONE1A) {
                rotation = 81;
            } else if (DAT_TileMapState::instance.currentMapperCommand == M_MAPPER_GATE_STONE2B) {
                rotation = 80;
            } else if (DAT_TileMapState::instance.currentMapperCommand == M_MAPPER_GATE_STONE2A) {
                rotation = 81;
            } else {
                rotation = DAT_TileMapState::instance.uiBuildingRotation;
            }
            DAT_GameSynchronyState::instance.DAT_GameCommandParam4 = rotation;
            MACRO_CALL_MEMBER(UI::HoveredState_Func::createHoverStateElement, DAT_HoveredState::ptr)(
                DAT_TileMapState::instance.DAT_ClickedTileX, DAT_TileMapState::instance.DAT_ClickedTileY,
                DAT_TileMapState::instance.currentMapperCommand, DAT_TileMapState::instance.DAT_BuildingSize, rotation);
            DAT_GameSynchronyState::instance.DAT_GameCommandParam5 = DAT_TribesState::instance.DAT_CurrentTribeID;
            MACRO_CALL_MEMBER(Synchrony::GameSynchronyState_Func::queueCommand, DAT_GameSynchronyState::ptr)(
                GCT_PLACE_BUILDING);
            switch (DAT_TileMapState::instance.currentMapperCommand) {
            case M_MAPPER_CATAPULT:
            case M_MAPPER_TREBUCHET:
            case M_MAPPER_SIEGE_TOWER:
            case M_MAPPER_BATTERING_RAM:
            case M_MAPPER_PORTABLE_SHIELD:
            case M_MAPPER_ARAB_BALLISTA:
                MACRO_CALL_MEMBER(Audio::SFX::SFXState_Func::playUnitSpeechEffect, DAT_SFXState::ptr)(21);
                DAT_TileMapState::instance.currentMapperCommand = M_MAPPER_NULL;
                break;
            case M_MAPPER_TUNNEL_CONSTRUCTION:
                DAT_TileMapState::instance.currentMapperCommand = M_MAPPER_NULL;
                break;
            case M_MAPPER_GARDEN1:
            case M_MAPPER_GARDEN2:
            case M_MAPPER_GARDEN3:
            case M_MAPPER_GARDEN4:
            case M_MAPPER_GARDEN5:
            case M_MAPPER_GARDEN6:
            case M_MAPPER_GARDEN7:
            case M_MAPPER_GARDEN8:
            case M_MAPPER_GARDEN9:
            case M_MAPPER_GARDEN10:
            case M_MAPPER_GARDEN11:
            case M_MAPPER_GARDEN12:
            case M_MAPPER_MAYPOLE:
            case M_MAPPER_STATUE1:
            case M_MAPPER_STATUE2:
            case M_MAPPER_STATUE3:
            case M_MAPPER_STATUE4:
            case M_MAPPER_STATUE5:
            case M_MAPPER_SHRINE1:
            case M_MAPPER_SHRINE2:
            case M_MAPPER_SHRINE3:
            case M_MAPPER_SHRINE4:
            case M_MAPPER_SHRINE5:
            case M_MAPPER_DANCING_BEAR:
            case M_MAPPER_POND1:
            case M_MAPPER_POND2_SMALL:
            case M_MAPPER_POND3_LARGE1:
            case M_MAPPER_POND4_LARGE2:
            case M_MAPPER_WELL:
                MACRO_CALL(OpenSHC::UI::MenuItems::InGameMenu_Func::SetTaxesSetting_unknown)(2);
                break;
            case M_MAPPER_GALLOWS:
            case M_MAPPER_STOCKS:
            case M_MAPPER_CESS_PIT1:
            case M_MAPPER_CESS_PIT2:
            case M_MAPPER_CESS_PIT3:
            case M_MAPPER_CESS_PIT4:
            case M_MAPPER_BURNING_STAKE:
            case M_MAPPER_GIBBET:
            case M_MAPPER_DUNGEON:
            case M_MAPPER_RACK_STRETCHING:
            case M_MAPPER_CHOPPING_BLOCK:
            case M_MAPPER_DUNKING_STOOL:
                MACRO_CALL(OpenSHC::UI::MenuItems::InGameMenu_Func::SetTaxesSetting_unknown)(3);
                break;
            }
        }

    }
}
}
