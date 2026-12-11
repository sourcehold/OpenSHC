#include "../../../Map.func.hpp"

#include "OpenSHC/Map/Units/TribesState.func.hpp"
#include "OpenSHC/Map/Units/UnitsState.func.hpp"
#include "OpenSHC/Map/Units/States/UnitState.hpp"
#include "OpenSHC/Map/Units/UnitLogicState.hpp"
#include "OpenSHC/Map/Units/UnitType.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/DAT_TribesState.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        using Map::Units::UnitLogicState;
        using Map::Units::UnitType;
        using Map::Units::States::UnitState;
        using WindowsHelper::Enums::BOOLEnum;

        /*
          What is left is register allocation: the original keeps the loop index in ebp
          and spills `this`, where ours keeps `this` in ebp and spills the index.
         */
        // FUNCTION: STRONGHOLDCRUSADER 0x005270F0
        void TribesState::computeTribePercentages(int tribeID)
        {
            int const targetUnitID = this->tribes[tribeID].selectionTargetUnitID;
            this->tribes[tribeID].percentageDyingUnk = 0;
            this->tribes[tribeID].percentageMovingUnk = 0;
            this->tribes[tribeID].percentageAttackingUnk = 0;
            this->tribes[tribeID].field_0x29c = 0;
            this->tribes[tribeID].percentageShootingUnk = 0;
            this->tribes[tribeID].field_0x2a0 = 0;
            this->tribes[tribeID].percentageSomething = 0;
            this->tribes[tribeID].movementSpeed = DAT_UnitsState::instance.units[targetUnitID].movementSpeed;
            // The original keeps `this` in a stack slot and reloads it for the two calls below. Written with a plain
            // `this` at both, it gets a register and the loop index loses ebp (58.6%), so the pointer lives in a local
            // that is read back through a volatile cast.
            TribesState* self = this;
            int countState7c = 0;
            int countShooting = 0;
            int countAttacking = 0;
            int countMoving = 0;
            int countDying = 0;
            this->tribes[tribeID].unitType = DAT_UnitsState::instance.units[targetUnitID].unitType;
            for (int i = 0; i < this->tribes[tribeID].size;) {
                TribesState* const tribes = *(TribesState* volatile*)&self;
                int const unitID
                    = MACRO_CALL_MEMBER(Map::Units::TribesState_Func::getSpecificUnitFromTribe, tribes)(tribeID, i);
                ++i;
                if (DAT_UnitsState::instance.units[unitID].logicalState != Map::Units::ULS_NORMAL) {
                    continue;
                }
                if (MACRO_CALL_MEMBER(Map::Units::UnitsState_Func::isComputerManagedNonPeasant, DAT_UnitsState::ptr)(
                        unitID)
                    != FALSE) {
                    MACRO_CALL_MEMBER(Map::Units::TribesState_Func::removeUnitFromTribe,
                        *(TribesState* volatile*)&self)(unitID, tribeID);
                    continue;
                }
                if (DAT_UnitsState::instance.units[unitID].dying != 0) {
                    countDying = countDying + 1;
                    continue;
                }
                if (DAT_UnitsState::instance.units[unitID].movementRelated != 8) {
                    countMoving = countMoving + 1;
                }
                if (DAT_UnitsState::instance.units[unitID].state.generic == Map::Units::States::US_MELEE_ATTACK) {
                    countAttacking = countAttacking + 1;
                }
                if (DAT_UnitsState::instance.units[unitID].state.generic == Map::Units::States::US_MELEE_ATTACK_WALL) {
                    countAttacking = countAttacking + 1;
                }
                if (DAT_UnitsState::instance.units[unitID].state.generic
                    == (Map::Units::States::US_DEATH_02 | Map::Units::States::US_STAND_UPUnk
                        | Map::Units::States::US_RELOAD_WEAPONUnk)) {
                    countState7c = countState7c + 1;
                }
                if (DAT_UnitsState::instance.units[unitID].field_0x430 != 0
                    && (DAT_UnitsState::instance.units[unitID].state.generic == Map::Units::States::US_RELOAD_WEAPONUnk
                        || DAT_UnitsState::instance.units[unitID].state.generic == Map::Units::States::US_AIM_WEAPONUnk
                        || DAT_UnitsState::instance.units[unitID].state.generic
                            == Map::Units::States::US_FIRE_WEAPONUnk)) {
                    countShooting = countShooting + 1;
                }
                UnitTypeShort const unitType = this->tribes[tribeID].unitType;
                if (unitType != (UnitType)0 && DAT_UnitsState::instance.units[unitID].unitType != unitType) {
                    this->tribes[tribeID].unitType = (UnitType)0;
                }
                short const movementSpeed = DAT_UnitsState::instance.units[unitID].movementSpeed;
                if (movementSpeed > this->tribes[tribeID].movementSpeed) {
                    this->tribes[tribeID].movementSpeed = movementSpeed;
                }
            }
            int const size = this->tribes[tribeID].size;
            this->tribes[tribeID].percentageDyingUnk = (short)(size == 0 ? 100 : countDying * 100 / size);
            this->tribes[tribeID].percentageMovingUnk = (short)(size == 0 ? 100 : countMoving * 100 / size);
            this->tribes[tribeID].percentageAttackingUnk = (short)(size == 0 ? 100 : countAttacking * 100 / size);
            this->tribes[tribeID].percentageShootingUnk = (short)(size == 0 ? 100 : countShooting * 100 / size);
            this->tribes[tribeID].percentageSomething = (short)(size == 0 ? 100 : countState7c * 100 / size);
        }

    }
}
}
