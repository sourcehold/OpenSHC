#include "../EntityState.func.hpp"

#include "OpenSHC/Map.func.hpp"

namespace OpenSHC {
namespace Map {
    namespace Entities {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00402BE0
        // FUNCTION: STRONGHOLDCRUSADER 0x00402BD0
        int EntityState::angleToRotationFrameIndex(int angle)
        {
            if (angle <= 5) {
                if (angle <= -50) {
                    return 0;
                }
                if (angle <= -35) {
                    return 1;
                }
                if (angle <= -17) {
                    return 2;
                }
                if (angle <= -5) {
                    return 3;
                }
            } else {
                if (angle <= 20) {
                    return 5;
                }
                if (angle <= 35) {
                    return 6;
                }
                if (angle <= 50) {
                    return 7;
                }
                if (angle <= 90) {
                    return 8;
                }
            }
            return 4;
        }

    }
}
}
