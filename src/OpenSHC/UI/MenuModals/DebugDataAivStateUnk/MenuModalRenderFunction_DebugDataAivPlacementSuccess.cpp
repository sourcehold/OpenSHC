#include "../DebugDataAivStateUnk.func.hpp"

#include "OpenSHC/Text/TextManager.func.hpp"
#include "OpenSHC/Rendering/Colors/ColorsEnum.hpp"
#include "OpenSHC/Text/TextAlignment.hpp"
#include "OpenSHC/string-macros.hpp"

#include "OpenSHC/Globals/DAT_AIVPlacementFit.hpp"
#include "OpenSHC/Globals/DAT_TextManagerObject.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuModals {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004AF630
        // FUNCTION: STRONGHOLDCRUSADER 0x004AF4C0
        void DebugDataAivStateUnk::MenuModalRenderFunction_DebugDataAivPlacementSuccess(
            int x, int y, int width, int height)
        {
            x += 20;
            // "Village Placement Success"
            DAT_TextManagerObject.renderInGameTextWithShadow(S_VILLAGE_PLACEMENT_SUCCESS_005A7760, x, y + 10,
                OpenSHC::Text::TTA_LEFT, OpenSHC::Rendering::Colors::COL_C2F0EB, 0, 18, FALSE, 0);
            y += 20;
            for (int aivIndex = 1; aivIndex < countof(DAT_AIVPlacementFit); ++aivIndex) {
                y += 20;
                // -10 marks a slot without a result, which gets no line
                if (DAT_AIVPlacementFit[aivIndex] == -10) {
                    continue;
                }
                // set in both branches: an initial value with one override measures lower
                uint color;
                if (DAT_AIVPlacementFit[aivIndex] != 100) {
                    color = OpenSHC::Rendering::Colors::COL_0000FF;
                } else {
                    color = OpenSHC::Rendering::Colors::COL_C2F0EB;
                }
                DAT_TextManagerObject.renderNumberWithShadow(
                    aivIndex, x, y, OpenSHC::Text::TTA_LEFT, color, 0, 18, FALSE, 0);
                int placementFit = DAT_AIVPlacementFit[aivIndex];
                if (placementFit == -3) {
                    // "File missing"
                    DAT_TextManagerObject.renderInGameTextWithShadow(
                        S_FILE_MISSING_005A7750, x + 20, y, OpenSHC::Text::TTA_LEFT, color, 0, 18, FALSE, 0);
                } else if (placementFit == -2) {
                    // "Can't place keep"
                    DAT_TextManagerObject.renderInGameTextWithShadow(
                        S_CAN_T_PLACE_KEEP_005A773C, x + 20, y, OpenSHC::Text::TTA_LEFT, color, 0, 18, FALSE, 0);
                } else if (placementFit == 100) {
                    // "Total Success"
                    DAT_TextManagerObject.renderInGameTextWithShadow(
                        S_TOTAL_SUCCESS_005A772C, x + 20, y, OpenSHC::Text::TTA_LEFT, color, 0, 18, FALSE, 0);
                } else {
                    DAT_TextManagerObject.renderNumberWithShadow(
                        placementFit, x + 20, y, OpenSHC::Text::TTA_LEFT, color, 0, 18, FALSE, 0);
                    // "% Success"
                    DAT_TextManagerObject.renderInGameTextWithShadow(
                        S___SUCCESS_005A7720, x + 20, y, OpenSHC::Text::TTA_LEFT, color, 0, 18, TRUE, 0);
                }
            }
        }

    }
}
}
