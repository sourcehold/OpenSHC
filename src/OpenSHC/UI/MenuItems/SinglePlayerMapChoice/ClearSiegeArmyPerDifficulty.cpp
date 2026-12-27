#include "../SinglePlayerMapChoice.func.hpp"

#include "OpenSHC/Globals/DAT_SiegeInformationArray_2.hpp"
#include "OpenSHC/Globals/INT_ARRAY_00b960b8.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuItems {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0042C1C0
        // FUNCTION: STRONGHOLDCRUSADER 0x0042C190
        void SinglePlayerMapChoice::ClearSiegeArmyPerDifficulty()
        {
            for (int setup = 0; setup < 4; ++setup) {
                INT_ARRAY_00b960b8[setup] = 0;
                // The original clears only the first 11 of each setup's 21 values.
                for (int value = 0; value < 11; ++value) {
                    DAT_SiegeInformationArray_2[setup][0][value] = 0;
                }
            }
        }

    }
}
}
