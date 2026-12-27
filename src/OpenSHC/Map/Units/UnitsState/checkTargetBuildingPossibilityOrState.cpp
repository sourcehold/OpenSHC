#include "../UnitsState.func.hpp"

#include "OpenSHC/Map/Navigation/PathFindingState.func.hpp"
#include "OpenSHC/Map/Units/UnitInstructionType.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_CurrentUnitSlotID.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_PathFindingState.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        using OpenSHC::WindowsHelper::Enums::BOOLEnum;

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x005339A0
        // FUNCTION: STRONGHOLDCRUSADER 0x00533580
        BOOLEnum UnitsState::checkTargetBuildingPossibilityOrState(int unitID)
        {
            int _playerID = DAT_UnitsState.units[unitID].owner;
            if (DAT_GameState.playerDataArray[_playerID].totalEnemyUnitsCount > 0) {
                return TRUE;
            }
            if (DAT_UnitsState.units[unitID].targetingType == OpenSHC::Map::Units::UIT_ATTACK_BUILDING) {
                return DAT_BuildingsState.buildings[DAT_UnitsState.units[unitID].targetID_OR_targetBuildingID].uid
                    == DAT_UnitsState.units[DAT_CurrentUnitSlotID]
                           .targetedUnitUIDUnk_OR_someAppearTileUnk_OR_buildingUID_OR_pitchDitchUID_OR_entityUID;
            }
            int _shootTargetX = DAT_UnitsState.units[unitID].shootTargetMicroX / 8;
            int _shootTargetY = DAT_UnitsState.units[unitID].shootTargetMicroY / 8;
            return DAT_PathFindingState.checkEnemyBuildingOrDefensiveStructureWithin12Tiles(
                       _playerID, _shootTargetX, _shootTargetY)
                != FALSE;
        }

    }
}
}
