#include "../Rocks.func.hpp"

#include "OpenSHC/Globals/DAT_CurrentRockID.hpp"
#include "OpenSHC/Globals/DAT_LandscapeState.hpp"

namespace OpenSHC {
namespace Map {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004F2DD0
    // FUNCTION: STRONGHOLDCRUSADER 0x004F2A40
    void Rocks::UpdateRock1x1B() { DAT_LandscapeState.rocks[DAT_CurrentRockID].gfx = 533; }

}
}
