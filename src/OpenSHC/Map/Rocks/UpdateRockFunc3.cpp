#include "../Rocks.func.hpp"

#include "OpenSHC/Globals/DAT_CurrentRockID.hpp"
#include "OpenSHC/Globals/DAT_LandscapeState.hpp"

namespace OpenSHC {
namespace Map {

    // FUNCTION: STRONGHOLDCRUSADER 0x004F2A60
    void Rocks::UpdateRockFunc3() { DAT_LandscapeState.rocks[DAT_CurrentRockID].gfx = 537; }

}
}
