#include "../PathFindingState.func.hpp"

#include "OpenSHC/Map/Enums/ClimbDataType.hpp"

#include "OpenSHC/Globals/DAT_UnitsState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Navigation {

        using OpenSHC::Map::Enums::CDT_BUILDING_3Unk;
        using OpenSHC::Map::Enums::CDT_BUILDING_4Unk;
        using OpenSHC::Map::Enums::CDT_BUILDING_5Unk;

        /*
          Attempts to register unit param_2 on climb data slot param_1. Returns 0 if the climb system is   disabled
          (field63_0xc0 == 0), -1 if the slot is unusable or already at capacity (50 units), or 1   on success. On
          success increments numberOfUnitsUsing, stores the unit ID and UID in the first   free slot, and copies
          climbDataRelated to the unit (zeroed for climb types 3, 4, and 5).      renamed by: Claude Sonnet 4.6
         */
        // FUNCTION: STRONGHOLDCRUSADER 0x004A4C70
        undefined4 PathFindingState::registerUnitOnClimbData(int climbDataID, int unitID)
        {
            if (this->field_0xc0 == 0) {
                return 0;
            }
            if (!this->climbData[climbDataID].canBeUsed) {
                return -1;
            }
            int const usingCount = this->climbData[climbDataID].numberOfUnitsUsing;
            if (usingCount >= countof(this->climbData[climbDataID].unitIDs)) {
                return -1;
            }
            this->climbData[climbDataID].numberOfUnitsUsing = usingCount + 1;
            DAT_UnitsState::instance.units[unitID].climbDataRelated = this->climbData[climbDataID].climbDataRelated;
            if (this->climbData[climbDataID].type == CDT_BUILDING_3Unk) {
                DAT_UnitsState::instance.units[unitID].climbDataRelated = 0;
            }
            if (this->climbData[climbDataID].type == CDT_BUILDING_4Unk) {
                DAT_UnitsState::instance.units[unitID].climbDataRelated = 0;
            }
            if (this->climbData[climbDataID].type == CDT_BUILDING_5Unk) {
                DAT_UnitsState::instance.units[unitID].climbDataRelated = 0;
            }
            int slot = 0;
            int* slotUnitID = this->climbData[climbDataID].unitIDs;
            do {
                if (*slotUnitID == 0) {
                    this->climbData[climbDataID].unitIDs[slot] = unitID;
                    this->climbData[climbDataID].unitUIDs[slot] = DAT_UnitsState::instance.units[unitID].uid;
                    return 1;
                }
                slot++;
                slotUnitID++;
            } while (slot < countof(this->climbData[climbDataID].unitIDs));
            return 1;
        }

    }
}
}
