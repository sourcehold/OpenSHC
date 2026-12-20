#include "../Units.func.hpp"

#include "OpenSHC/Map/Units/Unit.hpp"
#include "OpenSHC/Map/Units/UnitLogicState.hpp"

#include "OpenSHC/Globals/DAT_CurrentUnitSlotID.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"

namespace OpenSHC {
namespace Map {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0053B910
    // FUNCTION: STRONGHOLDCRUSADER 0x0053B4F0
    void Units::UpgradeMapUnitsAttackTileLogicTo_122()
    {
        for (DAT_CurrentUnitSlotID = 1; DAT_CurrentUnitSlotID < OPENSHC_MAX_UNITS; ++DAT_CurrentUnitSlotID) {
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].logicalState == Units::ULS_NORMAL) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].attackAtTileX
                    = DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetedUnitID__OR__engineerMannedSiegeEngineRef;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].attackAtTileY
                    = (short)DAT_UnitsState.units[DAT_CurrentUnitSlotID]
                          .targetedUnitUIDUnk_OR_someAppearTileUnk_OR_buildingUID_OR_pitchDitchUID_OR_entityUID;
            }
        }
    }

}
}
