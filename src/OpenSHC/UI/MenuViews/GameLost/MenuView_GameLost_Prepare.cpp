#include "../GameLost.func.hpp"

#include "OpenSHC/Audio/MSS/SoundSystem.func.hpp"
#include "OpenSHC/Game/Skirmish.func.hpp"
#include "OpenSHC/Rendering/Bink/BinkControlClass.func.hpp"
#include "OpenSHC/Synchrony/GameSynchronyState.func.hpp"
#include "OpenSHC/UI/Drawing/PencilRenderCore.func.hpp"
#include "OpenSHC/UI/MenuModalComposition.func.hpp"
#include "OpenSHC/UI/MenuTextInputState.func.hpp"
#include "OpenSHC/UI/MenuViews/General.func.hpp"
#include "OpenSHC/Game/GameMode.hpp"
#include "OpenSHC/Game/GameMode2.hpp"
#include "OpenSHC/Rendering/ScreenResolutionEnum.hpp"
#include "OpenSHC/Text/TextArrayIndexType.hpp"
#include "OpenSHC/UI/Enums/BuildingsAndStatusMenuTabType.hpp"
#include "OpenSHC/UI/Enums/MenuModalType.hpp"
#include "OpenSHC/string-literals.hpp"

#include "OpenSHC/Globals/BOOLEnum_00ed279c.hpp"
#include "OpenSHC/Globals/CHAR_00eb0e44.hpp"
#include "OpenSHC/Globals/COL_BLACK.hpp"
#include "OpenSHC/Globals/DAT_00eb9af8.hpp"
#include "OpenSHC/Globals/DAT_BinkControlState.hpp"
#include "OpenSHC/Globals/DAT_FinalResultsOrderByColumn.hpp"
#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_MenuHandlerState.hpp"
#include "OpenSHC/Globals/DAT_MenuModalComposition1.hpp"
#include "OpenSHC/Globals/DAT_MenuModalComposition2.hpp"
#include "OpenSHC/Globals/DAT_MenuModalComposition3.hpp"
#include "OpenSHC/Globals/DAT_MenuTextInputState.hpp"
#include "OpenSHC/Globals/DAT_PencilRenderCore.hpp"
#include "OpenSHC/Globals/DAT_SoundSystemState.hpp"
#include "OpenSHC/Globals/DAT_VideoBikQueue.hpp"
#include "OpenSHC/Globals/DAT_WindowAndDirectDraw.hpp"
#include "OpenSHC/Globals/DWORD_00ed27b4.hpp"
#include "OpenSHC/Globals/INT_00ec082c.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuViews {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004D5960
        // FUNCTION: STRONGHOLDCRUSADER 0x004D55D0
        void GameLost::MenuView_GameLost_Prepare()
        {
            DAT_GameCore.gameDuration = timeGetTime() - DAT_GameCore.timeSum_2;
            BOOLEnum_00ed279c = FALSE;
            DAT_FinalResultsOrderByColumn = 0;
            DAT_00eb9af8 = 0;
            CHAR_00eb0e44 = 0;
            DAT_VideoBikQueue.storedMessages_0x924 = 0;
            DAT_MenuModalComposition1.activateModalDialog(OpenSHC::UI::Enums::MMT_NONE, FALSE);
            DAT_MenuModalComposition2.activateModalDialog(OpenSHC::UI::Enums::MMT_NONE, FALSE);
            DAT_MenuModalComposition3.activateModalDialog(OpenSHC::UI::Enums::MMT_NONE, FALSE);
            if (DAT_WindowAndDirectDraw.currentGameResolution == OpenSHC::Rendering::SRE_800x600) {
                DAT_GameCore.activeMenuTab.tabType = OpenSHC::UI::Enums::BASMTT_NONE;
                INT_00ec082c = 0;
            } else {
                DAT_GameCore.activeMenuTab.tabType = OpenSHC::UI::Enums::BASMTT_KEEP_OR_MPMENU_IPX;
                INT_00ec082c = 2;
            }
            OpenSHC::Game::Skirmish::StoreLocalTime();
            DWORD_00ed27b4 = 0;
            DAT_SoundSystemState.setupLossMusic();
            int const menuY = DAT_WindowAndDirectDraw.mainMenuBorderHeight;
            int const menuX = DAT_WindowAndDirectDraw.mainMenuBorderWidth;
            // currentMenu read once (read twice: quick_diff 0.9909 -> 0.9774)
            Menu* const menu = DAT_MenuHandlerState.currentMenu;
            menu->xPosition = menuX;
            menu->yPosition = menuY;
            DAT_MenuHandlerState.y = menuY;
            DAT_MenuHandlerState.x = menuX;
            DAT_PencilRenderCore.drawColorBox(
                0, 0, DAT_WindowAndDirectDraw.resolutionX, DAT_WindowAndDirectDraw.resolutionY, COL_BLACK.shortValue);
            // the defeat video unless at the skirmish end screen: Arabian for missions 6 to 10 or an Arabian lord
            // four calls (one call after picking the file: quick_diff 0.9909 -> 0.7282)
            if (DAT_GameSynchronyState.currentGameMode != OpenSHC::Game::GM_SKIRMISH_END_OF_GAME_SINGLE_PLAYER) {
                if (DAT_GameCore.gameMode_2 == OpenSHC::Game::GM_CAMPAIGN_MISSION) {
                    if (DAT_GameCore.missionNumber1to20 >= 6 && DAT_GameCore.missionNumber1to20 <= 10) {
                        // "arabian_lose.bik"
                        DAT_BinkControlState.playBINK(0, s_arabian_lose_bik_005aaf04, 0, 0, DAT_MenuHandlerState.x + 80,
                            DAT_MenuHandlerState.y + 60, 2);
                    } else {
                        // "crusader_lose.bik"
                        DAT_BinkControlState.playBINK(0, s_crusader_lose_bik_005aaef0, 0, 0,
                            DAT_MenuHandlerState.x + 80, DAT_MenuHandlerState.y + 60, 2);
                    }
                } else if (DAT_GameSynchronyState.getLordTypeForPlayer(DAT_GameSynchronyState.currentPlayerSlotID)
                    == 1) {
                    // "arabian_lose.bik"
                    DAT_BinkControlState.playBINK(0, s_arabian_lose_bik_005aaf04, 0, 0, DAT_MenuHandlerState.x + 80,
                        DAT_MenuHandlerState.y + 60, 2);
                } else {
                    // "crusader_lose.bik"
                    DAT_BinkControlState.playBINK(0, s_crusader_lose_bik_005aaef0, 0, 0, DAT_MenuHandlerState.x + 80,
                        DAT_MenuHandlerState.y + 60, 2);
                }
            }
            OpenSHC::UI::MenuViews::General::LoadTGX_shc_back();
            DAT_MenuTextInputState.savedTextArrayIndex = OpenSHC::Text::TAIT_NINE__FILTER_B;
            DAT_MenuTextInputState.clearAnyOtherModalDialogs();
        }

    }
}
}
