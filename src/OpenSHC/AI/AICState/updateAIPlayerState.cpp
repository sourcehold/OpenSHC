#include "../AICState.func.hpp"

#include "OpenSHC/Audio/SFX/SFXState.func.hpp"
#include "OpenSHC/Game/GameStateStructures.func.hpp"
#include "OpenSHC/Map/Buildings/BuildingsState.func.hpp"
#include "OpenSHC/Map/Units/UnitsState.func.hpp"
#include "OpenSHC/AI/AICStateConstants.hpp"
#include "OpenSHC/AI/AIType.hpp"
#include "OpenSHC/DE/SHCDE/eSFX.hpp"

#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_SFXState.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"

namespace OpenSHC {
namespace AI {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004D4D90
    // FUNCTION: STRONGHOLDCRUSADER 0x004D49E0
    void AICState::updateAIPlayerState(int playerID)
    {
        if (DAT_GameState.playerDataArray[playerID].aiType == OpenSHC::AI::AIT_NULL)
            return;
        int _aicIndex = DAT_GameState.playerDataArray[playerID].aiType - 1;

        // an ally asked for help and is still alive: drop everything and go to their keep
        // fixme: != 1 is redundant beside == 2, but the original makes both compares
        if (DAT_GameState.playerDataArray[playerID].allyRequestType != 1
            && DAT_GameState.playerDataArray[playerID].allyRequestType == 2
            && DAT_UnitsState.getAliveLordForPlayer(DAT_GameState.playerDataArray[playerID].allyRequesterPlayerID)) {
            this->clearRallyFlagOnAllAIAttackTribes(playerID);
            this->sendUnitsToPlayerIDsKeepIfPossible(
                playerID, DAT_GameState.playerDataArray[playerID].allyRequesterPlayerID);
            return;
        }

        int _aiPlayerState = DAT_GameState.playerDataArray[playerID].aiPlayerState;
        if (_aiPlayerState == 0) {
            if (this->aiShouldAttackOrWaitForTeamCoordination(playerID)) {
                // proceed with attack
                DAT_GameState.playerDataArray[playerID].attackTicker = 0;
                DAT_GameState.playerDataArray[playerID].aiPlayerState = 1;
                DAT_GameState.playerDataArray[playerID].unitPatrolRecommandRelatedDelayValue = 0;
                DAT_GameState.playerDataArray[playerID].aiCoordinatedAttackPatience = 0;
                this->setAttackCoordinationLevel(playerID);
                this->setCurrentAttackStrength(playerID);
                this->setCurrentAttackRaidParameter(playerID);
                // read into a local first: without it the scratch registers of this increment come out swapped
                int attackedPlayerID = DAT_GameState.playerDataArray[playerID].attackedPlayerID;
                ++DAT_GameState.playerDataArray[attackedPlayerID].attackedByPlayer[playerID].attacks;
            } else {
                // send own units back to keep or campfire
                this->aiRetreatUnits(playerID);
                return;
            }
        } else if ((this->hasNoTroopsOrAllAreDiggers(playerID) && _aiPlayerState != 9)
            || (DAT_GameState.playerDataArray[playerID].aiNervousActionsTracker > 0 && _aiPlayerState <= 5)
            || DAT_GameState.playerDataArray[playerID].attackTicker >= AATM_MAX_ATTACK_TICKS) {
            DAT_GameState.playerDataArray[playerID].aiPlayerState = 8;
        }

        this->clearRallyFlagOnAllAIAttackTribes(playerID);

        if (!DAT_UnitsState.getAliveLordForPlayer(DAT_GameState.playerDataArray[playerID].attackedPlayerID)) {
            // attacked player is dead
            if (DAT_GameState.playerDataArray[playerID].aiPlayerState <= 3) {
                DAT_GameState.playerDataArray[playerID].aiPlayerState = 9;
                this->disbandAIPlayerSiegeUnits(playerID);
                DAT_BuildingsState.removeSiegeBuildings(
                    DAT_GameState.playerDataArray[playerID].currentAttackWave, playerID);
                this->addEngineersToTribe(playerID);
                this->aiReassignTunnelersToTribe(playerID);
                this->findAttackTribePositionAndPathToDefenses(playerID);
                this->retreatAttackTribesToDefensePoint(playerID);
            } else if (DAT_GameState.playerDataArray[playerID].aiPlayerState < 7) {
                DAT_GameState.playerDataArray[playerID].aiPlayerState = 7;
            }
        }

        this->clearOutdatedAITribes(playerID);

        _aiPlayerState = DAT_GameState.playerDataArray[playerID].aiPlayerState;

        if (_aiPlayerState == 1) {
            this->recreateEngineersTribe(playerID);
            DAT_GameState.playerDataArray[playerID].aiPlayerState = 2;
            DAT_BuildingsState.initializeGatePathfindingForOwner(playerID);
            // computes the first siege location for units
            this->computeEnemyKeepApproachTile(playerID);
            if (DAT_GameState.playerDataArray[playerID].shortestDistanceTile > 0) {
                this->moveAttackTribesToLocations(playerID);
                return;
            }
            // no approach tile found: back to idle
            DAT_GameState.playerDataArray[playerID].aiPlayerState = 0;
            return;
        }

        if (_aiPlayerState == 2) {
            // gathering: wait until enough of the attack force has rallied
            if (!this->aiChoiceAttForceRallyPercentage(playerID))
                return;
            // send the attacking units to move closer
            DAT_GameState.playerDataArray[playerID].aiPlayerState = 3;
            this->useAITribe_0x12_toPlaceSiegeTentsAndAssignEngineers(playerID);
            this->recomputeAIPathCostToAttackedKeep(playerID, 1);
            this->computeAttackPossibilities(playerID);
            this->setNextMoveLocationForUnits(playerID);
            this->giveMoveCommandToAttackTribes(playerID);
            this->useAITribe_0xe_toPlaceTunnels(playerID);
            this->removeOrganismsAndSetMoveDestinationPairs(playerID);
            this->commandFourTribesToMove(playerID);
            this->playTauntToAttackedPlayerBikFromPlayer(playerID);
            return;
        }

        if (_aiPlayerState == 3) {
            // send the attacking units closer to the castle
            DAT_GameState.playerDataArray[playerID].attackTicker++;
            this->moveAttackingUnitsToNextRallyPoint(playerID);
            this->sendAITribe_0xf_toAttackPatrol(playerID);
            this->aiCommandSiegeEngineTribes(playerID);
            if (!this->processAttForceRallyPercentage(playerID))
                return;
            this->recomputeAIPathCostToAttackedKeep(playerID, 0);
            this->computeAttackPossibilities(playerID);
            DAT_GameState.playerDataArray[playerID].aiPlayerState = 4;
            DAT_GameState.playerDataArray[playerID].attackAssaultDelayCounter = 0;
            this->aiCommandTribe12AggressiveApproach(playerID);
            return;
        }

        if (_aiPlayerState == 4) {
            // siege: wait AttAssaultDelay (skipped without siege engines) before the assault
            DAT_GameState.playerDataArray[playerID].attackTicker++;
            this->moveAttackingUnitsToNextRallyPoint(playerID);
            this->sendAITribe_0xf_toAttackPatrol(playerID);
            this->aiCommandSiegeEngineTribes(playerID);
            this->sendTribeToAttack(playerID);
            if (this->countSiegeEngineUnits(playerID) <= 0)
                DAT_GameState.playerDataArray[playerID].attackAssaultDelayCounter = AATM_NO_SIEGE_ASSAULT_DELAY;
            DAT_GameState.playerDataArray[playerID].attackAssaultDelayCounter++;
            if (DAT_GameState.playerDataArray[playerID].attackAssaultDelayCounter
                <= this->aics[_aicIndex].AttAssaultDelay)
                return;
            this->recomputeAIPathCostToAttackedKeep(playerID, 0);
            this->computeAttackPossibilities(playerID);
            DAT_SFXState.playSFXAtLocationFullVolume(DAT_GameState.playerDataArray[playerID].shortestDistanceX,
                DAT_GameState.playerDataArray[playerID].shortestDistanceY, OpenSHC::DE::SHCDE::FX_ARMY_CHARGE);
            if (!DAT_GameState.canNavigateFromKeepToKeep(
                    playerID, DAT_GameState.playerDataArray[playerID].attackedPlayerID)) {
                // castle is closed: attack the walls
                DAT_GameState.playerDataArray[playerID].aiPlayerState = 5;
                this->aiCommandTribe12AggressiveApproach(playerID);
                this->aiCommandTribe11StandGroundToGate(playerID);
                this->aiCommandTribe13DefensiveWave(playerID);
                this->recomputeAIPathCostToAttackedKeep(playerID, 0);
                this->computeAttackPossibilities(playerID);
                DAT_GameState.playerDataArray[playerID].wallAssaultCommandTicker = 0;
                return;
            }
            DAT_GameState.playerDataArray[playerID].aiPlayerState = 6;
            return;
        }

        if (_aiPlayerState == 5) {
            // attack walls
            if (DAT_GameState.playerDataArray[playerID].shortestDistanceTile <= 0)
                DAT_GameState.playerDataArray[playerID].aiPlayerState = 0;
            DAT_GameState.playerDataArray[playerID].wallAssaultCommandTicker++;
            DAT_GameState.playerDataArray[playerID].attackTicker++;
            DAT_GameState.playerDataArray[playerID].noCowsTracker = 0;
            if (DAT_GameState.playerDataArray[playerID].wallAssaultCommandTicker >= AATM_WALL_ASSAULT_INTERVAL) {
                this->recomputeAIPathCostToAttackedKeep(playerID, 0);
                this->computeAttackPossibilities(playerID);
                this->aiCommandWallAssaultTribes(playerID);
                this->aiCommandSiegeEngineTribes(playerID);
                this->setTribe0x11ToAggressiveAndAttackIfConditionMet(playerID);
                this->setEightTribe0xc0TribesToAggressiveAndAttack(playerID);
                this->sendTribeToAttack(playerID);
                DAT_GameState.playerDataArray[playerID].wallAssaultCommandTicker = 0;
                this->removeOrganismsAndSetMoveDestinationPairs(playerID);
                this->commandFourTribesToMove(playerID);
                this->setTribe0xCtoAggressiveAndAttack(playerID);
                this->setTribe0xbToAggressiveAndAttack(playerID);
            }
            this->sendAITribe_0xf_toAttackPatrol(playerID);
            if (!DAT_GameState.canNavigateFromKeepToKeep(
                    playerID, DAT_GameState.playerDataArray[playerID].attackedPlayerID)
                && !DAT_GameState.canUnitsNavigateFromKeepToKeep(
                    playerID, DAT_GameState.playerDataArray[playerID].attackedPlayerID))
                return;
            DAT_GameState.playerDataArray[playerID].aiPlayerState = 6;
            return;
        }

        if (_aiPlayerState == 6) {
            // enemy castle breached
            if (DAT_GameState.playerDataArray[playerID].shortestDistanceTile <= 0)
                DAT_GameState.playerDataArray[playerID].aiPlayerState = 0;
            DAT_GameState.playerDataArray[playerID].attackTicker++;
            int _attackedPlayerID = DAT_GameState.playerDataArray[playerID].attackedPlayerID;
            DAT_GameState.playerDataArray[playerID].noCowsTracker = 0;
            DAT_GameState.calculateAttackVectorsToCampFireOfPlayer(_attackedPlayerID);
            if (this->sendUnitsToAttackBreachedCastle(playerID))
                return;
            if (DAT_GameState.canNavigateFromKeepToKeep(
                    playerID, DAT_GameState.playerDataArray[playerID].attackedPlayerID))
                return;
            if (DAT_GameState.canUnitsNavigateFromKeepToKeep(
                    playerID, DAT_GameState.playerDataArray[playerID].attackedPlayerID))
                return;
            // the breach got closed again: back to attacking the walls
            DAT_GameState.playerDataArray[playerID].aiPlayerState = 5;
            this->recomputeAIPathCostToAttackedKeep(playerID, 0);
            this->computeAttackPossibilities(playerID);
            DAT_GameState.playerDataArray[playerID].wallAssaultCommandTicker = 0;
            return;
        }

        if (_aiPlayerState == 7) {
            // target died mid-attack: linger for AttUnitPatrolRecommandDelay, then retreat
            DAT_GameState.playerDataArray[playerID].unitPatrolRecommandRelatedDelayValue++;
            if (DAT_GameState.playerDataArray[playerID].unitPatrolRecommandRelatedDelayValue
                <= this->aics[_aicIndex].AttUnitPatrolRecommandDelay)
                return;
            DAT_GameState.playerDataArray[playerID].aiPlayerState = 9;
            this->disbandAIPlayerSiegeUnits(playerID);
            DAT_BuildingsState.removeSiegeBuildings(
                DAT_GameState.playerDataArray[playerID].currentAttackWave, playerID);
            this->addEngineersToTribe(playerID);
            this->aiReassignTunnelersToTribe(playerID);
            this->findAttackTribePositionAndPathToDefenses(playerID);
            this->retreatAttackTribesToDefensePoint(playerID);
            return;
        }

        if (_aiPlayerState == 8) {
            // retreat from attack
            DAT_GameState.playerDataArray[playerID].aiPlayerState = 9;
            DAT_GameState.playerDataArray[playerID].attackTicker = 0;
            this->disbandAIPlayerSiegeUnits(playerID);
            DAT_BuildingsState.removeSiegeBuildings(
                DAT_GameState.playerDataArray[playerID].currentAttackWave, playerID);
            this->addEngineersToTribe(playerID);
            this->aiReassignTunnelersToTribe(playerID);
            this->findAttackTribePositionAndPathToDefenses(playerID);
            this->retreatAttackTribesToDefensePoint(playerID);
            if (DAT_GameState.playerDataArray[playerID].aiNervousActionsTracker <= 0)
                this->playAnger1BikFromPlayer(playerID);
            return;
        }

        if (_aiPlayerState == 9) {
            // retreating: back to idle once the units are home (or after AATM_MAX_RETREAT_TICKS)
            DAT_GameState.playerDataArray[playerID].attackTicker++;
            // reset at each exit, not after one combined test: written once, the compiler keeps 1 in a register
            // instead of 0
            if (DAT_GameState.playerDataArray[playerID].attackTicker >= AATM_MAX_RETREAT_TICKS) {
                DAT_GameState.playerDataArray[playerID].aiPlayerState = 0;
                return;
            }
            if (this->percentageNonMovingTribesGTEAICSpecified(playerID)) {
                DAT_GameState.playerDataArray[playerID].aiPlayerState = 0;
                return;
            }
            if (this->hasNoTroopsOrAllAreDiggers(playerID)) {
                DAT_GameState.playerDataArray[playerID].aiPlayerState = 0;
                return;
            }
        }
    }

}
}
