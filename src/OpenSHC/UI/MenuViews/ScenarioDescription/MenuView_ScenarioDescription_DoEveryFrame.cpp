#include "../ScenarioDescription.func.hpp"

#include "OpenSHC/Audio/mss/SoundSystem.func.hpp"
#include "OpenSHC/Input/MouseState.func.hpp"
#include "OpenSHC/Text/FontSizeClass.func.hpp"
#include "OpenSHC/Text/TextManager.func.hpp"
#include "OpenSHC/UI/Drawing.func.hpp"
#include "OpenSHC/UI/Drawing/TextureRenderCore.func.hpp"
#include "OpenSHC/UI/MenuViews/Campaign.func.hpp"
#include "OpenSHC/UI/MenuViews/General.func.hpp"
#include "OpenSHC/Util/Timing.func.hpp"
#include "OpenSHC/DE/SHCDE/eGM.hpp"
#include "OpenSHC/DE/SHCDE/eTextSections.hpp"
#include "OpenSHC/Game/GameMode2.hpp"
#include "OpenSHC/Rendering/Colors/BGR24.hpp"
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

        using DE::SHCDE::eGM;
        using DE::SHCDE::eTextSections;
        using Game::GameMode2;
        using OpenSHC::Rendering::Colors::BGR24;
        using OpenSHC::Rendering::Enums::RenderTarget;
        using Text::TextAlignment;
        using WindowsHelper::Enums::BOOLEnum;

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004DD6E0
        // FUNCTION: STRONGHOLDCRUSADER 0x004DD350
        void ScenarioDescription::MenuView_ScenarioDescription_DoEveryFrame()
        {
            int textOffset = 0;
            if (!(INT_00ed3134 & 1U)) {
                INT_00ed3134 |= 1;
                INT_00ed3130 = timeGetTime();
            }
            DWORD const now = timeGetTime();
            if (!OpenSHC::Util::Timing::TicksSinceCounterStart()) {
                return;
            }
            OpenSHC::UI::MenuViews::Campaign::ColorEntireScreen(COL_BLACK.shortValue);
            OpenSHC::UI::MenuViews::General::DrawOuterMenuBorder();
            OpenSHC::UI::MenuViews::Campaign::RenderLoadedGfxInMenuArea(0, 0, 0);
            if (DAT_00ed2794 && (int)(now - DAT_00ed2794) > 1500) {
                int const missionIndex = DAT_GameCore.missionNumber1to20 - 1;
                DAT_00ed2794 = 0;
                if (missionIndex < 20) {
                    DAT_SoundSystemState.playSoundOnSpeechStream1(
                        DAT_MissionDefinedData.MissionSpeechFileNames[missionIndex], 1);
                }
            }
            int frame = (now - INT_00ed3130) / 250;
            if (frame >= 60) {
                frame = 0;
                INT_00ed3130 = timeGetTime();
            }
            if (frame < 26) {
                OpenSHC::UI::MenuViews::Campaign::RenderLoadedGfxInMenuArea(
                    DAT_MissionDefinedData.ScenarioDescriptionSpriteIDs[frame] + 1, 0, 0);
            }
            if (INT_00ed27bc == 1) {
                int const y = DAT_WindowAndDirectDraw.mainMenuBorderHeight + 50;
                int const x = DAT_WindowAndDirectDraw.mainMenuBorderWidth + 30;
                DAT_TextManagerObject.firstCharIconEnabled = 1;
                // "Briefing"
                DAT_TextManagerObject.renderTextToScreen(
                    DAT_TextManagerObject.getTextStringInGroupAtOffset(DE::SHCDE::TEXT_MISSION_BUTTONS, 6), x, y,
                    Text::TTA_LEFT, Rendering::Colors::COL_CCFAFF, 17, FALSE, 0);
                textOffset = 40;
            } else {
                if (DAT_00ed2798 == UI::Enums::SDP_BRIEFING) {
                    textOffset = OpenSHC::UI::MenuViews::ScenarioDescription::RenderMissionObjectives()
                        - DAT_WindowAndDirectDraw.mainMenuBorderHeight - 30;
                }
                if (DAT_00ed2798 == UI::Enums::SDP_OBJECTIVES) {
                    OpenSHC::UI::MenuViews::ScenarioDescription::RenderMissionObjectives();
                    return;
                }
                if (DAT_00ed2798 == UI::Enums::SDP_HINTS) {
                    int const mission = DAT_GameCore.missionNumber1to20;
                    int hintCount;
                    eTextSections hintSection;
                    if (DAT_GameCore.gameMode_2 == Game::GM_ECONOMIC_CAMPAIGN_SH1) {
                        hintSection = (eTextSections)(mission + DE::SHCDE::TEXT_MISSION15_HINTS);
                        // one entry per economic mission (33 .. 37)
                        hintCount = DAT_MissionDefinedData.economicMissionHintCounts[mission - 33];
                    } else {
                        hintCount = DAT_MissionDefinedData.MissionHintCounts[mission - 1];
                        hintSection
                            = (eTextSections)(mission * 4 + (DE::SHCDE::TEXT_TUTORIAL_BUTTONS | DE::SHCDE::TEXT_GOODS));
                    }
                    int y = DAT_WindowAndDirectDraw.mainMenuBorderHeight + 50;
                    DAT_TextManagerObject.firstCharIconEnabled = 1;
                    DAT_TextManagerObject.renderTextFromTextGroupNoBlend(DE::SHCDE::TEXT_HINTS, 1,
                        DAT_WindowAndDirectDraw.mainMenuBorderWidth + 30, y, Text::TTA_LEFT,
                        Rendering::Colors::COL_CCFAFF, 17, FALSE);
                    y += 30;
                    DAT_TextManagerObject.renderMultilineTextFromTextGroupNoBlend(hintSection, 1,
                        DAT_WindowAndDirectDraw.mainMenuBorderWidth + 40, y, 720, Rendering::Colors::COL_C2F0EB, 18);
                    y += DAT_TextManagerObject.lastMultilineTextHeight + 30;
                    if (hintCount > 0) {
                        DAT_TextManagerObject.firstCharIconEnabled = 1;
                        // "Hints"
                        if (hintCount == 1) {
                            DAT_TextManagerObject.renderTextFromTextGroupNoBlend(DE::SHCDE::TEXT_HINTS, 3,
                                DAT_WindowAndDirectDraw.mainMenuBorderWidth + 30, y, Text::TTA_LEFT,
                                Rendering::Colors::COL_CCFAFF, 17, FALSE);
                        } else if (hintCount > 1) {
                            DAT_TextManagerObject.renderTextFromTextGroupNoBlend(DE::SHCDE::TEXT_HINTS, 2,
                                DAT_WindowAndDirectDraw.mainMenuBorderWidth + 30, y, Text::TTA_LEFT,
                                Rendering::Colors::COL_CCFAFF, 17, FALSE);
                        }
                        y += 30;
                        for (int i = 0; i < hintCount; i++) {
                            DAT_TextureRenderCoreObject.drawBufferChoiceValue
                                = OpenSHC::Rendering::Enums::RT_SCREEN_MENU;
                            DAT_TextureRenderCoreObject.renderGM(DE::SHCDE::GM_INTERFACE_ICONS3, 20,
                                DAT_WindowAndDirectDraw.mainMenuBorderWidth + 40, y - 2);
                            DAT_TextureRenderCoreObject.drawBufferChoiceValue = OpenSHC::Rendering::Enums::RT_MAP_GAME;
                            if (DAT_GameState.mapAndTime.hintRevealed[i] == 0) {
                                int const textX = DAT_WindowAndDirectDraw.mainMenuBorderWidth + 65;
                                // "Click to reveal a hint"
                                DAT_TextManagerObject.renderTextToScreen(
                                    DAT_TextManagerObject.getTextStringInGroupAtOffset(DE::SHCDE::TEXT_HINTS, 4), textX,
                                    y, Text::TTA_LEFT, Rendering::Colors::COL_C2F0EB, 18, FALSE, 0);
                                if (DAT_MouseState.draggingStopped
                                    && DAT_MouseState.isMouseInsideBox(
                                        DAT_WindowAndDirectDraw.mainMenuBorderWidth + 40, y - 2, 19, 19)) {
                                    DAT_GameState.mapAndTime.hintRevealed[i] = 1;
                                }
                                break;
                            }
                            DAT_TextManagerObject.renderMultilineTextFromTextGroupNoBlend(hintSection, i + 2,
                                DAT_WindowAndDirectDraw.mainMenuBorderWidth + 65, y, 695, Rendering::Colors::COL_C2F0EB,
                                18);
                            y += DAT_TextManagerObject.lastMultilineTextHeight;
                        }
                    }
                }
                if (DAT_00ed2798 != UI::Enums::SDP_BRIEFING) {
                    return;
                }
            }
            eTextSections briefingSection;
            int briefingIndex;
            if (DAT_GameCore.gameMode_2 == Game::GM_ECONOMIC_CAMPAIGN_SH1) {
                briefingSection = DE::SHCDE::TEXT_ECO_MISSION_BRIEFINGS;
                briefingIndex = DAT_GameCore.missionNumber1to20 - 32;
            } else {
                briefingSection = (eTextSections)(DAT_00ed2798 + 96 + DAT_GameCore.missionNumber1to20 * 4);
                briefingIndex = 1;
            }
            int const height = DAT_TextManagerObject.fontSizeClassArray[18].renderOrMeasureMultilineText(
                DAT_TextManagerObject.getTextStringInGroupAtOffset(briefingSection, briefingIndex), 0, 0, 720, 0, 0, 1);
            if (height + 50 + textOffset > 420 && INT_00ed27bc != 1) {
                DAT_ARRAY_00ed26d0[0].y = 1;
                return;
            }
            int const textY = DAT_WindowAndDirectDraw.mainMenuBorderHeight + 50 + textOffset;
            DAT_TextManagerObject.renderMultilineText(
                DAT_TextManagerObject.getTextStringInGroupAtOffset(briefingSection, briefingIndex),
                DAT_WindowAndDirectDraw.mainMenuBorderWidth + 40, textY, 720, Rendering::Colors::COL_C2F0EB, 18, 0);
        }

    }
}
}
