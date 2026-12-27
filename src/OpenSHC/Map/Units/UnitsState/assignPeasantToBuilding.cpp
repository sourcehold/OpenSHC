#include "../UnitsState.func.hpp"

#include "OpenSHC/Map/Buildings/BuildingsState.func.hpp"
#include "OpenSHC/Map/Units/States/UnitState.hpp"
#include "OpenSHC/Map/Units/UnitLogicState.hpp"
#include "OpenSHC/Map/Units/UnitType.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/DAT_BuildingsState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        using OpenSHC::Map::Units::UnitType;

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0052EC50
        // FUNCTION: STRONGHOLDCRUSADER 0x0052E830
        int UnitsState::assignPeasantToBuilding(UnitType unitType, int buildingID, int playerID, int workerIndex)
        {
            /* Finds a valid peasant, changes them into specified workertype and assignes
               them to building */
            for (int unitID = 1; unitID < this->maxUnitCount; ++unitID) {
                if (this->units[unitID].owner != playerID) {
                    continue;
                }
                if (this->units[unitID].unitType != OpenSHC::Map::Units::UT_PEASANT) {
                    continue;
                }
                if (this->units[unitID].dying) {
                    continue;
                }
                if (this->units[unitID].logicalState != OpenSHC::Map::Units::ULS_NORMAL) {
                    continue;
                }
                if (this->units[unitID].state.peasant == OpenSHC::Map::Units::States::USP_WALKING_TO_CAMPFIRE) {
                    continue;
                }
                if (this->units[unitID].state.peasant == OpenSHC::Map::Units::States::USP_SWEARING_LOYALTY) {
                    continue;
                }
                if (this->units[unitID].state.generic == OpenSHC::Map::Units::States::US_FADE_IN_OR_OUT) {
                    continue;
                }
                if (this->units[unitID].state.generic == OpenSHC::Map::Units::States::US_MELEE_ATTACK) {
                    continue;
                }
                DAT_BuildingsState.determineBuildingEntranceFromKeepArea(buildingID, workerIndex + 1, FALSE);
                this->units[unitID].workplaceBuildingID_1 = buildingID;
                this->units[unitID].workplaceBuildingUID = DAT_BuildingsState.buildings[buildingID].uid;
                this->units[unitID].targetX_2 = DAT_BuildingsState.buildings[buildingID].buildingEntryX;
                this->units[unitID].targetY_2 = DAT_BuildingsState.buildings[buildingID].buildingEntryY;
                this->units[unitID].unitTypeToChangeInto = unitType;
                this->units[unitID].stateAfterTypeChange.generic = OpenSHC::Map::Units::States::US_DETERMINE_NEXT_STATE;
                DAT_BuildingsState.determineBuildingEntranceFromKeepArea(buildingID, 1, FALSE);
                this->units[unitID].state.generic = OpenSHC::Map::Units::States::US_FADE_IN_OR_OUT;
                this->units[unitID].disappearFadeAlphaCountdown = 0;
                this->units[unitID].engineerManningSiegeStateRef_checkType = 1;
                this->units[unitID].cachedState.generic = OpenSHC::Map::Units::States::US_DETERMINE_NEXT_STATE;
                this->units[unitID].isDisappearingUnk = 1;
                return unitID;
            }
            return 0;
        }

    }
}
}
