#include "../EditScenario.func.hpp"

#include "OpenSHC/Text/TextManager.func.hpp"
#include "OpenSHC/UI/Drawing.func.hpp"
#include "OpenSHC/UI/Drawing/AlphaAndButtonSurface.func.hpp"
#include "OpenSHC/UI/MenuViews/EditScenario.func.hpp"
#include "OpenSHC/DE/SHCDE/eTextSections.hpp"
#include "OpenSHC/Rendering/Colors/ColorsEnum.hpp"
#include "OpenSHC/Rendering/Enums/RenderTarget.hpp"
#include "OpenSHC/Text/TextAlignment.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/AlphaAndButtonSurfaceObj.hpp"
#include "OpenSHC/Globals/DAT_ButtonCurrentlyInteracting.hpp"
#include "OpenSHC/Globals/DAT_ButtonW.hpp"
#include "OpenSHC/Globals/DAT_ButtonX.hpp"
#include "OpenSHC/Globals/DAT_ButtonY.hpp"
#include "OpenSHC/Globals/DAT_MapPropertiesState.hpp"
#include "OpenSHC/Globals/DAT_TextManagerObject.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuItems {

        using OpenSHC::DE::SHCDE::eTextSections;
        using OpenSHC::Rendering::Enums::RenderTarget;
        using OpenSHC::Text::TextAlignment;
        using OpenSHC::WindowsHelper::Enums::BOOLEnum;

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004C0110
        // FUNCTION: STRONGHOLDCRUSADER 0x004BFFA0
        void EditScenario::MenuItemRenderFunction_General_EventButtonAndData(int param_1)
        {
            if (param_1 != -1) {
                OpenSHC::UI::MenuViews::EditScenario::RenderScenarioButtonWithText(param_1);
                return;
            }
            AlphaAndButtonSurfaceObj.renderBasicButton(0, OpenSHC::Rendering::Enums::RT_CONTEXT_BASED);
            // One call per colour, merged by MSVC, with the position and the month's text index in each branch
            if (DAT_ButtonCurrentlyInteracting == FALSE) {
                int const yParam = DAT_ButtonY + 6;
                int const xParam = DAT_ButtonW / 2 + DAT_ButtonX;
                int const monthTextIndex
                    = DAT_MapPropertiesState.scenarioEvents[DAT_MapPropertiesState.currentEventID].header.month + 12;
                DAT_TextManagerObject.renderTextToScreen(
                    DAT_TextManagerObject.getTextStringInGroupAtOffset(OpenSHC::DE::SHCDE::TEXT_MONTHS, monthTextIndex),
                    xParam, yParam, OpenSHC::Text::TTA_CENTER, OpenSHC::Rendering::Colors::COL_C2F0EB, 18, FALSE, 0);
            } else {
                int const yParam = DAT_ButtonY + 6;
                int const xParam = DAT_ButtonW / 2 + DAT_ButtonX;
                int const monthTextIndex
                    = DAT_MapPropertiesState.scenarioEvents[DAT_MapPropertiesState.currentEventID].header.month + 12;
                DAT_TextManagerObject.renderTextToScreen(
                    DAT_TextManagerObject.getTextStringInGroupAtOffset(OpenSHC::DE::SHCDE::TEXT_MONTHS, monthTextIndex),
                    xParam, yParam, OpenSHC::Text::TTA_CENTER, OpenSHC::Rendering::Colors::COL_CCFAFF, 18, FALSE, 0);
            }
        }

    }
}
}
