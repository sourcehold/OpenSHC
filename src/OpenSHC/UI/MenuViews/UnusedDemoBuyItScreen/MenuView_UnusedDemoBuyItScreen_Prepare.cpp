#include "../UnusedDemoBuyItScreen.func.hpp"

#include "OpenSHC/Audio/MSS/SoundSystem.func.hpp"
#include "OpenSHC/UI/Drawing/PencilRenderCore.func.hpp"
#include "OpenSHC/UI/Drawing/TextureRenderCore.func.hpp"
#include "OpenSHC/Rendering/ScreenResolutionEnum.hpp"
#include "OpenSHC/string-literals.hpp"

#include "OpenSHC/Globals/COL_BLACK.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_PencilRenderCore.hpp"
#include "OpenSHC/Globals/DAT_SoundSystemState.hpp"
#include "OpenSHC/Globals/DAT_TextureRenderCoreObject.hpp"
#include "OpenSHC/Globals/DAT_WindowAndDirectDraw.hpp"
#include "OpenSHC/Globals/INT_00b95b34.hpp"
#include "OpenSHC/Globals/INT_00b960e0.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuViews {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00426620
        // FUNCTION: STRONGHOLDCRUSADER 0x00426570
        void UnusedDemoBuyItScreen::MenuView_UnusedDemoBuyItScreen_Prepare()
        {
            DAT_TextureRenderCoreObject.totalLoadedGfx = 0;
            // "demo buy it screen.tgx"
            DAT_TextureRenderCoreObject.loadGfxFile(s_demo_buy_it_screen_tgx_005a20f8);
            DAT_PencilRenderCore.drawColorBox(
                0, 0, DAT_WindowAndDirectDraw.resolutionX, DAT_WindowAndDirectDraw.resolutionY, COL_BLACK.shortValue);
            INT_00b95b34 = timeGetTime();
            INT_00b960e0 = 0;
            if (DAT_WindowAndDirectDraw.currentGameResolution == OpenSHC::Rendering::SRE_800x600) {
                INT_00b960e0 = 24;
            }
            DAT_SoundSystemState.shutdownSoundSystem();
            if (DAT_GameSynchronyState.openOnClose) {
                DAT_WindowAndDirectDraw.postWindowCloseMessage = 1;
            }
        }

    }
}
}
