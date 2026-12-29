#include "../SingleplayerMapChoice.func.hpp"

#include "OpenSHC/Map/TileMapState.func.hpp"
#include "OpenSHC/OS.func.hpp"
#include "OpenSHC/Text/UserTextHandler.func.hpp"
#include "OpenSHC/UI/Drawing/TextureRenderCore.func.hpp"
#include "OpenSHC/UI/MenuItems/SinglePlayerMapChoice.func.hpp"
#include "OpenSHC/UI/MenuViews/General.func.hpp"
#include "OpenSHC/Game/GameMode.hpp"
#include "OpenSHC/Game/GameMode2.hpp"
#include "OpenSHC/Text/TextArrayIndexType.hpp"
#include "OpenSHC/string-literals.hpp"

#include "OpenSHC/Globals/DAT_00b960dc.hpp"
#include "OpenSHC/Globals/DAT_ButtonBackgroundBlendStrength.hpp"
#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_MapMissionType.hpp"
#include "OpenSHC/Globals/DAT_MenuHandlerState.hpp"
#include "OpenSHC/Globals/DAT_MenuTextInputState.hpp"
#include "OpenSHC/Globals/DAT_MinimapViewState.hpp"
#include "OpenSHC/Globals/DAT_SH1_SiegeAdvancedMode.hpp"
#include "OpenSHC/Globals/DAT_SiegeRemainingPoints.hpp"
#include "OpenSHC/Globals/DAT_TextureRenderCoreObject.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_UserTextHandlerState.hpp"
#include "OpenSHC/Globals/DAT_WindowAndDirectDraw.hpp"
#include "OpenSHC/Globals/DWORD_00b95b1c.hpp"
#include "OpenSHC/Globals/INT_00b95b64.hpp"
#include "OpenSHC/Globals/Menu_SingleplayerMapChoice.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuViews {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00448F70
        // FUNCTION: STRONGHOLDCRUSADER 0x00448D40
        void SingleplayerMapChoice::MenuView_SingleplayerMapChoice_Prepare()
        {
            Menu_SingleplayerMapChoice.clickHighlightDuration = 0;
            DAT_MenuTextInputState.lastListClickTime = 0;
            DAT_MenuTextInputState.lastClickedListIndex = -1;
            DAT_GameSynchronyState.currentGameMode = Game::GM_SOLITARY;
            DAT_GameCore.gameMode_2 = Game::GM_CUSTOM_MAP;
            if (INT_00b95b64 != 0) {
                DAT_MenuTextInputState.fileListSortOrder = 0;
                DAT_GameSynchronyState.isHost = TRUE;
                DAT_GameSynchronyState.currentPlayerSlotID = 1;
                DAT_GameCore.isInGame = FALSE;
                DAT_GameSynchronyState.skirmishRelated1 = -1;
                DAT_GameSynchronyState.DAT_MapSelectionRelativeSelected = -1;
                TCHAR_CLEAR(DAT_GameSynchronyState.mapName);
                TCHAR_CLEAR(DAT_GameCore.mapDescription);
                OS::_memset(DAT_MinimapViewState.loadedMiniMap, 0, sizeof(DAT_MinimapViewState.loadedMiniMap));
                DAT_GameSynchronyState.reparseMaps = TRUE;
                DAT_SH1_SiegeAdvancedMode = 0;
                DAT_SiegeRemainingPoints = 0;
            } else {
                UI::MenuItems::SinglePlayerMapChoice::MenuItemActionHandler_SingleplayerMapChoice_MapTable(
                    DAT_GameSynchronyState.DAT_MapSelectionRelativeSelected);
                DAT_GameSynchronyState.skirmishRelated1 = 1;
            }
            DAT_ButtonBackgroundBlendStrength = 32;
            DAT_00b960dc = -3;
            DWORD_00b95b1c = timeGetTime();
            DAT_TextureRenderCoreObject.totalLoadedGfx = 0;
            if ((int)DAT_MapMissionType < 2) {
                // "frontend_economics2.tgx"
                DAT_TextureRenderCoreObject.loadGfxFile(s_frontend_economics2_tgx_005a203c);
            } else {
                // "frontend_combat2.tgx"
                DAT_TextureRenderCoreObject.loadGfxFile(s_frontend_combat2_tgx_005a2010);
            }
            OpenSHC::UI::MenuViews::General::LoadTGX_shc_back();
            int const borderHeight = DAT_WindowAndDirectDraw.mainMenuBorderHeight;
            int const borderWidth = DAT_WindowAndDirectDraw.mainMenuBorderWidth;
            Menu* const menu = DAT_MenuHandlerState.currentMenu;
            menu->xPosition = borderWidth;
            menu->yPosition = borderHeight;
            DAT_MenuHandlerState.x = borderWidth;
            DAT_MenuHandlerState.y = borderHeight;
            DAT_UserTextHandlerState.resetToTextIndex(Text::TAIT_CHAT_MESSAGE);
            DAT_TileMapState.setupAllMapSections();
            INT_00b95b64 = 0;
            DAT_GameCore.activeMenuTab.tabType = DAT_MapMissionType != 0;
        }

    }
}
}
