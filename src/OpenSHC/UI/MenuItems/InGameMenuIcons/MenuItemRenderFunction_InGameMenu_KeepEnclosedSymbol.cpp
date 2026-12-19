#include "../InGameMenuIcons.func.hpp"

#include "OpenSHC/Game/GameStateStructures.func.hpp"
#include "OpenSHC/UI/MenuItems/ButtonRenderers.func.hpp"
#include "OpenSHC/UI/MenuItems/General.func.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/DAT_ButtonUnknownZero.hpp"
#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_MiniMapDefinedData.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuItems {

        using OpenSHC::WindowsHelper::Enums::BOOLEnum;

        // FUNCTION: STRONGHOLDCRUSADER 0x004B65A0
        void InGameMenuIcons::MenuItemRenderFunction_InGameMenu_KeepEnclosedSymbol(int unused, ...)
        {
            BOOLEnum const keepEnclosed = DAT_GameState.checkKeepEnclosed(DAT_GameSynchronyState.currentPlayerSlotID);
            if (keepEnclosed != DAT_MiniMapDefinedData.cachedKeepEnclosed) {
                DAT_GameCore.countdown = 2;
            }
            DAT_MiniMapDefinedData.cachedKeepEnclosed = keepEnclosed;
            if (!keepEnclosed) {
                DAT_ButtonUnknownZero = TRUE;
                return;
            }
            DAT_ButtonUnknownZero = FALSE;
            OpenSHC::UI::MenuItems::ButtonRenderers::
                MenuItemRenderFunction_General_RenderCurrentButtonWithPossibleAlphaTexOnScreenMenuSurface();
        }

    }
}
}
