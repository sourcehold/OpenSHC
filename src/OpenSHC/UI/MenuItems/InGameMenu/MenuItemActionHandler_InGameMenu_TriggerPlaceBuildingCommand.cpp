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

        // No argument, as in the original: MSVC tail-calls a one-argument call by reusing the caller's own argument
        // slot, so with one the warning and scribe calls became jumps; the argument-free calls stay tail calls.
        // FUNCTION: STRONGHOLDCRUSADER 0x004451C0
        void InGameMenu::MenuItemActionHandler_InGameMenu_TriggerPlaceBuildingCommand()
        {
            if (DAT_GameSynchronyState.syncStatus != 0) {
                return;
            }
            if (DAT_GameSynchronyState.isSaveInProgress != 0) {
                return;
            }
            if (DAT_GameCore.gamePausedLogical != 0) {
                return;
            }
            DAT_TileMapState.DAT_BuildingSize
                = DAT_TileMapState.getBuildingSizeForCommandBuildingType(DAT_TileMapState.currentMapperCommand);
            if ((int)DAT_TileMapState.DAT_BuildingSize < 0) {
                DAT_TileMapState.DAT_BuildingSize = 0;
                return;
            }
            DAT_BottomLeftTextDisplayState.setBottomLeftTextDisplayText(
                2, -1, 0, DAT_TileMapState.currentMapperCommand, 50, -1);
            if (DAT_ViewportRenderState.viewportState.isMouseInViewport == 0) {
                return;
            }
            DAT_TileMapState.buildingPlacementFailReason = Map::Buildings::BFRE_DEFAULT_CANT_PLACE_THAT_THERE;
            if (DAT_TileMapState.flatViewToggleValue1) {
                DAT_ViewportRenderState.setupMouseTileXYFromFlatTile();
            } else {
                DAT_ViewportRenderState.setupMouseTileXY();
            }
            // The same two reads in both arms: the original saves ebp and edi before this test and restores them on the
            // scrolling return, which MSVC does only when both paths use them. The arms are merged afterwards.
            int clickedTileY;
            int clickedTileX;
            if (DAT_MouseState.leftClickStart) {
                clickedTileX = DAT_ViewportRenderState.viewportState.mouseTileX;
                clickedTileY = DAT_ViewportRenderState.viewportState.mouseTileY;
            } else {
                if (DAT_ScrollingHandler.isScrolling_0x0) {
                    return;
                }
                clickedTileX = DAT_ViewportRenderState.viewportState.mouseTileX;
                clickedTileY = DAT_ViewportRenderState.viewportState.mouseTileY;
            }
            DAT_TileMapState.DAT_ClickedTileY = clickedTileY;
            DAT_TileMapState.DAT_ClickedTileX = clickedTileX;
            // The previews below pass createFloatingLayerElement a variation of flag bits whose names are unknown; the
            // blocked form of each preview adds 0x100000 (0x180000 for flags, heads and assembly points).
            if (DAT_TileMapState.currentMapperCommand == M_MAPPER_MANGONEL) {
                int const tile
                    = DAT_ViewportRenderState.translationMatrix[DAT_ViewportRenderState.viewportState.mouseTileY]
                          .addXgetTile
                    + DAT_ViewportRenderState.viewportState.mouseTileX;
                int const tower = DAT_TileMapState.BuildingLayer[tile];
                if (!DAT_MouseState.draggingStopped) {
                    if (tower != 0
                        && DAT_BuildingsState.buildings[tower].owner == DAT_GameSynchronyState.currentPlayerSlotID
                        && (DAT_BuildingsState.buildings[tower].buildingType == Map::Buildings::BT_TOWER4
                            || DAT_BuildingsState.buildings[tower].buildingType == Map::Buildings::BT_TOWER5)
                        && (DAT_TileMapState.LogicLayer[tile] & Map::LogicHelpers::L_KEEP_NON_MANOR_HOUSE) != 0
                        && DAT_TileMapState.UnitLayer[tile] == 0
                        && DAT_BuildingsState.buildings[tower].defensiveTowerEngineType == 0) {
                        DAT_ViewportRenderState.createFloatingLayerElement(
                            IO::Graphics::GID_BODY_MANGONEL, 1, 0, 0, tile, 5);
                        return;
                    }
                    DAT_ViewportRenderState.createFloatingLayerElement(
                        IO::Graphics::GID_BODY_MANGONEL, 1, 0, 0, tile, 0x100005);
                    return;
                }
                if (tower == 0) {
                    return;
                }
                if (DAT_BuildingsState.buildings[tower].owner != DAT_GameSynchronyState.currentPlayerSlotID) {
                    return;
                }
                if (DAT_BuildingsState.buildings[tower].buildingType != Map::Buildings::BT_TOWER4
                    && DAT_BuildingsState.buildings[tower].buildingType != Map::Buildings::BT_TOWER5) {
                    return;
                }
                if ((DAT_TileMapState.LogicLayer[tile] & Map::LogicHelpers::L_KEEP_NON_MANOR_HOUSE) == 0) {
                    return;
                }
                if (DAT_TileMapState.UnitLayer[tile] != 0) {
                    return;
                }
                if (DAT_BuildingsState.buildings[tower].defensiveTowerEngineType != 0) {
                    return;
                }
                if (!DAT_GameState.checkRequiredResourcesForBuildingOrPlanToBuy(
                        M_MAPPER_MANGONEL, DAT_GameSynchronyState.currentPlayerSlotID, TRUE)) {
                    return;
                }
                DAT_HoveredState.createHoverStateElement(DAT_TileMapState.DAT_ClickedTileX,
                    DAT_TileMapState.DAT_ClickedTileY, DAT_TileMapState.currentMapperCommand,
                    DAT_TileMapState.DAT_BuildingSize, 0);
                DAT_TileMapState.DAT_ClickedTileX = DAT_BuildingsState.buildings[tower].x + 2;
                DAT_TileMapState.DAT_ClickedTileY = DAT_BuildingsState.buildings[tower].y + 2;
                // the engine goes onto the tower; the command takes the middle of the tile in 1/8 tile units
                DAT_GameSynchronyState.DAT_GameCommandParam0 = DAT_TileMapState.DAT_ClickedTileX * 8 + 4;
                DAT_GameSynchronyState.DAT_GameCommandParam1 = DAT_TileMapState.DAT_ClickedTileY * 8 + 4;
                DAT_GameSynchronyState.DAT_GameCommandParam2
                    = DAT_TileMapState.HeightLayer
                          [DAT_ViewportRenderState.translationMatrix[DAT_TileMapState.DAT_ClickedTileY].addXgetTile
                              + DAT_TileMapState.DAT_ClickedTileX];
                DAT_GameSynchronyState.DAT_GameCommandParam3 = Map::Units::UT_S_MANGONEL;
                DAT_GameSynchronyState.queueCommand(GCT_SIEGE_TENT);
                return;
            }
            if (DAT_TileMapState.currentMapperCommand == M_MAPPER_BALLISTA) {
                int const tile
                    = DAT_ViewportRenderState.translationMatrix[DAT_ViewportRenderState.viewportState.mouseTileY]
                          .addXgetTile
                    + DAT_ViewportRenderState.viewportState.mouseTileX;
                int const tower = DAT_TileMapState.BuildingLayer[tile];
                if (!DAT_MouseState.draggingStopped) {
                    if (tower != 0
                        && DAT_BuildingsState.buildings[tower].owner == DAT_GameSynchronyState.currentPlayerSlotID
                        && (DAT_BuildingsState.buildings[tower].buildingType == Map::Buildings::BT_TOWER4
                            || DAT_BuildingsState.buildings[tower].buildingType == Map::Buildings::BT_TOWER5)
                        && (DAT_TileMapState.LogicLayer[tile] & Map::LogicHelpers::L_KEEP_NON_MANOR_HOUSE) != 0
                        && DAT_TileMapState.UnitLayer[tile] == 0
                        && DAT_BuildingsState.buildings[tower].defensiveTowerEngineType == 0) {
                        DAT_ViewportRenderState.createFloatingLayerElement(
                            IO::Graphics::GID_BODY_BALLISTA, 1, 0, 0, tile, 5);
                        return;
                    }
                    DAT_ViewportRenderState.createFloatingLayerElement(
                        IO::Graphics::GID_BODY_BALLISTA, 1, 0, 0, tile, 0x100005);
                    return;
                }
                if (tower == 0) {
                    return;
                }
                if (DAT_BuildingsState.buildings[tower].owner != DAT_GameSynchronyState.currentPlayerSlotID) {
                    return;
                }
                if (DAT_BuildingsState.buildings[tower].buildingType != Map::Buildings::BT_TOWER4
                    && DAT_BuildingsState.buildings[tower].buildingType != Map::Buildings::BT_TOWER5) {
                    return;
                }
                if ((DAT_TileMapState.LogicLayer[tile] & Map::LogicHelpers::L_KEEP_NON_MANOR_HOUSE) == 0) {
                    return;
                }
                if (DAT_TileMapState.UnitLayer[tile] != 0) {
                    return;
                }
                if (DAT_BuildingsState.buildings[tower].defensiveTowerEngineType != 0) {
                    return;
                }
                if (!DAT_GameState.checkRequiredResourcesForBuildingOrPlanToBuy(
                        M_MAPPER_BALLISTA, DAT_GameSynchronyState.currentPlayerSlotID, TRUE)) {
                    return;
                }
                DAT_HoveredState.createHoverStateElement(DAT_TileMapState.DAT_ClickedTileX,
                    DAT_TileMapState.DAT_ClickedTileY, DAT_TileMapState.currentMapperCommand,
                    DAT_TileMapState.DAT_BuildingSize, 0);
                DAT_TileMapState.DAT_ClickedTileX = DAT_BuildingsState.buildings[tower].x + 2;
                DAT_TileMapState.DAT_ClickedTileY = DAT_BuildingsState.buildings[tower].y + 2;
                // the engine goes onto the tower; the command takes the middle of the tile in 1/8 tile units
                DAT_GameSynchronyState.DAT_GameCommandParam0 = DAT_TileMapState.DAT_ClickedTileX * 8 + 4;
                DAT_GameSynchronyState.DAT_GameCommandParam1 = DAT_TileMapState.DAT_ClickedTileY * 8 + 4;
                DAT_GameSynchronyState.DAT_GameCommandParam2
                    = DAT_TileMapState.HeightLayer
                          [DAT_ViewportRenderState.translationMatrix[DAT_TileMapState.DAT_ClickedTileY].addXgetTile
                              + DAT_TileMapState.DAT_ClickedTileX];
                DAT_GameSynchronyState.DAT_GameCommandParam3 = Map::Units::UT_S_BALLISTA;
                DAT_GameSynchronyState.queueCommand(GCT_SIEGE_TENT);
                return;
            }

                if (DAT_TileMapState.currentMapperCommand == M_MAPPER_FLAG_TYPE0
                    || DAT_TileMapState.currentMapperCommand == M_MAPPER_FLAG_TYPE1
                    || DAT_TileMapState.currentMapperCommand == M_MAPPER_FLAG_TYPE2
                    || DAT_TileMapState.currentMapperCommand == M_MAPPER_FLAG_TYPE3) {
                    goto placeFlag;
                }
                if (DAT_TileMapState.currentMapperCommand == M_MAPPER_HEADS) {
                    int const tile
                        = DAT_ViewportRenderState.translationMatrix[DAT_ViewportRenderState.viewportState.mouseTileY]
                              .addXgetTile
                        + DAT_ViewportRenderState.viewportState.mouseTileX;
                    int const frame = DAT_TileMapState.decorationVariantIndex + 1;
                    if (!DAT_MouseState.draggingStopped) {
                        if (DAT_TileMapState.getTotalHeightAt(tile, DAT_GameSynchronyState.currentPlayerSlotID) >= 0
                            && (DAT_TileMapState.MiscDisplayLayer[tile] & Map::LogicHelpers::MD_DECORATION_ENTITY)
                                == 0) {
                            DAT_ViewportRenderState.createFloatingLayerElement(
                                IO::Graphics::GID_ANIM_HEADS, frame, 15, 7, tile, 29);
                            return;
                        }
                        DAT_ViewportRenderState.createFloatingLayerElement(
                            IO::Graphics::GID_ANIM_HEADS, frame, 15, 7, tile, 0x18001d);
                        return;
                    }
                    int const height
                        = DAT_TileMapState.getTotalHeightAt(tile, DAT_GameSynchronyState.currentPlayerSlotID);
                    if (height < 0) {
                        return;
                    }
                    if ((DAT_TileMapState.MiscDisplayLayer[tile] & Map::LogicHelpers::MD_DECORATION_ENTITY) != 0) {
                        return;
                    }
                    int const x = DAT_TileMapState.DAT_ClickedTileX * 8;
                    int const y = DAT_TileMapState.DAT_ClickedTileY * 8;
                    DAT_HoveredState.createHoverStateElement(DAT_TileMapState.DAT_ClickedTileX,
                        DAT_TileMapState.DAT_ClickedTileY, DAT_TileMapState.currentMapperCommand,
                        DAT_TileMapState.decorationVariantIndex, 0);
                    DAT_GameSynchronyState.DAT_GameCommandParam0 = DAT_GameSynchronyState.currentPlayerSlotID;
                    DAT_GameSynchronyState.DAT_GameCommandParam5 = DAT_TileMapState.decorationVariantIndex;
                    DAT_GameSynchronyState.DAT_GameCommandParam1 = x;
                    DAT_GameSynchronyState.DAT_GameCommandParam2 = y;
                    DAT_GameSynchronyState.DAT_GameCommandParam3 = height;
                    DAT_GameSynchronyState.DAT_GameCommandParam4 = Map::Entities::ET_HEADS_ON_SPIKES;
                    DAT_GameSynchronyState.queueCommand(GCT_SPAWN_ENTITY);
                    // the next head is one of the 7 variants
                    DAT_TileMapState.decorationVariantIndex = (int)SEC_RNG.currentNumber1 % 7;
                    SEC_RNG.nextRandomNumber1();
                    return;
                }
                {
                    // one pair for the brazier cost and the flag: the original keeps the flag's frame and
                    // animation in the brazier's two stack slots. The heads arm stays outside this scope, so its
                    // last call is still a tail call (a call inside the scope of an address-taken local is not).
                    int second;
                    int first;
                    if (DAT_TileMapState.currentMapperCommand == M_MAPPER_BRAZIER) {
                        // getBuildingCost takes the addresses of the shared pair
                        int const tile
                            = DAT_ViewportRenderState.translationMatrix[DAT_ViewportRenderState.viewportState.mouseTileY]
                                  .addXgetTile
                            + DAT_ViewportRenderState.viewportState.mouseTileX;
                        BOOLEnum canAfford = TRUE;
                        if (DAT_GameCore.gameMode_2 == Game::GM_SIEGE_THAT) {
                            DAT_BuildingsState.getBuildingCost(M_MAPPER_BRAZIER, &first, &second);
                            if (second > DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID]
                                    .startResources[Game::Resources::RT_GOLD]) {
                                canAfford = FALSE;
                            }
                        }
                        if (!DAT_MouseState.draggingStopped) {
                            if (DAT_TileMapState.getHeightAtTileIncludingOwnersBuildings(
                                    tile, DAT_GameSynchronyState.currentPlayerSlotID)
                                    != 0
                                && canAfford) {
                                DAT_ViewportRenderState.createFloatingLayerElement(
                                    IO::Graphics::GID_BODY_BRAZIER, 1, 15, 7, tile, 29);
                                return;
                            }
                            DAT_ViewportRenderState.createFloatingLayerElement(
                                IO::Graphics::GID_BODY_BRAZIER, 1, 15, 7, tile, 0x10001d);
                            return;
                        }
                        if (DAT_TileMapState.getHeightAtTileIncludingOwnersBuildings(
                                tile, DAT_GameSynchronyState.currentPlayerSlotID)
                            == 0) {
                            return;
                        }
                        if (!canAfford) {
                            return;
                        }
                        DAT_HoveredState.createHoverStateElement(DAT_TileMapState.DAT_ClickedTileX,
                            DAT_TileMapState.DAT_ClickedTileY, DAT_TileMapState.currentMapperCommand,
                            DAT_TileMapState.DAT_BuildingSize, 0);
                        // in 1/8 tile units, shifted by 7/8 of a tile depending on the map orientation
                        int x = DAT_TileMapState.DAT_ClickedTileX * 8;
                        int y = DAT_TileMapState.DAT_ClickedTileY * 8;
                        int const height = DAT_TileMapState.getTotalHeightAtTile(tile);
                        switch (DAT_TileMapState.mapOrientation) {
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
                        DAT_GameSynchronyState.DAT_GameCommandParam0 = DAT_GameSynchronyState.currentPlayerSlotID;
                        DAT_GameSynchronyState.DAT_GameCommandParam3 = height;
                        DAT_GameSynchronyState.DAT_GameCommandParam4 = Map::Entities::ET_BRAZIER;
                        DAT_GameSynchronyState.DAT_GameCommandParam1 = x;
                        DAT_GameSynchronyState.DAT_GameCommandParam2 = y;
                        DAT_GameSynchronyState.queueCommand(GCT_SPAWN_ENTITY);
                        return;
                    }
                    goto afterFlag;
                placeFlag:
                    {
                        // the flag's frame, animation and height are the brazier's cost pair; the image offsets are
                        // reused for the entity position
                        int const tile
                            = DAT_ViewportRenderState.translationMatrix[DAT_ViewportRenderState.viewportState.mouseTileY]
                                  .addXgetTile
                            + DAT_ViewportRenderState.viewportState.mouseTileX;
                        int offsetX;
                        int offsetY;
                        // first frame of the flag's animation and its image offset in pixels
                        switch (DAT_TileMapState.currentMapperCommand) {
                        case M_MAPPER_FLAG_TYPE0:
                            // The same two stores in both arms of an arbitrary test, merged again by MSVC after the
                            // stack slots are laid out: `first` needs one reference more than `second` to get the
                            // original's slot ([esp+0x10], with the never-assigned locals next to `second`).
                            if (DAT_GameSynchronyState.syncStatus > 4) {
                                offsetX = 15;
                                first = 9;
                            } else {
                                offsetX = 15;
                                first = 9;
                            }
                            offsetY = 7;
                            break;
                        case M_MAPPER_FLAG_TYPE1:
                            offsetX = 15;
                            first = 41;
                            offsetY = -2;
                            break;
                        case M_MAPPER_FLAG_TYPE2:
                            offsetX = 6;
                            first = 73;
                            offsetY = 6;
                            break;
                        case M_MAPPER_FLAG_TYPE3:
                            offsetX = 6;
                            first = 1;
                            offsetY = 7;
                            break;
                        }
                        if (!DAT_MouseState.draggingStopped) {
                            second = IO::Graphics::GID_ANIM_FLAGS;
                            if (DAT_TileMapState.currentMapperCommand == M_MAPPER_FLAG_TYPE3) {
                                second = IO::Graphics::GID_ANIM_CRUSADER_FLAG;
                            }
                            if (DAT_TileMapState.getTotalHeightAt(tile, DAT_GameSynchronyState.currentPlayerSlotID) >= 0
                                && (DAT_TileMapState.MiscDisplayLayer[tile] & Map::LogicHelpers::MD_DECORATION_ENTITY)
                                    == 0) {
                                DAT_ViewportRenderState.createFloatingLayerElement(
                                    (IO::Graphics::GmID)second, first, offsetX, offsetY, tile, 13);
                                return;
                            }
                            DAT_ViewportRenderState.createFloatingLayerElement(
                                (IO::Graphics::GmID)second, first, offsetX, offsetY, tile, 0x18000d);
                            return;
                        }
                        second = DAT_TileMapState.getTotalHeightAt(tile, DAT_GameSynchronyState.currentPlayerSlotID);
                        if (second < 0) {
                            return;
                        }
                        if ((DAT_TileMapState.MiscDisplayLayer[tile] & Map::LogicHelpers::MD_DECORATION_ENTITY) != 0) {
                            return;
                        }
                        Map::Entities::EntityType entityType;
                        switch (DAT_TileMapState.currentMapperCommand) {
                        case M_MAPPER_FLAG_TYPE0:
                            entityType = Map::Entities::ET_FLAG_1;
                            offsetX = DAT_TileMapState.DAT_ClickedTileX * 8;
                            offsetY = DAT_TileMapState.DAT_ClickedTileY * 8;
                            DAT_SFXState.playSFXAtLocation(DAT_TileMapState.DAT_ClickedTileX,
                                DAT_TileMapState.DAT_ClickedTileY, DE::SHCDE::FX_SMALL_FLAG);
                            break;
                        case M_MAPPER_FLAG_TYPE1:
                            entityType = Map::Entities::ET_FLAG_4;
                            offsetX = DAT_TileMapState.DAT_ClickedTileX * 8;
                            offsetY = DAT_TileMapState.DAT_ClickedTileY * 8;
                            DAT_SFXState.playSFXAtLocation(DAT_TileMapState.DAT_ClickedTileX,
                                DAT_TileMapState.DAT_ClickedTileY, DE::SHCDE::FX_LARGE_FLAG);
                            break;
                        case M_MAPPER_FLAG_TYPE2:
                            entityType = Map::Entities::ET_FLAG_2;
                            offsetX = DAT_TileMapState.DAT_ClickedTileX * 8;
                            offsetY = DAT_TileMapState.DAT_ClickedTileY * 8;
                            DAT_SFXState.playSFXAtLocation(DAT_TileMapState.DAT_ClickedTileX,
                                DAT_TileMapState.DAT_ClickedTileY, DE::SHCDE::FX_SMALL_FLAG);
                            break;
                        case M_MAPPER_FLAG_TYPE3:
                            entityType = Map::Entities::ET_FLAG_3;
                            offsetX = DAT_TileMapState.DAT_ClickedTileX * 8;
                            offsetY = DAT_TileMapState.DAT_ClickedTileY * 8;
                            DAT_SFXState.playSFXAtLocation(DAT_TileMapState.DAT_ClickedTileX,
                                DAT_TileMapState.DAT_ClickedTileY, DE::SHCDE::FX_SMALL_FLAG);
                            break;
                        }
                        DAT_HoveredState.createHoverStateElement(DAT_TileMapState.DAT_ClickedTileX,
                            DAT_TileMapState.DAT_ClickedTileY, DAT_TileMapState.currentMapperCommand,
                            DAT_TileMapState.DAT_BuildingSize, 0);
                        DAT_GameSynchronyState.DAT_GameCommandParam0 = DAT_GameSynchronyState.currentPlayerSlotID;
                        DAT_GameSynchronyState.DAT_GameCommandParam3 = second;
                        DAT_GameSynchronyState.DAT_GameCommandParam4 = entityType;
                        DAT_GameSynchronyState.DAT_GameCommandParam5 = DAT_GameSynchronyState.currentPlayerSlotID;
                        DAT_GameSynchronyState.DAT_GameCommandParam1 = offsetX;
                        DAT_GameSynchronyState.DAT_GameCommandParam2 = offsetY;
                        DAT_GameSynchronyState.queueCommand(GCT_SPAWN_ENTITY);
                        return;
                    }
                }
            afterFlag:
            if (DAT_TileMapState.currentMapperCommand == M_MAPPER_PLACE_ASSEMBLY_POINT1
                || DAT_TileMapState.currentMapperCommand == M_MAPPER_PLACE_ASSEMBLY_POINT2
                || DAT_TileMapState.currentMapperCommand == M_MAPPER_PLACE_ASSEMBLY_POINT3
                || DAT_TileMapState.currentMapperCommand == M_MAPPER_PLACE_ASSEMBLY_POINT4
                || DAT_TileMapState.currentMapperCommand == M_MAPPER_PLACE_ASSEMBLY_POINT5
                || DAT_TileMapState.currentMapperCommand == M_MAPPER_PLACE_ASSEMBLY_POINT6
                || DAT_TileMapState.currentMapperCommand == M_MAPPER_PLACE_ASSEMBLY_POINT7) {
                DAT_BuildingsState.createEntityForAssemblyPointsForActiveTabType();
                int const tile
                    = DAT_ViewportRenderState.translationMatrix[DAT_TileMapState.DAT_ClickedTileY].addXgetTile
                    + DAT_TileMapState.DAT_ClickedTileX;
                int const buildingID = DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID]
                                           .buildingEntryInfos[Game::Player::Enums::BEIE_BARRACKS]
                                           .id;
                BOOLEnum reachable = TRUE;
                if (buildingID <= 0) {
                    reachable = FALSE;
                } else {
                    int const fromTile = DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID]
                                             .barracksParadegroundLocations[0][0]
                                             .x
                        + DAT_ViewportRenderState
                              .translationMatrix[DAT_GameState
                                      .playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID]
                                      .barracksParadegroundLocations[0][0]
                                      .y]
                              .addXgetTile;
                    if (!DAT_PathFindingState.calculateCanPlayerUnitsNavigateToAreaFromArea(
                            DAT_GameSynchronyState.currentPlayerSlotID, DAT_TileMapState.PathConnectionLayer[fromTile],
                            DAT_TileMapState.PathConnectionLayer[tile], 0)) {
                        reachable = FALSE;
                    }
                    if (DAT_TileMapState.BuildingLayer[tile] == buildingID) {
                        reachable = TRUE;
                    }
                }
                if (!DAT_MouseState.draggingStopped) {
                    if (reachable) {
                        DAT_ViewportRenderState.createFloatingLayerElement(
                            IO::Graphics::GID_FLOATS_NEW, 97, 15, 7, tile, 13);
                        return;
                    }
                    DAT_ViewportRenderState.createFloatingLayerElement(
                        IO::Graphics::GID_FLOATS_NEW, 97, 15, 7, tile, 0x18000d);
                    return;
                }
                if (!reachable) {
                    return;
                }
                // the assembly point number: barracks 0.., mercenary post 10.., engineer's guild 20.., tunneler's guild
                // 30, cathedral 40
                DAT_GameSynchronyState.DAT_GameCommandParam0
                    = DAT_TileMapState.currentMapperCommand - M_MAPPER_PLACE_ASSEMBLY_POINT1;
                DAT_GameSynchronyState.DAT_GameCommandParam1 = DAT_TileMapState.DAT_ClickedTileX;
                DAT_GameSynchronyState.DAT_GameCommandParam2 = DAT_TileMapState.DAT_ClickedTileY;
                DAT_GameSynchronyState.queueCommand(GCT_SET_ASSEMBLY_POINT);
                DAT_TileMapState.currentMapperCommand = M_MAPPER_NULL;
                return;
            }
            if (DAT_TileMapState.currentMapperCommand == M_MAPPER_PLACE_ASSEMBLY_POINTM1
                || DAT_TileMapState.currentMapperCommand == M_MAPPER_PLACE_ASSEMBLY_POINTM2
                || DAT_TileMapState.currentMapperCommand == M_MAPPER_PLACE_ASSEMBLY_POINTM3
                || DAT_TileMapState.currentMapperCommand == M_MAPPER_PLACE_ASSEMBLY_POINTM4
                || DAT_TileMapState.currentMapperCommand == M_MAPPER_PLACE_ASSEMBLY_POINTM5
                || DAT_TileMapState.currentMapperCommand == M_MAPPER_PLACE_ASSEMBLY_POINTM6
                || DAT_TileMapState.currentMapperCommand == M_MAPPER_PLACE_ASSEMBLY_POINTM7) {
                DAT_BuildingsState.createEntityForAssemblyPointsForActiveTabType();
                int const tile
                    = DAT_ViewportRenderState.translationMatrix[DAT_TileMapState.DAT_ClickedTileY].addXgetTile
                    + DAT_TileMapState.DAT_ClickedTileX;
                int const buildingID = DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID]
                                           .buildingEntryInfos[Game::Player::Enums::BEIE_MERCENARYPOST]
                                           .id;
                BOOLEnum reachable = TRUE;
                if (buildingID <= 0) {
                    reachable = FALSE;
                } else {
                    int const fromTile = DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID]
                                             .structure.mercenaryOutpostCampgroundLocations[0][0][0]
                                             .x
                        + DAT_ViewportRenderState
                              .translationMatrix[DAT_GameState
                                      .playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID]
                                      .structure.mercenaryOutpostCampgroundLocations[0][0][0]
                                      .y]
                              .addXgetTile;
                    if (!DAT_PathFindingState.calculateCanPlayerUnitsNavigateToAreaFromArea(
                            DAT_GameSynchronyState.currentPlayerSlotID, DAT_TileMapState.PathConnectionLayer[fromTile],
                            DAT_TileMapState.PathConnectionLayer[tile], 0)) {
                        reachable = FALSE;
                    }
                    if (DAT_TileMapState.BuildingLayer[tile] == buildingID) {
                        reachable = TRUE;
                    }
                }
                if (!DAT_MouseState.draggingStopped) {
                    if (reachable) {
                        DAT_ViewportRenderState.createFloatingLayerElement(
                            IO::Graphics::GID_FLOATS_NEW, 97, 15, 7, tile, 13);
                        return;
                    }
                    DAT_ViewportRenderState.createFloatingLayerElement(
                        IO::Graphics::GID_FLOATS_NEW, 97, 15, 7, tile, 0x18000d);
                    return;
                }
                if (!reachable) {
                    return;
                }
                DAT_GameSynchronyState.DAT_GameCommandParam0
                    = DAT_TileMapState.currentMapperCommand - M_MAPPER_PLACE_ASSEMBLY_POINTM1 + 10;
                DAT_GameSynchronyState.DAT_GameCommandParam1 = DAT_TileMapState.DAT_ClickedTileX;
                DAT_GameSynchronyState.DAT_GameCommandParam2 = DAT_TileMapState.DAT_ClickedTileY;
                DAT_GameSynchronyState.queueCommand(GCT_SET_ASSEMBLY_POINT);
                DAT_TileMapState.currentMapperCommand = M_MAPPER_NULL;
                return;
            }
            if (DAT_TileMapState.currentMapperCommand == M_MAPPER_PLACE_ASSEMBLY_POINTE1
                || DAT_TileMapState.currentMapperCommand == M_MAPPER_PLACE_ASSEMBLY_POINTE2) {
                DAT_BuildingsState.createEntityForAssemblyPointsForActiveTabType();
                int const tile
                    = DAT_ViewportRenderState.translationMatrix[DAT_TileMapState.DAT_ClickedTileY].addXgetTile
                    + DAT_TileMapState.DAT_ClickedTileX;
                int const buildingID = DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID]
                                           .buildingEntryInfos[Game::Player::Enums::BEIE_ENGINEERSGUILD]
                                           .id;
                BOOLEnum reachable = TRUE;
                if (buildingID <= 0) {
                    reachable = FALSE;
                } else {
                    int const fromTile = DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID]
                                             .engineersParadegroundLocations[0]
                                             .x
                        + DAT_ViewportRenderState
                              .translationMatrix[DAT_GameState
                                      .playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID]
                                      .engineersParadegroundLocations[0]
                                      .y]
                              .addXgetTile;
                    if (!DAT_PathFindingState.calculateCanPlayerUnitsNavigateToAreaFromArea(
                            DAT_GameSynchronyState.currentPlayerSlotID, DAT_TileMapState.PathConnectionLayer[fromTile],
                            DAT_TileMapState.PathConnectionLayer[tile], 0)) {
                        reachable = FALSE;
                    }
                    if (DAT_TileMapState.BuildingLayer[tile] == buildingID) {
                        reachable = TRUE;
                    }
                }
                if (!DAT_MouseState.draggingStopped) {
                    if (reachable) {
                        DAT_ViewportRenderState.createFloatingLayerElement(
                            IO::Graphics::GID_FLOATS_NEW, 97, 15, 7, tile, 13);
                        return;
                    }
                    DAT_ViewportRenderState.createFloatingLayerElement(
                        IO::Graphics::GID_FLOATS_NEW, 97, 15, 7, tile, 0x18000d);
                    return;
                }
                if (!reachable) {
                    return;
                }
                DAT_GameSynchronyState.DAT_GameCommandParam0
                    = DAT_TileMapState.currentMapperCommand - M_MAPPER_PLACE_ASSEMBLY_POINTE1 + 20;
                DAT_GameSynchronyState.DAT_GameCommandParam1 = DAT_TileMapState.DAT_ClickedTileX;
                DAT_GameSynchronyState.DAT_GameCommandParam2 = DAT_TileMapState.DAT_ClickedTileY;
                DAT_GameSynchronyState.queueCommand(GCT_SET_ASSEMBLY_POINT);
                DAT_TileMapState.currentMapperCommand = M_MAPPER_NULL;
                return;
            }
            if (DAT_TileMapState.currentMapperCommand == M_MAPPER_PLACE_ASSEMBLY_POINTT1) {
                DAT_BuildingsState.createEntityForAssemblyPointsForActiveTabType();
                int const tile
                    = DAT_ViewportRenderState.translationMatrix[DAT_TileMapState.DAT_ClickedTileY].addXgetTile
                    + DAT_TileMapState.DAT_ClickedTileX;
                int const buildingID = DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID]
                                           .buildingEntryInfos[Game::Player::Enums::BEIE_TUNNELERSGUILD]
                                           .id;
                BOOLEnum reachable = TRUE;
                if (buildingID <= 0) {
                    reachable = FALSE;
                } else {
                    int const fromTile = DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID]
                                             .tunnelersGuildParadegroundLocations[0]
                                             .x
                        + DAT_ViewportRenderState
                              .translationMatrix[DAT_GameState
                                      .playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID]
                                      .tunnelersGuildParadegroundLocations[0]
                                      .y]
                              .addXgetTile;
                    if (!DAT_PathFindingState.calculateCanPlayerUnitsNavigateToAreaFromArea(
                            DAT_GameSynchronyState.currentPlayerSlotID, DAT_TileMapState.PathConnectionLayer[fromTile],
                            DAT_TileMapState.PathConnectionLayer[tile], 0)) {
                        reachable = FALSE;
                    }
                    if (DAT_TileMapState.BuildingLayer[tile] == buildingID) {
                        reachable = TRUE;
                    }
                }
                if (!DAT_MouseState.draggingStopped) {
                    if (reachable) {
                        DAT_ViewportRenderState.createFloatingLayerElement(
                            IO::Graphics::GID_FLOATS_NEW, 97, 15, 7, tile, 13);
                        return;
                    }
                    DAT_ViewportRenderState.createFloatingLayerElement(
                        IO::Graphics::GID_FLOATS_NEW, 97, 15, 7, tile, 0x18000d);
                    return;
                }
                if (!reachable) {
                    return;
                }
                DAT_GameSynchronyState.DAT_GameCommandParam0 = 30;
                DAT_GameSynchronyState.DAT_GameCommandParam1 = DAT_TileMapState.DAT_ClickedTileX;
                DAT_GameSynchronyState.DAT_GameCommandParam2 = DAT_TileMapState.DAT_ClickedTileY;
                DAT_GameSynchronyState.queueCommand(GCT_SET_ASSEMBLY_POINT);
                DAT_TileMapState.currentMapperCommand = M_MAPPER_NULL;
                return;
            }
            if (DAT_TileMapState.currentMapperCommand == M_MAPPER_PLACE_ASSEMBLY_POINTK1) {
                DAT_BuildingsState.createEntityForAssemblyPointsForActiveTabType();
                int const tile
                    = DAT_ViewportRenderState.translationMatrix[DAT_TileMapState.DAT_ClickedTileY].addXgetTile
                    + DAT_TileMapState.DAT_ClickedTileX;
                int const fromTile
                    = DAT_ViewportRenderState
                          .translationMatrix[DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID]
                                  .buildingEntryInfos[Game::Player::Enums::BEIE_CAMPGROUND]
                                  .yEntry]
                          .addXgetTile
                    + DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID]
                          .buildingEntryInfos[Game::Player::Enums::BEIE_CAMPGROUND]
                          .xEntry;
                BOOLEnum reachable = TRUE;
                if (!DAT_PathFindingState.calculateCanPlayerUnitsNavigateToAreaFromArea(
                        DAT_GameSynchronyState.currentPlayerSlotID, DAT_TileMapState.PathConnectionLayer[fromTile],
                        DAT_TileMapState.PathConnectionLayer[tile], 0)) {
                    reachable = FALSE;
                }
                if (DAT_BuildingsState.buildings[DAT_TileMapState.BuildingLayer[tile]].buildingType
                    == Map::Buildings::BT_CATHEDRAL) {
                    reachable = TRUE;
                }
                if (!DAT_MouseState.draggingStopped) {
                    if (reachable) {
                        DAT_ViewportRenderState.createFloatingLayerElement(
                            IO::Graphics::GID_FLOATS_NEW, 97, 15, 7, tile, 13);
                        return;
                    }
                    DAT_ViewportRenderState.createFloatingLayerElement(
                        IO::Graphics::GID_FLOATS_NEW, 97, 15, 7, tile, 0x18000d);
                    return;
                }
                if (!reachable) {
                    return;
                }
                DAT_GameSynchronyState.DAT_GameCommandParam0 = 40;
                DAT_GameSynchronyState.DAT_GameCommandParam1 = DAT_TileMapState.DAT_ClickedTileX;
                DAT_GameSynchronyState.DAT_GameCommandParam2 = DAT_TileMapState.DAT_ClickedTileY;
                DAT_GameSynchronyState.queueCommand(GCT_SET_ASSEMBLY_POINT);
                DAT_TileMapState.currentMapperCommand = M_MAPPER_NULL;
                return;
            }

            if (DAT_TileMapState.currentMapperCommand >= M_MAPPER_PEOPLE_ARCHERS
                && DAT_TileMapState.currentMapperCommand <= M_MAPPER_PEOPLE_TUNNELERS) {
                UI::Actions::PlaceUnit();
                return;
            }
            if (DAT_TileMapState.currentMapperCommand >= M_MAPPER_PEOPLE_ARAB_BOW
                && DAT_TileMapState.currentMapperCommand <= M_MAPPER_PEOPLE_ARAB_BALLISTA) {
                UI::Actions::PlaceUnit();
                return;
            }

            // Locals for the first check only: with them the clicked tile is read from memory everywhere after it, as in
            // the original (the stored values would otherwise stay in ecx and edx across the calls).
            int const placeX
                = DAT_ViewportRenderState.viewportState.mouseTileX - (int)DAT_TileMapState.DAT_BuildingSize / 2;
            int const placeY
                = DAT_ViewportRenderState.viewportState.mouseTileY - (int)DAT_TileMapState.DAT_BuildingSize / 2;
            DAT_TileMapState.DAT_ClickedTileX = placeX;
            DAT_TileMapState.DAT_ClickedTileY = placeY;
            DAT_TileMapState.DAT_TempBuildingRotation = 0;
            if (DAT_GameCore.currentMenuViewType == UI::Enums::MVT_MAP_EDITOR_LANDSCAPING) {
                switch (DAT_TileMapState.currentMapperCommand) {
                case M_MAPPER_KEEP3:
                    if (DAT_GameCore.mapU2MiddleBytes[2] != 0) {
                        DAT_TileMapState.checkBuildingCanBePlacedHere(DAT_GameSynchronyState.currentPlayerSlotID,
                            placeX, placeY,
                            (MappersEnumShort)M_MAPPER_KEEP3, DAT_TileMapState.DAT_BuildingSize);
                    }
                case M_MAPPER_KEEP2:
                    if (DAT_GameCore.mapU2MiddleBytes[1] != 0) {
                        DAT_TileMapState.checkBuildingCanBePlacedHere(DAT_GameSynchronyState.currentPlayerSlotID,
                            DAT_TileMapState.DAT_ClickedTileX, DAT_TileMapState.DAT_ClickedTileY,
                            (MappersEnumShort)M_MAPPER_KEEP2, DAT_TileMapState.DAT_BuildingSize);
                    }
                case M_MAPPER_KEEP1:
                    if (DAT_GameCore.mapU2MiddleBytes[0] != 0) {
                        DAT_TileMapState.checkBuildingCanBePlacedHere(DAT_GameSynchronyState.currentPlayerSlotID,
                            DAT_TileMapState.DAT_ClickedTileX, DAT_TileMapState.DAT_ClickedTileY,
                            (MappersEnumShort)M_MAPPER_KEEP1, DAT_TileMapState.DAT_BuildingSize);
                    }
                    break;
                default:
                    DAT_TileMapState.checkBuildingCanBePlacedHere(DAT_GameSynchronyState.currentPlayerSlotID,
                        placeX, placeY,
                        (MappersEnumShort)DAT_TileMapState.currentMapperCommand, DAT_TileMapState.DAT_BuildingSize);
                    break;
                }
            } else {
                DAT_TileMapState.checkBuildingCanBePlacedHere(DAT_GameSynchronyState.currentPlayerSlotID,
                    placeX, placeY,
                    (MappersEnumShort)DAT_TileMapState.currentMapperCommand, DAT_TileMapState.DAT_BuildingSize);
            }
            switch (DAT_TileMapState.currentMapperCommand) {
            case M_MAPPER_FLETCHER:
            case M_MAPPER_BAKER:
            case M_MAPPER_BREWER:
            case M_MAPPER_POLETURNER:
            case M_MAPPER_BLACKSMITH:
            case M_MAPPER_ARMOURER:
            case M_MAPPER_TANNER:
                DAT_TileMapState.determineBuildingPlacementRotation(
                    DAT_TileMapState.DAT_ClickedTileX, DAT_TileMapState.DAT_ClickedTileY);
                break;
            case M_MAPPER_DRAWBRIDGE:
                DAT_TileMapState.checkDrawbridgePlacement(
                    DAT_TileMapState.DAT_ClickedTileX, DAT_TileMapState.DAT_ClickedTileY);
                break;
            }

            if (DAT_TileMapState.currentMapperCommand == M_MAPPER_MOAT
                || DAT_TileMapState.currentMapperCommand == M_MAPPER_ANTIMOAT
                || DAT_TileMapState.currentMapperCommand == M_MAPPER_DUGMOAT
                || DAT_TileMapState.currentMapperCommand == M_MAPPER_UNDUGMOAT) {
                // moats are dug with a 2 tile brush; the command below carries the same size
                DAT_TileMapState.editorActiveBrush = 2;
                if (!DAT_ViewportRenderState.xyAreValid(DAT_ViewportRenderState.viewportState.mouseTileX,
                        DAT_ViewportRenderState.viewportState.mouseTileY)) {
                    return;
                }
                int const tile
                    = DAT_ViewportRenderState.translationMatrix[DAT_ViewportRenderState.viewportState.mouseTileY]
                          .addXgetTile
                    + DAT_ViewportRenderState.viewportState.mouseTileX;
                if ((DAT_TileMapState.currentMapperCommand == M_MAPPER_MOAT
                        || DAT_TileMapState.currentMapperCommand == M_MAPPER_DUGMOAT)
                    && DAT_TileMapState.getUnownedMoatCount() < 15) {
                    DAT_TileMapState.buildingPlacementFail = Map::Buildings::Enums::BPFS_BLOCKED;
                    DAT_TileMapState.renderPreviewMapperWithBrush(DAT_ViewportRenderState.viewportState.mouseTileX,
                        DAT_ViewportRenderState.viewportState.mouseTileY, DAT_TileMapState.currentMapperCommand);
                    DAT_BottomLeftTextDisplayState.setBottomLeftTextDisplayText(
                        1, DE::SHCDE::TEXT_BUBBLE_HELP_TEXT, 333, 0, 100, 6000);
                    return;
                }
                if (DAT_MouseState.leftClickState && tile != DAT_00b96110) {
                    DAT_00b96110 = tile;
                } else if (!DAT_MouseState.draggingStopped) {
                    DAT_TileMapState.renderPreviewMapperWithBrush(DAT_ViewportRenderState.viewportState.mouseTileX,
                        DAT_ViewportRenderState.viewportState.mouseTileY, DAT_TileMapState.currentMapperCommand);
                    return;
                }
                if (DAT_PathFindingState.isSignPostWithinDistance(DAT_ViewportRenderState.viewportState.mouseTileX,
                        DAT_ViewportRenderState.viewportState.mouseTileY,
                        DAT_GameState.mapAndTime.signpostNoBuildDistance + 5)) {
                    DAT_BottomLeftTextDisplayState.setBottomLeftTextDisplayText(
                        1, DE::SHCDE::TEXT_PANEL_FEEDBACK, 21, 0, 100, 6000);
                    return;
                }
                if ((DAT_TileMapState.currentMapperCommand == M_MAPPER_MOAT
                        || DAT_TileMapState.currentMapperCommand == M_MAPPER_ANTIMOAT)
                    && !DAT_TileMapState.isValidCastleSiteLocation(DAT_ViewportRenderState.viewportState.mouseTileX,
                        DAT_ViewportRenderState.viewportState.mouseTileY, DAT_TileMapState.currentMapperCommand)) {
                    return;
                }
                if (DAT_GameSynchronyState.currentGameMode != Game::GM_SOLITARY
                    && DAT_GameSynchronyState.currentGameMode != Game::GM_SKIRMISH_SINGLE_PLAYER) {
                    // online, at most one command every 200 ms
                    DWORD now = timeGetTime();
                    if (DAT_00b98450 == 0) {
                        now = timeGetTime();
                    } else if (now - DAT_00b98450 <= 200) {
                        return;
                    }
                    DAT_00b98450 = now;
                }
                DAT_GameSynchronyState.DAT_GameCommandParam0 = DAT_ViewportRenderState.viewportState.mouseTileX;
                DAT_GameSynchronyState.DAT_GameCommandParam1 = DAT_ViewportRenderState.viewportState.mouseTileY;
                DAT_GameSynchronyState.DAT_GameCommandParam2 = 2;
                DAT_GameSynchronyState.DAT_GameCommandParam3 = Map::LogicHelpers::L_MOAT;
                // param4: 0 moat, 1 anti-moat, 2 dug moat, 3 undug moat. One call after an else-if chain: MSVC copies
                // the call into the arms itself and keeps `push 0x15` in each; with a call and return written in
                // every arm it hoists one push above the first test (head merge).
                if (DAT_TileMapState.currentMapperCommand == M_MAPPER_MOAT) {
                    DAT_GameSynchronyState.DAT_GameCommandParam4 = 0;
                } else if (DAT_TileMapState.currentMapperCommand == M_MAPPER_ANTIMOAT) {
                    DAT_GameSynchronyState.DAT_GameCommandParam4 = 1;
                } else if (DAT_TileMapState.currentMapperCommand == M_MAPPER_DUGMOAT) {
                    DAT_GameSynchronyState.DAT_GameCommandParam4 = 2;
                } else {
                    DAT_GameSynchronyState.DAT_GameCommandParam4 = 3;
                }
                DAT_GameSynchronyState.queueCommand(GCT_SET_TERRAIN);
                return;
            }

            if (DAT_TileMapState.currentMapperCommand == M_MAPPER_PITCH_DITCH) {
                if (DAT_TileMapState.countUnownedPitchDitches() < 15) {
                    DAT_TileMapState.buildingPlacementFail = Map::Buildings::Enums::BPFS_BLOCKED;
                    DAT_BottomLeftTextDisplayState.setBottomLeftTextDisplayText(
                        1, DE::SHCDE::TEXT_BUBBLE_HELP_TEXT, 333, 0, 100, 6000);
                }
            } else if (DAT_BuildingsState.freeBuildingSlots < 3
                || (DAT_BuildingsState.freeBuildingSlots <= 10
                       || DAT_TileMapState.currentMapperCommand != M_MAPPER_CATAPULT
                           && DAT_TileMapState.currentMapperCommand != M_MAPPER_TREBUCHET
                           && DAT_TileMapState.currentMapperCommand != M_MAPPER_SIEGE_TOWER
                           && DAT_TileMapState.currentMapperCommand != M_MAPPER_BATTERING_RAM
                           && DAT_TileMapState.currentMapperCommand != M_MAPPER_PORTABLE_SHIELD
                           && DAT_TileMapState.currentMapperCommand != M_MAPPER_ARAB_BALLISTA)
                    && DAT_TileMapState.currentMapperCommand != M_MAPPER_TUNNEL_CONSTRUCTION
                    && DAT_BuildingsState.freeBuildingSlots < 20) {
                DAT_TileMapState.buildingPlacementFail = Map::Buildings::Enums::BPFS_BLOCKED;
                DAT_BottomLeftTextDisplayState.setBottomLeftTextDisplayText(
                    1, DE::SHCDE::TEXT_BUBBLE_HELP_TEXT, 333, 0, 100, 6000);
            }
            if (DAT_MouseState.leftClickStart) {
                // volatile: the original stores its zero register here and reads the value back at its use; a plain
                // store keeps the value in a register up to that use
                *(int volatile*)&DAT_00b96110 = 0;
            }

            BOOLEnum place = FALSE;
            // The original holds the clicked Y in one register from the pitch ditch tile to the preview calls and loads
            // it on the path that skips the tile as well. Read here and again before the tile (the calls in between
            // may change it); an `else` with the second read made MSVC keep two more globals in registers.
            int y = DAT_TileMapState.DAT_ClickedTileY;
            if (DAT_MouseState.leftClickState
                && DAT_TileMapState.buildingPlacementFail == Map::Buildings::Enums::BPFS_NONE
                && DAT_TileMapState.currentMapperCommand == M_MAPPER_PITCH_DITCH) {
                if (DAT_GameSynchronyState.currentGameMode != Game::GM_SOLITARY
                    && DAT_GameSynchronyState.currentGameMode != Game::GM_SKIRMISH_SINGLE_PLAYER) {
                    // online, at most one command every 200 ms
                    DWORD now = timeGetTime();
                    if (DAT_00b98454 == 0) {
                        now = timeGetTime();
                    } else if (now - DAT_00b98454 <= 200) {
                        return;
                    }
                    DAT_00b98454 = now;
                }
                y = DAT_TileMapState.DAT_ClickedTileY;
                int const tile
                    = DAT_ViewportRenderState.translationMatrix[y].addXgetTile + DAT_TileMapState.DAT_ClickedTileX;
                if (DAT_00b96110 != tile) {
                    if (DAT_00b96110 == 0) {
                        DAT_WallAndPitchState.resetWallAndPitchState();
                    }
                    DAT_00b96110 = tile;
                    place = TRUE;
                }
            }
            if (!place) {
                if (!DAT_MouseState.draggingStopped) {
                    if (DAT_TileMapState.currentMapperCommand < M_MAPPER_CATAPULT
                        || DAT_TileMapState.currentMapperCommand > M_MAPPER_PORTABLE_SHIELD
                            && DAT_TileMapState.currentMapperCommand != M_MAPPER_ARAB_BALLISTA
                        || DAT_TileMapState.buildingPlacementFail != Map::Buildings::Enums::BPFS_NONE) {
                        DAT_TileMapState.setConstructionGFXLayerBasedOnPlacementChecks(
                            DAT_TileMapState.DAT_ClickedTileX, y,
                            (MappersEnumShort)DAT_TileMapState.currentMapperCommand, DAT_TileMapState.DAT_BuildingSize);
                        return;
                    }
                    // siege engines preview their tent one tile diagonally off, with an image offset per map
                    // orientation
                    int offsetX = 0;
                    int offsetY = 0;
                    int x = DAT_TileMapState.DAT_ClickedTileX;
                    // x before the image offset in every arm: the three locals tie for a register and MSVC serves
                    // the one it met last in an arm first
                    switch (DAT_TileMapState.mapOrientation) {
                    case Map::Enums::MO_NORTH:
                        ++x;
                        offsetX = 13;
                        ++y;
                        offsetY = 2;
                        break;
                    case Map::Enums::MO_SOUTH:
                        --x;
                        offsetX = 13;
                        --y;
                        offsetY = -30;
                        break;
                    case Map::Enums::MO_EAST:
                        --x;
                        offsetX = 45;
                        ++y;
                        offsetY = -14;
                        break;
                    case Map::Enums::MO_WEST:
                        ++x;
                        offsetX = -19;
                        --y;
                        offsetY = -12;
                        break;
                    }
                    DAT_ViewportRenderState.createFloatingLayerElement(IO::Graphics::GID_BODY_TENT, 1, offsetX, offsetY,
                        DAT_ViewportRenderState.translationMatrix[y].addXgetTile + x, 5);
                    return;
                }
                if (DAT_TileMapState.buildingPlacementFail != Map::Buildings::Enums::BPFS_NONE) {
                    if (DAT_TileMapState.buildingPlacementFailReason == Map::Buildings::BFRE_TOO_MANY_DOG_CAGES) {
                        DAT_BottomLeftTextDisplayState.setBottomLeftTextDisplayText(
                            1, DE::SHCDE::TEXT_MISC2, 2, 0, 100, 6000);
                        return;
                    }
                    if (DAT_TileMapState.buildingPlacementFailReason
                        != Map::Buildings::BFRE_DEFAULT_CANT_PLACE_THAT_THERE) {
                        DAT_BottomLeftTextDisplayState.setBottomLeftTextDisplayText(1, DE::SHCDE::TEXT_PANEL_FEEDBACK,
                            DAT_TileMapState.buildingPlacementFailReason, 0, 100, 6000);
                        OpenSHC::UI::MenuItems::InGameMenu::PlayPlacementWarning(
                            (Map::Buildings::BuildingFailReasonEnum)DAT_TileMapState.buildingPlacementFailReason);
                        return;
                    }
                    if (DAT_TileMapState.placementWarning != Map::Buildings::Enums::BPW_NONE) {
                        OpenSHC::UI::MenuItems::InGameMenu::PlayPlacementWarning(
                            (Map::Buildings::BuildingFailReasonEnum)(Map::Buildings::BFRE_DEFAULT_CANT_PLACE_THAT_THERE1
                                - DAT_TileMapState.placementWarning));
                        return;
                    }
                    if (DAT_TileMapState.currentMapperCommand == M_MAPPER_PITCH_DITCH && DAT_00b96110 != 0) {
                        return;
                    }
                    OpenSHC::UI::MenuItems::InGameMenu::PlayPlacementWarning(
                        Map::Buildings::BFRE_DEFAULT_CANT_PLACE_THAT_THERE1);
                    return;
                }
            }

            if (!DAT_GameState.checkRequiredResourcesForBuildingOrPlanToBuy(
                    DAT_TileMapState.currentMapperCommand, DAT_GameSynchronyState.currentPlayerSlotID, TRUE)) {
                return;
            }
            DAT_GameSynchronyState.DAT_GameCommandParam0 = DAT_TileMapState.DAT_ClickedTileX;
            DAT_GameSynchronyState.DAT_GameCommandParam1 = DAT_TileMapState.DAT_ClickedTileY;
            DAT_GameSynchronyState.DAT_GameCommandParam2 = DAT_TileMapState.currentMapperCommand;
            DAT_GameSynchronyState.DAT_GameCommandParam3 = DAT_TileMapState.DAT_BuildingSize;
            // gates take their variant: the main and inner gate the chosen one, the wooden and stone gates fixed values
            int rotation;
            if (DAT_TileMapState.currentMapperCommand == M_MAPPER_GATE_MAIN) {
                rotation = DAT_TileMapState.gateOrientationVariant;
            } else if (DAT_TileMapState.currentMapperCommand == M_MAPPER_GATE_INNER) {
                rotation = DAT_TileMapState.gateOrientationVariant;
            } else if (DAT_TileMapState.currentMapperCommand == M_MAPPER_GATE_WOOD1A) {
                rotation = 0;
            } else if (DAT_TileMapState.currentMapperCommand == M_MAPPER_GATE_WOOD1B) {
                rotation = 2;
            } else if (DAT_TileMapState.currentMapperCommand == M_MAPPER_GATE_WOOD1C) {
                rotation = 4;
            } else if (DAT_TileMapState.currentMapperCommand == M_MAPPER_GATE_WOOD1D) {
                rotation = 6;
            } else if (DAT_TileMapState.currentMapperCommand == M_MAPPER_GATE_STONE1B) {
                rotation = 80;
            } else if (DAT_TileMapState.currentMapperCommand == M_MAPPER_GATE_STONE1A) {
                rotation = 81;
            } else if (DAT_TileMapState.currentMapperCommand == M_MAPPER_GATE_STONE2B) {
                rotation = 80;
            } else if (DAT_TileMapState.currentMapperCommand == M_MAPPER_GATE_STONE2A) {
                rotation = 81;
            } else {
                rotation = DAT_TileMapState.uiBuildingRotation;
            }
            DAT_GameSynchronyState.DAT_GameCommandParam4 = rotation;
            DAT_HoveredState.createHoverStateElement(DAT_TileMapState.DAT_ClickedTileX,
                DAT_TileMapState.DAT_ClickedTileY, DAT_TileMapState.currentMapperCommand,
                DAT_TileMapState.DAT_BuildingSize, rotation);
            DAT_GameSynchronyState.DAT_GameCommandParam5 = DAT_TribesState.DAT_CurrentTribeID;
            DAT_GameSynchronyState.queueCommand(GCT_PLACE_BUILDING);
            // The identical scribe arms are separate case groups: the number of groups decides where MSVC splits the
            // switch (tools/compiler-internals/switch_split.py). The original's tree (pivot 324, then 190..194, tables
            // 66..177, 301..322 and 325..358) needs five groups below 190, four in 301..322 and the bear on its own.
            switch (DAT_TileMapState.currentMapperCommand) {
            case M_MAPPER_CATAPULT:
            case M_MAPPER_TREBUCHET:
            case M_MAPPER_SIEGE_TOWER:
            case M_MAPPER_BATTERING_RAM:
            case M_MAPPER_PORTABLE_SHIELD:
            case M_MAPPER_ARAB_BALLISTA:
                DAT_SFXState.playUnitSpeechEffect(21);
                DAT_TileMapState.currentMapperCommand = M_MAPPER_NULL;
                break;
            case M_MAPPER_TUNNEL_CONSTRUCTION:
                DAT_TileMapState.currentMapperCommand = M_MAPPER_NULL;
                break;
            case M_MAPPER_GARDEN1:
            case M_MAPPER_GARDEN2:
            case M_MAPPER_GARDEN3:
            case M_MAPPER_GARDEN4:
            case M_MAPPER_GARDEN5:
            case M_MAPPER_GARDEN6:
                OpenSHC::UI::MenuItems::InGameMenu::StartScribeAnimationSequence(2);
                break;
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
                OpenSHC::UI::MenuItems::InGameMenu::StartScribeAnimationSequence(2);
                break;
            case M_MAPPER_SHRINE1:
            case M_MAPPER_SHRINE2:
            case M_MAPPER_SHRINE3:
            case M_MAPPER_SHRINE4:
            case M_MAPPER_SHRINE5:
            case M_MAPPER_DANCING_BEAR:
                OpenSHC::UI::MenuItems::InGameMenu::StartScribeAnimationSequence(2);
                break;
            case M_MAPPER_POND1:
            case M_MAPPER_POND2_SMALL:
            case M_MAPPER_POND3_LARGE1:
            case M_MAPPER_POND4_LARGE2:
            case M_MAPPER_WELL:
                OpenSHC::UI::MenuItems::InGameMenu::StartScribeAnimationSequence(2);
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
                OpenSHC::UI::MenuItems::InGameMenu::StartScribeAnimationSequence(3);
                break;
            }
        }

    }
}
}
