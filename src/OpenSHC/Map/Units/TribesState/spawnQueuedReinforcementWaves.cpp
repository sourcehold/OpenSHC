#include "../TribesState.func.hpp"

#include "OpenSHC/Map.func.hpp"
#include "OpenSHC/AI/Siege/SiegeUnitCounts.hpp"
#include "OpenSHC/AI/Tribes/AITribeType.hpp"
#include "OpenSHC/Game/GameMode.hpp"
#include "OpenSHC/Game/GameMode2.hpp"
#include "OpenSHC/Game/Player/Enums/BuildingEntryInfoEnum.hpp"
#include "OpenSHC/Game/TrailType.hpp"
#include "OpenSHC/Map/Units/TribesStateConstants.hpp"
#include "OpenSHC/Map/Units/UnitType.hpp"
#include "OpenSHC/Map/Units/UnitTypeInt.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_MapPropertiesState.hpp"
#include "OpenSHC/Globals/DAT_SH1_SiegeAdvancedMode.hpp"
#include "OpenSHC/Globals/DAT_TribesState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        using AI::Siege::SiegeUnitCounts;
        using AI::Tribes::AITribeType;
        using Game::GameMode;
        using Game::GameMode2;
        using Game::TrailType;
        using Map::Units::UnitType;
        using Map::Units::UnitTypeInt;
        using WindowsHelper::Enums::BOOLEnum;

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00527860
        // FUNCTION: STRONGHOLDCRUSADER 0x00527440
        void TribesState::spawnQueuedReinforcementWaves()
        {
            // declared ahead of their first assignment: folding them in changes the code (each one measured)
            int percent;
            int tunnelersLeft;
            int waveInterval;
            // the goods and the siege loops share one counter: one each, 99.6% -> 94.1%
            int slotIndex;
            dword newTribeID;
            dword _tribeID1;
            int destination;
            int playerID;
            int siegeCount;
            int batchSize;
            int goodsCount;
            int* campgroundEntry;
            SiegeUnitCounts* siegeCountField;
            AITribeType _tribeType;
            UnitTypeInt _unitType;
            int _unitType1Count;
            int siegePlayerID;
            // the siege loop's row offset is a variable of its own: sharing _unitType1Count swaps two stack slots
            int siegeRowOffset;
            int _destinationIndex;
            _tribeType = (AITribeType)0;

            _unitType = ((UnitType)0);
            int _destinationIndexTracker = 0;
            // one flag for the goods and the siege waves (the original keeps it in ebx with a stack home)
            BOOLEnum anySpawned = FALSE;
            if (DAT_GameCore.gameMode_2 != Game::GM_EDITOR && DAT_GameCore.gameMode_2 != Game::GM_SIEGE_THAT
                && (DAT_GameSynchronyState.currentGameMode != Game::GM_SOLITARY
                    || (((DAT_GameCore.gameMode_2 == Game::GM_CUSTOM_MAP
                             || (DAT_GameCore.gameMode_2 == Game::GM_CRUSADER_TUTORIAL))
                        || (0 < DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID]
                                .buildingEntryInfos[Game::Player::Enums::BEIE_KEEP]
                                .id))))
                && 0 <= DAT_GameState.mapAndTime.countUpTo201) {
                this->updateTribeUnitAssignments();
                if ((DAT_GameCore.gameMode_2 == Game::GM_CUSTOM_MAP)
                    || (DAT_GameCore.gameMode_2 == Game::GM_CRUSADER_TUTORIAL)) {
                    siegeCountField = &DAT_GameState.mapAndTime.siegeInformation;
                    do {
                        percent = SADP_UNCHANGED;
                        switch (DAT_GameState.mapAndTime.difficulty) {
                        case 0:
                            if (DAT_GameSynchronyState.currentPlayerSlotID == 1) {
                                percent = SADP_DIFFICULTY_0_AS_DEFENDER;
                            } else if (!DAT_SH1_SiegeAdvancedMode) {
                                percent = SADP_DIFFICULTY_0_AS_ATTACKER;
                            }
                            break;
                        case 2:
                            if (DAT_GameSynchronyState.currentPlayerSlotID == 1) {
                                percent = SADP_DIFFICULTY_2_AS_DEFENDER;
                            } else if (!DAT_SH1_SiegeAdvancedMode) {
                                percent = SADP_DIFFICULTY_2_AS_ATTACKER;
                            }
                            break;
                        case 3:
                            if (DAT_GameSynchronyState.currentPlayerSlotID == 1) {
                                percent = SADP_DIFFICULTY_3_AS_DEFENDER;
                            } else if (!DAT_SH1_SiegeAdvancedMode) {
                                percent = SADP_DIFFICULTY_3_AS_ATTACKER;
                            }
                            break;
                        }
                        siegeCountField->archers = (siegeCountField->archers * percent) / 100;
                        siegeCountField = (SiegeUnitCounts*)&siegeCountField->crossbowmen;
                    } while ((int)siegeCountField < (int)(&DAT_GameState.mapAndTime.siegeInformation + 1));
                    for (int _siegeInfoSubIndex = 0; _siegeInfoSubIndex < 20; _siegeInfoSubIndex++) {
                        if ((&DAT_GameState.mapAndTime.siegeInformation.archers)[_siegeInfoSubIndex] != 0) {
                            switch (_siegeInfoSubIndex) {
                            case 0:
                                _tribeType = AI::Tribes::AITT_ARCHERS;
                                _unitType = Map::Units::UT_E_ARCHER;
                                break;
                            case 1:
                                _tribeType = AI::Tribes::AITT_CROSSBOWMEN;
                                _unitType = Map::Units::UT_E_XBOW;
                                break;
                            case 2:
                                _tribeType = AI::Tribes::AITT_SPEARMEN;
                                _unitType = Map::Units::UT_E_SPEAR;
                                break;
                            case 3:
                                _tribeType = AI::Tribes::AITT_PIKEMEN;
                                _unitType = Map::Units::UT_E_PIKE;
                                break;
                            case 4:
                                _tribeType = AI::Tribes::AITT_MACEMEN;
                                _unitType = Map::Units::UT_E_MACE;
                                break;
                            case 5:
                                _tribeType = AI::Tribes::AITT_SWORDSMEN;
                                _unitType = Map::Units::UT_E_SWORD;
                                break;
                            case 6:
                                _tribeType = AI::Tribes::AITT_KNIGHTS;
                                _unitType = Map::Units::UT_E_KNIGHT;
                                break;
                            case 7:
                                _tribeType = AI::Tribes::AITT_LADDERMEN;
                                _unitType = Map::Units::UT_E_LADDER;
                                break;
                            case 8:
                                _tribeType = AI::Tribes::AITT_ENGINEERS;
                                _unitType = Map::Units::UT_E_ENGINEER;
                                break;
                            case 9:
                                _tribeType = AI::Tribes::AITT_HOPS_FARMER_UNK;
                                _unitType = Map::Units::UT_E_MONK;
                                break;
                            case 10:
                                _tribeType = AI::Tribes::AITT_ARAB_ARCHER;
                                _unitType = Map::Units::UT_A_ARCHER;
                                break;
                            case 11:
                                _tribeType = AI::Tribes::AITT_ARAB_SLAVE;
                                _unitType = Map::Units::UT_A_SLAVE;
                                break;
                            case 12:
                                _tribeType = AI::Tribes::AITT_ARAB_SLINGER;
                                _unitType = Map::Units::UT_A_SLINGER;
                                break;
                            case 13:
                                _tribeType = AI::Tribes::AITT_ARAB_ASSASSIN;
                                _unitType = Map::Units::UT_A_ASSASSIN;
                                break;
                            case 14:
                                _tribeType = AI::Tribes::AITT_ARAB_HORSE_ARCHER;
                                _unitType = Map::Units::UT_A_HARCHER;
                                break;
                            case 15:
                                _tribeType = AI::Tribes::AITT_ARAB_SWORDSMAN;
                                _unitType = Map::Units::UT_A_SWORDSMAN;
                                break;
                            case 16:
                                _tribeType = AI::Tribes::AITT_ARAB_FIRETHROWER;
                                _unitType = Map::Units::UT_A_FIRETHROWER;
                                break;
                            case 17:
                                _tribeType = AI::Tribes::AITT_FIRE_BALLISTA;
                                _unitType = Map::Units::UT_S_FBALLISTA;
                            }
                            do {
                                int _nUnits = DAT_GameState.mapAndTime.startGoods[_siegeInfoSubIndex + 25];
                                if (RFW_MAX_UNITS_PER_TRIBE < _nUnits) {
                                    _nUnits = RFW_MAX_UNITS_PER_TRIBE;
                                }
                                DAT_GameState.mapAndTime.startGoods[_siegeInfoSubIndex + 25] -= _nUnits;
                                _destinationIndex = _destinationIndexTracker;
                                if (39 < _destinationIndexTracker) {
                                    _destinationIndex = 0;
                                }
                                _tribeID1
                                    = DAT_TribesState.createTribeWithSpawnedUnit(_destinationIndexTracker++, _tribeType,
                                        DAT_GameState.mapAndTime.unitMoveDestinationXYPairs[0][_destinationIndex].x,
                                        DAT_GameState.mapAndTime.unitMoveDestinationXYPairs[0][_destinationIndex].y, 2,
                                        (UnitType)((int)(_unitType)), _nUnits);
                                DAT_TribesState.tribes[_tribeID1].behaviorTickCounter = 50;
                            } while (DAT_GameState.mapAndTime.startGoods[_siegeInfoSubIndex + 25] != 0);
                        }
                    }
                    tunnelersLeft = DAT_MapPropertiesState.SEC_Section1067.tunnelersCount;
                    while (tunnelersLeft) {
                        batchSize = tunnelersLeft;
                        if (RFW_MAX_UNITS_PER_TRIBE < tunnelersLeft) {
                            batchSize = RFW_MAX_UNITS_PER_TRIBE;
                        }
                        tunnelersLeft -= batchSize;
                        destination = _destinationIndexTracker;
                        if (39 < _destinationIndexTracker) {
                            destination = 0;
                        }
                        newTribeID = DAT_TribesState.createTribeWithSpawnedUnit(_destinationIndexTracker++,
                            AI::Tribes::AITT_TUNNELERS,
                            DAT_GameState.mapAndTime.unitMoveDestinationXYPairs[0][destination].x,
                            DAT_GameState.mapAndTime.unitMoveDestinationXYPairs[0][destination].y, 2,
                            Map::Units::UT_TUNNELER, batchSize);
                        DAT_TribesState.tribes[newTribeID].behaviorTickCounter = 50;
                    }
                    DAT_GameState.mapAndTime.countUpTo201 = -1;
                } else if (DAT_GameSynchronyState.currentGameMode == Game::GM_SOLITARY
                    || DAT_GameSynchronyState.currentGameMode == Game::GM_SKIRMISH_SINGLE_PLAYER
                    || !DAT_GameState.mapAndTime.skirmishNoRushTicks) {
                    if (DAT_GameSynchronyState.currentGameMode == Game::GM_SOLITARY) {
                        DAT_GameState.mapAndTime.countUpTo201++;
                        if (RFW_CAMPAIGN_INTERVAL < DAT_GameState.mapAndTime.countUpTo201) {
                            DAT_GameState.mapAndTime.countUpTo201 = 0;
                            for (slotIndex = 0; slotIndex < 10; slotIndex++) {
                                if (slotIndex == 7) {
                                    slotIndex = 8;
                                }
                                if (DAT_GameState.mapAndTime.startGoods[slotIndex + 25] != 0) {
                                    switch (slotIndex) {
                                    case 0:
                                        _tribeType = AI::Tribes::AITT_ARCHERS;
                                        _unitType = Map::Units::UT_E_ARCHER;
                                        break;
                                    case 1:
                                        _tribeType = AI::Tribes::AITT_CROSSBOWMEN;
                                        _unitType = Map::Units::UT_E_XBOW;
                                        break;
                                    case 2:
                                        _tribeType = AI::Tribes::AITT_SPEARMEN;
                                        _unitType = Map::Units::UT_E_SPEAR;
                                        break;
                                    case 3:
                                        _tribeType = AI::Tribes::AITT_PIKEMEN;
                                        _unitType = Map::Units::UT_E_PIKE;
                                        break;
                                    case 4:
                                        _tribeType = AI::Tribes::AITT_MACEMEN;
                                        _unitType = Map::Units::UT_E_MACE;
                                        break;
                                    case 5:
                                        _tribeType = AI::Tribes::AITT_SWORDSMEN;
                                        _unitType = Map::Units::UT_E_SWORD;
                                        break;
                                    case 6:
                                        _tribeType = AI::Tribes::AITT_KNIGHTS;
                                        _unitType = Map::Units::UT_E_KNIGHT;
                                        break;
                                    case 8:
                                        _tribeType = AI::Tribes::AITT_ENGINEERS;
                                        _unitType = Map::Units::UT_E_ENGINEER;
                                        break;
                                    case 9:
                                        _tribeType = AI::Tribes::AITT_HOPS_FARMER_UNK;
                                        _unitType = Map::Units::UT_E_MONK;
                                    }
                                    goodsCount = DAT_GameState.mapAndTime.startGoods[slotIndex + 25];
                                    _unitType1Count = goodsCount;
                                    if (RFW_MAX_UNITS_PER_TRIBE < goodsCount) {
                                        _unitType1Count = RFW_MAX_UNITS_PER_TRIBE;
                                    }
                                    int _playerID = 1;
                                    DAT_GameState.mapAndTime.startGoods[slotIndex + 25] = goodsCount - _unitType1Count;
                                    campgroundEntry = &DAT_GameState.playerDataArray[1]
                                                           .buildingEntryInfos[Game::Player::Enums::BEIE_CAMPGROUND]
                                                           .xEntry;
                                    do {
                                        if ((DAT_GameSynchronyState.currentPlayerFullIDArray[_playerID] != -1)
                                            || (DAT_GameSynchronyState.currentAIArray[_playerID] != 0)) {
                                            newTribeID = DAT_TribesState.spawnUnitsIntoNewTribe(
                                                _destinationIndexTracker++, _tribeType, (int)(*campgroundEntry),
                                                (int)(campgroundEntry[1]), _playerID, (UnitType)((int)(_unitType)),
                                                ((UnitType)0), _unitType1Count, 0);
                                            DAT_TribesState.tribes[newTribeID].behaviorTickCounter = 50;
                                            anySpawned = TRUE;
                                        }
                                        _playerID++;
                                        campgroundEntry += 3709;
                                    } while (_playerID < 9);
                                    break;
                                }
                            }
                            for (slotIndex = 10; slotIndex < 20; slotIndex++) {
                                if (DAT_GameState.mapAndTime.startGoods[slotIndex + 25] != 0) {
                                    switch (slotIndex) {
                                    case 10:
                                        _tribeType = AI::Tribes::AITT_ARAB_ARCHER;
                                        _unitType = Map::Units::UT_A_ARCHER;
                                        break;
                                    case 11:
                                        _tribeType = AI::Tribes::AITT_ARAB_SLAVE;
                                        _unitType = Map::Units::UT_A_SLAVE;
                                        break;
                                    case 12:
                                        _tribeType = AI::Tribes::AITT_ARAB_SLINGER;
                                        _unitType = Map::Units::UT_A_SLINGER;
                                        break;
                                    case 13:
                                        _tribeType = AI::Tribes::AITT_ARAB_ASSASSIN;
                                        _unitType = Map::Units::UT_A_ASSASSIN;
                                        break;
                                    case 14:
                                        _tribeType = AI::Tribes::AITT_ARAB_HORSE_ARCHER;
                                        _unitType = Map::Units::UT_A_HARCHER;
                                        break;
                                    case 15:
                                        _tribeType = AI::Tribes::AITT_ARAB_SWORDSMAN;
                                        _unitType = Map::Units::UT_A_SWORDSMAN;
                                        break;
                                    case 16:
                                        _tribeType = AI::Tribes::AITT_ARAB_FIRETHROWER;
                                        _unitType = Map::Units::UT_A_FIRETHROWER;
                                        break;
                                    case 17:
                                        _tribeType = AI::Tribes::AITT_FIRE_BALLISTA;
                                        _unitType = Map::Units::UT_S_FBALLISTA;
                                    }
                                    goodsCount = DAT_GameState.mapAndTime.startGoods[slotIndex + 25];
                                    _unitType1Count = goodsCount;
                                    if (RFW_MAX_UNITS_PER_TRIBE < goodsCount) {
                                        _unitType1Count = RFW_MAX_UNITS_PER_TRIBE;
                                    }
                                    playerID = 1;
                                    DAT_GameState.mapAndTime.startGoods[slotIndex + 25] = goodsCount - _unitType1Count;
                                    campgroundEntry = &DAT_GameState.playerDataArray[1]
                                                           .buildingEntryInfos[Game::Player::Enums::BEIE_CAMPGROUND]
                                                           .xEntry;
                                    do {
                                        if ((DAT_GameSynchronyState.currentPlayerFullIDArray[playerID] != -1)
                                            || (DAT_GameSynchronyState.currentAIArray[playerID] != 0)) {
                                            newTribeID = DAT_TribesState.spawnUnitsIntoNewTribe(
                                                _destinationIndexTracker++, _tribeType, (int)(*campgroundEntry),
                                                (int)(campgroundEntry[1]), playerID, (UnitType)((int)(_unitType)),
                                                ((UnitType)0), _unitType1Count, 0);
                                            DAT_TribesState.tribes[newTribeID].behaviorTickCounter = 50;
                                            anySpawned = TRUE;
                                        }
                                        playerID++;
                                        campgroundEntry += 3709;
                                    } while (playerID < 9);
                                    break;
                                }
                            }
                            if (!anySpawned) {
                                DAT_GameState.mapAndTime.countUpTo201 = -1;
                            }
                        }
                    } else {
                        DAT_GameState.mapAndTime.countUpTo201++;
                        waveInterval = RFW_TRAIL_INTERVAL;
                        if (DAT_GameCore.gameMode_2 == Game::GM_SKIRMISH_AND_MULTIPLAYER
                            && DAT_GameCore.isSkirmishTrail == TRUE
                            && DAT_GameCore.currentTrailType == Game::TT_EXTREME) {
                            waveInterval = RFW_TRAIL_INTERVAL_EXTREME;
                        }
                        if (DAT_GameState.mapAndTime.countUpTo201 > waveInterval) {
                            DAT_GameState.mapAndTime.countUpTo201 = 0;
                            siegePlayerID = 1;
                            siegeRowOffset = 20;
                            campgroundEntry = &DAT_GameState.playerDataArray[1]
                                                   .buildingEntryInfos[Game::Player::Enums::BEIE_CAMPGROUND]
                                                   .xEntry;
                            do {
                                if ((DAT_GameSynchronyState.currentPlayerFullIDArray[siegePlayerID] != -1)
                                    || (DAT_GameSynchronyState.currentAIArray[siegePlayerID] != 0)) {
                                    for (slotIndex = 0; slotIndex < 20; slotIndex++) {
                                        if (slotIndex == 7) {
                                            slotIndex = 8;
                                        }
                                        if (*(int*)(DAT_GameState.mapAndTime.unused_0x3ff00
                                                + (siegeRowOffset + slotIndex) * 4)
                                            != 0) {
                                            switch (slotIndex) {
                                            case 0:
                                                _tribeType = AI::Tribes::AITT_ARCHERS;
                                                _unitType = Map::Units::UT_E_ARCHER;
                                                break;
                                            case 1:
                                                _tribeType = AI::Tribes::AITT_CROSSBOWMEN;
                                                _unitType = Map::Units::UT_E_XBOW;
                                                break;
                                            case 2:
                                                _tribeType = AI::Tribes::AITT_SPEARMEN;
                                                _unitType = Map::Units::UT_E_SPEAR;
                                                break;
                                            case 3:
                                                _tribeType = AI::Tribes::AITT_PIKEMEN;
                                                _unitType = Map::Units::UT_E_PIKE;
                                                break;
                                            case 4:
                                                _tribeType = AI::Tribes::AITT_MACEMEN;
                                                _unitType = Map::Units::UT_E_MACE;
                                                break;
                                            case 5:
                                                _tribeType = AI::Tribes::AITT_SWORDSMEN;
                                                _unitType = Map::Units::UT_E_SWORD;
                                                break;
                                            case 6:
                                                _tribeType = AI::Tribes::AITT_KNIGHTS;
                                                _unitType = Map::Units::UT_E_KNIGHT;
                                                break;
                                            case 8:
                                                _tribeType = AI::Tribes::AITT_ENGINEERS;
                                                _unitType = Map::Units::UT_E_ENGINEER;
                                                break;
                                            case 9:
                                                _tribeType = AI::Tribes::AITT_HOPS_FARMER_UNK;
                                                _unitType = Map::Units::UT_E_MONK;
                                                break;
                                            case 10:
                                                _tribeType = AI::Tribes::AITT_ARAB_ARCHER;
                                                _unitType = Map::Units::UT_A_ARCHER;
                                                break;
                                            case 11:
                                                _tribeType = AI::Tribes::AITT_ARAB_SLAVE;
                                                _unitType = Map::Units::UT_A_SLAVE;
                                                break;
                                            case 12:
                                                _tribeType = AI::Tribes::AITT_ARAB_SLINGER;
                                                _unitType = Map::Units::UT_A_SLINGER;
                                                break;
                                            case 13:
                                                _tribeType = AI::Tribes::AITT_ARAB_ASSASSIN;
                                                _unitType = Map::Units::UT_A_ASSASSIN;
                                                break;
                                            case 14:
                                                _tribeType = AI::Tribes::AITT_ARAB_HORSE_ARCHER;
                                                _unitType = Map::Units::UT_A_HARCHER;
                                                break;
                                            case 15:
                                                _tribeType = AI::Tribes::AITT_ARAB_SWORDSMAN;
                                                _unitType = Map::Units::UT_A_SWORDSMAN;
                                                break;
                                            case 16:
                                                _tribeType = AI::Tribes::AITT_ARAB_FIRETHROWER;
                                                _unitType = Map::Units::UT_A_FIRETHROWER;
                                                break;
                                            case 17:
                                                _tribeType = AI::Tribes::AITT_FIRE_BALLISTA;
                                                _unitType = Map::Units::UT_S_FBALLISTA;
                                            }
                                            siegeCount = *(int*)(DAT_GameState.mapAndTime.unused_0x3ff00
                                                + (siegeRowOffset + slotIndex) * 4);
                                            if (RFW_MAX_UNITS_PER_TRIBE < siegeCount) {
                                                siegeCount = RFW_MAX_UNITS_PER_TRIBE;
                                            }
                                            *(int*)(DAT_GameState.mapAndTime.unused_0x3ff00
                                                + (siegeRowOffset + slotIndex) * 4) -= siegeCount;
                                            newTribeID = DAT_TribesState.spawnUnitsIntoNewTribe(
                                                _destinationIndexTracker++, _tribeType, (int)(*campgroundEntry),
                                                (int)(campgroundEntry[1]), siegePlayerID, (UnitType)((int)(_unitType)),
                                                ((UnitType)0), siegeCount, 0);
                                            DAT_TribesState.tribes[newTribeID].behaviorTickCounter = 50;
                                            anySpawned = TRUE;
                                            break;
                                        }
                                    }
                                }
                                siegeRowOffset += 20;
                                campgroundEntry += 3709;
                                siegePlayerID++;
                            } while (siegePlayerID < 9);
                            if (!anySpawned) {
                                DAT_GameState.mapAndTime.countUpTo201 = -1;
                            }
                        }
                    }
                }
            }
        }

    }
}
}
