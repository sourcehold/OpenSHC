#include "../TroopValueState.func.hpp"

#include "OpenSHC/Map/AttackInfoSubArrayElement1.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/DAT_TroopValueState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        using OpenSHC::Map::AttackInfoSubArrayElement1;
        using OpenSHC::WindowsHelper::Enums::BOOLEnum;

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0051B000
        // FUNCTION: STRONGHOLDCRUSADER 0x0051AC80
        BOOLEnum TroopValueState::attackInfoHasHigh2Building(int buildingID)
        {
            for (int i = 0; i < 1000; ++i) {
                if (buildingID == DAT_TroopValueState.attackInfo.high2ValuesArray[i].buildingID) {
                    return TRUE;
                }
            }
            return FALSE;
        }

    }
}
}
