#include "../BuildingsState.func.hpp"

namespace OpenSHC {
namespace Map {
    namespace Buildings {

        // FUNCTION: STRONGHOLDCRUSADER 0x0041A760
        BuildingsState::BuildingsState()
        {
            this->field_0x18e080 = timeGetTime();
            this->refreshAllFieldTiles = 1;
            this->gatePathLinkageUpdatePending = 0;
            this->counter = 0;
            this->clearBuildings();
            this->maxBuildingsCount = 2000;
        }

        // The original folds this empty body with every other empty function into Global::DoNothing (0x00469F10).
        // FUNCTION: STRONGHOLDCRUSADER 0x00469F10 FOLDED
        BuildingsState::~BuildingsState() {}

    }

}
}
