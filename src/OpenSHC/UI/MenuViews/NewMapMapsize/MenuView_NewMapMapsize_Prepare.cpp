#include "../NewMapMapsize.func.hpp"

#include "OpenSHC/UI/Drawing/TextureRenderCore.func.hpp"
#include "OpenSHC/UI/MenuViews/General.func.hpp"
#include "OpenSHC/string-literals.hpp"

#include "OpenSHC/Globals/DAT_TextureRenderCoreObject.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuViews {
        namespace NewMapMapsize {

            // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0042F430
            // FUNCTION: STRONGHOLDCRUSADER 0x0042F3D0
            void MenuView_NewMapMapsize_Prepare()
            {
                DAT_TextureRenderCoreObject.totalLoadedGfx = 0;
                DAT_TextureRenderCoreObject.loadGfxFile(s_frontend_builder2_tgx_005a206c);
                OpenSHC::UI::MenuViews::General::LoadTGX_shc_back();
            }

        }
    }
}
}
