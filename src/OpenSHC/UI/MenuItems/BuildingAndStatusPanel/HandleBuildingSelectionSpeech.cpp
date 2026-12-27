#include "../BuildingAndStatusPanel.func.hpp"

#include "OpenSHC/Audio/SFX/SFXState.func.hpp"
#include "OpenSHC/UI/MenuItems/BuildingAndStatusMenu.func.hpp"
#include "OpenSHC/Map/Buildings/BuildingType.hpp"
#include "OpenSHC/Map/Units/UnitType.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"
#include "OpenSHC/string-literals.hpp"

#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_EnoughGoldForRequestedUnit.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_SFXState.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuItems {

        using WindowsHelper::Enums::BOOLEnum;

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00439970
        // FUNCTION: STRONGHOLDCRUSADER 0x00439730
        void BuildingAndStatusPanel::HandleBuildingSelectionSpeech(int buildingID)
        {
            if (DAT_BuildingsState.buildings[buildingID].owner != DAT_GameSynchronyState.currentPlayerSlotID) {
                return;
            }
            // At most one warning is spoken when the player selects one of their buildings.
            int const buildingType = DAT_BuildingsState.buildings[buildingID].buildingType;
            if (buildingType == Map::Buildings::BT_ENGINEERSGUILD) {
                OpenSHC::UI::MenuItems::BuildingAndStatusMenu::CheckIfEnoughGoldForLadderman();
                if (!DAT_EnoughGoldForRequestedUnit) {
                    DAT_SFXState.playWAVSFX(SFX_NotEnoughGoldForApprentices);
                    return;
                }
            } else if (buildingType == Map::Buildings::BT_TUNNELERSGUILD) {
                OpenSHC::UI::MenuItems::BuildingAndStatusMenu::CheckIfEnoughGoldForTunneler();
                if (!DAT_EnoughGoldForRequestedUnit) {
                    DAT_SFXState.playWAVSFX(SFX_NotEnoughGoldForTunneler);
                    return;
                }
            } else if (buildingType >= Map::Buildings::BT_MANORHOUSE) {
                return;
            }
            if (DAT_BuildingsState.buildings[buildingID].sleeping) {
                DAT_SFXState.playWAVSFX(SFX_WorkHaltedMyLord);
                return;
            }
            short const employees = DAT_BuildingsState.buildings[buildingID].currentEmployeeCount;
            if (employees == 0 && DAT_BuildingsState.buildings[buildingID].currentlyNeededEmployeeCount == 0) {
                return;
            }
            short const needed = DAT_BuildingsState.buildings[buildingID].currentlyNeededEmployeeCount;
            if (needed > 0) {
                if (employees == 0) {
                    DAT_SFXState.playWAVSFX(SFX_ThisBuildingHasNoLaborSire);
                    return;
                }
                if (needed == 1) {
                    DAT_SFXState.playWAVSFX(SFX_NeedsOneMorePerson);
                    return;
                }
                // Always true here, but the original tests it again.
                if (needed > 1) {
                    DAT_SFXState.playWAVSFX(SFX_NeedsTwoMorePeople);
                    return;
                }
            }
            BOOLEnum noPeasantOnTheWay = TRUE;
            for (int worker = 0; worker < employees && worker < 4; ++worker) {
                if (DAT_UnitsState.units[DAT_BuildingsState.buildings[buildingID].workerID[worker]].unitType
                    == Map::Units::UT_PEASANT) {
                    noPeasantOnTheWay = FALSE;
                }
            }
            if (noPeasantOnTheWay) {
                return;
            }
            if (buildingType != Map::Buildings::BT_OILSMELTER) {
                DAT_SFXState.playWAVSFX(SFX_APeasantIsOnHisWay);
            }
        }

    }
}
}
