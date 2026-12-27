#include "../General.func.hpp"

#include "OpenSHC/UI/Drawing/TextureRenderCore.func.hpp"
#include "OpenSHC/string-literals.hpp"

#include "OpenSHC/Globals/DAT_TextureRenderCoreObject.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuViews {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00424BE0
        // FUNCTION: STRONGHOLDCRUSADER 0x00424BD0
        void General::LoadTGX_shc_back() { DAT_TextureRenderCoreObject.loadGfxFile(s_shc_back_tgx_005a1f8c); }

    }
}
}
