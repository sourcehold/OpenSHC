#include "../SiegeAttackingForceAndStartGoods.func.hpp"

#include "OpenSHC/Map/MapPropertiesState.func.hpp"
#include "OpenSHC/UI/MenuItems/EditScenario.func.hpp"
#include "OpenSHC/UI/MenuModalComposition.func.hpp"
#include "OpenSHC/DE/SHCDE/eTextSections.hpp"
#include "OpenSHC/UI/Enums/MenuModalType.hpp"

#include "OpenSHC/Globals/DAT_ButtonX.hpp"
#include "OpenSHC/Globals/DAT_ButtonY.hpp"
#include "OpenSHC/Globals/DAT_MapPropertiesState.hpp"
#include "OpenSHC/Globals/DAT_MenuModalComposition1.hpp"
#include "OpenSHC/Globals/DAT_MenuModalComposition2.hpp"
#include "OpenSHC/Globals/DAT_MissionAestheticsDefinedData.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuItems {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004BA780
        // FUNCTION: STRONGHOLDCRUSADER 0x004ba5c0
        void __cdecl SiegeAttackingForceAndStartGoods::MenuItemActionHandler_SiegeAttackingForceAndStartGoods_Main(
            int param_1)
        {
            if (param_1 < 0) {
                int idx = -1 - param_1;
                if (idx < 20) {
                    if (DAT_MapPropertiesState.SEC_U3_MapType2_1 == 0) {
                        return;
                    }
                } else if (idx < 30) {
                    if (DAT_MapPropertiesState.SEC_U3_MapType2_1 != 0) {
                        return;
                    }
                }
                DAT_MapPropertiesState.indexStored = idx;
                if (idx < 20) {
                    int resIdx = DAT_MissionAestheticsDefinedData.editorResourceRowTypes[idx];
                    int maxVal = DAT_MissionAestheticsDefinedData.startingGoodsSliderMaxValues[idx];
                    int* resPtr = &DAT_MapPropertiesState.SEC_StartingResources[resIdx];
                    DAT_MenuModalComposition2.setSliderParameters(0, maxVal, *resPtr, (undefined*)resPtr,
                        (Util::FunctionTypes::NoArgCallback*)OpenSHC::UI::MenuItems::EditScenario::SumUnitPoints);
                    DAT_MenuModalComposition2.textIndex
                        = DAT_MissionAestheticsDefinedData.field_0x3554[DAT_MapPropertiesState.indexStored];
                    DAT_MenuModalComposition2.textGroup = DE::SHCDE::TEXT_SCENARIO;
                    DAT_MenuModalComposition2.setExtraActiveModalDialog(
                        UI::Enums::MMT_OVERLAY_SLIDER, DAT_ButtonX - 37, DAT_ButtonY + 25);
                    return;
                }
                // slider maximum = min(unit limit, room left below 500 points), written as the expanded macro with
                // indexStored re-read each time: that gives the original's register choice
                if (idx < 30) {
                    DAT_MapPropertiesState.sumUnitPoints();
                    int* countPtr
                        = &DAT_MapPropertiesState.SEC_StartingResources[DAT_MapPropertiesState.indexStored + 5];
                    DAT_MenuModalComposition2.setSliderParameters(0,
                        DAT_MissionAestheticsDefinedData.field_0x3554[DAT_MapPropertiesState.indexStored]
                                < *countPtr - (int)DAT_MapPropertiesState.DAT_MapEditorUnitPointsSum + 500
                            ? DAT_MissionAestheticsDefinedData.field_0x3554[DAT_MapPropertiesState.indexStored]
                            : *countPtr - (int)DAT_MapPropertiesState.DAT_MapEditorUnitPointsSum + 500,
                        *countPtr, (undefined*)countPtr,
                        (Util::FunctionTypes::NoArgCallback*)OpenSHC::UI::MenuItems::EditScenario::SumUnitPoints);
                    DAT_MenuModalComposition2.textIndex
                        = DAT_MissionAestheticsDefinedData.InvasionUnitLimits[DAT_MapPropertiesState.indexStored + 4];
                    DAT_MenuModalComposition2.textGroup = DE::SHCDE::TEXT_SCENARIO;
                    DAT_MenuModalComposition2.setExtraActiveModalDialog(
                        UI::Enums::MMT_OVERLAY_SLIDER, DAT_ButtonX - 37, DAT_ButtonY + 25);
                } else {
                    if (idx == 30) {
                        return;
                    }
                    if (idx < 40 || idx >= 50) {
                        return;
                    }
                    DAT_MapPropertiesState.sumUnitPoints();
                    int* countPtr
                        = &DAT_MapPropertiesState.SEC_StartingResources[DAT_MapPropertiesState.indexStored + 5];
                    DAT_MenuModalComposition2.setSliderParameters(0,
                        (int)DAT_MissionAestheticsDefinedData
                                    .aiMessageSpeechSounds[30][11 + DAT_MapPropertiesState.indexStored]
                                < *countPtr - (int)DAT_MapPropertiesState.DAT_MapEditorUnitPointsSum + 500
                            ? (int)DAT_MissionAestheticsDefinedData
                                  .aiMessageSpeechSounds[30][11 + DAT_MapPropertiesState.indexStored]
                            : *countPtr - (int)DAT_MapPropertiesState.DAT_MapEditorUnitPointsSum + 500,
                        *countPtr, (undefined*)countPtr,
                        (Util::FunctionTypes::NoArgCallback*)OpenSHC::UI::MenuItems::EditScenario::SumUnitPoints);
                    DAT_MenuModalComposition2.textIndex
                        = (int)DAT_MissionAestheticsDefinedData
                              .aiMessageVideos[30][11 + DAT_MapPropertiesState.indexStored];
                    DAT_MenuModalComposition2.textGroup = DE::SHCDE::TEXT_SCENARIO;
                    DAT_MenuModalComposition2.setExtraActiveModalDialog(
                        UI::Enums::MMT_OVERLAY_SLIDER, DAT_ButtonX - 37, DAT_ButtonY + 25);
                }
            } else if (param_1 == 37) {
                DAT_MenuModalComposition1.activateModalDialog(UI::Enums::MMT_NONE, FALSE);
            }
        }

    } // namespace MenuItems
} // namespace UI
} // namespace OpenSHC
