#include "../Units.func.hpp"

#include "OpenSHC/Map/Navigation/DirectionAlgorithmState.func.hpp"
#include "OpenSHC/Game/Player/Enums/BuildingEntryInfoEnum.hpp"
#include "OpenSHC/Map/Units/States/UnitState.hpp"
#include "OpenSHC/Map/Units/UnitLogicState.hpp"
#include "OpenSHC/Map/Units/UnitType.hpp"

#include "OpenSHC/Globals/DAT_CurrentUnitSlotID.hpp"
#include "OpenSHC/Globals/DAT_DirectionAlgorithmState.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"

namespace OpenSHC {
namespace Map {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00530BD0
    // FUNCTION: STRONGHOLDCRUSADER 0x005307B0
    void Units::UpdateSiegeTent()
    {
        DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 0;
        int const frame = (DAT_UnitsState.units[DAT_CurrentUnitSlotID].fixedRng + 1) & 3;
        DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber = frame;
        // fixme: never true after the & 3, but the original compares and stores it
        if (frame >= 4) {
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber = 2;
        }
        // the tent turns into a siege engine after 500 ticks
        DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber++;
        if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber <= 500) {
            return;
        }
        DAT_UnitsState.units[DAT_CurrentUnitSlotID].logicalState = OpenSHC::Map::Units::ULS_TRANSITIONING;
        // state_2 is stored in both arms: one store after the if turns the type store into a select
        if ((DAT_UnitsState.units[DAT_CurrentUnitSlotID].fixedRng & 2) != 0) {
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].unitTypeToChangeInto = OpenSHC::Map::Units::UT_S_TREBUCHET;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].stateAfterTypeChange.trebuchet
                = OpenSHC::Map::Units::States::USTB_WAITING_FOR_CREW;
        } else {
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].unitTypeToChangeInto = OpenSHC::Map::Units::UT_S_CATAPULT;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].stateAfterTypeChange.catapult
                = OpenSHC::Map::Units::States::USCP_WAITING_FOR_CREW;
        }
        // face the keep of player 1 (y is read before x)
        int const keepY
            = DAT_GameState.playerDataArray[1].buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_KEEP].yEntry;
        int const keepX
            = DAT_GameState.playerDataArray[1].buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_KEEP].xEntry;
        DAT_DirectionAlgorithmState.calculatePreferredRelativeOrientation(
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].x, DAT_UnitsState.units[DAT_CurrentUnitSlotID].y, keepX, keepY);
        DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirection = DAT_DirectionAlgorithmState.orientation;
        DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetSearchCooldown = 0;
    }

}
}
