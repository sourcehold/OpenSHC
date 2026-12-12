#include "../ModifierKeyState.func.hpp"

namespace OpenSHC {
namespace Input {

    // FUNCTION: STRONGHOLDCRUSADER 0x00468A10
    ModifierKeyState::ModifierKeyState()
    {
        this->keyDownUnk = 0;
        this->ctrl = 0;
        this->shift = 0;
    }

    // The original folds this empty body with every other empty function into Global::DoNothing (0x00469F10).
    // FUNCTION: STRONGHOLDCRUSADER 0x00469F10 FOLDED
    ModifierKeyState::~ModifierKeyState() {}

}
}
