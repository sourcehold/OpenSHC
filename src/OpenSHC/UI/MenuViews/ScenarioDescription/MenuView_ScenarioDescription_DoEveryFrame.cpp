#include "../ScenarioDescription.func.hpp"

#include "OpenSHC/Audio/MSS/SoundSystem.func.hpp"
#include "OpenSHC/Input/MouseState.func.hpp"
#include "OpenSHC/Text/FontSizeClass.func.hpp"
#include "OpenSHC/Text/TextManager.func.hpp"
#include "OpenSHC/UI/Drawing.func.hpp"
#include "OpenSHC/UI/Drawing/TextureRenderCore.func.hpp"
#include "OpenSHC/UI/Helpers.func.hpp"
#include "OpenSHC/DE/SHCDE/eGM.hpp"
#include "OpenSHC/DE/SHCDE/eTextSections.hpp"
#include "OpenSHC/Game/GameMode2.hpp"
#include "OpenSHC/Rendering/Colors/ColorsEnum.hpp"
#include "OpenSHC/Rendering/Enums/RenderTarget.hpp"
#include "OpenSHC/Text/TextAlignment.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/COL_BLACK.hpp"
#include "OpenSHC/Globals/DAT_00ed2794.hpp"
#include "OpenSHC/Globals/DAT_00ed2798.hpp"
#include "OpenSHC/Globals/DAT_ARRAY_00ed26d0.hpp"
#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_MissionDefinedData.hpp"
#include "OpenSHC/Globals/DAT_MouseState.hpp"
#include "OpenSHC/Globals/DAT_SoundSystemState.hpp"
#include "OpenSHC/Globals/DAT_TextManagerObject.hpp"
#include "OpenSHC/Globals/DAT_TextureRenderCoreObject.hpp"
#include "OpenSHC/Globals/DAT_WindowAndDirectDraw.hpp"
#include "OpenSHC/Globals/INT_00ed27bc.hpp"
#include "OpenSHC/Globals/INT_00ed3130.hpp"
#include "OpenSHC/Globals/INT_00ed3134.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuViews {

        using DE::SHCDE::eTextSections;

        // FUNCTION: STRONGHOLDCRUSADER 0x004DD350
        void ScenarioDescription::MenuView_ScenarioDescription_DoEveryFrame()
        {
            int textOffset = 0;
            // bit 0: the animation clock has been started
            if (!(INT_00ed3134::instance & 1U)) {
                INT_00ed3134::instance |= 1;
                INT_00ed3130::instance = timeGetTime();
            }
            DWORD const now = timeGetTime();
            if (!MACRO_CALL(UI::Helpers_Func::TicksSinceCounterStart)()) {
                return;
            }
            MACRO_CALL(UI::Helpers_Func::ColorEntireScreen)(COL_BLACK::instance.shortValue);
            MACRO_CALL(UI::Drawing_Func::DrawOuterMenuBorder)();
            MACRO_CALL(UI::Drawing_Func::RenderGfxHelperUnk)(0, 0, 0);
            // the mission speech starts 1.5 seconds after the view was opened (MenuView_ScenarioDescription_Prepare
            // stores the time in DAT_00ed2794)
            if (DAT_00ed2794::instance && (int)(now - DAT_00ed2794::instance) > 1500) {
                int const missionIndex = DAT_GameCore::instance.missionNumber1to20 - 1;
                DAT_00ed2794::instance = 0;
                if (missionIndex < countof(DAT_MissionDefinedData::instance.MissionSpeechFileNames)) {
                    MACRO_CALL_MEMBER(Audio::MSS::SoundSystem_Func::playSoundOnStream3Unk, DAT_SoundSystemState::ptr)(
                        DAT_MissionDefinedData::instance.MissionSpeechFileNames[missionIndex], 1);
                }
            }
            // the picture animates at four frames a second and starts again after 15 seconds
            int frame = (now - INT_00ed3130::instance) / 250;
            if (frame >= 60) {
                frame = 0;
                INT_00ed3130::instance = timeGetTime();
            }
            if (frame < countof(DAT_MissionDefinedData::instance.ScenarioDescriptionSpriteIDs)) {
                MACRO_CALL(UI::Drawing_Func::RenderGfxHelperUnk)(
                    DAT_MissionDefinedData::instance.ScenarioDescriptionSpriteIDs[frame] + 1, 0, 0);
            }
            // INT_00ed27bc is 1 while the whole briefing is shown ("View Briefing" pressed, cleared by button 11)
            if (INT_00ed27bc::instance == 1) {
                DAT_TextManagerObject::instance.field_0x24 = 1;
                // "Briefing"
                MACRO_CALL_MEMBER(Text::TextManager_Func::renderTextToScreen, DAT_TextManagerObject::ptr)(
                    MACRO_CALL_MEMBER(Text::TextManager_Func::getTextStringInGroupAtOffset, DAT_TextManagerObject::ptr)(
                        DE::SHCDE::TEXT_MISSION_BUTTONS, 6),
                    DAT_WindowAndDirectDraw::instance.mainMenuBorderWidth + 30,
                    DAT_WindowAndDirectDraw::instance.mainMenuBorderHeight + 50, Text::TTA_LEFT,
                    OpenSHC::Rendering::Colors::COL_CCFAFF, 17, FALSE, 0);
                textOffset = 40;
            } else {
                if (DAT_00ed2798::instance == UI::Enums::SDP_BRIEFING) {
                    int const objectivesBottom = MACRO_CALL(UI::Drawing_Func::RenderMissionObjectivesUnk)();
                    textOffset = objectivesBottom - DAT_WindowAndDirectDraw::instance.mainMenuBorderHeight - 30;
                }
                if (DAT_00ed2798::instance == UI::Enums::SDP_OBJECTIVES) {
                    MACRO_CALL(UI::Drawing_Func::RenderMissionObjectivesUnk)();
                    return;
                }
                if (DAT_00ed2798::instance == UI::Enums::SDP_HINTS) {
                    int const mission = DAT_GameCore::instance.missionNumber1to20;
                    int hintCount;
                    eTextSections hintSection;
                    if (DAT_GameCore::instance.gameMode_2 == Game::GM_ECONOMIC_CAMPAIGN_SH1) {
                        // the economic missions are numbered 33 to 37
                        hintSection = (eTextSections)(DE::SHCDE::TEXT_ECO1_HINTS + mission - 33);
                        hintCount = DAT_MissionDefinedData::instance.field_0xae4[mission - 33];
                    } else {
                        hintCount = DAT_MissionDefinedData::instance.MissionHintCounts[mission - 1];
                        // four text sections per mission: story, briefing, objectives, hints
                        hintSection = (eTextSections)(DE::SHCDE::TEXT_MISSION1_HINTS + (mission - 1) * 4);
                    }
                    int y = DAT_WindowAndDirectDraw::instance.mainMenuBorderHeight + 50;
                    DAT_TextManagerObject::instance.field_0x24 = 1;
                    MACRO_CALL_MEMBER(Text::TextManager_Func::renderText2, DAT_TextManagerObject::ptr)(
                        DE::SHCDE::TEXT_HINTS, 1, DAT_WindowAndDirectDraw::instance.mainMenuBorderWidth + 30, y,
                        Text::TTA_LEFT, OpenSHC::Rendering::Colors::COL_CCFAFF, 17, FALSE);
                    y += 30;
                    MACRO_CALL_MEMBER(Text::TextManager_Func::renderMultilineText2Unk, DAT_TextManagerObject::ptr)(
                        hintSection, 1, DAT_WindowAndDirectDraw::instance.mainMenuBorderWidth + 40, y, 720,
                        OpenSHC::Rendering::Colors::COL_C2F0EB, 18);
                    y += DAT_TextManagerObject::instance.field_0x4 + 30;
                    if (hintCount > 0) {
                        DAT_TextManagerObject::instance.field_0x24 = 1;
                        // "Hints"
                        if (hintCount == 1) {
                            MACRO_CALL_MEMBER(Text::TextManager_Func::renderText2, DAT_TextManagerObject::ptr)(
                                DE::SHCDE::TEXT_HINTS, 3, DAT_WindowAndDirectDraw::instance.mainMenuBorderWidth + 30, y,
                                Text::TTA_LEFT, OpenSHC::Rendering::Colors::COL_CCFAFF, 17, FALSE);
                        } else if (hintCount > 1) {
                            MACRO_CALL_MEMBER(Text::TextManager_Func::renderText2, DAT_TextManagerObject::ptr)(
                                DE::SHCDE::TEXT_HINTS, 2, DAT_WindowAndDirectDraw::instance.mainMenuBorderWidth + 30, y,
                                Text::TTA_LEFT, OpenSHC::Rendering::Colors::COL_CCFAFF, 17, FALSE);
                        }
                        y += 30;
                        for (int i = 0; i < hintCount; i++) {
                            DAT_TextureRenderCoreObject::instance.drawBufferChoiceValue
                                = OpenSHC::Rendering::Enums::RT_SCREEN_MENU;
                            MACRO_CALL_MEMBER(UI::Drawing::TextureRenderCore_Func::renderGM,
                                DAT_TextureRenderCoreObject::ptr)(DE::SHCDE::GM_INTERFACE_ICONS3, 20,
                                DAT_WindowAndDirectDraw::instance.mainMenuBorderWidth + 40, y - 2);
                            int const textX = DAT_WindowAndDirectDraw::instance.mainMenuBorderWidth + 65;
                            DAT_TextureRenderCoreObject::instance.drawBufferChoiceValue
                                = OpenSHC::Rendering::Enums::RT_MAP_GAME;
                            if (DAT_GameState::instance.mapAndTime.hintRevealed[i] == 0) {
                                // "Click to reveal a hint"
                                MACRO_CALL_MEMBER(
                                    Text::TextManager_Func::renderTextToScreen, DAT_TextManagerObject::ptr)(
                                    MACRO_CALL_MEMBER(Text::TextManager_Func::getTextStringInGroupAtOffset,
                                        DAT_TextManagerObject::ptr)(DE::SHCDE::TEXT_HINTS, 4),
                                    textX, y, Text::TTA_LEFT, OpenSHC::Rendering::Colors::COL_C2F0EB, 18, FALSE, 0);
                                if (DAT_MouseState::instance.draggingStopped
                                    && MACRO_CALL_MEMBER(Input::MouseState_Func::isMouseInsideBox, DAT_MouseState::ptr)(
                                        DAT_WindowAndDirectDraw::instance.mainMenuBorderWidth + 40, y - 2, 19, 19)) {
                                    DAT_GameState::instance.mapAndTime.hintRevealed[i] = 1;
                                }
                                break;
                            }
                            MACRO_CALL_MEMBER(
                                Text::TextManager_Func::renderMultilineText2Unk, DAT_TextManagerObject::ptr)(
                                hintSection, i + 2, textX, y, 695, OpenSHC::Rendering::Colors::COL_C2F0EB, 18);
                            y += DAT_TextManagerObject::instance.field_0x4;
                        }
                    }
                }
                if (DAT_00ed2798::instance != UI::Enums::SDP_BRIEFING) {
                    return;
                }
            }
            eTextSections briefingSection;
            int briefingIndex;
            if (DAT_GameCore::instance.gameMode_2 == Game::GM_ECONOMIC_CAMPAIGN_SH1) {
                briefingSection = DE::SHCDE::TEXT_ECO_MISSION_BRIEFINGS;
                briefingIndex = DAT_GameCore::instance.missionNumber1to20 - 32;
            } else {
                briefingSection = (eTextSections)(DE::SHCDE::TEXT_MISSION1_BRIEFING
                    + (DAT_GameCore::instance.missionNumber1to20 - 1) * 4 + DAT_00ed2798::instance);
                briefingIndex = 1;
            }
            int const height = MACRO_CALL_MEMBER(Text::FontSizeClass_Func::renderMultilineTextUnk,
                &DAT_TextManagerObject::instance.fontSizeClassArray[18])(
                MACRO_CALL_MEMBER(Text::TextManager_Func::getTextStringInGroupAtOffset, DAT_TextManagerObject::ptr)(
                    briefingSection, briefingIndex),
                0, 0, 720, 0, 0, 1);
            if (height + 50 + textOffset > 420 && INT_00ed27bc::instance != 1) {
                // the briefing does not fit: MenuItemRenderFunction_ScenarioDescription_Main then shows the "View
                // Briefing" button (slot 0 of the hotspot marker array is used for this flag)
                DAT_ARRAY_00ed26d0::instance[0].y = 1;
                return;
            }
            MACRO_CALL_MEMBER(Text::TextManager_Func::renderMultilineText5Unk, DAT_TextManagerObject::ptr)(
                MACRO_CALL_MEMBER(Text::TextManager_Func::getTextStringInGroupAtOffset, DAT_TextManagerObject::ptr)(
                    briefingSection, briefingIndex),
                DAT_WindowAndDirectDraw::instance.mainMenuBorderWidth + 40,
                DAT_WindowAndDirectDraw::instance.mainMenuBorderHeight + 50 + textOffset, 720,
                OpenSHC::Rendering::Colors::COL_C2F0EB, 18, 0);
        }

    }
}
}
