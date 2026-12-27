#include "../TroopValueState.func.hpp"

#include "OpenSHC/Map/Enums/AttackWaveState.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/DAT_TroopValueState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        using OpenSHC::WindowsHelper::Enums::BOOLEnum;

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x005186D0
        // FUNCTION: STRONGHOLDCRUSADER 0x00518350
        BOOLEnum TroopValueState::isAttackWaveComplete()
        {
            for (int i = 0; i < countof(DAT_TroopValueState.attackInfo.nof_tribes); ++i) {
                if (DAT_TroopValueState.attackInfo.nof_tribes[i] != 0
                    && DAT_TroopValueState.attackInfo.attackWaveStates[i] != Map::Enums::AWS_ENDED) {
                    return FALSE;
                }
            }
            return TRUE;
        }

    }
}
}
