#include "../MouseState.func.hpp"

namespace OpenSHC {
namespace Input {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004682D0
    // FUNCTION: STRONGHOLDCRUSADER 0x004680B0
    void MouseState::updateMouseWheelStatus(int delta) { this->mouseWheelDelta = delta; }

}
}
