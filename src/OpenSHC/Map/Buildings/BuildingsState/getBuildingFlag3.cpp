#include "../BuildingsState.func.hpp"

namespace OpenSHC {
namespace Map {
    namespace Buildings {

        // FUNCTION: STRONGHOLDCRUSADER 0x0040F420
        int BuildingsState::getBuildingFlag3(int buildingID) { return this->buildings[buildingID].castsNoShadow; }

    }
}
}
