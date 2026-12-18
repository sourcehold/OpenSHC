#include "../ScenarioDescription.func.hpp"

#include "OpenSHC/Map/MapPropertiesState.func.hpp"
#include "OpenSHC/Rendering.func.hpp"
#include "OpenSHC/UI/Drawing/TextureRenderCore.func.hpp"
#include "OpenSHC/UI/MenuItems/ScenarioDescription.func.hpp"
#include "OpenSHC/UI/MenuModalComposition.func.hpp"
#include "OpenSHC/UI/MenuViews/General.func.hpp"
#include "OpenSHC/Util/Timing.func.hpp"
#include "OpenSHC/Game/GameMode2.hpp"
#include "OpenSHC/Game/ScenarioEvents/InGameEventExtra.hpp"
#include "OpenSHC/UI/Enums/MenuModalType.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"
#include "OpenSHC/string-literals.hpp"

#include "OpenSHC/Globals/DAT_00ed2794.hpp"
#include "OpenSHC/Globals/DAT_00ed2798.hpp"
#include "OpenSHC/Globals/DAT_ARRAY_00ed26d0.hpp"
#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_MapPropertiesState.hpp"
#include "OpenSHC/Globals/DAT_MenuModalComposition2.hpp"
#include "OpenSHC/Globals/DAT_MenuView_TriggerPrepare.hpp"
#include "OpenSHC/Globals/DAT_MouseState.hpp"
#include "OpenSHC/Globals/DAT_TextureRenderCoreObject.hpp"
#include "OpenSHC/Globals/DAT_VideoBikQueue.hpp"
#include "OpenSHC/Globals/INT_00eb0b24.hpp"
#include "OpenSHC/Globals/INT_00ed27bc.hpp"
#include "OpenSHC/Globals/INT_00ed27c4.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuViews {

        // FUNCTION: STRONGHOLDCRUSADER 0x004DD100
        void ScenarioDescription::MenuView_ScenarioDescription_Prepare()
        {
            DAT_GameCore::instance.currentlyInGameUnk_0xa4 = FALSE;
            DAT_TextureRenderCoreObject::instance.totalLoadedGfx = 0;
            // "briefing_screen_background.tgx"
            MACRO_CALL_MEMBER(UI::Drawing::TextureRenderCore_Func::loadGfxFile, DAT_TextureRenderCoreObject::ptr)(
                s_briefing_screen_background_tgx_005ab5b4);
            // "briefing_back0.tgx"
            MACRO_CALL_MEMBER(UI::Drawing::TextureRenderCore_Func::loadGfxFile, DAT_TextureRenderCoreObject::ptr)(
                s_briefing_back0_tgx_005ab5a0);
            // "briefing_back1.tgx"
            MACRO_CALL_MEMBER(UI::Drawing::TextureRenderCore_Func::loadGfxFile, DAT_TextureRenderCoreObject::ptr)(
                s_briefing_back1_tgx_005ab58c);
            // "briefing_back2.tgx"
            MACRO_CALL_MEMBER(UI::Drawing::TextureRenderCore_Func::loadGfxFile, DAT_TextureRenderCoreObject::ptr)(
                s_briefing_back2_tgx_005ab578);
            // "briefing_back3.tgx"
            MACRO_CALL_MEMBER(UI::Drawing::TextureRenderCore_Func::loadGfxFile, DAT_TextureRenderCoreObject::ptr)(
                s_briefing_back3_tgx_005ab564);
            // "briefing_back4.tgx"
            MACRO_CALL_MEMBER(UI::Drawing::TextureRenderCore_Func::loadGfxFile, DAT_TextureRenderCoreObject::ptr)(
                s_briefing_back4_tgx_005ab550);
            // "briefing_back5.tgx"
            MACRO_CALL_MEMBER(UI::Drawing::TextureRenderCore_Func::loadGfxFile, DAT_TextureRenderCoreObject::ptr)(
                s_briefing_back5_tgx_005ab53c);
            // "briefing_back6.tgx"
            MACRO_CALL_MEMBER(UI::Drawing::TextureRenderCore_Func::loadGfxFile, DAT_TextureRenderCoreObject::ptr)(
                s_briefing_back6_tgx_005ab528);
            // "briefing_back7.tgx"
            MACRO_CALL_MEMBER(UI::Drawing::TextureRenderCore_Func::loadGfxFile, DAT_TextureRenderCoreObject::ptr)(
                s_briefing_back7_tgx_005ab514);
            // "briefing_back8.tgx"
            MACRO_CALL_MEMBER(UI::Drawing::TextureRenderCore_Func::loadGfxFile, DAT_TextureRenderCoreObject::ptr)(
                s_briefing_back8_tgx_005ab500);
            // "briefing_back9.tgx"
            MACRO_CALL_MEMBER(UI::Drawing::TextureRenderCore_Func::loadGfxFile, DAT_TextureRenderCoreObject::ptr)(
                s_briefing_back9_tgx_005ab4ec);
            // "briefing_back10.tgx"
            MACRO_CALL_MEMBER(UI::Drawing::TextureRenderCore_Func::loadGfxFile, DAT_TextureRenderCoreObject::ptr)(
                s_briefing_back10_tgx_005ab4d8);
            // "briefing_back11.tgx"
            MACRO_CALL_MEMBER(UI::Drawing::TextureRenderCore_Func::loadGfxFile, DAT_TextureRenderCoreObject::ptr)(
                s_briefing_back11_tgx_005ab4c4);
            // "briefing_back12.tgx"
            MACRO_CALL_MEMBER(UI::Drawing::TextureRenderCore_Func::loadGfxFile, DAT_TextureRenderCoreObject::ptr)(
                s_briefing_back12_tgx_005ab4b0);
            if (DAT_MenuView_TriggerPrepare::instance != 2) {
                if (DAT_GameCore::instance.gameMode_2 == Game::GM_CAMPAIGN_MISSION) {
                    DAT_00ed2798::instance = UI::Enums::SDP_BRIEFING;
                } else {
                    DAT_00ed2798::instance = UI::Enums::SDP_OBJECTIVES;
                    if (DAT_GameCore::instance.gameMode_2 == Game::GM_ECONOMIC_CAMPAIGN_SH1) {
                        DAT_00ed2798::instance = UI::Enums::SDP_BRIEFING;
                    }
                }
            }
            if (DAT_MenuModalComposition2::instance.activeModalDialogID == UI::Enums::MMT_DISPLAY_AI_LORD_MESSAGE) {
                MACRO_CALL_MEMBER(UI::MenuModalComposition_Func::activateModalDialog, DAT_MenuModalComposition2::ptr)(
                    UI::Enums::MMT_NONE, FALSE);
            }
            DAT_VideoBikQueue::instance.storedMessages_0x924 = 0;
            MACRO_CALL(OpenSHC::Util::Timing_Func::TicksStartCounter)();
            if (DAT_GameCore::instance.missionNumber1to20 <= 0) {
                DAT_GameCore::instance.missionNumber1to20 = 1;
            }
            if (!DAT_GameCore::instance.gameSuspended) {
                if (DAT_GameCore::instance.gameMode_2 != Game::GM_BUILDERUnk) {
                    MACRO_CALL_MEMBER(Map::MapPropertiesState_Func::loadMapSiegeHeaderForMissionIndex,
                        DAT_MapPropertiesState::ptr)(DAT_GameCore::instance.missionNumber1to20);
                }
                for (int event = 0; event < countof(DAT_MapPropertiesState::instance.SEC_EventsExtra); event++) {
                    for (int condition = 0;
                        condition < countof(DAT_MapPropertiesState::instance.SEC_EventsExtra[event].conditionIsTrue);
                        condition++) {
                        DAT_MapPropertiesState::instance.SEC_EventsExtra[event].conditionIsTrue[condition] = 0;
                    }
                }
                memset(DAT_GameState::instance.mapAndTime.hintRevealed, 0,
                    sizeof(DAT_GameState::instance.mapAndTime.hintRevealed));
            }
            if (DAT_GameCore::instance.gameMode_2 == Game::GM_CAMPAIGN_MISSION
                && !DAT_GameCore::instance.gameSuspended) {
                if (DAT_GameCore::instance.missionNumber1to20 < 4) {
                    DAT_GameState::instance.mapAndTime.difficulty = 1;
                } else {
                    DAT_GameState::instance.mapAndTime.difficulty = DAT_GameCore::instance.missionDifficulty;
                }
            }
            DAT_MouseState::instance.waitCursorToggle = FALSE;
            MACRO_CALL(OpenSHC::UI::MenuItems::ScenarioDescription_Func::ResetEventStatusUnk)();
            INT_00eb0b24::instance = 0;
            INT_00ed27c4::instance = 1;
            DAT_ARRAY_00ed26d0::instance[0].y = 0;
            INT_00ed27bc::instance = 0;
            DAT_00ed2794::instance = 0;
            if (DAT_MenuView_TriggerPrepare::instance != 2 && !DAT_GameCore::instance.gameSuspended) {
                DAT_00ed2794::instance = timeGetTime();
            }
            MACRO_CALL(OpenSHC::UI::MenuViews::General_Func::LoadTGX_shc_back)();
        }

    } // namespace MenuViews
} // namespace UI
} // namespace OpenSHC
