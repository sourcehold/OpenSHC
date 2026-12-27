#include "../TroopValueState.func.hpp"

#include "OpenSHC/Map.func.hpp"
#include "OpenSHC/Map/Navigation/PathFindingState.func.hpp"
#include "OpenSHC/Map/TileMapState.func.hpp"
#include "OpenSHC/Map/Units/Behavior/UnitStanceEnum.hpp"
#include "OpenSHC/Map/Units/TroopValueStateConstants.hpp"
#include "OpenSHC/Map/Units/UnitInstructionType.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_PathFindingState.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_TribesState.hpp"
#include "OpenSHC/Globals/DAT_TroopValueState.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        using Map::Units::UnitInstructionType;
        using Map::Units::Behavior::UnitStanceEnum;
        using WindowsHelper::Enums::BOOLEnum;

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0051C8F0
        // FUNCTION: STRONGHOLDCRUSADER 0x0051C570
        BOOLEnum TroopValueState::ifNecessaryThrowOilAutomatically(int unitID)
        {
            int const tribeID = DAT_UnitsState.units[unitID].tribeID;
            int searchRadius = AOT_RADIUS;
            if (DAT_UnitsState.units[unitID].terrainOrClimbHeight > AOT_HIGH_GROUND_HEIGHT) {
                searchRadius = AOT_RADIUS_HIGH_GROUND;
            }
            if (tribeID <= 0) {
                return FALSE;
            }
            if (DAT_UnitsState.units[unitID].closestEnemyMicroDistance > AOT_MAX_ENEMY_MICRO_DISTANCE) {
                return FALSE;
            }
            int const playerID = DAT_UnitsState.units[unitID].owner;
            if (DAT_GameSynchronyState.currentPlayerFullIDArray[playerID] != -1
                && DAT_TribesState.tribes[tribeID].unitStance == Map::Units::Behavior::USE_STAND_GROUND) {
                return FALSE;
            }
            DAT_UnitsState.units[unitID].updateTickTracker++;
            if (DAT_UnitsState.units[unitID].updateTickTracker < AOT_TICKS_BETWEEN_CHECKS) {
                return FALSE;
            }
            DAT_UnitsState.units[unitID].updateTickTracker = 0;
            DAT_PathFindingState.computeTotalUnitsWithinDistance(
                playerID, 0, 0, DAT_UnitsState.units[unitID].tile, searchRadius);
            if (DAT_TribesState.tribes[tribeID].unitStance == Map::Units::Behavior::USE_AGGRESSIVE) {
                if (DAT_PathFindingState.ALGO_TotalTroopCount < 1) {
                    return FALSE;
                }
            } else if (DAT_PathFindingState.ALGO_TotalTroopCount <= AOT_SMALL_GROUP_COUNT
                && DAT_PathFindingState.ALGO_TotalTroopValue < AOT_SMALL_GROUP_MIN_VALUE) {
                return FALSE;
            }
            int const targetUnitID = DAT_PathFindingState.firstFoundUnitID;
            if (targetUnitID == 0) {
                return FALSE;
            }
            short const buildingID = DAT_TileMapState.BuildingLayer[DAT_UnitsState.units[targetUnitID].tile];
            if (buildingID != 0) {
                int buildingSize = 0;
                switch (DAT_BuildingsState.buildings[buildingID].buildingType) {
                case Map::Buildings::BT_CAMPGROUND:
                    buildingSize = 7;
                    break;
                case Map::Buildings::BT_PARADEGROUND:
                case Map::Buildings::BT_PARADEGROUND2:
                case Map::Buildings::BT_PARADEGROUND3:
                case Map::Buildings::BT_PARADEGROUND4:
                case Map::Buildings::BT_PARADEGROUND5:
                    buildingSize = 5;
                    break;
                case Map::Buildings::BT_CAMPFIRE:
                    buildingSize = 4;
                    break;
                default:
                    break;
                }
                if (buildingSize != 0) {
                    int tileIndex = 0;
                    int const buildingX = DAT_BuildingsState.buildings[buildingID].x;
                    int const buildingY = DAT_BuildingsState.buildings[buildingID].y;
                    int friendlyTroopValue = 0;
                    int enemyTroopValue = 0;
                    do {
                        DAT_TileMapState.getBuildingSizeIndexMappingData(tileIndex, buildingSize);
                        for (int tileUnitID
                            = DAT_TileMapState.UnitLayer[DAT_ViewportRenderState
                                                             .translationMatrix[DAT_TileMapState.buildingY + buildingY]
                                                             .addXgetTile
                                + DAT_TileMapState.buildingX + buildingX];
                            tileUnitID != 0; tileUnitID = DAT_UnitsState.units[tileUnitID].nextUnitOnTheSameTile) {
                            if (DAT_UnitsState.units[tileUnitID].isSelectable_OR_matchTime == 0) {
                                continue;
                            }
                            if (DAT_GameState.mapAndTime.playerTeams[DAT_UnitsState.units[unitID].owner]
                                != DAT_GameState.mapAndTime.playerTeams[DAT_UnitsState.units[tileUnitID].owner]) {
                                enemyTroopValue += DAT_TroopValueState.getValueOfTroopType(
                                    (Map::Units::UnitType)DAT_UnitsState.units[tileUnitID].unitType);
                            } else {
                                friendlyTroopValue += DAT_TroopValueState.getValueOfTroopType(
                                    (Map::Units::UnitType)DAT_UnitsState.units[tileUnitID].unitType);
                            }
                        }
                        tileIndex++;
                    } while (tileIndex < DAT_TileMapState.constructionTileCount);
                    if (friendlyTroopValue > enemyTroopValue) {
                        return FALSE;
                    }
                }
            }
            DAT_UnitsState.units[unitID].targetingType = Map::Units::UIT_THROW_OIL;
            DAT_UnitsState.units[unitID].attackAtTileX = DAT_UnitsState.units[targetUnitID].x;
            DAT_UnitsState.units[unitID].attackAtTileY = DAT_UnitsState.units[targetUnitID].y;
            DAT_UnitsState.units[unitID].animationFrame = 4;
            return TRUE;
        }

    }
}
}
