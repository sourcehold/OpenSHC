#include "../LandscapeState.func.hpp"

#include "OpenSHC/Globals/DAT_CurrentRockID.hpp"
#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_OrganismDefinedData.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"

namespace OpenSHC {
namespace Map {

    // FUNCTION: STRONGHOLDCRUSADER 0x004F2140
    int LandscapeState::createRock(undefined4 x, undefined4 y, int rockType, undefined4 size, undefined4 orientation)
    {
        // find a free rock slot
        int rockID;
        for (rockID = 1; rockID < countof(this->rocks); rockID++) {
            if (this->rocks[rockID].one == 0) {
                break;
            }
            if (rockID >= countof(this->rocks) - 1) {
                return 0;
            }
        }
        this->rocks[rockID].uid = DAT_GameCore::instance.uniqueGameObjectTracker;
        DAT_GameCore::instance.uniqueGameObjectTracker++;
        this->rocks[rockID].size = (short)size;
        this->rocks[rockID].y = (ushort)y;
        this->rocks[rockID].one = 1;
        this->rocks[rockID].type = (short)rockType;
        this->rocks[rockID].x = (ushort)x;
        this->rocks[rockID].tile
            = (int)(short)(ushort)x + DAT_ViewportRenderState::instance.translationMatrix[(short)(ushort)y].addXgetTile;
        this->rocks[rockID].orientation = (short)orientation;
        this->rocks[rockID].unknownGMID = (short)DAT_OrganismDefinedData::instance.Rock_field0xe[rockType];
        DAT_CurrentRockID::instance = rockID;
        (*DAT_OrganismDefinedData::instance.RockTypeFunctions[this->rocks[rockID].type])();
        return rockID;
    }

} // namespace Map
} // namespace OpenSHC
