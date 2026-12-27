#include "../PathFindingState.func.hpp"

namespace OpenSHC {
namespace Map {
    namespace Navigation {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0049A750
        // FUNCTION: STRONGHOLDCRUSADER 0x0049A5E0
        void PathFindingState::reverseCurrentPathPlan()
        {
            // two directions per byte: even index in the low nibble, odd index in the high nibble
            int index = 0;
            int endIndex = this->searchQueue.pathPlanIndex - 1;
            // counts the directions that are still to swap, which makes the compiler count the swaps
            for (int remaining = this->searchQueue.pathPlanIndex; remaining > 1; remaining -= 2, index++, endIndex--) {
                int startDirection;
                if ((index & 1) == 0) {
                    startDirection = this->searchQueue.ptrPathPlan[index / 2] & 0xf;
                } else {
                    startDirection = (char)this->searchQueue.ptrPathPlan[index / 2] >> 4;
                }
                int endDirection;
                if ((endIndex & 1) == 0) {
                    endDirection = this->searchQueue.ptrPathPlan[endIndex / 2] & 0xf;
                } else {
                    endDirection = (char)this->searchQueue.ptrPathPlan[endIndex / 2] >> 4;
                }
                if ((index & 1) == 0) {
                    this->searchQueue.ptrPathPlan[index / 2] &= 0xf0;
                    this->searchQueue.ptrPathPlan[index / 2] += endDirection;
                } else {
                    this->searchQueue.ptrPathPlan[index / 2] &= 0xf;
                    this->searchQueue.ptrPathPlan[index / 2] += endDirection << 4;
                }
                if ((endIndex & 1) == 0) {
                    this->searchQueue.ptrPathPlan[endIndex / 2] &= 0xf0;
                    this->searchQueue.ptrPathPlan[endIndex / 2] += startDirection;
                } else {
                    this->searchQueue.ptrPathPlan[endIndex / 2] &= 0xf;
                    this->searchQueue.ptrPathPlan[endIndex / 2] += startDirection << 4;
                }
            }
        }

    }
}
}
