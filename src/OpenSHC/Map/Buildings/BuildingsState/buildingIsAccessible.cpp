#include "../BuildingsState.func.hpp"

#include "OpenSHC/Map/Navigation/PathFindingState.func.hpp"
#include "OpenSHC/Game/Player/Enums/BuildingEntryInfoEnum.hpp"
#include "OpenSHC/Map/LogicHelpers/Logic1.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/DAT_BuildingDefinedData.hpp"
#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_PathFindingState.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Buildings {

        using OpenSHC::WindowsHelper::Enums::BOOLEnum;

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00421A50
        // FUNCTION: STRONGHOLDCRUSADER 0x00421A40
        int BuildingsState::buildingIsAccessible(int buildingID, int amountUnk)
        {
            if (buildingID <= 0) {
                return 0;
            }
            int const campgroundArea
                = DAT_TileMapState.PathConnectionLayer[DAT_GameState.playerDataArray[this->buildings[buildingID].owner]
                        .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_CAMPGROUND]
                        .tileEntry];
            int const buildingHeight
                = DAT_TileMapState
                      .HeightLayer[DAT_ViewportRenderState.translationMatrix[this->buildings[buildingID].y].addXgetTile
                          + this->buildings[buildingID].x];
            BOOLEnum blocked = FALSE;
            if (this->buildings[buildingID].buildingEntryX == 0 && this->buildings[buildingID].buildingEntryY == 0) {
                blocked = TRUE;
            } else {
                int const entryTile
                    = DAT_ViewportRenderState.translationMatrix[this->buildings[buildingID].buildingEntryY].addXgetTile
                    + this->buildings[buildingID].buildingEntryX;
                int entryHeight = DAT_TileMapState.HeightLayer[entryTile];
                if (DAT_TileMapState.BuildingLayer[entryTile] != 0) {
                    entryHeight
                        += DAT_BuildingsState.getBuildingHeightForBuildingID(DAT_TileMapState.BuildingLayer[entryTile]);
                }
                if (buildingHeight > entryHeight + 16) {
                    blocked = TRUE;
                }
                if (entryHeight > buildingHeight + 16) {
                    blocked = TRUE;
                }
                if ((DAT_TileMapState.LogicLayer[entryTile]
                        & (LogicHelpers::L_SEA | LogicHelpers::L_ROCKY | LogicHelpers::L_BUILDING | LogicHelpers::L_TREE
                            | LogicHelpers::L_RIVER | LogicHelpers::L_CRENEL_MERLON
                            | LogicHelpers::L_KEEP_NON_MANOR_HOUSE | LogicHelpers::L_MOAT))
                    != 0) {
                    blocked = TRUE;
                }
                if (campgroundArea != 0) {
                    int const entryArea = DAT_TileMapState.PathConnectionLayer[entryTile];
                    if (entryArea != campgroundArea
                        && !DAT_BuildingDefinedData
                            .BuildingExemptFromReachabilityCheck[this->buildings[buildingID].buildingType]
                        && DAT_PathFindingState.calculateCanPlayerUnitsNavigateToAreaFromArea(
                               this->buildings[buildingID].owner, campgroundArea, entryArea, 0)
                            == 0) {
                        blocked = TRUE;
                    }
                }
            }
            this->buildings[buildingID].hasAccessToKeep = 1;
            if (!blocked) {
                return 1;
            }
            this->setBuildingInitialEntryTileTry(buildingID, 0);
            int const result = this->determineBuildingEntranceFromKeepArea(buildingID, amountUnk, FALSE);
            if (result == 0) {
                this->buildings[buildingID].hasAccessToKeep = 0;
                return 0;
            }
            return result == 2 ? 2 : 1;
        }

    }
}
}
