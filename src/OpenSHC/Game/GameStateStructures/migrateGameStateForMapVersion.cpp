#include "../GameStateStructures.func.hpp"

#include "OpenSHC/Game.func.hpp"
#include "OpenSHC/Map/Buildings.func.hpp"
#include "OpenSHC/Map/MapPropertiesState.func.hpp"
#include "OpenSHC/Map/Navigation/PathFindingState.func.hpp"
#include "OpenSHC/Map/Units/UnitsState.func.hpp"
#include "OpenSHC/Game/GameMode2.hpp"
#include "OpenSHC/Game/GameStateStructuresConstants.hpp"
#include "OpenSHC/Game/Player/Enums/BuildingEntryInfoEnum.hpp"
#include "OpenSHC/Game/TrailType.hpp"
#include "OpenSHC/Map/Units/UnitLogicState.hpp"
#include "OpenSHC/Map/Units/UnitType.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_MapPropertiesState.hpp"
#include "OpenSHC/Globals/DAT_PathFindingState.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"

namespace OpenSHC {
namespace Game {

    using Map::Units::UnitType;

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0045C3F0
    // FUNCTION: STRONGHOLDCRUSADER 0x0045C1C0
    void GameStateStructures::migrateGameStateForMapVersion(
        PackagedFileMagicNum receivedMapVersion, PackagedFileMagicNum packagerMapVersion)
    {
#ifndef OPENSHC_EXTREME
        // the original has no Extreme trail and plays a save of one as a plain skirmish
        if (DAT_GameCore.gameMode_2 == GM_SKIRMISH_AND_MULTIPLAYER && DAT_GameCore.isSkirmishTrail == TRUE
            && DAT_GameCore.currentTrailType == TT_EXTREME) {
            DAT_GameCore.isSkirmishTrail = FALSE;
            DAT_GameCore.currentTrailType = TT_FIRST_EDITION;
        }
#endif
        OpenSHC::Game::VersionUpgradeValidateLadyAndJesterUnitRefs();
        this->recountStablesAndHorses();
        if (receivedMapVersion >= 154) {
            DAT_MapPropertiesState.pruneInvalidEventTriggerLinks();
        }
        if (receivedMapVersion != packagerMapVersion) {
            if (receivedMapVersion < 144) {
                DAT_PathFindingState.clearActiveClimbDataOfType6And7();
            }
            if (receivedMapVersion < 122) {
                OpenSHC::Game::VersionUpgradeInitPopularityAndRecruitableDefaults();
            }
            if (receivedMapVersion < 123) {
                OpenSHC::Game::VersionUpgradeResetTeams();
            }
            if (receivedMapVersion < 127) {
                for (int buildingType = 0; buildingType < 100; ++buildingType) {
                    DAT_MapPropertiesState.buildingAvailability[buildingType] = 1;
                }
            }
            if (receivedMapVersion < 130) {
                DAT_GameState.mapAndTime.populationIndex = 0;
                memset(DAT_GameState.mapAndTime.lionLocationsXY, 0, sizeof(DAT_GameState.mapAndTime.lionLocationsXY));
                DAT_GameState.mapAndTime.animalSpawnSlotCursor = 0;
                DAT_GameState.mapAndTime.isLadyEnabled = 0;
                DAT_GameState.mapAndTime.isJesterEnabled = 0;
            }
            if (receivedMapVersion < 133) {
                for (int unitID = 1; unitID < OPENSHC_MAX_UNITS; ++unitID) {
                    if (DAT_UnitsState.units[unitID].logicalState != Map::Units::ULS_INVISIBLE
                        && DAT_UnitsState.units[unitID].unitType != (UnitType)0) {
                        DAT_UnitsState.assignNameToUnit(unitID);
                    }
                }
                for (int index = 0; index < 32; ++index) {
                    DAT_GameState.mapAndTime.scenarioEventTimers[index] = 0;
                }
            }
            if (receivedMapVersion < 135) {
                // the four ten-entry arrays are reset together, exactly as the original binary does
                for (int index = 0; index < 10; ++index) {
                    DAT_GameState.mapAndTime.field_0x8[index] = 0;
                    DAT_GameState.mapAndTime.field_0x30[index] = 0;
                    DAT_GameState.mapAndTime.playerKeepTile[index] = -1;
                    DAT_GameState.mapAndTime.field_0x80[index] = -1;
                }
            }
            if (receivedMapVersion < 136) {
                DAT_GameState.mapAndTime.gameEventRelatedCountdown = 0;
                DAT_GameState.mapAndTime.signpostNoBuildDistance = SPR_DEFAULT_NO_BUILD_DISTANCE;
            }
            if (receivedMapVersion < 138) {
                for (int playerID = 1; playerID < 9; ++playerID) {
                    DAT_GameState.playerDataArray[playerID].aiHoldBackTicks = AIPT_HOLD_BACK_TICKS_START;
                }
            }
            if (receivedMapVersion < 139) {
                for (int playerID = 1; playerID < 9; ++playerID) {
                    int cowCount = 0;
                    DAT_GameState.playerDataArray[playerID].availableCows = 0;
                    int siegeEngineCount = 0;
                    for (int unitID = 1; unitID < OPENSHC_MAX_UNITS; ++unitID) {
                        if (DAT_UnitsState.units[unitID].logicalState != Map::Units::ULS_INVISIBLE
                            && DAT_UnitsState.units[unitID].unitType != (UnitType)0
                            && DAT_UnitsState.units[unitID].owner == playerID) {
                            if (DAT_UnitsState.units[unitID].unitType == Map::Units::UT_COW) {
                                ++cowCount;
                            }
                            if (DAT_UnitsState.units[unitID].unitType == Map::Units::UT_S_CATAPULT
                                || DAT_UnitsState.units[unitID].unitType == Map::Units::UT_S_TREBUCHET) {
                                ++siegeEngineCount;
                            }
                        }
                    }
                    if (DAT_GameState.playerDataArray[playerID].buildingEntryInfos[Player::Enums::BEIE_KEEP].id != 0) {
                        DAT_GameState.playerDataArray[playerID].availableCows = cowCount;
                    } else {
                        DAT_GameState.playerDataArray[playerID].availableCows = siegeEngineCount;
                    }
                }
            }
            if (receivedMapVersion < 141) {
                for (int index = 0; index < 10; ++index) {
                    DAT_GameState.mapAndTime.field_0x8[index] = DAT_GameState.mapAndTime.field3124_0x26d4[index];
                    DAT_GameState.mapAndTime.field_0x30[index] = DAT_GameState.mapAndTime.field3134_0x26fc[index];
                    DAT_GameState.mapAndTime.playerKeepTile[index] = DAT_GameState.mapAndTime.field3144_0x2724[index];
                    DAT_GameState.mapAndTime.field_0x80[index] = DAT_GameState.mapAndTime.field3154_0x274c[index];
                }
            }
            if (receivedMapVersion < 143 && DAT_GameCore.gameMode_2 == GM_CAMPAIGN_MISSION) {
                for (int unitID = 1; unitID < OPENSHC_MAX_UNITS; ++unitID) {
                    if (DAT_UnitsState.units[unitID].logicalState != Map::Units::ULS_INVISIBLE
                        && ((DAT_UnitsState.units[unitID].unitType == Map::Units::UT_JESTER
                                && DAT_GameState.mapAndTime.isJesterEnabled == 0)
                            || (DAT_UnitsState.units[unitID].unitType == Map::Units::UT_LADY
                                && DAT_GameState.mapAndTime.isLadyEnabled == 0))) {
                        DAT_UnitsState.units[unitID].logicalState = Map::Units::ULS_REMOVE;
                    }
                }
            }
            if (receivedMapVersion < 148) {
                for (int playerID = 1; playerID < 9; ++playerID) {
                    for (int foodType = 0; foodType < 4; ++foodType) {
                        DAT_GameState.playerDataArray[playerID].isFoodTypeBanned[foodType] = 0;
                    }
                }
            }
            if (receivedMapVersion < 153) {
                DAT_MapPropertiesState.resetEuroUnitRestrictions();
            }
            if (receivedMapVersion < 154) {
                DAT_MapPropertiesState.removeProcessedInvasionEvents();
            }
            if (receivedMapVersion < 156) {
                for (int playerID = 0; playerID < 9; ++playerID) {
                    DAT_GameState.playerDataArray[playerID].sumOfTotalEnemyUnitsCount
                        = DAT_GameState.playerDataArray[playerID].enemies;
                }
                DAT_GameState.mapAndTime.skirmishStrongWalls = 0;
                DAT_GameState.mapAndTime.skirmishAlliances = 0;
            }
            if (receivedMapVersion < 158) {
                for (int playerID = 0; playerID < 9; ++playerID) {
                    for (int assemblyPoint = 0; assemblyPoint < 7; ++assemblyPoint) {
                        DAT_GameState.playerDataArray[playerID].barracksAssemblyPoints[assemblyPoint].x = 0;
                        DAT_GameState.playerDataArray[playerID].barracksAssemblyPoints[assemblyPoint].y = 0;
                    }
                }
            }
            if (receivedMapVersion < 162) {
                for (int playerID = 1; playerID < 9; ++playerID) {
                    DAT_GameState.mapAndTime.playerBuildingInfoIndex[playerID] = 0;
                    for (int buildingSlot = 0; buildingSlot < 2000; ++buildingSlot) {
                        DAT_GameState.mapAndTime.playerEnemyBuildingIDs[playerID][buildingSlot] = 0;
                    }
                }
            }
            if (receivedMapVersion < 163) {
                for (int playerID = 1; playerID < 9; ++playerID) {
                    for (int enemySlot = 0; enemySlot < DAT_GameState.playerDataArray[playerID].enemies; ++enemySlot) {
                        DAT_GameState.mapAndTime.playerEnemenyUnitUIDShortList[playerID][enemySlot]
                            = DAT_UnitsState.units[DAT_GameState.playerDataArray[playerID].enemyIDArray[enemySlot]].uid;
                    }
                }
            }
            if (receivedMapVersion < 164) {
                this->mapAndTime.dayTicks = 100;
                this->mapAndTime.weekTicks = 100;
                this->mapAndTime.monthTicks = 100;
            }
            if (receivedMapVersion < 166) {
                this->mapAndTime.skirmishNoCowThrowing = 0;
                this->mapAndTime.skirmishNoDogs = 0;
                this->mapAndTime.skirmishNoRushTicks = 0;
                this->mapAndTime.skirmishNoRushTicksLeft = 0;
            }
            if (receivedMapVersion < 168) {
                for (int playerID = 0; playerID < 9; ++playerID) {
                    for (int assemblyPoint = 0; assemblyPoint < 7; ++assemblyPoint) {
                        DAT_GameState.playerDataArray[playerID].mercenaryAssemblyPoints[assemblyPoint][0] = 0;
                        DAT_GameState.playerDataArray[playerID].mercenaryAssemblyPoints[assemblyPoint][1] = 0;
                    }
                    for (int assemblyPoint = 0; assemblyPoint < 5; ++assemblyPoint) {
                        DAT_GameState.playerDataArray[playerID].specialBuildingAssemblyPoints[assemblyPoint].x = 0;
                        DAT_GameState.playerDataArray[playerID].specialBuildingAssemblyPoints[assemblyPoint].y = 0;
                    }
                }
            }
        }
    }

}
}
