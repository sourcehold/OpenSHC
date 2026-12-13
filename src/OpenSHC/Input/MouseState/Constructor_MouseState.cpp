#include "../MouseState.func.hpp"

namespace OpenSHC {
namespace Input {

    // FUNCTION: STRONGHOLDCRUSADER 0x004709B0
    MouseState::MouseState()
    {
        this->time0 = timeGetTime();
        MACRO_CALL_MEMBER(MouseState_Func::storeXYAndResetMouseState, this)();
        this->previewEnabled = 0;
        this->flag = 0;
        this->resetPending = 0;
        this->waitCursorToggle = 0;
        this->cursorType = 0;
        this->field_0x1e4 = 0;
        this->field_0x1dc = -1;
    }

    // The original folds this empty body with every other empty function into Global::DoNothing (0x00469F10).
    // FUNCTION: STRONGHOLDCRUSADER 0x00469F10 FOLDED
    MouseState::~MouseState() {}

}
}
