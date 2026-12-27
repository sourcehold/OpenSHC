#include "../GameStateStructures.func.hpp"

namespace OpenSHC {
namespace Game {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00458920
    // FUNCTION: STRONGHOLDCRUSADER 0x004586F0
    void GameStateStructures::resetTraderState()
    {
        this->mapAndTime.traderState = 0;
        this->mapAndTime.traderTimer = 0;
    }

}
}
