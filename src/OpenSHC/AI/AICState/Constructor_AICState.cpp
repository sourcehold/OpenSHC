#include "../AICState.func.hpp"

namespace OpenSHC {
namespace AI {

    // FUNCTION: STRONGHOLDCRUSADER 0x004D3940
    AICState::AICState()
    {
        MACRO_CALL_MEMBER(AICState_Func::setInitialAIC, this)();
        this->aiTauntResponseTimeWindow = 0;
    }

    // The original folds this empty body with every other empty function into Global::DoNothing (0x00469F10).
    // FUNCTION: STRONGHOLDCRUSADER 0x00469F10 FOLDED
    AICState::~AICState() {}

}
}
