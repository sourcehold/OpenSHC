#include "../AlphaAndButtonSurface.func.hpp"

#include "OpenSHC/Game/GameCore.func.hpp"
#include "OpenSHC/Text/TextEditorState.func.hpp"
#include "OpenSHC/Game/GameMode2.hpp"
#include "OpenSHC/Map/Units/UnitType.hpp"
#include "OpenSHC/UI/Enums/BuildingsAndStatusMenuTabType.hpp"
#include "OpenSHC/UI/Enums/MenuViewType.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_TextEditorState.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"

namespace OpenSHC {
namespace UI {
    namespace Drawing {

        using OpenSHC::WindowsHelper::Enums::BOOLEnum;

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00463C10
        // FUNCTION: STRONGHOLDCRUSADER 0x00463A00
        BOOLEnum AlphaAndButtonSurface::selectUnitAndOpenStatusMenu(int unitIndex)
        {
            if (unitIndex <= 0) {
                return FALSE;
            }
            if (DAT_UnitsState.units[unitIndex].owner != DAT_GameSynchronyState.currentPlayerSlotID) {
                return FALSE;
            }
            if (DAT_UnitsState.units[unitIndex].isSelectable_OR_matchTime != 0) {
                return FALSE;
            }
            if (DAT_GameCore.gameMode_2 == OpenSHC::Game::GM_EDITOR
                || DAT_GameCore.gameMode_2 == OpenSHC::Game::GM_SIEGE_THAT) {
                return FALSE;
            }
            if (DAT_GameCore.gamePausedLogical) {
                return FALSE;
            }
            if (DAT_UnitsState.units[unitIndex].unitType == OpenSHC::Map::Units::UT_S_TOWER) {
                return FALSE;
            }
            DAT_TextEditorState.closeHelpDialogAndReturnToMenu();
            DAT_GameCore.buildingandstatusmenuMenuTabToSwitchTo = OpenSHC::UI::Enums::BASMTT_PEASANT;
            DAT_GameCore.switchToMenuView(OpenSHC::UI::Enums::MVT_BUILDING_AND_STATUS_MENU, 0);
            DAT_BuildingsState.newSelectedUnitID = unitIndex;
            DAT_BuildingsState.newSelectedBuildingID = 0;
            return TRUE;
        }

    }
}
}
