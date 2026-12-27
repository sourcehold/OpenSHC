#include "../Units.func.hpp"

#include "OpenSHC/Map/Units/States/UnitState.hpp"
#include "OpenSHC/Map/Units/UnitLogicState.hpp"

#include "OpenSHC/Globals/DAT_CurrentUnitSlotID.hpp"
#include "OpenSHC/Globals/DAT_UnitHasBecomeIdle.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"

namespace OpenSHC {
namespace Map {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00530EB0
    // FUNCTION: STRONGHOLDCRUSADER 0x00530A90
    void Units::UpdateBurningAnimalSmall()
    {
        DAT_UnitsState.units[DAT_CurrentUnitSlotID].stateBasedSpeed = 0;
        DAT_UnitsState.units[DAT_CurrentUnitSlotID].owner = 0;
        DAT_UnitsState.units[DAT_CurrentUnitSlotID].calculatedOwnerPlayerIndex = 0;
        DAT_UnitsState.units[DAT_CurrentUnitSlotID].dying = 1;
        DAT_UnitsState.units[DAT_CurrentUnitSlotID].isSelected = 0;
        DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSpeed = 3;
        DAT_UnitsState.units[DAT_CurrentUnitSlotID].disappearFadeAlphaCountdown = 8;
        if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.burningAnimalSmall
            == OpenSHC::Map::Units::States::USBL_STARTING_TO_BURN) {
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber = 1;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.burningAnimalSmall
                = OpenSHC::Map::Units::States::USBL_BURNING;
            return;
        }
        DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 0;
        int const animationCycle = DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber;
        if (animationCycle >= 17) {
            DAT_UnitHasBecomeIdle = 1;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].logicalState = OpenSHC::Map::Units::ULS_REMOVE;
            return;
        }
        bool const unitHadBecomeIdle = DAT_UnitHasBecomeIdle != 0;
        DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber = animationCycle + 1;
        if (unitHadBecomeIdle) {
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].logicalState = OpenSHC::Map::Units::ULS_REMOVE;
        }
    }

}
}
