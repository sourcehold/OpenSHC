#include "../TroopValueState.func.hpp"

#include "OpenSHC/Game/GameStateStructures.func.hpp"
#include "OpenSHC/IO/LowLevelMemory.func.hpp"
#include "OpenSHC/Map.func.hpp"
#include "OpenSHC/Map/Navigation/PathFindingState.func.hpp"
#include "OpenSHC/Util/Timing/Stopwatch.func.hpp"

#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_LowLevelMemory.hpp"
#include "OpenSHC/Globals/DAT_PathFindingState.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_TroopValueState.hpp"
#include "OpenSHC/Globals/DAT_UnknownStopwatch.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00520630
        // FUNCTION: STRONGHOLDCRUSADER 0x005202B0
        void TroopValueState::aiRecomputeAttacks(int retryCount, int attackID)
        {
            int const playerID = DAT_TroopValueState.attackInfo.attackWavePlayerIDArray[attackID];
            DAT_UnknownStopwatch.start();
            DAT_TroopValueState.attackInfo.playerInfo[playerID - 1].currentPlayerID_OR_attackedPlayerID_OR_one
                = DAT_GameSynchronyState.currentPlayerSlotID;
            DAT_LowLevelMemory.fillMemory_ByteValue(
                sizeof(DAT_TileMapState.AIZoneLayer), 0, DAT_TileMapState.AIZoneLayer);
            DAT_LowLevelMemory.fillMemory_ByteValue(
                sizeof(DAT_TileMapState.AIInfoLayer), 0, DAT_TileMapState.AIInfoLayer);
            this->recountAttackTroopValue(TRUE);
            this->computeAttackWaveTroopComposition();
            int const defaultSignpostTile = DAT_GameState.mapAndTime.signpostEntryData[0].tile;
            int signpostTile = DAT_GameState.mapAndTime
                                   .signpostEntryData[DAT_TroopValueState.attackInfo.attackWaveSignposts[attackID]]
                                   .tile;
            if (signpostTile <= 0) {
                DAT_TroopValueState.attackInfo.attackWaveSignposts[attackID] = 0;
                signpostTile = defaultSignpostTile;
            }
            DAT_PathFindingState.computeAIZoneLayer(
                DAT_GameSynchronyState.currentPlayerSlotID, 1, DAT_TileMapState.PathConnectionLayer[signpostTile]);
            DAT_PathFindingState.updateWalkLayerAndAIPathCostLayer(60, 0, 0, playerID);
            this->initializeAttackZoneSearch(attackID);
            this->recomputeTargetedBuildingTilesArray(DAT_TroopValueState.attackInfo.attacker);
            this->recomputeAttackInfo(DAT_TroopValueState.attackInfo.attacker,
                DAT_TroopValueState.attackInfo.playerInfo[playerID - 1].currentPlayerID_OR_attackedPlayerID_OR_one);
            this->computeSiegeSpotScores(
                DAT_GameSynchronyState.currentPlayerSlotID, DAT_TroopValueState.attackInfo.attacker);
            this->countAvailableScaleValueSlots(TRUE, playerID);
            this->countAvailableTownValueSlots(TRUE, playerID);
            this->countAvailablePeopleValueSlots(TRUE);
            this->countAvailableLordValueSlots(TRUE);
            this->countAvailableGateValueSlots(TRUE, playerID);
            this->countAvailableWideValueSlots(TRUE, playerID);
            this->countAvailableMoatValueSlots(TRUE, playerID);
            this->countAvailableHighValueSlots(TRUE);
            this->countAvailableArcherValueSlots(TRUE);
            if (DAT_TroopValueState.attackInfo.attackVectorRecomputeThrottle <= 0) {
                DAT_GameState.calculateAttackVectorsToCampFireOfPlayer(DAT_GameSynchronyState.currentPlayerSlotID);
                DAT_TroopValueState.attackInfo.attackVectorRecomputeThrottle = 1;
            }
            ++DAT_TroopValueState.attackInfo.attackVectorRecomputeThrottle;
            if (1 < DAT_TroopValueState.attackInfo.attackVectorRecomputeThrottle) {
                DAT_TroopValueState.attackInfo.attackVectorRecomputeThrottle = 0;
            }
            DAT_UnknownStopwatch.stop();
        }

    }
}
}
