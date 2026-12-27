#include "../TribesState.func.hpp"

#include "OpenSHC/IO/LowLevelMemory.func.hpp"
#include "OpenSHC/Map/Units/UnitLogicState.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/DAT_LowLevelMemory.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        using OpenSHC::WindowsHelper::Enums::BOOLEnum;

        // The pair slot advances for every member while the count only grows for living ones (0x524FCA), so
        // dead members leave zero holes and trailing living members are not re-indexed. The swap test is
        // signed (jge at 0x525009) and skipped entirely when skipDistanceSort is set.
        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00525300
        // FUNCTION: STRONGHOLDCRUSADER 0x00524EF0
        void TribesState::applyUnitTopSpeedDelayBasedOnTribeSize(int tribeID, BOOLEnum skipDistanceSort)
        {
            short* const tribeSize = &this->tribes[tribeID].size;
            int i;
            int j;
            BOOLEnum swapped;
            if (*tribeSize >= 40) {
                for (i = 0; i < *tribeSize; ++i) {
                    int const unitID = this->getUnitIDForIndexInTribe(tribeID, i);
                    DAT_UnitsState.units[unitID].topSpeedDelayIndex = (short)(i < 199 ? i : 199);
                }
                return;
            }
            this->unitsByMovementDistanceCount = 0;
            DAT_LowLevelMemory.fillMemory_ByteValue(
                sizeof(this->unitsByMovementDistance), 0, this->unitsByMovementDistance);
            for (i = 0; i < *tribeSize; ++i) {
                int const unitID = this->getUnitIDForIndexInTribe(tribeID, i);
                if (DAT_UnitsState.units[unitID].logicalState == ULS_NORMAL
                    && DAT_UnitsState.units[unitID].dying == 0) {
                    ++this->unitsByMovementDistanceCount;
                    this->unitsByMovementDistance[i].unitID = (short)unitID;
                    if (skipDistanceSort == FALSE) {
                        this->unitsByMovementDistance[i].movementDistance
                            = DAT_UnitsState.units[unitID].movementDistance;
                    }
                }
            }
            do {
                swapped = FALSE;
                for (j = 0; j < this->unitsByMovementDistanceCount - 1; ++j) {
                    int const unitID = this->unitsByMovementDistance[j].unitID;
                    int const nextUnitID = this->unitsByMovementDistance[j + 1].unitID;
                    int const distance = this->unitsByMovementDistance[j].movementDistance;
                    int const nextDistance = this->unitsByMovementDistance[j + 1].movementDistance;
                    if (skipDistanceSort == FALSE && nextDistance < distance) {
                        swapped = TRUE;
                        // match-driven: the swap in two identical arms of an arbitrary test, merged again by MSVC
                        // after register allocation. With two uses the next pair's unitID stays a movsx load in
                        // front of the test as in the original (with one, it is sunk into the swap as a 16-bit
                        // copy and the counter takes ebx). A test on a field leaves a dead cmp behind, one on
                        // a pair value changes the registers of the first loops.
                        if (swapped > 5) {
                            this->unitsByMovementDistance[j].unitID = (short)nextUnitID;
                            this->unitsByMovementDistance[j + 1].unitID = (short)unitID;
                            this->unitsByMovementDistance[j].movementDistance = (short)nextDistance;
                            this->unitsByMovementDistance[j + 1].movementDistance = (short)distance;
                        } else {
                            this->unitsByMovementDistance[j].unitID = (short)nextUnitID;
                            this->unitsByMovementDistance[j + 1].unitID = (short)unitID;
                            this->unitsByMovementDistance[j].movementDistance = (short)nextDistance;
                            this->unitsByMovementDistance[j + 1].movementDistance = (short)distance;
                        }
                    }
                }
            } while (swapped);
            for (i = 0; i < this->unitsByMovementDistanceCount; ++i) {
                DAT_UnitsState.units[this->unitsByMovementDistance[i].unitID].topSpeedDelayIndex = (short)i;
            }
        }

    }
}
}
