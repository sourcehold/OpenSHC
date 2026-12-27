#include "../GameStateStructures.func.hpp"

#include "OpenSHC/Map/Units/UnitsState.func.hpp"
#include "OpenSHC/Game/GameMode.hpp"
#include "OpenSHC/Game/GameMode2.hpp"
#include "OpenSHC/Game/GameStateStructuresConstants.hpp"
#include "OpenSHC/Game/Player/Enums/BuildingEntryInfoEnum.hpp"
#include "OpenSHC/Map/Buildings/BuildingLogicalState.hpp"
#include "OpenSHC/Map/Buildings/BuildingType.hpp"
#include "OpenSHC/Map/Units/UnitType.hpp"

#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"

namespace OpenSHC {
namespace Game {

    using Map::Buildings::BuildingLogicalState;
    using Map::Buildings::BuildingType;
    using Map::Units::UnitType;

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004584B0
    // FUNCTION: STRONGHOLDCRUSADER 0x00458280
    void GameStateStructures::spawnMotherOrChild()
    {
        if (DAT_GameCore.gameMode_2 == GM_EDITOR) {
            return;
        }
        if (DAT_GameCore.gameMode_2 == GM_SIEGE_THAT) {
            return;
        }
        for (int playerID = 1; playerID < 9; ++playerID) {
            if (this->playerDataArray[playerID].buildingEntryInfos[Player::Enums::BEIE_KEEP].id <= 0
                || this->playerDataArray[playerID].buildingEntryInfos[Player::Enums::BEIE_CAMPGROUND].id <= 0) {
                continue;
            }
            if (DAT_GameSynchronyState.currentGameMode == GM_SKIRMISH_SINGLE_PLAYER) {
                if (DAT_GameState.playerDataArray[playerID].isSafeFromEnemyTroops != 0) {
                    if (DAT_GameState.playerDataArray[playerID].totalEnemyTroopValue > FMSP_ENEMY_TROOP_VALUE_UNSAFE) {
                        DAT_GameState.playerDataArray[playerID].isSafeFromEnemyTroops = 0;
                        continue;
                    }
                } else {
                    if (DAT_GameState.playerDataArray[playerID].totalEnemyTroopValue > FMSP_ENEMY_TROOP_VALUE_SAFE) {
                        continue;
                    }
                    DAT_GameState.playerDataArray[playerID].isSafeFromEnemyTroops = 1;
                }
            } else if (this->playerDataArray[playerID].sumOfTotalEnemyUnitsCount > 0) {
                continue;
            }
            int spawnBudget = (FMSP_MAX_MOTHERS_AND_CHILDREN - this->playerDataArray[playerID].childCount)
                - this->playerDataArray[playerID].motherCount;
            for (int buildingID = 0; buildingID < DAT_BuildingsState.maxBuildingsCount; ++buildingID) {
                if (DAT_BuildingsState.buildings[buildingID].logicalState == Map::Buildings::BLS_NONE
                    || DAT_BuildingsState.buildings[buildingID].logicalState == Map::Buildings::BLS_REMOVE
                    || DAT_BuildingsState.buildings[buildingID].owner != playerID
                    || DAT_BuildingsState.buildings[buildingID].fireDuration != 0
                    || (DAT_BuildingsState.buildings[buildingID].buildingType != Map::Buildings::BT_HOVEL
                        && DAT_BuildingsState.buildings[buildingID].buildingType != Map::Buildings::BT_HOUSE)) {
                    continue;
                }
                if (spawnBudget <= 0) {
                    break;
                }
                if (DAT_BuildingsState.buildings[buildingID].unitRefID == 0) {
                    short motherEntryX = DAT_BuildingsState.buildings[buildingID].buildingEntryX;
                    if (motherEntryX > 0) {
                        short motherEntryY = DAT_BuildingsState.buildings[buildingID].buildingEntryY;
                        if (motherEntryY > 0) {
                            int motherTile
                                = DAT_ViewportRenderState.translationMatrix[motherEntryY].addXgetTile + motherEntryX;
                            int motherUnitID = DAT_UnitsState.spawnUnit(playerID, playerID, motherEntryX * 8,
                                motherEntryY * 8, DAT_TileMapState.HeightLayer[motherTile], Map::Units::UT_MOTHER);
                            if (motherUnitID != 0) {
                                DAT_BuildingsState.buildings[buildingID].unitRefID = motherUnitID;
                                DAT_BuildingsState.buildings[buildingID].unitRefUID
                                    = DAT_UnitsState.units[motherUnitID].uid;
                                DAT_UnitsState.units[motherUnitID].workplaceBuildingUID
                                    = DAT_BuildingsState.buildings[buildingID].uid;
                                DAT_UnitsState.units[motherUnitID].workplaceBuildingID_1 = buildingID;
                                --spawnBudget;
                                DAT_BuildingsState.buildings[buildingID].childSpawnCountdown
                                    = (DAT_BuildingsState.buildings[buildingID].randomSeed >> 10)
                                        % FMSP_CHILD_COUNTDOWN_RANDOM_RANGE
                                    + 1;
                            }
                        }
                    }
                } else if (DAT_GameState.playerDataArray[playerID].popularity / 100
                    >= FMSP_MIN_POPULARITY_FOR_CHILDREN) {
                    --DAT_BuildingsState.buildings[buildingID].childSpawnCountdown;
                    if (DAT_BuildingsState.buildings[buildingID].childSpawnCountdown <= 0
                        && DAT_BuildingsState.buildings[buildingID].maxOccupants
                            != DAT_BuildingsState.buildings[buildingID].currentEmployeeCount) {
                        DAT_BuildingsState.buildings[buildingID].childSpawnCountdown
                            = (DAT_BuildingsState.buildings[buildingID].randomSeed >> 10)
                                % FMSP_CHILD_COUNTDOWN_RANDOM_RANGE
                            + 1;
                        short childEntryX = DAT_BuildingsState.buildings[buildingID].buildingEntryX;
                        if (childEntryX > 0) {
                            short childEntryY = DAT_BuildingsState.buildings[buildingID].buildingEntryY;
                            if (childEntryY > 0) {
                                int childTile
                                    = DAT_ViewportRenderState.translationMatrix[childEntryY].addXgetTile + childEntryX;
                                int childUnitID = DAT_UnitsState.spawnUnit(playerID, playerID, childEntryX * 8,
                                    childEntryY * 8, DAT_TileMapState.HeightLayer[childTile], Map::Units::UT_CHILD);
                                if (childUnitID != 0) {
                                    --spawnBudget;
                                    DAT_BuildingsState.buildings[buildingID]
                                        .workerID[DAT_BuildingsState.buildings[buildingID].currentEmployeeCount]
                                        = childUnitID;
                                    DAT_BuildingsState.buildings[buildingID]
                                        .workerUID[DAT_BuildingsState.buildings[buildingID].currentEmployeeCount]
                                        = DAT_UnitsState.units[childUnitID].uid;
                                    int workplaceUID = DAT_BuildingsState.buildings[buildingID].uid;
                                    ++DAT_BuildingsState.buildings[buildingID].currentEmployeeCount;
                                    DAT_UnitsState.units[childUnitID].workplaceBuildingID_1 = buildingID;
                                    DAT_UnitsState.units[childUnitID].workplaceBuildingUID = workplaceUID;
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
