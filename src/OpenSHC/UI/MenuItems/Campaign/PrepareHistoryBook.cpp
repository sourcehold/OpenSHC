#include "../Campaign.func.hpp"

#include "OpenSHC/OS.func.hpp"
#include "OpenSHC/UI/Drawing/TextureRenderCore.func.hpp"
#include "OpenSHC/string-macros.hpp"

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
            DAT_TextureRenderCoreObject.loadGfxFile(S_SAND_TGX_005AB080);
            // "pc0.tgx"
            DAT_TextureRenderCoreObject.loadGfxFile(S_PC0_TGX_005AB078);
            // "pc1.tgx"
            DAT_TextureRenderCoreObject.loadGfxFile(S_PC1_TGX_005AB070);
            // "pc2.tgx"
            DAT_TextureRenderCoreObject.loadGfxFile(S_PC2_TGX_005AB068);
            // "pc3.tgx"
            DAT_TextureRenderCoreObject.loadGfxFile(S_PC3_TGX_005AB060);
            // "pc4.tgx"
            DAT_TextureRenderCoreObject.loadGfxFile(S_PC4_TGX_005AB058);
            // "pc5.tgx"
            DAT_TextureRenderCoreObject.loadGfxFile(S_PC5_TGX_005AB050);
            // "pc6.tgx"
            DAT_TextureRenderCoreObject.loadGfxFile(S_PC6_TGX_005AB048);
            // "pc7.tgx"
            DAT_TextureRenderCoreObject.loadGfxFile(S_PC7_TGX_005AB040);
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
