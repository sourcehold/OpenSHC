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
#include "OpenSHC/string-macros.hpp"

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

#ifdef UNICODE
#include "OpenSHC/Global.func.hpp"
#endif

namespace OpenSHC {
namespace UI {
    namespace MenuViews {

        using OpenSHC::DE::SHCDE::eTextSections;

        // A group text, fetched and drawn. As a function of its own (inlined), its coordinates are values of
        // their own: the original reads them before it pushes the constant arguments, and keeps them in registers
        // across the resolution test.
        inline static void renderGroupText(eTextSections section, int index, int x, int y, int alignment,
            unsigned int color, int fontSize, BOOL keepOffsetX, int blendStrength)
        {
            DAT_TextManagerObject.renderTextToScreen(DAT_TextManagerObject.getTextStringInGroupAtOffset(section, index),
                x, y, alignment, color, fontSize, keepOffsetX, blendStrength);
        }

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
            if (DAT_WindowAndDirectDraw.currentGameResolution == OpenSHC::Rendering::SRE_800x600) {
                x = DAT_MenuHandlerState.x + 10;
                columnOffset = 58;
            } else {
                x = DAT_MenuHandlerState.x - 102;
                columnOffset = 522;
            }
            int y = DAT_MenuHandlerState.y;

            // slots 1-8 (slot 0 is unused). The points are cleared inside the loop: the compiler turns that into
            // eight stores in front of the loop, behind the loop's row pointer, as in the original
            for (player = 1; player < countof(DAT_GameSynchronyState.finalResults.finalKillMatrix); ++player) {
                points[player] = 0;
                int killCount = 0;
                for (int victim = 1; victim < countof(DAT_GameSynchronyState.finalResults.finalKillMatrix[0]);
                    ++victim) {
                    if (victim != player) {
                        killCount += DAT_GameSynchronyState.finalResults.finalKillMatrix[player][victim];
                    }
                }
                kills[player] = killCount;
                int lossCount = 0;
                for (int killer = 0; killer < countof(DAT_GameSynchronyState.finalResults.finalKillMatrix); ++killer) {
                    if (killer != player) {
                        lossCount += DAT_GameSynchronyState.finalResults.finalKillMatrix[killer][player];
                    }
                }
                losses[player] = lossCount;
            }
            player = 1;
            memset(&stars[1], 0, sizeof(stars) - sizeof(stars[0]));
            {
                // player order per statistic, best first: 0 kills, 1 burned, 2 food, 3 gold, 4 population, 5 wood, 6
                // stone, 7 iron, 8 pitch, 9 unused, 10 losses, 11 weapons, 12 buildings lost, 13 troops, 14 received,
                // 15 sent (in a block of its own: the date text below then shares its slot, as in the original)
                int statOrder[16][9];
                for (; player < countof(overallOrder); ++player) {
                    overallOrder[player] = player;
                    for (int stat = 0; stat < countof(statOrder); ++stat) {
                        statOrder[stat][player] = player;
                    }
                }

                // bubble sort every order at once
                for (int pass = countof(overallOrder) - 1; pass > 0; --pass) {
                    for (int i = 1; i < pass; ++i) {
                        int const first = overallOrder[i];
                        int const firstScore = OpenSHC::UI::MenuItems::RankingGames::ComputeSkMasterScore(first);
                        int const second = overallOrder[i + 1];
                        int const secondScore = OpenSHC::UI::MenuItems::RankingGames::ComputeSkMasterScore(second);
                        if (firstScore < secondScore
                            || (firstScore == secondScore
                                && (DAT_GameSynchronyState.finalResults.finalTimeAlive[first]
                                        < DAT_GameSynchronyState.finalResults.finalTimeAlive[second]
                                    || (DAT_GameSynchronyState.finalResults.finalTimeAlive[first]
                                            == DAT_GameSynchronyState.finalResults.finalTimeAlive[second]
                                        && DAT_GameState.mapAndTime.playerIsAlive[first]
                                            < DAT_GameState.mapAndTime.playerIsAlive[second])))) {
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
                        if (DAT_GameSynchronyState.finalResults.finalBuildingsBurned[current]
                            < DAT_GameSynchronyState.finalResults.finalBuildingsBurned[next]) {
                            statOrder[1][i] = next;
                            statOrder[1][i + 1] = current;
                        }
                        next = statOrder[2][i + 1];
                        current = statOrder[2][i];
                        if (DAT_GameSynchronyState.finalResults.finalFoodProduced[current]
                            < DAT_GameSynchronyState.finalResults.finalFoodProduced[next]) {
                            statOrder[2][i] = next;
                            statOrder[2][i + 1] = current;
                        }
                        next = statOrder[3][i + 1];
                        current = statOrder[3][i];
                        if (DAT_GameSynchronyState.finalResults.finalGold[current]
                            < DAT_GameSynchronyState.finalResults.finalGold[next]) {
                            statOrder[3][i] = next;
                            statOrder[3][i + 1] = current;
                        }
                        next = statOrder[4][i + 1];
                        current = statOrder[4][i];
                        if (DAT_GameSynchronyState.finalResults.finalMaxPopulation[current]
                            < DAT_GameSynchronyState.finalResults.finalMaxPopulation[next]) {
                            statOrder[4][i] = next;
                            statOrder[4][i + 1] = current;
                        }
                        next = statOrder[5][i + 1];
                        current = statOrder[5][i];
                        if (DAT_GameSynchronyState.finalResults.finalWoodProduced[current]
                            < DAT_GameSynchronyState.finalResults.finalWoodProduced[next]) {
                            statOrder[5][i] = next;
                            statOrder[5][i + 1] = current;
                        }
                        next = statOrder[6][i + 1];
                        current = statOrder[6][i];
                        if (DAT_GameSynchronyState.finalResults.finalStoneProduced[current]
                            < DAT_GameSynchronyState.finalResults.finalStoneProduced[next]) {
                            statOrder[6][i] = next;
                            statOrder[6][i + 1] = current;
                        }
                        next = statOrder[7][i + 1];
                        current = statOrder[7][i];
                        if (DAT_GameSynchronyState.finalResults.finalIronProduced[current]
                            < DAT_GameSynchronyState.finalResults.finalIronProduced[next]) {
                            statOrder[7][i] = next;
                            statOrder[7][i + 1] = current;
                        }
                        next = statOrder[8][i + 1];
                        current = statOrder[8][i];
                        if (DAT_GameSynchronyState.finalResults.finalPitchProduced[current]
                            < DAT_GameSynchronyState.finalResults.finalPitchProduced[next]) {
                            statOrder[8][i] = next;
                            statOrder[8][i + 1] = current;
                        }
                        next = statOrder[11][i + 1];
                        current = statOrder[11][i];
                        if (DAT_GameSynchronyState.finalResults.finalWeaponsProduced[current]
                            < DAT_GameSynchronyState.finalResults.finalWeaponsProduced[next]) {
                            statOrder[11][i] = next;
                            statOrder[11][i + 1] = current;
                        }
                        next = statOrder[12][i + 1];
                        current = statOrder[12][i];
                        if (DAT_GameSynchronyState.finalResults.finalBuidingsDestroyed[current]
                            > DAT_GameSynchronyState.finalResults.finalBuidingsDestroyed[next]) {
                            statOrder[12][i] = next;
                            statOrder[12][i + 1] = current;
                        }
                        next = statOrder[13][i + 1];
                        current = statOrder[13][i];
                        if (DAT_GameSynchronyState.finalResults.finalTroopsProduced[current]
                            < DAT_GameSynchronyState.finalResults.finalTroopsProduced[next]) {
                            statOrder[13][i] = next;
                            statOrder[13][i + 1] = current;
                        }
                        next = statOrder[14][i + 1];
                        current = statOrder[14][i];
                        if (DAT_GameSynchronyState.finalResults.finalGoodsRecieved[current]
                            < DAT_GameSynchronyState.finalResults.finalGoodsRecieved[next]) {
                            statOrder[14][i] = next;
                            statOrder[14][i + 1] = current;
                        }
                        next = statOrder[15][i + 1];
                        current = statOrder[15][i];
                        if (DAT_GameSynchronyState.finalResults.finalGoodsSent[current]
                            < DAT_GameSynchronyState.finalResults.finalGoodsSent[next]) {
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
                int value = DAT_GameSynchronyState.finalResults.finalBuildingsBurned[statOrder[1][1]];
                if (value > 2
                    && value > DAT_GameSynchronyState.finalResults.finalBuildingsBurned[statOrder[1][2]] * 2) {
                    points[statOrder[1][1]] += 2;
                }
                value = DAT_GameSynchronyState.finalResults.finalFoodProduced[statOrder[2][1]];
                if (value > 50 && value > DAT_GameSynchronyState.finalResults.finalFoodProduced[statOrder[2][2]] * 2) {
                    points[statOrder[2][1]] += 2;
                }
                value = DAT_GameSynchronyState.finalResults.finalGold[statOrder[3][1]];
                if (value > 100 && value > DAT_GameSynchronyState.finalResults.finalGold[statOrder[3][2]] * 2) {
                    points[statOrder[3][1]] += 3;
                }
                short const maxPopulation = DAT_GameSynchronyState.finalResults.finalMaxPopulation[statOrder[4][1]];
                if (maxPopulation > 24
                    && maxPopulation > DAT_GameSynchronyState.finalResults.finalMaxPopulation[statOrder[4][2]] * 2) {
                    // fixme: the original gives the population point to the player with the most kills
                    ++points[statOrder[0][1]];
                }
                value = DAT_GameSynchronyState.finalResults.finalWoodProduced[statOrder[5][1]];
                if (value > 100 && value > DAT_GameSynchronyState.finalResults.finalWoodProduced[statOrder[5][2]] * 2) {
                    ++points[statOrder[5][1]];
                }
                value = DAT_GameSynchronyState.finalResults.finalStoneProduced[statOrder[6][1]];
                if (value > 50 && value > DAT_GameSynchronyState.finalResults.finalStoneProduced[statOrder[6][2]] * 2) {
                    ++points[statOrder[6][1]];
                }
                value = DAT_GameSynchronyState.finalResults.finalIronProduced[statOrder[7][1]];
                if (value > 10 && value > DAT_GameSynchronyState.finalResults.finalIronProduced[statOrder[7][2]] * 2) {
                    ++points[statOrder[7][1]];
                }
                value = DAT_GameSynchronyState.finalResults.finalPitchProduced[statOrder[8][1]];
                if (value > 20 && value > DAT_GameSynchronyState.finalResults.finalPitchProduced[statOrder[8][2]] * 2) {
                    ++points[statOrder[8][1]];
                }
                value = DAT_GameSynchronyState.finalResults.finalWeaponsProduced[statOrder[11][1]];
                if (value > 20
                    && value > DAT_GameSynchronyState.finalResults.finalWeaponsProduced[statOrder[11][2]] * 2) {
                    ++points[statOrder[11][1]];
                }

                // three points per star, at most five, and at most four unless player slot 1 took part
                int starLimitUnk = 0;
                if (DAT_GameSynchronyState.finalResults.active[1]) {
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

                DAT_TextureRenderCoreObject.drawBufferChoiceValue = OpenSHC::Rendering::Enums::RT_SCREEN_MENU;
                if (DAT_WindowAndDirectDraw.currentGameResolution == OpenSHC::Rendering::SRE_800x600) {
                    DAT_PencilRenderCore.drawBlendedBlackBox(DAT_MenuHandlerState.x, DAT_MenuHandlerState.y,
                        DAT_MenuHandlerState.x + 800, DAT_MenuHandlerState.y + 600, 16);
                    // "Greatest Lord"
                    DAT_PencilRenderCore.drawHeaderTextBanner(
                        OpenSHC::DE::SHCDE::TEXT_MP_RANK, 1, DAT_MenuHandlerState.x + 40, y, 720, 720);
                } else {
                    DAT_PencilRenderCore.drawBlendedBlackBox(DAT_MenuHandlerState.x - 112, DAT_MenuHandlerState.y - 84,
                        DAT_MenuHandlerState.x + 912, DAT_MenuHandlerState.y + 684, 16);
                    // "Greatest Lord"
                    DAT_PencilRenderCore.drawHeaderTextBanner(
                        OpenSHC::DE::SHCDE::TEXT_MP_RANK, 1, DAT_MenuHandlerState.x - 104, y - 30, 1008, 0);
                    y += 20;
                }
                y += 190;
                DAT_TextureRenderCoreObject.drawBufferChoiceValue = OpenSHC::Rendering::Enums::RT_MAP_GAME;
                // the icons and the date sit at y - 20, y - 23 and y - 18, written out at each use: the compiler then
                // keeps y - 18 in a register of its own and steps it with y, as in the original (a local for it, set
                // again after each row, takes y's register instead)
                for (int rank = 0; rank < countof(overallOrder) - 1; ++rank) {
                    switch (DAT_FinalResultsOrderByColumn) {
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
                    if (!DAT_GameSynchronyState.finalResults.active[player]) {
                        continue;
                    }
                    // the name written out in both calls: a pointer local for it gets the address in one step, where
                    // the original scales the player first and adds the table afterwards
                    DAT_TextManagerObject.isSingleLineMode = TRUE;
                    DAT_TextManagerObject.renderMultilineTextWithShadow(
                        DAT_GameSynchronyState.finalResults.names[player], x, y, 260,
                        DAT_RenderingDefinedData.ColorArray[DAT_BlendingDefinedData.PlayerSlotUnitColor[player]], 0,
                        OPENSHC_LARGER_TEXT_FONT_SIZE, 0);
                    DAT_TextManagerObject.computeTextWidth(
                        DAT_GameSynchronyState.finalResults.names[player], OPENSHC_LARGER_TEXT_FONT_SIZE);
                    // set before the draw buffer is switched: the original copies x first
                    int iconX = x;
                    DAT_TextureRenderCoreObject.drawBufferChoiceValue = OpenSHC::Rendering::Enums::RT_SCREEN_MENU;
                    if (DAT_GameState.mapAndTime.playerIsAlive[player] != 0) {
                        DAT_TextureRenderCoreObject.renderGM(OpenSHC::DE::SHCDE::GM_INTERFACE_ICONS3, 139, x, y - 20);
                        iconX = x + 22;
                    }
                    for (int star = 0; star < stars[player]; ++star) {
                        DAT_TextureRenderCoreObject.renderGM(
                            OpenSHC::DE::SHCDE::GM_INTERFACE_ICONS3, 139, iconX, y - 20);
                        iconX += 22;
                    }
                    for (int lord = 0; lord < DAT_GameSynchronyState.finalResults.finalKilledLords[player]; ++lord) {
                        DAT_TextureRenderCoreObject.renderGM(
                            OpenSHC::DE::SHCDE::GM_INTERFACE_ICONS3, 138, iconX, y - 23);
                        iconX += 22;
                    }
                    if (DAT_GameSynchronyState.finalResults.finalDateOfDeathInMonths[player] != 0) {
                        // "("
                        DAT_TextManagerObject.renderTextToScreen(S_BRACE_CLOSE_005A2778, iconX + 8, y - 18,
                            OpenSHC::Text::TTA_LEFT, OpenSHC::Rendering::Colors::COL_C2F0EB, 19, FALSE, 0);
                        DAT_TextureRenderCoreObject.renderGM(
                            OpenSHC::DE::SHCDE::GM_INTERFACE_ICONS2, 665, iconX + 14, y - 23);
#ifdef OPENSHC_CJK
                        // the year before the month
                        DAT_TextManagerObject.renderNumberToScreenWithBlend(
                            DAT_GameSynchronyState.finalResults.finalDateOfDeathInMonths[player] / 12, iconX + 28,
                            y - 18, OpenSHC::Text::TTA_LEFT, OpenSHC::Rendering::Colors::COL_C2F0EB, 19, FALSE, 0);
                        iconX += 32;
                        renderGroupText(OpenSHC::DE::SHCDE::TEXT_MONTHS,
                            DAT_GameSynchronyState.finalResults.finalDateOfDeathInMonths[player] % 12, iconX, y - 18,
                            OpenSHC::Text::TTA_LEFT, OpenSHC::Rendering::Colors::COL_C2F0EB, 19, TRUE, 0);
#else
                        renderGroupText(OpenSHC::DE::SHCDE::TEXT_MONTHS,
                            DAT_GameSynchronyState.finalResults.finalDateOfDeathInMonths[player] % 12, iconX + 28,
                            y - 18, OpenSHC::Text::TTA_LEFT, OpenSHC::Rendering::Colors::COL_C2F0EB, 19, FALSE, 0);
                        iconX += 32;
                        DAT_TextManagerObject.renderNumberToScreenWithBlend(
                            DAT_GameSynchronyState.finalResults.finalDateOfDeathInMonths[player] / 12, iconX, y - 18,
                            OpenSHC::Text::TTA_LEFT, OpenSHC::Rendering::Colors::COL_C2F0EB, 19, TRUE, 0);
#endif
                        // ")"
                        DAT_TextManagerObject.renderTextToScreen(S_BRACE_OPEN_005A2774, iconX, y - 18,
                            OpenSHC::Text::TTA_LEFT, OpenSHC::Rendering::Colors::COL_C2F0EB, 19, TRUE, 0);
                    }
                    DAT_TextureRenderCoreObject.drawBufferChoiceValue = OpenSHC::Rendering::Enums::RT_MAP_GAME;
                    if (INT_00ec082c == 0 || INT_00ec082c == 2) {
                        DAT_TextManagerObject.renderNumberToScreenWithBlend(kills[player], x + 279, y,
                            OpenSHC::Text::TTA_CENTER, OpenSHC::Rendering::Colors::COL_C2F0EB,
                            OPENSHC_LARGER_TEXT_FONT_SIZE, FALSE, 0);
                        DAT_TextManagerObject.renderNumberToScreenWithBlend(losses[player], x + 337, y,
                            OpenSHC::Text::TTA_CENTER, OpenSHC::Rendering::Colors::COL_C2F0EB,
                            OPENSHC_LARGER_TEXT_FONT_SIZE, FALSE, 0);
                        DAT_TextManagerObject.renderNumberToScreenWithBlend(
                            DAT_GameSynchronyState.finalResults.finalGold[player], x + 395, y,
                            OpenSHC::Text::TTA_CENTER, OpenSHC::Rendering::Colors::COL_C2F0EB,
                            OPENSHC_LARGER_TEXT_FONT_SIZE, FALSE, 0);
                        DAT_TextManagerObject.renderNumberToScreenWithBlend(
                            DAT_GameSynchronyState.finalResults.finalFoodProduced[player], x + 453, y,
                            OpenSHC::Text::TTA_CENTER, OpenSHC::Rendering::Colors::COL_C2F0EB,
                            OPENSHC_LARGER_TEXT_FONT_SIZE, FALSE, 0);
                        DAT_TextManagerObject.renderNumberToScreenWithBlend(
                            DAT_GameSynchronyState.finalResults.finalWoodProduced[player], x + 511, y,
                            OpenSHC::Text::TTA_CENTER, OpenSHC::Rendering::Colors::COL_C2F0EB,
                            OPENSHC_LARGER_TEXT_FONT_SIZE, FALSE, 0);
                        DAT_TextManagerObject.renderNumberToScreenWithBlend(
                            DAT_GameSynchronyState.finalResults.finalStoneProduced[player], x + 569, y,
                            OpenSHC::Text::TTA_CENTER, OpenSHC::Rendering::Colors::COL_C2F0EB,
                            OPENSHC_LARGER_TEXT_FONT_SIZE, FALSE, 0);
                        DAT_TextManagerObject.renderNumberToScreenWithBlend(
                            DAT_GameSynchronyState.finalResults.finalIronProduced[player], x + 627, y,
                            OpenSHC::Text::TTA_CENTER, OpenSHC::Rendering::Colors::COL_C2F0EB,
                            OPENSHC_LARGER_TEXT_FONT_SIZE, FALSE, 0);
                        DAT_TextManagerObject.renderNumberToScreenWithBlend(
                            DAT_GameSynchronyState.finalResults.finalPitchProduced[player], x + 685, y,
                            OpenSHC::Text::TTA_CENTER, OpenSHC::Rendering::Colors::COL_C2F0EB,
                            OPENSHC_LARGER_TEXT_FONT_SIZE, FALSE, 0);
                        DAT_TextManagerObject.renderNumberToScreenWithBlend(
                            DAT_GameSynchronyState.finalResults.finalWeaponsProduced[player], x + 743, y,
                            OpenSHC::Text::TTA_CENTER, OpenSHC::Rendering::Colors::COL_C2F0EB,
                            OPENSHC_LARGER_TEXT_FONT_SIZE, FALSE, 0);
                    }
                    if (INT_00ec082c == 1 || INT_00ec082c == 2) {
                        DAT_TextManagerObject.renderNumberToScreenWithBlend(
                            DAT_GameSynchronyState.finalResults.finalMaxPopulation[player], columnOffset + 279 + x, y,
                            OpenSHC::Text::TTA_CENTER, OpenSHC::Rendering::Colors::COL_C2F0EB,
                            OPENSHC_LARGER_TEXT_FONT_SIZE, FALSE, 0);
                        DAT_TextureRenderCoreObject.drawBufferChoiceValue = OpenSHC::Rendering::Enums::RT_SCREEN_MENU;
                        DAT_TextureRenderCoreObject.renderGMWithAlphaMask(OpenSHC::IO::Graphics::GID_INTERFACE_ICONS_3,
                            DAT_GameSynchronyState.finalResults.finalMaxGoodThings[player] * 6
                                - DAT_GameSynchronyState.finalResults.finalMaxBadThings[player] + 140,
                            columnOffset + 330 + x, y, OpenSHC::IO::Graphics::GID_INTERFACE_ICONS_3, 176, 0);
                        DAT_TextureRenderCoreObject.drawBufferChoiceValue = OpenSHC::Rendering::Enums::RT_MAP_GAME;
                        DAT_TextManagerObject.renderNumberToScreenWithBlend(
                            DAT_GameSynchronyState.finalResults.finalBuildingsBurned[player], columnOffset + 395 + x, y,
                            OpenSHC::Text::TTA_CENTER, OpenSHC::Rendering::Colors::COL_C2F0EB,
                            OPENSHC_LARGER_TEXT_FONT_SIZE, FALSE, 0);
                        DAT_TextManagerObject.renderNumberToScreenWithBlend(
                            DAT_GameSynchronyState.finalResults.finalBuidingsDestroyed[player], columnOffset + 453 + x,
                            y, OpenSHC::Text::TTA_CENTER, OpenSHC::Rendering::Colors::COL_C2F0EB,
                            OPENSHC_LARGER_TEXT_FONT_SIZE, FALSE, 0);
                        if (INT_00ec082c == 1) {
                            DAT_TextManagerObject.renderNumberToScreenWithBlend(
                                DAT_GameSynchronyState.finalResults.finalTroopsProduced[player], columnOffset + 511 + x,
                                y, OpenSHC::Text::TTA_CENTER, OpenSHC::Rendering::Colors::COL_C2F0EB,
                                OPENSHC_LARGER_TEXT_FONT_SIZE, FALSE, 0);
                            DAT_TextManagerObject.renderNumberToScreenWithBlend(
                                DAT_GameSynchronyState.finalResults.finalGoodsRecieved[player], columnOffset + 569 + x,
                                y, OpenSHC::Text::TTA_CENTER, OpenSHC::Rendering::Colors::COL_C2F0EB,
                                OPENSHC_LARGER_TEXT_FONT_SIZE, FALSE, 0);
                            DAT_TextManagerObject.renderNumberToScreenWithBlend(
                                DAT_GameSynchronyState.finalResults.finalGoodsSent[player], columnOffset + 627 + x, y,
                                OpenSHC::Text::TTA_CENTER, OpenSHC::Rendering::Colors::COL_C2F0EB,
                                OPENSHC_LARGER_TEXT_FONT_SIZE, FALSE, 0);
                        }
                    }
                    if (INT_00ec082c == 3) {
                        DAT_TextManagerObject.renderNumberToScreenWithBlend(
                            DAT_GameSynchronyState.finalResults.finalTroopsProduced[player], x + 511, y,
                            OpenSHC::Text::TTA_CENTER, OpenSHC::Rendering::Colors::COL_C2F0EB,
                            OPENSHC_LARGER_TEXT_FONT_SIZE, FALSE, 0);
                        DAT_TextManagerObject.renderNumberToScreenWithBlend(
                            DAT_GameSynchronyState.finalResults.finalGoodsRecieved[player], x + 569, y,
                            OpenSHC::Text::TTA_CENTER, OpenSHC::Rendering::Colors::COL_C2F0EB,
                            OPENSHC_LARGER_TEXT_FONT_SIZE, FALSE, 0);
                        DAT_TextManagerObject.renderNumberToScreenWithBlend(
                            DAT_GameSynchronyState.finalResults.finalGoodsSent[player], x + 627, y,
                            OpenSHC::Text::TTA_CENTER, OpenSHC::Rendering::Colors::COL_C2F0EB,
                            OPENSHC_LARGER_TEXT_FONT_SIZE, FALSE, 0);
                    }
                    y += 45;
                }
            }

            if (CHAR_00eb0e44 == '\0') {
                if (DAT_00eb9af8 == 0 && DAT_GameSynchronyState.finalResults.tail.tail1.yearStart != 0) {
#ifdef UNICODE
                    TCHAR dateText[500];
#else
                    // the date text; 288 to 576 bytes put it in the statistic orders' slot, as in the original
                    TCHAR dateText[300];
#endif
#ifdef OPENSHC_CJK
                    // "%d %s - %d %s": the first year and month, then the last
                    Global::PrintToDestination(dateText, TEXT("%d %s - %d %s"),
                        DAT_GameSynchronyState.finalResults.tail.tail1.yearStart,
                        DAT_TextManagerObject.getTextStringInGroupAtOffset(
                            OpenSHC::DE::SHCDE::TEXT_MONTHS, DAT_GameSynchronyState.finalResults.tail.tail1.monthStart),
                        DAT_GameSynchronyState.finalResults.tail.tail1.yearEnd,
                        DAT_TextManagerObject.getTextStringInGroupAtOffset(
                            OpenSHC::DE::SHCDE::TEXT_MONTHS, DAT_GameSynchronyState.finalResults.tail.tail1.monthEnd));
#else
                    // "%s %d - %s %d": the first month and year, then the last
#ifdef UNICODE
                    Global::PrintToDestination(dateText, TEXT(S__S__D____S__D_005AAF3C),
#else
                    OpenSHC::OS::_sprintf(dateText, S__S__D____S__D_005AAF3C,
#endif
                        DAT_TextManagerObject.getTextStringInGroupAtOffset(
                            OpenSHC::DE::SHCDE::TEXT_MONTHS, DAT_GameSynchronyState.finalResults.tail.tail1.monthStart),
                        DAT_GameSynchronyState.finalResults.tail.tail1.yearStart,
                        DAT_TextManagerObject.getTextStringInGroupAtOffset(
                            OpenSHC::DE::SHCDE::TEXT_MONTHS, DAT_GameSynchronyState.finalResults.tail.tail1.monthEnd),
                        DAT_GameSynchronyState.finalResults.tail.tail1.yearEnd);
#endif
                    if (DAT_WindowAndDirectDraw.currentGameResolution == OpenSHC::Rendering::SRE_800x600) {
                        renderGroupText((eTextSections)DAT_MissionDefinedData.GreatestLordTextEntries[DAT_00eb9af8][0],
                            DAT_MissionDefinedData.GreatestLordTextEntries[DAT_00eb9af8][1],
                            DAT_MenuHandlerState.x + 457, DAT_MenuHandlerState.y + 545, OpenSHC::Text::TTA_CENTER,
                            OpenSHC::Rendering::Colors::COL_CCFAFF, 17, FALSE, 0);
                        DAT_TextManagerObject.renderTextToScreen(dateText, DAT_MenuHandlerState.x + 457,
                            DAT_MenuHandlerState.y + 575, OpenSHC::Text::TTA_CENTER,
                            OpenSHC::Rendering::Colors::COL_CCFAFF, 18, FALSE, 0);
                    } else {
                        renderGroupText((eTextSections)DAT_MissionDefinedData.GreatestLordTextEntries[DAT_00eb9af8][0],
                            DAT_MissionDefinedData.GreatestLordTextEntries[DAT_00eb9af8][1],
                            DAT_MenuHandlerState.x + 412, DAT_MenuHandlerState.y + 602, OpenSHC::Text::TTA_CENTER,
                            OpenSHC::Rendering::Colors::COL_CCFAFF, 17, FALSE, 0);
                        DAT_TextManagerObject.renderTextToScreen(dateText, DAT_MenuHandlerState.x + 412,
                            DAT_MenuHandlerState.y + 632, OpenSHC::Text::TTA_CENTER,
                            OpenSHC::Rendering::Colors::COL_CCFAFF, 18, FALSE, 0);
                    }
                } else if (DAT_WindowAndDirectDraw.currentGameResolution == OpenSHC::Rendering::SRE_800x600) {
                    renderGroupText((eTextSections)DAT_MissionDefinedData.GreatestLordTextEntries[DAT_00eb9af8][0],
                        DAT_MissionDefinedData.GreatestLordTextEntries[DAT_00eb9af8][1], DAT_MenuHandlerState.x + 457,
                        DAT_MenuHandlerState.y + 560, OpenSHC::Text::TTA_CENTER, OpenSHC::Rendering::Colors::COL_CCFAFF,
                        17, FALSE, 0);
                } else {
                    renderGroupText((eTextSections)DAT_MissionDefinedData.GreatestLordTextEntries[DAT_00eb9af8][0],
                        DAT_MissionDefinedData.GreatestLordTextEntries[DAT_00eb9af8][1], DAT_MenuHandlerState.x + 412,
                        DAT_MenuHandlerState.y + 617, OpenSHC::Text::TTA_CENTER, OpenSHC::Rendering::Colors::COL_CCFAFF,
                        17, FALSE, 0);
                }
            }
            DAT_00eb9af8 = DAT_FinalResultsOrderByColumn;
            if (CHAR_00eb0e44 == '\0') {
                return;
            }

            // Extreme: show the score and the save file to submit it with
            TCHAR scoreText[100];
            // " : %d        "
#ifdef UNICODE
            Global::PrintToDestination(scoreText, TEXT(S____D_005AAF2C),
#else
            OpenSHC::OS::_sprintf(scoreText, S____D_005AAF2C,
#endif
                OpenSHC::UI::MenuItems::RankingGames::ComputeSkMasterScore(DAT_GameSynchronyState.currentPlayerSlotID));
            TCHAR saveText[100];
            // " :   -M%d-%d.sav": the trail's next mission and DAT_00ed3118
#ifdef UNICODE
            Global::PrintToDestination(
                saveText, TEXT(S____M_D_D_SAV_005AAF18), DAT_GameCore.extremeTrailProgress + 1, DAT_00ed3118);
#else
            OpenSHC::OS::_sprintf(
                saveText, S____M_D_D_SAV_005AAF18, DAT_GameCore.extremeTrailProgress + 1, DAT_00ed3118);
#endif
            int boxRight;
            if (DAT_WindowAndDirectDraw.currentGameResolution == OpenSHC::Rendering::SRE_800x600) {
                // "Extreme Score"
                renderGroupText(OpenSHC::DE::SHCDE::TEXT_SKIRMISH_CHOOSE2, 27, DAT_MenuHandlerState.x + 50,
                    DAT_MenuHandlerState.y + 553, OpenSHC::Text::TTA_LEFT, OpenSHC::Rendering::Colors::COL_CCFAFF, 18,
                    FALSE, 0);
                DAT_TextManagerObject.renderTextToScreen(scoreText, DAT_MenuHandlerState.x + 50,
                    DAT_MenuHandlerState.y + 553, OpenSHC::Text::TTA_LEFT, OpenSHC::Rendering::Colors::COL_CCFAFF, 18,
                    TRUE, 0);
                // "Save File"
                renderGroupText(OpenSHC::DE::SHCDE::TEXT_SKIRMISH_CHOOSE2, 28, DAT_MenuHandlerState.x + 50,
                    DAT_MenuHandlerState.y + 553, OpenSHC::Text::TTA_LEFT, OpenSHC::Rendering::Colors::COL_CCFAFF, 18,
                    TRUE, 0);
                DAT_TextManagerObject.renderTextToScreen(saveText, DAT_MenuHandlerState.x + 50,
                    DAT_MenuHandlerState.y + 553, OpenSHC::Text::TTA_LEFT, OpenSHC::Rendering::Colors::COL_CCFAFF, 18,
                    TRUE, 0);
                boxRight = DAT_TextManagerObject.currentXOffset + 50 + DAT_MenuHandlerState.x;
                // "To submit this score, visit"
                renderGroupText(OpenSHC::DE::SHCDE::TEXT_SKIRMISH_CHOOSE2, 29, DAT_MenuHandlerState.x + 50,
                    DAT_MenuHandlerState.y + 575, OpenSHC::Text::TTA_LEFT, OpenSHC::Rendering::Colors::COL_CCFAFF, 18,
                    FALSE, 0);
                // "www.fireflyworlds.com"
                renderGroupText(OpenSHC::DE::SHCDE::TEXT_SKIRMISH_CHOOSE2, 30, DAT_MenuHandlerState.x + 56,
                    DAT_MenuHandlerState.y + 575, OpenSHC::Text::TTA_LEFT, OpenSHC::Rendering::Colors::COL_FFFFFF, 18,
                    TRUE, 0);
                if (DAT_TextManagerObject.currentXOffset + 56 + DAT_MenuHandlerState.x > boxRight) {
                    boxRight = DAT_TextManagerObject.currentXOffset + 56 + DAT_MenuHandlerState.x;
                }
                // one box call per branch, the corners written as arguments: the original loads the colour first, which
                // corner locals shared by both branches do not give
                DAT_PencilRenderCore.drawBorderBox(DAT_MenuHandlerState.x + 30, DAT_MenuHandlerState.y + 546,
                    boxRight + 20, DAT_MenuHandlerState.y + 595, COL_WHITE.shortValue);
            } else {
                // "Extreme Score"
                renderGroupText(OpenSHC::DE::SHCDE::TEXT_SKIRMISH_CHOOSE2, 27, DAT_MenuHandlerState.x - 42,
                    DAT_MenuHandlerState.y + 610, OpenSHC::Text::TTA_LEFT, OpenSHC::Rendering::Colors::COL_CCFAFF, 18,
                    FALSE, 0);
                DAT_TextManagerObject.renderTextToScreen(scoreText, DAT_MenuHandlerState.x - 42,
                    DAT_MenuHandlerState.y + 610, OpenSHC::Text::TTA_LEFT, OpenSHC::Rendering::Colors::COL_CCFAFF, 18,
                    TRUE, 0);
                // "Save File"
                renderGroupText(OpenSHC::DE::SHCDE::TEXT_SKIRMISH_CHOOSE2, 28, DAT_MenuHandlerState.x - 42,
                    DAT_MenuHandlerState.y + 610, OpenSHC::Text::TTA_LEFT, OpenSHC::Rendering::Colors::COL_CCFAFF, 18,
                    TRUE, 0);
                DAT_TextManagerObject.renderTextToScreen(saveText, DAT_MenuHandlerState.x - 42,
                    DAT_MenuHandlerState.y + 610, OpenSHC::Text::TTA_LEFT, OpenSHC::Rendering::Colors::COL_CCFAFF, 18,
                    TRUE, 0);
                boxRight = DAT_TextManagerObject.currentXOffset - 42 + DAT_MenuHandlerState.x;
                // "To submit this score, visit"
                renderGroupText(OpenSHC::DE::SHCDE::TEXT_SKIRMISH_CHOOSE2, 29, DAT_MenuHandlerState.x - 42,
                    DAT_MenuHandlerState.y + 632, OpenSHC::Text::TTA_LEFT, OpenSHC::Rendering::Colors::COL_CCFAFF, 18,
                    FALSE, 0);
                // "www.fireflyworlds.com"
                renderGroupText(OpenSHC::DE::SHCDE::TEXT_SKIRMISH_CHOOSE2, 30, DAT_MenuHandlerState.x - 36,
                    DAT_MenuHandlerState.y + 632, OpenSHC::Text::TTA_LEFT, OpenSHC::Rendering::Colors::COL_FFFFFF, 18,
                    TRUE, 0);
                if (DAT_TextManagerObject.currentXOffset - 36 + DAT_MenuHandlerState.x > boxRight) {
                    boxRight = DAT_TextManagerObject.currentXOffset - 36 + DAT_MenuHandlerState.x;
                }
                DAT_PencilRenderCore.drawBorderBox(DAT_MenuHandlerState.x - 62, DAT_MenuHandlerState.y + 603,
                    boxRight + 20, DAT_MenuHandlerState.y + 652, COL_WHITE.shortValue);
            }
        }

    }
}
}
