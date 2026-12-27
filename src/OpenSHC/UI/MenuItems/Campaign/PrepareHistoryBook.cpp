#include "../Campaign.func.hpp"

#include "OpenSHC/OS.func.hpp"
#include "OpenSHC/UI/Drawing/TextureRenderCore.func.hpp"
#include "OpenSHC/string-literals.hpp"

#include "OpenSHC/Globals/DAT_TextureRenderCoreObject.hpp"
#include "OpenSHC/Globals/INT_ARRAY_00eb0b28.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuItems {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004DB5A0
        // FUNCTION: STRONGHOLDCRUSADER 0x004DB210
        void Campaign::PrepareHistoryBook()
        {
            DAT_TextureRenderCoreObject.totalLoadedGfx = 0;
            // "sand.tgx"
            DAT_TextureRenderCoreObject.loadGfxFile(s_sand_tgx_005ab080);
            // "pc0.tgx"
            DAT_TextureRenderCoreObject.loadGfxFile(s_pc0_tgx_005ab078);
            // "pc1.tgx"
            DAT_TextureRenderCoreObject.loadGfxFile(s_pc1_tgx_005ab070);
            // "pc2.tgx"
            DAT_TextureRenderCoreObject.loadGfxFile(s_pc2_tgx_005ab068);
            // "pc3.tgx"
            DAT_TextureRenderCoreObject.loadGfxFile(s_pc3_tgx_005ab060);
            // "pc4.tgx"
            DAT_TextureRenderCoreObject.loadGfxFile(s_pc4_tgx_005ab058);
            // "pc5.tgx"
            DAT_TextureRenderCoreObject.loadGfxFile(s_pc5_tgx_005ab050);
            // "pc6.tgx"
            DAT_TextureRenderCoreObject.loadGfxFile(s_pc6_tgx_005ab048);
            // "pc7.tgx"
            DAT_TextureRenderCoreObject.loadGfxFile(s_pc7_tgx_005ab040);
            for (int particle = 0; particle < 48; ++particle) {
                INT_ARRAY_00eb0b28[particle][0] = (OS::_rand() % 900) << 8;
                INT_ARRAY_00eb0b28[particle][1] = (OS::_rand() % 600) << 8;
                INT_ARRAY_00eb0b28[particle][2] = OS::_rand() % 8;
                INT_ARRAY_00eb0b28[particle][3] = OS::_rand() % 10 + 10;
            }
        }

    }
}
}
