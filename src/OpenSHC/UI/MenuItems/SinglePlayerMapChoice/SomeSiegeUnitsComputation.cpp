#include "../SinglePlayerMapChoice.func.hpp"

#include "OpenSHC/Globals/DAT_RenderingDefinedData.hpp"
#include "OpenSHC/Globals/DAT_SiegeInformationArray.hpp"
#include "OpenSHC/Globals/DAT_SiegeInformationArray_2.hpp"
#include "OpenSHC/Globals/DAT_SiegeRemainingPoints.hpp"
#include "OpenSHC/Globals/INT_ARRAY_00b960b8.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuItems {

        // FUNCTION: STRONGHOLDCRUSADER 0x0042C1E0
        void SinglePlayerMapChoice::SomeSiegeUnitsComputation(int slot)
        {
            // 21 values from ARCHER (7 units by 3), then 4 slot percentages from field_0x548dc: the last value and the
            // first percentage are the same int, as in the original.
            int* const unitValues = &DAT_RenderingDefinedData::instance.ARCHER;
            int* const slotPercentages = &DAT_RenderingDefinedData::instance.field_0x548dc;
            // Slot 1's units: the total is summed from them, and the other slots are scaled from them below (the
            // pointer, read in both loops, gives the original's order of the products in each)
            int (*const baseUnits)[3] = DAT_SiegeInformationArray_2::instance[1];
            int total = INT_ARRAY_00b960b8::instance[1];
            for (int unit = 0; unit < countof(DAT_SiegeInformationArray::instance); ++unit) {
                for (int value = 0; value < countof(DAT_SiegeInformationArray::instance[0]); ++value) {
                    total += baseUnits[unit][value] * unitValues[unit * 3 + value];
                }
            }
            int budgets[countof(INT_ARRAY_00b960b8::instance)];
            for (int eachSlot = 0; eachSlot < countof(budgets); ++eachSlot) {
                budgets[eachSlot] = slotPercentages[eachSlot] * total / 100;
            }
            for (int eachSlot = 0; eachSlot < countof(INT_ARRAY_00b960b8::instance); ++eachSlot) {
                INT_ARRAY_00b960b8::instance[eachSlot] = DAT_SiegeRemainingPoints::instance;
                // The 7 units by 3 values are copied as one run of 21 (nested loops compile to different code).
                for (int value = 0; value
                    < countof(DAT_SiegeInformationArray::instance) * countof(DAT_SiegeInformationArray::instance[0]);
                    ++value) {
                    DAT_SiegeInformationArray_2::instance[eachSlot][value / 3][value % 3]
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
            // The other slots are scaled from slot 1.
            for (int otherSlot = 0; otherSlot < countof(INT_ARRAY_00b960b8::instance); ++otherSlot) {
                if (otherSlot == slot || otherSlot == 1) {
                    continue;
                }
                int const percentage = slotPercentages[otherSlot];
                int cost = 0;
                for (int unit = 0; unit < countof(DAT_SiegeInformationArray::instance); ++unit) {
                    for (int value = 0; value < countof(DAT_SiegeInformationArray::instance[0]); ++value) {
                        DAT_SiegeInformationArray_2::instance[otherSlot][unit][value]
                            = baseUnits[unit][value] * percentage / 100;
                        cost += DAT_SiegeInformationArray_2::instance[otherSlot][unit][value]
                            * unitValues[unit * 3 + value];
                    }
                }
                INT_ARRAY_00b960b8::instance[otherSlot] = budgets[otherSlot] - cost;
                if (INT_ARRAY_00b960b8::instance[otherSlot] < 0) {
                    INT_ARRAY_00b960b8::instance[otherSlot] = 0;
                }
            }
        }

    }
}
}
