#include "../GameCore.func.hpp"

namespace OpenSHC {
namespace Game {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0046B510
    // FUNCTION: STRONGHOLDCRUSADER 0x0046B2F0
    GameCore::~GameCore() { this->currentMenuViewType = UI::Enums::MVT_GAME_CORE_DESTROYED; }

}
}
