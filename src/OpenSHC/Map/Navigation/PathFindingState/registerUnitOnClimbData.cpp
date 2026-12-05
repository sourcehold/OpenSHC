#include "../PathFindingState.func.hpp"

#include "OpenSHC/Map/Enums/ClimbDataType.hpp"

#include "OpenSHC/Globals/DAT_UnitsState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Navigation {

        // FUNCTION: STRONGHOLDCRUSADER 0x004A4C70
        undefined4 PathFindingState::registerUnitOnClimbData(int param_1, int param_2)
        {
            if (this->field_0xc0 == 0) {
                return 0;
            }
            // one flag for both refusals: the original shares one exit, which one || test moves to the end
            bool const hasRoom = this->climbData[param_1].canBeUsed
                && this->climbData[param_1].numberOfUnitsUsing < countof(this->climbData[param_1].unitIDs);
            if (!hasRoom) {
                return -1;
            }
            ++this->climbData[param_1].numberOfUnitsUsing;
            DAT_UnitsState::instance.units[param_2].climbDataRelated = this->climbData[param_1].climbDataRelated;
            // three tests and stores: one || test makes one store and loses the match
            if (this->climbData[param_1].type == OpenSHC::Map::Enums::CDT_BUILDING_3Unk) {
                DAT_UnitsState::instance.units[param_2].climbDataRelated = 0;
            }
            if (this->climbData[param_1].type == OpenSHC::Map::Enums::CDT_BUILDING_4Unk) {
                DAT_UnitsState::instance.units[param_2].climbDataRelated = 0;
            }
            if (this->climbData[param_1].type == OpenSHC::Map::Enums::CDT_BUILDING_5Unk) {
                DAT_UnitsState::instance.units[param_2].climbDataRelated = 0;
            }
            for (int slot = 0; slot < countof(this->climbData[param_1].unitIDs); ++slot) {
                if (this->climbData[param_1].unitIDs[slot] == 0) {
                    this->climbData[param_1].unitIDs[slot] = param_2;
                    this->climbData[param_1].unitUIDs[slot] = DAT_UnitsState::instance.units[param_2].uid;
                    break;
                }
            }
            return 1;
        }

    }
}
}
