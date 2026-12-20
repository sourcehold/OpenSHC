#include "../Units.func.hpp"

#include "OpenSHC/Map/Units/Unit.hpp"
#include "OpenSHC/Map/Units/UnitLogicState.hpp"
#include "OpenSHC/Map/Units/UnitType.hpp"

#include "OpenSHC/Globals/DAT_CurrentUnitSlotID.hpp"
#include "OpenSHC/Globals/DAT_TextureRenderCoreObject.hpp"
#include "OpenSHC/Globals/DAT_UnitPropertiesDefinedData.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"

namespace OpenSHC {
namespace Map {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0053B800
    // FUNCTION: STRONGHOLDCRUSADER 0x0053B3E0
    void Units::UpgradeMapUnitsRefreshTypeProperties()
    {
        for (DAT_CurrentUnitSlotID = 1; DAT_CurrentUnitSlotID < OPENSHC_MAX_UNITS; ++DAT_CurrentUnitSlotID) {
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].logicalState == Units::ULS_NORMAL) {
                if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].unitType != Units::UT_CHILD) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].spriteID
                        = (short)DAT_UnitPropertiesDefinedData
                              .SPRITE_ID[DAT_UnitsState.units[DAT_CurrentUnitSlotID].unitType];
                }
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].unitCanClimb
                    = (short)DAT_UnitPropertiesDefinedData
                          .UNIT_CLIMB[DAT_UnitsState.units[DAT_CurrentUnitSlotID].unitType];
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].someUnitStat4
                    = (short)DAT_UnitPropertiesDefinedData
                          .SomeUnitStatMatrix4[DAT_UnitsState.units[DAT_CurrentUnitSlotID].unitType];
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].spriteOriginX
                    = (short)DAT_TextureRenderCoreObject
                          .gmFileHeaderColorpaletteArray[DAT_UnitsState.units[DAT_CurrentUnitSlotID].spriteID]
                          .originX;
                // Only the lower half of unknownV is written
                *(short*)&DAT_UnitsState.units[DAT_CurrentUnitSlotID].spriteOriginY
                    = (short)DAT_TextureRenderCoreObject
                          .gmFileHeaderColorpaletteArray[DAT_UnitsState.units[DAT_CurrentUnitSlotID].spriteID]
                          .originY;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].drawXOffset
                    = DAT_UnitsState.units[DAT_CurrentUnitSlotID].spriteOriginX
                    - DAT_UnitsState.units[DAT_CurrentUnitSlotID].spriteWidth / 2;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].hitboxYOffset
                    = *(short*)&DAT_UnitsState.units[DAT_CurrentUnitSlotID].spriteOriginY
                    - DAT_UnitsState.units[DAT_CurrentUnitSlotID].spriteHeight + 3;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].graphicSize
                    = (short)DAT_UnitPropertiesDefinedData
                          .GRAPHIC_SIZE[DAT_UnitsState.units[DAT_CurrentUnitSlotID].unitType];
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].enemyNoticeFrequencyMask
                    = DAT_UnitPropertiesDefinedData
                          .UNIT_ENEMY_NOTICE_RANGE[DAT_UnitsState.units[DAT_CurrentUnitSlotID].unitType];
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].isMovable
                    = (short)DAT_UnitPropertiesDefinedData
                          .UNIT_MOVABLE[DAT_UnitsState.units[DAT_CurrentUnitSlotID].unitType];
            }
        }
    }

}
}
