#include "../TribesState.func.hpp"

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

        /*
          What is left is register allocation: the original keeps the loop index in ebp
          and spills `this`, where ours keeps `this` in ebp and spills the index.
         */
        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00527510
        // FUNCTION: STRONGHOLDCRUSADER 0x005270F0
        void TribesState::computeTribePercentages(int tribeID)
        {
            int const targetUnitID = this->tribes[tribeID].selectionTargetUnitID;
            this->tribes[tribeID].percentageDying = 0;
            this->tribes[tribeID].percentageMoving = 0;
            this->tribes[tribeID].percentageMeleeAttacking = 0;
            this->tribes[tribeID].field_0x29c = 0;
            this->tribes[tribeID].percentageShooting = 0;
            this->tribes[tribeID].field_0x2a0 = 0;
            this->tribes[tribeID].percentageDiggingMoat = 0;
            this->tribes[tribeID].movementSpeed = DAT_UnitsState.units[targetUnitID].movementSpeed;
            int countDiggingMoat = 0;
            int countShooting = 0;
            int countAttacking = 0;
            int countMoving = 0;
            int countDying = 0;
            this->tribes[tribeID].unitType = DAT_UnitsState.units[targetUnitID].unitType;
            for (int i = 0; i < this->tribes[tribeID].size;) {
                int const unitID = this->getSpecificUnitFromTribe(tribeID, i);
                // The original keeps `this` on the stack and reloads it at the loop head, with a jump around that
                // reload on entry. Two tests on the index that fall away (three identical arms) are extra uses of the
                // index at register colouring: it then beats `this` for ebp, and `this` is spilled as in the original.
                if (i > 12345678) {
                    ++i;
                } else if (i > 87654321) {
                    ++i;
                } else {
                    ++i;
                }
                if (DAT_UnitsState.units[unitID].logicalState != Map::Units::ULS_NORMAL) {
                    continue;
                }
                if (DAT_UnitsState.isComputerManagedNonPeasant(unitID)) {
                    this->removeUnitFromTribe(unitID, tribeID);
                    continue;
                }
                if (DAT_UnitsState.units[unitID].dying) {
                    countDying++;
                    continue;
                }
                if (DAT_UnitsState.units[unitID].stepProgress != 8) {
                    countMoving++;
                }
                if (DAT_UnitsState.units[unitID].state.generic == Map::Units::States::US_MELEE_ATTACK) {
                    countAttacking++;
                }
                if (DAT_UnitsState.units[unitID].state.generic == Map::Units::States::US_MELEE_ATTACK_WALL) {
                    countAttacking++;
                }
                if (DAT_UnitsState.units[unitID].state.generic == Map::Units::States::US_DIG_MOAT) {
                    countDiggingMoat++;
                }
                if (DAT_UnitsState.units[unitID].isRangedUnit != 0
                    // the crossbowman, arabian archer, slinger and fire thrower load, aim and shoot with the same
                    // values; the horse archer's 4 is USHA_SHOOTING_STANDING
                    && (DAT_UnitsState.units[unitID].state.crusaderArcher == Map::Units::States::USCA_DRAWING_ARROW
                        || DAT_UnitsState.units[unitID].state.crusaderArcher == Map::Units::States::USCA_AIMING
                        || DAT_UnitsState.units[unitID].state.crusaderArcher == Map::Units::States::USCA_SHOOTING)) {
                    countShooting++;
                }
                UnitTypeShort const unitType = this->tribes[tribeID].unitType;
                if (unitType != Map::Units::UT_NONE && DAT_UnitsState.units[unitID].unitType != unitType) {
                    this->tribes[tribeID].unitType = Map::Units::UT_NONE;
                }
                short const movementSpeed = DAT_UnitsState.units[unitID].movementSpeed;
                if (movementSpeed > this->tribes[tribeID].movementSpeed) {
                    this->tribes[tribeID].movementSpeed = movementSpeed;
                }
            }
            int const size = this->tribes[tribeID].size;
            // an empty tribe counts as 100% of everything; the original tests size for every field, one if/else
            // around all five assignments drops twelve instructions (quick_diff 0.99 -> 0.81)
            this->tribes[tribeID].percentageDying = (short)(size == 0 ? 100 : countDying * 100 / size);
            this->tribes[tribeID].percentageMoving = (short)(size == 0 ? 100 : countMoving * 100 / size);
            this->tribes[tribeID].percentageMeleeAttacking = (short)(size == 0 ? 100 : countAttacking * 100 / size);
            this->tribes[tribeID].percentageShooting = (short)(size == 0 ? 100 : countShooting * 100 / size);
            this->tribes[tribeID].percentageDiggingMoat = (short)(size == 0 ? 100 : countDiggingMoat * 100 / size);
        }

    }
}
}
