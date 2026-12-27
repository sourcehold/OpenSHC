#include "../NewMapMaptype.func.hpp"

#include "OpenSHC/UI/Drawing/TextureRenderCore.func.hpp"
#include "OpenSHC/UI/MenuViews/General.func.hpp"
#include "OpenSHC/string-literals.hpp"

#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_TextureRenderCoreObject.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuViews {
        namespace NewMapMaptype {

            // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0042F010
            // FUNCTION: STRONGHOLDCRUSADER 0x0042EFE0
            void MenuView_NewMapMaptype_Prepare()
            {
                DAT_TextureRenderCoreObject.totalLoadedGfx = 0;
                DAT_TextureRenderCoreObject.loadGfxFile(s_frontend_builder_tgx_005a2084);
                OpenSHC::UI::MenuViews::General::LoadTGX_shc_back();
                DAT_GameCore.mapU3EndInt = 0;
            }

        }
    }
}
}
