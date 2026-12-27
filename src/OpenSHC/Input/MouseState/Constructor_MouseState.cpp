#include "../MouseState.func.hpp"

namespace OpenSHC {
namespace Input {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00470BD0
    // FUNCTION: STRONGHOLDCRUSADER 0x004709B0
    MouseState::MouseState()
    {
        this->lastActivityTime = timeGetTime();
        this->storeXYAndResetMouseState();
        this->previewEnabled = 0;
        this->flag = 0;
        this->resetPending = 0;
        this->waitCursorToggle = 0;
        this->cursorType = 0;
        this->field_0x1e4 = 0;
        this->commandCursorOverlay = -1;
    }

}
}
