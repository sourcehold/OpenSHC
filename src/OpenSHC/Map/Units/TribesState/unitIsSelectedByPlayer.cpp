#include "../TribesState.func.hpp"

#include "OpenSHC/Globals/DAT_UnitSelectionDefinedData.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x005228D0
        // FUNCTION: STRONGHOLDCRUSADER 0x00522550
        BOOLEnum TribesState::unitIsSelectedByPlayer(uint unitID)
        {
            return (DAT_UnitsState.selectedUnitsBitFlags[(int)unitID / 16]
                       & DAT_UnitSelectionDefinedData.BitMaskHelper[(int)unitID % 16])
                != 0;
        }

    }
}
}
