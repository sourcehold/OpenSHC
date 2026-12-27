#include "../UnitsState.func.hpp"

#include "OpenSHC/Map/Units/UnitType.hpp"
#include "OpenSHC/Map/Units/UnitsStateConstants.hpp"

#include "OpenSHC/Globals/DAT_TextureRenderCoreObject.hpp"
#include "OpenSHC/Globals/DAT_UnitPropertiesDefinedData.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        using OpenSHC::Map::Units::UnitType;

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0053BD00
        // FUNCTION: STRONGHOLDCRUSADER 0x0053B8E0
        void UnitsState::setUnitValues(int unitID, UnitType unitType)
        {
            this->units[unitID].unitType = unitType;
            this->units[unitID].isLargeUnit = DAT_UnitPropertiesDefinedData.field_0x7634[unitType];
            this->units[unitID].isStalked = DAT_UnitPropertiesDefinedData.field_0x7774[unitType];
            this->units[unitID].overlaySpriteID = DAT_UnitPropertiesDefinedData.SPRITE_ID[unitType];
            this->units[unitID].spriteID = this->units[unitID].overlaySpriteID;
            this->units[unitID].gfxNumber = 1;
            this->units[unitID].spriteOriginX
                = DAT_TextureRenderCoreObject.gmFileHeaderColorpaletteArray[this->units[unitID].spriteID].originX;
            this->units[unitID].spriteOriginY
                = DAT_TextureRenderCoreObject.gmFileHeaderColorpaletteArray[this->units[unitID].spriteID].originY;
            this->units[unitID].spriteWidth = DAT_UnitPropertiesDefinedData.UNIT_SPRITE_DIMENSIONS[unitType][0];
            this->units[unitID].spriteHeight = DAT_UnitPropertiesDefinedData.UNIT_SPRITE_DIMENSIONS[unitType][1];
            this->units[unitID].drawXOffset = this->units[unitID].spriteOriginX - this->units[unitID].spriteWidth / 2;
            this->units[unitID].hitboxYOffset
                = (this->units[unitID].spriteOriginY - this->units[unitID].spriteHeight) + 3;
            this->units[unitID].movementSpeed = DAT_UnitPropertiesDefinedData.UNIT_MOVEMENT_SPEED_ARRAY[unitType];
            this->units[unitID].calculatedMovementSpeed = this->units[unitID].movementSpeed;
            this->units[unitID].moveTickCounter = 0;
            this->units[unitID].lastMoveTick = 0;
            this->units[unitID].maxHealth = DAT_UnitPropertiesDefinedData.BASE_HP[unitType];
            this->units[unitID].health = this->units[unitID].maxHealth;
            this->units[unitID].healthPercentage = this->units[unitID].maxHealth == 0
                ? 100
                : this->units[unitID].health * 100 / this->units[unitID].maxHealth;
            this->units[unitID].healthbar = this->units[unitID].healthPercentage / 10;
            this->units[unitID].unitCanClimb = DAT_UnitPropertiesDefinedData.UNIT_CLIMB[unitType];
            this->units[unitID].someUnitStat4 = DAT_UnitPropertiesDefinedData.SomeUnitStatMatrix4[unitType];
            this->units[unitID].graphicSize = DAT_UnitPropertiesDefinedData.GRAPHIC_SIZE[unitType];
            this->units[unitID].canMelee = DAT_UnitPropertiesDefinedData.UNIT_CAN_MELEE[unitType];
            this->units[unitID].enemyNoticeFrequencyMask
                = DAT_UnitPropertiesDefinedData.UNIT_ENEMY_NOTICE_RANGE[unitType];
            this->units[unitID].isMovable = DAT_UnitPropertiesDefinedData.UNIT_MOVABLE[unitType];
            if (this->units[unitID].firstNameIndex <= 0 || unitType == OpenSHC::Map::Units::UT_BREWER
                || unitType == OpenSHC::Map::Units::UT_TANNER || unitType == OpenSHC::Map::Units::UT_LADY
                || unitType == OpenSHC::Map::Units::UT_MOTHER || unitType == OpenSHC::Map::Units::UT_JUGGLER
                || unitType == OpenSHC::Map::Units::UT_FIREEATER || unitType == OpenSHC::Map::Units::UT_PRIEST) {
                this->assignNameToUnit(unitID);
            }
            short _owner = this->units[unitID].owner;
            if (_owner > 0) {
                this->units[unitID].occupancyOrFlag = 1 << (_owner - 1);
                this->units[unitID].field_0x3d1 = ~this->units[unitID].occupancyOrFlag;
            } else {
                this->units[unitID].occupancyOrFlag = 255;
                this->units[unitID].field_0x3d1 = 255;
            }
            this->units[unitID].isSelectable_OR_matchTime = 0;
            this->units[unitID].isRangedUnit = 0;
            if (unitType != OpenSHC::Map::Units::UT_CAGEDOG) {
                this->units[unitID].huntCooldown = ANHC_INITIAL_TICKS;
            }
            if (unitType == OpenSHC::Map::Units::UT_A_ASSASSIN) {
                this->units[unitID].assassinNearestEnemyMicroDistance = 32000;
            }
        }

    }
}
}
