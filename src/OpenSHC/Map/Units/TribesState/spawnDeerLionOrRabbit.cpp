#include "../TribesState.func.hpp"

#include "OpenSHC/Map/Units/UnitsState.func.hpp"
#include "OpenSHC/Map/Units/TribesStateConstants.hpp"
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

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00526330
        // FUNCTION: STRONGHOLDCRUSADER 0x00525F20
        BOOLEnum TribesState::spawnDeerLionOrRabbit(int tribeID, int spawnInterval, UnitType unitType)
        {
            if (DAT_GameCore.currentMenuViewType == UI::Enums::MVT_MAP_EDITOR_LANDSCAPING) {
                return FALSE;
            }
            if (tribeID <= 0) {
                return FALSE;
            }
            if (this->tribes[tribeID].predatorNearby != 0) {
                return FALSE;
            }
            int const targetUnitID = this->tribes[tribeID].selectionTargetUnitID;
            int unitID = targetUnitID;
            if (unitType == Map::Units::UT_ANTELOPESHDEER) {
                unitID = this->getNonDyingUnit(tribeID);
                if (unitID == 0) {
                    unitID = targetUnitID;
                }
            }
            int const x = DAT_UnitsState.units[unitID].x;
            int const y = DAT_UnitsState.units[unitID].y;
            int const terrainHeight = DAT_UnitsState.units[unitID].terrainOrClimbHeight;
            short const herdMinSize = this->tribes[tribeID].herdMinSize;
            short const size = this->tribes[tribeID].size;
            int const roll = SEC_RNG.currentNumber2 & 0x7f;
            if (size <= herdMinSize) {
                spawnInterval /= HGI_BELOW_MIN_SIZE_DIVISOR;
            }
            ++this->tribes[tribeID].herdSpawnTimer;
            if (this->tribes[tribeID].herdSpawnTimer < spawnInterval) {
                return FALSE;
            }
            this->tribes[tribeID].herdSpawnTimer = 0;
            if (size >= this->tribes[tribeID].herdMaxSize) {
                return FALSE;
            }
            int chance;
            if (unitType == Map::Units::UT_RABBIT && DAT_GameState.mapAndTime.eventCountdownRabbitInfestation) {
                chance = HGR_RABBIT_INFESTATION;
            } else if (size < herdMinSize) {
                chance = HGR_BELOW_MIN_SIZE;
            } else {
                chance = HGR_DEFAULT;
            }
            if (chance > roll) {
                return FALSE;
            }
            int const spawnedUnitID = DAT_UnitsState.spawnUnit(0, 0, x * 8, y * 8, terrainHeight, unitType);
            if (spawnedUnitID == 0) {
                return FALSE;
            }
            this->addUnitToTribe(spawnedUnitID, tribeID);
            DAT_UnitsState.units[spawnedUnitID].substate = DAT_UnitsState.units[spawnedUnitID].fixedRng & 3;
            if (unitType == Map::Units::UT_ANTELOPESHDEER) {
                DAT_UnitsState.units[spawnedUnitID].antelopeBasedRngValue = 2;
            }
            DAT_UnitsState.units[spawnedUnitID].disappearFadeAlphaCountdown = 32;
            if (unitType == Map::Units::UT_ANTELOPESHDEER) {
                this->updateAnimalHerdBehaviorState(tribeID);
            }
            return TRUE;
        }

    }
}
}
