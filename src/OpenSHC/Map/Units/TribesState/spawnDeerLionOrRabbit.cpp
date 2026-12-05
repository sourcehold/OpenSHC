#include "../../../Map.func.hpp"

#include "OpenSHC/Map/Units/TribesState.func.hpp"
#include "OpenSHC/Map/Units/UnitsState.func.hpp"
#include "OpenSHC/Map/Units/UnitType.hpp"
#include "OpenSHC/UI/Enums/MenuViewType.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"
#include "OpenSHC/Globals/SEC_RNG.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        using Map::Units::UnitType;
        using UI::Enums::MenuViewType;
        using WindowsHelper::Enums::BOOLEnum;

        /*
          The tribe is reached through a TribesState pointer shifted by the tribe, as in
          trimTribeToSize: the original keeps `lea esi, [eax + ecx]` and reads every field
          at its offset in TribesState. The sizes are compared sixteen bits wide
          (`cmp cx, di`), so they are shorts. The reads of the spawn position, terrain
          height, herd sizes and RNG byte are in the order that puts x and y in ebx and ebp.
         */
        // FUNCTION: STRONGHOLDCRUSADER 0x00525F20
        BOOLEnum TribesState::spawnDeerLionOrRabbit(int tribeID, int spawnInterval, UnitType unitType)
        {
            if (DAT_GameCore::instance.currentMenuViewType == UI::Enums::MVT_MAP_EDITOR_LANDSCAPING) {
                return FALSE;
            }
            if (tribeID <= 0) {
                return FALSE;
            }
            if (this->tribes[tribeID].predatorNearby != 0) {
                return FALSE;
            }
            TribesState* const _tb = (TribesState*)((char*)this + tribeID * sizeof(Tribe));
            int const targetUnitID = _tb->tribes[0].selectionTargetUnitID;
            int unitID = targetUnitID;
            if (unitType == Map::Units::UT_ANTELOPESHDEER) {
                unitID = MACRO_CALL_MEMBER(Map::Units::TribesState_Func::getNonDyingUnit, this)(tribeID);
                if (unitID == 0) {
                    unitID = targetUnitID;
                }
            }
            int const x = DAT_UnitsState::instance.units[unitID].x;
            int const y = DAT_UnitsState::instance.units[unitID].y;
            int const terrainHeight = DAT_UnitsState::instance.units[unitID].terrainOrClimbHeight;
            short const herdMinSize = _tb->tribes[0].herdMinSize;
            short const size = _tb->tribes[0].size;
            int const rng = (byte)SEC_RNG::instance.currentNumber2 & 0x7f;
            if (size <= herdMinSize) {
                spawnInterval = spawnInterval / 4;
            }
            _tb->tribes[0].field_0x284 = _tb->tribes[0].field_0x284 + 1;
            if ((short)_tb->tribes[0].field_0x284 < spawnInterval) {
                return FALSE;
            }
            _tb->tribes[0].field_0x284 = 0;
            if (size >= _tb->tribes[0].herdMaxSize) {
                return FALSE;
            }
            int chance;
            if (unitType == Map::Units::UT_RABBIT
                && DAT_GameState::instance.mapAndTime.eventCountdownRabbitInfestation) {
                chance = 110;
            } else {
                chance = size < herdMinSize ? 25 : 100;
            }
            if (chance > rng) {
                return FALSE;
            }
            int const spawnedUnitID = MACRO_CALL_MEMBER(Map::Units::UnitsState_Func::spawnUnit, DAT_UnitsState::ptr)(
                0, 0, x * 8, y * 8, terrainHeight, unitType);
            if (spawnedUnitID == 0) {
                return FALSE;
            }
            MACRO_CALL_MEMBER(Map::Units::TribesState_Func::addUnitToTribe, this)(spawnedUnitID, tribeID);
            DAT_UnitsState::instance.units[spawnedUnitID].substate
                = (short)(DAT_UnitsState::instance.units[spawnedUnitID].fixedRng & 3);
            if (unitType == Map::Units::UT_ANTELOPESHDEER) {
                DAT_UnitsState::instance.units[spawnedUnitID].antelopeBasedRngValue = 2;
            }
            DAT_UnitsState::instance.units[spawnedUnitID].disappearFadeAlphaCountdown = 0x20;
            if (unitType == Map::Units::UT_ANTELOPESHDEER) {
                MACRO_CALL_MEMBER(Map::Units::TribesState_Func::updateAnimalHerdBehaviorState, this)(tribeID);
            }
            return TRUE;
        }

    }
}
}
