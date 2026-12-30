#include "../NewMapMapsize.func.hpp"

#include "OpenSHC/UI/Drawing/TextureRenderCore.func.hpp"
#include "OpenSHC/UI/MenuViews/General.func.hpp"
#include "OpenSHC/string-macros.hpp"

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
                DAT_TextureRenderCoreObject.loadGfxFile(S_FRONTEND_BUILDER2_TGX_005A206C);
                OpenSHC::UI::MenuViews::General::LoadTGX_shc_back();
            }

        }
    }
}
}
