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

        // FUNCTION: STRONGHOLDCRUSADER 0x00448D40
        void SingleplayerMapChoice::MenuView_SingleplayerMapChoice_Prepare()
        {
            Menu_SingleplayerMapChoice::instance.thousand = 0;
            DAT_MenuTextInputState::instance.lastListClickTime = 0;
            DAT_MenuTextInputState::instance.lastClickedListIndex = -1;
            DAT_GameSynchronyState::instance.currentGameMode = Game::GM_SOLITARY;
            DAT_GameCore::instance.gameMode_2 = Game::GM_BUILDERUnk;
            if (INT_00b95b64::instance != 0) {
                DAT_MenuTextInputState::instance.fileListSortOrder = 0;
                DAT_GameSynchronyState::instance.isHost = TRUE;
                DAT_GameSynchronyState::instance.currentPlayerSlotID = 1;
                DAT_GameCore::instance.currentlyInGameUnk_0xa4 = FALSE;
                DAT_GameSynchronyState::instance.skirmishRelated1 = -1;
                DAT_GameSynchronyState::instance.DAT_MapSelectionRelativeSelected = -1;
                DAT_GameSynchronyState::instance.mapName[0] = '\0';
                DAT_GameCore::instance.mapDescription[0] = '\0';
                MACRO_CALL(OS_Func::_memset)(DAT_MinimapViewState::instance.loadedMiniMap, 0,
                    sizeof(DAT_MinimapViewState::instance.loadedMiniMap));
                DAT_GameSynchronyState::instance.reparseMaps = TRUE;
                DAT_SH1_SiegeAdvancedMode::instance = 0;
                DAT_SiegeRemainingPoints::instance = 0;
            } else {
                MACRO_CALL(
                    UI::MenuItems::SinglePlayerMapChoice_Func::MenuItemActionHandler_SingleplayerMapChoice_MapTable)(
                    DAT_GameSynchronyState::instance.DAT_MapSelectionRelativeSelected);
                DAT_GameSynchronyState::instance.skirmishRelated1 = 1;
            }
            DAT_ButtonBackgroundBlendStrength::instance = 32;
            DAT_00b960dc::instance = -3;
            DWORD_00b95b1c::instance = timeGetTime();
            DAT_TextureRenderCoreObject::instance.totalLoadedGfx = 0;
            if ((int)DAT_MapMissionType::instance < 2) {
                // "frontend_economics2.tgx"
                MACRO_CALL_MEMBER(UI::Drawing::TextureRenderCore_Func::loadGfxFile, DAT_TextureRenderCoreObject::ptr)(
                    s_frontend_economics2_tgx_005a203c);
            } else {
                // "frontend_combat2.tgx"
                MACRO_CALL_MEMBER(UI::Drawing::TextureRenderCore_Func::loadGfxFile, DAT_TextureRenderCoreObject::ptr)(
                    s_frontend_combat2_tgx_005a2010);
            }
            MACRO_CALL(OpenSHC::UI::MenuViews::General_Func::LoadTGX_shc_back)();
            int const borderHeight = DAT_WindowAndDirectDraw::instance.mainMenuBorderHeight;
            int const borderWidth = DAT_WindowAndDirectDraw::instance.mainMenuBorderWidth;
            Menu* const menu = DAT_MenuHandlerState::instance.currentMenu;
            menu->xPosition = borderWidth;
            menu->yPosition = borderHeight;
            DAT_MenuHandlerState::instance.x = borderWidth;
            DAT_MenuHandlerState::instance.y = borderHeight;
            MACRO_CALL_MEMBER(Text::UserTextHandler_Func::resetToTextIndex, DAT_UserTextHandlerState::ptr)(
                Text::TAIT_UNKNOWN);
            MACRO_CALL_MEMBER(Map::TileMapState_Func::setupAllMapSections, DAT_TileMapState::ptr)();
            INT_00b95b64::instance = 0;
            DAT_GameCore::instance.activeMenuTab.tabType = DAT_MapMissionType::instance != 0;
        }

    }
}
}
