#include "../GameStateStructures.func.hpp"

#include "OpenSHC/Audio/SFX.func.hpp"
#include "OpenSHC/Game.func.hpp"
#include "OpenSHC/Map/Units/TroopValueState.func.hpp"
#include "OpenSHC/Game/GameMode.hpp"
#include "OpenSHC/Game/GameStateStructuresConstants.hpp"
#include "OpenSHC/Map/Units/UnitType.hpp"

#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_TroopValueState.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"

namespace OpenSHC {
namespace Game {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00456600
    // FUNCTION: STRONGHOLDCRUSADER 0x004563D0
    void GameStateStructures::processUnitLossStatistic(int playerID, int unitID)
    {
        if (playerID < 1 || playerID > 8) {
            return;
        }
        int lossValue;
        switch (DAT_UnitsState.units[unitID].unitType) {
        case Map::Units::UT_S_CATAPULT:
        case Map::Units::UT_S_TREBUCHET:
        case Map::Units::UT_S_MANGONEL:
        case Map::Units::UT_S_TOWER:
        case Map::Units::UT_S_BATTERINGRAM:
        case Map::Units::UT_S_SHIELD:
        case Map::Units::UT_S_BALLISTA:
        case Map::Units::UT_S_FBALLISTA:
            this->playerDataArray[playerID].troopsLost
                += DAT_UnitsState.units[unitID].digTileX__OR__countCurrentlyManningEnginers__OR__forCowsRandomBelow300;
            lossValue = DAT_TroopValueState.getValueOfTroopType(Map::Units::UT_E_ENGINEER)
                * DAT_UnitsState.units[unitID].digTileX__OR__countCurrentlyManningEnginers__OR__forCowsRandomBelow300;
            break;
        default:
            ++this->playerDataArray[playerID].troopsLost;
            lossValue
                = DAT_TroopValueState.getValueOfTroopType((Map::Units::UnitType)DAT_UnitsState.units[unitID].unitType);
        }
        this->playerDataArray[playerID].weightedLosses += lossValue;
        if (lossValue > 0) {
            if (playerID == DAT_GameSynchronyState.currentPlayerSlotID) {
                OpenSHC::Audio::SFX::ProcessUnitLossData(
                    -lossValue, DAT_UnitsState.units[unitID].lastEncounteredEnemyPlayerID);
            }
            if (DAT_UnitsState.units[unitID].lastEncounteredEnemyPlayerID
                == DAT_GameSynchronyState.currentPlayerSlotID) {
                OpenSHC::Audio::SFX::ProcessUnitValueLoss(lossValue);
            }
        }
        if (DAT_UnitsState.units[unitID].lastEncounteredEnemyPlayerID != 0) {
            this->playerDataArray[playerID].lastlastEncounteredEnemyPlayerID
                = DAT_UnitsState.units[unitID].lastEncounteredEnemyPlayerID;
            if (DAT_UnitsState.units[unitID].lastEncounteredEnemyPlayerID >= 2
                && DAT_UnitsState.units[unitID].lastEncounteredEnemyPlayerID <= 5) {
                this->playerDataArray[playerID]
                    .lostUnitToEnemyPlayerFlags[DAT_UnitsState.units[unitID].lastEncounteredEnemyPlayerID - 2] = 1;
            }
        }
        if (DAT_GameSynchronyState.currentGameMode != GM_SOLITARY) {
            int const enemyPlayerID = DAT_UnitsState.units[unitID].lastEncounteredEnemyPlayerID;
            DAT_GameSynchronyState.finalResults.finalKillMatrix[enemyPlayerID][playerID]++;
            if (DAT_GameState.mapAndTime.playerTeams[enemyPlayerID] != DAT_GameState.mapAndTime.playerTeams[playerID]) {
                if (DAT_UnitsState.units[unitID].killedByFire != 0) {
                    DAT_GameSynchronyState.finalResults.finalTroopsKilledWeighted[enemyPlayerID]
                        += lossValue / KSC_FIRE_KILL_DIVISOR;
                } else {
                    DAT_GameSynchronyState.finalResults.finalTroopsKilledWeighted[enemyPlayerID] += lossValue;
                }
            }
            DAT_GameState.playerDataArray[playerID].attackedByPlayer[enemyPlayerID].unitsLost++;
        }
        if (DAT_UnitsState.units[unitID].isSelected != 0) {
            DAT_GameCore.countdown = 1;
        }
    }

}
}
