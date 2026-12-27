#include "../UnitsState.func.hpp"

#include "OpenSHC/Game/GameStateStructures.func.hpp"
#include "OpenSHC/Map/Buildings/BuildingsState.func.hpp"
#include "OpenSHC/Game/GameMode2.hpp"
#include "OpenSHC/Map/Units/States/UnitState.hpp"
#include "OpenSHC/Map/Units/UnitLogicState.hpp"
#include "OpenSHC/Map/Units/UnitType.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        using OpenSHC::Map::Units::UnitType;

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0052F1E0
        // FUNCTION: STRONGHOLDCRUSADER 0x0052EDC0
        void UnitsState::disbandUnit(int unitID)
        {
            if (this->units[unitID].unitType == OpenSHC::Map::Units::UT_E_KNIGHT
                && this->units[unitID].supplyBuildingID != 0) {
                if (this->units[unitID].supplyBuildingUID
                    == DAT_BuildingsState.buildings[this->units[unitID].supplyBuildingID].uid) {
                    DAT_BuildingsState.removeTetheredUnitFromBuilding(this->units[unitID].supplyBuildingID, unitID);
                }
            }
            if (DAT_GameCore.gameMode_2 == OpenSHC::Game::GM_SIEGE_THAT) {
                UnitTypeShort _unitType = this->units[unitID].unitType;
                this->units[unitID].logicalState = OpenSHC::Map::Units::ULS_REMOVE;
                // MSVC gives the refund the stack slot of unitID, which is dead by then
                int refund;
                DAT_BuildingsState.getPriceForDisbandedUnitType((UnitType)(short)_unitType, &refund);
                DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID].startResources[15] += refund;
                return;
            }
            if (DAT_GameState.playerHasACampground(this->units[unitID].owner)) {
                this->units[unitID].disappearFadeAlphaCountdown = 0;
                this->units[unitID].stateAfterTypeChange.generic = 0;
                this->units[unitID].cachedState.generic = OpenSHC::Map::Units::States::US_DETERMINE_NEXT_STATE;
                this->units[unitID].unitTypeToChangeInto = OpenSHC::Map::Units::UT_PEASANT;
                this->units[unitID].state.generic = OpenSHC::Map::Units::States::US_FADE_IN_OR_OUT;
                this->units[unitID].engineerManningSiegeStateRef_checkType = 1;
                this->units[unitID].isDisappearingUnk = 1;
                return;
            }
            this->units[unitID].disappearFadeAlphaCountdown = 0;
            this->units[unitID].updateTickTracker = 0;
            this->units[unitID].state.generic = OpenSHC::Map::Units::States::US_DISAPPEAR;
            this->units[unitID].skipLossStatistic = 1;
        }

    }
}
}
