#include "../UnusedCreateSiege.func.hpp"

#include "OpenSHC/Text/UserTextHandler.func.hpp"
#include "OpenSHC/UI/Drawing/TextureRenderCore.func.hpp"
#include "OpenSHC/UI/MenuViews/General.func.hpp"
#include "OpenSHC/Text/TextArrayIndexType.hpp"
#include "OpenSHC/string-literals.hpp"

#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_TextureRenderCoreObject.hpp"
#include "OpenSHC/Globals/DAT_UserTextHandlerState.hpp"
#include "OpenSHC/Globals/INT_00b960e4.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuViews {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00430740
        // FUNCTION: STRONGHOLDCRUSADER 0x00430690
        void UnusedCreateSiege::MenuView_UnusedCreateSiege_Prepare()
        {
            DAT_GameCore.isInGame = FALSE;
            DAT_UserTextHandlerState.resetToTextIndex(OpenSHC::Text::TAIT_NINE__FILTER_B);
            DAT_TextureRenderCoreObject.totalLoadedGfx = 0;
            // "frontend_builder2.tgx"
            DAT_TextureRenderCoreObject.loadGfxFile(s_frontend_builder2_tgx_005a206c);
            OpenSHC::UI::MenuViews::General::LoadTGX_shc_back();
            INT_00b960e4 = FALSE;
        }

    }
}
}
