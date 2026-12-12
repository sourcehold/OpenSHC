#include "../BuildingAndStatusMenu.func.hpp"

#include "OpenSHC/Text/TextManager.func.hpp"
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
        using OpenSHC::Text::TextAlignment;
        using OpenSHC::UI::Enums::BuildingsAndStatusMenuTabType;
        using OpenSHC::WindowsHelper::Enums::BOOLEnum;

        // FUNCTION: STRONGHOLDCRUSADER 0x004476B0
        void BuildingAndStatusMenu::MenuItemRenderFunction_BuildingAndStatusMenu_BuildingWorkStatus(int button, ...)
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
                    >= OpenSHC::Map::Buildings::BT_MANORHOUSE
                && DAT_BuildingsState::instance.buildings[DAT_BuildingsState::instance.menuSelectedBuildingID]
                        .buildingType
                    <= OpenSHC::Map::Buildings::BT_KEEPFIVE) {
                return;
            }
            if (DAT_BuildingsState::instance.buildings[DAT_BuildingsState::instance.menuSelectedBuildingID].buildingType
                    >= OpenSHC::Map::Buildings::BT_CHAPEL
                && DAT_BuildingsState::instance.buildings[DAT_BuildingsState::instance.menuSelectedBuildingID]
                        .buildingType
                    <= OpenSHC::Map::Buildings::BT_CATHEDRAL) {
                return;
            }
            if (DAT_BuildingsState::instance.buildings[DAT_BuildingsState::instance.menuSelectedBuildingID]
                    .hasAccessToKeep
                == 0) {
                // "No access to keep"
                MACRO_CALL_MEMBER(OpenSHC::Text::TextManager_Func::renderText2, DAT_TextManagerObject::ptr)(
                    OpenSHC::DE::SHCDE::TEXT_IN_GENERAL_BUILDINGS, 9, DAT_ButtonX::instance + 150,
                    DAT_ButtonY::instance, OpenSHC::Text::TTA_LEFT, 0, 18, FALSE);
                return;
            }
            if (DAT_BuildingsState::instance.buildings[DAT_BuildingsState::instance.menuSelectedBuildingID].sleeping) {
                // "Turned off"
                MACRO_CALL_MEMBER(OpenSHC::Text::TextManager_Func::renderText2, DAT_TextManagerObject::ptr)(
                    OpenSHC::DE::SHCDE::TEXT_IN_GENERAL_BUILDINGS, 7, DAT_ButtonX::instance + 150,
                    DAT_ButtonY::instance, OpenSHC::Text::TTA_LEFT, 0, 18, FALSE);
                return;
            }
            short needed = DAT_BuildingsState::instance.buildings[DAT_BuildingsState::instance.menuSelectedBuildingID]
                               .currentlyNeededEmployeeCount;
            // "No labor", or "Needs one more person" / "Needs two more people"
            if (needed != 0) {
                int textID;
                if (employees == 0) {
                    textID = 3;
                } else {
                    textID = needed + 4;
                }
                MACRO_CALL_MEMBER(OpenSHC::Text::TextManager_Func::renderText2, DAT_TextManagerObject::ptr)(
                    OpenSHC::DE::SHCDE::TEXT_IN_GENERAL_BUILDINGS, textID, DAT_ButtonX::instance + 150,
                    DAT_ButtonY::instance, OpenSHC::Text::TTA_LEFT, 0, 18, FALSE);
                return;
            }
            // the last worker in the list, whose current action is shown below
            int workerID;
            for (int i = 0; i < employees; i++) {
                workerID = DAT_BuildingsState::instance.buildings[DAT_BuildingsState::instance.menuSelectedBuildingID]
                               .workerID[i];
                if (DAT_UnitsState::instance.units[workerID].unitType == OpenSHC::Map::Units::UT_PEASANT) {
                    noPeasantWalking = FALSE;
                }
            }
            if (!noPeasantWalking) {
                // "Peasant on his way"
                MACRO_CALL_MEMBER(OpenSHC::Text::TextManager_Func::renderText2, DAT_TextManagerObject::ptr)(
                    OpenSHC::DE::SHCDE::TEXT_IN_GENERAL_BUILDINGS, 4, DAT_ButtonX::instance + 150,
                    DAT_ButtonY::instance, OpenSHC::Text::TTA_LEFT, 0, 18, FALSE);
                return;
            }
            switch (DAT_BuildingsState::instance.buildings[DAT_BuildingsState::instance.menuSelectedBuildingID]
                    .buildingType) {
            case OpenSHC::Map::Buildings::BT_MILL: {
                // the most urgent state of the mill's workers picks the text
                int status = 100;
                for (int i = 0; i < employees; i++) {
                    switch (DAT_UnitsState::instance
                            .units[DAT_BuildingsState::instance
                                    .buildings[DAT_BuildingsState::instance.menuSelectedBuildingID]
                                    .workerID[i]]
                            .state.generic) {
                    // "Milling Flour"
                    case OpenSHC::Map::Units::States::US_AIM_WEAPONUnk:
                        status = 0;
                        break;
                    // "Delivering Flour"
                    case OpenSHC::Map::Units::States::US_STAND_UPUnk:
                        if (status > 1) {
                            status = 1;
                        }
                        break;
                    // "Returning with Wheat"
                    case OpenSHC::Map::Units::States::US_RELOAD_WEAPONUnk:
                        if (status > 2) {
                            status = 2;
                        }
                        break;
                    // "Collecting Wheat"
                    case OpenSHC::Map::Units::States::US_STATE_3Unk:
                        if (status > 3) {
                            status = 3;
                        }
                        break;
                    // "Idle"
                    case OpenSHC::Map::Units::States::US_DETERMINE_NEXT_STATEUnk:
                    case OpenSHC::Map::Units::States::US_STATE_2Unk:
                    case OpenSHC::Map::Units::States::US_FIRE_WEAPONUnk:
                    case OpenSHC::Map::Units::States::US_LOOK_AROUNDUnk:
                        if (status > 4) {
                            status = 4;
                        }
                        break;
                    // "Waiting for Wheat"
                    case OpenSHC::Map::Units::States::US_IDLEUnk:
                        if (status > 5) {
                            status = 5;
                        }
                        break;
                    }
                }
                if (status < 100) {
                    MACRO_CALL_MEMBER(OpenSHC::Text::TextManager_Func::renderText2, DAT_TextManagerObject::ptr)(
                        OpenSHC::DE::SHCDE::TEXT_IN_MILL, status + 3, DAT_ButtonX::instance + 150,
                        DAT_ButtonY::instance, OpenSHC::Text::TTA_LEFT, 0, 18, FALSE);
                }
                return;
            }
            case OpenSHC::Map::Buildings::BT_QUARRY:
                // "Currently Functioning"
                MACRO_CALL_MEMBER(OpenSHC::Text::TextManager_Func::renderText2, DAT_TextManagerObject::ptr)(
                    OpenSHC::DE::SHCDE::TEXT_IN_GENERAL_BUILDINGS, 2, DAT_ButtonX::instance + 150,
                    DAT_ButtonY::instance, OpenSHC::Text::TTA_LEFT, 0, 18, FALSE);
                return;
            case OpenSHC::Map::Buildings::BT_FLETCHER:
            case OpenSHC::Map::Buildings::BT_BLACKSMITH:
            case OpenSHC::Map::Buildings::BT_POLETURNER:
                // "Worker:"
                MACRO_CALL_MEMBER(OpenSHC::Text::TextManager_Func::renderText2, DAT_TextManagerObject::ptr)(
                    OpenSHC::DE::SHCDE::TEXT_IN_GENERAL_BUILDINGS, 10, DAT_ButtonX::instance + 150,
                    DAT_ButtonY::instance - 10, OpenSHC::Text::TTA_LEFT, 0, 18, FALSE);
                MACRO_CALL(OpenSHC::UI::Drawing_Func::RenderPeasantMenu_CurrentActionUnk)(
                    workerID, DAT_ButtonX::instance + 150, DAT_ButtonY::instance + 10);
                return;
            case OpenSHC::Map::Buildings::BT_IRONMINE:
                // the iron mine shows its second worker
                workerID = DAT_BuildingsState::instance.buildings[DAT_BuildingsState::instance.menuSelectedBuildingID]
                               .workerID[1];
            default:
                // "Worker:"
                MACRO_CALL_MEMBER(OpenSHC::Text::TextManager_Func::renderText2, DAT_TextManagerObject::ptr)(
                    OpenSHC::DE::SHCDE::TEXT_IN_GENERAL_BUILDINGS, 10, DAT_ButtonX::instance + 150,
                    DAT_ButtonY::instance - 20, OpenSHC::Text::TTA_LEFT, 0, 18, FALSE);
                MACRO_CALL(OpenSHC::UI::Drawing_Func::RenderPeasantMenu_CurrentActionUnk)(
                    workerID, DAT_ButtonX::instance + 150, DAT_ButtonY::instance);
                return;
            }
        }

    }
}
}
