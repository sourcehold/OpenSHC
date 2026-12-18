#include "../Campaign.func.hpp"

#include "OpenSHC/OS.func.hpp"
#include "OpenSHC/Text/TextManager.func.hpp"
#include "OpenSHC/UI/Drawing/PencilRenderCore.func.hpp"
#include "OpenSHC/UI/Drawing/TextureRenderCore.func.hpp"
#include "OpenSHC/UI/GreatestLord.func.hpp"
#include "OpenSHC/UI/MenuItems/RankingGames.func.hpp"
#include "OpenSHC/DE/SHCDE/eGM.hpp"
#include "OpenSHC/DE/SHCDE/eTextSections.hpp"
#include "OpenSHC/IO/Graphics/GmID.hpp"
#include "OpenSHC/Rendering/Colors/ColorsEnum.hpp"
#include "OpenSHC/Rendering/Enums/RenderTarget.hpp"
#include "OpenSHC/Rendering/ScreenResolutionEnum.hpp"
#include "OpenSHC/Text/TextAlignment.hpp"
#include "OpenSHC/string-literals.hpp"

#include "OpenSHC/Globals/CHAR_00eb0e44.hpp"
#include "OpenSHC/Globals/COL_WHITE.hpp"
#include "OpenSHC/Globals/DAT_00eb9af8.hpp"
#include "OpenSHC/Globals/DAT_00ed3118.hpp"
#include "OpenSHC/Globals/DAT_BlendingDefinedData.hpp"
#include "OpenSHC/Globals/DAT_FinalResultsOrderByColumn.hpp"
#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_MenuHandlerState.hpp"
#include "OpenSHC/Globals/DAT_MissionDefinedData.hpp"
#include "OpenSHC/Globals/DAT_PencilRenderCore.hpp"
#include "OpenSHC/Globals/DAT_RenderingDefinedData.hpp"
#include "OpenSHC/Globals/DAT_TextManagerObject.hpp"
#include "OpenSHC/Globals/DAT_TextureRenderCoreObject.hpp"
#include "OpenSHC/Globals/DAT_WindowAndDirectDraw.hpp"
#include "OpenSHC/Globals/INT_00ec082c.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuViews {

        using OpenSHC::DE::SHCDE::eTextSections;

        // FUNCTION: STRONGHOLDCRUSADER 0x004D5810
        void Campaign::RenderGreatestLordScreen()
        {
            // one player counter for all the loops: the rows then take it over in the star loop's register, as in the
            // original (a counter per loop gets a slot of its own and loses the match)
            int player;
            // the tables, one entry per player slot (index 0 unused), as separate arrays: as one struct, the date
            // written into the statistic orders takes the address of all of them (the star loop then reads its count
            // each pass)
            int points[9];
            int stars[9];
            int overallOrder[9];
            int kills[9];
            int losses[9];
            int x;
            int columnOffset;
            if (DAT_WindowAndDirectDraw::instance.currentGameResolution == OpenSHC::Rendering::SRE_800x600) {
                x = DAT_MenuHandlerState::instance.x + 10;
                columnOffset = 58;
            } else {
                x = DAT_MenuHandlerState::instance.x - 102;
                columnOffset = 522;
            }
            int y = DAT_MenuHandlerState::instance.y;

            // slots 1-8 (slot 0 is unused); cleared in a loop, the zero would hold a callee-saved register from here to
            // the star loop and move the frame's pushes up to the top
            memset(&points[1], 0, sizeof(points) - sizeof(points[0]));
            for (player = 1; player < countof(DAT_GameSynchronyState::instance.finalResults.finalKillMatrix);
                ++player) {
                int killCount = 0;
                for (int victim = 1; victim < countof(DAT_GameSynchronyState::instance.finalResults.finalKillMatrix[0]);
                    ++victim) {
                    if (victim != player) {
                        killCount += DAT_GameSynchronyState::instance.finalResults.finalKillMatrix[player][victim];
                    }
                }
                kills[player] = killCount;
                int lossCount = 0;
                for (int killer = 0; killer < countof(DAT_GameSynchronyState::instance.finalResults.finalKillMatrix);
                    ++killer) {
                    if (killer != player) {
                        lossCount += DAT_GameSynchronyState::instance.finalResults.finalKillMatrix[killer][player];
                    }
                }
                losses[player] = lossCount;
            }
            memset(&stars[1], 0, sizeof(stars) - sizeof(stars[0]));
            {
                // player order per statistic, best first: 0 kills, 1 burned, 2 food, 3 gold, 4 population, 5 wood, 6
                // stone, 7 iron, 8 pitch, 9 unused, 10 losses, 11 weapons, 12 buildings lost, 13 troops, 14 received,
                // 15 sent (in a block of its own: the date text below then shares its slot, as in the original)
                int statOrder[16][9];
                for (player = 1; player < countof(overallOrder); ++player) {
                    overallOrder[player] = player;
                    for (int stat = 0; stat < countof(statOrder); ++stat) {
                        statOrder[stat][player] = player;
                    }
                }

                // bubble sort every order at once
                for (int pass = countof(overallOrder) - 1; pass > 0; --pass) {
                    for (int i = 1; i < pass; ++i) {
                        int const first = overallOrder[i];
                        int const firstScore
                            = MACRO_CALL(OpenSHC::UI::MenuItems::RankingGames_Func::ComputeSkMasterScore)(first);
                        int const second = overallOrder[i + 1];
                        int const secondScore
                            = MACRO_CALL(OpenSHC::UI::MenuItems::RankingGames_Func::ComputeSkMasterScore)(second);
                        if (firstScore < secondScore
                            || (firstScore == secondScore
                                && (DAT_GameSynchronyState::instance.finalResults.finalTimeAlive[first]
                                        < DAT_GameSynchronyState::instance.finalResults.finalTimeAlive[second]
                                    || (DAT_GameSynchronyState::instance.finalResults.finalTimeAlive[first]
                                            == DAT_GameSynchronyState::instance.finalResults.finalTimeAlive[second]
                                        && DAT_GameState::instance.mapAndTime.playerIsAlive[first]
                                            < DAT_GameState::instance.mapAndTime.playerIsAlive[second])))) {
                            overallOrder[i] = second;
                            overallOrder[i + 1] = first;
                        }

                        // the next entry read first: the other way round, the two swap registers
                        int next = statOrder[0][i + 1];
                        int current = statOrder[0][i];
                        if (kills[current] < kills[next]) {
                            statOrder[0][i] = next;
                            statOrder[0][i + 1] = current;
                        }
                        next = statOrder[10][i + 1];
                        current = statOrder[10][i];
                        if (losses[current] > losses[next]) {
                            statOrder[10][i] = next;
                            statOrder[10][i + 1] = current;
                        }
                        next = statOrder[1][i + 1];
                        current = statOrder[1][i];
                        if (DAT_GameSynchronyState::instance.finalResults.finalBuildingsBurned[current]
                            < DAT_GameSynchronyState::instance.finalResults.finalBuildingsBurned[next]) {
                            statOrder[1][i] = next;
                            statOrder[1][i + 1] = current;
                        }
                        next = statOrder[2][i + 1];
                        current = statOrder[2][i];
                        if (DAT_GameSynchronyState::instance.finalResults.finalFoodProduced[current]
                            < DAT_GameSynchronyState::instance.finalResults.finalFoodProduced[next]) {
                            statOrder[2][i] = next;
                            statOrder[2][i + 1] = current;
                        }
                        next = statOrder[3][i + 1];
                        current = statOrder[3][i];
                        if (DAT_GameSynchronyState::instance.finalResults.finalGold[current]
                            < DAT_GameSynchronyState::instance.finalResults.finalGold[next]) {
                            statOrder[3][i] = next;
                            statOrder[3][i + 1] = current;
                        }
                        next = statOrder[4][i + 1];
                        current = statOrder[4][i];
                        if (DAT_GameSynchronyState::instance.finalResults.finalMaxPopulation[current]
                            < DAT_GameSynchronyState::instance.finalResults.finalMaxPopulation[next]) {
                            statOrder[4][i] = next;
                            statOrder[4][i + 1] = current;
                        }
                        next = statOrder[5][i + 1];
                        current = statOrder[5][i];
                        if (DAT_GameSynchronyState::instance.finalResults.finalWoodProduced[current]
                            < DAT_GameSynchronyState::instance.finalResults.finalWoodProduced[next]) {
                            statOrder[5][i] = next;
                            statOrder[5][i + 1] = current;
                        }
                        next = statOrder[6][i + 1];
                        current = statOrder[6][i];
                        if (DAT_GameSynchronyState::instance.finalResults.finalStoneProduced[current]
                            < DAT_GameSynchronyState::instance.finalResults.finalStoneProduced[next]) {
                            statOrder[6][i] = next;
                            statOrder[6][i + 1] = current;
                        }
                        next = statOrder[7][i + 1];
                        current = statOrder[7][i];
                        if (DAT_GameSynchronyState::instance.finalResults.finalIronProduced[current]
                            < DAT_GameSynchronyState::instance.finalResults.finalIronProduced[next]) {
                            statOrder[7][i] = next;
                            statOrder[7][i + 1] = current;
                        }
                        next = statOrder[8][i + 1];
                        current = statOrder[8][i];
                        if (DAT_GameSynchronyState::instance.finalResults.finalPitchProduced[current]
                            < DAT_GameSynchronyState::instance.finalResults.finalPitchProduced[next]) {
                            statOrder[8][i] = next;
                            statOrder[8][i + 1] = current;
                        }
                        next = statOrder[11][i + 1];
                        current = statOrder[11][i];
                        if (DAT_GameSynchronyState::instance.finalResults.finalWeaponsProduced[current]
                            < DAT_GameSynchronyState::instance.finalResults.finalWeaponsProduced[next]) {
                            statOrder[11][i] = next;
                            statOrder[11][i + 1] = current;
                        }
                        next = statOrder[12][i + 1];
                        current = statOrder[12][i];
                        if (DAT_GameSynchronyState::instance.finalResults.finalBuidingsDestroyed[current]
                            > DAT_GameSynchronyState::instance.finalResults.finalBuidingsDestroyed[next]) {
                            statOrder[12][i] = next;
                            statOrder[12][i + 1] = current;
                        }
                        next = statOrder[13][i + 1];
                        current = statOrder[13][i];
                        if (DAT_GameSynchronyState::instance.finalResults.finalTroopsProduced[current]
                            < DAT_GameSynchronyState::instance.finalResults.finalTroopsProduced[next]) {
                            statOrder[13][i] = next;
                            statOrder[13][i + 1] = current;
                        }
                        next = statOrder[14][i + 1];
                        current = statOrder[14][i];
                        if (DAT_GameSynchronyState::instance.finalResults.finalGoodsRecieved[current]
                            < DAT_GameSynchronyState::instance.finalResults.finalGoodsRecieved[next]) {
                            statOrder[14][i] = next;
                            statOrder[14][i + 1] = current;
                        }
                        next = statOrder[15][i + 1];
                        current = statOrder[15][i];
                        if (DAT_GameSynchronyState::instance.finalResults.finalGoodsSent[current]
                            < DAT_GameSynchronyState::instance.finalResults.finalGoodsSent[next]) {
                            statOrder[15][i] = next;
                            statOrder[15][i + 1] = current;
                        }
                    }
                }

                // bonus points for the winner and for a clear lead in a statistic
                points[overallOrder[1]] += 3;
                if (kills[statOrder[0][1]] > 10 && kills[statOrder[0][1]] > kills[statOrder[0][2]] * 2) {
                    points[statOrder[0][1]] += 3;
                }
                int value = DAT_GameSynchronyState::instance.finalResults.finalBuildingsBurned[statOrder[1][1]];
                if (value > 2
                    && value
                        > DAT_GameSynchronyState::instance.finalResults.finalBuildingsBurned[statOrder[1][2]] * 2) {
                    points[statOrder[1][1]] += 2;
                }
                value = DAT_GameSynchronyState::instance.finalResults.finalFoodProduced[statOrder[2][1]];
                if (value > 50
                    && value > DAT_GameSynchronyState::instance.finalResults.finalFoodProduced[statOrder[2][2]] * 2) {
                    points[statOrder[2][1]] += 2;
                }
                value = DAT_GameSynchronyState::instance.finalResults.finalGold[statOrder[3][1]];
                if (value > 100
                    && value > DAT_GameSynchronyState::instance.finalResults.finalGold[statOrder[3][2]] * 2) {
                    points[statOrder[3][1]] += 3;
                }
                short const maxPopulation
                    = DAT_GameSynchronyState::instance.finalResults.finalMaxPopulation[statOrder[4][1]];
                if (maxPopulation > 24
                    && maxPopulation
                        > DAT_GameSynchronyState::instance.finalResults.finalMaxPopulation[statOrder[4][2]] * 2) {
                    // fixme: the original gives the population point to the player with the most kills
                    ++points[statOrder[0][1]];
                }
                value = DAT_GameSynchronyState::instance.finalResults.finalWoodProduced[statOrder[5][1]];
                if (value > 100
                    && value > DAT_GameSynchronyState::instance.finalResults.finalWoodProduced[statOrder[5][2]] * 2) {
                    ++points[statOrder[5][1]];
                }
                value = DAT_GameSynchronyState::instance.finalResults.finalStoneProduced[statOrder[6][1]];
                if (value > 50
                    && value > DAT_GameSynchronyState::instance.finalResults.finalStoneProduced[statOrder[6][2]] * 2) {
                    ++points[statOrder[6][1]];
                }
                value = DAT_GameSynchronyState::instance.finalResults.finalIronProduced[statOrder[7][1]];
                if (value > 10
                    && value > DAT_GameSynchronyState::instance.finalResults.finalIronProduced[statOrder[7][2]] * 2) {
                    ++points[statOrder[7][1]];
                }
                value = DAT_GameSynchronyState::instance.finalResults.finalPitchProduced[statOrder[8][1]];
                if (value > 20
                    && value > DAT_GameSynchronyState::instance.finalResults.finalPitchProduced[statOrder[8][2]] * 2) {
                    ++points[statOrder[8][1]];
                }
                value = DAT_GameSynchronyState::instance.finalResults.finalWeaponsProduced[statOrder[11][1]];
                if (value > 20
                    && value
                        > DAT_GameSynchronyState::instance.finalResults.finalWeaponsProduced[statOrder[11][2]] * 2) {
                    ++points[statOrder[11][1]];
                }

                // three points per star, at most five, and at most four unless player slot 1 took part
                int starLimitUnk = 0;
                if (DAT_GameSynchronyState::instance.finalResults.active[1]) {
                    starLimitUnk = 8;
                }
                for (player = 1; player < countof(stars); ++player) {
                    stars[player] = points[player] / 3;
                    if (stars[player] > 5) {
                        stars[player] = 5;
                    }
                    if (starLimitUnk < 4 && stars[player] == 5) {
                        stars[player] = 4;
                    }
                }

                DAT_TextureRenderCoreObject::instance.drawBufferChoiceValue = OpenSHC::Rendering::Enums::RT_SCREEN_MENU;
                if (DAT_WindowAndDirectDraw::instance.currentGameResolution == OpenSHC::Rendering::SRE_800x600) {
                    MACRO_CALL_MEMBER(OpenSHC::UI::Drawing::PencilRenderCore_Func::drawBlendedBlackBox,
                        DAT_PencilRenderCore::ptr)(DAT_MenuHandlerState::instance.x, DAT_MenuHandlerState::instance.y,
                        DAT_MenuHandlerState::instance.x + 800, DAT_MenuHandlerState::instance.y + 600, 16);
                    // "Greatest Lord"
                    MACRO_CALL_MEMBER(
                        OpenSHC::UI::Drawing::PencilRenderCore_Func::drawHeaderTextBanner, DAT_PencilRenderCore::ptr)(
                        OpenSHC::DE::SHCDE::TEXT_MP_RANK, 1, DAT_MenuHandlerState::instance.x + 40, y, 720, 720);
                } else {
                    MACRO_CALL_MEMBER(OpenSHC::UI::Drawing::PencilRenderCore_Func::drawBlendedBlackBox,
                        DAT_PencilRenderCore::ptr)(DAT_MenuHandlerState::instance.x - 112,
                        DAT_MenuHandlerState::instance.y - 84, DAT_MenuHandlerState::instance.x + 912,
                        DAT_MenuHandlerState::instance.y + 684, 16);
                    // "Greatest Lord"
                    MACRO_CALL_MEMBER(
                        OpenSHC::UI::Drawing::PencilRenderCore_Func::drawHeaderTextBanner, DAT_PencilRenderCore::ptr)(
                        OpenSHC::DE::SHCDE::TEXT_MP_RANK, 1, DAT_MenuHandlerState::instance.x - 104, y - 30, 1008, 0);
                    y += 20;
                }
                y += 190;
                DAT_TextureRenderCoreObject::instance.drawBufferChoiceValue = OpenSHC::Rendering::Enums::RT_MAP_GAME;
                // the icons' y, set again after each shown row (one computed inside the loop loses the match)
                int iconY = y - 18;
                for (int rank = 0; rank < countof(overallOrder) - 1; ++rank) {
                    switch (DAT_FinalResultsOrderByColumn::instance) {
                    case 0:
                        player = overallOrder[rank + 1];
                        break;
                    case 1:
                        player = statOrder[0][rank + 1];
                        break;
                    case 2:
                        player = statOrder[1][rank + 1];
                        break;
                    case 3:
                        player = statOrder[10][rank + 1];
                        break;
                    case 4:
                        player = statOrder[3][rank + 1];
                        break;
                    case 5:
                        player = statOrder[2][rank + 1];
                        break;
                    case 6:
                        player = statOrder[5][rank + 1];
                        break;
                    case 7:
                        player = statOrder[6][rank + 1];
                        break;
                    case 8:
                        player = statOrder[7][rank + 1];
                        break;
                    case 9:
                        player = statOrder[8][rank + 1];
                        break;
                    case 10:
                        player = statOrder[4][rank + 1];
                        break;
                    case 11:
                        player = statOrder[11][rank + 1];
                        break;
                    case 12:
                        player = statOrder[12][rank + 1];
                        break;
                    case 13:
                        player = statOrder[13][rank + 1];
                        break;
                    case 14:
                        player = statOrder[14][rank + 1];
                        break;
                    case 15:
                        player = statOrder[15][rank + 1];
                        break;
                    }
                    if (!DAT_GameSynchronyState::instance.finalResults.active[player]) {
                        continue;
                    }
                    char* const name = DAT_GameSynchronyState::instance.finalResults.names[player];
                    DAT_TextManagerObject::instance.field_0x30 = TRUE;
                    MACRO_CALL_MEMBER(OpenSHC::Text::TextManager_Func::renderMultilineText6Unk,
                        DAT_TextManagerObject::ptr)(name, x, y, 260,
                        DAT_RenderingDefinedData::instance
                            .ColorArray[DAT_BlendingDefinedData::instance.PlayerSlotUnitColor[player]],
                        0, 18, 0);
                    MACRO_CALL_MEMBER(OpenSHC::Text::TextManager_Func::computeTextWidth, DAT_TextManagerObject::ptr)(
                        name, 18);
                    DAT_TextureRenderCoreObject::instance.drawBufferChoiceValue
                        = OpenSHC::Rendering::Enums::RT_SCREEN_MENU;
                    int iconX = x;
                    if (DAT_GameState::instance.mapAndTime.playerIsAlive[player] != 0) {
                        MACRO_CALL_MEMBER(
                            OpenSHC::UI::Drawing::TextureRenderCore_Func::renderGM, DAT_TextureRenderCoreObject::ptr)(
                            OpenSHC::DE::SHCDE::GM_INTERFACE_ICONS3, 139, x, iconY - 2);
                        iconX = x + 22;
                    }
                    for (int star = 0; star < stars[player]; ++star) {
                        MACRO_CALL_MEMBER(
                            OpenSHC::UI::Drawing::TextureRenderCore_Func::renderGM, DAT_TextureRenderCoreObject::ptr)(
                            OpenSHC::DE::SHCDE::GM_INTERFACE_ICONS3, 139, iconX, iconY - 2);
                        iconX += 22;
                    }
                    for (int lord = 0; lord < DAT_GameSynchronyState::instance.finalResults.finalKilledLords[player];
                        ++lord) {
                        MACRO_CALL_MEMBER(
                            OpenSHC::UI::Drawing::TextureRenderCore_Func::renderGM, DAT_TextureRenderCoreObject::ptr)(
                            OpenSHC::DE::SHCDE::GM_INTERFACE_ICONS3, 138, iconX, iconY - 5);
                        iconX += 22;
                    }
                    if (DAT_GameSynchronyState::instance.finalResults.finalDateOfDeathInMonths[player] != 0) {
                        // "("
                        MACRO_CALL_MEMBER(OpenSHC::Text::TextManager_Func::renderTextToScreen,
                            DAT_TextManagerObject::ptr)(s_brace_close_005a2778, iconX + 8, iconY,
                            OpenSHC::Text::TTA_LEFT, OpenSHC::Rendering::Colors::COL_C2F0EB, 19, FALSE, 0);
                        MACRO_CALL_MEMBER(
                            OpenSHC::UI::Drawing::TextureRenderCore_Func::renderGM, DAT_TextureRenderCoreObject::ptr)(
                            OpenSHC::DE::SHCDE::GM_INTERFACE_ICONS2, 665, iconX + 14, iconY - 5);
                        MACRO_CALL_MEMBER(
                            OpenSHC::Text::TextManager_Func::renderTextToScreen, DAT_TextManagerObject::ptr)(
                            MACRO_CALL_MEMBER(OpenSHC::Text::TextManager_Func::getTextStringInGroupAtOffset,
                                DAT_TextManagerObject::ptr)(OpenSHC::DE::SHCDE::TEXT_MONTHS,
                                DAT_GameSynchronyState::instance.finalResults.finalDateOfDeathInMonths[player] % 12),
                            iconX + 28, iconY, OpenSHC::Text::TTA_LEFT, OpenSHC::Rendering::Colors::COL_C2F0EB, 19,
                            FALSE, 0);
                        iconX += 32;
                        MACRO_CALL_MEMBER(
                            OpenSHC::Text::TextManager_Func::renderNumberToScreen2, DAT_TextManagerObject::ptr)(
                            DAT_GameSynchronyState::instance.finalResults.finalDateOfDeathInMonths[player] / 12, iconX,
                            iconY, OpenSHC::Text::TTA_LEFT, OpenSHC::Rendering::Colors::COL_C2F0EB, 19, TRUE, 0);
                        // ")"
                        MACRO_CALL_MEMBER(OpenSHC::Text::TextManager_Func::renderTextToScreen,
                            DAT_TextManagerObject::ptr)(s_brace_open_005a2774, iconX, iconY, OpenSHC::Text::TTA_LEFT,
                            OpenSHC::Rendering::Colors::COL_C2F0EB, 19, TRUE, 0);
                    }
                    DAT_TextureRenderCoreObject::instance.drawBufferChoiceValue
                        = OpenSHC::Rendering::Enums::RT_MAP_GAME;
                    if (INT_00ec082c::instance == 0 || INT_00ec082c::instance == 2) {
                        MACRO_CALL_MEMBER(OpenSHC::Text::TextManager_Func::renderNumberToScreen2,
                            DAT_TextManagerObject::ptr)(kills[player], x + 279, y, OpenSHC::Text::TTA_CENTER,
                            OpenSHC::Rendering::Colors::COL_C2F0EB, 18, FALSE, 0);
                        MACRO_CALL_MEMBER(OpenSHC::Text::TextManager_Func::renderNumberToScreen2,
                            DAT_TextManagerObject::ptr)(losses[player], x + 337, y, OpenSHC::Text::TTA_CENTER,
                            OpenSHC::Rendering::Colors::COL_C2F0EB, 18, FALSE, 0);
                        MACRO_CALL_MEMBER(OpenSHC::Text::TextManager_Func::renderNumberToScreen2,
                            DAT_TextManagerObject::ptr)(DAT_GameSynchronyState::instance.finalResults.finalGold[player],
                            x + 395, y, OpenSHC::Text::TTA_CENTER, OpenSHC::Rendering::Colors::COL_C2F0EB, 18, FALSE,
                            0);
                        MACRO_CALL_MEMBER(
                            OpenSHC::Text::TextManager_Func::renderNumberToScreen2, DAT_TextManagerObject::ptr)(
                            DAT_GameSynchronyState::instance.finalResults.finalFoodProduced[player], x + 453, y,
                            OpenSHC::Text::TTA_CENTER, OpenSHC::Rendering::Colors::COL_C2F0EB, 18, FALSE, 0);
                        MACRO_CALL_MEMBER(
                            OpenSHC::Text::TextManager_Func::renderNumberToScreen2, DAT_TextManagerObject::ptr)(
                            DAT_GameSynchronyState::instance.finalResults.finalWoodProduced[player], x + 511, y,
                            OpenSHC::Text::TTA_CENTER, OpenSHC::Rendering::Colors::COL_C2F0EB, 18, FALSE, 0);
                        MACRO_CALL_MEMBER(
                            OpenSHC::Text::TextManager_Func::renderNumberToScreen2, DAT_TextManagerObject::ptr)(
                            DAT_GameSynchronyState::instance.finalResults.finalStoneProduced[player], x + 569, y,
                            OpenSHC::Text::TTA_CENTER, OpenSHC::Rendering::Colors::COL_C2F0EB, 18, FALSE, 0);
                        MACRO_CALL_MEMBER(
                            OpenSHC::Text::TextManager_Func::renderNumberToScreen2, DAT_TextManagerObject::ptr)(
                            DAT_GameSynchronyState::instance.finalResults.finalIronProduced[player], x + 627, y,
                            OpenSHC::Text::TTA_CENTER, OpenSHC::Rendering::Colors::COL_C2F0EB, 18, FALSE, 0);
                        MACRO_CALL_MEMBER(
                            OpenSHC::Text::TextManager_Func::renderNumberToScreen2, DAT_TextManagerObject::ptr)(
                            DAT_GameSynchronyState::instance.finalResults.finalPitchProduced[player], x + 685, y,
                            OpenSHC::Text::TTA_CENTER, OpenSHC::Rendering::Colors::COL_C2F0EB, 18, FALSE, 0);
                        MACRO_CALL_MEMBER(
                            OpenSHC::Text::TextManager_Func::renderNumberToScreen2, DAT_TextManagerObject::ptr)(
                            DAT_GameSynchronyState::instance.finalResults.finalWeaponsProduced[player], x + 743, y,
                            OpenSHC::Text::TTA_CENTER, OpenSHC::Rendering::Colors::COL_C2F0EB, 18, FALSE, 0);
                    }
                    if (INT_00ec082c::instance == 1 || INT_00ec082c::instance == 2) {
                        MACRO_CALL_MEMBER(
                            OpenSHC::Text::TextManager_Func::renderNumberToScreen2, DAT_TextManagerObject::ptr)(
                            DAT_GameSynchronyState::instance.finalResults.finalMaxPopulation[player],
                            columnOffset + 279 + x, y, OpenSHC::Text::TTA_CENTER,
                            OpenSHC::Rendering::Colors::COL_C2F0EB, 18, FALSE, 0);
                        DAT_TextureRenderCoreObject::instance.drawBufferChoiceValue
                            = OpenSHC::Rendering::Enums::RT_SCREEN_MENU;
                        MACRO_CALL_MEMBER(OpenSHC::UI::Drawing::TextureRenderCore_Func::renderGMWithAlphaMask,
                            DAT_TextureRenderCoreObject::ptr)(OpenSHC::IO::Graphics::GID_INTERFACE_ICONS_3,
                            DAT_GameSynchronyState::instance.finalResults.finalMaxGoodThings[player] * 6
                                - DAT_GameSynchronyState::instance.finalResults.finalMaxBadThings[player] + 140,
                            columnOffset + 330 + x, y, OpenSHC::IO::Graphics::GID_INTERFACE_ICONS_3, 176, 0);
                        DAT_TextureRenderCoreObject::instance.drawBufferChoiceValue
                            = OpenSHC::Rendering::Enums::RT_MAP_GAME;
                        MACRO_CALL_MEMBER(
                            OpenSHC::Text::TextManager_Func::renderNumberToScreen2, DAT_TextManagerObject::ptr)(
                            DAT_GameSynchronyState::instance.finalResults.finalBuildingsBurned[player],
                            columnOffset + 395 + x, y, OpenSHC::Text::TTA_CENTER,
                            OpenSHC::Rendering::Colors::COL_C2F0EB, 18, FALSE, 0);
                        MACRO_CALL_MEMBER(
                            OpenSHC::Text::TextManager_Func::renderNumberToScreen2, DAT_TextManagerObject::ptr)(
                            DAT_GameSynchronyState::instance.finalResults.finalBuidingsDestroyed[player],
                            columnOffset + 453 + x, y, OpenSHC::Text::TTA_CENTER,
                            OpenSHC::Rendering::Colors::COL_C2F0EB, 18, FALSE, 0);
                        if (INT_00ec082c::instance == 1) {
                            MACRO_CALL_MEMBER(
                                OpenSHC::Text::TextManager_Func::renderNumberToScreen2, DAT_TextManagerObject::ptr)(
                                DAT_GameSynchronyState::instance.finalResults.finalTroopsProduced[player],
                                columnOffset + 511 + x, y, OpenSHC::Text::TTA_CENTER,
                                OpenSHC::Rendering::Colors::COL_C2F0EB, 18, FALSE, 0);
                            MACRO_CALL_MEMBER(
                                OpenSHC::Text::TextManager_Func::renderNumberToScreen2, DAT_TextManagerObject::ptr)(
                                DAT_GameSynchronyState::instance.finalResults.finalGoodsRecieved[player],
                                columnOffset + 569 + x, y, OpenSHC::Text::TTA_CENTER,
                                OpenSHC::Rendering::Colors::COL_C2F0EB, 18, FALSE, 0);
                            MACRO_CALL_MEMBER(
                                OpenSHC::Text::TextManager_Func::renderNumberToScreen2, DAT_TextManagerObject::ptr)(
                                DAT_GameSynchronyState::instance.finalResults.finalGoodsSent[player],
                                columnOffset + 627 + x, y, OpenSHC::Text::TTA_CENTER,
                                OpenSHC::Rendering::Colors::COL_C2F0EB, 18, FALSE, 0);
                        }
                    }
                    if (INT_00ec082c::instance == 3) {
                        MACRO_CALL_MEMBER(
                            OpenSHC::Text::TextManager_Func::renderNumberToScreen2, DAT_TextManagerObject::ptr)(
                            DAT_GameSynchronyState::instance.finalResults.finalTroopsProduced[player], x + 511, y,
                            OpenSHC::Text::TTA_CENTER, OpenSHC::Rendering::Colors::COL_C2F0EB, 18, FALSE, 0);
                        MACRO_CALL_MEMBER(
                            OpenSHC::Text::TextManager_Func::renderNumberToScreen2, DAT_TextManagerObject::ptr)(
                            DAT_GameSynchronyState::instance.finalResults.finalGoodsRecieved[player], x + 569, y,
                            OpenSHC::Text::TTA_CENTER, OpenSHC::Rendering::Colors::COL_C2F0EB, 18, FALSE, 0);
                        MACRO_CALL_MEMBER(
                            OpenSHC::Text::TextManager_Func::renderNumberToScreen2, DAT_TextManagerObject::ptr)(
                            DAT_GameSynchronyState::instance.finalResults.finalGoodsSent[player], x + 627, y,
                            OpenSHC::Text::TTA_CENTER, OpenSHC::Rendering::Colors::COL_C2F0EB, 18, FALSE, 0);
                    }
                    y += 45;
                    iconY = y - 18;
                }
            }

            if (CHAR_00eb0e44::instance == '\0') {
                if (DAT_00eb9af8::instance == 0
                    && DAT_GameSynchronyState::instance.finalResults.tail.tail1.yearStart != 0) {
                    // the date text; 288 to 576 bytes put it in the statistic orders' slot, as in the original
                    char dateText[300];
                    // "%s %d - %s %d": the first month and year, then the last
                    MACRO_CALL(OpenSHC::OS_Func::_sprintf)(dateText, s__s__d____s__d_005aaf3c,
                        MACRO_CALL_MEMBER(OpenSHC::Text::TextManager_Func::getTextStringInGroupAtOffset,
                            DAT_TextManagerObject::ptr)(OpenSHC::DE::SHCDE::TEXT_MONTHS,
                            DAT_GameSynchronyState::instance.finalResults.tail.tail1.monthStart),
                        DAT_GameSynchronyState::instance.finalResults.tail.tail1.yearStart,
                        MACRO_CALL_MEMBER(OpenSHC::Text::TextManager_Func::getTextStringInGroupAtOffset,
                            DAT_TextManagerObject::ptr)(OpenSHC::DE::SHCDE::TEXT_MONTHS,
                            DAT_GameSynchronyState::instance.finalResults.tail.tail1.monthEnd),
                        DAT_GameSynchronyState::instance.finalResults.tail.tail1.yearEnd);
                    if (DAT_WindowAndDirectDraw::instance.currentGameResolution == OpenSHC::Rendering::SRE_800x600) {
                        MACRO_CALL_MEMBER(
                            OpenSHC::Text::TextManager_Func::renderTextToScreen, DAT_TextManagerObject::ptr)(
                            MACRO_CALL_MEMBER(OpenSHC::Text::TextManager_Func::getTextStringInGroupAtOffset,
                                DAT_TextManagerObject::ptr)((eTextSections)DAT_MissionDefinedData::instance
                                                                .GreatestLordTextEntries[DAT_00eb9af8::instance][0],
                                DAT_MissionDefinedData::instance.GreatestLordTextEntries[DAT_00eb9af8::instance][1]),
                            DAT_MenuHandlerState::instance.x + 457, DAT_MenuHandlerState::instance.y + 545,
                            OpenSHC::Text::TTA_CENTER, OpenSHC::Rendering::Colors::COL_CCFAFF, 17, FALSE, 0);
                        MACRO_CALL_MEMBER(
                            OpenSHC::Text::TextManager_Func::renderTextToScreen, DAT_TextManagerObject::ptr)(dateText,
                            DAT_MenuHandlerState::instance.x + 457, DAT_MenuHandlerState::instance.y + 575,
                            OpenSHC::Text::TTA_CENTER, OpenSHC::Rendering::Colors::COL_CCFAFF, 18, FALSE, 0);
                    } else {
                        MACRO_CALL_MEMBER(
                            OpenSHC::Text::TextManager_Func::renderTextToScreen, DAT_TextManagerObject::ptr)(
                            MACRO_CALL_MEMBER(OpenSHC::Text::TextManager_Func::getTextStringInGroupAtOffset,
                                DAT_TextManagerObject::ptr)((eTextSections)DAT_MissionDefinedData::instance
                                                                .GreatestLordTextEntries[DAT_00eb9af8::instance][0],
                                DAT_MissionDefinedData::instance.GreatestLordTextEntries[DAT_00eb9af8::instance][1]),
                            DAT_MenuHandlerState::instance.x + 412, DAT_MenuHandlerState::instance.y + 602,
                            OpenSHC::Text::TTA_CENTER, OpenSHC::Rendering::Colors::COL_CCFAFF, 17, FALSE, 0);
                        MACRO_CALL_MEMBER(
                            OpenSHC::Text::TextManager_Func::renderTextToScreen, DAT_TextManagerObject::ptr)(dateText,
                            DAT_MenuHandlerState::instance.x + 412, DAT_MenuHandlerState::instance.y + 632,
                            OpenSHC::Text::TTA_CENTER, OpenSHC::Rendering::Colors::COL_CCFAFF, 18, FALSE, 0);
                    }
                } else if (DAT_WindowAndDirectDraw::instance.currentGameResolution == OpenSHC::Rendering::SRE_800x600) {
                    MACRO_CALL_MEMBER(OpenSHC::Text::TextManager_Func::renderTextToScreen, DAT_TextManagerObject::ptr)(
                        MACRO_CALL_MEMBER(OpenSHC::Text::TextManager_Func::getTextStringInGroupAtOffset,
                            DAT_TextManagerObject::ptr)((eTextSections)DAT_MissionDefinedData::instance
                                                            .GreatestLordTextEntries[DAT_00eb9af8::instance][0],
                            DAT_MissionDefinedData::instance.GreatestLordTextEntries[DAT_00eb9af8::instance][1]),
                        DAT_MenuHandlerState::instance.x + 457, DAT_MenuHandlerState::instance.y + 560,
                        OpenSHC::Text::TTA_CENTER, OpenSHC::Rendering::Colors::COL_CCFAFF, 17, FALSE, 0);
                } else {
                    MACRO_CALL_MEMBER(OpenSHC::Text::TextManager_Func::renderTextToScreen, DAT_TextManagerObject::ptr)(
                        MACRO_CALL_MEMBER(OpenSHC::Text::TextManager_Func::getTextStringInGroupAtOffset,
                            DAT_TextManagerObject::ptr)((eTextSections)DAT_MissionDefinedData::instance
                                                            .GreatestLordTextEntries[DAT_00eb9af8::instance][0],
                            DAT_MissionDefinedData::instance.GreatestLordTextEntries[DAT_00eb9af8::instance][1]),
                        DAT_MenuHandlerState::instance.x + 412, DAT_MenuHandlerState::instance.y + 617,
                        OpenSHC::Text::TTA_CENTER, OpenSHC::Rendering::Colors::COL_CCFAFF, 17, FALSE, 0);
                }
            }
            DAT_00eb9af8::instance = DAT_FinalResultsOrderByColumn::instance;
            if (CHAR_00eb0e44::instance == '\0') {
                return;
            }

            // Extreme: show the score and the save file to submit it with
            char scoreText[100];
            // " : %d        "
            MACRO_CALL(OpenSHC::OS_Func::_sprintf)(scoreText, s____d_005aaf2c,
                MACRO_CALL(OpenSHC::UI::MenuItems::RankingGames_Func::ComputeSkMasterScore)(
                    DAT_GameSynchronyState::instance.currentPlayerSlotID));
            char saveText[100];
            // " :   -M%d-%d.sav": the trail's next mission and DAT_00ed3118
            MACRO_CALL(OpenSHC::OS_Func::_sprintf)(saveText, s____M_d_d_sav_005aaf18,
                DAT_GameCore::instance.extremeTrailProgress + 1, DAT_00ed3118::instance);
            int boxRight;
            if (DAT_WindowAndDirectDraw::instance.currentGameResolution == OpenSHC::Rendering::SRE_800x600) {
                // "Extreme Score"
                MACRO_CALL_MEMBER(OpenSHC::Text::TextManager_Func::renderTextToScreen, DAT_TextManagerObject::ptr)(
                    MACRO_CALL_MEMBER(OpenSHC::Text::TextManager_Func::getTextStringInGroupAtOffset,
                        DAT_TextManagerObject::ptr)(OpenSHC::DE::SHCDE::TEXT_SKIRMISH_CHOOSE2, 27),
                    DAT_MenuHandlerState::instance.x + 50, DAT_MenuHandlerState::instance.y + 553,
                    OpenSHC::Text::TTA_LEFT, OpenSHC::Rendering::Colors::COL_CCFAFF, 18, FALSE, 0);
                MACRO_CALL_MEMBER(OpenSHC::Text::TextManager_Func::renderTextToScreen, DAT_TextManagerObject::ptr)(
                    scoreText, DAT_MenuHandlerState::instance.x + 50, DAT_MenuHandlerState::instance.y + 553,
                    OpenSHC::Text::TTA_LEFT, OpenSHC::Rendering::Colors::COL_CCFAFF, 18, TRUE, 0);
                // "Save File"
                MACRO_CALL_MEMBER(OpenSHC::Text::TextManager_Func::renderTextToScreen, DAT_TextManagerObject::ptr)(
                    MACRO_CALL_MEMBER(OpenSHC::Text::TextManager_Func::getTextStringInGroupAtOffset,
                        DAT_TextManagerObject::ptr)(OpenSHC::DE::SHCDE::TEXT_SKIRMISH_CHOOSE2, 28),
                    DAT_MenuHandlerState::instance.x + 50, DAT_MenuHandlerState::instance.y + 553,
                    OpenSHC::Text::TTA_LEFT, OpenSHC::Rendering::Colors::COL_CCFAFF, 18, TRUE, 0);
                MACRO_CALL_MEMBER(OpenSHC::Text::TextManager_Func::renderTextToScreen, DAT_TextManagerObject::ptr)(
                    saveText, DAT_MenuHandlerState::instance.x + 50, DAT_MenuHandlerState::instance.y + 553,
                    OpenSHC::Text::TTA_LEFT, OpenSHC::Rendering::Colors::COL_CCFAFF, 18, TRUE, 0);
                boxRight = DAT_TextManagerObject::instance.currentXOffset_0x0 + 50 + DAT_MenuHandlerState::instance.x;
                // "To submit this score, visit"
                MACRO_CALL_MEMBER(OpenSHC::Text::TextManager_Func::renderTextToScreen, DAT_TextManagerObject::ptr)(
                    MACRO_CALL_MEMBER(OpenSHC::Text::TextManager_Func::getTextStringInGroupAtOffset,
                        DAT_TextManagerObject::ptr)(OpenSHC::DE::SHCDE::TEXT_SKIRMISH_CHOOSE2, 29),
                    DAT_MenuHandlerState::instance.x + 50, DAT_MenuHandlerState::instance.y + 575,
                    OpenSHC::Text::TTA_LEFT, OpenSHC::Rendering::Colors::COL_CCFAFF, 18, FALSE, 0);
                // "www.fireflyworlds.com"
                MACRO_CALL_MEMBER(OpenSHC::Text::TextManager_Func::renderTextToScreen, DAT_TextManagerObject::ptr)(
                    MACRO_CALL_MEMBER(OpenSHC::Text::TextManager_Func::getTextStringInGroupAtOffset,
                        DAT_TextManagerObject::ptr)(OpenSHC::DE::SHCDE::TEXT_SKIRMISH_CHOOSE2, 30),
                    DAT_MenuHandlerState::instance.x + 56, DAT_MenuHandlerState::instance.y + 575,
                    OpenSHC::Text::TTA_LEFT, OpenSHC::Rendering::Colors::COL_FFFFFF, 18, TRUE, 0);
                if (DAT_TextManagerObject::instance.currentXOffset_0x0 + 56 + DAT_MenuHandlerState::instance.x
                    > boxRight) {
                    boxRight
                        = DAT_TextManagerObject::instance.currentXOffset_0x0 + 56 + DAT_MenuHandlerState::instance.x;
                }
                // one box call per branch, the corners written as arguments: the original loads the colour first, which
                // corner locals shared by both branches do not give
                MACRO_CALL_MEMBER(OpenSHC::UI::Drawing::PencilRenderCore_Func::drawBorderBox,
                    DAT_PencilRenderCore::ptr)(DAT_MenuHandlerState::instance.x + 30,
                    DAT_MenuHandlerState::instance.y + 546, boxRight + 20, DAT_MenuHandlerState::instance.y + 595,
                    COL_WHITE::instance.shortValue);
            } else {
                // "Extreme Score"
                MACRO_CALL_MEMBER(OpenSHC::Text::TextManager_Func::renderTextToScreen, DAT_TextManagerObject::ptr)(
                    MACRO_CALL_MEMBER(OpenSHC::Text::TextManager_Func::getTextStringInGroupAtOffset,
                        DAT_TextManagerObject::ptr)(OpenSHC::DE::SHCDE::TEXT_SKIRMISH_CHOOSE2, 27),
                    DAT_MenuHandlerState::instance.x - 42, DAT_MenuHandlerState::instance.y + 610,
                    OpenSHC::Text::TTA_LEFT, OpenSHC::Rendering::Colors::COL_CCFAFF, 18, FALSE, 0);
                MACRO_CALL_MEMBER(OpenSHC::Text::TextManager_Func::renderTextToScreen, DAT_TextManagerObject::ptr)(
                    scoreText, DAT_MenuHandlerState::instance.x - 42, DAT_MenuHandlerState::instance.y + 610,
                    OpenSHC::Text::TTA_LEFT, OpenSHC::Rendering::Colors::COL_CCFAFF, 18, TRUE, 0);
                // "Save File"
                MACRO_CALL_MEMBER(OpenSHC::Text::TextManager_Func::renderTextToScreen, DAT_TextManagerObject::ptr)(
                    MACRO_CALL_MEMBER(OpenSHC::Text::TextManager_Func::getTextStringInGroupAtOffset,
                        DAT_TextManagerObject::ptr)(OpenSHC::DE::SHCDE::TEXT_SKIRMISH_CHOOSE2, 28),
                    DAT_MenuHandlerState::instance.x - 42, DAT_MenuHandlerState::instance.y + 610,
                    OpenSHC::Text::TTA_LEFT, OpenSHC::Rendering::Colors::COL_CCFAFF, 18, TRUE, 0);
                MACRO_CALL_MEMBER(OpenSHC::Text::TextManager_Func::renderTextToScreen, DAT_TextManagerObject::ptr)(
                    saveText, DAT_MenuHandlerState::instance.x - 42, DAT_MenuHandlerState::instance.y + 610,
                    OpenSHC::Text::TTA_LEFT, OpenSHC::Rendering::Colors::COL_CCFAFF, 18, TRUE, 0);
                boxRight = DAT_TextManagerObject::instance.currentXOffset_0x0 - 42 + DAT_MenuHandlerState::instance.x;
                // "To submit this score, visit"
                MACRO_CALL_MEMBER(OpenSHC::Text::TextManager_Func::renderTextToScreen, DAT_TextManagerObject::ptr)(
                    MACRO_CALL_MEMBER(OpenSHC::Text::TextManager_Func::getTextStringInGroupAtOffset,
                        DAT_TextManagerObject::ptr)(OpenSHC::DE::SHCDE::TEXT_SKIRMISH_CHOOSE2, 29),
                    DAT_MenuHandlerState::instance.x - 42, DAT_MenuHandlerState::instance.y + 632,
                    OpenSHC::Text::TTA_LEFT, OpenSHC::Rendering::Colors::COL_CCFAFF, 18, FALSE, 0);
                // "www.fireflyworlds.com"
                MACRO_CALL_MEMBER(OpenSHC::Text::TextManager_Func::renderTextToScreen, DAT_TextManagerObject::ptr)(
                    MACRO_CALL_MEMBER(OpenSHC::Text::TextManager_Func::getTextStringInGroupAtOffset,
                        DAT_TextManagerObject::ptr)(OpenSHC::DE::SHCDE::TEXT_SKIRMISH_CHOOSE2, 30),
                    DAT_MenuHandlerState::instance.x - 36, DAT_MenuHandlerState::instance.y + 632,
                    OpenSHC::Text::TTA_LEFT, OpenSHC::Rendering::Colors::COL_FFFFFF, 18, TRUE, 0);
                if (DAT_TextManagerObject::instance.currentXOffset_0x0 - 36 + DAT_MenuHandlerState::instance.x
                    > boxRight) {
                    boxRight
                        = DAT_TextManagerObject::instance.currentXOffset_0x0 - 36 + DAT_MenuHandlerState::instance.x;
                }
                MACRO_CALL_MEMBER(OpenSHC::UI::Drawing::PencilRenderCore_Func::drawBorderBox,
                    DAT_PencilRenderCore::ptr)(DAT_MenuHandlerState::instance.x - 62,
                    DAT_MenuHandlerState::instance.y + 603, boxRight + 20, DAT_MenuHandlerState::instance.y + 652,
                    COL_WHITE::instance.shortValue);
            }
        }

    }
}
}
