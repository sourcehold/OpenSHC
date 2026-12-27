#include "../CrusadeMissionIntro.func.hpp"

#include "OpenSHC/UI/Drawing/TextureRenderCore.func.hpp"
#include "OpenSHC/UI/MenuViews/General.func.hpp"
#include "OpenSHC/string-literals.hpp"

#include "OpenSHC/Globals/DAT_MissionDefinedData.hpp"
#include "OpenSHC/Globals/DAT_TextureRenderCoreObject.hpp"
#include "OpenSHC/Globals/INT_00eb9ae8.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuViews {
        namespace CrusadeMissionIntro {

            // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004D8E40
            // FUNCTION: STRONGHOLDCRUSADER 0x004D8AB0
            void MenuView_CrusadeMissionIntro_Prepare()
            {
                DAT_TextureRenderCoreObject.totalLoadedGfx = 0;
                // "skirmish_background.tgx"
                DAT_TextureRenderCoreObject.loadGfxFile(s_skirmish_background_tgx_005aaf8c);
                OpenSHC::UI::MenuViews::General::LoadTGX_shc_back();
                INT_00eb9ae8 = 0;
                DAT_MissionDefinedData.isCrusadeMissionIntroPrepared = true;
            }

        }
    }
}
}
