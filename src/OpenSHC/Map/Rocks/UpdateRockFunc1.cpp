#include "../Rocks.func.hpp"

#include "OpenSHC/Globals/DAT_CurrentRockID.hpp"
#include "OpenSHC/Globals/DAT_LandscapeState.hpp"

namespace OpenSHC {
namespace Map {

    // FUNCTION: STRONGHOLDCRUSADER 0x004F2A20
    void Rocks::UpdateRockFunc1() { DAT_LandscapeState.rocks[DAT_CurrentRockID].gfx = 529; }

}
}
