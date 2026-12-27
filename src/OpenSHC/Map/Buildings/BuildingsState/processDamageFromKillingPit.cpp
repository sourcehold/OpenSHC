#include "../BuildingsState.func.hpp"

#include "OpenSHC/Map/Navigation/DirectionAlgorithmState.func.hpp"
#include "OpenSHC/Game/GameMode2.hpp"
#include "OpenSHC/Map/Buildings/BuildingType.hpp"
#include "OpenSHC/Map/Buildings/BuildingsStateConstants.hpp"
#include "OpenSHC/Map/Units/States/UnitState.hpp"
#include "OpenSHC/Map/Units/UnitType.hpp"

#include "OpenSHC/Globals/DAT_DirectionAlgorithmState.hpp"
#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Buildings {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00419810
        // FUNCTION: STRONGHOLDCRUSADER 0x00419800
        void BuildingsState::processDamageFromKillingPit(int unitID)
        {
            int const buildingID = DAT_TileMapState.BuildingLayer[DAT_UnitsState.units[unitID].tile];
            if (buildingID == 0) {
                return;
            }
            if (DAT_UnitsState.units[unitID].unitType == Units::UT_TRADER
                || DAT_UnitsState.units[unitID].unitType == Units::UT_TRADERHORSE) {
                return;
            }
            if (DAT_GameCore.gameMode_2 != Game::GM_SKIRMISH_AND_MULTIPLAYER
                && this->buildings[buildingID].owner != DAT_GameSynchronyState.currentPlayerSlotID
                && DAT_UnitsState.units[unitID].owner != DAT_GameSynchronyState.currentPlayerSlotID) {
                return;
            }
            if (this->buildings[buildingID].buildingType != BT_KILLINGPIT || this->buildings[buildingID].state != 0
                || DAT_UnitsState.units[unitID].isStalked != 0
                || DAT_GameState.mapAndTime.playerTeams[this->buildings[buildingID].owner]
                    == DAT_GameState.mapAndTime.playerTeams[DAT_UnitsState.units[unitID].owner]
                || DAT_UnitsState.units[unitID].dying != 0) {
                return;
            }
            DAT_UnitsState.units[unitID].health += -KPD_TO_UNIT;
            if (DAT_UnitsState.units[unitID].health <= 0) {
                DAT_UnitsState.units[unitID].health = 0;
                DAT_UnitsState.units[unitID].state.generic = Units::States::US_STONE_DEATH_01;
                DAT_UnitsState.units[unitID].animationCycleNumber = 0;
                DAT_UnitsState.units[unitID].dying = 1;
                DAT_UnitsState.units[unitID].movementStatus = 1;
            }
            DAT_UnitsState.units[unitID].healthPercentage = DAT_DirectionAlgorithmState.computeHealthPercentage(
                DAT_UnitsState.units[unitID].health, DAT_UnitsState.units[unitID].maxHealth);
            DAT_UnitsState.units[unitID].healthbar = DAT_UnitsState.units[unitID].healthPercentage / 10;
            this->buildings[buildingID].state = 1;
        }

    }
}
}
