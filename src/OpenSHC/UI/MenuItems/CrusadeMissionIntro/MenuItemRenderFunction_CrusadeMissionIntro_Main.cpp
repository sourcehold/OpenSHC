#include "../CrusadeMissionIntro.func.hpp"

#include "OpenSHC/UI/MenuItems/ButtonRenderers.func.hpp"
#include "OpenSHC/UI/MenuItems/General.func.hpp"
#include "OpenSHC/Game/TrailType.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/DAT_ButtonCurrentlyInteracting.hpp"
#include "OpenSHC/Globals/DAT_ButtonUnknownZero.hpp"
#include "OpenSHC/Globals/DAT_GameCore.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuItems {

        using OpenSHC::WindowsHelper::Enums::BOOLEnum;

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004D8F40
        // FUNCTION: STRONGHOLDCRUSADER 0x004D8BB0
        void CrusadeMissionIntro::MenuItemRenderFunction_CrusadeMissionIntro_Main(int button)
        {
            // the trail is finished once its progress reaches its length: 20, 30 and 50 missions
            BOOLEnum trailComplete = FALSE;
            DAT_ButtonUnknownZero = FALSE;
            if (DAT_GameCore.currentTrailType == OpenSHC::Game::TT_EXTREME) {
                if (DAT_GameCore.extremeTrailProgress >= 20) {
                    trailComplete = TRUE;
                }
            } else if (DAT_GameCore.currentTrailType == OpenSHC::Game::TT_WARCHEST) {
                if (DAT_GameCore.warchestTrailProgress >= 30) {
                    trailComplete = TRUE;
                }
            } else if (DAT_GameCore.currentTrailType == OpenSHC::Game::TT_FIRST_EDITION) {
                if (DAT_GameCore.skirmishTrailProgress >= 50) {
                    trailComplete = TRUE;
                }
            }
            if (button == 10 && trailComplete) {
                DAT_ButtonUnknownZero = TRUE;
                DAT_ButtonCurrentlyInteracting = FALSE;
            }
            OpenSHC::UI::MenuItems::ButtonRenderers::
                MenuItemRenderFunction_General_RenderCurrentButtonWithPossibleAlphaTexOnScreenMenuSurface();
        }

    }
}
}
