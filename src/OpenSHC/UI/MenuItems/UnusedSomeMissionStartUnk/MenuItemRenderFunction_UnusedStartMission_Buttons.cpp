#include "../UnusedSomeMissionStartUnk.func.hpp"

#include "OpenSHC/Text/TextManager.func.hpp"
#include "OpenSHC/UI/Drawing/PencilRenderCore.func.hpp"
#include "OpenSHC/DE/SHCDE/eTextSections.hpp"
#include "OpenSHC/Rendering/Colors/ColorsEnum.hpp"
#include "OpenSHC/Text/TextAlignment.hpp"
#include "OpenSHC/UI/Enums/MenuModalType.hpp"
#include "OpenSHC/UI/Enums/RoundedBoxEdgeRoundingLevel.hpp"

#include "OpenSHC/Globals/COL_BLUE.hpp"
#include "OpenSHC/Globals/DAT_ButtonCurrentlyInteracting.hpp"
#include "OpenSHC/Globals/DAT_ButtonH.hpp"
#include "OpenSHC/Globals/DAT_ButtonW.hpp"
#include "OpenSHC/Globals/DAT_ButtonX.hpp"
#include "OpenSHC/Globals/DAT_ButtonY.hpp"
#include "OpenSHC/Globals/DAT_MenuModalComposition1.hpp"
#include "OpenSHC/Globals/DAT_MenuTextInputState.hpp"
#include "OpenSHC/Globals/DAT_PencilRenderCore.hpp"
#include "OpenSHC/Globals/DAT_TextManagerObject.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuItems {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00427060
        // FUNCTION: STRONGHOLDCRUSADER 0x00426FB0
        void UnusedSomeMissionStartUnk::MenuItemRenderFunction_UnusedStartMission_Buttons(int button)
        {
            // nothing while a dialog is open
            if (DAT_MenuTextInputState.currentModalDialog != OpenSHC::UI::Enums::MMT_NO_MENU
                || DAT_MenuModalComposition1.activeModalDialogID != OpenSHC::UI::Enums::MMT_NONE) {
                return;
            }
            // two calls, one per colour (one call with colour locals: 100.0% -> 71.1%)
            if (DAT_ButtonCurrentlyInteracting) {
                DAT_PencilRenderCore.drawBoxWithRoundedEdgesAndColor(DAT_ButtonX, DAT_ButtonY,
                    DAT_ButtonW + DAT_ButtonX, DAT_ButtonY + DAT_ButtonH, COL_BLUE.shortValue,
                    OpenSHC::UI::Enums::RBERL_SLIGHT);
                int const textX = DAT_ButtonW / 2 + DAT_ButtonX;
                int const textY = DAT_ButtonY + 8;
                DAT_TextManagerObject.renderInGameTextWithShadow(
                    DAT_TextManagerObject.getTextStringInGroupAtOffset(OpenSHC::DE::SHCDE::TEXT_MAINOPTIONS, button),
                    textX, textY, OpenSHC::Text::TTA_CENTER, OpenSHC::Rendering::Colors::COL_FFFFFF,
                    OpenSHC::Rendering::Colors::COL_000000, 17, FALSE, 0);
                return;
            }
            DAT_PencilRenderCore.drawBoxWithRoundedEdges(DAT_ButtonX, DAT_ButtonY, DAT_ButtonW + DAT_ButtonX,
                DAT_ButtonY + DAT_ButtonH, OpenSHC::UI::Enums::RBERL_SLIGHT);
            int const textX = DAT_ButtonW / 2 + DAT_ButtonX;
            int const textY = DAT_ButtonY + 8;
            DAT_TextManagerObject.renderInGameTextWithShadow(
                DAT_TextManagerObject.getTextStringInGroupAtOffset(OpenSHC::DE::SHCDE::TEXT_MAINOPTIONS, button), textX,
                textY, OpenSHC::Text::TTA_CENTER, OpenSHC::Rendering::Colors::COL_00A2FF,
                OpenSHC::Rendering::Colors::COL_003E66, 17, FALSE, 0);
        }

    }
}
}
