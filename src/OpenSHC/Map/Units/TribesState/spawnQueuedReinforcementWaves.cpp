#include "../TribesState.func.hpp"

#include "OpenSHC/Map.func.hpp"
#include "OpenSHC/AI/Siege/SiegeUnitCounts.hpp"
#include "OpenSHC/AI/Tribes/AITribeType.hpp"
#include "OpenSHC/Game/GameMode.hpp"
#include "OpenSHC/Game/GameMode2.hpp"
#include "OpenSHC/Game/Player/Enums/BuildingEntryInfoEnum.hpp"
#include "OpenSHC/Game/TrailType.hpp"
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
            int _destinationIndex;
            _tribeType = (AITribeType)0;
            BOOLEnum siegeSpawned = FALSE;

            _unitType = ((UnitType)0);
            int _destinationIndexTracker = 0;
            BOOLEnum goodsSpawned = FALSE;
            if (DAT_GameCore::instance.gameMode_2 != Game::GM_EDITOR
                && DAT_GameCore::instance.gameMode_2 != Game::GM_SIEGE_THAT
                && (DAT_GameSynchronyState::instance.currentGameMode != Game::GM_SOLITARY
                    || (((DAT_GameCore::instance.gameMode_2 == Game::GM_BUILDERUnk
                             || (DAT_GameCore::instance.gameMode_2 == Game::GM_CRUSADER_TUTORIAL))
                        || (0 < DAT_GameState::instance
                                .playerDataArray[DAT_GameSynchronyState::instance.currentPlayerSlotID]
                                .buildingEntryInfos[Game::Player::Enums::BEIE_KEEP]
                                .id))))
                && 0 <= DAT_GameState::instance.mapAndTime.countUpTo201) {
                MACRO_CALL_MEMBER(Map::Units::TribesState_Func::updateTribeUnitAssignments, this)();
                if ((DAT_GameCore::instance.gameMode_2 == Game::GM_BUILDERUnk)
                    || (DAT_GameCore::instance.gameMode_2 == Game::GM_CRUSADER_TUTORIAL)) {
                    siegeCountField = &DAT_GameState::instance.mapAndTime.siegeInformation;
                    do {
                        percent = 100;
                        switch (DAT_GameState::instance.mapAndTime.difficulty) {
                        case 0:
                            if (DAT_GameSynchronyState::instance.currentPlayerSlotID == 1) {
                                percent = 67;
                            } else if (!DAT_SH1_SiegeAdvancedMode::instance) {
                                percent = 167;
                            }
                            break;
                        case 2:
                            if (DAT_GameSynchronyState::instance.currentPlayerSlotID == 1) {
                                percent = 133;
                            } else if (!DAT_SH1_SiegeAdvancedMode::instance) {
                                percent = 75;
                            }
                            break;
                        case 3:
                            if (DAT_GameSynchronyState::instance.currentPlayerSlotID == 1) {
                                percent = 167;
                            } else if (!DAT_SH1_SiegeAdvancedMode::instance) {
                                percent = 50;
                            }
                            break;
                        }
                        siegeCountField->archers = (siegeCountField->archers * percent) / 100;
                        siegeCountField = (SiegeUnitCounts*)&siegeCountField->crossbowmen;
                    } while ((int)siegeCountField < (int)(&DAT_GameState::instance.mapAndTime.siegeInformation + 1));
                    for (int _siegeInfoSubIndex = 0; _siegeInfoSubIndex < 20; _siegeInfoSubIndex++) {
                        if ((&DAT_GameState::instance.mapAndTime.siegeInformation.archers)[_siegeInfoSubIndex] != 0) {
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
                                int _nUnits = DAT_GameState::instance.mapAndTime.startGoods[_siegeInfoSubIndex + 25];
                                if (9 < _nUnits) {
                                    _nUnits = 9;
                                }
                                DAT_GameState::instance.mapAndTime.startGoods[_siegeInfoSubIndex + 25] -= _nUnits;
                                _destinationIndex = _destinationIndexTracker;
                                if (39 < _destinationIndexTracker) {
                                    _destinationIndex = 0;
                                }
                                _tribeID1 = MACRO_CALL_MEMBER(Map::Units::TribesState_Func::createTribeWithSpawnedUnit,
                                    &DAT_TribesState::instance)(_destinationIndexTracker++, _tribeType,
                                    DAT_GameState::instance.mapAndTime.unitMoveDestinationXYPairs[0][_destinationIndex]
                                        .x,
                                    DAT_GameState::instance.mapAndTime.unitMoveDestinationXYPairs[0][_destinationIndex]
                                        .y,
                                    2, (UnitType)((int)(_unitType)), _nUnits);
                                DAT_TribesState::instance.tribes[_tribeID1].unknownAttackRelatedUpdateCounter = 50;
                            } while (DAT_GameState::instance.mapAndTime.startGoods[_siegeInfoSubIndex + 25] != 0);
                        }
                    }
                    tunnelersLeft = DAT_MapPropertiesState::instance.SEC_Section1067.tunnelersCount;
                    for (; tunnelersLeft;) {
                        batchSize = tunnelersLeft;
                        if (9 < tunnelersLeft) {
                            batchSize = 9;
                        }
                        tunnelersLeft -= batchSize;
                        destination = _destinationIndexTracker;
                        if (39 < _destinationIndexTracker) {
                            destination = 0;
                        }
                        newTribeID = MACRO_CALL_MEMBER(Map::Units::TribesState_Func::createTribeWithSpawnedUnit,
                            &DAT_TribesState::instance)(_destinationIndexTracker++, AI::Tribes::AITT_TUNNELERS,
                            DAT_GameState::instance.mapAndTime.unitMoveDestinationXYPairs[0][destination].x,
                            DAT_GameState::instance.mapAndTime.unitMoveDestinationXYPairs[0][destination].y, 2,
                            Map::Units::UT_TUNNELER, batchSize);
                        DAT_TribesState::instance.tribes[newTribeID].unknownAttackRelatedUpdateCounter = 50;
                    }
                    DAT_GameState::instance.mapAndTime.countUpTo201 = -1;
                } else if (DAT_GameSynchronyState::instance.currentGameMode == Game::GM_SOLITARY
                    || DAT_GameSynchronyState::instance.currentGameMode == Game::GM_SKIRMISH_SINGLE_PLAYER
                    || !DAT_GameState::instance.mapAndTime.skirmishNoRushTicks) {
                    if (DAT_GameSynchronyState::instance.currentGameMode == Game::GM_SOLITARY) {
                        DAT_GameState::instance.mapAndTime.countUpTo201++;
                        if (200 < DAT_GameState::instance.mapAndTime.countUpTo201) {
                            DAT_GameState::instance.mapAndTime.countUpTo201 = 0;
                            // a do loop: as a for it compiles differently (reccmp normalized 90.2% -> 89.8%)
                            slotIndex = 0;
                            do {
                                if (slotIndex == 7) {
                                    slotIndex = 8;
                                }
                                if (DAT_GameState::instance.mapAndTime.startGoods[slotIndex + 25] != 0) {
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
                                    goodsCount = DAT_GameState::instance.mapAndTime.startGoods[slotIndex + 25];
                                    _unitType1Count = goodsCount;
                                    if (9 < goodsCount) {
                                        _unitType1Count = 9;
                                    }
                                    int _playerID = 1;
                                    DAT_GameState::instance.mapAndTime.startGoods[slotIndex + 25]
                                        = goodsCount - _unitType1Count;
                                    campgroundEntry = &DAT_GameState::instance.playerDataArray[1]
                                                           .buildingEntryInfos[Game::Player::Enums::BEIE_CAMPGROUND]
                                                           .xEntry;
                                    do {
                                        if ((DAT_GameSynchronyState::instance.currentPlayerFullIDArray[_playerID] != -1)
                                            || (DAT_GameSynchronyState::instance.currentAIArray[_playerID] != 0)) {
                                            newTribeID = MACRO_CALL_MEMBER(
                                                Map::Units::TribesState_Func::spawnUnitsIntoNewTribe,
                                                &DAT_TribesState::instance)(_destinationIndexTracker++, _tribeType,
                                                (int)(*campgroundEntry), (int)(campgroundEntry[1]), _playerID,
                                                (UnitType)((int)(_unitType)), ((UnitType)0), _unitType1Count, 0);
                                            DAT_TribesState::instance.tribes[newTribeID]
                                                .unknownAttackRelatedUpdateCounter = 50;
                                            goodsSpawned = TRUE;
                                        }
                                        _playerID++;
                                        campgroundEntry += 3709;
                                    } while (_playerID < 9);
                                    break;
                                }
                                slotIndex++;
                            } while (slotIndex < 10);
                            for (slotIndex = 10; slotIndex < 20; slotIndex++) {
                                if (DAT_GameState::instance.mapAndTime.startGoods[slotIndex + 25] != 0) {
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
                                    goodsCount = DAT_GameState::instance.mapAndTime.startGoods[slotIndex + 25];
                                    _unitType1Count = goodsCount;
                                    if (9 < goodsCount) {
                                        _unitType1Count = 9;
                                    }
                                    playerID = 1;
                                    DAT_GameState::instance.mapAndTime.startGoods[slotIndex + 25]
                                        = goodsCount - _unitType1Count;
                                    campgroundEntry = &DAT_GameState::instance.playerDataArray[1]
                                                           .buildingEntryInfos[Game::Player::Enums::BEIE_CAMPGROUND]
                                                           .xEntry;
                                    do {
                                        if ((DAT_GameSynchronyState::instance.currentPlayerFullIDArray[playerID] != -1)
                                            || (DAT_GameSynchronyState::instance.currentAIArray[playerID] != 0)) {
                                            newTribeID = MACRO_CALL_MEMBER(
                                                Map::Units::TribesState_Func::spawnUnitsIntoNewTribe,
                                                &DAT_TribesState::instance)(_destinationIndexTracker++, _tribeType,
                                                (int)(*campgroundEntry), (int)(campgroundEntry[1]), playerID,
                                                (UnitType)((int)(_unitType)), ((UnitType)0), _unitType1Count, 0);
                                            DAT_TribesState::instance.tribes[newTribeID]
                                                .unknownAttackRelatedUpdateCounter = 50;
                                            goodsSpawned = TRUE;
                                        }
                                        playerID++;
                                        campgroundEntry += 3709;
                                    } while (playerID < 9);
                                    break;
                                }
                            }
                            if (!goodsSpawned) {
                                DAT_GameState::instance.mapAndTime.countUpTo201 = -1;
                            }
                        }
                    } else {
                        DAT_GameState::instance.mapAndTime.countUpTo201++;
                        waveInterval = 200;
                        if (DAT_GameCore::instance.gameMode_2 == Game::GM_SKIRMISH_AND_MULTIPLAYER
                            && DAT_GameCore::instance.isSkirmishTrail == TRUE
                            && DAT_GameCore::instance.currentTrailType == Game::TT_EXTREME) {
                            waveInterval = 50;
                        }
                        if (DAT_GameState::instance.mapAndTime.countUpTo201 > waveInterval) {
                            DAT_GameState::instance.mapAndTime.countUpTo201 = 0;
                            siegePlayerID = 1;
                            _unitType1Count = 20;
                            campgroundEntry = &DAT_GameState::instance.playerDataArray[1]
                                                   .buildingEntryInfos[Game::Player::Enums::BEIE_CAMPGROUND]
                                                   .xEntry;
                            do {
                                if ((DAT_GameSynchronyState::instance.currentPlayerFullIDArray[siegePlayerID] != -1)
                                    || (DAT_GameSynchronyState::instance.currentAIArray[siegePlayerID] != 0)) {
                                    for (slotIndex = 0; slotIndex < 20; slotIndex++) {
                                        if (slotIndex == 7) {
                                            slotIndex = 8;
                                        }
                                        if (*(int*)(DAT_GameState::instance.mapAndTime.unused_0x3ff00
                                                + (_unitType1Count + slotIndex) * 4)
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
                                            siegeCount = *(int*)(DAT_GameState::instance.mapAndTime.unused_0x3ff00
                                                + (_unitType1Count + slotIndex) * 4);
                                            if (9 < siegeCount) {
                                                siegeCount = 9;
                                            }
                                            *(int*)(DAT_GameState::instance.mapAndTime.unused_0x3ff00
                                                + (_unitType1Count + slotIndex) * 4) -= siegeCount;
                                            newTribeID = MACRO_CALL_MEMBER(
                                                Map::Units::TribesState_Func::spawnUnitsIntoNewTribe,
                                                &DAT_TribesState::instance)(_destinationIndexTracker++, _tribeType,
                                                (int)(*campgroundEntry), (int)(campgroundEntry[1]), siegePlayerID,
                                                (UnitType)((int)(_unitType)), ((UnitType)0), siegeCount, 0);
                                            DAT_TribesState::instance.tribes[newTribeID]
                                                .unknownAttackRelatedUpdateCounter = 50;
                                            siegeSpawned = TRUE;
                                            break;
                                        }
                                    }
                                }
                                _unitType1Count += 20;
                                campgroundEntry += 3709;
                                siegePlayerID++;
                            } while (siegePlayerID < 9);
                            if (!siegeSpawned) {
                                DAT_GameState::instance.mapAndTime.countUpTo201 = -1;
                            }
                        }
                    }
                }
            }
        }

    }
}
}
