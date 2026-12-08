#include "../BuildingAndStatusMenu.func.hpp"

#include "OpenSHC/Text/TextManager.func.hpp"
#include "OpenSHC/UI/Rendering.func.hpp"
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

        // FUNCTION: STRONGHOLDCRUSADER 0x004476B0
        void BuildingAndStatusMenu::MenuItemRenderFunction_BuildingAndStatusMenu_BuildingWorkStatus(int param_1, ...)
        {
            if (DAT_GameCore::instance.activeMenuTab.tabType == OpenSHC::UI::Enums::BASMTT_PEASANT) {
                return;
            }
            short const employees
                = DAT_BuildingsState::instance.buildings[DAT_BuildingsState::instance.menuSelectedBuildingID]
                      .currentEmployeeCount;
            BOOLEnum noPeasantWalking = TRUE;
            if (employees == 0
                && DAT_BuildingsState::instance.buildings[DAT_BuildingsState::instance.menuSelectedBuildingID]
                        .currentlyNeededEmployeeCount
                    == 0) {
                return;
            }
            if (DAT_BuildingsState::instance.buildings[DAT_BuildingsState::instance.menuSelectedBuildingID]
                    .buildingTypeBasedEmployeeCount
                <= 0) {
                return;
            }
            if (DAT_BuildingsState::instance.buildings[DAT_BuildingsState::instance.menuSelectedBuildingID].buildingType
                    >= 0x28
                && DAT_BuildingsState::instance.buildings[DAT_BuildingsState::instance.menuSelectedBuildingID]
                        .buildingType
                    <= 0x2c) {
                return;
            }
            if (DAT_BuildingsState::instance.buildings[DAT_BuildingsState::instance.menuSelectedBuildingID].buildingType
                    >= 0x24
                && DAT_BuildingsState::instance.buildings[DAT_BuildingsState::instance.menuSelectedBuildingID]
                        .buildingType
                    <= 0x26) {
                return;
            }
            if (DAT_BuildingsState::instance.buildings[DAT_BuildingsState::instance.menuSelectedBuildingID]
                    .hasAccessToKeep
                == 0) {
                // "No access to keep"
                MACRO_CALL_MEMBER(OpenSHC::Text::TextManager_Func::renderText2, DAT_TextManagerObject::ptr)(
                    OpenSHC::DE::SHCDE::TEXT_IN_GENERAL_BUILDINGS, 9, DAT_ButtonX::instance + 0x96,
                    DAT_ButtonY::instance, OpenSHC::Text::TTA_LEFT, 0, 0x12, FALSE);
                return;
            }
            if (DAT_BuildingsState::instance.buildings[DAT_BuildingsState::instance.menuSelectedBuildingID].sleeping) {
                // "Turned off"
                MACRO_CALL_MEMBER(OpenSHC::Text::TextManager_Func::renderText2, DAT_TextManagerObject::ptr)(
                    OpenSHC::DE::SHCDE::TEXT_IN_GENERAL_BUILDINGS, 7, DAT_ButtonX::instance + 0x96,
                    DAT_ButtonY::instance, OpenSHC::Text::TTA_LEFT, 0, 0x12, FALSE);
                return;
            }
            // Structurally closer (kind 0.954 -> 0.977, delta 12 -> 4) but only 84.6% instead of 89.0%: one
            // renderText2 call per arm, as the original has two calls here sharing only the four constant pushes:
            //
            //   if (needed != 0) {
            //       if (employees == 0) {
            //           renderText2(TEXT_IN_GENERAL_BUILDINGS, 3, ButtonX + 0x96, ButtonY, TTA_LEFT, 0, 0x12, FALSE);
            //           return;
            //       }
            //       renderText2(TEXT_IN_GENERAL_BUILDINGS, needed + 4, <the same six arguments>);
            //       return;
            //   }
            //
            // There `needed` gets a higher colouring key than `employees` (18 vs 16, the needed + 4 arm counts four
            // values), is served first and takes eax, so employees/needed swap eax/edx against the original. With
            // equal registers in both arms the ButtonX/ButtonY loads are head-merged as well, which is the remaining
            // structural delta. A second reference to employees in its own block (e.g. a redundant
            // `if (employees == 0) return;` after this block) raises its key to 20 and gives the original's
            // registers and head merge exactly (kind 0.996, only that extra test left), so the original's employees
            // has more weight somewhere than ours.
            short needed = DAT_BuildingsState::instance.buildings[DAT_BuildingsState::instance.menuSelectedBuildingID]
                               .currentlyNeededEmployeeCount;
            if (needed != 0) {
                int textID;
                if (employees == 0) {
                    textID = 3;
                } else {
                    textID = needed + 4;
                }
                MACRO_CALL_MEMBER(OpenSHC::Text::TextManager_Func::renderText2, DAT_TextManagerObject::ptr)(
                    OpenSHC::DE::SHCDE::TEXT_IN_GENERAL_BUILDINGS, textID, DAT_ButtonX::instance + 0x96,
                    DAT_ButtonY::instance, OpenSHC::Text::TTA_LEFT, 0, 0x12, FALSE);
                return;
            }
            int unit;
            for (int i = 0; i < employees; i++) {
                unit = DAT_BuildingsState::instance.buildings[DAT_BuildingsState::instance.menuSelectedBuildingID]
                           .workerID[i];
                if (DAT_UnitsState::instance.units[unit].unitType == OpenSHC::Map::Units::UT_PEASANT) {
                    noPeasantWalking = FALSE;
                }
            }
            if (!noPeasantWalking) {
                // "Peasant on his way"
                MACRO_CALL_MEMBER(OpenSHC::Text::TextManager_Func::renderText2, DAT_TextManagerObject::ptr)(
                    OpenSHC::DE::SHCDE::TEXT_IN_GENERAL_BUILDINGS, 4, DAT_ButtonX::instance + 0x96,
                    DAT_ButtonY::instance, OpenSHC::Text::TTA_LEFT, 0, 0x12, FALSE);
                return;
            }
            switch (DAT_BuildingsState::instance.buildings[DAT_BuildingsState::instance.menuSelectedBuildingID]
                    .buildingType) {
            case OpenSHC::Map::Buildings::BT_MILL: {
                int status = 100;
                for (int i = 0; i < employees; i++) {
                    switch (DAT_UnitsState::instance
                            .units[DAT_BuildingsState::instance
                                    .buildings[DAT_BuildingsState::instance.menuSelectedBuildingID]
                                    .workerID[i]]
                            .state.generic) {
                    case OpenSHC::Map::Units::States::US_AIM_WEAPONUnk:
                        status = 0;
                        break;
                    case OpenSHC::Map::Units::States::US_STAND_UPUnk:
                        if (status > 1) {
                            status = 1;
                        }
                        break;
                    case OpenSHC::Map::Units::States::US_RELOAD_WEAPONUnk:
                        if (status > 2) {
                            status = 2;
                        }
                        break;
                    case ((UnitState)3):
                        if (status > 3) {
                            status = 3;
                        }
                        break;
                    case OpenSHC::Map::Units::States::US_DETERMINE_NEXT_STATEUnk:
                    case ((UnitState)2):
                    case OpenSHC::Map::Units::States::US_FIRE_WEAPONUnk:
                    case OpenSHC::Map::Units::States::US_LOOK_AROUNDUnk:
                        if (status > 4) {
                            status = 4;
                        }
                        break;
                    case OpenSHC::Map::Units::States::US_IDLEUnk:
                        if (status > 5) {
                            status = 5;
                        }
                        break;
                    }
                }
                if (status < 100) {
                    MACRO_CALL_MEMBER(OpenSHC::Text::TextManager_Func::renderText2, DAT_TextManagerObject::ptr)(
                        OpenSHC::DE::SHCDE::TEXT_IN_MILL, status + 3, DAT_ButtonX::instance + 0x96,
                        DAT_ButtonY::instance, OpenSHC::Text::TTA_LEFT, 0, 0x12, FALSE);
                }
                return;
            }
            case OpenSHC::Map::Buildings::BT_QUARRY:
                // "Currently Functioning"
                MACRO_CALL_MEMBER(OpenSHC::Text::TextManager_Func::renderText2, DAT_TextManagerObject::ptr)(
                    OpenSHC::DE::SHCDE::TEXT_IN_GENERAL_BUILDINGS, 2, DAT_ButtonX::instance + 0x96,
                    DAT_ButtonY::instance, OpenSHC::Text::TTA_LEFT, 0, 0x12, FALSE);
                return;
            case OpenSHC::Map::Buildings::BT_FLETCHER:
            case OpenSHC::Map::Buildings::BT_BLACKSMITH:
            case OpenSHC::Map::Buildings::BT_POLETURNER:
                // "Worker:"
                MACRO_CALL_MEMBER(OpenSHC::Text::TextManager_Func::renderText2, DAT_TextManagerObject::ptr)(
                    OpenSHC::DE::SHCDE::TEXT_IN_GENERAL_BUILDINGS, 10, DAT_ButtonX::instance + 0x96,
                    DAT_ButtonY::instance - 10, OpenSHC::Text::TTA_LEFT, 0, 0x12, FALSE);
                MACRO_CALL(OpenSHC::UI::Rendering_Func::RenderPeasantMenu_CurrentActionUnk)(
                    unit, DAT_ButtonX::instance + 0x96, DAT_ButtonY::instance + 10);
                return;
            case OpenSHC::Map::Buildings::BT_IRONMINE:
                unit = DAT_BuildingsState::instance.buildings[DAT_BuildingsState::instance.menuSelectedBuildingID]
                           .workerID[1];
            default:
                // "Worker:"
                MACRO_CALL_MEMBER(OpenSHC::Text::TextManager_Func::renderText2, DAT_TextManagerObject::ptr)(
                    OpenSHC::DE::SHCDE::TEXT_IN_GENERAL_BUILDINGS, 10, DAT_ButtonX::instance + 0x96,
                    DAT_ButtonY::instance - 20, OpenSHC::Text::TTA_LEFT, 0, 0x12, FALSE);
                MACRO_CALL(OpenSHC::UI::Rendering_Func::RenderPeasantMenu_CurrentActionUnk)(
                    unit, DAT_ButtonX::instance + 0x96, DAT_ButtonY::instance);
                return;
            }
        }

    }
}
}
