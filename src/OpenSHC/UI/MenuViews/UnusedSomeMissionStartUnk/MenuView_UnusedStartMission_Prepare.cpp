#include "../UnusedSomeMissionStartUnk.func.hpp"

#include "OpenSHC/UI/Drawing/TextureRenderCore.func.hpp"
#include "OpenSHC/UI/MenuViews/General.func.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"
#include "OpenSHC/string-literals.hpp"

#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_TextureRenderCoreObject.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuViews {
        namespace UnusedSomeMissionStartUnk {

            using OpenSHC::WindowsHelper::Enums::BOOLEnum;

            // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00427030
            // FUNCTION: STRONGHOLDCRUSADER 0x00426F80
            void MenuView_UnusedStartMission_Prepare()
            {
                DAT_GameCore.isInGame = FALSE;
                DAT_TextureRenderCoreObject.totalLoadedGfx = 0;
                DAT_TextureRenderCoreObject.loadGfxFile(s_multi_background_tgx_005a211c);
                DAT_TextureRenderCoreObject.loadGfxFile(s_gm_fly_tgx_005a2110);
                OpenSHC::UI::MenuViews::General::LoadTGX_shc_back();
            }

        }
    }
}
}
