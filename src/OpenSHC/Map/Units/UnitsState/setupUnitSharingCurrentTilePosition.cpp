#include "../UnitsState.func.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        // FUNCTION: STRONGHOLDCRUSADER 0x0053BB70
        void UnitsState::setupUnitSharingCurrentTilePosition(int unitID)
        {
            this->setupUnitSharingTileIDs(unitID, this->units[unitID].tile);
        }

    }
}
}
