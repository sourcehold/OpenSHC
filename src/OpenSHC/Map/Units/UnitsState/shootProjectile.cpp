#include "../UnitsState.func.hpp"

#include "OpenSHC/Map/Entities/EntityState.func.hpp"
#include "OpenSHC/Map/Entities/EntityType.hpp"
#include "OpenSHC/Map/Units/UnitType.hpp"
#include "OpenSHC/Map/Units/UnitsStateConstants.hpp"

#include "OpenSHC/Globals/DAT_EntityState.hpp"
#include "OpenSHC/Globals/DAT_TribesState.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        using OpenSHC::Map::Entities::EntityType;

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00532B20
        // FUNCTION: STRONGHOLDCRUSADER 0x00532700
        void UnitsState::shootProjectile(
            int unitID, EntityType projectileType, int targetX, int targetY, int targetZUnk)
        {
            int _offsetX = 0;
            int _offsetY = 0;
            if (projectileType == OpenSHC::Map::Entities::ET_TREBUCHET) {
                if (DAT_UnitsState.units[unitID].isThrowingCow != 0) {
                    /* loaded with a dead cow */
                    DAT_EntityState.spawnProjectileEntity(unitID, this->units[unitID].owner,
                        this->units[unitID].calculatedOwnerPlayerIndex, this->units[unitID].microXPosition,
                        this->units[unitID].microYPosition,
                        this->units[unitID].buildingHeight + PRLH_TREBUCHET + this->units[unitID].terrainOrClimbHeight,
                        targetX, targetY, targetZUnk, OpenSHC::Map::Entities::ET_COW_FLYING, 0);
                } else {
                    DAT_EntityState.spawnProjectileEntity(unitID, this->units[unitID].owner,
                        this->units[unitID].calculatedOwnerPlayerIndex, this->units[unitID].microXPosition,
                        this->units[unitID].microYPosition,
                        this->units[unitID].buildingHeight + PRLH_TREBUCHET + this->units[unitID].terrainOrClimbHeight,
                        targetX, targetY, targetZUnk, OpenSHC::Map::Entities::ET_TREBUCHET, 0);
                }
            } else if (projectileType == OpenSHC::Map::Entities::ET_CATAPULT) {
                switch (this->units[unitID].facingDirection) {
                case 5:
                    _offsetX = -4;
                    _offsetY = 4;
                    break;
                case 7:
                    _offsetX = -4;
                    _offsetY = -4;
                    break;
                case 1:
                    _offsetX = 4;
                    _offsetY = -4;
                    break;
                case 3:
                    _offsetX = 4;
                    _offsetY = 4;
                    break;
                case 0:
                    _offsetY = -7;
                    break;
                case 2:
                    _offsetX = 7;
                    break;
                case 4:
                    _offsetY = 7;
                    break;
                case 6:
                    _offsetX = -7;
                    break;
                }
                if (DAT_UnitsState.units[unitID].isThrowingCow != 0) {
                    DAT_EntityState.spawnProjectileEntity(unitID, this->units[unitID].owner,
                        this->units[unitID].calculatedOwnerPlayerIndex, this->units[unitID].microXPosition + _offsetX,
                        this->units[unitID].microYPosition + _offsetY,
                        this->units[unitID].buildingHeight + PRLH_CATAPULT + this->units[unitID].terrainOrClimbHeight,
                        targetX, targetY, targetZUnk, OpenSHC::Map::Entities::ET_COW_FLYING, 0);
                } else {
                    DAT_EntityState.spawnProjectileEntity(unitID, this->units[unitID].owner,
                        this->units[unitID].calculatedOwnerPlayerIndex, this->units[unitID].microXPosition + _offsetX,
                        this->units[unitID].microYPosition + _offsetY,
                        this->units[unitID].buildingHeight + PRLH_CATAPULT + this->units[unitID].terrainOrClimbHeight,
                        targetX, targetY, targetZUnk, OpenSHC::Map::Entities::ET_CATAPULT, 0);
                }
            } else if (projectileType == OpenSHC::Map::Entities::ET_MANGONEL) {
                switch (this->units[unitID].facingDirection) {
                case 5:
                    _offsetX = -2;
                    _offsetY = 2;
                    break;
                case 7:
                    _offsetX = 1;
                    _offsetY = -1;
                    break;
                case 1:
                    _offsetX = 0;
                    _offsetY = 0;
                    break;
                case 4:
                    // only y: the original's table entry points behind the x store of case 1
                    _offsetY = 0;
                    break;
                case 3:
                    _offsetX = -1;
                    _offsetY = 1;
                    break;
                case 0:
                    _offsetY = -2;
                    break;
                // 2 and 6 as two case groups (merged again late): one reference more to the x offset, which keeps it
                // level with the y offset at register colouring
                case 2:
                    _offsetX = 0;
                    break;
                case 6:
                    _offsetX = 0;
                    break;
                }
                DAT_EntityState.spawnProjectileEntity(unitID, this->units[unitID].owner,
                    this->units[unitID].calculatedOwnerPlayerIndex, this->units[unitID].microXPosition + _offsetX,
                    this->units[unitID].microYPosition + _offsetY,
                    this->units[unitID].buildingHeight + PRLH_MANGONEL + this->units[unitID].terrainOrClimbHeight,
                    targetX, targetY, targetZUnk, OpenSHC::Map::Entities::ET_MANGONEL, 0);
            } else if (projectileType != OpenSHC::Map::Entities::ET_BALLISTA
                && projectileType != OpenSHC::Map::Entities::ET_FIREBALLISTA) {
                /* -1 has no name yet */
                if (projectileType != OpenSHC::Map::Entities::ET_BOILING_OIL && projectileType != (EntityType)-1) {
                    if (this->units[unitID].unitType == OpenSHC::Map::Units::UT_A_HARCHER) {
                        DAT_EntityState.spawnProjectileEntity(unitID, this->units[unitID].owner,
                            this->units[unitID].calculatedOwnerPlayerIndex, this->units[unitID].microXPosition,
                            this->units[unitID].microYPosition,
                            this->units[unitID].buildingHeight + PRLH_HORSE_ARCHER
                                + this->units[unitID].terrainOrClimbHeight,
                            targetX, targetY, targetZUnk, projectileType, this->units[unitID].shootTargetedUnit);
                    } else {
                        /* This limits the range of arrow type projectiles */
                        DAT_EntityState.spawnProjectileEntity(unitID, this->units[unitID].owner,
                            this->units[unitID].calculatedOwnerPlayerIndex, this->units[unitID].microXPosition,
                            this->units[unitID].microYPosition,
                            this->units[unitID].buildingHeight + PRLH_OTHER_SHOOTER
                                + this->units[unitID].terrainOrClimbHeight,
                            targetX, targetY, targetZUnk, projectileType, this->units[unitID].shootTargetedUnit);
                    }
                } else {
                    switch (this->units[unitID].facingDirection) {
                    case 5:
                        _offsetY = 4;
                        _offsetX = -10;
                        break;
                    case 7:
                        _offsetY = -4;
                        _offsetX = -10;
                        break;
                    case 1:
                        _offsetX = 10;
                        _offsetY = -4;
                        break;
                    case 0:
                        _offsetY = -4;
                        break;
                    case 3:
                        _offsetX = 10;
                        _offsetY = 4;
                        break;
                    case 4:
                        _offsetY = 4;
                        break;
                    case 2:
                        _offsetX = 10;
                        break;
                    case 6:
                        _offsetX = -10;
                        break;
                    }
                    DAT_EntityState.spawnProjectileEntity(unitID, this->units[unitID].owner,
                        this->units[unitID].calculatedOwnerPlayerIndex, this->units[unitID].microXPosition + _offsetX,
                        this->units[unitID].microYPosition + _offsetY,
                        this->units[unitID].buildingHeight + PRLH_BOILING_OIL
                            + this->units[unitID].terrainOrClimbHeight,
                        targetX, targetY, targetZUnk, projectileType, 0);
                }
            } else {
                // Match-driven: six identical copies of the call behind five tests; the copies and all tests are
                // removed by the late flow passes. The first test reads the unit through the global, so the row
                // index is computed in front of a block boundary and becomes a register candidate (edx) instead
                // of a scratch temporary; the four tests on unitID give the unit ID enough references to be
                // served before it and keep eax. With exactly this count the argument loads of the call take
                // the original's registers; one test more or fewer and they do not.
                if (DAT_UnitsState.units[unitID].uid == 23456) {
                    DAT_EntityState.spawnProjectileEntity(unitID, this->units[unitID].owner,
                        this->units[unitID].calculatedOwnerPlayerIndex, this->units[unitID].microXPosition,
                        this->units[unitID].microYPosition,
                        this->units[unitID].buildingHeight + PRLH_BALLISTA + this->units[unitID].terrainOrClimbHeight,
                        targetX, targetY, targetZUnk, projectileType, 0);
                } else if (unitID > 99999) {
                    DAT_EntityState.spawnProjectileEntity(unitID, this->units[unitID].owner,
                        this->units[unitID].calculatedOwnerPlayerIndex, this->units[unitID].microXPosition,
                        this->units[unitID].microYPosition,
                        this->units[unitID].buildingHeight + PRLH_BALLISTA + this->units[unitID].terrainOrClimbHeight,
                        targetX, targetY, targetZUnk, projectileType, 0);
                } else if (unitID > 199999) {
                    DAT_EntityState.spawnProjectileEntity(unitID, this->units[unitID].owner,
                        this->units[unitID].calculatedOwnerPlayerIndex, this->units[unitID].microXPosition,
                        this->units[unitID].microYPosition,
                        this->units[unitID].buildingHeight + PRLH_BALLISTA + this->units[unitID].terrainOrClimbHeight,
                        targetX, targetY, targetZUnk, projectileType, 0);
                } else if (unitID > 299999) {
                    DAT_EntityState.spawnProjectileEntity(unitID, this->units[unitID].owner,
                        this->units[unitID].calculatedOwnerPlayerIndex, this->units[unitID].microXPosition,
                        this->units[unitID].microYPosition,
                        this->units[unitID].buildingHeight + PRLH_BALLISTA + this->units[unitID].terrainOrClimbHeight,
                        targetX, targetY, targetZUnk, projectileType, 0);
                } else if (unitID > 399999) {
                    DAT_EntityState.spawnProjectileEntity(unitID, this->units[unitID].owner,
                        this->units[unitID].calculatedOwnerPlayerIndex, this->units[unitID].microXPosition,
                        this->units[unitID].microYPosition,
                        this->units[unitID].buildingHeight + PRLH_BALLISTA + this->units[unitID].terrainOrClimbHeight,
                        targetX, targetY, targetZUnk, projectileType, 0);
                } else {
                    DAT_EntityState.spawnProjectileEntity(unitID, this->units[unitID].owner,
                        this->units[unitID].calculatedOwnerPlayerIndex, this->units[unitID].microXPosition,
                        this->units[unitID].microYPosition,
                        this->units[unitID].buildingHeight + PRLH_BALLISTA + this->units[unitID].terrainOrClimbHeight,
                        targetX, targetY, targetZUnk, projectileType, 0);
                }
            }
            int const _tribeID = this->units[unitID].tribeID;
            if (_tribeID != 0) {
                DAT_TribesState.tribes[_tribeID].shotFiredCountdown = TRSF_COUNTDOWN_TICKS;
            }
        }

    }
}
}
