#include "../GameStateStructures.func.hpp"

#include "OpenSHC/Map/Buildings/BuildingsState.func.hpp"
#include "OpenSHC/Game/Player/Enums/BuildingEntryInfoEnum.hpp"
#include "OpenSHC/Map/Buildings/BuildingType.hpp"

#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"

namespace OpenSHC {
namespace Game {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00458820
    // FUNCTION: STRONGHOLDCRUSADER 0x004585F0
    int GameStateStructures::moveUnitAroundCampfire(int unitID, int availablePeasants)
    {
        int const playerID = DAT_UnitsState.units[unitID].owner;
        int const campfireID = this->playerDataArray[playerID].buildingEntryInfos[Player::Enums::BEIE_CAMPGROUND].id;
        if (campfireID > 0) {
            if (DAT_BuildingsState.buildings[campfireID].owner == playerID
                && DAT_BuildingsState.buildings[campfireID].buildingType == Map::Buildings::BT_CAMPGROUND) {
                DAT_UnitsState.units[unitID].workplaceBuildingUID = DAT_BuildingsState.buildings[campfireID].uid;
                DAT_UnitsState.units[unitID].workplaceBuildingID_1 = campfireID;
                DAT_BuildingsState.determinePeasantSitPosition(campfireID, availablePeasants - 1);
                DAT_UnitsState.units[unitID].targetX_2 = DAT_BuildingsState.campfireSpotX;
                DAT_UnitsState.units[unitID].targetY_2 = DAT_BuildingsState.campfireSpotY;
                DAT_UnitsState.units[unitID].campfireFacingDirection = DAT_BuildingsState.campfireSpotOrientation;
                if (DAT_UnitsState.units[unitID].x == DAT_UnitsState.units[unitID].targetX_2
                    && DAT_UnitsState.units[unitID].y == DAT_UnitsState.units[unitID].targetY_2) {
                    return 0;
                }
                return 1;
            }
        }
        return -1;
    }

}
}
