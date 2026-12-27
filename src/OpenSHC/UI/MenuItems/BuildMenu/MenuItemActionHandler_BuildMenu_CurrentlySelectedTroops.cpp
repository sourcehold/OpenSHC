#include "../BuildMenu.func.hpp"

#include "OpenSHC/Map/Units/UnitsState.func.hpp"
#include "OpenSHC/Map/Units/UnitTypeInt.hpp"

#include "OpenSHC/Globals/DAT_RenderingDefinedData2.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuItems {
        using OpenSHC::Map::Units::UnitTypeInt;

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00439600
        // FUNCTION: STRONGHOLDCRUSADER 0x004393C0
        void BuildMenu::MenuItemActionHandler_BuildMenu_CurrentlySelectedTroops(int slotID)
        {
            DAT_UnitsState.unitControlMode = 1;
            // 20 selection slots: slotID 0-19 keeps only a slot's unit type selected, 20-39 drops it
            if (slotID < 20) {
                UnitTypeInt const unitType
                    = DAT_RenderingDefinedData2.SelectionSlotUnitTypes[DAT_UnitsState.selectionSlots[slotID]];
                DAT_UnitsState.queueClickNavigateMenuOrEscape(unitType);
                DAT_UnitsState.filterUnitSelectionForUnitType(unitType);
                DAT_UnitsState.recountUnitsInSelection();
                return;
            }
            UnitTypeInt const unitType
                = DAT_RenderingDefinedData2.SelectionSlotUnitTypes[DAT_UnitsState.selectionSlots[slotID - 20]];
            DAT_UnitsState.queueUnitTypeCommand(unitType);
            DAT_UnitsState.filterUnitSelectionExcludeUnitType(unitType);
            DAT_UnitsState.recountUnitsInSelection();
        }

    }
}
}
