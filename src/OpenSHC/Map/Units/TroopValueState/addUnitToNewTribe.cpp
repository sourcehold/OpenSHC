#include "../TroopValueState.func.hpp"

#include "OpenSHC/Map.func.hpp"
#include "OpenSHC/Map/Units/TribesState.func.hpp"
#include "OpenSHC/Game/GameMode.hpp"
#include "OpenSHC/Game/GameMode2.hpp"
#include "OpenSHC/Map/MapType2.hpp"
#include "OpenSHC/Map/Units/SomeTribeBehaviorType.hpp"

#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_MapPropertiesState.hpp"
#include "OpenSHC/Globals/DAT_TribesState.hpp"
#include "OpenSHC/Globals/DAT_TroopValueState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0051BFF0
        // FUNCTION: STRONGHOLDCRUSADER 0x0051BC70
        void TroopValueState::addUnitToNewTribe(int unitID, int attackWave, AITribeType tribeType, int playerID)
        {
            int tribeID;
            if (DAT_GameSynchronyState.currentGameMode != Game::GM_SOLITARY) {
                tribeID = DAT_TribesState.createTribeForPlayer(playerID);
            } else {
                int wavePlayerID = DAT_TroopValueState.attackInfo.attackWavePlayerIDArray[attackWave];
                if (!wavePlayerID) {
                    wavePlayerID = 2;
                }
                if (DAT_GameCore.gameMode_2 == Game::GM_CUSTOM_MAP
                    && DAT_MapPropertiesState.SEC_U3_MapType2_1 == Map::MT_SIEGE) {
                    wavePlayerID = 2;
                }
                tribeID = DAT_TribesState.createTribe(wavePlayerID, 0);
                DAT_TribesState.tribes[tribeID].tribeBehaviorType = Map::Units::STBT_6;
            }
            DAT_TribesState.tribes[tribeID].tribeType = tribeType;
            DAT_TribesState.tribes[tribeID].attackWave = attackWave;
            DAT_TribesState.tribes[tribeID].assignedAttackStage = 0;
            DAT_TribesState.addUnitToTribe(unitID, tribeID);
        }

    }
}
}
