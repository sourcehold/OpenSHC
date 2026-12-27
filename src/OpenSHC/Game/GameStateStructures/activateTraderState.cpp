#include "../GameStateStructures.func.hpp"

namespace OpenSHC {
namespace Game {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00458900
    // FUNCTION: STRONGHOLDCRUSADER 0x004586D0
    void GameStateStructures::activateTraderState()
    {
        this->mapAndTime.traderState = 2;
        this->mapAndTime.traderTimer = 0;
    }

}
}
