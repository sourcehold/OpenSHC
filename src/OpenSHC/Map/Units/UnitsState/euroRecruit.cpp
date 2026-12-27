#include "../UnitsState.func.hpp"

#include "OpenSHC/Game/GameStateStructures.func.hpp"
#include "OpenSHC/Map/Buildings/BuildingsState.func.hpp"
#include "OpenSHC/Map/Units/TribesState.func.hpp"
#include "OpenSHC/Game/GameMode.hpp"
#include "OpenSHC/Game/Resources/ResourceType.hpp"
#include "OpenSHC/Map/Units/EuroUnitResourceCostSlot.hpp"
#include "OpenSHC/Map/Units/States/UnitState.hpp"
#include "OpenSHC/Map/Units/UnitLogicState.hpp"
#include "OpenSHC/Map/Units/UnitType.hpp"

#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_TribesState.hpp"
#include "OpenSHC/Globals/DAT_TroopDefinedData.hpp"
#include "OpenSHC/Globals/DAT_UnitPropertiesDefinedData.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        using OpenSHC::Game::Resources::ResourceType;

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0052ED80
        // FUNCTION: STRONGHOLDCRUSADER 0x0052E960
        int UnitsState::euroRecruit(int unitType, undefined4 playersBarracksID, int playerID, int onlyCheckAvailability)
        {
            this->euroUnitAcquisitionFailReason = 0;
            int const troopIndex = unitType - UT_E_ARCHER;
            int _unitCost = DAT_TroopDefinedData.BarracksUnitCost[troopIndex];
            /* bug: a unitType below UT_E_ARCHER reads in front of the table, unitType 0 requires wood */
            int _weaponResource = DAT_UnitPropertiesDefinedData.EuroUnitResourceCosts[troopIndex][EURCS_WEAPON];
            int _armourResource = DAT_UnitPropertiesDefinedData.EuroUnitResourceCosts[troopIndex][EURCS_ARMOUR];
            /* fixme: always 0 strange */
            int _unknownResource = DAT_UnitPropertiesDefinedData.EuroUnitResourceCosts[troopIndex][EURCS_UNUSED];
            int _horseResource = DAT_UnitPropertiesDefinedData.EuroUnitResourceCosts[troopIndex][EURCS_HORSE];
            if (DAT_GameSynchronyState.currentGameMode != OpenSHC::Game::GM_SOLITARY
                && DAT_GameSynchronyState.skirmishTroopsCostGold == 0) {
                _unitCost = 0;
            }
            if (DAT_GameState.playerDataArray[playerID].currentResources[OpenSHC::Game::Resources::RT_GOLD]
                < _unitCost) {
                this->euroUnitAcquisitionFailReason = 1;
                /* if we do not have the gold resources */
                return 0;
            }
            if (DAT_GameState.playerDataArray[playerID].currentResources[_weaponResource] <= 0 && _weaponResource > 0) {
                this->euroUnitAcquisitionFailReason = 2;
                this->euroUnitRequiredResource = _weaponResource;
                /* we don't own the weapon required */
                return 0;
            }
            if (DAT_GameState.playerDataArray[playerID].currentResources[_armourResource] <= 0 && _armourResource > 0) {
                this->euroUnitAcquisitionFailReason = 2;
                this->euroUnitRequiredResource = _armourResource;
                /* if we do not own the required armor */
                return 0;
            }
            if (DAT_GameState.playerDataArray[playerID].currentResources[_unknownResource] <= 0
                && _unknownResource > 0) {
                this->euroUnitAcquisitionFailReason = 2;
                this->euroUnitRequiredResource = _unknownResource;
                return 0;
            }
            if (_horseResource == -1) {
                DAT_GameState.recountStablesAndHorses();
                if (DAT_GameState.playerDataArray[playerID].availableHorses <= 0) {
                    this->euroUnitAcquisitionFailReason = 4;
                    return 0;
                }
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
                if (this->units[unitID].state.generic == OpenSHC::Map::Units::States::US_DETERMINE_NEXT_STATE
                    && this->units[unitID].isDisappearingUnk != 0) {
                    continue;
                }
                if (onlyCheckAvailability != 0) {
                    return 1;
                }
                this->units[unitID].unitTypeToChangeInto = unitType;
                this->units[unitID].engineerManningSiegeStateRef_checkType = 1;
                this->units[unitID].isDisappearingUnk = 1;
                this->units[unitID].stateAfterTypeChange.generic = 0;
                this->units[unitID].state.generic = OpenSHC::Map::Units::States::US_FADE_IN_OR_OUT;
                this->units[unitID].disappearFadeAlphaCountdown = 0;
                this->units[unitID].cachedState.generic = OpenSHC::Map::Units::States::US_DETERMINE_NEXT_STATE;
                DAT_GameState.playerDataArray[playerID].currentResources[OpenSHC::Game::Resources::RT_GOLD]
                    -= _unitCost;
                DAT_BuildingsState.processResourceLoss(playerID, (ResourceType)_weaponResource, 1, 0);
                DAT_BuildingsState.processResourceLoss(playerID, (ResourceType)_armourResource, 1, 0);
                DAT_BuildingsState.processResourceLoss(playerID, (ResourceType)_unknownResource, 1, 0);
                if (_horseResource == -1) {
                    int _stableBuildingID = DAT_GameState.takeHorseFromStableForUnit(playerID, unitID);
                    this->units[unitID].supplyBuildingID = _stableBuildingID;
                    this->units[unitID].supplyBuildingUID = DAT_BuildingsState.buildings[_stableBuildingID].uid;
                }
                DAT_GameSynchronyState.finalResults.finalTroopsProduced[playerID] += 1;
                DAT_TribesState.aiAssignNewUnitToTribe(playerID, unitType, unitID);
                return unitID;
            }
            this->euroUnitAcquisitionFailReason = 3;
            /* units not allowed? over max amount units? */
            return 0;
        }

    }
}
}
