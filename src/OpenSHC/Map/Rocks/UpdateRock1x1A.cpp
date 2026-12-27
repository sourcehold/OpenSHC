#include "../Rocks.func.hpp"

#include "OpenSHC/Globals/DAT_CurrentRockID.hpp"
#include "OpenSHC/Globals/DAT_LandscapeState.hpp"

namespace OpenSHC {
namespace Map {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004F2DB0
    // FUNCTION: STRONGHOLDCRUSADER 0x004F2A20
    void Rocks::UpdateRock1x1A() { DAT_LandscapeState.rocks[DAT_CurrentRockID].gfx = 529; }

}
}
