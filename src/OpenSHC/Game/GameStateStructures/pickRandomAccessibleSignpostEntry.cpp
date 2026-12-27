#include "../GameStateStructures.func.hpp"

#include "OpenSHC/Game/GameStateStructuresConstants.hpp"
#include "OpenSHC/Map/Buildings/BuildingType.hpp"

#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_PathFindingState.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/SEC_RNG.hpp"

namespace OpenSHC {
namespace Game {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00456D00
    // FUNCTION: STRONGHOLDCRUSADER 0x00456AD0
    int GameStateStructures::pickRandomAccessibleSignpostEntry()
    {
        int signpostCount = 0;
        int accessibleCount = 0;
        for (int slot = 0; slot < 8; ++slot) {
            if (this->mapAndTime.signpostIDs[slot] > 0
                && DAT_BuildingsState.buildings[this->mapAndTime.signpostIDs[slot]].buildingType
                    == Map::Buildings::BT_SIGNPOST) {
                ++signpostCount;
                if (DAT_PathFindingState.zoneSizesArray[(
                        short)DAT_TileMapState.PathConnectionLayer[this->mapAndTime.signpostEntryData[slot].tile]]
                    > SPR_REACHABLE_ZONE_SIZE_ABOVE) {
                    ++accessibleCount;
                }
            }
        }
        if (signpostCount <= 1) {
            return 0;
        }
        if (signpostCount == accessibleCount) {
            return SEC_RNG.currentNumber1 % signpostCount;
        }
        if (accessibleCount <= 0) {
            return 0;
        }
        int const randomIndex = SEC_RNG.currentNumber1 % accessibleCount;
        int accessibleIndex = 0;
        for (int slot = 0; slot < 8; ++slot) {
            if (this->mapAndTime.signpostIDs[slot] > 0
                && DAT_BuildingsState.buildings[this->mapAndTime.signpostIDs[slot]].buildingType
                    == Map::Buildings::BT_SIGNPOST
                && DAT_PathFindingState.zoneSizesArray[(
                       short)DAT_TileMapState.PathConnectionLayer[this->mapAndTime.signpostEntryData[slot].tile]]
                    > SPR_REACHABLE_ZONE_SIZE_ABOVE) {
                if (accessibleIndex++ == randomIndex) {
                    return slot;
                }
            }
        }
        return 0;
    }

}
}
