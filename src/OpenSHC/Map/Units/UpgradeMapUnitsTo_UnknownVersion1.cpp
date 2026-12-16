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

    // FUNCTION: STRONGHOLDCRUSADER 0x0053B3E0
    void Units::UpgradeMapUnitsTo_UnknownVersion1()
    {
        for (DAT_CurrentUnitSlotID = 1; DAT_CurrentUnitSlotID < 2500; ++DAT_CurrentUnitSlotID) {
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
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].field_0x2a
                    = (short)DAT_TextureRenderCoreObject
                          .gmFileHeaderColorpaletteArray[DAT_UnitsState.units[DAT_CurrentUnitSlotID].spriteID]
                          .originX;
                // Only the lower half of unknownV is written
                *(short*)&DAT_UnitsState.units[DAT_CurrentUnitSlotID].unknownV
                    = (short)DAT_TextureRenderCoreObject
                          .gmFileHeaderColorpaletteArray[DAT_UnitsState.units[DAT_CurrentUnitSlotID].spriteID]
                          .originY;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].drawXOffset
                    = DAT_UnitsState.units[DAT_CurrentUnitSlotID].field_0x2a
                    - DAT_UnitsState.units[DAT_CurrentUnitSlotID].spriteWidthUnk / 2;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].someDrawYOffset
                    = *(short*)&DAT_UnitsState.units[DAT_CurrentUnitSlotID].unknownV
                    - DAT_UnitsState.units[DAT_CurrentUnitSlotID].spriteHeightUnk + 3;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].graphicSize
                    = (short)DAT_UnitPropertiesDefinedData
                          .GRAPHIC_SIZE[DAT_UnitsState.units[DAT_CurrentUnitSlotID].unitType];
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].enemyNoticeFrequencyUnk
                    = DAT_UnitPropertiesDefinedData
                          .UNIT_ENEMY_NOTICE_RANGE[DAT_UnitsState.units[DAT_CurrentUnitSlotID].unitType];
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].moveableUnk
                    = (short)DAT_UnitPropertiesDefinedData
                          .UNIT_MOVABLE[DAT_UnitsState.units[DAT_CurrentUnitSlotID].unitType];
            }
        }
    }

}
}
