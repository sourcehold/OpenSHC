#include "../AICState.func.hpp"

#include "OpenSHC/Map/Navigation/DirectionAlgorithmState.func.hpp"
#include "OpenSHC/Map/Units/UnitsState.func.hpp"
#include "OpenSHC/AI/AIC/AITargetChoice.hpp"
#include "OpenSHC/AI/AICStateConstants.hpp"
#include "OpenSHC/Game/Player/Enums/BuildingEntryInfoEnum.hpp"
#include "OpenSHC/Game/Resources/ResourceType.hpp"

#include "OpenSHC/Globals/DAT_DirectionAlgorithmState.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_TribesState.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"

namespace OpenSHC {
namespace AI {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004CAF00
    // FUNCTION: STRONGHOLDCRUSADER 0x004CACB0
    void AICState::setTargetForTribeBasedOnTargetChoiceLogic(int owner, int tribe)
    {
        if (DAT_GameState.playerDataArray[owner].aiType == 0) {
            return;
        }

        int const aicIndex = DAT_GameState.playerDataArray[owner].aiType - 1;

        int targetPlayer = 0;
        int minDistance = 10000;
        int maxGold = 0;
        int minPoints = 1000000;
        int const ownerKeepX = DAT_GameState.playerDataArray[owner]
                                   .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_CAMPGROUND]
                                   .xEntry;
        int const ownerKeepY = DAT_GameState.playerDataArray[owner]
                                   .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_CAMPGROUND]
                                   .yEntry;
        for (int player = 1; player < countof(DAT_GameState.mapAndTime.playerTeams); player++) {
            if (DAT_GameState.mapAndTime.playerTeams[player] == DAT_GameState.mapAndTime.playerTeams[owner]) {
                continue;
            }
            if (DAT_UnitsState.getAliveLordForPlayer(player) == 0) {
                continue;
            }

            DAT_DirectionAlgorithmState.setAxisBasedDistanceResult(
                DAT_GameState.playerDataArray[player]
                    .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_CAMPGROUND]
                    .xEntry,
                DAT_GameState.playerDataArray[player]
                    .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_CAMPGROUND]
                    .yEntry,
                ownerKeepX, ownerKeepY);

            if (this->aics[aicIndex].TargetChoice == AIC::AITC_PLAYER) {
                if (DAT_GameSynchronyState.currentPlayerFullIDArray[player] != -1
                    && DAT_DirectionAlgorithmState.distanceHigh <= minDistance) {
                    minDistance = DAT_DirectionAlgorithmState.distanceHigh;
                    targetPlayer = player;
                }
            } else if (this->aics[aicIndex].TargetChoice == AIC::AITC_CLOSEST) {
                if (DAT_DirectionAlgorithmState.distanceHigh <= minDistance) {
                    minDistance = DAT_DirectionAlgorithmState.distanceHigh;
                    targetPlayer = player;
                }
            } else if (this->aics[aicIndex].TargetChoice == AIC::AITC_GOLD) {
                if (DAT_GameState.playerDataArray[player].currentResources[Game::Resources::RT_GOLD] >= maxGold) {
                    maxGold = DAT_GameState.playerDataArray[player].currentResources[Game::Resources::RT_GOLD];
                    targetPlayer = player;
                }
            } else if (this->aics[aicIndex].TargetChoice == AIC::AITC_BALANCED) {
                int const points = DAT_GameState.playerDataArray[player].currentPopulation * ABTS_POPULATION_WEIGHT
                    + DAT_GameState.playerDataArray[player].totalTroopValue
                    + DAT_GameState.playerDataArray[player].currentResources[Game::Resources::RT_GOLD]
                        / ABTS_GOLD_DIVISOR
                    + DAT_DirectionAlgorithmState.distanceHigh * ABTS_DISTANCE_WEIGHT;
                if (points <= minPoints) {
                    minPoints = points;
                    targetPlayer = player;
                }
            }
        }

        if (targetPlayer == 0) {
            // Fallback: pick the closest enemy with a living lord
            for (int player = 1; player < countof(DAT_GameState.mapAndTime.playerTeams); player++) {
                if (DAT_GameState.mapAndTime.playerTeams[player] == DAT_GameState.mapAndTime.playerTeams[owner]) {
                    continue;
                }
                if (DAT_UnitsState.getAliveLordForPlayer(player) == 0) {
                    continue;
                }

                DAT_DirectionAlgorithmState.setAxisBasedDistanceResult(
                    DAT_GameState.playerDataArray[player]
                        .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_CAMPGROUND]
                        .xEntry,
                    DAT_GameState.playerDataArray[player]
                        .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_CAMPGROUND]
                        .yEntry,
                    ownerKeepX, ownerKeepY);
                if (DAT_DirectionAlgorithmState.distanceHigh <= minDistance) {
                    minDistance = DAT_DirectionAlgorithmState.distanceHigh;
                    targetPlayer = player;
                }
            }

            if (targetPlayer == 0) {
                return;
            }
        }

        DAT_TribesState.tribes[tribe].targetPlayerID = targetPlayer;
    }

}
}
