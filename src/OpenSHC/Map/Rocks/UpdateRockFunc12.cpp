#include "../Rocks.func.hpp"

#include "OpenSHC/Globals/DAT_CurrentRockID.hpp"
#include "OpenSHC/Globals/DAT_LandscapeState.hpp"

namespace OpenSHC {
namespace Map {

    // FUNCTION: STRONGHOLDCRUSADER 0x004F2B80
    void Rocks::UpdateRockFunc12() { DAT_LandscapeState.rocks[DAT_CurrentRockID].gfx = 429; }

}
}
