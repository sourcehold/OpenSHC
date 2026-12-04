#include "../TroopValueState.func.hpp"

#include "OpenSHC/Map/Enums/AttackWaveState.hpp"
#include "OpenSHC/Map/Enums/TribeState.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_TribesState.hpp"
#include "OpenSHC/Globals/DAT_TroopValueState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        using WindowsHelper::Enums::BOOLEnum;

        // FUNCTION: STRONGHOLDCRUSADER 0x005182A0
        BOOLEnum TroopValueState::searchTribeWithProperties(int attackID)
        {
            if (DAT_TroopValueState::instance.attackInfo.nof_tribes[attackID] == 0) {
                return FALSE;
            }
            int owner = 0;
            for (int tribeID = 1; tribeID < countof(DAT_TribesState::instance.tribes); ++tribeID) {
                if (DAT_TribesState::instance.tribes[tribeID].tribeState == Map::Enums::TRS_ACTIVE
                    && DAT_TribesState::instance.tribes[tribeID].owner
                    && DAT_TribesState::instance.tribes[tribeID].owner
                        != DAT_GameSynchronyState::instance.currentPlayerSlotID) {
                    owner = DAT_TribesState::instance.tribes[tribeID].owner;
                    break;
                }
            }
            if (!owner) {
                DAT_TroopValueState::instance.attackInfo.nof_tribes[attackID] = 0;
                DAT_TroopValueState::instance.attackInfo.unknownByteArray02[attackID] = 0;
                return FALSE;
            }
            DAT_TroopValueState::instance.attackInfo.attackWavePlayerIDArray[attackID] = owner;
            DAT_TroopValueState::instance.attackInfo.attacker
                = DAT_TroopValueState::instance.attackInfo.attackWavePlayerIDArray[attackID];
            DAT_TroopValueState::instance.attackInfo.attackWaveTicker[attackID] = 10000;
            DAT_TroopValueState::instance.attackInfo.value3Array01[attackID] = Map::Enums::AWS_ASSIGNING_TARGETS;
            DAT_TroopValueState::instance.attackInfo.value10 = 10;
            return TRUE;
        }

    }
}
}
