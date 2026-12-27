#include "../Rocks.func.hpp"

#include "OpenSHC/Globals/DAT_CurrentRockID.hpp"
#include "OpenSHC/Globals/DAT_LandscapeState.hpp"

namespace OpenSHC {
namespace Map {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004F2E70
    // FUNCTION: STRONGHOLDCRUSADER 0x004F2AE0
    void Rocks::UpdateRock2x2C() { DAT_LandscapeState.rocks[DAT_CurrentRockID].gfx = 497; }

}
}
