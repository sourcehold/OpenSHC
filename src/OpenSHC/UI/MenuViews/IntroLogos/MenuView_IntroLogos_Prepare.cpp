#include "../IntroLogos.func.hpp"

#include "OpenSHC/UI/Drawing/TextureRenderCore.func.hpp"
#include "OpenSHC/string-literals.hpp"

#include "OpenSHC/Globals/DAT_IntroBlendStrength.hpp"
#include "OpenSHC/Globals/DAT_IntroStep.hpp"
#include "OpenSHC/Globals/DAT_IntroTimestamp.hpp"
#include "OpenSHC/Globals/DAT_TextureRenderCoreObject.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuViews {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00424730
        // FUNCTION: STRONGHOLDCRUSADER 0x00424720
        void IntroLogos::MenuView_IntroLogos_Prepare()
        {
            if (DAT_IntroStep == 0) {
                DAT_TextureRenderCoreObject.totalLoadedGfx = 0;
                // "logo1.tgx"
                DAT_TextureRenderCoreObject.loadGfxFile(s_logo1_tgx_005a1f74);
            } else if (DAT_IntroStep == 1) {
                DAT_TextureRenderCoreObject.totalLoadedGfx = 0;
                // "logo2.tgx"
                DAT_TextureRenderCoreObject.loadGfxFile(s_logo2_tgx_005a1f68);
            }
            DAT_IntroBlendStrength = 0;
            DAT_IntroTimestamp = timeGetTime();
        }

    }
}
}
