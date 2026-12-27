#include "../EntityState.func.hpp"

namespace OpenSHC {
namespace Map {
    namespace Entities {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00404A20
        // FUNCTION: STRONGHOLDCRUSADER 0x00404A10
        int EntityState::computeLineOfSightDistanceEitherDirection(
            int microX, int microY, int height, int destMicroX, int destMicroY, int destHeight)
        {
            uint distance
                = this->computeLineOfSightDistance(microX, microY, height, destMicroX, destMicroY, destHeight, 0);
            if (distance == 0) {
                distance
                    = this->computeLineOfSightDistance(destMicroX, destMicroY, destHeight, microX, microY, height, 0);
            }
            return distance;
        }

    }
}
}
