#include "../PathFindingState.func.hpp"

namespace OpenSHC {
namespace Map {
    namespace Navigation {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004A5440
        // FUNCTION: STRONGHOLDCRUSADER 0x004A52D0
        void PathFindingState::clearActiveClimbDataOfType6And7()
        {
            for (int climbID = 1; climbID < countof(this->climbData); ++climbID) {
                if (this->climbData[climbID].canBeUsed) {
                    if (this->climbData[climbID].type == 6) {
                        this->clearClimbData(climbID);
                    }
                    if (this->climbData[climbID].type == 7) {
                        this->clearClimbData(climbID);
                    }
                }
            }
        }

    }
}
}
