#include "../Rocks.func.hpp"

#include "OpenSHC/Globals/DAT_CurrentRockID.hpp"
#include "OpenSHC/Globals/DAT_LandscapeState.hpp"

namespace OpenSHC {
namespace Map {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004F2F90
    // FUNCTION: STRONGHOLDCRUSADER 0x004F2C00
    void Rocks::UpdateRock4x4D() { DAT_LandscapeState.rocks[DAT_CurrentRockID].gfx = 257; }

}
}
