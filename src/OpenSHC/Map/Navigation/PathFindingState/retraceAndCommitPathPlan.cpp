#include "../PathFindingState.func.hpp"

namespace OpenSHC {
namespace Map {
    namespace Navigation {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004A9F40
        // FUNCTION: STRONGHOLDCRUSADER 0x004A9DD0
        undefined4 PathFindingState::retraceAndCommitPathPlan()
        {
            this->searchQueue.pathPlanIndex = 0;
            this->traceAndCommitPathPlan(this->unitX, this->unitY, this->destinationX, this->destinationY, 0);
            return this->searchQueue.pathPlanIndex;
        }

    }
}
}
