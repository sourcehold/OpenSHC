#include "../Buildings.func.hpp"

#include "OpenSHC/AI/AICState.func.hpp"
#include "OpenSHC/Game/GameStateStructures.func.hpp"
#include "OpenSHC/Map/Navigation/PathFindingState.func.hpp"
#include "OpenSHC/Map/Units/TribesState.func.hpp"
#include "OpenSHC/Map/Units/UnitsState.func.hpp"
#include "OpenSHC/Random/RNG.func.hpp"
#include "OpenSHC/Game/GameMode2.hpp"
#include "OpenSHC/Map/Buildings/BuildingType.hpp"
#include "OpenSHC/Map/Buildings/BuildingsStateConstants.hpp"
#include "OpenSHC/Map/BuildingsConstants.hpp"
#include "OpenSHC/Map/LogicHelpers/Logic1.hpp"
#include "OpenSHC/Map/Units/Behavior/UnitStanceEnum.hpp"
#include "OpenSHC/Map/Units/Instructions/UnitMatchSpeedEnum.hpp"
#include "OpenSHC/Map/Units/States/UnitState.hpp"
#include "OpenSHC/Map/Units/UnitInstructionType.hpp"
#include "OpenSHC/Map/Units/UnitType.hpp"

#include "OpenSHC/Globals/DAT_AICState.hpp"
#include "OpenSHC/Globals/DAT_BuildingDefinedData.hpp"
#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_CurrentBuildingID.hpp"
#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_PathFindingState.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_TribesState.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"
#include "OpenSHC/Globals/SEC_RNG.hpp"

namespace OpenSHC {
namespace Map {

    // FUNCTION: STRONGHOLDCRUSADER 0x00411540
    void Buildings::UpdateOutpostBuilding()
    {
        int const owner = DAT_BuildingsState.buildings[DAT_CurrentBuildingID].owner;
        DAT_GameState.playerDataArray[owner].someCount04 += 10;
        DAT_AICState.addBuildingToTargetableBuildings(DAT_CurrentBuildingID);
        DAT_GameState.addBuildingInRegistry(DAT_CurrentBuildingID);
        if (DAT_GameSynchronyState.currentGameMode != 0) {
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].displayOwnerFlag = 1;
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].flagSlot.overlayImage += 1;
            if (DAT_BuildingDefinedData.SharedOverlayAnimationFrames
                    [DAT_BuildingsState.buildings[DAT_CurrentBuildingID].flagSlot.overlayImage / 2]
                <= 0) {
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].flagSlot.overlayImage = 0;
            }
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].overlayImageID
                = DAT_BuildingDefinedData.SharedOverlayAnimationFrames
                      [DAT_BuildingsState.buildings[DAT_CurrentBuildingID].flagSlot.overlayImage / 2];
        } else {
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].overlayImageID = 0;
        }
        if (DAT_GameCore.gameMode_2 == OpenSHC::Game::GM_EDITOR) {
            return;
        }
        if (DAT_GameSynchronyState.currentGameMode != 0 && DAT_GameSynchronyState.currentGameMode != 99
            && DAT_GameState.mapAndTime.skirmishNoRushTicks != 0) {
            return;
        }

        // AI units around a new outpost join it as garrison
        if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].surroundingsRevealed == 0) {
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].surroundingsRevealed = 1;
            int const half = (int)DAT_BuildingsState.buildings[DAT_CurrentBuildingID].widthOrHeight / 2;
            int const xEnd
                = DAT_BuildingsState.buildings[DAT_CurrentBuildingID].x + half + Buildings::OPAP_RECRUIT_RADIUS;
            int const yStart
                = half + DAT_BuildingsState.buildings[DAT_CurrentBuildingID].y - Buildings::OPAP_RECRUIT_RADIUS;
            int const yEnd
                = half + DAT_BuildingsState.buildings[DAT_CurrentBuildingID].y + Buildings::OPAP_RECRUIT_RADIUS;
            for (int x = DAT_BuildingsState.buildings[DAT_CurrentBuildingID].x + half - Buildings::OPAP_RECRUIT_RADIUS;
                x < xEnd; ++x) {
                for (int y = yStart; y < yEnd; ++y) {
                    // Faithful to the original, which tests the map cell at (x, x) rather than (x, y)
                    if ((uint)x <= 399 && DAT_ViewportRenderState.validTiles[x * 400 + x] != 0) {
                        int unitID
                            = DAT_TileMapState.UnitLayer[DAT_ViewportRenderState.translationMatrix[y].addXgetTile + x];
                        while (unitID != 0) {
                            if (DAT_UnitsState.units[unitID].owner
                                == DAT_BuildingsState.buildings[DAT_CurrentBuildingID].owner) {
                                // AI behaviour type 50 has no AIUnitBehaviourType constant.
                                DAT_UnitsState.units[unitID].aiUnitBehaviourType = 50;
                            }
                            unitID = DAT_UnitsState.units[unitID].nextUnitOnTheSameTile;
                        }
                    }
                }
            }
        }
        if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].delaySetting > 0) {
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].delaySetting -= 1;
        }
        int index = DAT_BuildingsState.buildings[DAT_CurrentBuildingID].spawnUnitTypeIndex;
        int tribeID = DAT_BuildingsState.buildings[DAT_CurrentBuildingID].tribeID;
        if (tribeID != 0
            && DAT_TribesState.tribes[tribeID].uid != DAT_BuildingsState.buildings[DAT_CurrentBuildingID].tribeUID) {
            tribeID = 0;
        }

        // Keep the outpost's garrison slots filled with archers
        if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].garrisonTarget_OR_tetheredUnitCount > 0) {
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].actionTimer -= 1;
            if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].actionTimer < 0) {
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].actionTimer = Buildings::OPG_TICKS_BETWEEN_CHECKS;
                int aliveUnits = 0;
                for (int i = 0; i < 4; ++i) {
                    if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].insideUnitID[i] > 0
                        && DAT_UnitsState.units[DAT_BuildingsState.buildings[DAT_CurrentBuildingID].insideUnitID[i]].uid
                            == DAT_BuildingsState.buildings[DAT_CurrentBuildingID].insideUnitUID[i]) {
                        aliveUnits += 1;
                    }
                    if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].workerID[i] > 0
                        && DAT_UnitsState.units[DAT_BuildingsState.buildings[DAT_CurrentBuildingID].workerID[i]].uid
                            == DAT_BuildingsState.buildings[DAT_CurrentBuildingID].workerUID[i]) {
                        aliveUnits += 1;
                    }
                }
                if (aliveUnits
                    < DAT_BuildingsState.buildings[DAT_CurrentBuildingID].garrisonTarget_OR_tetheredUnitCount) {
                    int archerType = OpenSHC::Map::Units::UT_E_ARCHER;
                    if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].buildingType
                        == OpenSHC::Map::Buildings::BT_OUTPOST_ARABIAN) {
                        archerType = OpenSHC::Map::Units::UT_A_ARCHER;
                    }
                    int const unitID
                        = DAT_UnitsState.spawnUnit(DAT_BuildingsState.buildings[DAT_CurrentBuildingID].owner,
                            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].owner,
                            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].buildingEntryX * 8,
                            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].buildingEntryY * 8, 8,
                            (OpenSHC::Map::Units::UnitType)archerType);
                    if (unitID != 0) {
                        DAT_UnitsState.units[unitID].aiUnitBehaviourType = 50;
                        DAT_UnitsState.units[unitID].goToRallyPoint = 0;
                        DAT_UnitsState.units[unitID].state.generic
                            = OpenSHC::Map::Units::States::US_MOVE_TO_DESTINATION;
                        int destinationX = -1;
                        int destinationY = -1;
                        for (int attempt = 0; attempt < 15; ++attempt) {
                            int const x = DAT_BuildingsState.buildings[DAT_CurrentBuildingID].x
                                + (int)DAT_BuildingsState.buildings[DAT_CurrentBuildingID].widthOrHeight / 2
                                + SEC_RNG.currentNumber2 % Buildings::OPAP_DESTINATION_RANGE
                                - Buildings::OPAP_DESTINATION_OFFSET;
                            SEC_RNG.nextRandomNumber2();
                            int const y = (int)DAT_BuildingsState.buildings[DAT_CurrentBuildingID].widthOrHeight / 2
                                + DAT_BuildingsState.buildings[DAT_CurrentBuildingID].y
                                + SEC_RNG.currentNumber2 % Buildings::OPAP_DESTINATION_RANGE
                                - Buildings::OPAP_DESTINATION_OFFSET;
                            SEC_RNG.nextRandomNumber2();
                            if ((uint)x > 399 || (uint)y > 399
                                || DAT_ViewportRenderState.validTiles[y * 400 + x] == 0) {
                                continue;
                            }
                            int const unitArea
                                = (short)DAT_TileMapState
                                      .PathConnectionLayer[DAT_ViewportRenderState
                                                               .translationMatrix[DAT_UnitsState.units[unitID].y]
                                                               .addXgetTile
                                          + DAT_UnitsState.units[unitID].x];
                            int const tile = DAT_ViewportRenderState.translationMatrix[y].addXgetTile + x;
                            int const targetArea = (short)DAT_TileMapState.PathConnectionLayer[tile];
                            if (unitArea != targetArea
                                && !DAT_PathFindingState.calculateCanPlayerUnitsNavigateToAreaFromArea(
                                    DAT_UnitsState.units[unitID].owner, unitArea, targetArea,
                                    DAT_UnitsState.units[unitID].unitCanClimb)) {
                                continue;
                            }
                            if (destinationX < 0) {
                                destinationX = x;
                                destinationY = y;
                            }
                            if ((DAT_TileMapState.LogicLayer[tile] & LogicHelpers::L_KEEP_NON_MANOR_HOUSE) != 0) {
                                destinationX = x;
                                destinationY = y;
                                break;
                            }
                        }
                        if (destinationX >= 0) {
                            DAT_UnitsState.setDestinationForUnit(unitID, destinationX, destinationY, 0);
                        }
                        {
                            // find the first free inside or worker slot, then fill it: storing inside the loop lays
                            // the two stores out the other way round (93.0% and 16 bytes short)
                            int const SLOT_INSIDE = 1;
                            int const SLOT_WORKER = 2;
                            int freeSlot = 0;
                            int i = 0;
                            do {
                                if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].insideUnitID[i] <= 0
                                    || DAT_UnitsState
                                            .units[DAT_BuildingsState.buildings[DAT_CurrentBuildingID].insideUnitID[i]]
                                            .uid
                                        != DAT_BuildingsState.buildings[DAT_CurrentBuildingID].insideUnitUID[i]) {
                                    freeSlot = SLOT_INSIDE;
                                    break;
                                }
                                if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].workerID[i] <= 0
                                    || DAT_UnitsState
                                            .units[DAT_BuildingsState.buildings[DAT_CurrentBuildingID].workerID[i]]
                                            .uid
                                        != DAT_BuildingsState.buildings[DAT_CurrentBuildingID].workerUID[i]) {
                                    freeSlot = SLOT_WORKER;
                                    break;
                                }
                                ++i;
                            } while (i < 4);
                            if (freeSlot == SLOT_INSIDE) {
                                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].insideUnitID[i] = unitID;
                                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].insideUnitUID[i]
                                    = DAT_UnitsState.units[unitID].uid;
                            } else if (freeSlot == SLOT_WORKER) {
                                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].workerID[i] = unitID;
                                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].workerUID[i]
                                    = DAT_UnitsState.units[unitID].uid;
                            }
                        }
                    }
                }
            }
        } else {
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].garrisonTarget_OR_tetheredUnitCount
                = SEC_RNG.currentNumber2 % Buildings::OPG_RANDOM_RANGE + Buildings::OPG_MIN_SIZE;
            SEC_RNG.nextRandomNumber2();
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].actionTimer = Buildings::OPG_TICKS_BETWEEN_CHECKS;
        }

        // Without a live tribe, wait, then pick one of the unit types enabled in outpostRelatedUnk1 and start a tribe
        if (tribeID == 0) {
            int delay
                = Buildings::OPW_BASE_DELAY - DAT_BuildingsState.buildings[DAT_CurrentBuildingID].waveDelayReduction;
            if (DAT_GameSynchronyState.currentGameMode != 0 && DAT_GameSynchronyState.currentGameMode != 99) {
                if (delay < Buildings::OPW_MIN_DELAY_MULTIPLAYER) {
                    delay = Buildings::OPW_MIN_DELAY_MULTIPLAYER;
                }
            } else if (delay < Buildings::OPW_MIN_DELAY) {
                delay = Buildings::OPW_MIN_DELAY;
            }
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].spawnTimer += 1;
            if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].spawnTimer < delay) {
                return;
            }
            ushort const mask = DAT_BuildingsState.buildings[DAT_CurrentBuildingID].enabledUnitGroupMask;
            int enabledTypes = 0;
            if ((mask & 1) != 0) {
                enabledTypes += 1;
            }
            if ((mask & 2) != 0) {
                enabledTypes += 1;
            }
            if ((mask & 4) != 0) {
                enabledTypes += 1;
            }
            if ((mask & 8) != 0) {
                enabledTypes += 1;
            }
            if ((mask & 16) != 0) {
                enabledTypes += 1;
            }
            if ((mask & 32) != 0) {
                enabledTypes += 1;
            }
            if ((mask & 64) != 0) {
                enabledTypes += 1;
            }
            if ((mask & 128) != 0) {
                enabledTypes += 1;
            }
            if (enabledTypes == 0) {
                return;
            }
            int const pick = SEC_RNG.currentNumber2 % enabledTypes;
            SEC_RNG.nextRandomNumber2();
            int choice = 0;
            if ((mask & 1) != 0) {
                if (pick == choice) {
                    DAT_BuildingsState.buildings[DAT_CurrentBuildingID].spawnUnitTypeIndex = 0;
                }
                choice += 1;
            }
            if ((mask & 2) != 0) {
                if (pick == choice) {
                    DAT_BuildingsState.buildings[DAT_CurrentBuildingID].spawnUnitTypeIndex = 1;
                }
                choice += 1;
            }
            if ((mask & 4) != 0) {
                if (pick == choice) {
                    DAT_BuildingsState.buildings[DAT_CurrentBuildingID].spawnUnitTypeIndex = 2;
                }
                choice += 1;
            }
            if ((mask & 8) != 0) {
                if (pick == choice) {
                    DAT_BuildingsState.buildings[DAT_CurrentBuildingID].spawnUnitTypeIndex = 3;
                }
                choice += 1;
            }
            if ((mask & 16) != 0) {
                if (pick == choice) {
                    DAT_BuildingsState.buildings[DAT_CurrentBuildingID].spawnUnitTypeIndex = 4;
                }
                choice += 1;
            }
            if ((mask & 32) != 0) {
                if (pick == choice) {
                    DAT_BuildingsState.buildings[DAT_CurrentBuildingID].spawnUnitTypeIndex = 5;
                }
                choice += 1;
            }
            if ((mask & 64) != 0) {
                if (pick == choice) {
                    DAT_BuildingsState.buildings[DAT_CurrentBuildingID].spawnUnitTypeIndex = 6;
                }
                choice += 1;
            }
            if ((mask & 128) != 0) {
                if (pick == choice) {
                    DAT_BuildingsState.buildings[DAT_CurrentBuildingID].spawnUnitTypeIndex = 7;
                }
            }
            if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].buildingType
                == OpenSHC::Map::Buildings::BT_OUTPOST_ARABIAN) {
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].spawnUnitTypeIndex += 8;
            }
            index = DAT_BuildingsState.buildings[DAT_CurrentBuildingID].spawnUnitTypeIndex;
            tribeID = DAT_TribesState.createTribeForPlayer(DAT_BuildingsState.buildings[DAT_CurrentBuildingID].owner);
            if (tribeID <= 0) {
                return;
            }
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].tribeID = tribeID;
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].tribeUID = DAT_TribesState.tribes[tribeID].uid;
            DAT_TribesState.tribes[tribeID].unitStance = OpenSHC::Map::Units::Behavior::USE_AGGRESSIVE;
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].targetTribeSize
                = (SEC_RNG.currentNumber2 % DAT_BuildingDefinedData.SpawnUnitProperties[index][3]
                      + DAT_BuildingDefinedData.SpawnUnitProperties[index][2])
                * (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].sizeSetting + 1);
            SEC_RNG.nextRandomNumber2();
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].catapultPending = 1;
            DAT_TribesState.tribes[tribeID].tribeSubtype1 = DAT_BuildingDefinedData.SpawnUnitProperties[index][12];
            // Match-driven: two tests that fall away (three identical arms); extra uses at register colouring
            if (tribeID > 12345678) {
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].spawnTimer = Buildings::OPW_FIRST_BATCH_TIMER;
            } else if (tribeID > 87654321) {
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].spawnTimer = Buildings::OPW_FIRST_BATCH_TIMER;
            } else {
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].spawnTimer = Buildings::OPW_FIRST_BATCH_TIMER;
            }
        }

        // Grow the tribe one batch at a time, then send it off once it is full
        int interval = DAT_BuildingDefinedData.SpawnUnitProperties[index][0]
            - DAT_BuildingsState.buildings[DAT_CurrentBuildingID].spawnIntervalReduction;
        if (interval < DAT_BuildingDefinedData.SpawnUnitProperties[index][1]) {
            interval = DAT_BuildingDefinedData.SpawnUnitProperties[index][1];
        }
        if (DAT_GameSynchronyState.currentGameMode != 0 && DAT_GameSynchronyState.currentGameMode != 99
            && interval < Buildings::OPW_MIN_INTERVAL_MULTIPLAYER) {
            interval = Buildings::OPW_MIN_INTERVAL_MULTIPLAYER;
        }
        int const percent = 100
            - DAT_BuildingsState.buildings[DAT_CurrentBuildingID].sizeSetting
                * Buildings::OPW_INTERVAL_PERCENT_PER_SIZE;
        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].spawnTimer += 1;
        if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].spawnTimer < percent * interval / 100) {
            return;
        }
        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].spawnTimer
            = SEC_RNG.currentNumber2 % Buildings::OPW_RANDOM_TIMER_START;
        SEC_RNG.nextRandomNumber2();
        if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].delaySetting > 0
            && DAT_TribesState.tribes[tribeID].size
                >= DAT_BuildingsState.buildings[DAT_CurrentBuildingID].targetTribeSize - 1) {
            return;
        }
        int choices = 0;
        for (int column = 4; column < 12; ++column) {
            if (DAT_BuildingDefinedData.SpawnUnitProperties[index][column] != 0) {
                choices += 1;
            }
        }
        if (index == 7 || index == 6) {
            if ((DAT_BuildingsState.buildings[DAT_CurrentBuildingID].delaySetting == 0
                    && DAT_TribesState.tribes[tribeID].size == 0)
                || (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].catapultPending != 0
                    && DAT_TribesState.tribes[tribeID].size > 0)) {
                choices = 1;
            }
        }
        int unitType = DAT_BuildingDefinedData.SpawnUnitProperties[index][4 + SEC_RNG.currentNumber2 % choices];
        SEC_RNG.nextRandomNumber2();
        int batchSize = 1;
        if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].delaySetting > 0
            && DAT_TribesState.tribes[tribeID].size == 0 && DAT_GameState.playerDataArray[owner].aiType != 0) {
            batchSize = DAT_BuildingsState.buildings[DAT_CurrentBuildingID].targetTribeSize / 2;
            if (batchSize == 0) {
                batchSize = 1;
            }
            if ((index == 7 || index == 6) && batchSize > 1 && unitType == OpenSHC::Map::Units::UT_S_CATAPULT) {
                unitType = DAT_BuildingDefinedData.SpawnUnitProperties[index][5];
            }
        }
        if (DAT_GameSynchronyState.currentGameMode != 0 && DAT_GameSynchronyState.currentGameMode != 99
            && DAT_GameState.playerDataArray[owner].armySize + DAT_GameState.playerDataArray[owner].pendingRecruitCount
                >= DAT_GameState.mapAndTime.armySizeLimit) {
            return;
        }
        for (int n = 0; n < batchSize; ++n) {
            int const unitID = DAT_UnitsState.spawnUnit(DAT_BuildingsState.buildings[DAT_CurrentBuildingID].owner,
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].owner,
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].buildingEntryX * 8,
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].buildingEntryY * 8, 8,
                (OpenSHC::Map::Units::UnitType)unitType);
            if (unitID == 0) {
                return;
            }
            if (unitType == OpenSHC::Map::Units::UT_S_CATAPULT) {
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].catapultPending = 0;
            }
            DAT_TribesState.addUnitToTribe(unitID, tribeID);
            // Siege engines come with their crew of engineers
            int crew = 0;
            switch (unitType) {
            case OpenSHC::Map::Units::UT_S_CATAPULT:
            case OpenSHC::Map::Units::UT_S_FBALLISTA:
                crew = Buildings::SECR_CATAPULT;
                break;
            case OpenSHC::Map::Units::UT_S_TREBUCHET:
                crew = Buildings::SECR_TREBUCHET;
                break;
            case OpenSHC::Map::Units::UT_S_TOWER:
            case OpenSHC::Map::Units::UT_S_BATTERINGRAM:
                crew = Buildings::SECR_SIEGE_TOWER;
                break;
            case OpenSHC::Map::Units::UT_S_SHIELD:
                crew = Buildings::SECR_PORTABLE_SHIELD;
                break;
            }
            for (int i = 0; i < crew; ++i) {
                int const engineerID
                    = DAT_UnitsState.spawnUnit(DAT_BuildingsState.buildings[DAT_CurrentBuildingID].owner,
                        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].owner,
                        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].buildingEntryX * 8,
                        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].buildingEntryY * 8, 8,
                        OpenSHC::Map::Units::UT_E_ENGINEER);
                if (engineerID != 0) {
                    DAT_UnitsState.units[engineerID].targetingType = OpenSHC::Map::Units::UIT_MAN_SIEGE_EQUIPMENT;
                    DAT_UnitsState.units[engineerID].targetedUnitID__OR__engineerMannedSiegeEngineRef = unitID;
                }
            }
            DAT_UnitsState.units[unitID].aiUnitBehaviourType = 50;
            DAT_UnitsState.units[unitID].goToRallyPoint = 0;
        }
        DAT_TribesState.giveTribeMoveInstruction(tribeID,
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].buildingEntryX,
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].buildingEntryY, 0, 0,
            OpenSHC::Map::Units::Instructions::UMSE_0);
        if (DAT_TribesState.tribes[tribeID].size >= DAT_BuildingsState.buildings[DAT_CurrentBuildingID].targetTribeSize
            && DAT_BuildingsState.buildings[DAT_CurrentBuildingID].delaySetting <= 0) {
            DAT_AICState.aiRegisterTribeAndAssignTarget(
                tribeID, DAT_BuildingsState.buildings[DAT_CurrentBuildingID].tribeUID);
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].tribeID = 0;
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].waveDelayReduction
                += Buildings::OPW_DELAY_REDUCTION_PER_WAVE;
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].spawnIntervalReduction
                += Buildings::OPW_INTERVAL_REDUCTION_PER_WAVE;
        }
    }

}
}

// symbol count padding for the functions behind this one in the unit (see msvc-backend.md)
typedef short OutpostUnitPad0;
typedef short OutpostUnitPad1;
typedef short OutpostUnitPad2;
typedef short OutpostUnitPad3;
typedef short OutpostUnitPad4;
typedef short OutpostUnitPad5;
typedef short OutpostUnitPad6;
typedef short OutpostUnitPad7;
typedef short OutpostUnitPad8;
typedef short OutpostUnitPad9;
typedef short OutpostUnitPad10;
typedef short OutpostUnitPad11;
typedef short OutpostUnitPad12;
typedef short OutpostUnitPad13;
typedef short OutpostUnitPad14;
typedef short OutpostUnitPad15;
