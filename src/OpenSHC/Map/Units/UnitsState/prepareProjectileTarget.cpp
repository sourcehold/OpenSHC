#include "../UnitsState.func.hpp"

#include "OpenSHC/Random/RNG.func.hpp"
#include "OpenSHC/Map/Units/UnitsStateConstants.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/SEC_RNG.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0053CFF0
        // FUNCTION: STRONGHOLDCRUSADER 0x0053CBD0
        void UnitsState::prepareProjectileTarget(int shooterID, int targetID, int leadDistanceUnk)
        {
            int _targetFixedRng = 0;
            if (targetID == -1) {
                this->setRandomShootLocation(shooterID, this->units[shooterID].shootTargetMicroX,
                    this->units[shooterID].shootTargetMicroY, this->units[shooterID].shootTargetZ);
            } else {
                _targetFixedRng = this->units[targetID].fixedRng;
                // the three stores stand in both arms (once above the if loses the match)
                if (this->units[targetID].movementStatus != 2) {
                    this->units[shooterID].shootTargetMicroX = this->units[targetID].x * 8 + 4;
                    this->units[shooterID].shootTargetMicroY = this->units[targetID].y * 8 + 4;
                    this->units[shooterID].shootTargetZ
                        = this->units[targetID].buildingHeight + this->units[targetID].terrainOrClimbHeight;
                } else {
                    int _lead = (leadDistanceUnk * PRLD_LEAD_PERCENTAGE) / 100;
                    int _adjustment = 0;
                    /* todo:fixme:ucp: this if-else should be improved to also trigger when the
                       targetID has negative height (walking in pitch or moat) */
                    if (this->units[targetID].stateBasedSpeed != 0) {
                        _adjustment = _lead / 8;
                    } else if (this->units[targetID].calculatedMovementSpeed > 1) {
                        _adjustment = _lead / (this->units[targetID].calculatedMovementSpeed << 4);
                    } else {
                        _adjustment = _lead / 16;
                    }
                    this->units[shooterID].shootTargetMicroX = this->units[targetID].x * 8 + 4;
                    this->units[shooterID].shootTargetMicroY = this->units[targetID].y * 8 + 4;
                    this->units[shooterID].shootTargetZ
                        = this->units[targetID].buildingHeight + this->units[targetID].terrainOrClimbHeight;
                    short _targetFacing = this->units[targetID].facingDirection;
                    if (_targetFacing == 0) {
                        this->units[shooterID].shootTargetMicroY -= _adjustment;
                    } else if (_targetFacing == 1) {
                        this->units[shooterID].shootTargetMicroY -= _adjustment;
                        this->units[shooterID].shootTargetMicroX += _adjustment;
                    } else if (_targetFacing == 2) {
                        this->units[shooterID].shootTargetMicroX += _adjustment;
                    } else if (_targetFacing == 3) {
                        this->units[shooterID].shootTargetMicroY += _adjustment;
                        this->units[shooterID].shootTargetMicroX += _adjustment;
                    } else if (_targetFacing == 4) {
                        this->units[shooterID].shootTargetMicroY += _adjustment;
                    } else if (_targetFacing == 5) {
                        this->units[shooterID].shootTargetMicroY += _adjustment;
                        this->units[shooterID].shootTargetMicroX -= _adjustment;
                    } else if (_targetFacing == 6) {
                        this->units[shooterID].shootTargetMicroX -= _adjustment;
                    } else if (_targetFacing == 7) {
                        this->units[shooterID].shootTargetMicroY -= _adjustment;
                        this->units[shooterID].shootTargetMicroX -= _adjustment;
                    }
                }
            }
            int _scatter = 0;
            // a dead store: it keeps the archer entries in both jump tables (without it they start at the catapult)
            BOOLEnum _archerScatter;
            if (this->units[shooterID].terrainOrClimbHeight > this->units[shooterID].shootTargetZ) {
                switch (this->units[shooterID].unitType) {
                case OpenSHC::Map::Units::UT_S_CATAPULT:
                case OpenSHC::Map::Units::UT_S_BALLISTA:
                    _scatter = PRSC_CATAPULT_BALLISTA_DOWNHILL;
                    break;
                case OpenSHC::Map::Units::UT_S_FBALLISTA:
                    _scatter = PRSC_FIRE_BALLISTA_DOWNHILL;
                    break;
                case OpenSHC::Map::Units::UT_S_TREBUCHET:
                    _scatter = PRSC_TREBUCHET_DOWNHILL;
                    break;
                case OpenSHC::Map::Units::UT_S_MANGONEL:
                    _scatter = PRSC_MANGONEL_DOWNHILL;
                    break;
                case OpenSHC::Map::Units::UT_E_ARCHER:
                case OpenSHC::Map::Units::UT_E_ARCHER_DEBUG:
                    _archerScatter = FALSE;
                    return;
                default:
                    return;
                }
            } else {
                _scatter = this->units[shooterID].shootTargetZ - this->units[shooterID].terrainOrClimbHeight;
                if (_scatter > PRSC_STEEP_UPHILL_ABOVE) {
                    _scatter += _scatter / 2;
                }
                switch (this->units[shooterID].unitType) {
                case OpenSHC::Map::Units::UT_S_CATAPULT:
                case OpenSHC::Map::Units::UT_S_BALLISTA:
                    _scatter += PRSC_CATAPULT_BALLISTA_UPHILL;
                    break;
                case OpenSHC::Map::Units::UT_S_TREBUCHET:
                    _scatter += PRSC_TREBUCHET_UPHILL;
                    break;
                case OpenSHC::Map::Units::UT_S_MANGONEL:
                    _scatter += PRSC_MANGONEL_UPHILL;
                    break;
                case OpenSHC::Map::Units::UT_S_FBALLISTA:
                    _scatter = 0;
                    break;
                case OpenSHC::Map::Units::UT_E_ARCHER:
                case OpenSHC::Map::Units::UT_E_ARCHER_DEBUG:
                    _archerScatter = FALSE;
                    break;
                }
                if (_scatter <= 0) {
                    return;
                }
                if (_scatter > PRSC_MAX) {
                    _scatter = PRSC_MAX;
                }
            }
            int _rng = SEC_RNG.currentNumber2;
            SEC_RNG.nextRandomNumber2();
            if (_rng % PRSC_RANDOM_RANGE >= _scatter) {
                return;
            }
            if ((_rng & 7) < PRSC_SIDEWAYS_BELOW) {
                _scatter /= PRSC_SIDEWAYS_DIVISOR;
                if (_scatter == 0) {
                    _scatter = 1;
                }
                this->units[shooterID].shootTargetMicroX
                    += ((abs((_rng / 512) + this->units[shooterID].fixedRng) % _scatter) - (_scatter / 2));
                this->units[shooterID].shootTargetMicroY += ((abs(_rng + _targetFixedRng) % _scatter) - (_scatter / 2));
            } else if ((_rng & 7) < PRSC_HEIGHT_BELOW) {
                _scatter /= PRSC_HEIGHT_DIVISOR;
                if (_scatter == 0) {
                    _scatter = 1;
                }
                int _heightOffset = abs(this->units[shooterID].fixedRng + _rng) % _scatter + PRSC_HEIGHT_MIN_OFFSET;
                if (this->units[shooterID].shootTargetZ < _heightOffset + PRSC_LOW_TARGET_HEIGHT) {
                    this->units[shooterID].shootTargetZ += _heightOffset;
                } else {
                    this->units[shooterID].shootTargetZ -= _heightOffset;
                }
            } else {
                _scatter /= PRSC_HEIGHT_DIVISOR;
                if (_scatter == 0) {
                    _scatter = 1;
                }
                this->units[shooterID].shootTargetZ
                    += (abs(_rng + _targetFixedRng) % _scatter) + PRSC_TOO_HIGH_MIN_OFFSET;
            }
        }

    }
}
}
