#include "../PathFindingState.func.hpp"

#include "OpenSHC/Map/Enums/ClimbDataType.hpp"

#include "OpenSHC/Globals/DAT_UnitsState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Navigation {

        // FUNCTION: STRONGHOLDCRUSADER 0x004A4C70
        int PathFindingState::registerUnitOnClimbData(int climbDataID, int unitID)
        {
            if (this->field_0xc0 == 0) {
                return 0;
            }
            // one flag for both refusals: the original shares one exit, which one || test moves to the end
            bool const hasRoom = this->climbData[climbDataID].canBeUsed
                && this->climbData[climbDataID].numberOfUnitsUsing < countof(this->climbData[climbDataID].unitIDs);
            if (!hasRoom) {
                return -1;
            }
            ++this->climbData[climbDataID].numberOfUnitsUsing;
            DAT_UnitsState::instance.units[unitID].climbDataRelated = this->climbData[climbDataID].climbDataRelated;
            // three tests and stores: one || test makes one store and loses the match
            if (this->climbData[climbDataID].type == OpenSHC::Map::Enums::CDT_BUILDING_3Unk) {
                DAT_UnitsState::instance.units[unitID].climbDataRelated = 0;
            }
            if (this->climbData[climbDataID].type == OpenSHC::Map::Enums::CDT_BUILDING_4Unk) {
                DAT_UnitsState::instance.units[unitID].climbDataRelated = 0;
            }
            if (this->climbData[climbDataID].type == OpenSHC::Map::Enums::CDT_BUILDING_5Unk) {
                DAT_UnitsState::instance.units[unitID].climbDataRelated = 0;
            }
            for (int slot = 0; slot < countof(this->climbData[climbDataID].unitIDs); ++slot) {
                if (this->climbData[climbDataID].unitIDs[slot] == 0) {
                    this->climbData[climbDataID].unitIDs[slot] = unitID;
                    this->climbData[climbDataID].unitUIDs[slot] = DAT_UnitsState::instance.units[unitID].uid;
                    break;
                }
            }
            return 1;
        }

    }
}
}
