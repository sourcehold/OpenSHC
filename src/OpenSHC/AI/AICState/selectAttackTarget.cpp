#include "../AICState.func.hpp"

#include "OpenSHC/Map/Navigation/DirectionAlgorithmState.func.hpp"
#include "OpenSHC/Map/Units/UnitsState.func.hpp"
#include "OpenSHC/AI/AIC/AITargetChoice.hpp"
#include "OpenSHC/AI/AIC/AITargetChoiceInt.hpp"
#include "OpenSHC/AI/AICStateConstants.hpp"
#include "OpenSHC/AI/AIType.hpp"
#include "OpenSHC/AI/AITypeInt.hpp"
#include "OpenSHC/Game/Player/Enums/BuildingEntryInfoEnum.hpp"
#include "OpenSHC/Game/Player/PlayerData.hpp"

#include "OpenSHC/Globals/DAT_DirectionAlgorithmState.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"

namespace OpenSHC {
namespace AI {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004D4A30
    // FUNCTION: STRONGHOLDCRUSADER 0x004D4680
    void AICState::selectAttackTarget(int playerID)
    {
        int aiType = DAT_GameState.playerDataArray[playerID].aiType;
        if (aiType == OpenSHC::AI::AIT_NULL) {
            return;
        }
        int selectedPlayerID = 0;

        int aicIndex = aiType - 1;
        int fromX = DAT_GameState.playerDataArray[playerID]
                        .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_CAMPGROUND]
                        .xEntry;
        int lowestDistance = 10000;
        int highestGold = 0;
        int lowestPoints = 1000000;
        int fromY = DAT_GameState.playerDataArray[playerID]
                        .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_CAMPGROUND]
                        .yEntry;

        this->computeNervousness(playerID);

        // Drop a pending request if the asking player's lord is dead
        if ((DAT_GameState.playerDataArray[playerID].allyRequestType == 2
                || DAT_GameState.playerDataArray[playerID].allyRequestType == 1)
            && DAT_UnitsState.getAliveLordForPlayer(DAT_GameState.playerDataArray[playerID].allyRequesterPlayerID)
                == 0) {
            DAT_GameState.playerDataArray[playerID].allyRequestType = 0;
        }

        if (DAT_GameState.playerDataArray[playerID].allyRequestType == 2) {
            DAT_GameState.playerDataArray[playerID].attackedPlayerID = 0;
            return;
        }
        if (DAT_GameState.playerDataArray[playerID].allyRequestType == 1) {
            if (DAT_UnitsState.getAliveLordForPlayer(DAT_GameState.playerDataArray[playerID].allyRequestTargetPlayerID)
                == 0) {
                DAT_GameState.playerDataArray[playerID].allyRequestType = 0;
            } else {
                DAT_GameState.playerDataArray[playerID].attackedPlayerID
                    = DAT_GameState.playerDataArray[playerID].allyRequestTargetPlayerID;
                return;
            }
        }

        for (int i = 1; i < countof(DAT_GameState.mapAndTime.playerTeams); i++) {
            if (DAT_GameState.mapAndTime.playerTeams[i] == DAT_GameState.mapAndTime.playerTeams[playerID]) {
                continue;
            }
            if (DAT_UnitsState.getAliveLordForPlayer(i) == 0) {
                continue;
            }

            DAT_DirectionAlgorithmState.setAxisBasedDistanceResult(
                DAT_GameState.playerDataArray[i]
                    .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_CAMPGROUND]
                    .xEntry,
                DAT_GameState.playerDataArray[i]
                    .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_CAMPGROUND]
                    .yEntry,
                fromX, fromY);

            int targetChoice = this->aics[aicIndex].TargetChoice;
            if (targetChoice == OpenSHC::AI::AIC::AITC_PLAYER) {
                // Closest human player
                if (DAT_GameSynchronyState.currentPlayerFullIDArray[i] != -1) {
                    if (DAT_DirectionAlgorithmState.distanceHigh <= lowestDistance) {
                        lowestDistance = DAT_DirectionAlgorithmState.distanceHigh;
                        selectedPlayerID = i;
                    }
                }
            } else if (targetChoice == OpenSHC::AI::AIC::AITC_CLOSEST) {
                if (DAT_DirectionAlgorithmState.distanceHigh <= lowestDistance) {
                    lowestDistance = DAT_DirectionAlgorithmState.distanceHigh;
                    selectedPlayerID = i;
                }
            } else if (targetChoice == OpenSHC::AI::AIC::AITC_GOLD) {
                if (DAT_GameState.playerDataArray[i].currentResources[Game::Resources::RT_GOLD] >= highestGold) {
                    highestGold = DAT_GameState.playerDataArray[i].currentResources[Game::Resources::RT_GOLD];
                    selectedPlayerID = i;
                }
            } else if (targetChoice == OpenSHC::AI::AIC::AITC_BALANCED) {
                int points = DAT_GameState.playerDataArray[i].currentPopulation * ABTS_POPULATION_WEIGHT
                    + DAT_GameState.playerDataArray[i].totalTroopValue
                    + DAT_GameState.playerDataArray[i].currentResources[Game::Resources::RT_GOLD] / ABTS_GOLD_DIVISOR
                    + DAT_DirectionAlgorithmState.distanceHigh * ABTS_DISTANCE_WEIGHT;
                if (points <= lowestPoints) {
                    lowestPoints = points;
                    selectedPlayerID = i;
                }
            }
        }

        // Fall back to the closest enemy
        if (selectedPlayerID == 0) {
            for (int i = 1; i < countof(DAT_GameState.mapAndTime.playerTeams); i++) {
                if (DAT_GameState.mapAndTime.playerTeams[i] == DAT_GameState.mapAndTime.playerTeams[playerID]) {
                    continue;
                }
                if (DAT_UnitsState.getAliveLordForPlayer(i) == 0) {
                    continue;
                }

                DAT_DirectionAlgorithmState.setAxisBasedDistanceResult(
                    DAT_GameState.playerDataArray[i]
                        .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_CAMPGROUND]
                        .xEntry,
                    DAT_GameState.playerDataArray[i]
                        .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_CAMPGROUND]
                        .yEntry,
                    fromX, fromY);
                if (DAT_DirectionAlgorithmState.distanceHigh <= lowestDistance) {
                    lowestDistance = DAT_DirectionAlgorithmState.distanceHigh;
                    selectedPlayerID = i;
                }
            }

            if (selectedPlayerID == 0) {
                return;
            }
        }

        DAT_GameState.playerDataArray[playerID].raidTargetPlayerID = selectedPlayerID;
        DAT_GameState.playerDataArray[playerID].attackedPlayerID = selectedPlayerID;
    }
}
}
