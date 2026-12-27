#include "../ViewportRenderState.func.hpp"

namespace OpenSHC {
namespace Rendering {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004E2990
    // FUNCTION: STRONGHOLDCRUSADER 0x004E2600
    int ViewportRenderState::resetBatchedRender()
    {
        this->unitBatchedRenderCounterUntil6 = 1;
        this->unitBatch1Count = 0;
        this->unitBatch2Count = 0;
        this->unitBatch3Count = 0;
        this->unitBatch4Count = 0;
        this->unitBatch5Count = 0;
        return 0;
    }

}
}
