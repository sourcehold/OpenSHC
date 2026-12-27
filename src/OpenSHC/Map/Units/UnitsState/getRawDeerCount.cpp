#include "../UnitsState.func.hpp"

#include "OpenSHC/Map/Units/UnitType.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00537C60
        // FUNCTION: STRONGHOLDCRUSADER 0x00537840
        int UnitsState::getRawDeerCount()
        {
            int _deerCount = 0;
            for (int unitID = 1; unitID < countof(this->units); ++unitID) {
                if (this->units[unitID].unitType == OpenSHC::Map::Units::UT_ANTELOPESHDEER) {
                    ++_deerCount;
                }
            }
            return _deerCount;
        }

    }
}
}
