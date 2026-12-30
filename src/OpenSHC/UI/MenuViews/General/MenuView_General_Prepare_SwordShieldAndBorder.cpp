#include "../General.func.hpp"

#include "OpenSHC/UI/Drawing/TextureRenderCore.func.hpp"
#include "OpenSHC/string-macros.hpp"

#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_TextureRenderCoreObject.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuViews {
        namespace General {

            // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0042B990
            // FUNCTION: STRONGHOLDCRUSADER 0x0042BB70
            void MenuView_General_Prepare_SwordShieldAndBorder()
            {
                DAT_GameSynchronyState.field_0x106ee4 = 0;
                DAT_TextureRenderCoreObject.totalLoadedGfx = 0;
                DAT_TextureRenderCoreObject.loadGfxFile(S_FRONTEND_COMBAT3_TGX_005A2134);
                OpenSHC::UI::MenuViews::General::LoadTGX_shc_back();
            }

        }
    }
}
}
