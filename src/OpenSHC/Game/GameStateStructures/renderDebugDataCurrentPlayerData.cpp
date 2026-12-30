#include "../GameStateStructures.func.hpp"

#include "OpenSHC/Text/TextManager.func.hpp"
#include "OpenSHC/Rendering/Colors/ColorsEnum.hpp"
#include "OpenSHC/Text/TextAlignment.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"
#include "OpenSHC/string-macros.hpp"

#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_EntityState.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_LandscapeState.hpp"
#include "OpenSHC/Globals/DAT_PathFindingState.hpp"
#include "OpenSHC/Globals/DAT_TextManagerObject.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_TribesState.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"

namespace OpenSHC {
namespace Game {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0045A290
    // FUNCTION: STRONGHOLDCRUSADER 0x0045A060
    void GameStateStructures::renderDebugDataCurrentPlayerData(int x, int y, int width, int height)
    {
        int rowY;
        int const number = DAT_GameSynchronyState.currentPlayerSlotID;
        int const textX = x + 4;
        DAT_TextManagerObject.renderTextToScreen(
            S_PLAYER_005A5268, textX, y + 14, Text::TTA_LEFT, Rendering::Colors::COL_FFFFFF, 18, FALSE, 0);
        DAT_TextManagerObject.renderNumberToScreenWithBlend(
            number, x + 6, y + 14, Text::TTA_LEFT, Rendering::Colors::COL_0080FF, 18, TRUE, 0);
        DAT_TextManagerObject.renderTextToScreen(
            S___005A2280, textX, y + 28, Text::TTA_LEFT, Rendering::Colors::COL_FFFFFF, 18, FALSE, 0);
        for (int resourceType = 0; resourceType < 25; ++resourceType) {
            DAT_TextManagerObject.renderNumberToScreenWithBlend(
                this->playerDataArray[number].currentResources[resourceType], textX, y + 28, Text::TTA_LEFT,
                Rendering::Colors::COL_0080FF, 18, TRUE, 0);
            DAT_TextManagerObject.renderTextToScreen(
                S___005A2280, textX, y + 28, Text::TTA_LEFT, Rendering::Colors::COL_FFFFFF, 18, TRUE, 0);
        }
        DAT_TextManagerObject.renderTextToScreen(
            S_TOTAL_ORGANISMS_005A5254, textX, y + 42, Text::TTA_LEFT, Rendering::Colors::COL_FFFFFF, 18, FALSE, 0);
        DAT_TextManagerObject.renderNumberToScreenWithBlend(DAT_LandscapeState.DAT_TotalOrganisms, x + 14, y + 42,
            Text::TTA_LEFT, Rendering::Colors::COL_0080FF, 18, TRUE, 0);
        DAT_TextManagerObject.renderTextToScreen(
            S_NEW_ORGANISMS_005A5244, x + 152, y + 42, Text::TTA_LEFT, Rendering::Colors::COL_FFFFFF, 18, FALSE, 0);
        DAT_TextManagerObject.renderNumberToScreenWithBlend(DAT_GameState.mapAndTime.newOrganisms, x + 164, y + 42,
            Text::TTA_LEFT, Rendering::Colors::COL_0080FF, 18, TRUE, 0);
        DAT_TextManagerObject.renderTextToScreen(
            S___005A2304, x + 164, y + 42, Text::TTA_LEFT, Rendering::Colors::COL_FFFFFF, 18, TRUE, 0);
        DAT_TextManagerObject.renderNumberToScreenWithBlend(DAT_GameState.mapAndTime.newOrganismsValue2, x + 164,
            y + 42, Text::TTA_LEFT, Rendering::Colors::COL_0080FF, 18, TRUE, 0);
        DAT_TextManagerObject.renderTextToScreen(
            S_CRC_005A523C, x + 302, y + 42, Text::TTA_LEFT, Rendering::Colors::COL_FFFFFF, 18, FALSE, 0);
        DAT_TextManagerObject.renderNumberToScreenWithBlend(DAT_GameSynchronyState.HASH_HashTotal[1] & 0xfff, x + 314,
            y + 42, Text::TTA_LEFT, Rendering::Colors::COL_0080FF, 18, TRUE, 0);
        DAT_TextManagerObject.renderTextToScreen(
            S_TOTAL_CHIMPS_005A522C, textX, y + 56, Text::TTA_LEFT, Rendering::Colors::COL_FFFFFF, 18, FALSE, 0);
        DAT_TextManagerObject.renderNumberToScreenWithBlend(this->playerDataArray[number].countEntities, x + 14, y + 56,
            Text::TTA_LEFT, Rendering::Colors::COL_0080FF, 18, TRUE, 0);
        DAT_TextManagerObject.renderTextToScreen(
            S_POP_005A5224, x + 152, y + 56, Text::TTA_LEFT, Rendering::Colors::COL_FFFFFF, 18, FALSE, 0);
        DAT_TextManagerObject.renderNumberToScreenWithBlend(this->playerDataArray[number].currentPopulation, x + 164,
            y + 56, Text::TTA_LEFT, Rendering::Colors::COL_0080FF, 18, TRUE, 0);
        DAT_TextManagerObject.renderTextToScreen(
            S_LAST_FOOD_005A5218, x + 302, y + 56, Text::TTA_LEFT, Rendering::Colors::COL_FFFFFF, 18, FALSE, 0);
        DAT_TextManagerObject.renderNumberToScreenWithBlend(this->playerDataArray[number].weeksWithoutFood, x + 314,
            y + 56, Text::TTA_LEFT, Rendering::Colors::COL_0080FF, 18, TRUE, 0);
        DAT_TextManagerObject.renderTextToScreen(
            S_LIGHTNING_COUNT_005A5208, textX, y + 70, Text::TTA_LEFT, Rendering::Colors::COL_FFFFFF, 18, FALSE, 0);
        DAT_TextManagerObject.renderNumberToScreenWithBlend(DAT_GameState.mapAndTime.treeSpreadCounter, x + 14, y + 70,
            Text::TTA_LEFT, Rendering::Colors::COL_0080FF, 18, TRUE, 0);
        DAT_TextManagerObject.renderTextToScreen(
            S_POWER_005A5200, x + 152, y + 70, Text::TTA_LEFT, Rendering::Colors::COL_FFFFFF, 18, FALSE, 0);
        DAT_TextManagerObject.renderNumberToScreenWithBlend(DAT_GameState.mapAndTime.treeSpreadInterval, x + 164,
            y + 70, Text::TTA_LEFT, Rendering::Colors::COL_0080FF, 18, TRUE, 0);
        DAT_TextManagerObject.renderTextToScreen(
            S_ENEMIES_005A51F4, x + 302, y + 70, Text::TTA_LEFT, Rendering::Colors::COL_FFFFFF, 18, FALSE, 0);
        DAT_TextManagerObject.renderNumberToScreenWithBlend(this->playerDataArray[number].totalEnemyUnitsCount, x + 314,
            y + 70, Text::TTA_LEFT, Rendering::Colors::COL_0080FF, 18, TRUE, 0);
        DAT_TextManagerObject.renderTextToScreen(
            S_POPULAR__005A51E8, textX, y + 84, Text::TTA_LEFT, Rendering::Colors::COL_FFFFFF, 18, FALSE, 0);
        DAT_TextManagerObject.renderNumberToScreenWithBlend(this->playerDataArray[number].popularity, x + 14, y + 84,
            Text::TTA_LEFT, Rendering::Colors::COL_0080FF, 18, TRUE, 0);
        DAT_TextManagerObject.renderTextToScreen(
            S_CROWDING_005A51DC, x + 152, y + 84, Text::TTA_LEFT, Rendering::Colors::COL_FFFFFF, 18, FALSE, 0);
        DAT_TextManagerObject.renderNumberToScreenWithBlend(this->playerDataArray[number].crowding, x + 164, y + 84,
            Text::TTA_LEFT, Rendering::Colors::COL_0080FF, 18, TRUE, 0);
        DAT_TextManagerObject.renderTextToScreen(
            S_CAPACITY_005A51D0, x + 302, y + 84, Text::TTA_LEFT, Rendering::Colors::COL_FFFFFF, 18, FALSE, 0);
        DAT_TextManagerObject.renderNumberToScreenWithBlend(this->playerDataArray[number].populationCap, x + 314,
            y + 84, Text::TTA_LEFT, Rendering::Colors::COL_0080FF, 18, TRUE, 0);
        DAT_TextManagerObject.renderTextToScreen(
            S_VCLOCK_005A51C8, textX, y + 98, Text::TTA_LEFT, Rendering::Colors::COL_FFFFFF, 18, FALSE, 0);
        DAT_TextManagerObject.renderNumberToScreenWithBlend(this->playerDataArray[number].vclock, x + 14, y + 98,
            Text::TTA_LEFT, Rendering::Colors::COL_0080FF, 18, TRUE, 0);
        DAT_TextManagerObject.renderTextToScreen(
            S_LORD_KILLED_005A51B8, x + 152, y + 98, Text::TTA_LEFT, Rendering::Colors::COL_FFFFFF, 18, FALSE, 0);
        DAT_TextManagerObject.renderNumberToScreenWithBlend(this->playerDataArray[number].lordKilledByPlayerID, x + 164,
            y + 98, Text::TTA_LEFT, Rendering::Colors::COL_0080FF, 18, TRUE, 0);
        DAT_TextManagerObject.renderTextToScreen(
            S_ALE_RATE_005A51AC, x + 302, y + 98, Text::TTA_LEFT, Rendering::Colors::COL_FFFFFF, 18, FALSE, 0);
        DAT_TextManagerObject.renderNumberToScreenWithBlend(this->playerDataArray[number].aleRate, x + 314, y + 98,
            Text::TTA_LEFT, Rendering::Colors::COL_0080FF, 18, TRUE, 0);
        DAT_TextManagerObject.renderTextToScreen(
            S_FCN_MTRIBE_005A51A0, textX, y + 112, Text::TTA_LEFT, Rendering::Colors::COL_FFFFFF, 18, FALSE, 0);
        DAT_TextManagerObject.renderNumberToScreenWithBlend(
            DAT_TribesState.fcn_mtribe, x + 14, y + 112, Text::TTA_LEFT, Rendering::Colors::COL_0080FF, 18, TRUE, 0);
        DAT_TextManagerObject.renderTextToScreen(
            S_SKIPPED_ISOS_005A5190, x + 22, y + 112, Text::TTA_LEFT, Rendering::Colors::COL_FFFFFF, 18, TRUE, 0);
        DAT_TextManagerObject.renderNumberToScreenWithBlend(DAT_ViewportRenderState.DAT_skipped_isos, x + 34, y + 112,
            Text::TTA_LEFT, Rendering::Colors::COL_0080FF, 18, TRUE, 0);
        DAT_TextManagerObject.renderTextToScreen(
            S_MOAT_TILES_005A5184, textX, y + 126, Text::TTA_LEFT, Rendering::Colors::COL_FFFFFF, 18, FALSE, 0);
        DAT_TextManagerObject.renderNumberToScreenWithBlend(DAT_TileMapState.moatTileCount, x + 14, y + 126,
            Text::TTA_LEFT, Rendering::Colors::COL_0080FF, 18, TRUE, 0);
        rowY = y + 126;
        DAT_TextManagerObject.renderTextToScreen(
            S_GATE_LINKS_005A5178, x + 152, rowY, Text::TTA_LEFT, Rendering::Colors::COL_FFFFFF, 18, FALSE, 0);
        DAT_TextManagerObject.renderNumberToScreenWithBlend((int)(char)DAT_BuildingsState.buildings[19].gatePhase,
            x + 164, rowY, Text::TTA_LEFT, Rendering::Colors::COL_0080FF, 18, TRUE, 0);
        DAT_TextManagerObject.renderTextToScreen(
            S_FIRES_005A5170, x + 302, rowY, Text::TTA_LEFT, Rendering::Colors::COL_FFFFFF, 18, FALSE, 0);
        DAT_TextManagerObject.renderNumberToScreenWithBlend(
            DAT_EntityState.fireCount, x + 304, rowY, Text::TTA_LEFT, Rendering::Colors::COL_0080FF, 18, TRUE, 0);
        rowY = y + 140;
        DAT_TextManagerObject.renderTextToScreen(
            S_EASY__005A5168, textX, rowY, Text::TTA_LEFT, Rendering::Colors::COL_FFFFFF, 18, FALSE, 0);
        DAT_TextManagerObject.renderNumberToScreenWithBlend(
            DAT_PathFindingState.DAT_Easy, x + 14, rowY, Text::TTA_LEFT, Rendering::Colors::COL_0080FF, 18, TRUE, 0);
        DAT_TextManagerObject.renderTextToScreen(
            S_HARD__005A5160, x + 84, rowY, Text::TTA_LEFT, Rendering::Colors::COL_FFFFFF, 18, FALSE, 0);
        DAT_TextManagerObject.renderNumberToScreenWithBlend(
            DAT_PathFindingState.DAT_Hard, x + 94, rowY, Text::TTA_LEFT, Rendering::Colors::COL_0080FF, 18, TRUE, 0);
        DAT_TextManagerObject.renderTextToScreen(
            S_XM__005A515C, x + 174, rowY, Text::TTA_LEFT, Rendering::Colors::COL_FFFFFF, 18, FALSE, 0);
        DAT_TextManagerObject.renderNumberToScreenWithBlend(DAT_PathFindingState.searchNonmatchCount, x + 184, rowY,
            Text::TTA_LEFT, Rendering::Colors::COL_0080FF, 18, TRUE, 0);
        DAT_TextManagerObject.renderNumberToScreenWithBlend(DAT_PathFindingState.searchMatchCounter, x + 188, rowY,
            Text::TTA_LEFT, Rendering::Colors::COL_0080FF, 18, TRUE, 0);
        DAT_TextManagerObject.renderTextToScreen(
            S_ASS__005A5154, x + 252, rowY, Text::TTA_LEFT, Rendering::Colors::COL_FFFFFF, 18, FALSE, 0);
        DAT_TextManagerObject.renderNumberToScreenWithBlend(
            DAT_PathFindingState.DAT_Ass, x + 254, rowY, Text::TTA_LEFT, Rendering::Colors::COL_0080FF, 18, TRUE, 0);
        DAT_TextManagerObject.renderTextToScreen(
            S_1WYS__005A514C, x + 324, rowY, Text::TTA_LEFT, Rendering::Colors::COL_FFFFFF, 18, FALSE, 0);
        DAT_TextManagerObject.renderNumberToScreenWithBlend(
            DAT_PathFindingState.DAT_lWys, x + 326, rowY, Text::TTA_LEFT, Rendering::Colors::COL_0080FF, 18, TRUE, 0);
        DAT_TextManagerObject.renderTextToScreen(
            S_TEST_LIKELY__005A513C, textX, y + 154, Text::TTA_LEFT, Rendering::Colors::COL_FFFFFF, 18, FALSE, 0);
        DAT_TextManagerObject.renderNumberToScreenWithBlend(DAT_PathFindingState.DAT_Test_likely, x + 14, y + 154,
            Text::TTA_LEFT, Rendering::Colors::COL_0080FF, 18, TRUE, 0);
        DAT_TextManagerObject.renderTextToScreen(
            S_TEST_GATEHOUSE__005A5128, x + 154, y + 154, Text::TTA_LEFT, Rendering::Colors::COL_FFFFFF, 18, FALSE, 0);
        DAT_TextManagerObject.renderNumberToScreenWithBlend(DAT_PathFindingState.DAT_Test_gatehouse, x + 164, y + 154,
            Text::TTA_LEFT, Rendering::Colors::COL_0080FF, 18, TRUE, 0);
        DAT_TextManagerObject.renderTextToScreen(
            S_SPREADS__005A511C, textX, y + 168, Text::TTA_LEFT, Rendering::Colors::COL_FFFFFF, 18, FALSE, 0);
        DAT_TextManagerObject.renderNumberToScreenWithBlend(DAT_PathFindingState.calculations, x + 14, y + 168,
            Text::TTA_LEFT, Rendering::Colors::COL_0080FF, 18, TRUE, 0);
        DAT_TextManagerObject.renderTextToScreen(
            S_MINI_SPREADS__005A510C, x + 154, y + 168, Text::TTA_LEFT, Rendering::Colors::COL_FFFFFF, 18, FALSE, 0);
        DAT_TextManagerObject.renderNumberToScreenWithBlend(DAT_PathFindingState.DAT_Mini_spreads, x + 164, y + 168,
            Text::TTA_LEFT, Rendering::Colors::COL_0080FF, 18, TRUE, 0);
        DAT_TextManagerObject.renderTextToScreen(
            S_ENEMY_HIT__005A5100, textX, y + 182, Text::TTA_LEFT, Rendering::Colors::COL_FFFFFF, 18, FALSE, 0);
        for (int hitPlayerID = 0; hitPlayerID < 9; ++hitPlayerID) {
            DAT_TextManagerObject.renderNumberToScreenWithBlend(DAT_GameState.mapAndTime.emenyHitArray[hitPlayerID],
                textX + hitPlayerID * 20, y + 182, Text::TTA_LEFT, Rendering::Colors::COL_0080FF, 18, TRUE, 0);
        }
        rowY = y + 196;
        DAT_TextManagerObject.renderTextToScreen(
            S_TROOPS__005A50F4, textX, rowY, Text::TTA_LEFT, Rendering::Colors::COL_FFFFFF, 18, FALSE, 0);
        DAT_TextManagerObject.renderNumberToScreenWithBlend(this->playerDataArray[number].armySize, x + 14, rowY,
            Text::TTA_LEFT, Rendering::Colors::COL_0080FF, 18, TRUE, 0);
        DAT_TextManagerObject.renderTextToScreen(
            S_CHLIM__005A50EC, x + 24, rowY, Text::TTA_LEFT, Rendering::Colors::COL_FFFFFF, 18, TRUE, 0);
        DAT_TextManagerObject.renderNumberToScreenWithBlend(
            DAT_UnitsState.maxUnitCount, x + 34, rowY, Text::TTA_LEFT, Rendering::Colors::COL_0080FF, 18, TRUE, 0);
        DAT_TextManagerObject.renderTextToScreen(
            S_STLIM__005A50E4, x + 44, rowY, Text::TTA_LEFT, Rendering::Colors::COL_FFFFFF, 18, TRUE, 0);
        DAT_TextManagerObject.renderNumberToScreenWithBlend(DAT_BuildingsState.maxBuildingsCount, x + 54, rowY,
            Text::TTA_LEFT, Rendering::Colors::COL_0080FF, 18, TRUE, 0);
        DAT_TextManagerObject.renderTextToScreen(
            S_FLLIM__005A50DC, x + 64, rowY, Text::TTA_LEFT, Rendering::Colors::COL_FFFFFF, 18, TRUE, 0);
        DAT_TextManagerObject.renderNumberToScreenWithBlend(
            DAT_EntityState.maxEntityCount, x + 74, rowY, Text::TTA_LEFT, Rendering::Colors::COL_0080FF, 18, TRUE, 0);
        y += 210;
        DAT_TextManagerObject.renderTextToScreen(
            S_MOLIM__005A50D4, textX, y, Text::TTA_LEFT, Rendering::Colors::COL_FFFFFF, 18, FALSE, 0);
        DAT_TextManagerObject.renderNumberToScreenWithBlend(
            DAT_TileMapState.currentMoatCount, x + 14, y, Text::TTA_LEFT, Rendering::Colors::COL_0080FF, 18, TRUE, 0);
        DAT_TextManagerObject.renderTextToScreen(
            S_ORLIM__005A50CC, x + 24, y, Text::TTA_LEFT, Rendering::Colors::COL_FFFFFF, 18, TRUE, 0);
        DAT_TextManagerObject.renderNumberToScreenWithBlend(
            DAT_LandscapeState.maxTreeCount, x + 34, y, Text::TTA_LEFT, Rendering::Colors::COL_0080FF, 18, TRUE, 0);
        DAT_TextManagerObject.renderTextToScreen(
            S_PDLIM__005A50C4, x + 44, y, Text::TTA_LEFT, Rendering::Colors::COL_FFFFFF, 18, TRUE, 0);
        DAT_TextManagerObject.renderNumberToScreenWithBlend(
            DAT_TileMapState.maxPitchDitchCount, x + 54, y, Text::TTA_LEFT, Rendering::Colors::COL_0080FF, 18, TRUE, 0);
    }

}
}
