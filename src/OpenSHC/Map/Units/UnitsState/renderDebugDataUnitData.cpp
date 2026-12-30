#include "../UnitsState.func.hpp"

#include "OpenSHC/Text/TextManager.func.hpp"
#include "OpenSHC/Rendering/Colors/ColorsEnum.hpp"
#include "OpenSHC/Text/TextAlignment.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"
#include "OpenSHC/string-macros.hpp"

#include "OpenSHC/Globals/DAT_EntityState.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_PathFindingState.hpp"
#include "OpenSHC/Globals/DAT_TextManagerObject.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0053A9D0
        // FUNCTION: STRONGHOLDCRUSADER 0x0053A5B0
        void UnitsState::renderDebugDataUnitData(int x, int y, int total, int high)

        {
            int _selectedUnitID = this->lastSelectedUnitID;
            int _ownerID = this->units[_selectedUnitID].owner;
            int _tribeID = this->units[_selectedUnitID].tribeID;
            int _lineY;
            int _column0 = x + 2;
            if (_selectedUnitID <= 0) {
                DAT_TextManagerObject.renderTextToScreen(S_NOT_WATCHING_A_CHIMP_005ABDE0, _column0, y,
                    OpenSHC::Text::TTA_LEFT, OpenSHC::Rendering::Colors::COL_FFFFFF, 18, FALSE, 0);
                _lineY = y + 14;
                DAT_TextManagerObject.renderTextToScreen(S_TOTAL_CHIMPS__005ABDD0, _column0, _lineY,
                    OpenSHC::Text::TTA_LEFT, OpenSHC::Rendering::Colors::COL_FFFFFF, 18, FALSE, 0);
                DAT_TextManagerObject.renderNumberToScreenWithBlend(this->unitCount, _column0, _lineY,
                    OpenSHC::Text::TTA_LEFT, OpenSHC::Rendering::Colors::COL_0080FF, 18, TRUE, 0);
                DAT_TextManagerObject.renderTextToScreen(S_TOTAL_FLIES__005ABDC0, _column0 + 30, _lineY,
                    OpenSHC::Text::TTA_LEFT, OpenSHC::Rendering::Colors::COL_FFFFFF, 18, TRUE, 0);
                DAT_TextManagerObject.renderNumberToScreenWithBlend(DAT_EntityState.totalEntityCount, _column0 + 30,
                    _lineY, OpenSHC::Text::TTA_LEFT, OpenSHC::Rendering::Colors::COL_0080FF, 18, TRUE, 0);
                _lineY = y + 28;
                DAT_TextManagerObject.renderTextToScreen(S_NO_OF_TELEPORTS__005ABDAC, _column0, _lineY,
                    OpenSHC::Text::TTA_LEFT, OpenSHC::Rendering::Colors::COL_FFFFFF, 18, FALSE, 0);
                DAT_TextManagerObject.renderNumberToScreenWithBlend(DAT_PathFindingState.numberOfClimbTeleports,
                    _column0, _lineY, OpenSHC::Text::TTA_LEFT, OpenSHC::Rendering::Colors::COL_0080FF, 18, TRUE, 0);
                DAT_TextManagerObject.renderTextToScreen(S_GREATEST_LOADING__005ABD98, _column0 + 120, _lineY,
                    OpenSHC::Text::TTA_LEFT, OpenSHC::Rendering::Colors::COL_FFFFFF, 18, FALSE, 0);
                DAT_TextManagerObject.renderNumberToScreenWithBlend(DAT_PathFindingState.debugGreatestClimbLoading,
                    _column0 + 120, _lineY, OpenSHC::Text::TTA_LEFT, OpenSHC::Rendering::Colors::COL_0080FF, 18, TRUE,
                    0);
                DAT_TextManagerObject.renderTextToScreen(S_TOTAL_ZONES__005ABD88, _column0, y + 42,
                    OpenSHC::Text::TTA_LEFT, OpenSHC::Rendering::Colors::COL_FFFFFF, 18, FALSE, 0);
                DAT_TextManagerObject.renderNumberToScreenWithBlend(DAT_PathFindingState.totalZones, _column0, y + 42,
                    OpenSHC::Text::TTA_LEFT, OpenSHC::Rendering::Colors::COL_0080FF, 18, TRUE, 0);
                DAT_TextManagerObject.renderTextToScreen(S_LOST_CHIMPS__005ABD78, _column0, y + 84,
                    OpenSHC::Text::TTA_LEFT, OpenSHC::Rendering::Colors::COL_FFFFFF, 18, FALSE, 0);
                DAT_TextManagerObject.renderNumberToScreenWithBlend(this->lostChimps, _column0, y + 84,
                    OpenSHC::Text::TTA_LEFT, OpenSHC::Rendering::Colors::COL_0080FF, 18, TRUE, 0);
                return;
            }
            DAT_TextManagerObject.renderTextToScreen(S_WATCHING_CHIMP__005ABD64, _column0, y, OpenSHC::Text::TTA_LEFT,
                OpenSHC::Rendering::Colors::COL_FFFFFF, 18, FALSE, 0);
            DAT_TextManagerObject.renderNumberToScreenWithBlend(_selectedUnitID, _column0, y, OpenSHC::Text::TTA_LEFT,
                OpenSHC::Rendering::Colors::COL_0080FF, 18, TRUE, 0);
            int _column1 = _column0 + 30;
            DAT_TextManagerObject.renderTextToScreen(S_TYPE__005ABD5C, _column1, y, OpenSHC::Text::TTA_LEFT,
                OpenSHC::Rendering::Colors::COL_FFFFFF, 18, TRUE, 0);
            DAT_TextManagerObject.renderNumberToScreenWithBlend(this->units[_selectedUnitID].unitType, _column1, y,
                OpenSHC::Text::TTA_LEFT, OpenSHC::Rendering::Colors::COL_0080FF, 18, TRUE, 0);
            int _column2 = _column0 + 60;
            DAT_TextManagerObject.renderTextToScreen(S_PLAYER__005ABD50, _column2, y, OpenSHC::Text::TTA_LEFT,
                OpenSHC::Rendering::Colors::COL_FFFFFF, 18, TRUE, 0);
            DAT_TextManagerObject.renderNumberToScreenWithBlend(
                _ownerID, _column2, y, OpenSHC::Text::TTA_LEFT, OpenSHC::Rendering::Colors::COL_0080FF, 18, TRUE, 0);
            int _column3 = _column0 + 90;
            DAT_TextManagerObject.renderTextToScreen(S_STATUS__005ABD44, _column3, y, OpenSHC::Text::TTA_LEFT,
                OpenSHC::Rendering::Colors::COL_FFFFFF, 18, TRUE, 0);
            DAT_TextManagerObject.renderNumberToScreenWithBlend(this->units[_selectedUnitID].logicalState, _column3, y,
                OpenSHC::Text::TTA_LEFT, OpenSHC::Rendering::Colors::COL_0080FF, 18, TRUE, 0);
            DAT_TextManagerObject.renderTextToScreen(S_DYING__005ABD3C, _column0, y + 14, OpenSHC::Text::TTA_LEFT,
                OpenSHC::Rendering::Colors::COL_FFFFFF, 18, FALSE, 0);
            DAT_TextManagerObject.renderNumberToScreenWithBlend(this->units[_selectedUnitID].dying, _column0, y + 14,
                OpenSHC::Text::TTA_LEFT, OpenSHC::Rendering::Colors::COL_0080FF, 18, TRUE, 0);
            DAT_TextManagerObject.renderTextToScreen(S_NEXT_CHIMP__005ABD2C, _column1, y + 14, OpenSHC::Text::TTA_LEFT,
                OpenSHC::Rendering::Colors::COL_FFFFFF, 18, TRUE, 0);
            DAT_TextManagerObject.renderNumberToScreenWithBlend(this->units[_selectedUnitID].nextUnitOnTheSameTile,
                _column1, y + 14, OpenSHC::Text::TTA_LEFT, OpenSHC::Rendering::Colors::COL_0080FF, 18, TRUE, 0);
            DAT_TextManagerObject.renderTextToScreen(S_USING_TELEPORT__005ABD18, _column2, y + 14,
                OpenSHC::Text::TTA_LEFT, OpenSHC::Rendering::Colors::COL_FFFFFF, 18, TRUE, 0);
            DAT_TextManagerObject.renderNumberToScreenWithBlend(this->units[_selectedUnitID].usingTeleport, _column2,
                y + 14, OpenSHC::Text::TTA_LEFT, OpenSHC::Rendering::Colors::COL_0080FF, 18, TRUE, 0);
            DAT_TextManagerObject.renderTextToScreen(S_ELBOWED__005ABD0C, _column3, y + 14, OpenSHC::Text::TTA_LEFT,
                OpenSHC::Rendering::Colors::COL_FFFFFF, 18, TRUE, 0);
            DAT_TextManagerObject.renderNumberToScreenWithBlend(this->units[_selectedUnitID].unitOrderWhenOnSameTile,
                _column3, y + 14, OpenSHC::Text::TTA_LEFT, OpenSHC::Rendering::Colors::COL_0080FF, 18, TRUE, 0);
            int _column4 = _column0 + 120;
            DAT_TextManagerObject.renderTextToScreen(S_SLOTH__005ABD04, _column4, y + 14, OpenSHC::Text::TTA_LEFT,
                OpenSHC::Rendering::Colors::COL_FFFFFF, 18, TRUE, 0);
            DAT_TextManagerObject.renderNumberToScreenWithBlend(this->units[_selectedUnitID].moveDelay, _column4,
                y + 14, OpenSHC::Text::TTA_LEFT, OpenSHC::Rendering::Colors::COL_0080FF, 18, TRUE, 0);
            DAT_TextManagerObject.renderTextToScreen(S_ENEMYD_005ABCFC, _column0, y + 28, OpenSHC::Text::TTA_LEFT,
                OpenSHC::Rendering::Colors::COL_FFFFFF, 18, FALSE, 0);
            DAT_TextManagerObject.renderNumberToScreenWithBlend(this->units[_selectedUnitID].closestEnemyMicroDistance,
                _column0, y + 28, OpenSHC::Text::TTA_LEFT, OpenSHC::Rendering::Colors::COL_0080FF, 18, TRUE, 0);
            DAT_TextManagerObject.renderTextToScreen(S_ENEMIES_005A51F4, _column1, y + 28, OpenSHC::Text::TTA_LEFT,
                OpenSHC::Rendering::Colors::COL_FFFFFF, 18, TRUE, 0);
            DAT_TextManagerObject.renderNumberToScreenWithBlend(DAT_GameState.playerDataArray[_ownerID].enemies,
                _column1, y + 28, OpenSHC::Text::TTA_LEFT, OpenSHC::Rendering::Colors::COL_0080FF, 18, TRUE, 0);
            DAT_TextManagerObject.renderTextToScreen(S_FACING_005ABCF4, _column2, y + 28, OpenSHC::Text::TTA_LEFT,
                OpenSHC::Rendering::Colors::COL_FFFFFF, 18, TRUE, 0);
            DAT_TextManagerObject.renderNumberToScreenWithBlend(this->units[_selectedUnitID].facingDirection, _column2,
                y + 28, OpenSHC::Text::TTA_LEFT, OpenSHC::Rendering::Colors::COL_0080FF, 18, TRUE, 0);
            DAT_TextManagerObject.renderTextToScreen(S_JUMP_005ABCEC, _column3, y + 28, OpenSHC::Text::TTA_LEFT,
                OpenSHC::Rendering::Colors::COL_FFFFFF, 18, TRUE, 0);
            DAT_TextManagerObject.renderNumberToScreenWithBlend(this->units[_selectedUnitID].buildingHeight, _column3,
                y + 28, OpenSHC::Text::TTA_LEFT, OpenSHC::Rendering::Colors::COL_0080FF, 18, TRUE, 0);
            DAT_TextManagerObject.renderTextToScreen(S_Z_005ABCE8, _column4, y + 28, OpenSHC::Text::TTA_LEFT,
                OpenSHC::Rendering::Colors::COL_FFFFFF, 18, TRUE, 0);
            DAT_TextManagerObject.renderNumberToScreenWithBlend(this->units[_selectedUnitID].terrainOrClimbHeight,
                _column4, y + 28, OpenSHC::Text::TTA_LEFT, OpenSHC::Rendering::Colors::COL_0080FF, 18, TRUE, 0);
            DAT_TextManagerObject.renderTextToScreen(S_AI_STATUS_005ABCDC, _column0, y + 42, OpenSHC::Text::TTA_LEFT,
                OpenSHC::Rendering::Colors::COL_FFFFFF, 18, FALSE, 0);
            DAT_TextManagerObject.renderNumberToScreenWithBlend(this->units[_selectedUnitID].state.generic, _column0,
                y + 42, OpenSHC::Text::TTA_LEFT, OpenSHC::Rendering::Colors::COL_0080FF, 18, TRUE, 0);
            DAT_TextManagerObject.renderTextToScreen(S_ANIM_FRAME_NO_005ABCCC, _column1, y + 42,
                OpenSHC::Text::TTA_LEFT, OpenSHC::Rendering::Colors::COL_FFFFFF, 18, TRUE, 0);
            DAT_TextManagerObject.renderNumberToScreenWithBlend(this->units[_selectedUnitID].animationCycleNumber,
                _column1, y + 42, OpenSHC::Text::TTA_LEFT, OpenSHC::Rendering::Colors::COL_0080FF, 18, TRUE, 0);
            DAT_TextManagerObject.renderTextToScreen(S_GFX_NO_005ABCC4, _column2, y + 42, OpenSHC::Text::TTA_LEFT,
                OpenSHC::Rendering::Colors::COL_FFFFFF, 18, TRUE, 0);
            DAT_TextManagerObject.renderNumberToScreenWithBlend(this->units[_selectedUnitID].gfxNumber, _column2,
                y + 42, OpenSHC::Text::TTA_LEFT, OpenSHC::Rendering::Colors::COL_0080FF, 18, TRUE, 0);
            DAT_TextManagerObject.renderTextToScreen(S_LOOK_4_ENEMY_005ABCB4, _column0, y + 56, OpenSHC::Text::TTA_LEFT,
                OpenSHC::Rendering::Colors::COL_FFFFFF, 18, FALSE, 0);
            DAT_TextManagerObject.renderNumberToScreenWithBlend(this->units[_selectedUnitID].lookForEnemy, _column0,
                y + 56, OpenSHC::Text::TTA_LEFT, OpenSHC::Rendering::Colors::COL_0080FF, 18, TRUE, 0);
            DAT_TextManagerObject.renderTextToScreen(S_ATTACKED_BY_005ABCA4, _column1, y + 56, OpenSHC::Text::TTA_LEFT,
                OpenSHC::Rendering::Colors::COL_FFFFFF, 18, TRUE, 0);
            DAT_TextManagerObject.renderNumberToScreenWithBlend(this->units[_selectedUnitID].attackedBy, _column1,
                y + 56, OpenSHC::Text::TTA_LEFT, OpenSHC::Rendering::Colors::COL_0080FF, 18, TRUE, 0);
            DAT_TextManagerObject.renderTextToScreen(S_HPS_005ABC9C, _column2, y + 56, OpenSHC::Text::TTA_LEFT,
                OpenSHC::Rendering::Colors::COL_FFFFFF, 18, TRUE, 0);
            DAT_TextManagerObject.renderNumberToScreenWithBlend(this->units[_selectedUnitID].health, _column2, y + 56,
                OpenSHC::Text::TTA_LEFT, OpenSHC::Rendering::Colors::COL_0080FF, 18, TRUE, 0);
            DAT_TextManagerObject.renderTextToScreen(S_HUNTED_BY_005ABC90, _column3, y + 56, OpenSHC::Text::TTA_LEFT,
                OpenSHC::Rendering::Colors::COL_FFFFFF, 18, TRUE, 0);
            DAT_TextManagerObject.renderNumberToScreenWithBlend(this->units[_selectedUnitID].huntedBy, _column3, y + 56,
                OpenSHC::Text::TTA_LEFT, OpenSHC::Rendering::Colors::COL_0080FF, 18, TRUE, 0);
            DAT_TextManagerObject.renderTextToScreen(S_TARGET_TYPE_005ABC80, _column0, y + 70, OpenSHC::Text::TTA_LEFT,
                OpenSHC::Rendering::Colors::COL_FFFFFF, 18, FALSE, 0);
            DAT_TextManagerObject.renderNumberToScreenWithBlend(this->units[_selectedUnitID].targetingType, _column0,
                y + 70, OpenSHC::Text::TTA_LEFT, OpenSHC::Rendering::Colors::COL_0080FF, 18, TRUE, 0);
            DAT_TextManagerObject.renderTextToScreen(S_SEATED_005ABC78, _column1, y + 70, OpenSHC::Text::TTA_LEFT,
                OpenSHC::Rendering::Colors::COL_FFFFFF, 18, TRUE, 0);
            DAT_TextManagerObject.renderNumberToScreenWithBlend(this->units[_selectedUnitID].seated, _column1, y + 70,
                OpenSHC::Text::TTA_LEFT, OpenSHC::Rendering::Colors::COL_0080FF, 18, TRUE, 0);
            DAT_TextManagerObject.renderTextToScreen(S_VANISH_005ABC70, _column2, y + 70, OpenSHC::Text::TTA_LEFT,
                OpenSHC::Rendering::Colors::COL_FFFFFF, 18, TRUE, 0);
            DAT_TextManagerObject.renderNumberToScreenWithBlend(this->units[_selectedUnitID].vanish, _column2, y + 70,
                OpenSHC::Text::TTA_LEFT, OpenSHC::Rendering::Colors::COL_0080FF, 18, TRUE, 0);
            DAT_TextManagerObject.renderTextToScreen(S_WAS_ON_STONE_GATE_005ABC5C, _column3, y + 70,
                OpenSHC::Text::TTA_LEFT, OpenSHC::Rendering::Colors::COL_FFFFFF, 18, TRUE, 0);
            DAT_TextManagerObject.renderNumberToScreenWithBlend(this->units[_selectedUnitID].wasOnStoneGate, _column3,
                y + 70, OpenSHC::Text::TTA_LEFT, OpenSHC::Rendering::Colors::COL_0080FF, 18, TRUE, 0);
            DAT_TextManagerObject.renderTextToScreen(S_IDLE_005ABC54, _column0, y + 84, OpenSHC::Text::TTA_LEFT,
                OpenSHC::Rendering::Colors::COL_FFFFFF, 18, FALSE, 0);
            DAT_TextManagerObject.renderNumberToScreenWithBlend(DAT_UnitsState.units[_selectedUnitID].idle, _column0,
                y + 84, OpenSHC::Text::TTA_LEFT, OpenSHC::Rendering::Colors::COL_0080FF, 18, TRUE, 0);
            DAT_TextManagerObject.renderTextToScreen(S_TARGET_005ABC4C, _column1, y + 84, OpenSHC::Text::TTA_LEFT,
                OpenSHC::Rendering::Colors::COL_FFFFFF, 18, TRUE, 0);
            DAT_TextManagerObject.renderNumberToScreenWithBlend(DAT_UnitsState.units[_selectedUnitID].target, _column1,
                y + 84, OpenSHC::Text::TTA_LEFT, OpenSHC::Rendering::Colors::COL_0080FF, 18, TRUE, 0);
            DAT_TextManagerObject.renderTextToScreen(S_BANKED_005ABC44, _column2, y + 84, OpenSHC::Text::TTA_LEFT,
                OpenSHC::Rendering::Colors::COL_FFFFFF, 18, TRUE, 0);
            DAT_TextManagerObject.renderNumberToScreenWithBlend(DAT_UnitsState.units[_selectedUnitID].banked, _column2,
                y + 84, OpenSHC::Text::TTA_LEFT, OpenSHC::Rendering::Colors::COL_0080FF, 18, TRUE, 0);
            _lineY = y + 98;
            DAT_TextManagerObject.renderTextToScreen(S_WORKING_005ABC38, _column0, _lineY, OpenSHC::Text::TTA_LEFT,
                OpenSHC::Rendering::Colors::COL_FFFFFF, 18, FALSE, 0);
            DAT_TextManagerObject.renderNumberToScreenWithBlend(
                DAT_UnitsState.units[_selectedUnitID].workTimers[DAT_UnitsState.units[_selectedUnitID].working],
                _column0, _lineY, OpenSHC::Text::TTA_LEFT, OpenSHC::Rendering::Colors::COL_0080FF, 18, TRUE, 0);
            DAT_TextManagerObject.renderTextToScreen(S_AV_005ABC34, _column1, _lineY, OpenSHC::Text::TTA_LEFT,
                OpenSHC::Rendering::Colors::COL_FFFFFF, 18, TRUE, 0);
            DAT_TextManagerObject.renderNumberToScreenWithBlend(DAT_UnitsState.units[_selectedUnitID].av, _column1,
                _lineY, OpenSHC::Text::TTA_LEFT, OpenSHC::Rendering::Colors::COL_0080FF, 18, TRUE, 0);
            DAT_TextManagerObject.renderTextToScreen(S_BLESS_005ABC2C, _column2, _lineY, OpenSHC::Text::TTA_LEFT,
                OpenSHC::Rendering::Colors::COL_FFFFFF, 18, TRUE, 0);
            DAT_TextManagerObject.renderNumberToScreenWithBlend(DAT_UnitsState.units[_selectedUnitID].blessedAmount,
                _column2, _lineY, OpenSHC::Text::TTA_LEFT, OpenSHC::Rendering::Colors::COL_0080FF, 18, TRUE, 0);
            DAT_TextManagerObject.renderTextToScreen(S_TRIBE_005ABC24, _column3, _lineY, OpenSHC::Text::TTA_LEFT,
                OpenSHC::Rendering::Colors::COL_FFFFFF, 18, TRUE, 0);
            DAT_TextManagerObject.renderNumberToScreenWithBlend(_tribeID, _column3, _lineY, OpenSHC::Text::TTA_LEFT,
                OpenSHC::Rendering::Colors::COL_0080FF, 18, TRUE, 0);
            DAT_TextManagerObject.renderTextToScreen(S_SA_005ABC20, _column4, _lineY, OpenSHC::Text::TTA_LEFT,
                OpenSHC::Rendering::Colors::COL_FFFFFF, 18, TRUE, 0);
            DAT_TextManagerObject.renderNumberToScreenWithBlend(this->units[_selectedUnitID].SA, _column4, _lineY,
                OpenSHC::Text::TTA_LEFT, OpenSHC::Rendering::Colors::COL_0080FF, 18, TRUE, 0);
        }

    }
}
}
