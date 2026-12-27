#include "../Rocks.func.hpp"

#include "OpenSHC/Globals/DAT_CurrentRockID.hpp"
#include "OpenSHC/Globals/DAT_LandscapeState.hpp"

namespace OpenSHC {
namespace Map {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004F2E30
    // FUNCTION: STRONGHOLDCRUSADER 0x004F2AA0
    void Rocks::UpdateRock2x2A() { DAT_LandscapeState.rocks[DAT_CurrentRockID].gfx = 465; }

}
}
