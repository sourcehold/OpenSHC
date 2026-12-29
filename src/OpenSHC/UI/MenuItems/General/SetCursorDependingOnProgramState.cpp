#include "../General.func.hpp"

#include "OpenSHC/Game/GameCore.func.hpp"
#include "OpenSHC/Input/MouseState.func.hpp"
#include "OpenSHC/Game/GameMode2.hpp"
#include "OpenSHC/Map/MappersEnum.hpp"
#include "OpenSHC/UI/Enums/MenuModalType.hpp"
#include "OpenSHC/UI/Enums/MenuViewType.hpp"

#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_MenuTextInputState.hpp"
#include "OpenSHC/Globals/DAT_MouseState.hpp"
#include "OpenSHC/Globals/DAT_TextEditorState.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuItems {

        // FUNCTION: STRONGHOLDCRUSADER_JAPANESE 0x004407A0
        // FUNCTION: STRONGHOLDCRUSADER_CHINESE 0x004407A0
        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00440670
        // FUNCTION: STRONGHOLDCRUSADER 0x00440430
        HCURSOR General::SetCursorDependingOnProgramState()
        {
            if (DAT_MouseState.waitCursorToggle) {
                return DAT_MouseState.setCursor(3);
            }
            if (DAT_MenuTextInputState.currentModalDialog == UI::Enums::MMT_NO_MENU
                && DAT_TextEditorState.helpDialogVariant == 0 && !DAT_TextEditorState.isDialogStateInitialized) {
                // Two ifs with the same body, as in the original: one condition with || orders the blocks differently.
                if (DAT_MouseState.commandCursorOverlay >= 0 && DAT_MouseState.commandCursorOverlay <= 999) {
                    return DAT_MouseState.setCursor(1);
                }
                if (DAT_GameCore.currentMenuViewType == UI::Enums::MVT_INTRO_LOGOS) {
                    return DAT_MouseState.setCursor(1);
                }
                if (DAT_GameCore.currentMenuViewType == UI::Enums::MVT_BUILD_MENU
                    && DAT_TileMapState.currentMapperCommand == Map::M_MAPPER_DELETE) {
                    if (!DAT_TileMapState.demolishBlocked) {
                        return DAT_MouseState.setCursor(2);
                    }
                    return DAT_MouseState.setCursor(5);
                }
                if (DAT_GameCore.gameMode_2 == Game::GM_EDITOR) {
                    return DAT_MouseState.setCursor(4);
                }
            }
            // Cursor 6 is used while playing an Arabian lord, and around campaign missions 6 to 10.
            if (DAT_GameCore.getAreWeInAInGameMenu()) {
                if (DAT_GameCore.gameMode_2 == Game::GM_SKIRMISH_AND_MULTIPLAYER) {
                    if (DAT_GameCore.selectedLordTypes[DAT_GameSynchronyState.currentPlayerSlotID] == 1) {
                        return DAT_MouseState.setCursor(6);
                    }
                } else if (DAT_GameCore.gameMode_2 == Game::GM_CAMPAIGN_MISSION && DAT_GameCore.missionNumber1to20 >= 6
                    && DAT_GameCore.missionNumber1to20 <= 10) {
                    return DAT_MouseState.setCursor(6);
                }
            } else if (DAT_GameCore.gameMode_2 == Game::GM_CAMPAIGN_MISSION && DAT_GameCore.missionNumber1to20 >= 6
                && DAT_GameCore.missionNumber1to20 <= 10
                && (DAT_GameCore.currentMenuViewType == UI::Enums::MVT_HISTORIC_CAMPAIGN_INTRO
                    || DAT_GameCore.currentMenuViewType == UI::Enums::MVT_HISTORIC_CAMPAIGN_OUTRO
                    || DAT_GameCore.currentMenuViewType == UI::Enums::MVT_SCENARIO_DESCRIPTION
                    || DAT_GameCore.currentMenuViewType == UI::Enums::MVT_HISTORIC_MISSION_PICTURE
                    || DAT_GameCore.currentMenuViewType == UI::Enums::MVT_HISTORIC_MISSION_INTRO)) {
                return DAT_MouseState.setCursor(6);
            }
            return DAT_MouseState.setCursor(0);
        }

    }
}
}
