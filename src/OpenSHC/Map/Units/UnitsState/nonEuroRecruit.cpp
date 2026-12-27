#include "../UnitsState.func.hpp"

#include "OpenSHC/Map/Units/TribesState.func.hpp"
#include "OpenSHC/Game/Resources/ResourceType.hpp"
#include "OpenSHC/Map/Units/States/UnitState.hpp"
#include "OpenSHC/Map/Units/UnitLogicState.hpp"
#include "OpenSHC/Map/Units/UnitType.hpp"
#include "OpenSHC/Map/Units/UnitsStateConstants.hpp"

#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_TribesState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        using OpenSHC::Map::Units::UnitType;

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0052F030
        // FUNCTION: STRONGHOLDCRUSADER 0x0052EC10
        int UnitsState::nonEuroRecruit(
            UnitType unitType, int recruitmentBuildingID, int playerID, int onlyCheckAvailability)
        {
            this->euroUnitAcquisitionFailReason = 0;
            int _unitCost;
            if (unitType == OpenSHC::Map::Units::UT_E_ENGINEER) {
                _unitCost = RCGC_ENGINEER;
            } else if (unitType == OpenSHC::Map::Units::UT_TUNNELER) {
                _unitCost = RCGC_TUNNELER;
            } else if (unitType == OpenSHC::Map::Units::UT_E_LADDER) {
                _unitCost = RCGC_LADDERMAN;
            } else if (unitType == OpenSHC::Map::Units::UT_E_MONK) {
                _unitCost = RCGC_MONK;
            } else if (unitType == OpenSHC::Map::Units::UT_A_ARCHER) {
                _unitCost = RCGC_ARABIAN_ARCHER;
            } else if (unitType == OpenSHC::Map::Units::UT_A_SLAVE) {
                _unitCost = RCGC_SLAVE;
            } else if (unitType == OpenSHC::Map::Units::UT_A_SLINGER) {
                _unitCost = RCGC_SLINGER;
            } else if (unitType == OpenSHC::Map::Units::UT_A_ASSASSIN) {
                _unitCost = RCGC_ASSASSIN;
            } else if (unitType == OpenSHC::Map::Units::UT_A_HARCHER) {
                _unitCost = RCGC_HORSE_ARCHER;
            } else if (unitType == OpenSHC::Map::Units::UT_A_SWORDSMAN) {
                _unitCost = RCGC_ARABIAN_SWORDSMAN;
            } else if (unitType == OpenSHC::Map::Units::UT_A_FIRETHROWER) {
                _unitCost = RCGC_FIRE_THROWER;
            } else {
                return 0;
            }
            /* Check if player has enough gold, then convert peasant to new unit */
            if (DAT_GameState.playerDataArray[playerID].currentResources[Game::Resources::RT_GOLD] < _unitCost) {
                this->euroUnitAcquisitionFailReason = 1;
                return 0;
            }
            for (int unitID = 1; unitID < this->maxUnitCount; ++unitID) {
                if (this->units[unitID].unitType != OpenSHC::Map::Units::UT_PEASANT) {
                    continue;
                }
                if (this->units[unitID].owner != playerID) {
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
                if (onlyCheckAvailability != 0) {
                    return 1;
                }
                this->units[unitID].unitTypeToChangeInto = unitType;
                this->units[unitID].stateAfterTypeChange.generic = 0;
                this->units[unitID].state.generic = OpenSHC::Map::Units::States::US_FADE_IN_OR_OUT;
                this->units[unitID].disappearFadeAlphaCountdown = 0;
                this->units[unitID].engineerManningSiegeStateRef_checkType = 1;
                this->units[unitID].cachedState.generic = OpenSHC::Map::Units::States::US_DETERMINE_NEXT_STATE;
                this->units[unitID].isDisappearingUnk = 1;
                this->units[unitID].workplaceBuildingID_1 = recruitmentBuildingID;
                this->units[unitID].resourceToDeposit = 0;
                DAT_GameState.playerDataArray[playerID].currentResources[OpenSHC::Game::Resources::RT_GOLD]
                    -= _unitCost;
                DAT_GameSynchronyState.finalResults.finalTroopsProduced[playerID] += 1;
                DAT_TribesState.aiAssignNewUnitToTribe(playerID, unitType, unitID);
                return unitID;
            }
            this->euroUnitAcquisitionFailReason = 3;
            return 0;
        }

    }
}
}
