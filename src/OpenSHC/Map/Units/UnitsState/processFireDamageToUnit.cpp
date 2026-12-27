#include "../UnitsState.func.hpp"

#include "OpenSHC/Audio/SFX/SFXState.func.hpp"
#include "OpenSHC/Random/RNG.func.hpp"
#include "OpenSHC/DE/SHCDE/eSFX.hpp"
#include "OpenSHC/Map/Units/States/UnitState.hpp"
#include "OpenSHC/Map/Units/UnitLogicState.hpp"
#include "OpenSHC/Map/Units/UnitType.hpp"
#include "OpenSHC/Map/Units/UnitsStateConstants.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/DAT_SFXState.hpp"
#include "OpenSHC/Globals/SEC_RNG.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        using WindowsHelper::Enums::BOOLEnum;

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00532880
        // FUNCTION: STRONGHOLDCRUSADER 0x00532460
        BOOLEnum UnitsState::processFireDamageToUnit(int unitID, int playerID, int halfTheDamage)
        {
            if (unitID <= 0) {
                return FALSE;
            }
            if (this->units[unitID].dying != 0) {
                return FALSE;
            }
            UnitTypeShort unitType = this->units[unitID].unitType;
            int damage;
            if (unitType == OpenSHC::Map::Units::UT_LORD) {
                damage = FDMG_LORD;
            } else if (unitType == OpenSHC::Map::Units::UT_FIREFIGHTER) {
                damage = FDMG_FIREFIGHTER;
            } else if (unitType == OpenSHC::Map::Units::UT_A_FIRETHROWER) {
                damage = FDMG_FIRE_THROWER;
            } else {
                damage = FDMG_OTHER;
            }
            if (halfTheDamage != 0) {
                damage /= FDMG_HALF_DAMAGE_DIVISOR;
            }
            if (playerID != 0 && playerID != this->units[unitID].owner) {
                this->units[unitID].lastEncounteredEnemyPlayerID = playerID;
                this->units[unitID].lastAttackerUnitID = 0;
            }
            this->units[unitID].health -= damage;
            if (this->units[unitID].health <= 0) {
                this->units[unitID].health = 0;
            }
            this->units[unitID].healthPercentage = this->units[unitID].maxHealth == 0
                ? 100
                : this->units[unitID].health * 100 / this->units[unitID].maxHealth;
            this->units[unitID].healthbar = this->units[unitID].healthPercentage / 10;
            if (this->units[unitID].health > 0) {
                return TRUE;
            }
            this->units[unitID].animationCycleNumber = 0;
            this->units[unitID].killedByFire = 1;
            if (unitType == OpenSHC::Map::Units::UT_LORD) {
                this->units[unitID].dying = 1;
                this->units[unitID].movementStatus = 1;
                this->units[unitID].health = 0;
                this->units[unitID].animationCycleNumber = 0;
                this->units[unitID].state.generic = OpenSHC::Map::Units::States::US_STONE_DEATH_01;
                return TRUE;
            }
            this->units[unitID].logicalState = OpenSHC::Map::Units::ULS_TRANSITIONING;
            this->units[unitID].stateAfterTypeChange.generic = OpenSHC::Map::Units::States::US_DETERMINE_NEXT_STATE;
            int const unitTypeID = unitType;
            switch (unitTypeID) {
            case OpenSHC::Map::Units::UT_ANTELOPESHDEER:
                if (this->units[unitID].antelopeBasedRngValue == 2) {
                    this->units[unitID].unitTypeToChangeInto = OpenSHC::Map::Units::UT_BURNING_ANIMAL_SMALL;
                    this->units[unitID].stateAfterTypeChange.burningAnimalSmall
                        = OpenSHC::Map::Units::States::USBL_STARTING_TO_BURN;
                    break;
                }
                /* a large deer burns like the large animals below */
            case OpenSHC::Map::Units::UT_QUARRYOX:
            case OpenSHC::Map::Units::UT_LIONSHWOLF:
            case OpenSHC::Map::Units::UT_CAMELSHBEAR:
            case OpenSHC::Map::Units::UT_COW:
            case OpenSHC::Map::Units::UT_CAGEDOG:
                this->units[unitID].unitTypeToChangeInto = OpenSHC::Map::Units::UT_BURNING_ANIMAL_BIG;
                this->units[unitID].stateAfterTypeChange.burningAnimalBig
                    = OpenSHC::Map::Units::States::USBB_STARTING_TO_BURN;
                break;
            case OpenSHC::Map::Units::UT_RABBIT:
            case OpenSHC::Map::Units::UT_HUNTERDOG:
            case OpenSHC::Map::Units::UT_CHICKEN:
                this->units[unitID].unitTypeToChangeInto = OpenSHC::Map::Units::UT_BURNING_ANIMAL_SMALL;
                this->units[unitID].stateAfterTypeChange.burningAnimalSmall
                    = OpenSHC::Map::Units::States::USBL_STARTING_TO_BURN;
                break;
            default:
                this->units[unitID].unitTypeToChangeInto = OpenSHC::Map::Units::UT_BURNINGMAN;
            }
            if (this->units[unitID].isStalked != 0) {
                return TRUE;
            }
            /* if a male */
            if (unitTypeID != OpenSHC::Map::Units::UT_BREWER && unitTypeID != OpenSHC::Map::Units::UT_TANNER
                && unitTypeID != OpenSHC::Map::Units::UT_LADY && unitTypeID != OpenSHC::Map::Units::UT_MOTHER
                && (unitTypeID != OpenSHC::Map::Units::UT_CHILD || this->units[unitID].spriteID != 129)) {
                SEC_RNG.nextRandomNumber1();
                if ((SEC_RNG.currentNumber1 & 1) != 0) {
                    DAT_SFXState.playSFXAtLocation(
                        this->units[unitID].x, this->units[unitID].y, OpenSHC::DE::SHCDE::FX_MAN_BURN);
                } else {
                    DAT_SFXState.playSFXAtLocation(
                        this->units[unitID].x, this->units[unitID].y, OpenSHC::DE::SHCDE::FX_MAN_BURN2);
                }
                return TRUE;
            }
            /* if female */
            DAT_SFXState.playSFXAtLocation(
                this->units[unitID].x, this->units[unitID].y, OpenSHC::DE::SHCDE::FX_GIRL_SCREAM);
            return TRUE;
        }

    }
}
}
