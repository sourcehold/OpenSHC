#include "../Units.func.hpp"

#include "OpenSHC/Map/Units/UnitLogicState.hpp"
#include "OpenSHC/Map/Units/UnitType.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"

namespace OpenSHC {
namespace Map {

    using OpenSHC::WindowsHelper::Enums::BOOLEnum;

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0053A440
    // FUNCTION: STRONGHOLDCRUSADER 0x0053A020
    BOOLEnum Units::CurrentUnitHasHealer()
    {
        int const currentPlayer = DAT_GameSynchronyState.currentPlayerSlotID;
        for (int unitID = 1; unitID < DAT_UnitsState.maxUnitCount; ++unitID) {
            if (DAT_UnitsState.units[unitID].logicalState != OpenSHC::Map::Units::ULS_INVISIBLE
                && DAT_UnitsState.units[unitID].owner == currentPlayer
                && DAT_UnitsState.units[unitID].unitType == OpenSHC::Map::Units::UT_HEALER) {
                return TRUE;
            }
        }
        return FALSE;
    }

}
}
