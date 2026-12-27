#include "../UnusedExtremeAd.func.hpp"

#include "OpenSHC/Text/TextManager.func.hpp"
#include "OpenSHC/UI/Credits.func.hpp"
#include "OpenSHC/UI/Drawing/TextureRenderCore.func.hpp"
#include "OpenSHC/UI/MenuItems/Campaign.func.hpp"
#include "OpenSHC/DE/SHCDE/eTextSections.hpp"
#include "OpenSHC/string-literals.hpp"

#include "OpenSHC/Globals/DAT_TextManagerObject.hpp"
#include "OpenSHC/Globals/DAT_TextureRenderCoreObject.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuItems {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004DC550
        // FUNCTION: STRONGHOLDCRUSADER 0x004DC1C0
        void UnusedExtremeAd::BuildExtremeDemoIntroScript()
        {
            DAT_TextureRenderCoreObject.totalLoadedGfx = 0;
            // "bullet2.tgx"
            DAT_TextureRenderCoreObject.loadGfxFile(s_bullet2_tgx_005ab220);
            // "p4.tgx"
            DAT_TextureRenderCoreObject.loadGfxFile(s_p4_tgx_005ab1d4);
            // "p3.tgx"
            DAT_TextureRenderCoreObject.loadGfxFile(s_p3_tgx_005ab1cc);
            // "p1.tgx"
            DAT_TextureRenderCoreObject.loadGfxFile(s_p1_tgx_005ab1c4);
            // "p2.tgx"
            DAT_TextureRenderCoreObject.loadGfxFile(s_p2_tgx_005ab1bc);
            // "demo1.tgx"
            DAT_TextureRenderCoreObject.loadGfxFile(s_demo1_tgx_005ab214);
            // "demo2.tgx"
            DAT_TextureRenderCoreObject.loadGfxFile(s_demo2_tgx_005ab208);
            // "demo3.tgx"
            DAT_TextureRenderCoreObject.loadGfxFile(s_demo3_tgx_005ab1fc);
            // "demo4.tgx"
            DAT_TextureRenderCoreObject.loadGfxFile(s_demo4_tgx_005ab1f0);
            // "logo_280x100.tgx"
            DAT_TextureRenderCoreObject.loadGfxFile(s_logo_280x100_tgx_005ab1dc);
            for (int line = 0; line < 5; ++line) {
                // the demo's five feature lines, from "Cut a path through an increasingly tough extreme trail."
                OpenSHC::UI::MenuItems::Campaign::StoreStringInMenuStringArray(
                    DAT_TextManagerObject.getTextStringInGroupAtOffset(DE::SHCDE::TEXT_EXTREME_DEMO, line + 8));
            }
            // The repeated blocks are written out: the original has no loop here.
            UI::Credits::AppendCreditsSoundEntry(1, 5);
            UI::Credits::AppendCreditsCommand(18);
            UI::Credits::AppendCreditsSoundStreamCommand(20, 0);
            UI::Credits::AppendCreditsSoundStreamCommand(44, 180);
            UI::Credits::AppendCreditsCommand(19);
            UI::Credits::AppendCreditsSoundStreamCommand(20, 0);
            UI::Credits::AppendCreditsSoundEntry(1, 6);
            UI::Credits::AppendCreditsCommand(18);
            UI::Credits::AppendCreditsSoundStreamCommand(20, 0);
            UI::Credits::AppendCreditsSoundStreamCommand(44, 180);
            UI::Credits::AppendCreditsCommand(19);
            UI::Credits::AppendCreditsSoundStreamCommand(20, 0);
            UI::Credits::AppendCreditsSoundEntry(1, 7);
            UI::Credits::AppendCreditsCommand(18);
            UI::Credits::AppendCreditsSoundStreamCommand(20, 0);
            UI::Credits::AppendCreditsSoundStreamCommand(44, 180);
            UI::Credits::AppendCreditsCommand(19);
            UI::Credits::AppendCreditsSoundStreamCommand(20, 0);
            UI::Credits::AppendCreditsSoundEntry(1, 8);
            UI::Credits::AppendCreditsCommand(18);
            UI::Credits::AppendCreditsSoundStreamCommand(20, 0);
            UI::Credits::AppendCreditsSoundStreamCommand(44, 180);
            UI::Credits::AppendCreditsCommand(43);
            UI::Credits::AppendCreditsImageTransitionCommand(6, 9, 260, 10, 4);
            UI::Credits::AppendCreditsSoundStreamCommand(2, 9);
            // Written out too: a for loop over these five blocks stays a loop, and the original has none.
            UI::Credits::AppendCreditsSoundStreamCommand(1, 40);
            UI::Credits::AppendCreditsImageTransitionCommand(6, 0, 95, 128, 4);
            UI::Credits::AppendCreditsTextCommand(15, 0, 18, 0, 135, 140, 600, 0);
            UI::Credits::AppendCreditsSoundStreamCommand(3, 0);
            UI::Credits::AppendCreditsSoundStreamCommand(1, 40);
            UI::Credits::AppendCreditsImageTransitionCommand(6, 0, 95, 208, 4);
            UI::Credits::AppendCreditsTextCommand(15, 1, 18, 0, 135, 220, 600, 0);
            UI::Credits::AppendCreditsSoundStreamCommand(3, 1);
            UI::Credits::AppendCreditsSoundStreamCommand(1, 40);
            UI::Credits::AppendCreditsImageTransitionCommand(6, 0, 95, 288, 4);
            UI::Credits::AppendCreditsTextCommand(15, 2, 18, 0, 135, 300, 600, 0);
            UI::Credits::AppendCreditsSoundStreamCommand(3, 2);
            UI::Credits::AppendCreditsSoundStreamCommand(1, 40);
            UI::Credits::AppendCreditsImageTransitionCommand(6, 0, 95, 368, 4);
            UI::Credits::AppendCreditsTextCommand(15, 3, 18, 0, 135, 380, 600, 0);
            UI::Credits::AppendCreditsSoundStreamCommand(3, 3);
            UI::Credits::AppendCreditsSoundStreamCommand(1, 40);
            UI::Credits::AppendCreditsImageTransitionCommand(6, 0, 95, 448, 4);
            UI::Credits::AppendCreditsTextCommand(15, 4, 18, 0, 135, 460, 600, 0);
            UI::Credits::AppendCreditsSoundStreamCommand(3, 4);
            UI::Credits::AppendCreditsFixedImageCommand(1, 684, 550);
            UI::Credits::AppendCreditsSoundStreamCommand(22, 0);
            UI::Credits::AppendCreditsSegmentEndCommand();
            UI::Credits::AppendCreditsSoundStreamCommand(25, 0);
        }

    }
}
}
