#include "../AICState.func.hpp"

namespace OpenSHC {
namespace AI {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004D3CF0
    // FUNCTION: STRONGHOLDCRUSADER 0x004D3940
    AICState::AICState()
    {
        this->setInitialAIC();
        this->aiTauntResponseTimeWindow = 0;
    }

}
}
