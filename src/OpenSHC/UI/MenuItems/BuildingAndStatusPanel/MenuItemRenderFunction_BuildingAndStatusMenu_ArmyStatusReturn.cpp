#include "../BuildingAndStatusPanel.func.hpp"

#include "OpenSHC/Game/GameStateStructures.func.hpp"
#include "OpenSHC/Map/Units/UnitsState.func.hpp"
#include "OpenSHC/UI/DisplayElements.func.hpp"
#include "OpenSHC/UI/MenuItems/ButtonRenderers.func.hpp"
#include "OpenSHC/UI/MenuItems/General.func.hpp"
#include "OpenSHC/Game/GameMode2.hpp"
#include "OpenSHC/Map/MapType2.hpp"
#include "OpenSHC/UI/Enums/DisplayElementID.hpp"

#include "OpenSHC/Globals/DAT_ButtonUnknownZero.hpp"
#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_MapPropertiesState.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuItems {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0043FEF0
        // FUNCTION: STRONGHOLDCRUSADER 0x0043FCB0
        void BuildingAndStatusPanel::MenuItemRenderFunction_BuildingAndStatusMenu_ArmyStatusReturn(int unused)
        {
            if ((((DAT_GameCore.gameMode_2 == OpenSHC::Game::GM_CUSTOM_MAP
                      || DAT_GameCore.gameMode_2 == OpenSHC::Game::GM_CRUSADER_TUTORIAL)
                     && DAT_GameSynchronyState.currentPlayerSlotID == 2)
                    || (DAT_GameSynchronyState.currentPlayerSlotID == 1
                        && DAT_GameState.singlePlayerHasKeepAndGranaryCheck() == 0
                        && DAT_UnitsState.getArmySize(DAT_GameSynchronyState.currentPlayerSlotID) != 0)
                    || (DAT_GameCore.gameMode_2 == OpenSHC::Game::GM_CUSTOM_MAP
                        && DAT_MapPropertiesState.SEC_U3_MapType2_1 == OpenSHC::Map::MT_SIEGE))
                && !OpenSHC::UI::DisplayElements::GetIfDisplayElementStateNotZero(
                    OpenSHC::UI::Enums::DEID_KEEP_AND_GRANERY_PLACEMENT_INFO)) {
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
