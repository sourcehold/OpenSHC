#include "../MissionFinishedTransition.func.hpp"

#include "OpenSHC/Audio/MSS/SoundSystem.func.hpp"
#include "OpenSHC/Audio/SFX/SFXState.func.hpp"
#include "OpenSHC/Game/Skirmish.func.hpp"
#include "OpenSHC/IO/LowLevelMemory.func.hpp"
#include "OpenSHC/IO/ResourceManager.func.hpp"
#include "OpenSHC/Map/MapPropertiesState.func.hpp"
#include "OpenSHC/Rendering/Bink/BinkControlClass.func.hpp"
#include "OpenSHC/Synchrony/GameSynchronyState.func.hpp"
#include "OpenSHC/UI/Drawing/PencilRenderCore.func.hpp"
#include "OpenSHC/UI/Drawing/TextureRenderCore.func.hpp"
#include "OpenSHC/UI/MenuItems/Campaign.func.hpp"
#include "OpenSHC/UI/MenuModalComposition.func.hpp"
#include "OpenSHC/UI/MenuTextInputState.func.hpp"
#include "OpenSHC/UI/MenuViews/General.func.hpp"
#include "OpenSHC/Game/GameMode.hpp"
#include "OpenSHC/Game/GameMode2.hpp"
#include "OpenSHC/IO/FileResourceType.hpp"
#include "OpenSHC/Rendering/ScreenResolutionEnum.hpp"
#include "OpenSHC/Text/TextArrayIndexType.hpp"
#include "OpenSHC/UI/Enums/BuildingsAndStatusMenuTabType.hpp"
#include "OpenSHC/UI/Enums/MenuModalType.hpp"
#include "OpenSHC/string-literals.hpp"

#include "OpenSHC/Globals/BOOLEnum_00ed279c.hpp"
#include "OpenSHC/Globals/CHAR_00eb0e44.hpp"
#include "OpenSHC/Globals/CHAR_ARRAY_00eb9ac8.hpp"
#include "OpenSHC/Globals/COL_BLACK.hpp"
#include "OpenSHC/Globals/DAT_00eb9af8.hpp"
#include "OpenSHC/Globals/DAT_BinkControlState.hpp"
#include "OpenSHC/Globals/DAT_FinalResultsOrderByColumn.hpp"
#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_LowLevelMemory.hpp"
#include "OpenSHC/Globals/DAT_MapPropertiesState.hpp"
#include "OpenSHC/Globals/DAT_MenuHandlerState.hpp"
#include "OpenSHC/Globals/DAT_MenuModalComposition1.hpp"
#include "OpenSHC/Globals/DAT_MenuModalComposition2.hpp"
#include "OpenSHC/Globals/DAT_MenuModalComposition3.hpp"
#include "OpenSHC/Globals/DAT_MenuTextInputState.hpp"
#include "OpenSHC/Globals/DAT_PencilRenderCore.hpp"
#include "OpenSHC/Globals/DAT_ResourceManager.hpp"
#include "OpenSHC/Globals/DAT_SFXState.hpp"
#include "OpenSHC/Globals/DAT_SoundSystemState.hpp"
#include "OpenSHC/Globals/DAT_TextureRenderCoreObject.hpp"
#include "OpenSHC/Globals/DAT_VideoBikQueue.hpp"
#include "OpenSHC/Globals/DAT_WindowAndDirectDraw.hpp"
#include "OpenSHC/Globals/DWORD_00ed27b4.hpp"
#include "OpenSHC/Globals/INT_00ec0828.hpp"
#include "OpenSHC/Globals/INT_00ec082c.hpp"
#include "OpenSHC/Globals/SEC_RNG.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuViews {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004E1EC0
        // FUNCTION: STRONGHOLDCRUSADER 0x004E1B30
        void MissionFinishedTransition::MenuView_MissionFinishedTransition_Prepare()
        {
            DAT_GameCore.gameDuration = timeGetTime() - DAT_GameCore.timeSum_2;
            BOOLEnum_00ed279c = FALSE;
            DAT_FinalResultsOrderByColumn = 0;
            DAT_00eb9af8 = 0;
            DAT_GameCore.isInGame = FALSE;
            if (DAT_WindowAndDirectDraw.currentGameResolution == OpenSHC::Rendering::SRE_800x600) {
                DAT_GameCore.activeMenuTab.tabType = OpenSHC::UI::Enums::BASMTT_NONE;
                INT_00ec082c = 0;
            } else {
                DAT_GameCore.activeMenuTab.tabType = OpenSHC::UI::Enums::BASMTT_KEEP_OR_MPMENU_IPX;
                INT_00ec082c = 2;
            }
            DAT_VideoBikQueue.storedMessages_0x924 = 0;
            DWORD_00ed27b4 = 0;
            DAT_MenuModalComposition1.activateModalDialog(OpenSHC::UI::Enums::MMT_NONE, FALSE);
            DAT_MenuModalComposition2.activateModalDialog(OpenSHC::UI::Enums::MMT_NONE, FALSE);
            DAT_MenuModalComposition3.activateModalDialog(OpenSHC::UI::Enums::MMT_NONE, FALSE);
            CHAR_00eb0e44 = 0;
            OpenSHC::Game::Skirmish::StoreLocalTime();
            int const menuY = DAT_WindowAndDirectDraw.mainMenuBorderHeight;
            int const menuX = DAT_WindowAndDirectDraw.mainMenuBorderWidth;
            Menu* const menu = DAT_MenuHandlerState.currentMenu;
            menu->xPosition = menuX;
            menu->yPosition = menuY;
            DAT_MenuHandlerState.y = menuY;
            DAT_MenuHandlerState.x = menuX;
            DAT_PencilRenderCore.drawColorBox(
                0, 0, DAT_WindowAndDirectDraw.resolutionX, DAT_WindowAndDirectDraw.resolutionY, COL_BLACK.shortValue);
            // the victory video unless at the skirmish end screen: Arabian for missions 7 to 11 or an Arabian lord
            // four calls (one call after picking the file: quick_diff 0.9845 -> 0.8421)
            if (DAT_GameSynchronyState.currentGameMode != OpenSHC::Game::GM_SKIRMISH_END_OF_GAME_SINGLE_PLAYER) {
                if (DAT_GameCore.gameMode_2 == OpenSHC::Game::GM_CAMPAIGN_MISSION) {
                    if (DAT_GameCore.missionNumber1to20 >= 7 && DAT_GameCore.missionNumber1to20 <= 11) {
                        // "arabian_win.bik"
                        DAT_BinkControlState.playBINK(0, (char*)s_arabian_win_bik_005ab800, 0, 0,
                            DAT_MenuHandlerState.x + 80, DAT_MenuHandlerState.y + 60, 2);
                    } else {
                        // "crusader_win.bik"
                        DAT_BinkControlState.playBINK(0, (char*)s_crusader_win_bik_005ab7ec, 0, 0,
                            DAT_MenuHandlerState.x + 80, DAT_MenuHandlerState.y + 60, 2);
                    }
                } else if (DAT_GameSynchronyState.getLordTypeForPlayer(DAT_GameSynchronyState.currentPlayerSlotID)
                    == 1) {
                    // "arabian_win.bik"
                    DAT_BinkControlState.playBINK(0, (char*)s_arabian_win_bik_005ab800, 0, 0,
                        DAT_MenuHandlerState.x + 80, DAT_MenuHandlerState.y + 60, 2);
                } else {
                    // "crusader_win.bik"
                    DAT_BinkControlState.playBINK(0, (char*)s_crusader_win_bik_005ab7ec, 0, 0,
                        DAT_MenuHandlerState.x + 80, DAT_MenuHandlerState.y + 60, 2);
                }
            }
            // a skirmish's end shows its stored end-screen picture
            if (DAT_GameSynchronyState.currentGameMode == OpenSHC::Game::GM_SKIRMISH_END_OF_GAME_SINGLE_PLAYER) {
                DAT_TextureRenderCoreObject.totalLoadedGfx = 0;
                DAT_TextureRenderCoreObject.loadGfxFile(CHAR_ARRAY_00eb9ac8);
            }
            if (DAT_GameSynchronyState.currentGameMode != OpenSHC::Game::GM_SKIRMISH_END_OF_GAME_SINGLE_PLAYER) {
                // the victory speech in a skirmish game or while any player is alive
                int alivePlayers = 0;
                for (int player = 1; player < countof(DAT_GameState.mapAndTime.playerIsAlive); ++player) {
                    if (DAT_GameState.mapAndTime.playerIsAlive[player]) {
                        ++alivePlayers;
                    }
                }
                if (DAT_GameSynchronyState.currentGameMode == OpenSHC::Game::GM_SKIRMISH_SINGLE_PLAYER
                    || alivePlayers != 0) {
                    if (SEC_RNG.currentNumber1 % 3 != 0) {
                        // "Victory!" ("general_victory1.wav")
                        DAT_SFXState.playWAVSFX(s_general_victory1_wav_005ab7d4);
                    } else {
                        // "We are victorious sire!" ("general_victory2.wav")
                        DAT_SFXState.playWAVSFX(s_general_victory2_wav_005ab7bc);
                    }
                }
                DAT_SoundSystemState.playWinMusicVariation();
            }
            DAT_MenuTextInputState.savedTextArrayIndex = OpenSHC::Text::TAIT_NINE__FILTER_B;
            DAT_MenuTextInputState.clearAnyOtherModalDialogs();
            // outside skirmish and multiplayer, the mission's score goes into its .sco file
            if (DAT_GameCore.gameMode_2 != OpenSHC::Game::GM_SKIRMISH_AND_MULTIPLAYER) {
                INT_00ec0828 = 0;
                DAT_MapPropertiesState.computeMissionCompletionScore();
                char fileName[256];
                // "sco"
                DAT_LowLevelMemory.putFileNameAndAppendFileExtension(
                    (char*)DAT_MapPropertiesState.SEC_Section1089, fileName, (char*)s_sco_005ab7b8);
                DAT_ResourceManager.resolveResourceFileName(OpenSHC::IO::FRT_SCORES, fileName);
                // the file name first, then the call (the name inside the call: quick_diff 0.9845 -> 0.9741)
#ifdef UNICODE
                OpenSHC::UI::MenuItems::Campaign::WriteMissionToScoresFile(
                    DAT_ResourceManager.getFileNameOfCurrentActiveResource(), DAT_MapPropertiesState.missionScore);
#else
                char* const scoresFile = DAT_ResourceManager.getFileNameOfCurrentActiveResource();
                OpenSHC::UI::MenuItems::Campaign::WriteMissionToScoresFile(
                    scoresFile, DAT_MapPropertiesState.missionScore);
#endif
            }
            OpenSHC::UI::MenuViews::General::LoadTGX_shc_back();
        }

    }
}
}
