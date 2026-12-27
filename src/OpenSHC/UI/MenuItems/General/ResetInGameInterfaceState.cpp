#include "../General.func.hpp"

#include "OpenSHC/Input/MouseState.func.hpp"
#include "OpenSHC/UI/DisplayElements.func.hpp"
#include "OpenSHC/UI/MenuModalComposition.func.hpp"
#include "OpenSHC/UI/Enums/MenuModalType.hpp"

#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_MenuModalComposition2.hpp"
#include "OpenSHC/Globals/DAT_MinimapViewState.hpp"
#include "OpenSHC/Globals/DAT_MouseState.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_VideoBikQueue.hpp"
#include "OpenSHC/Globals/TIME_LastThanksBikPlaybackTime.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuItems {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00431A40
        // FUNCTION: STRONGHOLDCRUSADER 0x00431990
        void General::ResetInGameInterfaceState()
        {
            DAT_GameCore.isBinkVideoPlaying = 0;
            DAT_BuildingsState.DAT_IsBuildingOrPeasantBinkPlaying = FALSE;
            DAT_BuildingsState.selectedBuildingID = 0;
            DAT_BuildingsState.selectedBuildingUID = 0;
            UI::DisplayElements::CheckDisplayElementByIDAndSetForUnlimitedDisplay(
                UI::Enums::DEID_KEEP_AND_GRANERY_PLACEMENT_INFO, 0);
            UI::DisplayElements::CheckDisplayElementByIDAndSetForUnlimitedDisplay(
                UI::Enums::DEID_PLAYER_INFO_ON_HOVER, 0);
            UI::DisplayElements::CheckDisplayElementByIDAndSetForUnlimitedDisplay(
                UI::Enums::DEID_MISSION_WIN_DEFEAT_BANNER, 0);
            UI::DisplayElements::CheckDisplayElementByIDAndSetForUnlimitedDisplay(UI::Enums::DEID_WIN_DEFEAT_WINDOW, 0);
            UI::DisplayElements::CheckDisplayElementByIDAndSetForUnlimitedDisplay(
                UI::Enums::DEID_KING_OF_THE_HILL_POINTS, 0);
            UI::DisplayElements::CheckDisplayElementByIDAndSetForUnlimitedDisplay(
                UI::Enums::DEID_CONNECTION_LOST_RESYNC, 0);
            UI::DisplayElements::CheckDisplayElementByIDAndSetForUnlimitedDisplay(
                UI::Enums::DEID_TIME_UNTIL_VICTORY, 0);
            UI::DisplayElements::CheckDisplayElementByIDAndSetForUnlimitedDisplay(UI::Enums::DEID_TIME_UNTIL_DEFEAT, 0);
            UI::DisplayElements::CheckDisplayElementByIDAndSetForUnlimitedDisplay(
                UI::Enums::DEID_PLAYER_NOT_RESPONDING, 0);
            UI::DisplayElements::CheckDisplayElementByIDAndSetForUnlimitedDisplay(
                UI::Enums::DEID_PEOPLE_LEFT_TO_PLACE, 0);
            if (DAT_MenuModalComposition2.activeModalDialogID == UI::Enums::MMT_DISPLAY_AI_LORD_MESSAGE) {
                DAT_MenuModalComposition2.activateModalDialog(UI::Enums::MMT_NONE, FALSE);
            }
            DAT_VideoBikQueue.storedMessages_0x924 = 0;
            DAT_GameCore.section1076 = 0;
            DAT_TileMapState.currentMapperCommand = Map::M_MAPPER_NULL;
            DAT_GameCore.gamePausedLogical = 0;
            DAT_MouseState.resetMouseCursorState();
            DAT_GameCore.viewportFocusBeforeBarracksHotkey = -1;
            DAT_GameCore.viewportFocusBeforeMercenaryHotkey = -1;
            DAT_GameCore.viewportFocusBeforeGranaryHotkey = -1;
            DAT_GameCore.viewportFocusBeforeMarketHotkey = -1;
            DAT_GameCore.viewportFocusBeforeKeepHotkey = -1;
            DAT_GameCore.viewportFocusBeforeArmoryHotkey = -1;
            DAT_BuildingsState.selectBuiltSiegeEngineCountdown = 0;
            DAT_MinimapViewState.spawnMomentCount = 0;
            DAT_GameCore.viewedKeepIndex = 0;
            DAT_GameCore.section1095 = 0;
            DAT_GameCore.solitaryAltUDungeon = FALSE;
            TIME_LastThanksBikPlaybackTime = 0;
        }

    }
}
}
