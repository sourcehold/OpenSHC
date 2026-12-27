#include "../Campaign.func.hpp"

#include "OpenSHC/UI/Credits.func.hpp"
#include "OpenSHC/UI/Drawing/TextureRenderCore.func.hpp"
#include "OpenSHC/string-literals.hpp"

#include "OpenSHC/Globals/DAT_TextureRenderCoreObject.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuItems {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004DB510
        // FUNCTION: STRONGHOLDCRUSADER 0x004DB180
        void Campaign::BuildIntroLogoSequence(undefined4, undefined4)
        {
            DAT_TextureRenderCoreObject.totalLoadedGfx = 0;
            // "logo1.tgx"
            DAT_TextureRenderCoreObject.loadGfxFile(s_logo1_tgx_005a1f74);
            // "logo2.tgx"
            DAT_TextureRenderCoreObject.loadGfxFile(s_logo2_tgx_005a1f68);
            UI::Credits::AppendCreditsSegmentEndCommand();
            UI::Credits::AppendCreditsSoundEntry(1, 0);
            UI::Credits::AppendCreditsListTerminator();
            UI::Credits::AppendCreditsCommand(18);
            UI::Credits::AppendCreditsSoundStreamCommand(20, 0);
            UI::Credits::AppendCreditsSoundStreamCommand(1, 60);
            UI::Credits::AppendCreditsCommand(19);
            UI::Credits::AppendCreditsSoundStreamCommand(20, 0);
            UI::Credits::AppendCreditsPauseCommand();
            UI::Credits::AppendCreditsSoundStreamCommand(8, 0);
        }

    }
}
}
