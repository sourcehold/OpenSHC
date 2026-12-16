#include "../TroopValueState.func.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        using OpenSHC::Map::Units::TroopValueState;

        // FUNCTION: STRONGHOLDCRUSADER 0x0051D680
        TroopValueState::TroopValueState() { this->clearAttackInfo(); }

        // The original folds this empty body with every other empty function into Global::DoNothing (0x00469F10).
        // FUNCTION: STRONGHOLDCRUSADER 0x00469F10 FOLDED
        TroopValueState::~TroopValueState() {}

    }

}
}
