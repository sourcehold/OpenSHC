#include "../UnitsState.func.hpp"

#include "OpenSHC/Random/RNG.func.hpp"
#include "OpenSHC/Map/Enums/CardinalDirection.hpp"
#include "OpenSHC/Map/Units/UnitInstructionType.hpp"
#include "OpenSHC/Map/Units/UnitType.hpp"
#include "OpenSHC/Map/Units/UnitsStateConstants.hpp"

#include "OpenSHC/Globals/SEC_RNG.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x005334C0
        // FUNCTION: STRONGHOLDCRUSADER 0x005330A0
        void UnitsState::setRandomShootLocation(int unitID, int microX, int microY, int z)
        {
            int _distanceX;
            if (microX > this->units[unitID].microXPosition) {
                _distanceX = microX - this->units[unitID].microXPosition;
            } else {
                _distanceX = this->units[unitID].microXPosition - microX;
            }
            int _distanceY;
            if (microY > this->units[unitID].microYPosition) {
                _distanceY = microY - this->units[unitID].microYPosition;
            } else {
                _distanceY = this->units[unitID].microYPosition - microY;
            }
            int _distance;
            if (_distanceX < _distanceY) {
                _distance = _distanceY;
            } else {
                _distance = _distanceX;
            }

            int _rng = SEC_RNG.currentNumber2;
            SEC_RNG.nextRandomNumber2();
            int _spreadAlong;
            int _spreadAcross;
            if (this->units[unitID].unitType == OpenSHC::Map::Units::UT_S_TREBUCHET) {
                _spreadAlong = 0;
                if ((_rng & 3) == 0) {
                    _spreadAlong = _rng % SSPR_TREBUCHET_ALONG_RANDOM - SSPR_TREBUCHET_ALONG_SHIFT;
                }
                _spreadAcross = (_rng / 256) % SSPR_TREBUCHET_ACROSS_RANDOM - SSPR_TREBUCHET_ACROSS_SHIFT;
                z = z - SSPR_TREBUCHET_HEIGHT_SHIFT + (_rng / 128) % SSPR_TREBUCHET_HEIGHT_RANDOM;
            } else if (this->units[unitID].unitType == OpenSHC::Map::Units::UT_S_CATAPULT) {
                _spreadAlong = _rng % SSPR_CATAPULT_ALONG_RANDOM - SSPR_CATAPULT_ALONG_SHIFT;
                _spreadAcross = (_rng / 256) % SSPR_CATAPULT_ACROSS_RANDOM - SSPR_CATAPULT_ACROSS_SHIFT;
                z = z - SSPR_CATAPULT_HEIGHT_SHIFT + (_rng / 128) % SSPR_CATAPULT_HEIGHT_RANDOM;
            } else if (this->units[unitID].unitType == OpenSHC::Map::Units::UT_S_MANGONEL) {
                _spreadAlong = _rng % SSPR_MANGONEL_ALONG_RANDOM - SSPR_MANGONEL_ALONG_SHIFT;
                _spreadAcross = (_rng / 256) % SSPR_MANGONEL_ACROSS_RANDOM - SSPR_MANGONEL_ACROSS_SHIFT;
                z = z - SSPR_MANGONEL_HEIGHT_SHIFT + (_rng / 128) % SSPR_MANGONEL_HEIGHT_RANDOM;
            } else if (this->units[unitID].unitType == OpenSHC::Map::Units::UT_S_BALLISTA) {
                if (this->units[unitID].targetingType == OpenSHC::Map::Units::UIT_ATTACK_LAND) {
                    _spreadAlong = _rng % SSPR_BALLISTA_ALONG_RANDOM - SSPR_BALLISTA_ALONG_SHIFT;
                    _spreadAcross = (_rng / 256) % SSPR_BALLISTA_ACROSS_RANDOM - SSPR_BALLISTA_ACROSS_SHIFT;
                    z = z - SSPR_BALLISTA_HEIGHT_SHIFT + (_rng / 128) % SSPR_BALLISTA_HEIGHT_RANDOM;
                } else {
                    _spreadAlong = 0;
                    _spreadAcross = 0;
                }
            } else if (this->units[unitID].unitType == OpenSHC::Map::Units::UT_S_FBALLISTA
                && this->units[unitID].targetingType != OpenSHC::Map::Units::UIT_ATTACK_LAND) {
                _spreadAlong = 0;
                _spreadAcross = 0;
                z += (_rng / 128) % SSPR_FIRE_BALLISTA_HEIGHT_RANDOM;
            } else {
                _spreadAlong = _rng % SSPR_OTHER_ALONG_RANDOM - SSPR_OTHER_ALONG_SHIFT;
                _spreadAcross = (_rng / 256) % SSPR_OTHER_ACROSS_RANDOM - SSPR_OTHER_ACROSS_SHIFT;
                z = z - SSPR_OTHER_HEIGHT_SHIFT + (_rng / 128) % SSPR_OTHER_HEIGHT_RANDOM;
            }
            if (z < 8) {
                z = 8;
            } else if (z > 250) {
                z = 250;
            }
            if (_spreadAlong > _distance / 2) {
                _spreadAlong /= 2;
                _spreadAcross /= 2;
            }
            if (_spreadAlong > _distance) {
                _spreadAlong = -_spreadAlong;
            }
            switch (this->units[unitID].facingDirection) {
            case OpenSHC::Map::Enums::CD_NORTH:
                microY += _spreadAlong;
                microX += _spreadAcross;
                break;
            case OpenSHC::Map::Enums::CD_SOUTH:
                microY -= _spreadAlong;
                microX += _spreadAcross;
                break;
            case OpenSHC::Map::Enums::CD_EAST:
                microX -= _spreadAlong;
                microY += _spreadAcross;
                break;
            case OpenSHC::Map::Enums::CD_WEST:
                microX += _spreadAlong;
                microY += _spreadAcross;
                break;
            case OpenSHC::Map::Enums::CD_NORTHEAST:
                microX += ((_spreadAcross * 3) / 4 - (_spreadAlong * 3) / 4);
                microY += (_spreadAlong * 3) / 4 + (_spreadAcross * 3) / 4;
                break;
            case OpenSHC::Map::Enums::CD_NORTHWEST:
                microX += (_spreadAlong * 3) / 4 + (_spreadAcross * 3) / 4;
                microY += ((_spreadAlong * 3) / 4 - (_spreadAcross * 3) / 4);
                break;
            case OpenSHC::Map::Enums::CD_SOUTHEAST:
                microX += (-((_spreadAlong * 3) / 4) - (_spreadAcross * 3) / 4);
                microY += ((_spreadAcross * 3) / 4 - (_spreadAlong * 3) / 4);
                break;
            case OpenSHC::Map::Enums::CD_SOUTHWEST:
                microX += ((_spreadAlong * 3) / 4 - (_spreadAcross * 3) / 4);
                microY += (-((_spreadAcross * 3) / 4) - (_spreadAlong * 3) / 4);
                break;
            }
            this->units[unitID].shootTargetZ = z;
            this->units[unitID].shootTargetMicroY = microY;
            this->units[unitID].shootTargetMicroX = microX;
        }

    }
}
}
