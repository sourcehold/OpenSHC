#include "../GameStateStructures.func.hpp"

#include "OpenSHC/Map/Units/UnitsState.func.hpp"
#include "OpenSHC/Game/GameMode.hpp"
#include "OpenSHC/Map/Units/UnitType.hpp"

#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_TroopValueState.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"

namespace OpenSHC {
namespace Game {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0045B8E0
    // FUNCTION: STRONGHOLDCRUSADER 0x0045B6B0
    void GameStateStructures::updateTrader()
    {
        if (DAT_GameSynchronyState.currentGameMode != GM_SOLITARY) {
            return;
        }
        ++this->mapAndTime.traderTimer;
        if (this->mapAndTime.traderState == 1) {
            this->mapAndTime.traderTimer = 0;
            return;
        }
        if (this->mapAndTime.traderState == 2) {
            if (DAT_TroopValueState.attackInfo.aiTroops <= 1
                && this->mapAndTime.traderTimer >= this->mapAndTime.traderStayDuration) {
                this->mapAndTime.traderVisitsPlayer = 0;
                this->mapAndTime.traderState = 1;
                this->mapAndTime.traderTimer = 0;
            }
            return;
        }
        if (this->mapAndTime.traderState != 0) {
            return;
        }
        if (DAT_TroopValueState.attackInfo.aiTroops > 1) {
            return;
        }
        if (this->mapAndTime.traderTimer < this->mapAndTime.traderSpawnInterval) {
            return;
        }
        this->mapAndTime.traderTimer = 0;
        if (this->findNextPlayerWithMarketplace(this->mapAndTime.traderVisitsPlayer) == 0) {
            return;
        }
        int const visitingPlayerID = DAT_GameSynchronyState.currentPlayerSlotID;
        this->mapAndTime.traderVisitsPlayer = visitingPlayerID;
        if (visitingPlayerID == 0) {
            return;
        }
        this->mapAndTime.traderState = 1;
        int const traderUnitID = DAT_UnitsState.spawnUnit(0, 0, this->mapAndTime.signpostsMapEdge[0][0].x * 8,
            this->mapAndTime.signpostsMapEdge[0][0].y * 8, 8, Map::Units::UT_TRADER);
        if (traderUnitID == 0) {
            return;
        }
        int const horseUnitID = DAT_UnitsState.spawnUnit(0, 0, this->mapAndTime.signpostsMapEdge[0][0].x * 8,
            this->mapAndTime.signpostsMapEdge[0][0].y * 8, 8, Map::Units::UT_TRADERHORSE);
        if (horseUnitID == 0) {
            return;
        }
        DAT_UnitsState.units[horseUnitID].traderHorsesTrader = traderUnitID;
        DAT_UnitsState.units[horseUnitID].workplaceBuildingUID = DAT_UnitsState.units[traderUnitID].uid;
    }

}
}
