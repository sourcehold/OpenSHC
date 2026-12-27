#include "../TroopValueState.func.hpp"

#include "OpenSHC/Map.func.hpp"
#include "OpenSHC/Map/Enums/AttackWaveState.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_TribesState.hpp"
#include "OpenSHC/Globals/DAT_TroopValueState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        using WindowsHelper::Enums::BOOLEnum;

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00518620
        // FUNCTION: STRONGHOLDCRUSADER 0x005182A0
        BOOLEnum TroopValueState::searchTribeWithProperties(int attackID)
        {
            if (DAT_TroopValueState.attackInfo.nof_tribes[attackID] == 0) {
                return FALSE;
            }
            int owner = 0;
            for (int tribeID = 1; tribeID < countof(DAT_TribesState.tribes); ++tribeID) {
                if (DAT_TribesState.tribes[tribeID].tribeState == 2 && DAT_TribesState.tribes[tribeID].owner
                    && DAT_TribesState.tribes[tribeID].owner != DAT_GameSynchronyState.currentPlayerSlotID) {
                    owner = DAT_TribesState.tribes[tribeID].owner;
                    break;
                }
            }
            if (!owner) {
                DAT_TroopValueState.attackInfo.nof_tribes[attackID] = 0;
                DAT_TroopValueState.attackInfo.idleTribeCounts[attackID] = 0;
                return FALSE;
            }
            DAT_TroopValueState.attackInfo.attackWavePlayerIDArray[attackID] = owner;
            DAT_TroopValueState.attackInfo.attacker = DAT_TroopValueState.attackInfo.attackWavePlayerIDArray[attackID];
            DAT_TroopValueState.attackInfo.attackWaveTicker[attackID] = 10000;
            DAT_TroopValueState.attackInfo.attackWaveStates[attackID] = Map::Enums::AWS_ASSIGNING_TARGETS;
            DAT_TroopValueState.attackInfo.value10 = 10;
            return TRUE;
        }

    }
}
}
