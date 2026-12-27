#include "../Rocks.func.hpp"

#include "OpenSHC/Globals/DAT_CurrentRockID.hpp"
#include "OpenSHC/Globals/DAT_LandscapeState.hpp"

namespace OpenSHC {
namespace Map {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004F2E50
    // FUNCTION: STRONGHOLDCRUSADER 0x004F2AC0
    void Rocks::UpdateRock2x2B() { DAT_LandscapeState.rocks[DAT_CurrentRockID].gfx = 481; }

}
}
