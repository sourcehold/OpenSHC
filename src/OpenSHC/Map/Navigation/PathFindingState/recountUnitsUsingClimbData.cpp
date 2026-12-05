#include "../PathFindingState.func.hpp"

#include "OpenSHC/Map/Units/UnitLogicState.hpp"

#include "OpenSHC/Globals/DAT_UnitsState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Navigation {

        using OpenSHC::Map::Units::UnitLogicState;

        /*
          decompilerscript: committed: 2025-01-30 21:57:43.216000
         */
        // FUNCTION: STRONGHOLDCRUSADER 0x004A4BB0
        void PathFindingState::recountUnitsUsingClimbData(int climbDataID)
        {
            this->climbData[climbDataID].numberOfUnitsUsing = 0;
            if (!this->climbData[climbDataID].canBeUsed) {
                return;
            }
            // drop the units that left the climb point, count the rest
            int slot = 0;
            do {
                int* const slotUnitID = &this->climbData[climbDataID].unitIDs[slot];
                int const unitID = *slotUnitID;
                if (unitID != 0) {
                    int* const slotUnitUID = &this->climbData[climbDataID].unitUIDs[slot];
                    int const unitUID = *slotUnitUID;
                    if (DAT_UnitsState::instance.units[unitID].logicalState != OpenSHC::Map::Units::ULS_NORMAL) {
                        *slotUnitID = 0;
                        *slotUnitUID = 0;
                    } else if (DAT_UnitsState::instance.units[unitID].uid != unitUID) {
                        *slotUnitID = 0;
                        *slotUnitUID = 0;
                    } else if (DAT_UnitsState::instance.units[unitID].climbDataID != climbDataID) {
                        *slotUnitID = 0;
                        *slotUnitUID = 0;
                    } else {
                        this->climbData[climbDataID].numberOfUnitsUsing++;
                    }
                }
                slot++;
            } while (slot < countof(this->climbData[climbDataID].unitIDs));
        }

    }
}
}
