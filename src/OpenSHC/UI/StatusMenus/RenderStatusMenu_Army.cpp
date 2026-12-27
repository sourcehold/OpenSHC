#include "../StatusMenus.func.hpp"

#include "OpenSHC/Text/TextManager.func.hpp"
#include "OpenSHC/UI/Drawing/TextureRenderCore.func.hpp"
#include "OpenSHC/UI/MenuItems/BuildingAndStatusPanel.func.hpp"
#include "OpenSHC/DE/SHCDE/eGM.hpp"
#include "OpenSHC/DE/SHCDE/eTextSections.hpp"
#include "OpenSHC/Map/Units/UnitTypeInt.hpp"
#include "OpenSHC/Rendering/Colors/ColorsEnum.hpp"
#include "OpenSHC/Rendering/Enums/RenderTarget.hpp"
#include "OpenSHC/Text/TextAlignment.hpp"
#include "OpenSHC/string-literals.hpp"

#include "OpenSHC/Globals/DAT_00b95b68.hpp"
#include "OpenSHC/Globals/DAT_00b9845c.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_MenuHandlerState.hpp"
#include "OpenSHC/Globals/DAT_RenderingDefinedData.hpp"
#include "OpenSHC/Globals/DAT_TextManagerObject.hpp"
#include "OpenSHC/Globals/DAT_TextureRenderCoreObject.hpp"
#include "OpenSHC/Globals/DAT_UnitTypeGroups.hpp"
#include "OpenSHC/Globals/DAT_UnitTypeRelatedCounter.hpp"

namespace OpenSHC {
namespace UI {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004481D0
    // FUNCTION: STRONGHOLDCRUSADER 0x00447FA0
    void StatusMenus::RenderStatusMenu_Army()
    {
        int const x = DAT_MenuHandlerState.x;
        int const y = DAT_MenuHandlerState.y;
        // DAT_00b95b68 is the selected unit group (0 to 2), each a row of 9 unit types
        int const firstGroupIcon = DAT_00b95b68 * 9;
        // the panel's top read on its own (as y + 447, the compiler folds it into y's uses and loses the match)
        int const top = DAT_MenuHandlerState.y + 447;
        int nudge = 0;
        ++DAT_00b9845c;
        // the head counts are recounted every 40 frames
        if (DAT_00b9845c > 40) {
            DAT_00b9845c = 0;
            OpenSHC::UI::MenuItems::BuildingAndStatusPanel::CountPlayerUnitsByType();
        }
        // The title is written three times, in the arms of an arbitrary test on y and x; MSVC merges the arms again
        // after register allocation and drops the tests. Until then the zero stored to drawBufferChoiceValue counts
        // three times in a block full of other values, which is what gives the constant 0 ebx for the whole
        // function as in the original (otherwise firstGroupIcon takes ebx up to the loop). titleY and titleX are
        // computed in front so that the three arms use the same registers and merge completely; each gets a
        // scratch register of its own and its lea is folded back to the push, so y stays in edi (lea eax, [edi+467]
        // instead of add edi, 467). The tests are y > 4 and y > x so that y outranks the global it is copied from
        // and both share edi; measured worse: x > y / y > x (one mov more), y > 4 / y > 2 and y > 4 / x > 2.
        int const titleY = y + 467;
        int const titleX = x + 25;
        if (y > 4) {
            DAT_TextureRenderCoreObject.drawBufferChoiceValue = OpenSHC::Rendering::Enums::RT_SCREEN_MENU;
            // "Army"
            DAT_TextManagerObject.renderTextToScreen(
                DAT_TextManagerObject.getTextStringInGroupAtOffset(OpenSHC::DE::SHCDE::TEXT_REPORT_BUTTONS, 5), titleX,
                titleY, OpenSHC::Text::TTA_LEFT, 0, 17, FALSE, 0);
        } else if (y > x) {
            DAT_TextureRenderCoreObject.drawBufferChoiceValue = OpenSHC::Rendering::Enums::RT_SCREEN_MENU;
            // "Army"
            DAT_TextManagerObject.renderTextToScreen(
                DAT_TextManagerObject.getTextStringInGroupAtOffset(OpenSHC::DE::SHCDE::TEXT_REPORT_BUTTONS, 5), titleX,
                titleY, OpenSHC::Text::TTA_LEFT, 0, 17, FALSE, 0);
        } else {
            DAT_TextureRenderCoreObject.drawBufferChoiceValue = OpenSHC::Rendering::Enums::RT_SCREEN_MENU;
            // "Army"
            DAT_TextManagerObject.renderTextToScreen(
                DAT_TextManagerObject.getTextStringInGroupAtOffset(OpenSHC::DE::SHCDE::TEXT_REPORT_BUTTONS, 5), titleX,
                titleY, OpenSHC::Text::TTA_LEFT, 0, 17, FALSE, 0);
        }
        int groupSize;
        if (DAT_00b95b68 == 2) {
            groupSize = 8;
            nudge = -6;
        } else {
            groupSize = 9;
        }
        // an icon and the head count of each unit type in the group
        for (int i = 0; i < groupSize; ++i) {
            DAT_TextureRenderCoreObject.renderLoadedGfx(firstGroupIcon + i + 4, x + 85 + i * 46, top + 40);
            // read as [0][group * 9 + i]: [group][i] drops the quick_diff ratio from 0.776 to 0.644
            DAT_TextManagerObject.renderNumberToScreenWithBlend(
                DAT_UnitTypeRelatedCounter[DAT_UnitTypeGroups[0][firstGroupIcon + i]], nudge + i * 46 + x + 111,
                top + 125, OpenSHC::Text::TTA_CENTER, 0, 17, FALSE, 0);
            if (i > 2) {
                nudge = 0;
            }
        }
        if (DAT_00b95b68 == 0) {
            // the fear factor's combat bonus, green when positive and red when negative
            int const fearFactor
                = DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID].fearFactorLevel;
            if (fearFactor > 0) {
                DAT_TextManagerObject.renderPlusSignForNumbers = TRUE;
                DAT_TextureRenderCoreObject.renderGM(OpenSHC::DE::SHCDE::GM_INTERFACE_ICONS3, 177, x + 116, top + 27);
                // "Troop combat bonus:"
                DAT_TextManagerObject.renderTextToScreen(
                    DAT_TextManagerObject.getTextStringInGroupAtOffset(OpenSHC::DE::SHCDE::TEXT_REPORT_BUTTONS, 31),
                    x + 156, top + 25, OpenSHC::Text::TTA_LEFT, 0, 18, FALSE, 0);
                DAT_TextManagerObject.renderNumberWithShadow(
                    DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID].fearFactorLevel * 5,
                    x + 162, top + 25, OpenSHC::Text::TTA_LEFT, OpenSHC::Rendering::Colors::COL_00FF00, 0, 18, TRUE, 0);
                // "%"
                DAT_TextManagerObject.renderInGameTextWithShadow(s_percentage_005a2770, x + 164, top + 25,
                    OpenSHC::Text::TTA_LEFT, OpenSHC::Rendering::Colors::COL_00FF00, 0, 18, TRUE, 0);
                // the tail is written in both bonus arms (merged again by MSVC): with the store of 1 in each arm the
                // constant 1 earns edi there, as in the original
                DAT_TextureRenderCoreObject.drawBufferChoiceValue = OpenSHC::Rendering::Enums::RT_MAP_GAME;
                DAT_TextManagerObject.renderPlusSignForNumbers = FALSE;
            } else if (fearFactor < 0) {
                DAT_TextManagerObject.renderPlusSignForNumbers = TRUE;
                DAT_TextureRenderCoreObject.renderGM(OpenSHC::DE::SHCDE::GM_INTERFACE_ICONS3, 178, x + 116, top + 17);
                // "Troop combat bonus:"
                DAT_TextManagerObject.renderTextToScreen(
                    DAT_TextManagerObject.getTextStringInGroupAtOffset(OpenSHC::DE::SHCDE::TEXT_REPORT_BUTTONS, 31),
                    x + 146, top + 25, OpenSHC::Text::TTA_LEFT, 0, 18, FALSE, 0);
                DAT_TextManagerObject.renderNumberWithShadow(
                    DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID].fearFactorLevel * 5,
                    x + 152, top + 25, OpenSHC::Text::TTA_LEFT, OpenSHC::Rendering::Colors::COL_0000FF, 0, 18, TRUE, 0);
                // "%"
                DAT_TextManagerObject.renderInGameTextWithShadow(s_percentage_005a2770, x + 154, top + 25,
                    OpenSHC::Text::TTA_LEFT, OpenSHC::Rendering::Colors::COL_0000FF, 0, 18, TRUE, 0);
                DAT_TextureRenderCoreObject.drawBufferChoiceValue = OpenSHC::Rendering::Enums::RT_MAP_GAME;
                DAT_TextManagerObject.renderPlusSignForNumbers = FALSE;
            } else {
                // "No 'fear factor' bonus."
                DAT_TextManagerObject.renderTextToScreen(
                    DAT_TextManagerObject.getTextStringInGroupAtOffset(OpenSHC::DE::SHCDE::TEXT_REPORT_BUTTONS, 30),
                    x + 116, top + 25, OpenSHC::Text::TTA_LEFT, 0, 18, FALSE, 0);
                DAT_TextureRenderCoreObject.drawBufferChoiceValue = OpenSHC::Rendering::Enums::RT_MAP_GAME;
                return;
            }
        } else {
            // "Total Troops"
            DAT_TextManagerObject.renderTextToScreen(
                DAT_TextManagerObject.getTextStringInGroupAtOffset(OpenSHC::DE::SHCDE::TEXT_REPORT_BUTTONS, 16),
                x + 116, top + 25, OpenSHC::Text::TTA_LEFT, 0, 18, FALSE, 0);
            DAT_TextManagerObject.renderNumberToScreenWithBlend(
                DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID].armySize, x + 122, top + 25,
                OpenSHC::Text::TTA_LEFT, 0, 18, TRUE, 0);
            DAT_TextureRenderCoreObject.drawBufferChoiceValue = OpenSHC::Rendering::Enums::RT_MAP_GAME;
        }
    }

}
}
