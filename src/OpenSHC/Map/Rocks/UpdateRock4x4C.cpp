#include "../Rocks.func.hpp"

#include "OpenSHC/Globals/DAT_CurrentRockID.hpp"
#include "OpenSHC/Globals/DAT_LandscapeState.hpp"

namespace OpenSHC {
namespace Map {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004F2F70
    // FUNCTION: STRONGHOLDCRUSADER 0x004F2BE0
    void Rocks::UpdateRock4x4C() { DAT_LandscapeState.rocks[DAT_CurrentRockID].gfx = 193; }

}
}
