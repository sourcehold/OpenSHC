#include "../LandscapeState.func.hpp"

#include "OpenSHC/Globals/DAT_CurrentRockID.hpp"
#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_OrganismDefinedData.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"

namespace OpenSHC {
namespace Map {

    // FUNCTION: STRONGHOLDCRUSADER 0x004F2140
    int LandscapeState::createRock(int x, int y, RockType rockType, int size, int orientation)
    {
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
        this->rocks[rockID].size = size;
        this->rocks[rockID].y = y;
        this->rocks[rockID].one = 1;
        this->rocks[rockID].type = rockType;
        this->rocks[rockID].x = x;
        this->rocks[rockID].tile = this->rocks[rockID].x
            + DAT_ViewportRenderState::instance.translationMatrix[this->rocks[rockID].y].addXgetTile;
        this->rocks[rockID].orientation = orientation;
        this->rocks[rockID].unknownGMID = DAT_OrganismDefinedData::instance.Rock_field0xe[rockType];
        DAT_CurrentRockID::instance = rockID;
        DAT_OrganismDefinedData::instance.RockTypeFunctions[this->rocks[rockID].type]();
        return rockID;
    }

} // namespace Map
} // namespace OpenSHC
