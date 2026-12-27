#include "../HistoricMissionSelect.func.hpp"

#include "OpenSHC/Text/TextManager.func.hpp"
#include "OpenSHC/UI/Drawing/PencilRenderCore.func.hpp"
#include "OpenSHC/DE/SHCDE/eTextSections.hpp"
#include "OpenSHC/Rendering/Colors/ColorsEnum.hpp"
#include "OpenSHC/Rendering/Enums/RenderTarget.hpp"
#include "OpenSHC/Text/TextAlignment.hpp"
#include "OpenSHC/UI/Enums/MenuModalType.hpp"

#include "OpenSHC/Globals/DAT_ButtonCurrentlyInteracting.hpp"
#include "OpenSHC/Globals/DAT_ButtonUnknownZero.hpp"
#include "OpenSHC/Globals/DAT_ButtonX.hpp"
#include "OpenSHC/Globals/DAT_ButtonY.hpp"
#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_MenuModalComposition1.hpp"
#include "OpenSHC/Globals/DAT_MenuTextInputState.hpp"
#include "OpenSHC/Globals/DAT_PencilRenderCore.hpp"
#include "OpenSHC/Globals/DAT_TextManagerObject.hpp"
#include "OpenSHC/Globals/DAT_TextureRenderCoreObject.hpp"
#include "OpenSHC/Globals/INT_00b95b2c.hpp"
#include "OpenSHC/Globals/INT_00b96100.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuItems {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00426A00
        // FUNCTION: STRONGHOLDCRUSADER 0x004269E0
        void HistoricMissionSelect::MenuItemRenderFunction_HistoricMissionSelect_MissionRows(int row)
        {
            if (DAT_MenuTextInputState.currentModalDialog == OpenSHC::UI::Enums::MMT_NO_MENU
                && DAT_MenuModalComposition1.activeModalDialogID == OpenSHC::UI::Enums::MMT_NONE) {
                // a mission not reached yet is drawn greyed, with no text
                if (!DAT_GameCore.unlockAllHistoricalCampaigns
                    && INT_00b96100 - row - 1 > (&DAT_GameCore.scenarioProgress.progressCallToArms)[INT_00b95b2c]) {
                    DAT_ButtonCurrentlyInteracting = FALSE;
                    DAT_TextureRenderCoreObject.drawBufferChoiceValue = OpenSHC::Rendering::Enums::RT_SCREEN_MENU;
                    DAT_PencilRenderCore.drawTableCellBackground(FALSE, row, 0);
                    DAT_TextureRenderCoreObject.drawBufferChoiceValue = OpenSHC::Rendering::Enums::RT_MAP_GAME;
                    DAT_ButtonUnknownZero = TRUE;
                    return;
                }
                DAT_TextureRenderCoreObject.drawBufferChoiceValue = OpenSHC::Rendering::Enums::RT_SCREEN_MENU;
                DAT_PencilRenderCore.drawTableCellBackground(
                    INT_00b96100 - row - 1 == DAT_GameCore.missionNumber1to20, row, 0);
                int const number = -row;
                DAT_TextureRenderCoreObject.drawBufferChoiceValue = OpenSHC::Rendering::Enums::RT_MAP_GAME;
                // written in each arm: MSVC then hoists the calls' common pushes, as the original has them
                if (number == DAT_GameCore.missionNumber1to20) {
                    DAT_TextManagerObject.renderNumberToScreenWithBlend(number, DAT_ButtonX + 8, DAT_ButtonY + 5,
                        OpenSHC::Text::TTA_LEFT, OpenSHC::Rendering::Colors::COL_CCFAFF, 19, FALSE, 0);
                    // read before the nested call, in the order the original loads them
                    int const nameY = DAT_ButtonY + 5;
                    int const nameX = DAT_ButtonX + 30;
                    int const mission = INT_00b96100 - row - 1;
                    DAT_TextManagerObject.renderTextToScreen(DAT_TextManagerObject.getTextStringInGroupAtOffset(
                                                                 OpenSHC::DE::SHCDE::TEXT_MISSION_NAMES, mission),
                        nameX, nameY, OpenSHC::Text::TTA_LEFT, OpenSHC::Rendering::Colors::COL_CCFAFF, 19, FALSE, 0);
                } else if (DAT_ButtonCurrentlyInteracting) {
                    DAT_TextManagerObject.renderNumberToScreenWithBlend(number, DAT_ButtonX + 8, DAT_ButtonY + 5,
                        OpenSHC::Text::TTA_LEFT, OpenSHC::Rendering::Colors::COL_CCFAFF, 19, FALSE, 0);
                    DAT_TextManagerObject.renderTextFromTextGroupNoBlend(OpenSHC::DE::SHCDE::TEXT_MISSION_NAMES,
                        INT_00b96100 - row - 1, DAT_ButtonX + 30, DAT_ButtonY + 5, OpenSHC::Text::TTA_LEFT,
                        OpenSHC::Rendering::Colors::COL_CCFAFF, 19, FALSE);
                } else {
                    DAT_TextManagerObject.renderNumberToScreenWithBlend(number, DAT_ButtonX + 8, DAT_ButtonY + 5,
                        OpenSHC::Text::TTA_LEFT, OpenSHC::Rendering::Colors::COL_C2F0EB, 19, FALSE, 0);
                    DAT_TextManagerObject.renderTextFromTextGroupNoBlend(OpenSHC::DE::SHCDE::TEXT_MISSION_NAMES,
                        INT_00b96100 - row - 1, DAT_ButtonX + 30, DAT_ButtonY + 5, OpenSHC::Text::TTA_LEFT,
                        OpenSHC::Rendering::Colors::COL_C2F0EB, 19, FALSE);
                }
                DAT_ButtonUnknownZero = FALSE;
            }
        }

    }
}
}
