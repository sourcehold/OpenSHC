#include "../TroopValueState.func.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        using OpenSHC::Map::Units::TroopValueState;

        // The linker keeps one of the empty bodies the original folds into Global::DoNothing (/OPT:ICF), and which
        // one depends on the whole link, so every one of them goes there (0x00469F10), not beside its constructor.
        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00402AE0 FOLDED
        // FUNCTION: STRONGHOLDCRUSADER 0x00469F10 FOLDED
        TroopValueState::~TroopValueState() {}

    }
}
}
