#include "../Rocks.func.hpp"

#include "OpenSHC/Globals/DAT_CurrentRockID.hpp"
#include "OpenSHC/Globals/DAT_LandscapeState.hpp"

namespace OpenSHC {
namespace Map {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004F2EF0
    // FUNCTION: STRONGHOLDCRUSADER 0x004F2B60
    void Rocks::UpdateRock3x3C() { DAT_LandscapeState.rocks[DAT_CurrentRockID].gfx = 393; }

}
}
