#include "../TroopValueState.func.hpp"

#include "OpenSHC/Map.func.hpp"
#include "OpenSHC/OS.func.hpp"
#include "OpenSHC/Text/TextManager.func.hpp"
#include "OpenSHC/AI/Tribes/AITribeType.hpp"
#include "OpenSHC/Game/Player/Enums/BuildingEntryInfoEnum.hpp"
#include "OpenSHC/Rendering/Colors/ColorsEnum.hpp"
#include "OpenSHC/Text/TextAlignment.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"
#include "OpenSHC/string-literals.hpp"

#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_TextManagerObject.hpp"
#include "OpenSHC/Globals/DAT_TroopValueState.hpp"
#include "OpenSHC/Globals/MSVC_SecurityCookie.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        // FUNCTION: STRONGHOLDCRUSADER 0x00518C50
        void TroopValueState::renderAttackInfoDebugOverlay(int x, int y, int width, int height)
        {
            char textBuffer[1000];
            uint const securityCookie = MSVC_SecurityCookie ^ (uint)textBuffer;
            int const column1X = x + 2;
            DAT_TextManagerObject.renderTextToScreen(
                s_Biggest_zone__005abb48, column1X, y, Text::TTA_LEFT, Rendering::Colors::COL_FFFFFF, 18, FALSE, 0);
            DAT_TextManagerObject.renderNumberToScreenWithBlend(DAT_TroopValueState.attackInfo.biggestZone, column1X, y,
                Text::TTA_LEFT, Rendering::Colors::COL_0080FF, 18, TRUE, 0);
            int const column2X = column1X + 10;
            DAT_TextManagerObject.renderTextToScreen(
                s_Start_zone__005abb38, column2X, y, Text::TTA_LEFT, Rendering::Colors::COL_FFFFFF, 18, TRUE, 0);
            DAT_TextManagerObject.renderNumberToScreenWithBlend(DAT_TroopValueState.attackInfo.startZone, column2X, y,
                Text::TTA_LEFT, Rendering::Colors::COL_0080FF, 18, TRUE, 0);
            int rowY = y + 16;
            DAT_TextManagerObject.renderTextToScreen(
                s_Scale_zone__005abb28, column1X, rowY, Text::TTA_LEFT, Rendering::Colors::COL_FFFFFF, 18, FALSE, 0);
            DAT_TextManagerObject.renderNumberToScreenWithBlend(DAT_TroopValueState.attackInfo.scaleZone, column1X,
                rowY, Text::TTA_LEFT, Rendering::Colors::COL_0080FF, 18, TRUE, 0);
            DAT_TextManagerObject.renderTextToScreen(
                s_keep_POS__005abb1c, column2X, rowY, Text::TTA_LEFT, Rendering::Colors::COL_FFFFFF, 18, TRUE, 0);
            DAT_TextManagerObject.renderNumberToScreenWithBlend(
                DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID]
                    .buildingEntryInfos[Game::Player::Enums::BEIE_KEEP]
                    .yEntry,
                column2X, rowY, Text::TTA_LEFT, Rendering::Colors::COL_0080FF, 18, TRUE, 0);
            rowY = y + 32;
            DAT_TextManagerObject.renderTextToScreen(
                s_nof_fpoints__005abb0c, column1X, rowY, Text::TTA_LEFT, Rendering::Colors::COL_FFFFFF, 18, FALSE, 0);
            DAT_TextManagerObject.renderNumberToScreenWithBlend(DAT_TroopValueState.attackInfo.nof_fpoints, column1X,
                rowY, Text::TTA_LEFT, Rendering::Colors::COL_0080FF, 18, TRUE, 0);
            DAT_TextManagerObject.renderTextToScreen(
                s_inv_count__005abb00, column2X, rowY, Text::TTA_LEFT, Rendering::Colors::COL_FFFFFF, 18, TRUE, 0);
            DAT_TextManagerObject.renderNumberToScreenWithBlend(DAT_TroopValueState.attackInfo.inv_count, column2X,
                rowY, Text::TTA_LEFT, Rendering::Colors::COL_0080FF, 18, TRUE, 0);
            DAT_TextManagerObject.renderTextToScreen(s_nof_tribes__005abaf0, column1X + 20, rowY, Text::TTA_LEFT,
                Rendering::Colors::COL_FFFFFF, 18, TRUE, 0);
            DAT_TextManagerObject.renderNumberToScreenWithBlend(
                DAT_TroopValueState.attackInfo.nof_tribes[DAT_TroopValueState.attackInfo.inv_count], column1X + 20,
                rowY, Text::TTA_LEFT, Rendering::Colors::COL_0080FF, 18, TRUE, 0);
            rowY = y + 48;
            DAT_TextManagerObject.renderTextToScreen(
                s_Start_con__005abae4, column1X, rowY, Text::TTA_LEFT, Rendering::Colors::COL_FFFFFF, 18, FALSE, 0);
            DAT_TextManagerObject.renderNumberToScreenWithBlend(DAT_TroopValueState.attackInfo.startCon, column1X, rowY,
                Text::TTA_LEFT, Rendering::Colors::COL_0080FF, 18, TRUE, 0);
            DAT_TextManagerObject.renderTextToScreen(
                s_Keep_con__005abad8, column2X, rowY, Text::TTA_LEFT, Rendering::Colors::COL_FFFFFF, 18, TRUE, 0);
            DAT_TextManagerObject.renderNumberToScreenWithBlend(DAT_TroopValueState.attackInfo.keepCon, column2X, rowY,
                Text::TTA_LEFT, Rendering::Colors::COL_0080FF, 18, TRUE, 0);
            DAT_TextManagerObject.renderTextToScreen(
                s_cas_dis__005abacc, column1X + 20, rowY, Text::TTA_LEFT, Rendering::Colors::COL_FFFFFF, 18, TRUE, 0);
            DAT_TextManagerObject.renderNumberToScreenWithBlend(DAT_TroopValueState.attackInfo.casDis, column1X + 20,
                rowY, Text::TTA_LEFT, Rendering::Colors::COL_0080FF, 18, TRUE, 0);
            DAT_TextManagerObject.renderTextToScreen(
                s_zone_size__005abac0, column1X + 30, rowY, Text::TTA_LEFT, Rendering::Colors::COL_FFFFFF, 18, TRUE, 0);
            DAT_TextManagerObject.renderNumberToScreenWithBlend(DAT_TroopValueState.attackInfo.zoneSize, column1X + 30,
                rowY, Text::TTA_LEFT, Rendering::Colors::COL_0080FF, 18, TRUE, 0);
            OS::_sprintf(textBuffer, s_Hack_d_d_d__Scale_d_d_d__005aba94,
                DAT_TroopValueState.attackInfo.playerInfo[DAT_TroopValueState.attackInfo.attacker - 1].hack1,
                DAT_TroopValueState.attackInfo.playerInfo[DAT_TroopValueState.attackInfo.attacker - 1].hack2,
                DAT_TroopValueState.attackInfo.playerInfo[DAT_TroopValueState.attackInfo.attacker - 1].hack3,
                DAT_TroopValueState.attackInfo.playerInfo[DAT_TroopValueState.attackInfo.attacker - 1].scale1,
                DAT_TroopValueState.attackInfo.playerInfo[DAT_TroopValueState.attackInfo.attacker - 1].scale2,
                DAT_TroopValueState.attackInfo.playerInfo[DAT_TroopValueState.attackInfo.attacker - 1].scale3,
                DAT_TroopValueState.attackInfo.playerInfo[DAT_TroopValueState.attackInfo.attacker - 1].stone1);
            DAT_TextManagerObject.renderTextToScreen(
                textBuffer, column1X, y + 64, Text::TTA_LEFT, Rendering::Colors::COL_FFFFFF, 18, FALSE, 0);
            OS::_sprintf(textBuffer, s_Town_d_d__Gate_d_d__Moat_d__005aba60,
                DAT_TroopValueState.attackInfo.playerInfo[DAT_TroopValueState.attackInfo.attacker - 1].town1,
                DAT_TroopValueState.attackInfo.playerInfo[DAT_TroopValueState.attackInfo.attacker - 1].town3,
                DAT_TroopValueState.attackInfo.playerInfo[DAT_TroopValueState.attackInfo.attacker - 1].gate1,
                DAT_TroopValueState.attackInfo.playerInfo[DAT_TroopValueState.attackInfo.attacker - 1].gate2,
                DAT_TroopValueState.attackInfo.playerInfo[DAT_TroopValueState.attackInfo.attacker - 1].moat1,
                DAT_TroopValueState.attackInfo.playerInfo[DAT_TroopValueState.attackInfo.attacker - 1].moat3,
                DAT_TroopValueState.attackInfo.lord1, DAT_TroopValueState.attackInfo.lord2);
            DAT_TextManagerObject.renderTextToScreen(
                textBuffer, column1X, y + 80, Text::TTA_LEFT, Rendering::Colors::COL_FFFFFF, 18, FALSE, 0);
            OS::_sprintf(textBuffer, s_High_d_d_d__Arch_d_d_d__P_005aba2c, DAT_TroopValueState.attackInfo.high1,
                DAT_TroopValueState.attackInfo.high2, DAT_TroopValueState.attackInfo.high3,
                DAT_TroopValueState.attackInfo.arch1, DAT_TroopValueState.attackInfo.arch2,
                DAT_TroopValueState.attackInfo.arch3, DAT_TroopValueState.attackInfo.people1,
                DAT_TroopValueState.attackInfo.people2, DAT_TroopValueState.attackInfo.people3);
            DAT_TextManagerObject.renderTextToScreen(
                textBuffer, column1X, y + 96, Text::TTA_LEFT, Rendering::Colors::COL_FFFFFF, 18, FALSE, 0);
            OS::_sprintf(textBuffer, s_Wide_d_d_d__005aba1c,
                DAT_TroopValueState.attackInfo.playerInfo[DAT_TroopValueState.attackInfo.attacker - 1].wide1,
                DAT_TroopValueState.attackInfo.playerInfo[DAT_TroopValueState.attackInfo.attacker - 1].wide2,
                DAT_TroopValueState.attackInfo.playerInfo[DAT_TroopValueState.attackInfo.attacker - 1].wide3);
            DAT_TextManagerObject.renderTextToScreen(
                textBuffer, column1X, y + 112, Text::TTA_LEFT, Rendering::Colors::COL_FFFFFF, 18, FALSE, 0);
            OS::_sprintf(textBuffer, s_Archer_points_d__Next_d_005aba00, DAT_TroopValueState.attackInfo.archerPoints,
                DAT_TroopValueState.attackInfo.archerPointsNext);
            DAT_TextManagerObject.renderTextToScreen(
                textBuffer, column1X, y + 128, Text::TTA_LEFT, Rendering::Colors::COL_FFFFFF, 18, FALSE, 0);
            OS::_sprintf(textBuffer, s_Support_points_d__Next_d_005ab9e4, DAT_TroopValueState.attackInfo.supportPoints,
                DAT_TroopValueState.attackInfo.supportPointsNext);
            DAT_TextManagerObject.renderTextToScreen(
                textBuffer, column1X, y + 144, Text::TTA_LEFT, Rendering::Colors::COL_FFFFFF, 18, FALSE, 0);
            OS::_sprintf(textBuffer, s_Tent_points_d__Next_d_005ab9c8, DAT_TroopValueState.attackInfo.tentPoints,
                DAT_TroopValueState.attackInfo.tentPointsNext);
            DAT_TextManagerObject.renderTextToScreen(
                textBuffer, column1X, y + 160, Text::TTA_LEFT, Rendering::Colors::COL_FFFFFF, 18, FALSE, 0);
            OS::_sprintf(textBuffer, s_ai_troops__A_d_X_d_S_d_P_d_M_005ab988,
                DAT_TroopValueState.attackInfo.aiTribeSizesPerTribeType[AI::Tribes::AITT_ARCHERS],
                DAT_TroopValueState.attackInfo.aiTribeSizesPerTribeType[AI::Tribes::AITT_CROSSBOWMEN],
                DAT_TroopValueState.attackInfo.aiTribeSizesPerTribeType[AI::Tribes::AITT_SPEARMEN],
                DAT_TroopValueState.attackInfo.aiTribeSizesPerTribeType[AI::Tribes::AITT_PIKEMEN],
                DAT_TroopValueState.attackInfo.aiTribeSizesPerTribeType[AI::Tribes::AITT_MACEMEN],
                DAT_TroopValueState.attackInfo.aiTribeSizesPerTribeType[AI::Tribes::AITT_SWORDSMEN],
                DAT_TroopValueState.attackInfo.aiTribeSizesPerTribeType[AI::Tribes::AITT_KNIGHTS],
                DAT_TroopValueState.attackInfo.aiTribeSizesPerTribeType[AI::Tribes::AITT_LADDERMEN],
                DAT_TroopValueState.attackInfo.aiTribeSizesPerTribeType[AI::Tribes::AITT_ENGINEERS],
                DAT_TroopValueState.attackInfo.aiTribeSizesPerTribeType[AI::Tribes::AITT_TUNNELERS]);
            DAT_TextManagerObject.renderTextToScreen(
                textBuffer, column1X, y + 176, Text::TTA_LEFT, Rendering::Colors::COL_FFFFFF, 18, FALSE, 0);
            OS::_sprintf(textBuffer, s_killed_d_lost_d_AI_troops_d_005ab968,
                DAT_GameState.playerDataArray[1].troopsKilled, DAT_GameState.playerDataArray[1].troopsLost,
                DAT_TroopValueState.attackInfo.aiTroops);
            DAT_TextManagerObject.renderTextToScreen(
                textBuffer, column1X, y + 192, Text::TTA_LEFT, Rendering::Colors::COL_FFFFFF, 18, FALSE, 0);
            OS::_sprintf(textBuffer, s_Points___d___d___d___d___d___d____005ab93c,
                DAT_TroopValueState.attackInfo.playerTotalTroopValueArray[0],
                DAT_TroopValueState.attackInfo.playerTotalTroopValueArray[1],
                DAT_TroopValueState.attackInfo.playerTotalTroopValueArray[2],
                DAT_TroopValueState.attackInfo.playerTotalTroopValueArray[3],
                DAT_TroopValueState.attackInfo.playerTotalTroopValueArray[4],
                DAT_TroopValueState.attackInfo.playerTotalTroopValueArray[5],
                DAT_TroopValueState.attackInfo.playerTotalTroopValueArray[6],
                DAT_TroopValueState.attackInfo.playerTotalTroopValueArray[7],
                DAT_TroopValueState.attackInfo.playerTotalTroopValueArray[8]);
            DAT_TextManagerObject.renderTextToScreen(
                textBuffer, column1X, y + 208, Text::TTA_LEFT, Rendering::Colors::COL_FFFFFF, 18, FALSE, 0);
        }

    }
}
}
