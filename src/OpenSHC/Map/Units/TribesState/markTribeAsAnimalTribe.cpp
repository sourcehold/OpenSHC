#include "../TribesState.func.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00523AB0
        // FUNCTION: STRONGHOLDCRUSADER 0x00523730
        void TribesState::markTribeAsAnimalTribe(int tribeID) { this->tribes[tribeID].isAnimalTribe = 1; }

    }
}
}
