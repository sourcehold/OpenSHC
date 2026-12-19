#include "../GameCore.func.hpp"

namespace OpenSHC {
namespace Game {

    // FUNCTION: STRONGHOLDCRUSADER 0x0046B2F0
    GameCore::~GameCore() { this->currentMenuViewType = UI::Enums::MVT_GAME_CORE_DESTROYED; }

}
}
