#include "../BuildingAndStatusPanel.func.hpp"

#include "OpenSHC/Text/TextManager.func.hpp"
#include "OpenSHC/UI/BuildingMenus.func.hpp"
#include "OpenSHC/UI/Drawing.func.hpp"
#include "OpenSHC/DE/SHCDE/eTextSections.hpp"
#include "OpenSHC/Map/Buildings/BuildingTypeShort.hpp"
#include "OpenSHC/Map/Units/States/UnitState.hpp"
#include "OpenSHC/Map/Units/UnitType.hpp"
#include "OpenSHC/Text/TextAlignment.hpp"
#include "OpenSHC/UI/Enums/BuildingsAndStatusMenuTabType.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_ButtonX.hpp"
#include "OpenSHC/Globals/DAT_ButtonY.hpp"
#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_TextManagerObject.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuItems {

        using OpenSHC::DE::SHCDE::eTextSections;
        using OpenSHC::Map::Buildings::BuildingTypeShort;
        using OpenSHC::Map::Units::UnitType;
        using OpenSHC::Map::Units::States::UnitState;
        using OpenSHC::Text::TextAlignment;
        using OpenSHC::UI::Enums::BuildingsAndStatusMenuTabType;
        using OpenSHC::WindowsHelper::Enums::BOOLEnum;

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004478E0
        // FUNCTION: STRONGHOLDCRUSADER 0x004476B0
        void BuildingAndStatusPanel::MenuItemRenderFunction_BuildingAndStatusMenu_BuildingWorkStatus(int param_1)
        {
            if (DAT_GameCore.activeMenuTab.tabType == OpenSHC::UI::Enums::BASMTT_PEASANT) {
                return;
            }
            // The same two statements in three arms of arbitrary tests (merged again by MSVC after register
            // allocation, tests included): `employees` then has three definitions when the colouring key is
            // computed (24 against 18 for `needed`) and takes eax before `needed`, as in the original. The two
            // tests must be memory compares of different fields (a value tested twice stays loaded in a register),
            // and fields of the selected building so that its offset is computed once, before the arms.
            short employees;
            BOOLEnum noPeasantWalking;
            if (DAT_BuildingsState.buildings[DAT_BuildingsState.menuSelectedBuildingID].spriteID > 7) {
                employees
                    = DAT_BuildingsState.buildings[DAT_BuildingsState.menuSelectedBuildingID].currentEmployeeCount;
                noPeasantWalking = TRUE;
            } else if (DAT_BuildingsState.buildings[DAT_BuildingsState.menuSelectedBuildingID].renderColorPlayerID
                > 6) {
                employees
                    = DAT_BuildingsState.buildings[DAT_BuildingsState.menuSelectedBuildingID].currentEmployeeCount;
                noPeasantWalking = TRUE;
            } else {
                employees
                    = DAT_BuildingsState.buildings[DAT_BuildingsState.menuSelectedBuildingID].currentEmployeeCount;
                noPeasantWalking = TRUE;
            }
            if (employees == 0
                && DAT_BuildingsState.buildings[DAT_BuildingsState.menuSelectedBuildingID].currentlyNeededEmployeeCount
                    == 0) {
                return;
            }
            if (DAT_BuildingsState.buildings[DAT_BuildingsState.menuSelectedBuildingID].buildingTypeBasedEmployeeCount
                <= 0) {
                return;
            }
            if (DAT_BuildingsState.buildings[DAT_BuildingsState.menuSelectedBuildingID].buildingType >= 40
                && DAT_BuildingsState.buildings[DAT_BuildingsState.menuSelectedBuildingID].buildingType <= 44) {
                return;
            }
            if (DAT_BuildingsState.buildings[DAT_BuildingsState.menuSelectedBuildingID].buildingType >= 36
                && DAT_BuildingsState.buildings[DAT_BuildingsState.menuSelectedBuildingID].buildingType <= 38) {
                return;
            }
            if (DAT_BuildingsState.buildings[DAT_BuildingsState.menuSelectedBuildingID].hasAccessToKeep == 0) {
                // "No access to keep"
                DAT_TextManagerObject.renderTextFromTextGroupNoBlend(OpenSHC::DE::SHCDE::TEXT_IN_GENERAL_BUILDINGS, 9,
                    DAT_ButtonX + 150, DAT_ButtonY, OpenSHC::Text::TTA_LEFT, 0, 18, FALSE);
                return;
            }
            if (DAT_BuildingsState.buildings[DAT_BuildingsState.menuSelectedBuildingID].sleeping) {
                // "Turned off"
                DAT_TextManagerObject.renderTextFromTextGroupNoBlend(OpenSHC::DE::SHCDE::TEXT_IN_GENERAL_BUILDINGS, 7,
                    DAT_ButtonX + 150, DAT_ButtonY, OpenSHC::Text::TTA_LEFT, 0, 18, FALSE);
                return;
            }
            short needed
                = DAT_BuildingsState.buildings[DAT_BuildingsState.menuSelectedBuildingID].currentlyNeededEmployeeCount;
            if (needed != 0) {
                if (employees == 0) {
                    DAT_TextManagerObject.renderTextFromTextGroupNoBlend(OpenSHC::DE::SHCDE::TEXT_IN_GENERAL_BUILDINGS,
                        3, DAT_ButtonX + 150, DAT_ButtonY, OpenSHC::Text::TTA_LEFT, 0, 18, FALSE);
                    return;
                }
                DAT_TextManagerObject.renderTextFromTextGroupNoBlend(OpenSHC::DE::SHCDE::TEXT_IN_GENERAL_BUILDINGS,
                    needed + 4, DAT_ButtonX + 150, DAT_ButtonY, OpenSHC::Text::TTA_LEFT, 0, 18, FALSE);
                return;
            }
            int unit;
            for (int i = 0; i < employees; i++) {
                unit = DAT_BuildingsState.buildings[DAT_BuildingsState.menuSelectedBuildingID].workerID[i];
                if (DAT_UnitsState.units[unit].unitType == OpenSHC::Map::Units::UT_PEASANT) {
                    noPeasantWalking = FALSE;
                }
            }
            // The switch is the then-arm and the "peasant" text is the last statement of the function, with no
            // `return`: its block then has no fall-through predecessor (every case returns), MSVC moves it behind
            // the test above, and the function's exit block goes with it. All bare `return`s jump there, as in
            // the original (the two in the mill case backwards).
            if (noPeasantWalking) {
                switch (DAT_BuildingsState.buildings[DAT_BuildingsState.menuSelectedBuildingID].buildingType) {
                case OpenSHC::Map::Buildings::BT_MILL: {
                    int status = 100;
                    for (int i = 0; i < employees; i++) {
                        switch (DAT_UnitsState
                                .units[DAT_BuildingsState.buildings[DAT_BuildingsState.menuSelectedBuildingID]
                                        .workerID[i]]
                                .state.miller) {
                        case OpenSHC::Map::Units::States::USM_MILLING_FLOUR:
                            status = 0;
                            break;
                        case OpenSHC::Map::Units::States::USM_TAKING_GOODS_TO_STORE:
                            if (status > 1) {
                                status = 1;
                            }
                            break;
                        case OpenSHC::Map::Units::States::USM_RETURNING_WITH_WHEAT:
                            if (status > 2) {
                                status = 2;
                            }
                            break;
                        case OpenSHC::Map::Units::States::USM_GOING_TO_GET_WHEAT:
                            if (status > 3) {
                                status = 3;
                            }
                            break;
                        case OpenSHC::Map::Units::States::US_DETERMINE_NEXT_STATE:
                        case OpenSHC::Map::Units::States::USM_GOING_TO_WORKPLACE:
                        case OpenSHC::Map::Units::States::USM_WAITING_FOR_FREE_MILL:
                        case OpenSHC::Map::Units::States::USM_AWAITING_STORE_SPACE:
                            if (status > 4) {
                                status = 4;
                            }
                            break;
                        case OpenSHC::Map::Units::States::USM_WAITING_FOR_WHEAT:
                            if (status > 5) {
                                status = 5;
                            }
                            break;
                        }
                    }
                    if (status < 100) {
                        DAT_TextManagerObject.renderTextFromTextGroupNoBlend(OpenSHC::DE::SHCDE::TEXT_IN_MILL,
                            status + 3, DAT_ButtonX + 150, DAT_ButtonY, OpenSHC::Text::TTA_LEFT, 0, 18, FALSE);
                    }
                    return;
                }
                case OpenSHC::Map::Buildings::BT_QUARRY:
                    // "Currently Functioning"
                    DAT_TextManagerObject.renderTextFromTextGroupNoBlend(OpenSHC::DE::SHCDE::TEXT_IN_GENERAL_BUILDINGS,
                        2, DAT_ButtonX + 150, DAT_ButtonY, OpenSHC::Text::TTA_LEFT, 0, 18, FALSE);
                    return;
                case OpenSHC::Map::Buildings::BT_FLETCHER:
                case OpenSHC::Map::Buildings::BT_BLACKSMITH:
                case OpenSHC::Map::Buildings::BT_POLETURNER:
                    // "Worker:"
                    DAT_TextManagerObject.renderTextFromTextGroupNoBlend(OpenSHC::DE::SHCDE::TEXT_IN_GENERAL_BUILDINGS,
                        10, DAT_ButtonX + 150, DAT_ButtonY - 10, OpenSHC::Text::TTA_LEFT, 0, 18, FALSE);
                    OpenSHC::UI::BuildingMenus::RenderUnitCurrentActionText(unit, DAT_ButtonX + 150, DAT_ButtonY + 10);
                    return;
                case OpenSHC::Map::Buildings::BT_IRONMINE:
                    unit = DAT_BuildingsState.buildings[DAT_BuildingsState.menuSelectedBuildingID].workerID[1];
                default:
                    // "Worker:"
                    DAT_TextManagerObject.renderTextFromTextGroupNoBlend(OpenSHC::DE::SHCDE::TEXT_IN_GENERAL_BUILDINGS,
                        10, DAT_ButtonX + 150, DAT_ButtonY - 20, OpenSHC::Text::TTA_LEFT, 0, 18, FALSE);
                    OpenSHC::UI::BuildingMenus::RenderUnitCurrentActionText(unit, DAT_ButtonX + 150, DAT_ButtonY);
                    return;
                }
            }
            // "Peasant on his way"
            DAT_TextManagerObject.renderTextFromTextGroupNoBlend(OpenSHC::DE::SHCDE::TEXT_IN_GENERAL_BUILDINGS, 4,
                DAT_ButtonX + 150, DAT_ButtonY, OpenSHC::Text::TTA_LEFT, 0, 18, FALSE);
        }

    }
}
}
