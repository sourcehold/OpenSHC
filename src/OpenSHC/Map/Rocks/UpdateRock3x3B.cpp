#include "../Rocks.func.hpp"

#include "OpenSHC/Globals/DAT_CurrentRockID.hpp"
#include "OpenSHC/Globals/DAT_LandscapeState.hpp"

namespace OpenSHC {
namespace Map {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004F2ED0
    // FUNCTION: STRONGHOLDCRUSADER 0x004F2B40
    void Rocks::UpdateRock3x3B() { DAT_LandscapeState.rocks[DAT_CurrentRockID].gfx = 357; }

}
}
