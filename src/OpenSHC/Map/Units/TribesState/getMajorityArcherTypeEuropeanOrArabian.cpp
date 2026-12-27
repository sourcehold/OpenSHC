#include "../TribesState.func.hpp"

#include "OpenSHC/Map/Units/UnitLogicState.hpp"
#include "OpenSHC/Map/Units/UnitType.hpp"

#include "OpenSHC/Globals/DAT_UnitsState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x005246C0
        // FUNCTION: STRONGHOLDCRUSADER 0x005242B0
        UnitType TribesState::getMajorityArcherTypeEuropeanOrArabian(int tribeID)
        {
            int europeanArcherCount = 0;
            int arabArcherCount = 0;
            int const size = this->tribes[tribeID].size;
            for (int i = 0; i < size;) {
                int const unitID = this->getUnitIDForIndexInTribe(tribeID, i);
                ++i;
                if (DAT_UnitsState.units[unitID].logicalState == ULS_NORMAL
                    && DAT_UnitsState.units[unitID].dying == 0) {
                    if (DAT_UnitsState.units[unitID].unitType == UT_A_ARCHER) {
                        ++arabArcherCount;
                    }
                    if (DAT_UnitsState.units[unitID].unitType == UT_E_ARCHER) {
                        ++europeanArcherCount;
                    }
                }
            }
            if (arabArcherCount > europeanArcherCount) {
                return UT_A_ARCHER;
            }
            return UT_E_ARCHER;
        }

    } // namespace Units
} // namespace Map
} // namespace OpenSHC
