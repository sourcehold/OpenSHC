#include "../PathFindingState.func.hpp"

namespace OpenSHC {
namespace Map {
    namespace Navigation {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00496F90
        // FUNCTION: STRONGHOLDCRUSADER 0x00496E20
        undefined4 PathFindingState::getComputationalTileIndex() { return this->searchQueue.writeIndex; }

    }
}
}
