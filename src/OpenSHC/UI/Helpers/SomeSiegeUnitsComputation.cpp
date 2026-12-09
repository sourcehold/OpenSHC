#include "../Helpers.func.hpp"

#include "OpenSHC/Globals/DAT_RenderingDefinedData.hpp"
#include "OpenSHC/Globals/DAT_SiegeInformationArray.hpp"
#include "OpenSHC/Globals/DAT_SiegeInformationArray_2.hpp"
#include "OpenSHC/Globals/DAT_SiegeRemainingPoints.hpp"
#include "OpenSHC/Globals/INT_ARRAY_00b960b8.hpp"

namespace OpenSHC {
namespace UI {

    // FUNCTION: STRONGHOLDCRUSADER 0x0042C1E0
    void Helpers::SomeSiegeUnitsComputation(int slot)
    {
        // 21 values from ARCHER (7 units by 3), then 4 slot percentages from field_0x548dc: the last value and the
        // first percentage are the same int, as in the original.
        int* const unitValues = &DAT_RenderingDefinedData::instance.ARCHER;
        int* const slotPercentages = &DAT_RenderingDefinedData::instance.field_0x548dc;
        // Setup 1's units: the total is summed from them, and the other setups are scaled from them below (the
        // pointer, read in both loops, gives the original's order of the products in each)
        int (*const baseUnits)[3] = DAT_SiegeInformationArray_2::instance[1];
        int total = INT_ARRAY_00b960b8::instance[1];
        for (int unit = 0; unit < countof(DAT_SiegeInformationArray::instance); ++unit) {
            for (int value = 0; value < countof(DAT_SiegeInformationArray::instance[0]); ++value) {
                total += baseUnits[unit][value] * unitValues[unit * 3 + value];
            }
        }
        int budgets[countof(INT_ARRAY_00b960b8::instance)];
        for (int budget = 0; budget < countof(budgets); ++budget) {
            budgets[budget] = slotPercentages[budget] * total / 100;
        }
        for (int setup = 0; setup < countof(INT_ARRAY_00b960b8::instance); ++setup) {
            INT_ARRAY_00b960b8::instance[setup] = DAT_SiegeRemainingPoints::instance;
            // The 7 units by 3 values are copied as one run of 21 (nested loops compile to different code).
            for (int value = 0;
                value < countof(DAT_SiegeInformationArray::instance) * countof(DAT_SiegeInformationArray::instance[0]);
                ++value) {
                DAT_SiegeInformationArray_2::instance[setup][value / 3][value % 3]
                    = DAT_SiegeInformationArray::instance[value / 3][value % 3];
            }
        }
        if (slot != 1) {
            int const percentage = slotPercentages[slot];
            int cost = 0;
            // The three values are written out: a loop over them compiles to different code.
            for (int unit = 0; unit < countof(DAT_SiegeInformationArray::instance); ++unit) {
                DAT_SiegeInformationArray_2::instance[1][unit][0]
                    = DAT_SiegeInformationArray_2::instance[slot][unit][0] * 100 / percentage;
                DAT_SiegeInformationArray_2::instance[1][unit][1]
                    = DAT_SiegeInformationArray_2::instance[slot][unit][1] * 100 / percentage;
                DAT_SiegeInformationArray_2::instance[1][unit][2]
                    = DAT_SiegeInformationArray_2::instance[slot][unit][2] * 100 / percentage;
                cost += DAT_SiegeInformationArray_2::instance[1][unit][0] * unitValues[unit * 3]
                    + DAT_SiegeInformationArray_2::instance[1][unit][1] * unitValues[unit * 3 + 1]
                    + DAT_SiegeInformationArray_2::instance[1][unit][2] * unitValues[unit * 3 + 2];
            }
            INT_ARRAY_00b960b8::instance[1] = total - cost;
            if (INT_ARRAY_00b960b8::instance[1] < 0) {
                INT_ARRAY_00b960b8::instance[1] = 0;
            }
        }
        // The other setups are scaled from setup 1.
        for (int other = 0; other < countof(INT_ARRAY_00b960b8::instance); ++other) {
            if (other == slot || other == 1) {
                continue;
            }
            int const percentage = slotPercentages[other];
            int cost = 0;
            for (int unit = 0; unit < countof(DAT_SiegeInformationArray::instance); ++unit) {
                for (int value = 0; value < countof(DAT_SiegeInformationArray::instance[0]); ++value) {
                    DAT_SiegeInformationArray_2::instance[other][unit][value]
                        = baseUnits[unit][value] * percentage / 100;
                    cost += DAT_SiegeInformationArray_2::instance[other][unit][value] * unitValues[unit * 3 + value];
                }
            }
            INT_ARRAY_00b960b8::instance[other] = budgets[other] - cost;
            if (INT_ARRAY_00b960b8::instance[other] < 0) {
                INT_ARRAY_00b960b8::instance[other] = 0;
            }
        }
    }

}
}
