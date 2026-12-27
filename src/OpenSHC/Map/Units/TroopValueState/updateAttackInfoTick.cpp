#include "../TroopValueState.func.hpp"

#include "OpenSHC/Game/GameStateStructures.func.hpp"
#include "OpenSHC/Map.func.hpp"
#include "OpenSHC/Map/Units.func.hpp"
#include "OpenSHC/Map/Units/TroopValue.func.hpp"
#include "OpenSHC/Game/GameMode2.hpp"
#include "OpenSHC/Map/MapType2.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_MapPropertiesState.hpp"
#include "OpenSHC/Globals/DAT_TroopValueState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        using WindowsHelper::Enums::BOOLEnum;

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00520200
        // FUNCTION: STRONGHOLDCRUSADER 0x0051FE80
        void TroopValueState::updateAttackInfoTick()
        {
            if (DAT_GameCore.gameMode_2 == Game::GM_CUSTOM_MAP
                && DAT_MapPropertiesState.SEC_U3_MapType2_1 == Map::MT_SIEGE) {
                DAT_TroopValueState.attackInfo.defendingPlayerID = 1;
                DAT_TroopValueState.attackInfo.attackingPlayerID = 2;
            } else {
                DAT_TroopValueState.attackInfo.defendingPlayerID
                    = OpenSHC::Map::Units::TroopValue::FindFirstOpponentWithKeep();
                DAT_TroopValueState.attackInfo.attackingPlayerID = 1;
            }
            if (!DAT_TroopValueState.attackInfo.aiTickPhase) {
                DAT_TroopValueState.attackInfo.unitsSentToKeepFlag = FALSE;
                DAT_TroopValueState.attackInfo.attackInfoTickWrapCount = DAT_TroopValueState.attackInfo.aiTickPhase;
                this->collectArcherUnitsByLocation();
                this->assignMacemenAndKnightsNotFromPlayer1ToTribes();
            } else if (DAT_TroopValueState.attackInfo.aiTickPhase == 1) {
                this->updateArcherBrazierProximityFlags();
            } else if (DAT_TroopValueState.attackInfo.aiTickPhase != 50
                && DAT_TroopValueState.attackInfo.aiTickPhase != 100) {
                if (DAT_TroopValueState.attackInfo.aiTickPhase == 70) {
                    this->trySendMacemenTribeToAttack();
                } else if (DAT_TroopValueState.attackInfo.aiTickPhase == 60) {
                    this->trySendKnightTribeToAttack();
                }
            }
            if (!(DAT_TroopValueState.attackInfo.aiTickPhase & 0xf)) {
                this->queueOilThrowForIdleArchers();
            }
            if ((DAT_TroopValueState.attackInfo.aiTickPhase & 0xf) == 8) {
                this->redeployArchersToDefensivePositions();
            }
            ++DAT_TroopValueState.attackInfo.aiTickPhase;
            if (100 < DAT_TroopValueState.attackInfo.aiTickPhase) {
                ++DAT_TroopValueState.attackInfo.attackInfoTickWrapCount;
                DAT_TroopValueState.attackInfo.aiTickPhase = 2;
            }
            BOOLEnum const canMoveFromKeep = DAT_GameState.unitsCanMoveFromKeepOfPlayerToAnotherArea(1);
            if (canMoveFromKeep && !DAT_TroopValueState.attackInfo.unitsSentToKeepFlag) {
                DAT_TroopValueState.attackInfo.unitsSentToKeepFlag = TRUE;
                this->commandUnitsToMoveToKeep();
            }
            this->processSpottedEnemyTiles();
        }

    }
}
}
