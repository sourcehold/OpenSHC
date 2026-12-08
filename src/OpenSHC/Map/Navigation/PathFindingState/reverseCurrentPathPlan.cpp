#include "../PathFindingState.func.hpp"

namespace OpenSHC {
namespace Map {
    namespace Navigation {

        /*
          decompilerscript: committed: 2025-01-30 21:57:43.216000
         */
        // FUNCTION: STRONGHOLDCRUSADER 0x0049A5E0
        void PathFindingState::reverseCurrentPathPlan()
        {
            int endDirection;
            int startDirection;
            uint endIndex;
            int swapCount;
            uint index = 0;
            endIndex = this->searchQueue.pathPlanIndex - 1;
            if (this->searchQueue.pathPlanIndex > 1) {
                // two directions per byte: even index in the low nibble, odd index in the high nibble
                swapCount = (this->searchQueue.pathPlanIndex - 2U >> 1) + 1;
                do {
                    if ((index & 1) == 0) {
                        startDirection = this->searchQueue.ptrPathPlan[(int)index / 2] & 0xf;
                    } else {
                        startDirection = (char)this->searchQueue.ptrPathPlan[(int)index / 2] >> 4;
                    }
                    if ((endIndex & 1) == 0) {
                        endDirection = this->searchQueue.ptrPathPlan[(int)endIndex / 2] & 0xf;
                    } else {
                        endDirection = (char)this->searchQueue.ptrPathPlan[(int)endIndex / 2] >> 4;
                    }
                    if ((index & 1) == 0) {
                        this->searchQueue.ptrPathPlan[(int)index / 2] &= 0xf0;
                        this->searchQueue.ptrPathPlan[(int)index / 2] += endDirection;
                    } else {
                        this->searchQueue.ptrPathPlan[(int)index / 2] &= 0xf;
                        this->searchQueue.ptrPathPlan[(int)index / 2] += endDirection << 4;
                    }
                    if ((endIndex & 1) == 0) {
                        this->searchQueue.ptrPathPlan[(int)endIndex / 2] &= 0xf0;
                        this->searchQueue.ptrPathPlan[(int)endIndex / 2] += startDirection;
                    } else {
                        this->searchQueue.ptrPathPlan[(int)endIndex / 2] &= 0xf;
                        this->searchQueue.ptrPathPlan[(int)endIndex / 2] += startDirection << 4;
                    }
                    endIndex--;
                    index++;
                    swapCount--;
                } while (swapCount != 0);
            }
        }

    }
}
}
